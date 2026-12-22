#pragma once
#include "guest-arena.h"
#include <map>
#include <mutex>
#include <optional>

// Guest virtual reservations backed lazily by the host's 4 GiB address range.
// guest_page_size models the Xbox heap's allocation granularity; host pages
// still determine the minimum mprotect unit.
class GuestVirtualMemory {
    GuestArena& arena_;
    const uint32_t first_;
    const uint64_t end_;
    const long host_page_;
    const uint64_t guest_page_;
    mutable std::mutex mutex_;
    std::map<uint32_t, uint64_t> reservations_;

    bool valid_pool() const {
        return arena_.valid() && host_page_ > 0 && first_ < end_ &&
            end_ <= GuestArena::guest_size && guest_page_ >= uint64_t(host_page_) &&
            guest_page_ % uint64_t(host_page_) == 0 && first_ % guest_page_ == 0 &&
            end_ % guest_page_ == 0;
    }

    bool contains_unlocked(uint32_t address, uint64_t length) const {
        auto next = reservations_.upper_bound(address);
        if (next == reservations_.begin() || !length) return false;
        const auto [base, size] = *--next;
        const uint64_t offset = uint64_t(address) - base;
        return offset < size && length <= size - offset;
    }

    bool decommit_unlocked(uint32_t address, uint64_t length) {
        return length && address % guest_page_ == 0 && length % guest_page_ == 0 &&
            contains_unlocked(address, length) && arena_.protect(address, length, PROT_NONE) &&
            madvise(arena_.base() + address, length, MADV_DONTNEED) == 0;
    }

    static bool round_up(uint64_t value, uint64_t alignment, uint64_t& result) {
        if (!value || !alignment || value > UINT64_MAX - (alignment - 1)) return false;
        result = ((value + alignment - 1) / alignment) * alignment;
        return true;
    }

    static uint64_t round_down(uint64_t value, uint64_t alignment) {
        return value / alignment * alignment;
    }

public:
    enum class Access { no_access, read_only, read_write };

    GuestVirtualMemory(GuestArena& arena, uint32_t first, uint64_t end,
                       uint64_t guest_page_size = 0)
        : arena_(arena), first_(first), end_(end), host_page_(sysconf(_SC_PAGESIZE)),
          guest_page_(guest_page_size ? guest_page_size :
              (host_page_ > 0 ? uint64_t(host_page_) : 0)) {}

    std::optional<uint32_t> reserve(uint64_t length, uint64_t alignment = 0,
                                    bool top_down = false) {
        std::lock_guard lock(mutex_);
        if (!valid_pool() || !length || length > end_ - first_) return std::nullopt;
        if (!alignment) alignment = guest_page_;
        if (alignment < guest_page_ || alignment % uint64_t(host_page_) != 0 ||
            alignment > end_ - first_) return std::nullopt;
        if (!round_up(length, alignment, length) || length > end_ - first_) return std::nullopt;

        if (top_down) {
            uint64_t cursor = end_;
            for (auto it = reservations_.rbegin(); it != reservations_.rend(); ++it) {
                if (cursor >= length) {
                    const uint64_t candidate = round_down(cursor - length, alignment);
                    if (candidate >= uint64_t(it->first) + it->second && candidate >= first_) {
                        reservations_.emplace(uint32_t(candidate), length);
                        return uint32_t(candidate);
                    }
                }
                cursor = it->first;
            }
            if (cursor >= length) {
                const uint64_t candidate = round_down(cursor - length, alignment);
                if (candidate >= first_) {
                    reservations_.emplace(uint32_t(candidate), length);
                    return uint32_t(candidate);
                }
            }
            return std::nullopt;
        }

        const auto align_up = [alignment](uint64_t value) {
            return ((value + alignment - 1) / alignment) * alignment;
        };
        uint64_t start = align_up(first_);
        for (const auto& [base, size] : reservations_) {
            if (start <= base && length <= uint64_t(base) - start) break;
            start = align_up(uint64_t(base) + size);
        }
        if (start >= end_ || length > end_ - start) return std::nullopt;
        reservations_.emplace(uint32_t(start), length);
        return uint32_t(start);
    }

    bool reserve_at(uint32_t address, uint64_t length, uint64_t alignment = 0) {
        std::lock_guard lock(mutex_);
        if (!valid_pool() || !length || address < first_ || address >= end_) return false;
        if (!alignment) alignment = guest_page_;
        if (alignment < guest_page_ || alignment % uint64_t(host_page_) != 0 ||
            address % alignment || length > end_ - address ||
            !round_up(length, alignment, length) || length > end_ - address) return false;
        const auto next = reservations_.lower_bound(address);
        if (next != reservations_.end() && uint64_t(address) + length > next->first)
            return false;
        if (next != reservations_.begin()) {
            auto previous = next;
            --previous;
            if (uint64_t(previous->first) + previous->second > address) return false;
        }
        reservations_.emplace_hint(next, address, length);
        return true;
    }

    // Revoke access and discard backing pages before reusing the address.
    bool release(uint32_t address, uint64_t* released_size = nullptr) {
        std::lock_guard lock(mutex_);
        const auto slot = reservations_.find(address);
        if (slot == reservations_.end()) return false;
        const auto length = slot->second;
        if (!decommit_unlocked(address, length)) return false;
        reservations_.erase(slot);
        if (released_size) *released_size = length;
        return true;
    }

    bool commit(uint32_t address, uint64_t length, Access access = Access::read_write) {
        std::lock_guard lock(mutex_);
        const int protection = access == Access::no_access ? PROT_NONE :
            access == Access::read_only ? PROT_READ : PROT_READ | PROT_WRITE;
        return length && address % guest_page_ == 0 && length % guest_page_ == 0 &&
            contains_unlocked(address, length) && arena_.protect(address, length, protection);
    }

    bool decommit(uint32_t address, uint64_t length) {
        std::lock_guard lock(mutex_);
        return decommit_unlocked(address, length);
    }

    bool contains_address(uint32_t address) const {
        return address >= first_ && uint64_t(address) < end_;
    }

    bool contains_range(uint32_t address, uint64_t length) const {
        std::lock_guard lock(mutex_);
        return contains_unlocked(address, length);
    }

    std::optional<uint64_t> allocation_size(uint32_t address) const {
        std::lock_guard lock(mutex_);
        const auto slot = reservations_.find(address);
        if (slot == reservations_.end()) return std::nullopt;
        return slot->second;
    }

    uint64_t guest_page_size() const { return guest_page_; }
};
