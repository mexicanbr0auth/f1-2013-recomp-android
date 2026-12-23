#pragma once
#include "guest-arena.h"
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <map>
#include <mutex>
#include <optional>
#include <sys/mman.h>
#include <utility>
#include <vector>

// Xbox 360 has 512 MiB physical aliases with page sizes selected by the
// allocation flags: A=64 KiB, C=16 MiB, E=4 KiB. The GuestArena backs these
// views with shared storage; this class tracks live physical extents.
// MmAllocatePhysicalMemoryEx without a page-size flag returns an A-alias
// VA (Xenia does the same); guest D3D's GPU-address encoding assumes it:
// addr = (VA & 0x1ffffffc) + ((((VA >> 20) & 0xfff) + 0x200) & 0x1000),
// which is exact for A/C VAs but adds a spurious 0x1000 for E VAs
// (rodada 12: shader ucode uploaded at heap+e8c0, IM_LOAD read heap+f8c0).
// Allocation granularity/placement stays 4 KiB for the default case so
// existing adjacency (identifier/descriptor pages below the D3D heap)
// is unchanged; only the returned alias letter changes.
class XboxPhysicalMemory {
    static constexpr uint64_t physical_size_ = 0x20000000ull;
    static constexpr uint64_t alias_a_ = 0xA0000000ull;
    static constexpr uint64_t alias_c_ = 0xC0000000ull;
    static constexpr uint64_t alias_e_ = 0xE0000000ull;
    static constexpr uint32_t large_pages_ = 0x20000000u;
    static constexpr uint32_t pages_16m_ = 0x80000000u;
    static constexpr uint32_t read_only_ = 0x00000002u;
    static constexpr uint32_t read_write_ = 0x00000004u;
    static constexpr uint32_t no_cache_ = 0x00000200u;
    static constexpr uint32_t write_combine_ = 0x00000400u;

    struct Allocation {
        uint64_t id;
        uint64_t physical;
        uint64_t size;
        bool reserved;
    };
    GuestArena& arena_;
    mutable std::mutex mutex_;
    std::map<uint32_t, Allocation> allocations_; // keyed by guest alias address
    uint64_t next_allocation_id_ = 1;
    // r55 frente A: sobe em todo allocate/release bem-sucedido (unico
    // caminho que muda o conjunto de alocacoes fisicas e a protecao dos
    // aliases A/C/E; grep: arena_.protect em alias fisico so aqui).
    // Cache de intervalo do read_guest valida contra isto sem lock.
    mutable std::atomic<uint64_t> generation_{1};

    static bool round_up(uint64_t value, uint64_t alignment, uint64_t& output) {
        if (!alignment || value > UINT64_MAX - (alignment - 1)) return false;
        output = ((value + alignment - 1) / alignment) * alignment;
        return true;
    }
    static uint64_t round_down(uint64_t value, uint64_t alignment) {
        return value / alignment * alignment;
    }
    static uint64_t alias_base_for_page(uint64_t page_size) {
        // Default (4 KiB granularity, no page flag) still returns an
        // A-alias VA; see header comment. No known flag selects E here.
        return page_size == 0x1000000ull ? alias_c_ : alias_a_;
    }
    static bool physical_offset(uint32_t address, uint64_t& offset) {
        const uint64_t value = address;
        if (value >= alias_a_ && value < alias_a_ + physical_size_) {
            offset = value - alias_a_;
            return true;
        }
        if (value >= alias_c_ && value < alias_c_ + physical_size_) {
            offset = value - alias_c_;
            return true;
        }
        if (value >= alias_e_ && value < alias_e_ + physical_size_) {
            offset = value - alias_e_;
            return true;
        }
        return false;
    }

public:
    struct AllocationIdentity {
        uint64_t id;
        uint32_t guest_base;
        uint32_t physical_base;
        uint64_t size;
        bool reserved;
    };

