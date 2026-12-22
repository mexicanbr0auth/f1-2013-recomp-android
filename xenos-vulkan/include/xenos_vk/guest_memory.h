#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <span>
#include <utility>

namespace xenos_vk {

// The callback must validate the full range and return a stable byte snapshot
// for the duration of the call. Runtime-owned guest-memory locking and guest
// publication ordering remain the callback owner's responsibility.
using ReadGuestBytes =
    std::function<bool(uint32_t guest_address, std::span<std::byte> output)>;

class GuestMemoryView {
public:
    explicit GuestMemoryView(ReadGuestBytes read_bytes)
        : read_bytes_(std::move(read_bytes)) {}

    bool read_be32(uint32_t guest_address, uint32_t& value) const;
    bool read_be_dwords(uint32_t guest_address,
                        std::span<uint32_t> output) const;

private:
    ReadGuestBytes read_bytes_;
};

}  // namespace xenos_vk
