#include "xenos_vk/guest_memory.h"
#include "xenos_vk/guest_ring.h"
#include "xenos_vk/gpu_worker.h"

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <span>
#include <string>
#include <vector>

using namespace std::chrono_literals;
namespace {
constexpr uint32_t kBase = 0x2000;
void put_be32(std::vector<std::byte>& memory, size_t index, uint32_t value) {
    const size_t offset = index * 4;
    memory[offset] = std::byte(value >> 24);
    memory[offset + 1] = std::byte(value >> 16);
    memory[offset + 2] = std::byte(value >> 8);
    memory[offset + 3] = std::byte(value);
}
bool require(bool ok, const char* message) {
    if (ok) return true;
    std::fprintf(stderr, "FAIL: %s\n", message);
    return false;
}
}

int main() {
    std::vector<std::byte> memory(64);
    xenos_vk::GuestMemoryView guest([&](uint32_t address,
                                        std::span<std::byte> output) {
        if (address < kBase || uint64_t(address - kBase) + output.size() > memory.size())
            return false;
        for (size_t i = 0; i < output.size(); ++i)
            output[i] = memory[address - kBase + i];
        return true;
    });
    std::atomic<uint32_t> type3_count{0};
    xenos_vk::GpuCommandWorker worker(
        [&](const xenos_vk::PacketView& packet, std::string&) {
            if (packet.opcode != 0x55 || packet.payload.size() != 2 ||
                packet.payload[0] != 0xCAFEBABEu ||
                packet.payload[1] != 0x01020304u)
                return false;
            type3_count.fetch_add(1, std::memory_order_relaxed);
            return true;
        });
    xenos_vk::GuestRingBuffer ring(kBase, 64);
    auto read_words = [&](uint32_t address, std::span<uint32_t> words) {
        return guest.read_be_dwords(address, words);
    };

    put_be32(memory, 0, 0x40u);           // Type 0, one register value.
    put_be32(memory, 1, 0x11223344u);
    put_be32(memory, 2, (3u << 30) | (1u << 16) | (0x55u << 8));
    put_be32(memory, 3, 0xCAFEBABEu);
    put_be32(memory, 4, 0x01020304u);
    const auto submitted = ring.submit_available(5, read_words, worker);
    if (!require(submitted.status == xenos_vk::RingStatus::queued &&
                 submitted.read_pointer_dwords == 5 &&
                 submitted.submitted_dwords == 5,
                 "complete guest ring batch queued and reclaimed")) return 1;
    const auto completion = worker.wait(submitted.worker_ticket, 3s);
    if (!require(completion.status == xenos_vk::WorkerStatus::completed,
                 "worker completion ticket signaled")) return 2;
    uint32_t register_value = 0;
    if (!require(worker.read_register(0x40, register_value) &&
                 register_value == 0x11223344u, "worker-owned register state")) return 3;

    put_be32(memory, 5, (3u << 30) | (1u << 16) | (0x55u << 8));
    const auto partial = ring.submit_available(6, read_words, worker);
    if (!require(partial.status == xenos_vk::RingStatus::incomplete_packet &&
                 partial.read_pointer_dwords == 5,
                 "partial ring packet remains owned by guest producer")) return 4;
    put_be32(memory, 6, 0xCAFEBABEu);
    put_be32(memory, 7, 0x01020304u);
    const auto resumed = ring.submit_available(8, read_words, worker);
    if (!require(resumed.status == xenos_vk::RingStatus::queued &&
                 resumed.read_pointer_dwords == 8,
                 "packet is submitted after guest publication completes it")) return 5;
    if (!require(worker.wait(resumed.worker_ticket, 3s).status ==
                     xenos_vk::WorkerStatus::completed && type3_count == 2,
                 "second asynchronous batch completed")) return 6;

    xenos_vk::GuestRingBuffer pressure_ring(kBase + 32, 32);
    xenos_vk::GpuCommandWorker pressure_worker({}, 1, 8);
    put_be32(memory, 8, 0x50u);
    put_be32(memory, 9, 0x55667788u);
    const auto accepted = pressure_ring.submit_available(2, read_words, pressure_worker);
    if (!require(accepted.status == xenos_vk::RingStatus::queued,
                 "first bounded ring batch accepted")) return 7;
    put_be32(memory, 10, 0x51u);
    put_be32(memory, 11, 0x99AABBCCu);
    const auto full = pressure_ring.submit_available(4, read_words, pressure_worker);
    if (!require(full.status == xenos_vk::RingStatus::worker_rejected &&
                 full.read_pointer_dwords == 2,
                 "queue backpressure leaves ring read pointer unchanged")) return 8;
    if (!require(pressure_worker.wait(accepted.worker_ticket, 3s).status ==
                     xenos_vk::WorkerStatus::completed,
                 "bounded queue first ticket completes")) return 9;
    const auto retried = pressure_ring.submit_available(4, read_words, pressure_worker);
    if (!require(retried.status == xenos_vk::RingStatus::queued &&
                 retried.read_pointer_dwords == 4 &&
                 pressure_worker.wait(retried.worker_ticket, 3s).status ==
                     xenos_vk::WorkerStatus::completed,
                 "ring resumes after ticket collection frees queue capacity")) return 10;
    std::puts("PASS: guest big-endian ring snapshots, worker completion and backpressure");
    return 0;
}
