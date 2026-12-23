#include "xenos_vk/pm4.h"

#include <algorithm>
#include <memory>
#include <new>
#include <thread>
#include <chrono>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace xenos_vk {

namespace {

uint32_t swap_gpu_word(uint32_t value, uint32_t endian_mode) noexcept {
    switch (endian_mode & 3u) {
        case 1:
            return ((value & 0x00FF00FFu) << 8) |
                   ((value & 0xFF00FF00u) >> 8);
        case 2:
            return __builtin_bswap32(value);
        case 3:
            return (value << 16) | (value >> 16);
        default:
            return value;
    }
}

// rodada12 throughput: log por pacote PM4 (EVENT_WRITE_SHD/WAIT_REG_MEM)
// custava sys+lock de stderr no worker; throttle 20 + cada 1000, ou
// F1_DIAG_HOTLOG=1 p/ log completo.
bool hotlog_due(std::atomic<uint64_t>& counter) {
    static const bool full = std::getenv("F1_DIAG_HOTLOG") != nullptr;
    if (full) return true;
    const uint64_t n = counter.fetch_add(1, std::memory_order_relaxed);
    return n < 20 || n % 1000 == 0;
}

// rodada21 frente A: pacote interceptado (WAIT/EVENT/MEM_WRITE/REG_TO_MEM)
// enderecando memoria fora das alocacoes rastreadas e pacote stale de
// segmento reusado/snapshot de geracao mista (IB 156 dwords reescrito pelo
// guest; framing desync em offset variavel, tail fence valido em 136..155).
// No HW o CP leria/escreveria a memoria fisica; aqui o endereco nao existe
// no modelo do allocator. Faultar o worker (exit78 seq281, WAIT predicado
// 0xc0043c01) mata o guest por um pacote que ja nao e da geracao atual:
// pula com log nomeado, como opcode desconhecido/framing invalido ja fazem.
// WAIT/EVENT genuinos do handshake enderecam a pagina do descriptor
// (rastreada) e nao sao afetados.
bool skip_untracked_packet(const char* what, uint32_t address,
                           std::string& error) {
    static std::atomic<uint64_t> log_n{0};
    if (hotlog_due(log_n))
        std::fprintf(stderr,
            "PM4_%s_SKIPPED_UNTRACKED addr=0x%08x error=%s\n",
            what, address, error.c_str());
    error.clear();
    return true;
}

}  // namespace

FramePrefixResult frame_complete_pm4_prefix(
    std::span<const uint32_t> words) {
    FramePrefixResult result{};
    size_t cursor = 0;
    while (cursor < words.size()) {
        const size_t offset = cursor;
        const uint32_t header = words[cursor++];
        const uint32_t type = header >> 30;
        size_t payload_count = 0;
        if (type == 0) {
            payload_count = ((header >> 16) & 0x3FFFu) + 1;
            const uint32_t reg = header & 0x7FFFu;
            const bool write_one_register = ((header >> 15) & 1u) != 0;
            if (uint64_t(reg) + (write_one_register ? 1u : payload_count) >
                CommandProcessor::kRegisterCount) {
                result.code = ParseCode::invalid_register_range;
                result.offending_header = header;
                result.complete_dwords = offset;
                return result;
            }
        } else if (type == 1) {
            if (((header >> 22) & 0xFFu) != 0) {
                result.code = ParseCode::malformed_type1;
                result.offending_header = header;
                result.complete_dwords = offset;
                return result;
            }
            payload_count = 2;
        } else if (type == 2) {
            if (header != 0x80000000u) {
                result.code = ParseCode::unsupported_packet;
                result.offending_header = header;
                result.complete_dwords = offset;
                return result;
            }
        } else {
            payload_count = ((header >> 16) & 0x3FFFu) + 1;
        }
        if (payload_count > words.size() - cursor) {
            result.code = ParseCode::truncated_payload;
            result.offending_header = header;
            result.complete_dwords = offset;
            return result;
        }
        cursor += payload_count;
        ++result.packet_count;
        result.complete_dwords = cursor;
    }
    if (words.empty()) result.code = ParseCode::empty;
    return result;
}

