#include "xenos_vk/pm4.h"
#include "xenos_vk/guest_ring.h"

#include <cassert>
#include <cstdint>
#include <span>
#include <array>
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>
#include <utility>

int main() {
    xenos_vk::CommandProcessor cp;
    const std::vector<uint32_t> stream{
        0x00010020u, 0x12345678u, 0xA5A5A5A5u, // Type 0, two registers.
        0x80000000u,                         // Type 2 NOP.
        0xC0001000u, 0u                      // Type 3 NOP, one payload dword.
    };
    auto result = cp.process(stream);
    assert(result.code == xenos_vk::ParseCode::complete);
    assert(result.consumed_dwords == stream.size());
    assert(result.packet_count == 3);
    assert(cp.read_register(0x20) == 0x12345678u);
    assert(cp.read_register(0x21) == 0xA5A5A5A5u);

    // Real PM4 REG_RMW encoding: immediate AND/OR followed by register based
    // AND/OR operands. INVALIDATE_STATE is a valid no-op without state caches.
    const std::vector<uint32_t> reg_rmw{
        0x00020030u, 0x000000F0u, 0x0000000Fu, 0x00000080u,
        0xC0022100u, 0x30u, 0x0Fu, 0x80u,
        0xC0022100u, 0xC0000030u, 0x31u, 0x32u,
        0xC0003B00u, 0xFFFFFFFFu
    };
    result = cp.process(reg_rmw);
    assert(result.code == xenos_vk::ParseCode::complete);
    assert(cp.read_register(0x30) == 0x80u);
    assert(cp.read_register(0x31) == 0x0Fu);

    uint32_t event_address = 0;
    uint32_t event_value = 0;
    const std::vector<uint32_t> event_write{
        0xC0025800u, 0x12u, 0x1000u, 0xDEADBEEFu
    };
    result = cp.process(event_write, {}, {},
        [&](uint32_t address, uint32_t value, std::string&) {
            event_address = address;
            event_value = value;
            return true;
        });
    assert(result.code == xenos_vk::ParseCode::complete);
    assert(event_address == 0x1000u && event_value == 0xDEADBEEFu);
    assert(cp.read_register(0x21F9u) == 0x12u);
    const std::vector<uint32_t> event_write_swap{
        0xC0025800u, 0x13u, 0x1002u, 0x12345678u
    };
    result = cp.process(event_write_swap, {}, {},
        [&](uint32_t address, uint32_t value, std::string&) {
            event_address = address;
            event_value = value;
            return true;
        });
    assert(result.code == xenos_vk::ParseCode::complete);
    assert(event_address == 0x1000u && event_value == 0x78563412u);
    const std::vector<uint32_t> counter_event{
        0xC0025800u, 0x80000012u, 0x1000u, 0u
    };
    result = cp.process(counter_event, {}, {},
        [](uint32_t, uint32_t, std::string&) { return true; });
    assert(result.code == xenos_vk::ParseCode::unsupported_packet);
    assert(cp.read_register(0x21F9u) == 0x13u);

    // Xenos memory packets carry the endian mode in the low address bits.
    // Verify aligned guest writes and word ordering through the public callback.
    const std::array<uint32_t, 4> expected_swaps{
        0x12345678u, 0x34127856u, 0x78563412u, 0x56781234u};
    std::vector<std::pair<uint32_t, uint32_t>> gpu_writes;
    auto write_gpu = [&](uint32_t address, uint32_t value, std::string&) {
        gpu_writes.emplace_back(address, value);
        return true;
    };
    assert(cp.write_register(0x44u, 0x12345678u));
    for (uint32_t mode = 0; mode < 4; ++mode) {
        gpu_writes.clear();
        const std::vector<uint32_t> reg_to_mem{
            0xC0013E00u, 0x44u, 0x2000u + mode * 4u + mode};
        result = cp.process(reg_to_mem, {}, {}, write_gpu);
        assert(result.code == xenos_vk::ParseCode::complete);
        assert(gpu_writes.size() == 1);
        assert(gpu_writes[0].first == 0x2000u + mode * 4u);
        assert(gpu_writes[0].second == expected_swaps[mode]);

        gpu_writes.clear();
        const std::vector<uint32_t> mem_write{
            0xC0023D00u, 0x3000u + mode,
            0x12345678u, 0xA1B2C3D4u};
        result = cp.process(mem_write, {}, {}, write_gpu);
        assert(result.code == xenos_vk::ParseCode::complete);
        assert(gpu_writes.size() == 2);
        assert(gpu_writes[0].first == 0x3000u);
        assert(gpu_writes[0].second == expected_swaps[mode]);
        assert(gpu_writes[1].first == 0x3004u);
        const uint32_t second_swap = mode == 0 ? 0xA1B2C3D4u :
            mode == 1 ? 0xB2A1D4C3u :
            mode == 2 ? 0xD4C3B2A1u : 0xC3D4A1B2u;
        assert(gpu_writes[1].second == second_swap);
    }

    const std::vector<uint32_t> truncated{0x00020030u, 1u};
    result = cp.process(truncated);
    assert(result.code == xenos_vk::ParseCode::truncated_payload);
    assert(result.consumed_dwords == 0);

    const std::vector<uint32_t> unsupported{0xC0002200u, 0u};
    result = cp.process(unsupported);
    assert(result.code == xenos_vk::ParseCode::unsupported_packet);
    assert(result.consumed_dwords == 0);
    assert(result.error.find("Xenos draw packet observed") != std::string::npos);

    const std::vector<uint32_t> type1{0x40002804u, 0x11111111u, 0x22222222u};
    result = cp.process(type1);
    assert(result.code == xenos_vk::ParseCode::complete);
    assert(cp.read_register(4) == 0x11111111u);
    assert(cp.read_register(5) == 0x22222222u);

    const std::vector<uint32_t> malformed_type1{0x40400005u, 1u, 2u};
    result = cp.process(malformed_type1);
    assert(result.code == xenos_vk::ParseCode::malformed_type1);

    std::string error;
    const std::vector<uint32_t> handled{0xC0002200u, 0x55u};
    result = cp.process(handled, [](const auto& packet, std::string&) {
        return packet.opcode == 0x22 && packet.payload.size() == 1 &&
               packet.payload[0] == 0x55;
    });
    assert(result.code == xenos_vk::ParseCode::complete);
    assert(result.consumed_dwords == handled.size());

    // Xenia stops an indirect buffer at the first malformed packet while the
    // caller resumes after that IB. Keep only the fully framed prefix.
    const std::vector<uint32_t> indirect_stream{
        0xC0013F00u, 0x1CB08060u, 2u
    };
    const std::vector<uint32_t> indirect_words{
        0x80000000u, 0x00010001u
    };
    std::vector<uint32_t> expanded;
    error.clear();
    assert(xenos_vk::expand_indirect_buffers(indirect_stream,
        [&](uint32_t address, uint32_t count, std::vector<uint32_t>& out,
            std::string&) {
            if (address != 0x1CB08060u || count != indirect_words.size()) return false;
            out = indirect_words;
            return true;
        }, expanded, error));
    assert(expanded == std::vector<uint32_t>{0x80000000u});

    const std::vector<uint32_t> truncated_indirect{
        0xC0013F00u, 0x1CB08060u, 1u
    };
    expanded.clear();
    assert(!xenos_vk::expand_indirect_buffers(truncated_indirect,
        [&](uint32_t, uint32_t, std::vector<uint32_t>& out, std::string&) {
            out = {0x00010001u};
            return true;
        }, expanded, error));
    assert(expanded.empty());

    // Synthetic guest-memory fixture verifies ring wrap and incomplete-packet
    // retention. The callback exposes host-order dwords as required by API.
    xenos_vk::CommandProcessor ring_processor;
    xenos_vk::GuestRingBuffer ring(0x1000, 32, ring_processor);
    assert(ring.valid() && ring.size_dwords() == 8);
    std::array<uint32_t, 8> guest_words{};
    const auto write_word = [&](uint32_t index, uint32_t value) {
        guest_words[index & 7] = value;
    };
    const auto read_guest = [&](uint32_t address, std::span<uint32_t> out) {
        if (address < 0x1000 || uint64_t(address) + out.size_bytes() > 0x1020)
            return false;
        const size_t first = (address - 0x1000) / 4;
        std::copy_n(guest_words.begin() + first, out.size(), out.begin());
        return true;
    };
    for (uint32_t i = 0; i < 6; ++i) write_word(i, 0x80000000u);
    auto pump = ring.pump(6, read_guest);
    assert(pump.status == xenos_vk::RingStatus::processed);
    assert(pump.parse.code == xenos_vk::ParseCode::complete);
    assert(ring.read_pointer_dwords() == 6);

    write_word(6, 0x00010040u);
    write_word(7, 0xABCDEF01u);
    write_word(0, 0x10203040u);
    pump = ring.pump(1, read_guest);
    assert(pump.parse.code == xenos_vk::ParseCode::complete);
    assert(pump.parse.consumed_dwords == 3);
    assert(ring.read_pointer_dwords() == 1);
    assert(ring_processor.read_register(0x40) == 0xABCDEF01u);
    assert(ring_processor.read_register(0x41) == 0x10203040u);

    write_word(1, 0xC0011000u); // Type-3 NOP with two payload dwords.
    write_word(2, 0u);
    pump = ring.pump(3, read_guest);
    assert(pump.parse.code == xenos_vk::ParseCode::truncated_payload);
    assert(pump.parse.consumed_dwords == 0);
    assert(ring.read_pointer_dwords() == 1);
    write_word(3, 0u);
    pump = ring.pump(4, read_guest);
    assert(pump.parse.code == xenos_vk::ParseCode::complete);
    assert(pump.parse.consumed_dwords == 3);
    assert(ring.read_pointer_dwords() == 4);

    pump = ring.pump(8, read_guest);
    assert(pump.status == xenos_vk::RingStatus::invalid_write_pointer);
    pump = ring.pump(5, [](uint32_t, std::span<uint32_t>) { return false; });
    assert(pump.status == xenos_vk::RingStatus::guest_read_failed);
    assert(ring.read_pointer_dwords() == 4);

    xenos_vk::GuestRingBuffer invalid(0x1002, 32, ring_processor);
    assert(!invalid.valid());
    std::puts("PM4 framing, Xenos memory writes/endian modes, and draw rejection PASS");
    return 0;
}
