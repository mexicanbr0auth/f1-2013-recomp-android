#include "xenos_vk/guest_ring.h"

#include <algorithm>
#include <new>

namespace xenos_vk {

GuestRingBuffer::GuestRingBuffer(uint32_t guest_base, uint32_t ring_bytes)
    : guest_base_(guest_base) {
    const uint64_t end = uint64_t(guest_base) + ring_bytes;
    if (guest_base % sizeof(uint32_t) || ring_bytes < 2 * sizeof(uint32_t) ||
        ring_bytes > kMaximumBytes || (ring_bytes & (ring_bytes - 1)) ||
        end > (uint64_t{1} << 32)) {
        return;
    }
    ring_words_ = ring_bytes / sizeof(uint32_t);
    ring_mask_ = ring_words_ - 1;
    valid_ = true;
}

GuestRingBuffer::GuestRingBuffer(uint32_t guest_base, uint32_t ring_bytes,
                                 CommandProcessor& processor)
    : GuestRingBuffer(guest_base, ring_bytes) {
    processor_ = &processor;
}

uint32_t GuestRingBuffer::read_pointer_dwords() const noexcept {
    std::lock_guard lock(state_mutex_);
    return read_pointer_;
}

bool GuestRingBuffer::read_segment(uint32_t first_dword,
                                   std::span<uint32_t> output,
                                   const ReadGuestDwords& read_guest) const {
    if (output.empty()) return true;
    const uint64_t address = uint64_t(guest_base_) +
                             uint64_t(first_dword) * sizeof(uint32_t);
    if (address > UINT32_MAX ||
        address + output.size_bytes() > (uint64_t{1} << 32)) {
        return false;
    }
    return read_guest(static_cast<uint32_t>(address), output);
}

RingSubmitResult GuestRingBuffer::submit_available(
    uint32_t guest_write_pointer_dwords, const ReadGuestDwords& read_guest,
    GpuCommandWorker& worker, size_t max_dwords,
    std::function<bool(uint32_t, std::string&)> after_fence,
    const CommandProcessor::ReadIndirectBufferDwords& read_indirect,
    bool async_submit) {
    std::lock_guard state_lock(state_mutex_);
    RingSubmitResult result{};
    result.read_pointer_dwords = read_pointer_;
    if (!valid_ || !read_guest) {
        result.status = RingStatus::invalid_configuration;
        return result;
    }
    if (guest_write_pointer_dwords >= ring_words_) {
        result.status = RingStatus::invalid_write_pointer;
        return result;
    }
    const uint32_t available = (guest_write_pointer_dwords - read_pointer_) & ring_mask_;
    result.available_dwords = available;
    if (!available || !max_dwords) return result;

    const size_t count = std::min<size_t>(available, max_dwords);
    try {
        snapshot_.resize(count);
    } catch (const std::bad_alloc&) {
        result.status = RingStatus::out_of_memory;
        return result;
    }
    const uint32_t first_count = std::min<uint32_t>(
        static_cast<uint32_t>(count), ring_words_ - read_pointer_);
    if (!read_segment(read_pointer_,
                      std::span<uint32_t>(snapshot_).first(first_count), read_guest) ||
        !read_segment(0,
                      std::span<uint32_t>(snapshot_).subspan(first_count), read_guest)) {
        result.status = RingStatus::guest_read_failed;
        return result;
    }

    result.framing = frame_complete_pm4_prefix(snapshot_);
    if (result.framing.code == ParseCode::truncated_payload &&
        !result.framing.complete_dwords) {
        result.status = RingStatus::incomplete_packet;
        return result;
    }
    if ((result.framing.code != ParseCode::complete &&
         result.framing.code != ParseCode::truncated_payload) ||
        !result.framing.complete_dwords) {
        result.status = RingStatus::framing_error;
        return result;
    }
    result.submitted_dwords = static_cast<uint32_t>(result.framing.complete_dwords);
    snapshot_.resize(result.submitted_dwords);
    if (read_indirect) {
        std::vector<uint32_t> expanded;
        if (!expand_indirect_buffers(snapshot_, read_indirect, expanded, result.error)) {
            result.status = RingStatus::guest_read_failed;
            return result;
        }
        snapshot_ = std::move(expanded);
    }
    std::string error;
    GpuCommandWorker::TicketHandler completion;
    if (after_fence) {
        const uint32_t completed_read_pointer =
            (read_pointer_ + result.submitted_dwords) & ring_mask_;
        completion = [callback = std::move(after_fence),
                      completed_read_pointer](std::string& callback_error) {
            return callback(completed_read_pointer, callback_error);
        };
    }
    const bool submitted = async_submit
        ? worker.submit_async(std::move(snapshot_), result.worker_ticket,
                              error, std::move(completion))
        : worker.submit(std::move(snapshot_), result.worker_ticket, error,
                        std::move(completion));
    if (!submitted) {
        result.status = RingStatus::worker_rejected;
        result.error = std::move(error);
        return result;
    }
    read_pointer_ = (read_pointer_ + result.submitted_dwords) & ring_mask_;
    result.read_pointer_dwords = read_pointer_;
    result.status = RingStatus::queued;
    return result;
}

RingPumpResult GuestRingBuffer::pump(
    uint32_t guest_write_pointer_dwords, const ReadGuestDwords& read_guest,
    size_t max_dwords,
    const CommandProcessor::PacketHandler& type3_handler) {
    std::lock_guard state_lock(state_mutex_);
    RingPumpResult result{};
    result.read_pointer_dwords = read_pointer_;
    if (!valid_ || !processor_ || !read_guest) {
        result.status = RingStatus::invalid_configuration;
        return result;
    }
    if (guest_write_pointer_dwords >= ring_words_) {
        result.status = RingStatus::invalid_write_pointer;
        return result;
    }

    const uint32_t available = (guest_write_pointer_dwords - read_pointer_) & ring_mask_;
    result.available_dwords = available;
    if (!available || !max_dwords) {
        result.status = RingStatus::empty;
        return result;
    }
    const size_t count = std::min<size_t>(available, max_dwords);
    try {
        snapshot_.resize(count);
    } catch (const std::bad_alloc&) {
        result.status = RingStatus::out_of_memory;
        return result;
    }

    const uint32_t first_count = std::min<uint32_t>(
        static_cast<uint32_t>(count), ring_words_ - read_pointer_);
    if (!read_segment(read_pointer_,
                      std::span<uint32_t>(snapshot_).first(first_count),
                      read_guest) ||
        !read_segment(0,
                      std::span<uint32_t>(snapshot_).subspan(first_count),
                      read_guest)) {
        result.status = RingStatus::guest_read_failed;
        return result;
    }

    result.parse = processor_->process(snapshot_, type3_handler);
    read_pointer_ = (read_pointer_ +
                     static_cast<uint32_t>(result.parse.consumed_dwords)) &
                    ring_mask_;
    result.read_pointer_dwords = read_pointer_;
    result.status = result.parse.code == ParseCode::out_of_memory
        ? RingStatus::out_of_memory : RingStatus::processed;
    return result;
}

}  // namespace xenos_vk
