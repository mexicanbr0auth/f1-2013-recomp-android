// pm4_replay — offline replay of the captured F1 2013 PM4 logs (v190/v191)
// against the CURRENT renderer parser (xenos-vulkan/src/pm4.cpp).
// Does not modify the renderer; links it read-only.
//
// What the logs actually contain (verified by reading them):
//   * Ring buffer: RAW dwords (CP_RB_DWORD[i]=...) for both WPTR snapshots
//     (22 then 25 dwords). Fully replayable byte-for-byte.
//   * Indirect buffers: only packet framing metadata (PM4_IB_PACKET:
//     type / register masked to 15 bits / opcode / payload count / offset),
//     EXCEPT the two truncated IBs, which also dump the first 16 raw dwords
//     and the raw tail (PM4_IB_FRAMING). IB payload values are NOT in the log.
// Therefore this tool does three honestly-labelled tiers:
//   A) raw ring replay through CommandProcessor::process (exact dwords);
//   B) IB framing replay: headers re-synthesized from metadata (+ raw
//      first/tail spliced where present), payload zero-filled, checked with
//      frame_complete_pm4_prefix against the logged offsets/counts/truncation;
//   C) IB process() replay only where zero payload cannot change control
//      flow (no WAIT_REG_MEM); semantics of payloads are NOT validated.
// Plus a synthetic type-0 bit15 regression and a real-header bit15 check:
// the raw dump of IB 0x1ce0d620 shows header 0x00078d00 (reg 0x0d00,
// payload 8, bit15=1) which the PM4_IB_PACKET line masks to reg=0x0d00.
//
// Future raw captures:  pm4_replay --raw stream.u32le
//   feeds LE dwords to CommandProcessor with a recording type-3 handler and
//   a stub guest memory, prints packet/opcode histogram and any DRAW_INDX.
//
// Exit code 0 iff every check passes.

#include "xenos_vk/pm4.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <map>
#include <string>
#include <vector>

namespace {

int g_failures = 0;
void check(bool ok, const std::string& what) {
    std::printf("%s %s\n", ok ? "PASS" : "FAIL", what.c_str());
    if (!ok) ++g_failures;
}

struct PacketMeta {
    int index = -1, offset = -1, type = -1, payload = -1, available = -1;
    uint32_t reg = 0, header = 0;
    int opcode = -1;
    bool truncated = false;
};
struct Ib {
    uint32_t gpu = 0;
    int dwords = 0;
    std::vector<PacketMeta> packets;
    bool has_framing = false;
    int framing_code = -1, framing_complete = -1, framing_total = -1,
        framing_tail = -1;
    uint32_t framing_header = 0;
    std::vector<uint32_t> first_raw, tail_raw;
};
struct Capture {
    std::vector<uint32_t> wptrs;
    std::vector<std::vector<uint32_t>> rings;
    std::vector<Ib> ibs;
};

std::vector<uint32_t> parse_word_list(const std::string& s) {
    std::vector<uint32_t> out;
    const char* p = s.c_str();
    while (*p) {
        while (*p == ' ') ++p;
        if (!*p) break;
        char* end = nullptr;
        out.push_back(static_cast<uint32_t>(std::strtoul(p, &end, 16)));
        if (end == p) break;
        p = end;
    }
    return out;
}

Capture parse_log(const std::string& path) {
    Capture cap;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        unsigned a = 0, b = 0;
        int idx = 0, off = 0, type = 0, payload = 0, avail = 0;
        if (std::sscanf(line.c_str(),
                        "CP_RB_WPTR guest=%*x bytes=%*x wptr=0x%x", &a) == 1) {
            cap.wptrs.push_back(a);
            cap.rings.emplace_back();
        } else if (std::sscanf(line.c_str(), "CP_RB_DWORD[%d]=0x%x", &idx,
                               &a) == 2) {
            auto& ring = cap.rings.back();
            if (static_cast<int>(ring.size()) <= idx) ring.resize(idx + 1, 0);
            ring[idx] = a;
        } else if (std::sscanf(line.c_str(),
                               "PM4_IB gpu=0x%x guest=%*x dwords=%d", &a,
                               &idx) == 2) {
            Ib ib;
            ib.gpu = a;
            ib.dwords = idx;
            cap.ibs.push_back(std::move(ib));
        } else if (std::sscanf(line.c_str(),
                               "PM4_IB_PACKET gpu=%*x index=%d offset=%d "
                               "type=%d reg=0x%x payload=%d",
                               &idx, &off, &type, &a, &payload) == 5) {
            PacketMeta m;
            m.index = idx; m.offset = off; m.type = type; m.reg = a;
            m.payload = payload;
            cap.ibs.back().packets.push_back(m);
        } else if (std::sscanf(line.c_str(),
                               "PM4_IB_PACKET gpu=%*x index=%d offset=%d "
                               "type=%d opcode=0x%x payload=%d",
                               &idx, &off, &type, &a, &payload) == 5) {
            PacketMeta m;
            m.index = idx; m.offset = off; m.type = type;
            m.opcode = static_cast<int>(a); m.payload = payload;
            cap.ibs.back().packets.push_back(m);
        } else if (std::sscanf(line.c_str(),
                               "PM4_IB_PACKET gpu=%*x index=%d offset=%d "
                               "type=%d truncated header=0x%x payload=%d "
                               "available=%d",
                               &idx, &off, &type, &a, &payload, &avail) == 6) {
            PacketMeta m;
            m.index = idx; m.offset = off; m.type = type; m.header = a;
            m.payload = payload; m.available = avail; m.truncated = true;
            cap.ibs.back().packets.push_back(m);
        } else if (line.rfind("PM4_IB_FRAMING", 0) == 0) {
            Ib& ib = cap.ibs.back();
            int code = 0, complete = 0, total = 0, tail = 0;
            unsigned hdr = 0;
            std::sscanf(line.c_str(),
                        "PM4_IB_FRAMING code=%d complete=%d total=%d tail=%d "
                        "header=0x%x",
                        &code, &complete, &total, &tail, &hdr);
            ib.has_framing = true;
            ib.framing_code = code; ib.framing_complete = complete;
            ib.framing_total = total; ib.framing_tail = tail;
            ib.framing_header = hdr;
            const size_t fpos = line.find("first: ");
            const size_t tpos = line.find(" tail_words: ");
            if (fpos != std::string::npos && tpos != std::string::npos) {
                ib.first_raw = parse_word_list(
                    line.substr(fpos + 7, tpos - (fpos + 7)));
                ib.tail_raw = parse_word_list(line.substr(tpos + 13));
            }
            (void)b;
        }
    }
    return cap;
}