    explicit XboxPhysicalMemory(GuestArena& arena) : arena_(arena) {
        // Retain the startup diagnostic's reserved 64 KiB physical extent.
        allocations_.emplace(0xAD000000u,
            Allocation{0, 0x0D000000ull, 0x10000ull, true});
    }

    // The ID is per allocation lifetime, so a freed-and-reused address gets
    // a new ID and cannot be mistaken for the old backing object.
    std::optional<AllocationIdentity> allocation_identity(
            uint32_t guest_address, uint64_t length = 1) const {
        if (!length) return std::nullopt;
        std::lock_guard lock(mutex_);
        for (const auto& [guest, allocation] : allocations_) {
            if (guest_address < guest) continue;
            const uint64_t delta = uint64_t(guest_address) - guest;
            if (delta > allocation.size || length > allocation.size - delta)
                continue;
            return AllocationIdentity{allocation.id, guest,
                uint32_t(allocation.physical), allocation.size,
                allocation.reserved};
        }
        return std::nullopt;
    }

    std::optional<uint32_t> allocate(uint32_t flags, uint32_t requested_size,
            uint32_t protection, uint32_t min_physical, uint32_t max_physical,
            uint32_t requested_alignment) {
        (void)flags; // Allocation type hints do not select the page-size heap.
        if (!requested_size || min_physical > max_physical) return std::nullopt;
        const uint32_t page_flags = protection & (large_pages_ | pages_16m_);
        if (page_flags == (large_pages_ | pages_16m_)) return std::nullopt;
        const uint64_t page_size = page_flags & pages_16m_ ? 0x1000000ull :
            page_flags & large_pages_ ? 0x10000ull : 0x1000ull;
        const uint64_t alias_base = alias_base_for_page(page_size);
        const uint32_t base_protection = protection & (read_only_ | read_write_);
        const uint32_t known_other = large_pages_ | pages_16m_ | no_cache_ | write_combine_;
        if ((base_protection != read_only_ && base_protection != read_write_) ||
            (protection & ~(read_only_ | read_write_ | known_other))) return std::nullopt;

        uint64_t size = 0, alignment = page_size;
        if (!round_up(requested_size, page_size, size) ||
            !round_up(requested_alignment ? requested_alignment : page_size,
                      page_size, alignment)) return std::nullopt;
        const uint64_t range_begin = min_physical;
        const uint64_t range_end = std::min(physical_size_, uint64_t(max_physical) + 1);
        if (range_begin >= range_end || size > range_end - range_begin) return std::nullopt;

        std::lock_guard lock(mutex_);
        std::vector<std::pair<uint64_t, uint64_t>> occupied;
        occupied.reserve(allocations_.size());
        for (const auto& [guest, allocation] : allocations_) {
            (void)guest;
            occupied.emplace_back(allocation.physical,
                                  allocation.physical + allocation.size);
        }
        std::sort(occupied.begin(), occupied.end());

        uint64_t upper = range_end;
        uint64_t candidate = 0;
        bool found = false;
        for (auto it = occupied.rbegin(); it != occupied.rend(); ++it) {
            const uint64_t occupied_begin = it->first;
            const uint64_t occupied_end = it->second;
            if (occupied_begin >= range_end || occupied_end <= range_begin) continue;
            const uint64_t gap_begin = std::max(range_begin, occupied_end);
            if (upper >= size) {
                const uint64_t aligned = round_down(upper - size, alignment);
                if (aligned >= gap_begin && aligned + size <= upper) {
                    candidate = aligned;
                    found = true;
                    break;
                }
            }
            upper = std::min(upper, occupied_begin);
            if (upper <= range_begin) break;
        }
        if (!found && upper >= size) {
            candidate = round_down(upper - size, alignment);
            found = candidate >= range_begin && candidate + size <= upper;
        }

        const uint64_t guest_address = alias_base + candidate;
        if (!found || guest_address > UINT32_MAX ||
            !arena_.protect(uint32_t(guest_address), size, PROT_READ | PROT_WRITE))
            return std::nullopt;
        std::memset(arena_.base() + guest_address, 0, size);
        if (base_protection == read_only_ &&
            !arena_.protect(uint32_t(guest_address), size, PROT_READ)) {
            (void)arena_.protect(uint32_t(guest_address), size, PROT_NONE);
            (void)madvise(arena_.base() + guest_address, size, MADV_DONTNEED);
            return std::nullopt;
        }
        allocations_.emplace(uint32_t(guest_address),
                             Allocation{next_allocation_id_++, candidate, size, false});
        generation_.fetch_add(1, std::memory_order_acq_rel);
        return uint32_t(guest_address);
    }

