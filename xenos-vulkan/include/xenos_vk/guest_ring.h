#pragma once

#include "xenos_vk/gpu_worker.h"
#include "xenos_vk/pm4.h"

#include <cstddef>
#include <cstdint>
#include <functional>
#include <mutex>
#include <span>
#include <string>
#include <vector>

namespace xenos_vk {

enum class RingStatus : uint8_t {
    processed,
    queued,
    empty,
    invalid_configuration,
    invalid_write_pointer,
    guest_read_failed,
    out_of_memory,
    incomplete_packet,
    framing_error,
    worker_rejected,
};

// read_pointer_dwords reflects words copied into the worker-owned immutable
// queue. worker_ticket must complete before a guest GPU-completion event is set.
struct RingSubmitResult {
    RingStatus status{RingStatus::empty};
    FramePrefixResult framing{};
    uint64_t worker_ticket{};
    uint32_t read_pointer_dwords{};
    uint32_t available_dwords{};
    uint32_t submitted_dwords{};
    std::string error;
};

struct RingPumpResult {
    RingStatus status{RingStatus::empty};
    ParseResult parse{};
    uint32_t read_pointer_dwords{};
    uint32_t available_dwords{};
};

// Guest-memory bridge must decode each guest big-endian dword to a host-order
// uint32_t. It must not retain the output span after returning.
using ReadGuestDwords =
    std::function<bool(uint32_t guest_address, std::span<uint32_t> output)>;

// Bounded, single-consumer view of an Xbox guest ring buffer. The guest
// single producer owns guest memory and publishes its write pointer (loaded
// after publication). Ring state changes are serialized internally. The async
// path copies complete packets before publishing them to the worker; the worker
// never reads the guest ring directly.
class GuestRingBuffer {
public:
    static constexpr uint32_t kMaximumBytes = 64u * 1024u * 1024u;

    GuestRingBuffer(uint32_t guest_base, uint32_t ring_bytes);
    GuestRingBuffer(uint32_t guest_base, uint32_t ring_bytes,
                    CommandProcessor& processor);

    bool valid() const noexcept { return valid_; }
    uint32_t read_pointer_dwords() const noexcept;
    uint32_t size_dwords() const noexcept { return ring_words_; }

    RingSubmitResult submit_available(
        uint32_t guest_write_pointer_dwords, const ReadGuestDwords& read_guest,
        GpuCommandWorker& worker, size_t max_dwords = static_cast<size_t>(-1),
        std::function<bool(uint32_t read_pointer_dwords,
                           std::string& error)> after_fence = {},
        const CommandProcessor::ReadIndirectBufferDwords& read_indirect = {},
        bool async_submit = false);

    RingPumpResult pump(uint32_t guest_write_pointer_dwords,
                        const ReadGuestDwords& read_guest,
                        size_t max_dwords = static_cast<size_t>(-1),
                        const CommandProcessor::PacketHandler& type3_handler = {});

private:
    bool read_segment(uint32_t first_dword, std::span<uint32_t> output,
                      const ReadGuestDwords& read_guest) const;

    uint32_t guest_base_{};
    uint32_t ring_words_{};
    uint32_t ring_mask_{};
    uint32_t read_pointer_{};
    mutable std::mutex state_mutex_;
    bool valid_{};
    CommandProcessor* processor_{};
    std::vector<uint32_t> snapshot_;
};

}  // namespace xenos_vk