bool expand_indirect_buffers(
    std::span<const uint32_t> input,
    const CommandProcessor::ReadIndirectBufferDwords& read_indirect,
    std::vector<uint32_t>& output, std::string& error) {
    constexpr size_t kMaximumExpandedDwords = 1u << 20;
    constexpr unsigned kMaximumIndirectDepth = 16;
    output.clear();
    try {
        size_t input_budget = kMaximumExpandedDwords;
        std::function<bool(std::span<const uint32_t>, unsigned)> expand;
        expand = [&](std::span<const uint32_t> stream, unsigned depth) {
            if (depth > kMaximumIndirectDepth) {
                error = "PM4 indirect-buffer nesting exceeds its safety limit";
                return false;
            }
            if (stream.size() > input_budget) {
                error = "PM4 indirect inputs exceed their aggregate dword safety limit";
                return false;
            }
            input_budget -= stream.size();
            const FramePrefixResult framing = frame_complete_pm4_prefix(stream);
            std::span<const uint32_t> executable = stream;
            if (framing.code != ParseCode::complete &&
                framing.code != ParseCode::empty &&
                framing.complete_dwords &&
                framing.complete_dwords < stream.size() &&
                stream[framing.complete_dwords] == 0x77777777u) {
                // rodada10: filler 0x77777777 do command buffer guest no
                // meio do IB, seguido dos EVENT_WRITE de fence. Executa o
                // prefixo completo, pula o filler e expande o resto;
                // tratar como framing invalido matava o guest (exit 78)
                // depois de 2201 IBs.
                if (!expand(stream.first(framing.complete_dwords), depth))
                    return false;
                size_t tail = framing.complete_dwords;
                while (tail < stream.size() &&
                       stream[tail] == 0x77777777u)
                    ++tail;
                return expand(stream.subspan(tail), depth);
            }
            if (framing.code != ParseCode::complete &&
                framing.code != ParseCode::empty &&
                std::getenv("F1_DIAG_IB_TAIL")) {
                // rodada16 diag: janela ao redor do desync p/ distinguir
                // pacote com semantica de tamanho errada vs snapshot de
                // IB ainda sendo escrito pelo guest (corrida no doorbell).
                static std::atomic<uint64_t> tail_dumps{0};
                if (framing.complete_dwords >= 50 && stream.size() <= 200 &&
                    tail_dumps.fetch_add(1, std::memory_order_relaxed) < 6) {
                    const size_t begin = framing.complete_dwords > 64
                        ? framing.complete_dwords - 64 : 0;
                    const size_t end = std::min(stream.size(),
                        framing.complete_dwords + 8);
                    std::fprintf(stderr,
                        "PM4_IB_TAIL_WINDOW code=%u complete=%zu total=%zu "
                        "begin=%zu words:",
                        unsigned(framing.code), framing.complete_dwords,
                        stream.size(), begin);
                    for (size_t i = begin; i < end; ++i)
                        std::fprintf(stderr, " %08x", stream[i]);
                    std::fprintf(stderr, "\n");
                }
            }
            if (framing.code != ParseCode::complete &&
                framing.code != ParseCode::empty &&
                framing.complete_dwords >= 16) {
                // rodada16: tail perdido. Evidencia VM: IB snapshot no
                // doorbell pega segmento em reescrita/patch do guest
                // (floats/timestamps no meio, present+fences validos no
                // fim exato do IB). WPTR_SYNC nao resolve (guest fault
                // cedo no A/B). Recupera o sufixo que enquadra exato
                // ate o fim, com plausibilidade estrita (sem T0 reg0
                // de zeros de dados, opcodes T3 conhecidos, contem
                // EVENT_WRITE_SHD ou DRAW): executa prefixo + sufixo e
                // pula a regiao de dados. Sem sufixo plausivel, cai no
                // comportamento anterior (prefixo so).
                static constexpr uint8_t kKnownT3[] = {
                    0x10, 0x20, 0x21, 0x22, 0x27, 0x2b, 0x2d, 0x2f,
                    0x34, 0x35, 0x36, 0x37, 0x3b, 0x3c, 0x3e, 0x3f,
                    0x45, 0x46, 0x48, 0x50, 0x51, 0x54, 0x55, 0x56,
                    0x58, 0x5a, 0x60, 0x61, 0x62, 0x63};
                const size_t remaining =
                    stream.size() - framing.complete_dwords;
                const size_t max_skip = std::min<size_t>(remaining, 128);
                for (size_t skip = 1; skip <= max_skip; ++skip) {
                    const auto suffix =
                        stream.subspan(framing.complete_dwords + skip);
                    if (suffix.size() < 4) break;
                    if (frame_complete_pm4_prefix(suffix).code !=
                        ParseCode::complete)
                        continue;
                    bool plausible = true;
                    bool has_fence_or_draw = false;
                    size_t cursor = 0;
                    while (cursor < suffix.size() && plausible) {
                        const uint32_t header = suffix[cursor++];
                        const uint32_t type = header >> 30;
                        size_t payload = 0;
                        if (type == 0) {
                            if ((header & 0x7FFFu) == 0) plausible = false;
                            payload = ((header >> 16) & 0x3FFFu) + 1;
                        } else if (type == 3) {
                            const uint32_t opcode = (header >> 8) & 0xFFu;
                            bool known = false;
                            for (uint8_t k : kKnownT3)
                                known = known || opcode == k;
                            if (!known) plausible = false;
                            // rodada16 integrador: WAIT_REG_MEM no sufixo
                            // recuperado deadlocka o worker — a condicao
                            // dele (mirror scratch 0x57c/0x57d ->
                            // descriptor+16/+20) foi escrita na regiao
                            // pulada, e o valor stale (0x100) nunca casa
                            // com a referencia (0x264): stall attract
                            // frame15, swaps=299, WAIT 0x1cdfe016.
                            // Rejeita este candidato e tenta o proximo
                            // skip (EVENT/fence do fim ainda recupera).
                            if (opcode == 0x3c) plausible = false;
                            if (opcode == 0x58 || opcode == 0x22 ||
                                opcode == 0x36 || opcode == 0x34 ||
                                opcode == 0x35)
                                has_fence_or_draw = true;
                            payload = ((header >> 16) & 0x3FFFu) + 1;
                        } else if (type == 2 &&
                                   header == 0x80000000u) {
                            payload = 0;
                        } else {
                            plausible = false;
                        }
                        cursor += payload;
                    }
                    if (!plausible || !has_fence_or_draw ||
                        cursor != suffix.size())
                        continue;
                    static std::atomic<uint64_t> resyncs{0};
                    const uint64_t n = resyncs.fetch_add(
                        1, std::memory_order_relaxed) + 1;
                    if (n <= 20 || n % 1000 == 0)
                        std::fprintf(stderr,
                            "PM4_IB_RESYNC n=%llu complete=%zu skip=%zu "
                            "suffix=%zu total=%zu\n",
                            (unsigned long long)n,
                            framing.complete_dwords, skip, suffix.size(),
                            stream.size());
                    if (!expand(stream.first(framing.complete_dwords),
                                depth))
                        return false;
                    return expand(suffix, depth);
                }
            }
            if (framing.code != ParseCode::complete &&
                framing.code != ParseCode::empty &&
                framing.complete_dwords >= 16) {
                // Rodada35 plateau fence: resync de sufixo falhou mas
                // a cauda do IB (156dw, snapshot geracao mista) ainda
                // termina com EVENT_WRITE_SHD de fence valido
                // (c0025800 init=3 addr=...002 valor<N). Executar so
                // prefixo perdia esse fence p/ sempre: guest D3D
                // declarava GPU hung (nodump r34: fence=6533 parado,
                // alvo subindo, PM4 parado). Extrai o ultimo fence
                // plausivel da cauda e executa prefixo+fence; fence
                // monotonico do runner barra replay regressivo.
                // F1_R35_FENCE_TAIL=0 = legado (prefixo so).
                static const bool fence_tail = [] {
                    const char* e = std::getenv("F1_R35_FENCE_TAIL");
                    return !e || std::strcmp(e, "0") != 0;
                }();
                if (fence_tail) {
                    size_t found = stream.size();
                    for (size_t i = framing.complete_dwords;
                         i + 3 < stream.size(); ++i) {
                        if (stream[i] != 0xc0025800u) continue;
                        const uint32_t initiator = stream[i + 1];
                        const uint32_t address = stream[i + 2];
                        const uint32_t value = stream[i + 3];
                        if (initiator < 64u && (address & 3u) == 2u &&
                            (address & ~3u) != 0 && value < 1000000u)
                            found = i;  // ultimo plausivel vence
                    }
                    if (found < stream.size()) {
                        static std::atomic<uint64_t> recovered{0};
                        const uint64_t n = recovered.fetch_add(
                            1, std::memory_order_relaxed) + 1;
                        if (n <= 20 || n % 1000 == 0)
                            std::fprintf(stderr,
                                "PM4_IB_FENCE_TAIL n=%llu complete=%zu "
                                "at=%zu total=%zu value=%u\n",
                                (unsigned long long)n,
                                framing.complete_dwords, found,
                                stream.size(), stream[found + 3]);
                        if (!expand(stream.first(framing.complete_dwords),
                                    depth))
                            return false;
                        return expand(stream.subspan(found, 4), depth);
                    }
                }
            }
            if (framing.code == ParseCode::truncated_payload) {
                // Xenia executes complete packets until the malformed packet,
                // stops this indirect buffer, then returns to its caller.
                // Preserve that packet boundary and leave the bad tail out.
                if (!framing.complete_dwords) {
                    // rodada10: IB inteiro reusado com dados nao-PM4
                    // (corrida de fence/allocator): descarta o IB em vez
                    // de matar o guest com exit 78.
                    std::fprintf(stderr,
                        "PM4_IB_TRUNCATED_SKIPPED total=%zu header=0x%08x\n",
                        stream.size(), framing.offending_header);
                    return true;
                }
                executable = stream.first(framing.complete_dwords);
            } else if (framing.code != ParseCode::complete &&
                       framing.code != ParseCode::empty) {
                // rodada10: IB malformado (buffer reusado pelo guest com
                // dados de constante antes do doorbell, corrida de fence)
                // nao pode matar o processo: executa o prefixo completo e
                // descarta a cauda, como o CP real para no pacote ruim.
                std::fprintf(stderr,
                    "PM4_IB_FRAMING_SKIPPED code=%u complete=%zu total=%zu "
                    "header=0x%08x\n",
                    unsigned(framing.code), framing.complete_dwords,
                    stream.size(), framing.offending_header);
                executable = stream.first(framing.complete_dwords);
            }
            size_t cursor = 0;
            while (cursor < executable.size()) {
                const size_t packet_start = cursor;
                const uint32_t header = executable[cursor++];
                const uint32_t type = header >> 30;
                size_t payload_count = 0;
                if (type == 0) payload_count = ((header >> 16) & 0x3FFFu) + 1;
                else if (type == 1) payload_count = 2;
                else if (type == 3) payload_count = ((header >> 16) & 0x3FFFu) + 1;
                if (payload_count > executable.size() - cursor) {
                    error = "PM4 indirect packet payload exceeds its buffer";
                    return false;
                }
                if (type == 3 && (((header >> 8) & 0xFFu) == 0x3Fu ||
                                  ((header >> 8) & 0xFFu) == 0x37u)) {
                    if ((header & 1u) || payload_count != 2) {
                        error = "predicated or malformed PM4 indirect-buffer packet is unsupported";
                        return false;
                    }
                    const uint32_t gpu_address = executable[cursor];
                    const uint32_t length_word = executable[cursor + 1];
                    if (length_word & ~0xFFFFFu) {
                        error = "PM4 indirect-buffer length has reserved high bits set";
                        return false;
                    }
                    const uint32_t length = length_word & 0xFFFFFu;
                    if (length) {
                        if (!read_indirect) {
                            error = "PM4 indirect-buffer reader is not connected";
                            return false;
                        }
                        std::vector<uint32_t> indirect;
                        if (!read_indirect(gpu_address, length, indirect, error)) {
                            if (error.empty()) error = "PM4 indirect-buffer guest read failed";
                            return false;
                        }
                        if (indirect.size() != length) {
                            error = "PM4 indirect-buffer reader returned the wrong dword count";
                            return false;
                        }
                        if (!expand(indirect, depth + 1)) return false;
                    }
                } else {
                    const size_t packet_dwords = 1 + payload_count;
                    if (packet_dwords > kMaximumExpandedDwords - output.size()) {
                        error = "expanded PM4 stream exceeds its dword safety limit";
                        return false;
                    }
                    output.insert(output.end(), executable.begin() + packet_start,
                                  executable.begin() + packet_start + packet_dwords);
                }
                cursor += payload_count;
            }
            return true;
        };
        if (!expand(input, 0)) return false;
        if (output.empty() && !input.empty()) output.push_back(0x80000000u);
        return true;
    } catch (const std::bad_alloc&) {
        output.clear();
        error = "could not allocate expanded PM4 command snapshot";
        return false;
    }
}

