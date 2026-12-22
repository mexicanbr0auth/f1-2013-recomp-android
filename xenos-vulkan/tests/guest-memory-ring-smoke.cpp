#include "xenos_vk/guest_memory.h"
#include "xenos_vk/guest_ring.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <span>
#include <string>
#include <vector>

namespace {
constexpr uint32_t kGuestBase = 0x1000;

void put_be32(std::vector<std::byte>& memory, size_t offset, uint32_t value) {
    memory[offset] = std::byte(value >> 24);
    memory[offset + 1] = std::byte(value >> 16);
    memory[offset + 2] = std::byte(value >> 8);
    memory[offset + 3] = std::byte(value);
}

bool require(bool condition, const char* message) {
    if (condition) return true;
    std::fprintf(stderr, "FAIL: %s\n", message);
    return false;
}
}  // namespace

int main() {
    std::vector<std::byte> memory(64);
    xenos_vk::GuestMemoryView guest([&](uint32_t address,
                                       std::span<std::byte> output) {
        if (address < kGuestBase ||
            uint64_t(address - kGuestBase) + output.size() > memory.size())
            return false;
        for (size_t i = 0; i < output.size(); ++i)
            output[i] = memory[address - kGuestBase + i];
        return true;
    });

    // Type 0: two register writes at 0x20/0x21, encoded big-endian in guest RAM.
    put_be32(memory, 0, (1u << 16) | 0x20u);
    put_be32(memory, 4, 0x12345678u);
    put_be32(memory, 8, 0xA5A55A5Au);
    put_be32(memory, 12, 0x80000000u);  // Type 2 NOP.

    xenos_vk::CommandProcessor processor;
    xenos_vk::GuestRingBuffer ring(kGuestBase, 64, processor);
    auto reader = [&](uint32_t address, std::span<uint32_t> output) {
        return guest.read_be_dwords(address, output);
    };
    auto first = ring.pump(4, reader);
    if (!require(first.status == xenos_vk::RingStatus::processed &&
                 first.parse.code == xenos_vk::ParseCode::complete &&
                 first.read_pointer_dwords == 4, "guest ring/PM4 first batch"))
        return 1;
    if (!require(processor.read_register(0x20) == 0x12345678u &&
                 processor.read_register(0x21) == 0xA5A55A5Au,
                 "big-endian guest values decoded into PM4 registers"))
        return 2;

    // Publish only a header first; the ring must retain it until its payload arrives.
    put_be32(memory, 16, (3u << 30) | (1u << 16) | (0x55u << 8));
    auto partial = ring.pump(5, reader);
    if (!require(partial.parse.code == xenos_vk::ParseCode::truncated_payload &&
                 partial.read_pointer_dwords == 4, "partial packet is retained"))
        return 3;
    put_be32(memory, 20, 0xCAFEBABEu);
    put_be32(memory, 24, 0x01020304u);
    bool dispatched = false;
    const auto handler = [&](const xenos_vk::PacketView& packet,
                             std::string&) {
        dispatched = packet.opcode == 0x55u && packet.payload.size() == 2 &&
                     packet.payload[0] == 0xCAFEBABEu &&
                     packet.payload[1] == 0x01020304u;
        return dispatched;
    };
    auto completed = ring.pump(7, reader, static_cast<size_t>(-1), handler);
    if (!require(completed.parse.code == xenos_vk::ParseCode::complete &&
                 completed.read_pointer_dwords == 7 && dispatched,
                 "completed packet dispatch after guest publication"))
        return 4;

    uint32_t value = 0;
    if (!require(!guest.read_be32(kGuestBase + 1, value),
                 "unaligned guest dword rejected"))
        return 5;
    std::puts("PASS: big-endian guest memory -> incremental ring -> PM4 register state");
    return 0;
}
