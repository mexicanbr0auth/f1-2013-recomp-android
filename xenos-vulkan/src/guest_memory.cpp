#include "xenos_vk/guest_memory.h"

#include <algorithm>
#include <array>
#include <limits>

namespace xenos_vk {
namespace {

bool valid_range(uint32_t address, size_t size) {
    return size <= uint64_t{1} + UINT32_MAX - address;
}

uint32_t decode_be32(const std::byte* bytes) {
    return (uint32_t(std::to_integer<uint8_t>(bytes[0])) << 24) |
           (uint32_t(std::to_integer<uint8_t>(bytes[1])) << 16) |
           (uint32_t(std::to_integer<uint8_t>(bytes[2])) << 8) |
            uint32_t(std::to_integer<uint8_t>(bytes[3]));
}

}  // namespace

bool GuestMemoryView::read_be32(uint32_t guest_address, uint32_t& value) const {
    std::array<std::byte, 4> bytes{};
    if (!read_bytes_ || (guest_address & 3u) ||
        !valid_range(guest_address, bytes.size()) ||
        !read_bytes_(guest_address, bytes)) {
        return false;
    }
    value = decode_be32(bytes.data());
    return true;
}

bool GuestMemoryView::read_be_dwords(uint32_t guest_address,
                                     std::span<uint32_t> output) const {
    if (!read_bytes_ || (guest_address & 3u) ||
        output.size() > std::numeric_limits<size_t>::max() / sizeof(uint32_t)) {
        return false;
    }
    const size_t byte_count = output.size_bytes();
    if (!valid_range(guest_address, byte_count)) return false;
    std::array<std::byte, 4096> chunk{};
    size_t done = 0;
    while (done < byte_count) {
        const size_t count = std::min(chunk.size(), byte_count - done);
        const auto bytes = std::span<std::byte>(chunk).first(count);
        if (!read_bytes_(guest_address + static_cast<uint32_t>(done), bytes))
            return false;
        for (size_t i = 0; i < count / 4; ++i)
            output[done / 4 + i] = decode_be32(bytes.data() + i * 4);
        done += count;
    }
    return true;
}

}  // namespace xenos_vk
