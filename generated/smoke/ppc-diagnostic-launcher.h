#pragma once
// Include the generated PPC configuration and context before this header.
#include "guest-arena.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <span>
#include <unordered_set>

namespace ppc_diagnostic {

struct Mapping {
    uint32_t guest;
    PPCFunc* host;
};

inline PPC_FUNC(unmapped_call) {
    (void)base;
    std::fprintf(stderr, "UNMAPPED PPC CALL target=0x%08x lr=0x%08llx\n",
        ctx.ctr.u32, static_cast<unsigned long long>(ctx.lr));
    const PPCRegister* gpr[32] = {&ctx.r0, &ctx.r1, &ctx.r2, &ctx.r3,
        &ctx.r4, &ctx.r5, &ctx.r6, &ctx.r7, &ctx.r8, &ctx.r9, &ctx.r10,
        &ctx.r11, &ctx.r12, &ctx.r13, &ctx.r14, &ctx.r15, &ctx.r16, &ctx.r17,
        &ctx.r18, &ctx.r19, &ctx.r20, &ctx.r21, &ctx.r22, &ctx.r23, &ctx.r24,
        &ctx.r25, &ctx.r26, &ctx.r27, &ctx.r28, &ctx.r29, &ctx.r30, &ctx.r31};
    for (unsigned i = 0; i < 32; ++i)
        std::fprintf(stderr, " r%-2u=0x%08x%s", i, gpr[i]->u32,
            (i % 4 == 3) ? "\n" : "");
    std::fprintf(stderr, " cr0=%u%u%u%u cr6=%u%u%u%u xer=%u%u%u ctr=0x%08x\n",
        ctx.cr0.lt, ctx.cr0.gt, ctx.cr0.eq, ctx.cr0.so,
        ctx.cr6.lt, ctx.cr6.gt, ctx.cr6.eq, ctx.cr6.so,
        ctx.xer.so, ctx.xer.ov, ctx.xer.ca, ctx.ctr.u32);
    std::_Exit(79);
}

inline constexpr bool valid_target(uint32_t target) {
    return target >= PPC_CODE_BASE && uint64_t(target) - PPC_CODE_BASE < PPC_CODE_SIZE &&
        target % 4 == 0;
}

inline void dispatch_checked(PPCContext& ctx, uint8_t* base, uint32_t target) {
    if (!valid_target(target)) {
        std::fprintf(stderr, "INVALID PPC TARGET 0x%08x (lr=0x%08llx)\n", target,
            static_cast<unsigned long long>(ctx.lr));
        std::_Exit(80);
    }
    auto* function = PPC_LOOKUP_FUNC(base, target);
    if (!function) unmapped_call(ctx, base);
    function(ctx, base);
}

// Accept an already mapped byte image (not an executable container). Only
// instantiate the layout defined by the supplied generic PPC configuration.
inline bool run(GuestArena& arena, std::span<const uint8_t> image,
                std::span<const Mapping> mappings, PPCFunc& entry,
                uint32_t stack_start, uint32_t stack_size, PPCContext& ctx) {
    constexpr uint64_t limit = uint64_t{1} << 32;
    static_assert(PPC_IMAGE_BASE < limit && PPC_IMAGE_SIZE <= limit - PPC_IMAGE_BASE);
    static_assert(PPC_CODE_SIZE && PPC_CODE_SIZE <= limit - PPC_CODE_BASE);
    static_assert(PPC_CODE_BASE % 4 == 0 && PPC_CODE_SIZE % 4 == 0);
    static_assert(sizeof(PPCFunc*) == 8);
    constexpr uint64_t table = PPC_IMAGE_BASE + PPC_IMAGE_SIZE;
    constexpr uint64_t table_bytes = uint64_t(PPC_CODE_SIZE) * 2;
    static_assert(table < limit && table_bytes <= limit - table);

    const long host_page = sysconf(_SC_PAGESIZE);
    if (host_page <= 0 || image.size() != PPC_IMAGE_SIZE || stack_size < 64)
        return false;
    const uint64_t page = host_page;
    const uint64_t table_size = ((table_bytes + page - 1) / page) * page;
    const uint64_t stack_end = uint64_t(stack_start) + stack_size;
    if (PPC_IMAGE_BASE % page || PPC_IMAGE_SIZE % page || stack_start % page ||
        stack_size % page || table_size > limit - table || stack_end > limit ||
        (uint64_t(stack_start) < table + table_size && stack_end > PPC_IMAGE_BASE))
        return false;

    std::unordered_set<uint32_t> seen;
    seen.reserve(mappings.size());
    for (const auto& mapping : mappings) {
        if (!mapping.host || !valid_target(mapping.guest) || !seen.insert(mapping.guest).second)
            return false;
    }

    constexpr int rw = PROT_READ | PROT_WRITE;
    if (!arena.protect(PPC_IMAGE_BASE, PPC_IMAGE_SIZE, rw) ||
        !arena.protect(table, table_size, rw) || !arena.protect(stack_start, stack_size, rw))
        return false;
    auto* base = arena.base();
    std::memcpy(base + PPC_IMAGE_BASE, image.data(), image.size());
    for (uint64_t offset = 0; offset < PPC_CODE_SIZE; offset += 4)
        PPC_LOOKUP_FUNC(base, PPC_CODE_BASE + offset) = unmapped_call;
    for (const auto& mapping : mappings)
        PPC_LOOKUP_FUNC(base, mapping.guest) = mapping.host;
    if (!arena.protect(table, table_size, PROT_READ))
        return false;
    ctx.r1.u64 = stack_end - 32;
    entry(ctx, base);
    return true;
}

} // namespace ppc_diagnostic
