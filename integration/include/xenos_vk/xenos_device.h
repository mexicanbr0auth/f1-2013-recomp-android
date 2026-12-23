#pragma once

#include "xenos_vk/guest_ring.h"
#include "xenos_vk/vulkan_queue_fence.h"

#include <atomic>
#include <memory>
#include <condition_variable>
#include <mutex>

namespace xenos_vk {

// Callback addresses must already be checked against tracked guest physical
// allocations. Callbacks run on the GPU worker thread after the Vulkan fence.
struct XenosGuestBridge {
    ReadGuestDwords read_dwords;
    std::function<bool(uint32_t guest_address, uint32_t value)> write_be32;
    // Called after fence completion; this is a host observer, not the Xenos
    // interrupt callback (PM4 interrupt packets are not implemented yet).
    std::function<void()> notify_fence_completion;
    CommandProcessor::ReadIndirectBufferDwords read_indirect_buffer;
    CommandProcessor::ReadGpuDword read_gpu_dword;
    CommandProcessor::WriteGpuDword write_gpu_dword;
};

enum class XenosDeviceStatus : uint8_t {
    uninitialized,
    ready,
    invalid_argument,
    unavailable,
    failed,
};

struct XenosMmioResult {
    XenosDeviceStatus status{XenosDeviceStatus::uninitialized};
    RingSubmitResult ring{};
    WorkerCompletion worker_completion{};
    std::string error;
};

// Reusable MMIO/ring/worker binding. It owns its worker, ring and queue fence,
// but not VkInstance/VkDevice/VkQueue or guest memory. This initializes the
// command path only; it does not claim PFP/ME microcode or draw support.
class XenosGraphicsDevice {
public:
    static constexpr uint32_t kCpRptr = 0x1C4;
    static constexpr uint32_t kCpWptr = 0x1C5;

    XenosGraphicsDevice() = default;
    ~XenosGraphicsDevice();
    XenosGraphicsDevice(const XenosGraphicsDevice&) = delete;
    XenosGraphicsDevice& operator=(const XenosGraphicsDevice&) = delete;

    bool initialize(const VulkanDeviceView& vulkan, XenosGuestBridge bridge,
                    CommandProcessor::PacketHandler type3_handler,
                    std::string& error);
    // Starts the software command-engine path that replaces the hardware PFP/ME
    // firmware. Firmware bytes are not executed by the host CPU or Mali GPU;
    // commands are handled by the explicit PM4 interpreter and unsupported
    // opcodes remain errors.
    bool initialize_software_engines(uint32_t pfp_microcode_address,
                                     uint32_t me_microcode_address,
                                     std::string& error);
    bool software_engines_ready() const noexcept;
    bool initialize_ring(uint32_t guest_ring_address, uint32_t size_log2,
                         std::string& error);
    bool enable_rptr_writeback(uint32_t guest_address, uint32_t block_size_log2,
                               std::string& error);
    XenosMmioResult write_mmio(uint32_t register_index, uint32_t value);
    bool read_register(uint32_t register_index, uint32_t& value);
    // v193 integração: leitura de registrador de dentro do PacketHandler
    // (worker thread, processor_mutex_ já segurado). NÃO pega mmio_mutex_ —
    // outra thread guest pode segurá-lo esperando um ticket do worker, e
    // pegar aqui fecharia um ciclo de deadlock. worker_ptr_ atômico cobre
    // o shutdown concorrente (só é limpo depois do join do worker).
    uint32_t read_register_from_pm4_handler(uint32_t register_index) const noexcept;
    // Rodada53 frente B: bulk do handler (worker_ptr_ lido 1x).
    void read_registers_bulk_from_pm4_handler(
        std::span<const uint32_t> indices,
        std::span<uint32_t> out) const noexcept;
    WorkerCompletion wait_ticket(uint64_t ticket,
                                 std::chrono::milliseconds timeout);
    void set_system_command_buffer_page(uint32_t physical) noexcept;
    void set_graphics_interrupt_dispatcher(
        std::function<void(uint32_t source, uint32_t user_data, uint32_t cpu)> dispatcher,
        uint32_t user_data);
    void shutdown() noexcept;
    bool ready() const noexcept;
    // Packet handlers that submit Vulkan work must lock this mutex while
    // calling vkQueueSubmit on the device's graphics queue.
    std::mutex& vulkan_queue_mutex();

private:
    struct WorkerGpuState;
    mutable std::mutex mmio_mutex_;
    std::condition_variable inflight_cv_;
    size_t inflight_wptr_waits_{};
    XenosGuestBridge bridge_{};
    std::unique_ptr<VulkanQueueFence> fence_;
    std::unique_ptr<GpuCommandWorker> worker_;
    std::atomic<GpuCommandWorker*> worker_ptr_{nullptr};
    std::unique_ptr<GuestRingBuffer> ring_;
    std::shared_ptr<WorkerGpuState> gpu_state_;
    uint32_t rptr_writeback_address_{};
    uint32_t rptr_block_size_log2_{};
    bool rptr_writeback_enabled_{};
    bool initialized_{};
};

}  // namespace xenos_vk
