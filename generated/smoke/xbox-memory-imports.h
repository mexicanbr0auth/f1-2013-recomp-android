#pragma once
#include "guest-arena.h"
#include "guest-virtual-memory.h"
#include <atomic>
#include <cstdio>

// Xbox 360 virtual-memory exports used by the translated title. This adapter
// is intentionally limited to guest virtual heaps backed by GuestArena; it is
// not a general kernel implementation or physical-memory allocator.
class XboxMemoryImports {
    GuestArena& arena_;
    GuestVirtualMemory& pages4k_;
    GuestVirtualMemory& pages64k_;
    std::atomic<unsigned> allocation_traces_{0};

    static constexpr uint32_t status_success = 0x00000000;
    static constexpr uint32_t status_invalid_parameter = 0xC000000D;
    static constexpr uint32_t status_no_memory = 0xC0000017;
    static constexpr uint32_t status_access_denied = 0xC0000022;
    static constexpr uint32_t status_not_allocated = 0xC00000A0;
    static constexpr uint32_t mem_commit = 0x00001000;
    static constexpr uint32_t mem_reserve = 0x00002000;
    static constexpr uint32_t mem_decommit = 0x00004000;
    static constexpr uint32_t mem_release = 0x00008000;
    static constexpr uint32_t mem_reset = 0x00080000;
    static constexpr uint32_t mem_top_down = 0x00100000;
    static constexpr uint32_t mem_nozero = 0x00800000;
    static constexpr uint32_t mem_large_pages = 0x20000000;
    static constexpr uint32_t mem_heap = 0x40000000;
    static constexpr uint32_t mem_16mb_pages = 0x80000000;

    bool valid_inout_pair(uint32_t base_ptr, uint32_t size_ptr) const {
        return base_ptr && size_ptr && base_ptr != size_ptr &&
            arena_.is_accessible(base_ptr, 4, PROT_READ | PROT_WRITE) &&
            arena_.is_accessible(size_ptr, 4, PROT_READ | PROT_WRITE);
    }

    GuestVirtualMemory* pool_for(uint32_t address) const {
        if (pages4k_.contains_address(address)) return &pages4k_;
        if (pages64k_.contains_address(address)) return &pages64k_;
        return nullptr;
    }

    static bool allocation_access(uint32_t flags, GuestVirtualMemory::Access& access) {
        // Match Xenia's XDK protection conversion. Guest code is translated,
        // so execute protection becomes host read or read/write permission.
        if (flags & (0x02 | 0x20)) access = GuestVirtualMemory::Access::read_only;
        else if (flags & (0x04 | 0x40))
            access = GuestVirtualMemory::Access::read_write;
        else access = GuestVirtualMemory::Access::no_access;
        return true;
    }

    static bool rounded_size(uint32_t raw, uint64_t page, uint64_t& rounded) {
        if (!raw || !page) return false;
        const uint64_t size = (raw & 0x80000000u) ?
            (uint64_t{1} << 32) - raw : raw;
        if (size > UINT64_MAX - (page - 1)) return false;
        rounded = ((size + page - 1) / page) * page;
        return rounded && rounded < GuestArena::guest_size;
    }

public:
    XboxMemoryImports(GuestArena& arena, GuestVirtualMemory& pages4k,
                      GuestVirtualMemory& pages64k)
        : arena_(arena), pages4k_(pages4k), pages64k_(pages64k) {}

