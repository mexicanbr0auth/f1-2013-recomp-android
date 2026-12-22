#include "xenos_vk/xenos_device.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <limits>
#include <stdexcept>
#include <utility>

namespace xenos_vk {

struct XenosGraphicsDevice::WorkerGpuState {
    std::mutex dispatcher_mutex;
    std::function<void(uint32_t, uint32_t, uint32_t)> interrupt_dispatcher;
    uint32_t interrupt_user_data{};
    std::atomic<bool> software_engines_ready{false};
    uint32_t pfp_microcode_address{};
    uint32_t me_microcode_address{};
    std::vector<uint32_t> pending_interrupt_masks;
    std::vector<uint32_t> me_microcode;
};

XenosGraphicsDevice::~XenosGraphicsDevice() { shutdown(); }

bool XenosGraphicsDevice::initialize(const VulkanDeviceView& vulkan,
                                     XenosGuestBridge bridge,
                                     CommandProcessor::PacketHandler type3_handler,
                                     std::string& error) {
    std::lock_guard lock(mmio_mutex_);
    if (initialized_) {
        error = "Xenos virtual device is already initialized";
        return false;
    }
    if (!bridge.read_dwords || !bridge.write_be32) {
        error = "guest read and big-endian writeback bridges are required";
        return false;
    }
    auto fence = std::make_unique<VulkanQueueFence>();
    if (!fence->initialize(vulkan, error)) return false;
    auto* fence_ptr = fence.get();
    auto gpu_state = std::make_shared<WorkerGpuState>();
    auto caller_type3_handler = std::move(type3_handler);
    auto worker = std::make_unique<GpuCommandWorker>(
        [gpu_state, caller_type3_handler = std::move(caller_type3_handler)](
            const PacketView& packet, std::string& packet_error) mutable {
            if (packet.opcode == 0x48) { // PM4_ME_INIT
                if (!gpu_state->software_engines_ready.load(std::memory_order_acquire) ||
                    packet.payload.empty()) {
                    packet_error = "PM4_ME_INIT needs active software engines and a nonempty binary";
                    return false;
                }
                // Xenia retains this binary but executes the PM4 stream in its
                // software command processor; it does not interpret ME firmware.
                gpu_state->me_microcode.assign(packet.payload.begin(),
                                               packet.payload.end());
                return true;
            }
            if (packet.opcode == 0x40) { // PM4_INTERRUPT
                if (!gpu_state->software_engines_ready.load(std::memory_order_acquire)) {
                    packet_error = "PM4_INTERRUPT arrived before engine initialization";
                    return false;
                }
                if (packet.payload.size() != 1) {
                    packet_error = "PM4_INTERRUPT requires one CPU mask dword";
                    return false;
                }
                gpu_state->pending_interrupt_masks.push_back(packet.payload[0]);
                return true;
            }
            if (caller_type3_handler)
                return caller_type3_handler(packet, packet_error);
            packet_error = "unimplemented PM4 type-3 opcode";
            return false;
        }, 64, 1u << 20,
        [fence_ptr](std::string& fence_error) {
            return fence_ptr->wait_for_prior_submissions(fence_error);
        }, bridge.read_gpu_dword, bridge.write_gpu_dword);
    bridge_ = std::move(bridge);
    fence_ = std::move(fence);
    worker_ = std::move(worker);
    gpu_state_ = std::move(gpu_state);
    initialized_ = true;
    return true;
}

bool XenosGraphicsDevice::initialize_software_engines(
    uint32_t pfp_microcode_address, uint32_t me_microcode_address,
    std::string& error) {
    std::lock_guard lock(mmio_mutex_);
    if (!initialized_ || !worker_ || !gpu_state_) {
        error = "Xenos command processor is not initialized";
        return false;
    }
    if (!pfp_microcode_address || !me_microcode_address ||
        (pfp_microcode_address & 3u) || (me_microcode_address & 3u)) {
        error = "PFP/ME microcode guest addresses must be nonzero and dword aligned";
        return false;
    }
    gpu_state_->pfp_microcode_address = pfp_microcode_address;
    gpu_state_->me_microcode_address = me_microcode_address;
    gpu_state_->me_microcode.clear();
    gpu_state_->software_engines_ready.store(true, std::memory_order_release);
    return true;
}

bool XenosGraphicsDevice::software_engines_ready() const noexcept {
    std::lock_guard lock(mmio_mutex_);
    return initialized_ && gpu_state_ &&
        gpu_state_->software_engines_ready.load(std::memory_order_acquire);
}

bool XenosGraphicsDevice::initialize_ring(uint32_t guest_ring_address,
                                          uint32_t size_log2,
                                          std::string& error) {
    std::lock_guard lock(mmio_mutex_);
    if (!initialized_ || !worker_) {
        error = "Xenos virtual device is not initialized";
        return false;
    }
    if (size_log2 > 23) {
        error = "Xenos ring size exponent exceeds the 64 MiB safety limit";
        return false;
    }
    const uint32_t ring_bytes = uint32_t{1} << (size_log2 + 3);
    auto candidate = std::make_unique<GuestRingBuffer>(guest_ring_address,
                                                       ring_bytes);
    if (!candidate->valid()) {
        error = "guest ring address or size is invalid";
        return false;
    }
    ring_ = std::move(candidate);
    return true;
}

bool XenosGraphicsDevice::enable_rptr_writeback(uint32_t guest_address,
                                                uint32_t block_size_log2,
                                                std::string& error) {
    std::lock_guard lock(mmio_mutex_);
    if (!initialized_ || !bridge_.write_be32) {
        error = "Xenos virtual device is not initialized";
        return false;
    }
    if ((guest_address & 3u) || block_size_log2 > 30) {
        error = "read-pointer writeback address or block exponent is invalid";
        return false;
    }
    rptr_writeback_address_ = guest_address;
    rptr_block_size_log2_ = block_size_log2;
    rptr_writeback_enabled_ = true;
    return true;
}

XenosMmioResult XenosGraphicsDevice::write_mmio(uint32_t register_index,
                                                uint32_t value) {
    std::unique_lock lock(mmio_mutex_);
    XenosMmioResult result{};
    if (!initialized_ || !worker_) {
        result.status = XenosDeviceStatus::uninitialized;
        result.error = "Xenos virtual device is not initialized";
        return result;
    }
    if (register_index >= CommandProcessor::kRegisterCount) {
        result.status = XenosDeviceStatus::invalid_argument;
        result.error = "MMIO register index is out of range";
        return result;
    }
    if (register_index != kCpWptr) {
        uint64_t ticket = 0;
        if (!worker_->submit_register_write(register_index, value, ticket,
                                             result.error)) {
            result.status = XenosDeviceStatus::unavailable;
            return result;
        }
        const WorkerCompletion completion = worker_->wait(ticket,
            std::chrono::seconds(5));
        if (completion.status != WorkerStatus::completed) {
            result.status = XenosDeviceStatus::failed;
            result.error = completion.error;
            return result;
        }
        result.status = XenosDeviceStatus::ready;
        return result;
    }
    uint64_t register_ticket = 0;
    if (!worker_->submit_register_write(kCpWptr, value, register_ticket,
                                         result.error)) {
        result.status = XenosDeviceStatus::unavailable;
        return result;
    }
    const WorkerCompletion register_completion = worker_->wait(register_ticket,
        std::chrono::seconds(5));
    if (register_completion.status != WorkerStatus::completed) {
        result.status = XenosDeviceStatus::failed;
        result.error = register_completion.error;
        return result;
    }
    if (!ring_) {
        result.status = XenosDeviceStatus::ready;
        return result;
    }
    if (!gpu_state_ ||
        !gpu_state_->software_engines_ready.load(std::memory_order_acquire)) {
        result.status = XenosDeviceStatus::unavailable;
        result.error = "WPTR doorbell arrived before software engine initialization";
        return result;
    }
    const uint32_t guest_wptr = value & (ring_->size_dwords() - 1);
    const uint32_t writeback_address = rptr_writeback_address_;
    const uint32_t block_log2 = rptr_block_size_log2_;
    const bool writeback_enabled = rptr_writeback_enabled_;
    const auto writeback = bridge_.write_be32;
    const auto completion_observer = bridge_.notify_fence_completion;
    const auto gpu_state = gpu_state_;
    result.ring = ring_->submit_available(guest_wptr, bridge_.read_dwords,
        *worker_, static_cast<size_t>(-1),
        [writeback, completion_observer, writeback_address, block_log2,
         writeback_enabled, gpu_state](uint32_t completed_rptr,
                                       std::string& callback_error) {
            if (writeback_enabled) {
                const uint64_t block_bytes = uint64_t{1} << block_log2;
                const uint32_t update_words = static_cast<uint32_t>(
                    std::max<uint64_t>(1, block_bytes / sizeof(uint32_t)));
                if ((completed_rptr % update_words) == 0 &&
                    !writeback(writeback_address, completed_rptr)) {
                    callback_error = "guest read-pointer writeback failed";
                    return false;
                }
            }
            for (const uint32_t cpu_mask : gpu_state->pending_interrupt_masks) {
                std::function<void(uint32_t, uint32_t, uint32_t)> dispatcher;
                uint32_t user_data = 0;
                {
                    std::lock_guard lock(gpu_state->dispatcher_mutex);
                    dispatcher = gpu_state->interrupt_dispatcher;
                    user_data = gpu_state->interrupt_user_data;
                }
                if (dispatcher) {
                    for (uint32_t cpu = 0; cpu < 6; ++cpu) {
                        if (cpu_mask & (1u << cpu))
                            dispatcher(1u, user_data, cpu);
                    }
                }
            }
            gpu_state->pending_interrupt_masks.clear();
            if (completion_observer) completion_observer();
            return true;
        }, bridge_.read_indirect_buffer);
    if (result.ring.status == RingStatus::queued) {
        // Surface PM4 and Vulkan failures to the guest MMIO store. Drop the
        // device lock while waiting because the post-fence callback may enter
        // the guest interrupt dispatcher and re-enter this device.
        ++inflight_wptr_waits_;
        GpuCommandWorker* const worker = worker_.get();
        const uint64_t ticket = result.ring.worker_ticket;
        lock.unlock();
        result.worker_completion = worker->wait(ticket, std::chrono::seconds(35));
        lock.lock();
        --inflight_wptr_waits_;
        inflight_cv_.notify_all();
        if (result.worker_completion.status != WorkerStatus::completed) {
            result.status = XenosDeviceStatus::failed;
            result.error = result.worker_completion.error.empty()
                ? "PM4 worker did not complete the published write pointer"
                : result.worker_completion.error;
            return result;
        }
    }
    if (result.ring.status == RingStatus::queued ||
        result.ring.status == RingStatus::empty ||
        result.ring.status == RingStatus::incomplete_packet) {
        result.status = XenosDeviceStatus::ready;
    } else {
        result.status = XenosDeviceStatus::failed;
        result.error = result.ring.error.empty()
            ? "guest ring rejected the published write pointer"
            : result.ring.error;
    }
    return result;
}

bool XenosGraphicsDevice::read_register(uint32_t register_index,
                                        uint32_t& value) {
    std::lock_guard lock(mmio_mutex_);
    return initialized_ && worker_ && worker_->read_register(register_index, value);
}

void XenosGraphicsDevice::set_graphics_interrupt_dispatcher(
    std::function<void(uint32_t, uint32_t, uint32_t)> dispatcher,
    uint32_t user_data) {
    std::lock_guard lock(mmio_mutex_);
    if (!gpu_state_) return;
    std::lock_guard state_lock(gpu_state_->dispatcher_mutex);
    gpu_state_->interrupt_dispatcher = std::move(dispatcher);
    gpu_state_->interrupt_user_data = user_data;
}

WorkerCompletion XenosGraphicsDevice::wait_ticket(
    uint64_t ticket, std::chrono::milliseconds timeout) {
    std::lock_guard lock(mmio_mutex_);
    if (!initialized_ || !worker_)
        return {WorkerStatus::stopped, ticket, {}, "Xenos virtual device is stopped"};
    return worker_->wait(ticket, timeout);
}

void XenosGraphicsDevice::shutdown() noexcept {
    std::unique_ptr<GpuCommandWorker> worker;
    std::unique_ptr<GuestRingBuffer> ring;
    std::unique_ptr<VulkanQueueFence> fence;
    {
        std::unique_lock lock(mmio_mutex_);
        if (!initialized_ && !worker_) return;
        initialized_ = false;
        inflight_cv_.wait(lock, [this] { return inflight_wptr_waits_ == 0; });
        ring = std::move(ring_);
        worker = std::move(worker_);
        fence = std::move(fence_);
        bridge_ = {};
        gpu_state_.reset();
        rptr_writeback_enabled_ = false;
    }
    if (worker) worker->shutdown();
    ring.reset();
    fence.reset();
}

std::mutex& XenosGraphicsDevice::vulkan_queue_mutex() {
    if (!fence_) throw std::logic_error("Xenos Vulkan device is not initialized");
    return fence_->queue_mutex();
}

bool XenosGraphicsDevice::ready() const noexcept {
    std::lock_guard lock(mmio_mutex_);
    return initialized_ && worker_ && fence_;
}

}  // namespace xenos_vk
