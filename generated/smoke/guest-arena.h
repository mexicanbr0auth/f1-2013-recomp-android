#pragma once
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <sys/mman.h>
#include <sys/syscall.h>
#include <unistd.h>
#include <vector>
#include <fcntl.h>

#ifndef MFD_CLOEXEC
#define MFD_CLOEXEC 0x0001U
#endif

// One contiguous 4 GiB guest virtual range. Physical RAM aliases share a
// 512 MiB memfd, while each guest page table view remains independently mapped.
class GuestArena {
    static constexpr uint64_t size = uint64_t{1} << 32;
    static constexpr uint64_t physical_size = 0x20000000ull;
    void* allocation_;
    int physical_fd_ = -1;
    bool physical_aliases_valid_ = false;
    const long page_size_;
    mutable std::mutex mutex_;
    std::vector<uint8_t> page_permissions_;

    bool valid_range(uint32_t address, uint64_t length) const {
        return valid() && page_size_ > 0 && length && length <= size - address &&
            address % page_size_ == 0 && length % page_size_ == 0;
    }

    bool accessible_unlocked(uint32_t address, uint64_t length, int required) const {
        if (!valid() || page_size_ <= 0 || !length || length > size - address) return false;
        const size_t first = address / size_t(page_size_);
        const size_t last = (address + length - 1) / size_t(page_size_);
        if (last >= page_permissions_.size()) return false;
        for (size_t i = first; i <= last; ++i)
            if ((page_permissions_[i] & required) != required) return false;
        return true;
    }

    bool map_physical_aliases() {
        physical_fd_ = int(syscall(SYS_memfd_create, "f1-guest-physical", MFD_CLOEXEC));
        if (physical_fd_ < 0 || ftruncate(physical_fd_, off_t(physical_size)) != 0) return false;
        constexpr uint64_t aliases[] = {0xA0000000ull, 0xC0000000ull, 0xE0000000ull};
        for (uint64_t alias : aliases) {
            void* expected = base() + alias;
            void* mapped = mmap(expected, physical_size, PROT_READ | PROT_WRITE,
                MAP_SHARED | MAP_FIXED | MAP_NORESERVE, physical_fd_, 0);
            if (mapped == MAP_FAILED || mapped != expected) return false;
        }
        physical_aliases_valid_ = true;
        if (page_size_ <= 0 || physical_size % uint64_t(page_size_)) return false;
        for (uint64_t alias : aliases) {
            const size_t first = size_t(alias / uint64_t(page_size_));
            const size_t count = size_t(physical_size / uint64_t(page_size_));
            std::fill_n(page_permissions_.begin() + first, count,
                        uint8_t(PROT_READ | PROT_WRITE));
        }
        return true;
    }

public:
    static constexpr uint64_t guest_size = size;

    GuestArena()
        : allocation_(mmap(nullptr, size, PROT_NONE,
              MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0)),
          page_size_(sysconf(_SC_PAGESIZE)),
          page_permissions_(page_size_ > 0 ? size_t(size / page_size_) : 0, 0) {
        if (allocation_ == MAP_FAILED || page_size_ <= 0 || !map_physical_aliases()) {
            if (physical_fd_ >= 0) close(physical_fd_);
            physical_fd_ = -1;
            if (allocation_ != MAP_FAILED) munmap(allocation_, size);
            allocation_ = MAP_FAILED;
            physical_aliases_valid_ = false;
        }
    }
    GuestArena(const GuestArena&) = delete;
    GuestArena& operator=(const GuestArena&) = delete;
    ~GuestArena() {
        if (allocation_ != MAP_FAILED) munmap(allocation_, size);
        if (physical_fd_ >= 0) close(physical_fd_);
    }

    bool valid() const { return allocation_ != MAP_FAILED && physical_aliases_valid_; }
    uint8_t* base() { return static_cast<uint8_t*>(allocation_); }
    const uint8_t* base() const { return static_cast<const uint8_t*>(allocation_); }
    long page_size() const { return page_size_; }

    bool protect(uint32_t address, uint64_t length, int permissions) {
        if (!valid_range(address, length)) return false;
        std::lock_guard lock(mutex_);
        if (mprotect(base() + address, length, permissions) != 0) return false;
        const size_t first = address / size_t(page_size_);
        const size_t count = length / size_t(page_size_);
        std::fill_n(page_permissions_.begin() + first, count, uint8_t(permissions));
        return true;
    }

    bool is_accessible(uint32_t address, uint64_t length, int required) const {
        std::lock_guard lock(mutex_);
        return accessible_unlocked(address, length, required);
    }

    bool read_be32(uint32_t address, uint32_t& value) const {
        std::lock_guard lock(mutex_);
        if (address % alignof(uint32_t) ||
            !accessible_unlocked(address, sizeof(value), PROT_READ)) return false;
        std::memcpy(&value, static_cast<const uint8_t*>(allocation_) + address, sizeof(value));
        value = __builtin_bswap32(value);
        return true;
    }

    bool write_be32(uint32_t address, uint32_t value) {
        std::lock_guard lock(mutex_);
        if (address % alignof(uint32_t) ||
            !accessible_unlocked(address, sizeof(value), PROT_WRITE)) return false;
        value = __builtin_bswap32(value);
        std::memcpy(base() + address, &value, sizeof(value));
        return true;
    }

    // Find a NUL within a bounded guest range without reading through an
    // unmapped page. If no NUL occurs, length is set to max_length.
    bool c_string_length(uint32_t address, size_t max_length, size_t& length) const {
        std::lock_guard lock(mutex_);
        length = 0;
        if (!valid() || page_size_ <= 0 || !max_length ||
            max_length > size - address) return false;
        size_t scanned = 0;
        while (scanned < max_length) {
            const uint64_t current = uint64_t(address) + scanned;
            const size_t in_page = size_t(current % size_t(page_size_));
            const size_t chunk = std::min(max_length - scanned,
                size_t(page_size_) - in_page);
            if (!accessible_unlocked(uint32_t(current), chunk, PROT_READ)) return false;
            const auto* bytes = base() + current;
            const auto* terminator = static_cast<const uint8_t*>(std::memchr(bytes, 0, chunk));
            if (terminator) {
                length = scanned + size_t(terminator - bytes);
                return true;
            }
            scanned += chunk;
        }
        length = max_length;
        return true;
    }

    bool read_bytes(uint32_t address, void* destination, size_t length) const {
        std::lock_guard lock(mutex_);
        if (!destination || !length ||
            !accessible_unlocked(address, length, PROT_READ)) return false;
        std::memcpy(destination, base() + address, length);
        return true;
    }

    bool write_bytes(uint32_t address, const void* source, size_t length) {
        std::lock_guard lock(mutex_);
        if (!source || !length ||
            !accessible_unlocked(address, length, PROT_WRITE)) return false;
        std::memcpy(base() + address, source, length);
        return true;
    }
};