    // Resolve any tracked guest alias to its physical offset.
    std::optional<uint32_t> physical_address(uint32_t guest_address,
                                              uint64_t length) const {
        if (!length) return std::nullopt;
        uint64_t offset = 0;
        if (!physical_offset(guest_address, offset) ||
            length > physical_size_ - offset) return std::nullopt;
        std::lock_guard lock(mutex_);
        bool tracked = false;
        for (const auto& [allocation_guest, allocation] : allocations_) {
            (void)allocation_guest;
            if (offset >= allocation.physical) {
                const uint64_t delta = offset - allocation.physical;
                if (delta <= allocation.size && length <= allocation.size - delta) {
                    tracked = true;
                    break;
                }
            }
        }
        if (!tracked || !arena_.is_accessible(guest_address, length, PROT_READ))
            return std::nullopt;
        return uint32_t(offset);
    }

    uint64_t generation() const {
        return generation_.load(std::memory_order_acquire);
    }

    // r55 frente A: mesma resolucao legada (scan sob mutex, primeira
    // alocacao que contem o range, is_accessible no alias dela), mas
    // devolve tambem o intervalo inteiro da alocacao + generation
    // snapshot tirado sob o mesmo lock, p/ o cache TLS do read_guest
    // servir leituras seguintes dentro do intervalo sem lock/scan
    // enquanto generation() nao mudar.
    std::optional<uint32_t> resolve_interval(
            uint32_t physical, uint64_t length, bool write,
            uint32_t& interval_physical, uint64_t& interval_size,
            uint32_t& interval_guest, uint64_t& interval_generation) const {
        if (!length || physical >= physical_size_ ||
            length > physical_size_ - physical) return std::nullopt;
        std::lock_guard lock(mutex_);
        for (const auto& [guest, allocation] : allocations_) {
            if (physical < allocation.physical) continue;
            const uint64_t delta = uint64_t(physical) - allocation.physical;
            if (delta > allocation.size || length > allocation.size - delta) continue;
            const uint64_t address = uint64_t(guest) + delta;
            if (address > UINT32_MAX ||
                !arena_.is_accessible(uint32_t(address), length,
                                      write ? PROT_WRITE : PROT_READ))
                return std::nullopt;
            interval_physical = uint32_t(allocation.physical);
            interval_size = allocation.size;
            interval_guest = guest;
            interval_generation =
                generation_.load(std::memory_order_relaxed);
            return uint32_t(address);
        }
        return std::nullopt;
    }

    std::optional<uint32_t> guest_address_from_physical(uint32_t physical,
                                                         uint64_t length,
                                                         bool write = false) const {
        uint32_t interval_physical = 0, interval_guest = 0;
        uint64_t interval_size = 0, interval_generation = 0;
        return resolve_interval(physical, length, write, interval_physical,
                                interval_size, interval_guest,
                                interval_generation);
    }

    bool release(uint32_t address) {
        std::lock_guard lock(mutex_);
        auto it = allocations_.find(address);
        if (it == allocations_.end() || it->second.reserved) return false;
        const uint64_t size = it->second.size;
        // Physical RAM remains addressable through the A/C/E mirrors after an
        // allocation is freed; release changes allocator ownership, not the
        // underlying physical alias mappings.
        if (!arena_.protect(address, size, PROT_READ | PROT_WRITE)) return false;
        allocations_.erase(it);
        generation_.fetch_add(1, std::memory_order_acq_rel);
        return true;
    }
};
