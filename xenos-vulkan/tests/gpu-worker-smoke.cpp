#include "xenos_vk/gpu_worker.h"

#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

using namespace std::chrono_literals;

int main() {
    std::atomic<uint32_t> dispatched{0};
    std::atomic<uint32_t> completed_batches{0};
    xenos_vk::GpuCommandWorker worker(
        [&](const xenos_vk::PacketView& packet, std::string&) {
            const bool valid = packet.opcode == 0x55 && packet.payload.size() == 2 &&
                packet.payload[0] == 0xCAFEBABEu &&
                packet.payload[1] == 0x01020304u;
            if (valid) dispatched.fetch_add(1, std::memory_order_relaxed);
            return valid;
        }, 4, 32, [&](std::string&) {
            completed_batches.fetch_add(1, std::memory_order_relaxed);
            return true;
        });

    uint64_t write_ticket = 0, dispatch_ticket = 0;
    std::string error;
    std::thread guest_producer([&] {
        std::array<uint32_t, 2> write_register{
            0x40u, 0xAABBCCDDu};
        if (!worker.submit(write_register, write_ticket, error)) return;
        // Worker owns an immutable copy once submit returns.
        write_register.fill(0);
        std::array<uint32_t, 3> type3{
            (3u << 30) | (1u << 16) | (0x55u << 8),
            0xCAFEBABEu, 0x01020304u};
        (void)worker.submit(type3, dispatch_ticket, error);
        type3.fill(0);
    });
    guest_producer.join();
    if (!write_ticket || !dispatch_ticket) {
        std::fprintf(stderr, "submit failed: %s\n", error.c_str());
        return 1;
    }
    const auto first = worker.wait(write_ticket, 3s);
    const auto second = worker.wait(dispatch_ticket, 3s);
    if (first.status != xenos_vk::WorkerStatus::completed ||
        second.status != xenos_vk::WorkerStatus::completed || dispatched != 1 ||
        completed_batches != 2) {
        std::fprintf(stderr, "worker completion failure: %s\n", second.error.c_str());
        return 2;
    }
    uint32_t value = 0;
    if (!worker.read_register(0x40, value) || value != 0xAABBCCDDu) return 3;

    worker.shutdown();
    uint64_t rejected_ticket = 0;
    if (worker.submit(std::array<uint32_t, 1>{0x80000000u}, rejected_ticket, error))
        return 4;

    xenos_vk::GpuCommandWorker ordered_worker({}, 128, 2);
    std::vector<uint64_t> ordered_tickets;
    std::string producer_error;
    std::thread ordered_producer([&] {
        ordered_tickets.reserve(128);
        for (uint32_t i = 0; i < 128; ++i) {
            const std::array<uint32_t, 2> update{0x80u, i};
            uint64_t ticket = 0;
            if (!ordered_worker.submit(update, ticket, producer_error)) return;
            ordered_tickets.push_back(ticket);
        }
    });
    ordered_producer.join();
    if (!producer_error.empty() || ordered_tickets.size() != 128) return 5;
    for (const uint64_t ticket : ordered_tickets)
        if (ordered_worker.wait(ticket, 3s).status !=
            xenos_vk::WorkerStatus::completed) return 6;
    if (!ordered_worker.read_register(0x80, value) || value != 127u) return 7;

    xenos_vk::GpuCommandWorker bounded_worker({}, 1, 2);
    const std::array<uint32_t, 1> nop{0x80000000u};
    uint64_t bounded_ticket = 0, next_bounded_ticket = 0;
    if (!bounded_worker.submit(nop, bounded_ticket, error)) return 8;
    if (bounded_worker.submit(nop, next_bounded_ticket, error)) return 9;
    if (bounded_worker.wait(bounded_ticket, 3s).status !=
        xenos_vk::WorkerStatus::completed) return 10;
    if (!bounded_worker.submit(nop, next_bounded_ticket, error) ||
        bounded_worker.wait(next_bounded_ticket, 3s).status !=
            xenos_vk::WorkerStatus::completed) return 11;

    xenos_vk::GpuCommandWorker failing_worker;
    const std::array<uint32_t, 2> unsupported{
        (3u << 30) | (0x77u << 8), 0};
    uint64_t fault_ticket = 0;
    if (!failing_worker.submit(unsupported, fault_ticket, error)) return 5;
    const auto fault = failing_worker.wait(fault_ticket, 3s);
    if (fault.status != xenos_vk::WorkerStatus::failed || fault.error.empty()) return 6;
    if (failing_worker.submit(unsupported, rejected_ticket, error)) return 7;

    xenos_vk::GpuCommandWorker throwing_worker(
        [](const xenos_vk::PacketView&, std::string&) -> bool {
            throw std::runtime_error("fixture handler exception");
        });
    if (!throwing_worker.submit(unsupported, fault_ticket, error)) return 12;
    const auto thrown = throwing_worker.wait(fault_ticket, 3s);
    if (thrown.status != xenos_vk::WorkerStatus::failed ||
        thrown.error.find("fixture handler exception") == std::string::npos) return 13;
    std::puts("PASS: immutable PM4 batches, bounded tickets, completion signaling and sticky faults");
    return 0;
}