    void NtAllocateVirtualMemory(PPCContext& ctx) {
        const uint32_t base_ptr = ctx.r3.u32;
        const uint32_t size_ptr = ctx.r4.u32;
        const uint32_t allocation_type = ctx.r5.u32;
        const uint32_t protection = ctx.r6.u32;
        const uint32_t debug_memory = ctx.r7.u32;
        struct FailureTrace {
            GuestArena& arena;
            PPCContext& ctx;
            uint32_t base_ptr, size_ptr, allocation_type, protection, debug_memory;
            ~FailureTrace() {
                const uint32_t status = ctx.r3.u32;
                if (!status) return;
                uint32_t base = 0, size = 0;
                arena.read_be32(base_ptr, base);
                arena.read_be32(size_ptr, size);
                std::fprintf(stderr,
                    "NtAllocateVirtualMemory failure status=0x%08x base=0x%08x size=0x%08x "
                    "type=0x%08x protect=0x%08x debug=0x%08x\n",
                    status, base, size, allocation_type, protection, debug_memory);
            }
        } failure_trace{arena_, ctx, base_ptr, size_ptr, allocation_type, protection, debug_memory};
        ctx.r3.u64 = status_invalid_parameter;

        if (!valid_inout_pair(base_ptr, size_ptr) || debug_memory) return;
        uint32_t requested = 0, raw_size = 0;
        if (!arena_.read_be32(base_ptr, requested) || !arena_.read_be32(size_ptr, raw_size) ||
            !raw_size) return;

        constexpr uint32_t supported = mem_commit | mem_reserve | mem_reset | mem_top_down |
            mem_nozero | mem_large_pages | mem_heap | mem_16mb_pages;
        if ((allocation_type & ~supported) ||
            !(allocation_type & (mem_commit | mem_reserve | mem_reset)) ||
            ((allocation_type & mem_reset) && allocation_type != mem_reset)) return;
        if (allocation_type & mem_reset) return; // RESET semantics are not implemented.

        GuestVirtualMemory* pool = requested ? pool_for(requested) :
            ((allocation_type & mem_large_pages) ? &pages64k_ : &pages4k_);
        if (!pool) return;
        const uint64_t page = pool->guest_page_size();
        GuestVirtualMemory::Access access;
        if (!allocation_access(protection, access)) return;
        uint64_t size = 0;
        if (!rounded_size(raw_size, page, size)) return;
        if (size > UINT32_MAX) {
            ctx.r3.u64 = status_no_memory;
            return;
        }

        const uint32_t address = requested ? uint32_t(uint64_t(requested) / page * page) : 0;
        bool new_reservation = false;
        uint32_t allocated = address;
        ctx.r3.u64 = status_no_memory;
        if (!requested) {
            const auto slot = pool->reserve(size, page, (allocation_type & mem_top_down) != 0);
            if (!slot) return;
            allocated = *slot;
            new_reservation = true;
        } else if (allocation_type & mem_reserve) {
            if (!pool->reserve_at(address, size, page)) return;
            new_reservation = true;
        } else if (!pool->contains_range(address, size)) {
            // Xenia's Xbox heap permits a fixed-address commit on pages that
            // were not explicitly reserved and promotes that range to a
            // reservation. Several retail titles rely on this XDK behavior.
            if (!(allocation_type & mem_commit) ||
                !pool->reserve_at(address, size, page)) return;
            new_reservation = true;
        }

        if ((allocation_type & mem_commit) && !pool->commit(allocated, size, access)) {
            if (new_reservation) pool->release(allocated);
            return;
        }
        if (!arena_.write_be32(base_ptr, allocated) ||
            !arena_.write_be32(size_ptr, uint32_t(size))) {
            if (new_reservation) pool->release(allocated);
            ctx.r3.u64 = status_access_denied;
            return;
        }
        ctx.r3.u64 = status_success;

        const unsigned trace = allocation_traces_.fetch_add(1, std::memory_order_relaxed);
        if (trace < 16) {
            std::fprintf(stderr,
                "NtAllocateVirtualMemory lr=0x%08llx base=0x%08x size=0x%08x "
                "type=0x%08x protect=0x%08x debug=0x%08x -> 0x%08x/0x%08llx\n",
                static_cast<unsigned long long>(ctx.lr), requested, raw_size,
                allocation_type, protection, debug_memory, allocated,
                static_cast<unsigned long long>(size));
        }
    }

    void NtFreeVirtualMemory(PPCContext& ctx) {
        const uint32_t base_ptr = ctx.r3.u32;
        const uint32_t size_ptr = ctx.r4.u32;
        const uint32_t free_type = ctx.r5.u32;
        const uint32_t debug_memory = ctx.r6.u32;
        ctx.r3.u64 = status_invalid_parameter;
        if (!valid_inout_pair(base_ptr, size_ptr) || debug_memory) return;
        uint32_t address = 0, raw_size = 0;
        if (!arena_.read_be32(base_ptr, address) || !arena_.read_be32(size_ptr, raw_size)) return;
        GuestVirtualMemory* pool = pool_for(address);
        if (!pool || !address) {
            ctx.r3.u64 = status_not_allocated;
            return;
        }

        uint32_t output_size = raw_size;
        if (free_type == mem_decommit) {
            const uint64_t page = pool->guest_page_size();
            uint64_t size = 0;
            if (!rounded_size(raw_size, page, size)) return;
            address = uint32_t(uint64_t(address) / page * page);
            if (!pool->decommit(address, size)) {
                ctx.r3.u64 = status_not_allocated;
                return;
            }
            output_size = uint32_t(size);
        } else if (free_type == mem_release) {
            uint64_t released_size = 0;
            if (!pool->release(address, &released_size)) {
                ctx.r3.u64 = status_not_allocated;
                return;
            }
            output_size = uint32_t(released_size);
        } else {
            return;
        }

        if (!arena_.write_be32(base_ptr, address) ||
            !arena_.write_be32(size_ptr, output_size)) {
            ctx.r3.u64 = status_access_denied;
            return;
        }
        ctx.r3.u64 = status_success;
    }
};
