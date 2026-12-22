#pragma once
#include <cstdint>
#include <cstring>
#include <span>

// Minimal module metadata for the observed executable-header lookup ABI.
namespace guest_module {
inline constexpr uint32_t variable = 0x93010100;
inline constexpr uint32_t module = 0x93010200;
inline constexpr uint32_t header = 0x93020000;

inline uint32_t be32(const uint8_t* p) {
    uint32_t v;
    std::memcpy(&v, p, 4);
    return __builtin_bswap32(v);
}
inline void put32(uint8_t* p, uint32_t v) {
    v = __builtin_bswap32(v);
    std::memcpy(p, &v, 4);
}
inline bool valid_header(std::span<const uint8_t> bytes) {
    return bytes.size() >= 24 && be32(bytes.data()) == 0x58455832 &&
        be32(bytes.data() + 8) == bytes.size() &&
        be32(bytes.data() + 20) <= (bytes.size() - 24) / 8;
}
}