uint32_t synth_header(const PacketMeta& m) {
    if (m.truncated) return m.header;
    if (m.type == 0)
        return (static_cast<uint32_t>(m.payload - 1) << 16) | (m.reg & 0x7FFFu);
    // type 3; predicate bit is not in the log, assumed 0 (labelled in report)
    return 0xC0000000u | (static_cast<uint32_t>(m.payload - 1) << 16) |
           (static_cast<uint32_t>(m.opcode) << 8);
}

// Reconstructed IB stream: synthesized headers, zero payload, raw first/tail
// spliced where the log dumped them.
std::vector<uint32_t> reconstruct(const Ib& ib) {
    std::vector<uint32_t> s(static_cast<size_t>(ib.dwords), 0);
    for (const auto& m : ib.packets)
        if (m.offset < ib.dwords) s[m.offset] = synth_header(m);
    for (size_t i = 0; i < ib.first_raw.size() && i < s.size(); ++i)
        s[i] = ib.first_raw[i];
    if (ib.has_framing)
        for (size_t i = 0; i < ib.tail_raw.size(); ++i) {
            const size_t pos = static_cast<size_t>(ib.framing_complete) + i;
            if (pos < s.size()) s[pos] = ib.tail_raw[i];
        }
    return s;
}

bool same_capture(const Capture& x, const Capture& y) {
    if (x.wptrs != y.wptrs || x.rings != y.rings ||
        x.ibs.size() != y.ibs.size())
        return false;
    for (size_t i = 0; i < x.ibs.size(); ++i) {
        const Ib& a = x.ibs[i];
        const Ib& b = y.ibs[i];
        if (a.gpu != b.gpu || a.dwords != b.dwords ||
            a.packets.size() != b.packets.size() ||
            a.first_raw != b.first_raw || a.tail_raw != b.tail_raw)
            return false;
        for (size_t j = 0; j < a.packets.size(); ++j) {
            const PacketMeta& p = a.packets[j];
            const PacketMeta& q = b.packets[j];
            if (p.offset != q.offset || p.type != q.type || p.reg != q.reg ||
                p.opcode != q.opcode || p.payload != q.payload ||
                p.truncated != q.truncated)
                return false;
        }
    }
    return true;
}

