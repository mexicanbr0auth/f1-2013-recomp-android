#pragma once

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <vector>
#include <memory>
#include <span>
#include <string>

namespace xenos_vk {

enum class PacketKind : uint8_t { type0, type1, type2, type3 };

struct PacketView {
    PacketKind kind{};
    uint8_t opcode{};
    uint16_t register_index{};
    bool register_write_one{};  // type-0 bit15: all payload dwords target register_index
    bool predicate{};
    std::span<const uint32_t> payload{};
    size_t dword_offset{};
};

enum class ParseCode : uint8_t {
    complete,
    empty,
    out_of_memory,
    truncated_header,
    truncated_payload,
    malformed_type1,
    invalid_register_range,
    unsupported_packet,
};

struct ParseResult {
    ParseCode code{ParseCode::complete};
    size_t consumed_dwords{};
    size_t packet_count{};
    uint32_t offending_header{};
    std::string error;
};

struct FramePrefixResult {
    ParseCode code{ParseCode::complete};
    size_t complete_dwords{};
    size_t packet_count{};
    uint32_t offending_header{};
};

// Finds the longest prefix ending on a full packet boundary without mutating
// GPU state. This lets the CPU snapshot only complete packets for the worker.
FramePrefixResult frame_complete_pm4_prefix(std::span<const uint32_t> dwords);

// A bounded CPU-side PM4 packet framer and register file. It intentionally
// rejects packet opcodes whose semantics are not implemented by this backend.
class CommandProcessor {
public:
    static constexpr uint32_t kRegisterCount = 0x50000;
    static constexpr uint8_t kOpcodeNop = 0x10;
    static constexpr uint8_t kOpcodeDrawIndx = 0x22;
    static constexpr uint8_t kOpcodeDrawIndxBin = 0x34;
    static constexpr uint8_t kOpcodeDrawIndx2Bin = 0x35;
    static constexpr uint8_t kOpcodeDrawIndx2 = 0x36;
    static constexpr uint8_t kOpcodeMemWrite = 0x3D;
    static constexpr uint8_t kOpcodeRegToMem = 0x3E;

    using PacketHandler = std::function<bool(const PacketView&, std::string&)>;
    using ReadIndirectBufferDwords = std::function<bool(
        uint32_t gpu_address, uint32_t dword_count,
        std::vector<uint32_t>& output, std::string& error)>;
    using ReadGpuDword = std::function<bool(uint32_t gpu_address,
                                            uint32_t& value,
                                            std::string& error)>;
    using WriteGpuDword = std::function<bool(uint32_t gpu_address,
                                             uint32_t value,
                                             std::string& error)>;

    CommandProcessor();
    ParseResult process(std::span<const uint32_t> dwords,
                        const PacketHandler& type3_handler = {},
                        const ReadGpuDword& read_gpu_dword = {},
                        const WriteGpuDword& write_gpu_dword = {});

    // rodada10: pagina fisica do system command buffer (identifier-8).
    // Escrita type0 nos regs 0x578/0x57c espelha p/ essa pagina (handshake
    // de interrupt do D3D guest: +0 comando, +16 callback, +20 contexto),
    // que o WAIT_REG_MEM seguinte le de volta.
    void set_system_command_buffer_page(uint32_t physical) noexcept {
        system_page_physical_.store(physical, std::memory_order_relaxed);
    }
    uint32_t read_register(uint32_t index) const noexcept;
    // Rodada53 frente B: bulk direto no register file (sem call por
    // registrador). Mesmo contrato do read_register (handler thread).
    void read_registers_bulk(std::span<const uint32_t> indices,
                             std::span<uint32_t> out) const noexcept {
        if (!registers_) {
            for (uint32_t& v : out) v = 0;
            return;
        }
        for (size_t i = 0; i < indices.size(); ++i)
            out[i] = indices[i] < kRegisterCount ? registers_[indices[i]]
                                                  : 0;
    }
    bool write_register(uint32_t index, uint32_t value) noexcept;
    void reset() noexcept;
    uint64_t packets_processed() const noexcept { return packets_processed_; }

private:
    bool dispatch_type3(const PacketView&, const PacketHandler&, std::string&);
    std::unique_ptr<uint32_t[]> registers_;
    uint64_t packets_processed_{};
    // v193 integração: contador de apresentação EVENT_WRITE_SHD (bit31).
    uint32_t presentation_counter_{};
    // rodada21 frente A: resultado do SET_PREDICATION (0x20) no CP.
    // O backend de draw ja pulava pacote predicado com predicacao falsa,
    // mas os opcodes interceptados aqui (WAIT_REG_MEM/EVENT_WRITE_SHD/
    // REG_RMW/MEM_WRITE/REG_TO_MEM) executavam sempre: pos-video um
    // WAIT_REG_MEM predicado (header 0xc0043c01) com endereco fora das
    // alocacoes faultou o worker (seq281, exit78). CP real pula o pacote
    // inteiro quando a predicacao e falsa.
    bool predication_result_{true};
    // Rodada26: predicacao real do Xenos e binaria por tile
    // (predicated tiling): pacote type3 com bit0 so executa se
    // (bin_select & bin_mask) != 0 (Xenia command_processor.cc).
    // SET_BIN_MASK/SELECT_LO/HI = 0x60..0x63, SET_BIN_MASK/SELECT
    // (64-bit, hi depois lo no payload) = 0x50/0x51. Init Xenia:
    // mask=select=0xFFFFFFFF. Antes ignorado: predicado sempre
    // rodava (todas as bandas desenhavam tudo).
    uint64_t bin_mask_{0xFFFFFFFFull};
    uint64_t bin_select_{0xFFFFFFFFull};
    std::atomic<uint32_t> system_page_physical_{0};
};

// PFP-style software expansion of PM4_INDIRECT_BUFFER/PFD before publishing
// an immutable command snapshot. The reader runs synchronously on the WPTR
// producer, so the GPU worker never touches mutable guest memory.
bool expand_indirect_buffers(
    std::span<const uint32_t> input,
    const CommandProcessor::ReadIndirectBufferDwords& read_indirect,
    std::vector<uint32_t>& output, std::string& error);

}  // namespace xenos_vk
