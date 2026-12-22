#include "xenos_vk/xenos_device.h"

#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <span>
#include <string>
#include <vector>

using namespace std::chrono_literals;
namespace {
void store_be32(std::vector<std::byte>& memory, size_t offset, uint32_t value) {
    memory[offset] = std::byte(value >> 24);
    memory[offset + 1] = std::byte(value >> 16);
    memory[offset + 2] = std::byte(value >> 8);
    memory[offset + 3] = std::byte(value);
}
uint32_t load_be32(const std::vector<std::byte>& memory, size_t offset) {
    return (uint32_t(std::to_integer<uint8_t>(memory[offset])) << 24) |
           (uint32_t(std::to_integer<uint8_t>(memory[offset + 1])) << 16) |
           (uint32_t(std::to_integer<uint8_t>(memory[offset + 2])) << 8) |
           uint32_t(std::to_integer<uint8_t>(memory[offset + 3]));
}
}

int main() {
    xenos_vk::VulkanDeviceOwner owner;
    xenos_vk::VulkanDeviceView view{};
    std::string error;
    if (!owner.create_headless(view, error)) {
        std::fprintf(stderr, "headless Vulkan device setup failed: %s\n", error.c_str());
        return 2;
    }
    std::vector<std::byte> memory(512);
    // Real PM4 type-3 NOP with two payload dwords. The first doorbell exposes
    // only its header; the second publishes the complete packet.
    store_be32(memory, 0, (3u << 30) | (1u << 16) | (0x10u << 8));
    std::atomic<uint32_t> completed{0};
    xenos_vk::XenosGuestBridge bridge{
        [&](uint32_t address, std::span<uint32_t> out) {
            if (address < 0x1000 || uint64_t(address - 0x1000) + out.size_bytes() > memory.size())
                return false;
            for (size_t i = 0; i < out.size(); ++i)
                out[i] = load_be32(memory, address - 0x1000 + i * 4);
            return true;
        },
        [&](uint32_t address, uint32_t value) {
            if (address < 0x1000 || uint64_t(address - 0x1000) + 4 > memory.size())
                return false;
            store_be32(memory, address - 0x1000, value);
            return true;
        },
        [&] { completed.fetch_add(1, std::memory_order_relaxed); },
        {}, {}, {}};
    xenos_vk::XenosGraphicsDevice xenos;
    if (!xenos.initialize(view, std::move(bridge), {}, error) ||
        !xenos.initialize_software_engines(0x2000, 0x3000, error) ||
        !xenos.software_engines_ready() ||
        !xenos.initialize_ring(0x1000, 3, error) ||
        !xenos.enable_rptr_writeback(0x1100, 2, error)) {
        std::fprintf(stderr, "Xenos device setup failed: %s\n", error.c_str());
        return 4;
    }
    const auto register_write = xenos.write_mmio(0x80, 0x12345678);
    uint32_t reg_value = 0;
    if (register_write.status != xenos_vk::XenosDeviceStatus::ready ||
        !xenos.read_register(0x80, reg_value) || reg_value != 0x12345678) return 5;
    const auto partial = xenos.write_mmio(xenos_vk::XenosGraphicsDevice::kCpWptr, 1);
    if (partial.status != xenos_vk::XenosDeviceStatus::ready ||
        partial.ring.status != xenos_vk::RingStatus::incomplete_packet ||
        partial.ring.read_pointer_dwords != 0) return 6;
    store_be32(memory, 4, 0xAABBCCDDu);
    store_be32(memory, 8, 0x10203040u);
    store_be32(memory, 12, (3u << 30) | (0x40u << 8)); // PM4_INTERRUPT
    store_be32(memory, 16, (1u << 2) | (1u << 5));
    std::atomic<uint32_t> interrupt_calls{0};
    std::atomic<uint32_t> interrupt_cpus{0};
    xenos.set_graphics_interrupt_dispatcher([&](uint32_t type, uint32_t user_data,
                                                  uint32_t cpu) {
        if (type != 1 || user_data != 0x1234u || cpu >= 6) std::abort();
        interrupt_cpus.fetch_or(1u << cpu, std::memory_order_relaxed);
        interrupt_calls.fetch_add(1, std::memory_order_relaxed);
    }, 0x1234u);
    const auto doorbell = xenos.write_mmio(xenos_vk::XenosGraphicsDevice::kCpWptr, 5);
    if (doorbell.status != xenos_vk::XenosDeviceStatus::ready ||
        doorbell.ring.status != xenos_vk::RingStatus::queued ||
        doorbell.ring.read_pointer_dwords != 5) {
        std::fprintf(stderr, "MMIO WPTR rejected: %s\n", doorbell.error.c_str());
        return 7;
    }
    const auto& completion = doorbell.worker_completion;
    if (completion.status != xenos_vk::WorkerStatus::completed ||
        load_be32(memory, 0x100) != 5 || completed.load() != 1 ||
        interrupt_calls.load() != 2 || interrupt_cpus.load() != ((1u << 2) | (1u << 5)) ||
        !xenos.read_register(xenos_vk::XenosGraphicsDevice::kCpWptr, reg_value) ||
        reg_value != 5) {
        std::fprintf(stderr, "integrated completion failed: %s\n", completion.error.c_str());
        return 8;
    }
    xenos.shutdown();
    owner.shutdown();
    std::printf("PASS: MMIO/WPTR + partial packet -> PM4 interrupt dispatch after Vulkan fence + BE RPTR on %s; no draw claimed\n",
                view.properties.deviceName);
    return 0;
}