CommandProcessor::CommandProcessor()
    : registers_(new (std::nothrow) uint32_t[kRegisterCount]{}) {}

uint32_t CommandProcessor::read_register(uint32_t index) const noexcept {
    return registers_ && index < kRegisterCount ? registers_[index] : 0;
}

bool CommandProcessor::write_register(uint32_t index, uint32_t value) noexcept {
    if (!registers_ || index >= kRegisterCount) return false;
    registers_[index] = value;
    return true;
}

void CommandProcessor::reset() noexcept {
    if (registers_) std::fill_n(registers_.get(), kRegisterCount, 0u);
    packets_processed_ = 0;
    predication_result_ = true;
    bin_mask_ = 0xFFFFFFFFull;
    bin_select_ = 0xFFFFFFFFull;
}

bool CommandProcessor::dispatch_type3(const PacketView& packet,
                                      const PacketHandler& handler,
                                      std::string& error) {
    if (packet.opcode == kOpcodeNop) return true;
    if (handler) return handler(packet, error);
    if (packet.opcode == kOpcodeDrawIndx ||
        packet.opcode == kOpcodeDrawIndxBin ||
        packet.opcode == kOpcodeDrawIndx2Bin ||
        packet.opcode == kOpcodeDrawIndx2) {
        error = "Xenos draw packet observed, but vertex/index fetch, shader translation, "
                "render-target state, and Vulkan draw submission are not implemented";
        return false;
    }
    error = "unimplemented PM4 type-3 opcode";
    return false;
}