int replay_raw_file(const char* path) {
    std::ifstream in(path, std::ios::binary);
    std::vector<uint32_t> words;
    uint32_t w = 0;
    while (in.read(reinterpret_cast<char*>(&w), 4)) words.push_back(w);
    std::printf("raw stream: %zu dwords from %s\n", words.size(), path);
    xenos_vk::CommandProcessor cpu;
    std::map<int, int> hist;
    int draws = 0;
    auto handler = [&](const xenos_vk::PacketView& p, std::string&) {
        ++hist[p.opcode];
        if (p.opcode == 0x22 || p.opcode == 0x34 || p.opcode == 0x35 ||
            p.opcode == 0x36)
            ++draws;
        return true;
    };
    std::map<uint32_t, uint32_t> mem;
    auto rd = [&](uint32_t a, uint32_t& v, std::string&) {
        v = mem[a];
        return true;
    };
    auto wr = [&](uint32_t a, uint32_t v, std::string&) {
        mem[a] = v;
        return true;
    };
    const auto r = cpu.process(words, handler, rd, wr);
    std::printf("process: code=%d consumed=%zu packets=%zu error=%s draws=%d\n",
                static_cast<int>(r.code), r.consumed_dwords, r.packet_count,
                r.error.c_str(), draws);
    for (const auto& [op, n] : hist)
        std::printf("  type3 opcode 0x%02x x%d (handler)\n", op, n);
    return r.code == xenos_vk::ParseCode::complete ? 0 : 1;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc >= 3 && std::strcmp(argv[1], "--raw") == 0)
        return replay_raw_file(argv[2]);
    if (argc < 3) {
        std::fprintf(stderr, "usage: pm4_replay <v190.log> <v191.log>\n"
                             "       pm4_replay --raw <stream.u32le>\n");
        return 2;
    }
    const Capture a = parse_log(argv[1]);
    const Capture b = parse_log(argv[2]);
    std::printf("log A %s: %zu WPTR, %zu IBs\n", argv[1], a.wptrs.size(),
                a.ibs.size());
    std::printf("log B %s: %zu WPTR, %zu IBs\n", argv[2], b.wptrs.size(),
                b.ibs.size());
    check(same_capture(a, b),
          "v190 e v191: secao PM4 (ring cru + metadados IB) identica");

    const Capture& cap = b;
    check(cap.wptrs.size() == 2 && cap.ibs.size() == 5,
          "2 WPTR e 5 IBs capturados");

    // ---- Tier A: raw ring replay (exact dwords) ----
    std::map<int, int> opcode_hist;
    int draw_count = 0;
    for (size_t i = 0; i < cap.rings.size(); ++i) {
        const auto& ring = cap.rings[i];
        char buf[160];
        std::snprintf(buf, sizeof buf,
                      "ring[%zu] cru: %zu dwords == wptr 0x%x", i,
                      ring.size(), cap.wptrs[i]);
        check(ring.size() == cap.wptrs[i], buf);
        const auto fr = xenos_vk::frame_complete_pm4_prefix(ring);
        std::snprintf(buf, sizeof buf,
                      "ring[%zu] framing completo: %zu pacotes, %zu dwords",
                      i, fr.packet_count, fr.complete_dwords);
        check(fr.code == xenos_vk::ParseCode::complete &&
                  fr.complete_dwords == ring.size(),
              buf);
        xenos_vk::CommandProcessor cpu;
        std::vector<int> seen;
        auto handler = [&](const xenos_vk::PacketView& p, std::string&) {
            seen.push_back(p.opcode);
            return true;
        };
        const auto r = cpu.process(ring, handler);
        std::snprintf(buf, sizeof buf,
                      "ring[%zu] process() cru OK (consumed=%zu packets=%zu)",
                      i, r.consumed_dwords, r.packet_count);
        check(r.code == xenos_vk::ParseCode::complete &&
                  r.consumed_dwords == ring.size(),
              buf);
        // ME_INIT 0x48 then one/two INDIRECT_BUFFER 0x3f, nothing else.
        bool seq = !seen.empty() && seen[0] == 0x48;
        for (size_t k = 1; k < seen.size(); ++k) seq &= seen[k] == 0x3F;
        std::snprintf(buf, sizeof buf,
                      "ring[%zu] type3 = ME_INIT(0x48) + %zu x IB(0x3f)", i,
                      seen.size() - 1);
        check(seq && seen.size() == i + 2, buf);
    }
    check(cap.rings.size() == 2 &&
              std::vector<uint32_t>(cap.rings[1].begin(),
                                    cap.rings[1].begin() + 22) ==
                  cap.rings[0],
          "ring snapshot 2 contem snapshot 1 como prefixo (22 dwords)");

    // ---- Tier B/C: IB framing + safe process replay ----
    size_t total_packets = 0;
    for (const Ib& ib : cap.ibs) {
        total_packets += ib.packets.size();
        char buf[224];
        // Metadata self-consistency: cumulative offsets.
        bool offsets_ok = true;
        for (size_t j = 1; j < ib.packets.size(); ++j)
            offsets_ok &= ib.packets[j].offset ==
                          ib.packets[j - 1].offset + 1 +
                              ib.packets[j - 1].payload;
        std::snprintf(buf, sizeof buf,
                      "IB 0x%08x: %zu pacotes, offsets cumulativos, %d dwords",
                      ib.gpu, ib.packets.size(), ib.dwords);
        check(offsets_ok, buf);

        for (const auto& m : ib.packets)
            if (m.type == 3) {
                ++opcode_hist[m.opcode];
                if (m.opcode == 0x22 || m.opcode == 0x34 || m.opcode == 0x35 ||
                    m.opcode == 0x36)
                    ++draw_count;
            }

        const std::vector<uint32_t> stream = reconstruct(ib);
        const auto fr = xenos_vk::frame_complete_pm4_prefix(stream);
        if (ib.has_framing) {
            std::snprintf(buf, sizeof buf,
                          "IB 0x%08x truncado: framing code=%d complete=%zu "
                          "(log code=%d complete=%d tail=%d hdr=0x%08x)",
                          ib.gpu, static_cast<int>(fr.code),
                          fr.complete_dwords, ib.framing_code,
                          ib.framing_complete, ib.framing_tail,
                          ib.framing_header);
            check(fr.code == xenos_vk::ParseCode::truncated_payload &&
                      static_cast<int>(fr.complete_dwords) ==
                          ib.framing_complete &&
                      fr.offending_header == ib.framing_header &&
                      ib.framing_code ==
                          static_cast<int>(
                              xenos_vk::ParseCode::truncated_payload),
                  buf);
        } else {
            std::snprintf(buf, sizeof buf,
                          "IB 0x%08x framing completo: %zu pacotes/%zu dwords",
                          ib.gpu, fr.packet_count, fr.complete_dwords);
            check(fr.code == xenos_vk::ParseCode::complete &&
                      fr.packet_count == ib.packets.size() &&
                      fr.complete_dwords == stream.size(),
                  buf);
        }

        // Raw first-dwords vs synthesized headers: find hidden bit15.
        for (const auto& m : ib.packets) {
            if (m.type != 0 || m.truncated ||
                m.offset >= static_cast<int>(ib.first_raw.size()))
                continue;
            const uint32_t raw = ib.first_raw[m.offset];
            const bool bit15 = (raw >> 15) & 1u;
            std::snprintf(buf, sizeof buf,
                          "IB 0x%08x pkt%d header cru 0x%08x: reg=0x%04x "
                          "payload=%zu bit15=%d (log mascara reg=0x%04x)",
                          ib.gpu, m.index, raw, raw & 0x7FFFu,
                          static_cast<size_t>(((raw >> 16) & 0x3FFFu) + 1),
                          bit15 ? 1 : 0, m.reg);
            check((raw & 0x7FFFu) == m.reg &&
                      static_cast<int>(((raw >> 16) & 0x3FFFu) + 1) ==
                          m.payload,
                  buf);
        }

        // Tier C: process() where zero payload is control-flow-safe.
        bool has_wait = false;
        for (const auto& m : ib.packets)
            has_wait |= (m.type == 3 && m.opcode == 0x3C);
        const size_t exec_dwords =
            ib.has_framing ? static_cast<size_t>(ib.framing_complete)
                           : stream.size();
        if (has_wait) {
            std::snprintf(buf, sizeof buf,
                          "IB 0x%08x contem WAIT_REG_MEM: process() NAO "
                          "replayado (payload real ausente; so framing)",
                          ib.gpu);
            std::printf("SKIP %s\n", buf);
            continue;
        }
        xenos_vk::CommandProcessor cpu;
        int handler_ibs = 0, guest_writes = 0;
        auto handler = [&](const xenos_vk::PacketView& p, std::string& e) {
            if (p.opcode == 0x3F) { ++handler_ibs; return true; }
            e = "unexpected opcode in replay";
            return false;
        };
        auto rd = [](uint32_t, uint32_t& v, std::string&) { v = 0; return true; };
        auto wr = [&](uint32_t, uint32_t, std::string&) {
            ++guest_writes;
            return true;
        };
        const std::vector<uint32_t> exec(stream.begin(),
                                         stream.begin() + exec_dwords);
        const auto r = cpu.process(exec, handler, rd, wr);
        std::snprintf(buf, sizeof buf,
                      "IB 0x%08x process() prefixo reconstruido OK "
                      "(packets=%zu handlerIB=%d guestWrites=%d) "
                      "[payload zerado: semantica NAO validada]",
                      ib.gpu, r.packet_count, handler_ibs, guest_writes);
        check(r.code == xenos_vk::ParseCode::complete &&
                  r.consumed_dwords == exec_dwords,
              buf);
    }
    std::printf("IB packets total=%zu, opcode histogram:", total_packets);
    for (const auto& [op, n] : opcode_hist) std::printf(" 0x%02x x%d", op, n);
    std::printf("\n");
    check(draw_count == 0, "nenhum DRAW_INDX (0x22/0x34/0x35/0x36) nos IBs");

    // ---- Real-header bit15 regression (IB 0x1ce0d620, first 11 dwords) ----
    {
        const Ib* target = nullptr;
        for (const Ib& ib : cap.ibs)
            if (ib.gpu == 0x1ce0d620u) target = &ib;
        check(target != nullptr && target->first_raw.size() >= 11,
              "IB 0x1ce0d620 com dump cru presente");
        if (target) {
            const std::vector<uint32_t> head(target->first_raw.begin(),
                                             target->first_raw.begin() + 11);
            check(head[2] == 0x00078d00u,
                  "header cru pkt1 = 0x00078d00 (reg 0x0d00, payload 8, "
                  "bit15=1)");
            xenos_vk::CommandProcessor cpu;
            const auto r = cpu.process(head);
            bool neighbors_clean = true;
            for (uint32_t reg = 0x0d01; reg <= 0x0d07; ++reg)
                neighbors_clean &= cpu.read_register(reg) == 0;
            char buf[192];
            std::snprintf(buf, sizeof buf,
                          "bit15 real: reg[0x0d00]=0x%08x (ultimo payload) e "
                          "vizinhos 0x0d01..0x0d07 intactos",
                          cpu.read_register(0x0d00));
            check(r.code == xenos_vk::ParseCode::complete &&
                      cpu.read_register(0x0d00) == 0x0004b351u &&
                      neighbors_clean,
                  buf);
        }
    }

    // ---- Synthetic bit15 regression ----
    {
        xenos_vk::CommandProcessor cpu;
        const uint32_t hdr_one = (2u << 16) | (1u << 15) | 100u;
        const std::vector<uint32_t> s = {hdr_one, 0xA1, 0xA2, 0xA3};
        const auto r = cpu.process(s);
        check(r.code == xenos_vk::ParseCode::complete &&
                  cpu.read_register(100) == 0xA3 &&
                  cpu.read_register(101) == 0 && cpu.read_register(102) == 0,
              "bit15 sintetico: escrita repetida so no registrador base");
        xenos_vk::CommandProcessor cpu2;
        const std::vector<uint32_t> s2 = {(2u << 16) | 100u, 0xA1, 0xA2, 0xA3};
        cpu2.process(s2);
        check(cpu2.read_register(100) == 0xA1 &&
                  cpu2.read_register(101) == 0xA2 &&
                  cpu2.read_register(102) == 0xA3,
              "sem bit15: escrita sequencial reg..reg+2");
        const auto fr = xenos_vk::frame_complete_pm4_prefix(s);
        check(fr.code == xenos_vk::ParseCode::complete && fr.packet_count == 1,
              "bit15 framing: 1 pacote completo");
    }

    std::printf("%s (%d falhas)\n", g_failures ? "REPLAY FAIL" : "REPLAY PASS",
                g_failures);
    return g_failures ? 1 : 0;
}