ParseResult CommandProcessor::process(std::span<const uint32_t> words,
                                      const PacketHandler& type3_handler,
                                      const ReadGpuDword& read_gpu_dword,
                                      const WriteGpuDword& write_gpu_dword) {
    ParseResult result{};
    if (!registers_) {
        result.code = ParseCode::out_of_memory;
        return result;
    }
    if (words.empty()) {
        result.code = ParseCode::empty;
        return result;
    }

    size_t cursor = 0;
    std::string error;
    // Rodada22 frente B: censo de tempo do worker por tipo/opcode
    // (F1_DIAG_TIMING): process_ms do worker nao fechava com
    // prepare+record+submit_wait (~22s/60s sem dono). Chave: opcode
    // type3, 256=type0, 257=type1, 258=type2.
    static const bool diag_timing = std::getenv("F1_DIAG_TIMING") != nullptr;
    static uint64_t pkt_ns[259] = {};
    static uint64_t pkt_n[259] = {};
    static uint64_t pkt_total = 0;
    while (cursor < words.size()) {
        const auto pkt_t0 = diag_timing
                                ? std::chrono::steady_clock::now()
                                : std::chrono::steady_clock::time_point{};
        const uint32_t header = words[cursor];
        const uint32_t type = header >> 30;
        const size_t offset = cursor++;
        PacketView packet{};
        packet.dword_offset = offset;

        if (type == 0) {
            packet.kind = PacketKind::type0;
            const size_t count = ((header >> 16) & 0x3FFFu) + 1;
            packet.register_index = static_cast<uint16_t>(header & 0x7FFFu);
            packet.register_write_one = ((header >> 15) & 1u) != 0;
            if (count > words.size() - cursor) {
                result.code = ParseCode::truncated_payload;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            if (uint64_t(packet.register_index) +
                    (packet.register_write_one ? 1u : count) >
                kRegisterCount) {
                result.code = ParseCode::invalid_register_range;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            packet.payload = words.subspan(cursor, count);
            {
                // rodada10: regs 0x578/0x57c sao o handshake de interrupt
                // do system command buffer: o D3D guest escreve callback/
                // contexto em 0x57c/0x57d e o comando em 0x578, e o
                // WAIT_REG_MEM seguinte espera esses valores na pagina do
                // identifier (+16/+20/+0). Sem espelhar, descriptor fica
                // zero e o worker trava no WAIT (PM4 185 IB).
                const uint32_t page = system_page_physical_.load(
                    std::memory_order_relaxed);
                if (page && write_gpu_dword) {
                    std::string mirror_error;
                    auto mirror = [&](uint32_t offset, uint32_t value) {
                        // Rodada26: writeback scratch e gateado por
                        // SCRATCH_UMSK (0x1DC) p/ SCRATCH_ADDR (0x1DD)
                        // (Xenia WriteRegister). Sem gate, o poison
                        // 0x0badf00d que o guest escreve em SCRATCH_REG4
                        // apos o comando espelhava p/ descriptor+16 e o
                        // handler chamava 0x0badf00d (fault pc0 medido
                        // b5 swap265). F1_NO_SCRATCH_UMSK=1 = legado.
                        static const bool no_umsk =
                            std::getenv("F1_NO_SCRATCH_UMSK") != nullptr;
                        const uint32_t umsk = registers_[0x1DCu];
                        if (!no_umsk && umsk != 0 &&
                            ((umsk >> (offset / 4u)) & 1u) == 0) {
                            static std::atomic<uint64_t> skip_n{0};
                            if (hotlog_due(skip_n))
                                std::fprintf(stderr,
                                    "PM4_SCRATCH_MIRROR_SKIPPED offset=0x%x "
                                    "value=0x%08x umsk=0x%02x\n",
                                    offset, value, umsk);
                            return;
                        }
                        // Rodada27: poison 0x0badf00d em +16 (callback)
                        // nao espelha. Sequencia medida: callback ->
                        // contexto -> comando 4 -> poison; no HW o
                        // handler le o descriptor antes do poison, aqui
                        // a entrega async perde a corrida e o handler
                        // chama 0x0badf00d (fault pc0 lr=0x82b1d31c).
                        // WAIT descriptor+16==poison continua passando:
                        // o remirror do WAIT escreve a referencia.
                        // F1_MIRROR_POISON=1 = legado.
                        static const bool mirror_poison =
                            std::getenv("F1_MIRROR_POISON") != nullptr;
                        if (!mirror_poison && offset == 0x10u &&
                            value == 0x0badf00du) {
                            static std::atomic<uint64_t> poison_n{0};
                            if (hotlog_due(poison_n))
                                std::fprintf(stderr,
                                    "PM4_SCRATCH_POISON_HELD offset=0x%x\n",
                                    offset);
                            return;
                        }
                        const uint32_t scratch_addr = registers_[0x1DDu];
                        const uint32_t base_addr =
                            scratch_addr ? scratch_addr : page;
                        if (!write_gpu_dword(base_addr + offset, value,
                                             mirror_error))
                            std::fprintf(stderr,
                                "PM4_SYSTEM_PAGE_MIRROR_FAILED offset=0x%x "
                                "value=0x%08x error=%s\n",
                                offset, value, mirror_error.c_str());
                        else {
                            static std::atomic<uint64_t> log_n{0};
                            if (hotlog_due(log_n))
                                std::fprintf(stderr,
                                    "PM4_SYSTEM_PAGE_MIRROR offset=0x%x "
                                    "value=0x%08x\n", offset, value);
                        }
                    };
                    // rodada15: bloco scratch inteiro 0x578..0x57f ->
                    // descriptor +0..+28. Antes so 0x578/0x57c/0x57d:
                    // o guest (sub_82B167F8) escreve 0x579=1 e espera
                    // WAIT_REG_MEM descriptor+4==1; sem mirror o WAIT
                    // nunca passa e o loading congela (fence atras e
                    // consequencia). write_one: so o ultimo dword vale,
                    // no registrador base.
                    const uint32_t base = packet.register_index;
                    if (base >= 0x578u && base < 0x580u) {
                        if (packet.register_write_one) {
                            if (!packet.payload.empty())
                                mirror((base - 0x578u) * 4u,
                                       packet.payload.back());
                        } else {
                            for (size_t i = 0;
                                 i < packet.payload.size() &&
                                 base + i < 0x580u;
                                 ++i)
                                mirror(uint32_t(base + i - 0x578u) * 4u,
                                       packet.payload[i]);
                        }
                    }
                }
            }
            if (packet.register_write_one) {
                // Bit15: repeated writes to the base register (shader/constant
                // upload path); only the last dword remains visible.
                registers_[packet.register_index] = packet.payload.back();
            } else {
                std::copy(packet.payload.begin(), packet.payload.end(),
                          registers_.get() + packet.register_index);
            }
            // Diag rodada25 (F1_DIAG_RB=1): escritas type0 em RB 0x2000+.
            if (std::getenv("F1_DIAG_RB")) {
                const uint32_t lo = packet.register_index;
                const uint32_t hi = lo + (packet.register_write_one
                                              ? 1u
                                              : uint32_t(packet.payload.size()));
                if ((lo < 0x2010u && hi > 0x2000u) || (lo < 0x231cu && hi > 0x2318u)) {
                    static std::atomic<uint64_t> rb_n{0};
                    const uint64_t n = rb_n.fetch_add(1);
                    if (n < 200 || n % 600 == 0) {
                        std::fprintf(stderr,
                                     "DIAG_RB_WRITE n=%llu reg=0x%04x count=%zu "
                                     "write_one=%d payload:",
                                     (unsigned long long)n, lo,
                                     packet.payload.size(),
                                     packet.register_write_one ? 1 : 0);
                        for (size_t i = 0; i < packet.payload.size() && i < 16; ++i)
                            std::fprintf(stderr, " %08x", packet.payload[i]);
                        std::fprintf(stderr, "\n");
                    }
                }
            }
            // Diag rodada12 (F1_DIAG_VTE=1): escritas type0 em VTE/viewport.
            if (std::getenv("F1_DIAG_VTE")) {
                const uint32_t lo = packet.register_index;
                const uint32_t hi = lo + (packet.register_write_one
                                              ? 1u
                                              : uint32_t(packet.payload.size()));
                if (lo < 0x2207u && hi > 0x210Eu) {
                    static std::atomic<uint64_t> vte_n{0};
                    const uint64_t n = vte_n.fetch_add(1);
                    if (n < 200) {
                        std::fprintf(stderr,
                                     "DIAG_VTE_WRITE n=%llu reg=0x%04x count=%zu "
                                     "write_one=%d payload:",
                                     (unsigned long long)n, lo,
                                     packet.payload.size(),
                                     packet.register_write_one ? 1 : 0);
                        for (size_t i = 0; i < packet.payload.size() && i < 16; ++i)
                            std::fprintf(stderr, " %08x", packet.payload[i]);
                        std::fprintf(stderr, " vte_now=0x%08x\n",
                                     registers_[0x2206]);
                    }
                }
            }
            cursor += count;
        } else if (type == 1) {
            // Type-1 contains two register writes. Reserved address bits are
            // checked rather than silently masked into a different register.
            packet.kind = PacketKind::type1;
            if (((header >> 22) & 0xFFu) != 0) {
                result.code = ParseCode::malformed_type1;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            if (words.size() - cursor < 2) {
                result.code = ParseCode::truncated_payload;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            const uint32_t reg0 = (header >> 0) & 0x7FFu;
            const uint32_t reg1 = (header >> 11) & 0x7FFu;
            if (reg0 >= kRegisterCount || reg1 >= kRegisterCount) {
                result.code = ParseCode::invalid_register_range;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            packet.payload = words.subspan(cursor, 2);
            registers_[reg0] = words[cursor];
            registers_[reg1] = words[cursor + 1];
            cursor += 2;
        } else if (type == 2) {
            packet.kind = PacketKind::type2;
            if (header != 0x80000000u) {
                result.code = ParseCode::unsupported_packet;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
        } else {
            packet.kind = PacketKind::type3;
            const size_t count = ((header >> 16) & 0x3FFFu) + 1;
            packet.opcode = static_cast<uint8_t>((header >> 8) & 0xFFu);
            packet.predicate = (header & 1u) != 0;
            if (count > words.size() - cursor) {
                result.code = ParseCode::truncated_payload;
                result.consumed_dwords = offset;
                result.offending_header = header;
                break;
            }
            packet.payload = words.subspan(cursor, count);
            bool dispatched = false;
            static const bool no_bin_pred =
                std::getenv("F1_NO_BIN_PRED") != nullptr;
            if (packet.predicate &&
                (!predication_result_ ||
                 (!no_bin_pred && (bin_select_ & bin_mask_) == 0))) {
                // rodada21 frente A: pacote predicado com predicacao falsa
                // e pulado pelo CP sem executar, inclusive os opcodes
                // interceptados neste arquivo. Antes so o backend de draw
                // pulava; WAIT_REG_MEM predicado pos-video (0xc0043c01,
                // endereco fora das alocacoes) faultou o worker em seq281.
                static std::atomic<uint64_t> log_n{0};
                if (hotlog_due(log_n)) {
                    std::fprintf(stderr,
                        "PM4_PREDICATED_SKIP opcode=0x%02x bin_mask=0x%llx "
                        "bin_select=0x%llx payload:",
                        packet.opcode, (unsigned long long)bin_mask_,
                        (unsigned long long)bin_select_);
                    for (size_t i = 0; i < packet.payload.size() && i < 8; ++i)
                        std::fprintf(stderr, " %08x", packet.payload[i]);
                    std::fprintf(stderr, "\n");
                }
                dispatched = true;
            } else if (packet.opcode == 0x20) { // PM4_SET_PREDICATION
                // Espelha a semantica do backend de draw (que continua
                // recebendo o pacote p/ manter o estado dele): addr 0 ->
                // verdadeiro; senao le o dword guest e op bit0 inverte
                // (predica em zero). Leitura falhando vale 0, como la.
                if (count >= 2) {
                    const uint32_t address = packet.payload[0] & 0x1FFFFFFFu;
                    const uint32_t op = packet.payload[1];
                    if (!address) {
                        predication_result_ = true;
                    } else {
                        uint32_t value = 0;
                        std::string read_error;
                        if (read_gpu_dword)
                            (void)read_gpu_dword(address, value, read_error);
                        predication_result_ =
                            (op & 1u) ? (value == 0) : (value != 0);
                    }
                    static std::atomic<uint64_t> log_n{0};
                    if (hotlog_due(log_n))
                        std::fprintf(stderr,
                            "PM4_SET_PREDICATION addr=0x%08x op=0x%08x "
                            "result=%d\n",
                            packet.payload[0], packet.payload[1],
                            predication_result_ ? 1 : 0);
                }
                dispatched = dispatch_type3(packet, type3_handler, error);
            } else if (packet.opcode >= 0x60 && packet.opcode <= 0x63 &&
                       !std::getenv("F1_NO_R26_OPCODES")) {
                // SET_BIN_MASK_LO/HI, SET_BIN_SELECT_LO/HI (1 dword).
                // Atualiza o CP e encaminha p/ o backend manter o
                // mesmo estado (ele tambem gateia predicado).
                if (count != 1) {
                    error = "SET_BIN_*_LO/HI requires exactly one payload dword";
                } else {
                    const uint32_t v = packet.payload[0];
                    switch (packet.opcode) {
                        case 0x60: bin_mask_ = (bin_mask_ & 0xFFFFFFFF00000000ull) | v; break;
                        case 0x61: bin_mask_ = (bin_mask_ & 0xFFFFFFFFull) | (uint64_t(v) << 32); break;
                        case 0x62: bin_select_ = (bin_select_ & 0xFFFFFFFF00000000ull) | v; break;
                        default:   bin_select_ = (bin_select_ & 0xFFFFFFFFull) | (uint64_t(v) << 32); break;
                    }
                    dispatched = dispatch_type3(packet, type3_handler, error);
                }
            } else if ((packet.opcode == 0x50 || packet.opcode == 0x51) && !std::getenv("F1_NO_R26_OPCODES")) {
                // SET_BIN_MASK / SET_BIN_SELECT 64-bit: payload hi, lo.
                if (count != 2) {
                    error = "SET_BIN_MASK/SELECT requires exactly two payload dwords";
                } else {
                    const uint64_t v = (uint64_t(packet.payload[0]) << 32) |
                                       packet.payload[1];
                    if (packet.opcode == 0x50) bin_mask_ = v;
                    else bin_select_ = v;
                    dispatched = dispatch_type3(packet, type3_handler, error);
                }
            } else if ((packet.opcode == 0x46) && !std::getenv("F1_NO_R26_OPCODES")) { // PM4_EVENT_WRITE
                // Initiator (CACHE_FLUSH=6, TILE_FLUSH=15,
                // SCREEN_EXT_INIT=25...): writeback em
                // VGT_EVENT_INITIATOR (0x21F9), sem escrita em memoria
                // (Xenia). Cache flush nao invalida nada aqui: textura
                // e validada por hash a cada draw no backend.
                if (count < 1) {
                    error = "EVENT_WRITE requires an initiator dword";
                } else {
                    registers_[0x21F9u] = packet.payload[0] & 0x3Fu;
                    dispatched = true;
                }
            } else if ((packet.opcode == 0x5A) && !std::getenv("F1_NO_R26_OPCODES")) { // PM4_EVENT_WRITE_EXT
                // Screen extent report: D3D le os extents do draw
                // anterior p/ montar bin masks do predicated tiling.
                // Sem escrever, o guest lia lixo/zero. Xenia escreve
                // extent fullscreen falso: 6x u16 BE em unidades de
                // 8px [minx,maxx,miny,maxy,minz,maxz] =
                // [0,8192/8,0,8192/8,0,1], endereco endian 8in16.
                if (count != 2) {
                    error = "EVENT_WRITE_EXT requires exactly two payload dwords";
                } else if (!write_gpu_dword) {
                    error = "EVENT_WRITE_EXT guest writer is not connected";
                } else {
                    registers_[0x21F9u] = packet.payload[0] & 0x3Fu;
                    const uint32_t address = packet.payload[1] & ~3u;
                    // Dwords BE que o guest le: (0<<16)|1024 etc.
                    // write_gpu_dword grava via write_be32 (valor =
                    // dword BE logico); nao aplicar swap_gpu_word.
                    static constexpr uint32_t kExtents[3] = {
                        0x00000400u, 0x00000400u, 0x00000001u};
                    dispatched = true;
                    static const bool no_ext =
                        std::getenv("F1_NO_EVENT_EXT") != nullptr;
                    for (uint32_t i = 0; !no_ext && i < 3; ++i) {
                        if (!write_gpu_dword(address + i * 4u, kExtents[i],
                                             error)) {
                            dispatched = skip_untracked_packet(
                                "EVENT_WRITE_EXT", address, error);
                            break;
                        }
                    }
                }
            } else if ((packet.opcode == 0x45) && !std::getenv("F1_NO_R26_OPCODES")) { // PM4_COND_WRITE
                // wait_info, poll_reg/addr, ref, mask, write_reg/addr,
                // write_data (Xenia). wait_info bit4: poll em memoria;
                // bit8: escrita em memoria; low3: comparacao (7=sempre).
                // No F1: gamma LUT (poll DC_LUT_30_COLOR 0x1925 sempre,
                // escreve DC_LUT_RW_INDEX 0x1922 = n).
                if (count != 6) {
                    error = "COND_WRITE requires exactly six payload dwords";
                } else {
                    const uint32_t wait_info = packet.payload[0];
                    const uint32_t poll = packet.payload[1];
                    const uint32_t ref = packet.payload[2];
                    const uint32_t mask = packet.payload[3];
                    const uint32_t write_at = packet.payload[4];
                    const uint32_t write_data = packet.payload[5];
                    uint32_t value = 0;
                    bool have_value = true;
                    if (wait_info & 0x10u) {
                        if (!read_gpu_dword ||
                            !read_gpu_dword(poll, value, error)) {
                            dispatched = skip_untracked_packet(
                                "COND_WRITE", poll, error);
                            have_value = false;
                        }
                    } else if (poll < kRegisterCount) {
                        value = registers_[poll];
                    } else {
                        // Rodada27: poll fora da janela de regs nao
                        // pode faultar o worker (exit78 e3); valor 0
                        // e segue a comparacao/escrita.
                        std::fprintf(stderr, "PM4_COND_WRITE poll reg fora de range: %u wait_info=%u\n", poll, wait_info);
                        value = 0;
                    }
                    if (have_value) {
                        const uint32_t masked = value & mask;
                        bool matched = false;
                        switch (wait_info & 7u) {
                            case 1: matched = masked < ref; break;
                            case 2: matched = masked <= ref; break;
                            case 3: matched = masked == ref; break;
                            case 4: matched = masked != ref; break;
                            case 5: matched = masked >= ref; break;
                            case 6: matched = masked > ref; break;
                            case 7: matched = true; break;
                            default: matched = false; break;
                        }
                        dispatched = true;
                        if (matched) {
                            if (wait_info & 0x100u) {
                                if (!write_gpu_dword) {
                                    error = "COND_WRITE guest writer is not connected";
                                    dispatched = false;
                                } else {
                                    const uint32_t v = swap_gpu_word(
                                        write_data, write_at & 3u);
                                    if (!write_gpu_dword(write_at, v, error))
                                        dispatched = skip_untracked_packet(
                                            "COND_WRITE", write_at, error);
                                }
                            } else if (write_at < kRegisterCount) {
                                registers_[write_at] = write_data;
                            } else {
                                std::fprintf(stderr, "PM4_COND_WRITE write reg fora de range: %u\n", write_at);
                            }
                        }
                    }
                }
            } else if (packet.opcode == 0x21) { // PM4_REG_RMW
                if (count != 3) {
                    error = "REG_RMW requires exactly three payload dwords";
                } else {
                    const uint32_t info = packet.payload[0];
                    const uint32_t destination = info & 0x1FFFu;
                    const uint32_t and_operand = (info & 0x80000000u)
                        ? registers_[packet.payload[1] & 0x1FFFu]
                        : packet.payload[1];
                    const uint32_t or_operand = (info & 0x40000000u)
                        ? registers_[packet.payload[2] & 0x1FFFu]
                        : packet.payload[2];
                    registers_[destination] =
                        (registers_[destination] & and_operand) | or_operand;
                    dispatched = true;
                }
            } else if (packet.opcode == 0x3B) { // PM4_INVALIDATE_STATE
                if (count != 1) {
                    error = "INVALIDATE_STATE requires exactly one payload dword";
                } else {
                    // v193 integração: o CP não tem cache de estado, mas o
                    // DrawBackend tem overlay de SET_CONSTANT — encaminha p/
                    // o handler limpar o overlay (invalidate_overlay()).
                    dispatched = true;
                    if (type3_handler) {
                        std::string handler_error;
                        dispatched = type3_handler(packet, handler_error);
                        if (!dispatched) error = handler_error;
                    }
                }
            } else if (packet.opcode == 0x58) { // PM4_EVENT_WRITE_SHD
                if (count != 3) {
                    error = "EVENT_WRITE_SHD requires exactly three payload dwords";
                } else if (!write_gpu_dword) {
                    error = "EVENT_WRITE_SHD guest physical-memory writer is not connected";
                } else {
                    const uint32_t initiator = packet.payload[0];
                    const uint32_t address = packet.payload[1];
                    {
                        static std::atomic<uint64_t> log_n{0};
                        if (hotlog_due(log_n))
                            std::fprintf(stderr,
                                         "PM4_EVENT_WRITE_SHD initiator=0x%08x "
                                         "address=0x%08x payload2=0x%08x\n",
                                         initiator, address,
                                         packet.payload[2]);
                    }
                    if (initiator & 0x80000000u) {
                        // v193 integração: fronteira de frame. Notifica o
                        // handler (próximo draw limpa o host RT) e escreve um
                        // contador monotônico no guest p/ o título não travar
                        // esperando apresentação. Aproximação documentada:
                        // não é sincronizado com vsync/present real.
                        if (type3_handler) {
                            std::string handler_error;
                            if (!type3_handler(packet, handler_error)) {
                                error = handler_error;
                            }
                        }
                        if (error.empty()) {
                            const uint32_t counter = ++presentation_counter_;
                            const uint32_t value =
                                swap_gpu_word(counter, address & 3u);
                            if (!write_gpu_dword(address, value, error)) {
                                dispatched = skip_untracked_packet(
                                    "EVENT_WRITE_SHD", address, error);
                            } else {
                                registers_[0x21F9u] = initiator & 0x3Fu;
                                dispatched = true;
                            }
                        }
                    } else {
                        const uint32_t value = swap_gpu_word(packet.payload[2],
                                                              address & 3u);
                        if (!write_gpu_dword(address, value, error)) {
                            dispatched = skip_untracked_packet(
                                "EVENT_WRITE_SHD", address, error);
                        } else {
                            registers_[0x21F9u] = initiator & 0x3Fu;
                            dispatched = true;
                        }
                    }
                }
            } else if (packet.opcode == kOpcodeRegToMem) { // PM4_REG_TO_MEM
                if (count != 2) {
                    error = "REG_TO_MEM requires exactly two payload dwords";
                } else if (!write_gpu_dword) {
                    error = "REG_TO_MEM guest physical-memory writer is not connected";
                } else {
                    const uint32_t source_register = packet.payload[0];
                    const uint32_t encoded_address = packet.payload[1];
                    if (source_register >= kRegisterCount) {
                        error = "REG_TO_MEM source register is out of range";
                    } else {
                        const uint32_t value = swap_gpu_word(
                            registers_[source_register], encoded_address & 3u);
                        if (!write_gpu_dword(encoded_address, value, error)) {
                            dispatched = skip_untracked_packet(
                                "REG_TO_MEM", encoded_address, error);
                        } else {
                            dispatched = true;
                        }
                    }
                }
            } else if (packet.opcode == kOpcodeMemWrite) { // PM4_MEM_WRITE
                if (count < 2) {
                    error = "MEM_WRITE requires an address and at least one data dword";
                } else if (!write_gpu_dword) {
                    error = "MEM_WRITE guest physical-memory writer is not connected";
                } else {
                    const uint32_t encoded_address = packet.payload[0];
                    const uint32_t base_address = encoded_address & ~3u;
                    const uint64_t last_address = uint64_t(base_address) +
                        uint64_t(count - 2u) * sizeof(uint32_t);
                    if (last_address > UINT32_MAX - 3u) {
                        error = "MEM_WRITE address range overflows guest physical memory";
                    } else {
                        dispatched = true;
                        for (size_t i = 1; i < count; ++i) {
                            const uint32_t address = base_address +
                                static_cast<uint32_t>((i - 1u) * sizeof(uint32_t));
                            const uint32_t value = swap_gpu_word(packet.payload[i],
                                                                 encoded_address & 3u);
                            if (!write_gpu_dword(address | (encoded_address & 3u), value, error)) {
                                dispatched = skip_untracked_packet(
                                    "MEM_WRITE", address, error);
                                break;
                            }
                        }
                    }
                }
            } else if (packet.opcode == 0x3C) { // PM4_WAIT_REG_MEM
                if (count != 5) {
                    error = "WAIT_REG_MEM requires exactly five payload dwords";
                } else {
                    const uint32_t wait_info = packet.payload[0];
                    const uint32_t poll_addr = packet.payload[1];
                    const uint32_t reference = packet.payload[2];
                    const uint32_t mask = packet.payload[3];
                    const bool memory = (wait_info & 0x10u) != 0;
                    {
                        static std::atomic<uint64_t> log_n{0};
                        if (hotlog_due(log_n))
                            std::fprintf(stderr,
                                "PM4_WAIT_REG_MEM info=0x%08x addr=0x%08x reference=0x%08x mask=0x%08x wait=0x%08x\n",
                                wait_info, poll_addr, reference, mask,
                                packet.payload[4]);
                    }
                    if (!memory && poll_addr >= kRegisterCount) {
                        error = "WAIT_REG_MEM register index is out of range";
                    } else if (memory && !read_gpu_dword) {
                        error = "WAIT_REG_MEM memory reader is not connected";
                    } else {
                        const uint32_t wait = packet.payload[4];
                        // rodada16 integrador: WAIT no descriptor do
                        // system command buffer e flush-check do scratch
                        // (regs 0x578..0x57f -> descriptor +0..+28). O
                        // mirror do type0 ja escreveu, mas o descriptor
                        // pode ter sido sobrescrito depois (handler guest
                        // atrasado: +20=0x100 stale vs referencia 0x264,
                        // stall attract swaps~204-299). Se o reg scratch
                        // correspondente ja vale a referencia, re-espelha
                        // so esse offset antes do poll. WAIT +0==0 nao e
                        // afetado (scratch 0x578=4 != 0: quem limpa e o
                        // handler, como no HW).
                        if (memory && (wait_info & 7u) == 3u) {
                            const uint32_t page =
                                system_page_physical_.load(
                                    std::memory_order_relaxed);
                            const uint32_t addr = poll_addr & ~3u;
                            uint32_t offset = 0x20u;
                            if (page && addr >= page && addr < page + 0x20u)
                                offset = addr - page;
                            else if (page >= 0x1000u &&
                                     addr >= page - 0x1000u &&
                                     addr < page - 0x1000u + 0x20u)
                                offset = addr - (page - 0x1000u);
                            // Callback/contexto (+16/+20): a referencia do
                            // WAIT e o valor que o mirror scratch teria
                            // escrito p/ este comando; descriptor stale
                            // (0x100/0x0badf00d, handler atrasado/segmento
                            // reusado) e restaurado p/ o interrupt seguinte
                            // ler callback/contexto certos. Pular o WAIT
                            // sem restaurar crashou o handler (callback
                            // 0x0badf00d, guest fault pc=0, run5).
                            if (write_gpu_dword && offset < 0x20u &&
                                (offset & 3u) == 0 &&
                                (registers_[0x578u + offset / 4u] ==
                                     reference ||
                                 offset == 0x10u || offset == 0x14u)) {
                                std::string mirror_error;
                                if (write_gpu_dword(page + offset, reference,
                                                    mirror_error)) {
                                    static std::atomic<uint64_t> log_n{0};
                                    if (hotlog_due(log_n))
                                        std::fprintf(stderr,
                                            "PM4_WAIT_SCRATCH_REMIRROR "
                                            "offset=0x%x value=0x%08x\n",
                                            offset, reference);
                                }
                            }
                        }
                        // r49 frente C: WAIT eq com bits da referencia
                        // fora da mascara e insatisfazivel por construcao
                        // ((value & mask) == reference nunca casa):
                        // snapshot IB de geracao mista (mask = proximo
                        // pacote type0 0x1844, plateau fence~224x
                        // swap~175 sem restore). Deadlock garantido do
                        // worker; pula nomeado como pacote stale.
                        // Default ON (integrador r49); rollback
                        // F1_R49C_WAIT_UNSAT=0 = legado (deadlock).
                        static const bool r49c_wait_unsat = [] {
                            const char* e =
                                std::getenv("F1_R49C_WAIT_UNSAT");
                            return !e || std::strcmp(e, "0") != 0;
                        }();
                        if (r49c_wait_unsat &&
                            (wait_info & 7u) == 3u &&
                            (reference & ~mask) != 0) {
                            static std::atomic<uint64_t> unsat_n{0};
                            const uint64_t n = unsat_n.fetch_add(
                                1, std::memory_order_relaxed) + 1;
                            std::fprintf(stderr,
                                "PM4_WAIT_UNSAT_SKIPPED n=%llu "
                                "addr=0x%08x reference=0x%08x "
                                "mask=0x%08x wait=0x%08x\n",
                                (unsigned long long)n, poll_addr,
                                reference, mask, wait);
                            dispatched = true;
                        } else {
                        // v194: timeout RENOVAVEL (antes: 30 s -> erro ->
                        // worker faulted permanente -> guest _Exit(78) no
                        // MMIO). Fence que o CPU guest ainda vai escrever
                        // (outra thread) ou que depende de progresso fora
                        // do ring nao pode matar o processo; log nomeado a
                        // cada 5 s e continua esperando. Tradeoff: shutdown
                        // com WAIT travado espera o join do worker.
                        const auto wait_start =
                            std::chrono::steady_clock::now();
                        // Rodada22 frente B: polls por WAIT (latencia do
                        // sleep vs produtor lento) sob F1_DIAG_TIMING.
                        uint64_t diag_polls = 0;
                        auto next_log = wait_start + std::chrono::seconds(5);
                        for (;;) {
                            uint32_t value = 0;
                            if (memory) {
                                if (!read_gpu_dword(poll_addr, value, error)) {
                                    // rodada21: WAIT stale/untracked pula
                                    // com contexto (fault seq281 era este
                                    // caminho, header 0xc0043c01).
                                    char context[192];
                                    std::snprintf(context, sizeof(context),
                                        "%s [info=0x%08x reference=0x%08x "
                                        "mask=0x%08x predicate=%d "
                                        "predication=%d]",
                                        error.c_str(), wait_info, reference,
                                        mask, packet.predicate ? 1 : 0,
                                        predication_result_ ? 1 : 0);
                                    error = context;
                                    dispatched = skip_untracked_packet(
                                        "WAIT_REG_MEM", poll_addr, error);
                                    break;
                                }
                            } else {
                                value = registers_[poll_addr];
                            }
                            const uint32_t masked = value & mask;
                            bool matched = false;
                            switch (wait_info & 7u) {
                                case 0: matched = false; break;
                                case 1: matched = masked < reference; break;
                                case 2: matched = masked <= reference; break;
                                case 3: matched = masked == reference; break;
                                case 4: matched = masked != reference; break;
                                case 5: matched = masked >= reference; break;
                                case 6: matched = masked > reference; break;
                                case 7: matched = true; break;
                            }
                            if (matched) {
                                dispatched = true;
                                // Rodada37 diag: WAITs que dormem
                                // ~16ms (pkt60 17,9s/1100 slept na
                                // base r37) — quem quantiza: endereco/
                                // referencia/info dos WAITs longos.
                                if (diag_polls) {
                                    const int64_t waited_ms =
                                        std::chrono::duration_cast<
                                            std::chrono::milliseconds>(
                                            std::chrono::steady_clock::
                                                now() -
                                            wait_start)
                                            .count();
                                    if (waited_ms >= 2) {
                                        static std::atomic<uint64_t>
                                            long_n{0};
                                        const uint64_t n =
                                            long_n.fetch_add(
                                                1,
                                                std::memory_order_relaxed) +
                                            1;
                                        if (n < 40 || n % 200 == 0)
                                            std::fprintf(
                                                stderr,
                                                "WAIT_LONG n=%llu ms=%lld "
                                                "polls=%llu mem=%d "
                                                "addr=0x%08x ref=0x%08x "
                                                "mask=0x%08x info=0x%08x "
                                                "wait=0x%08x\n",
                                                static_cast<unsigned long long>(n),
                                                static_cast<long long>(waited_ms),
                                                static_cast<unsigned long long>(diag_polls),
                                                memory ? 1 : 0, poll_addr,
                                                reference, mask, wait_info,
                                                wait);
                                    }
                                }
                                if (diag_timing) {
                                    static uint64_t w_n = 0, w_polls = 0,
                                                    w_slept = 0;
                                    ++w_n;
                                    w_polls += diag_polls + 1;
                                    if (diag_polls) ++w_slept;
                                    if (w_n % 2000 == 0)
                                        std::fprintf(stderr,
                                            "DIAG_TIMING_WAIT n=%llu "
                                            "polls=%llu slept=%llu\n",
                                            (unsigned long long)w_n,
                                            (unsigned long long)w_polls,
                                            (unsigned long long)w_slept);
                                }
                                break;
                            }
                            ++diag_polls;
                            const auto now = std::chrono::steady_clock::now();
                            if (now >= next_log) {
                                std::fprintf(stderr,
                                    "PM4_WAIT_REG_MEM_PENDING %s=0x%08x "
                                    "value=0x%08x mask=0x%08x reference=0x%08x "
                                    "compare=%u elapsed_s=%lld (timeout "
                                    "renovavel, guest continua)\n",
                                    memory ? "mem" : "reg", poll_addr, value,
                                    mask, reference, wait_info & 7u,
                                    static_cast<long long>(
                                        std::chrono::duration_cast<
                                            std::chrono::seconds>(
                                            now - wait_start).count()));
                                std::fflush(stderr);
                                next_log = now + std::chrono::seconds(5);
                            }
                            // Rodada22 frente B: sleep do poll capado a
                            // 100us (F1_WAIT_POLL_US sobrescreve; 1000 =
                            // ~legado). Medido VM A/B mesmo binario 45s
                            // x2 pares: cap100 sequence 153/170 vs legado
                            // 142/144, draws sink +25/+66%. So 13% dos
                            // WAIT dormem, mas dormir 1ms cheio quantiza
                            // a deteccao da fence do produtor guest e
                            // serializa worker->guest->worker. Custo:
                            // ~2,6k polls/s VM, desprezivel.
                            static const uint32_t poll_cap_us = [] {
                                const char* e =
                                    std::getenv("F1_WAIT_POLL_US");
                                return e ? uint32_t(std::atol(e)) : 100u;
                            }();
                            // Rodada36: spin-yield curto antes de dormir.
                            // Medido r35: 1269 WAITs dormem ~100 polls
                            // cada (pkt60=19,8s/150s); dormir 100us
                            // quantiza a deteccao da fence do produtor.
                            // Nos primeiros F1_R36_WAIT_SPIN_US so
                            // yield; depois o sleep capado. Default 0:
                            // A/B VM r36 nao isolou ganho e spin le a
                            // memoria guest competindo com o produtor.
                            static const uint32_t spin_us = [] {
                                const char* e =
                                    std::getenv("F1_R36_WAIT_SPIN_US");
                                return e ? uint32_t(std::atol(e)) : 0u;
                            }();
                            if (spin_us &&
                                std::chrono::duration_cast<
                                    std::chrono::microseconds>(
                                    now - wait_start)
                                        .count() <
                                    int64_t(spin_us)) {
                                std::this_thread::yield();
                                continue;
                            }
                            uint32_t sleep_us =
                                wait >= 0x100u
                                    ? std::min<uint32_t>(wait / 0x100u,
                                                         16u) *
                                          1000u
                                    : 100u;
                            if (poll_cap_us && sleep_us > poll_cap_us)
                                sleep_us = poll_cap_us;
                            std::this_thread::sleep_for(
                                std::chrono::microseconds(sleep_us));
                        }
                        }  // r49c else (poll legado)
                    }
                }
            } else {
                dispatched = dispatch_type3(packet, type3_handler, error);
            }
            if (!dispatched) {
                result.code = ParseCode::unsupported_packet;
                result.consumed_dwords = offset;
                result.offending_header = header;
                result.error = std::move(error);
                break;
            }
            cursor += count;
        }
        ++result.packet_count;
        ++packets_processed_;
        if (diag_timing) {
            const uint32_t key =
                type == 3 ? packet.opcode : 256u + type;
            pkt_ns[key] += uint64_t(
                std::chrono::duration_cast<std::chrono::nanoseconds>(
                    std::chrono::steady_clock::now() - pkt_t0)
                    .count());
            ++pkt_n[key];
            if (++pkt_total % 100000 == 0) {
                for (uint32_t k = 0; k < 259; ++k) {
                    if (!pkt_n[k]) continue;
                    std::fprintf(stderr,
                        "DIAG_TIMING_PKT key=%u n=%llu ms=%llu\n", k,
                        (unsigned long long)pkt_n[k],
                        (unsigned long long)(pkt_ns[k] / 1000000));
                }
            }
        }
    }
    if (result.code == ParseCode::complete) result.consumed_dwords = cursor;
    return result;
}

}  // namespace xenos_vk
