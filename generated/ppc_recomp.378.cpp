#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_8314F1B0"))) PPC_WEAK_FUNC(sub_8314F1B0);
PPC_FUNC_IMPL(__imp__sub_8314F1B0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// addi r31,r11,2916
	ctx.r31.s64 = ctx.r11.s64 + 2916;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x8314F1D0;
	sub_822CA9E8(ctx, base);
	// lis r10,-32152
	ctx.r10.s64 = -2107113472;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,19168
	ctx.r9.s64 = ctx.r10.s64 + 19168;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8314F1E8;
	sub_822CA060(ctx, base);
	// ld r8,88(r1)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r1.u32 + 88);
	// std r8,0(r3)
	PPC_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F204"))) PPC_WEAK_FUNC(sub_8314F204);
PPC_FUNC_IMPL(__imp__sub_8314F204) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F208"))) PPC_WEAK_FUNC(sub_8314F208);
PPC_FUNC_IMPL(__imp__sub_8314F208) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// addi r31,r11,-13220
	ctx.r31.s64 = ctx.r11.s64 + -13220;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x8314F228;
	sub_822CA9E8(ctx, base);
	// lis r10,-32152
	ctx.r10.s64 = -2107113472;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,19584
	ctx.r9.s64 = ctx.r10.s64 + 19584;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8314F240;
	sub_822CA060(ctx, base);
	// ld r8,88(r1)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r1.u32 + 88);
	// std r8,0(r3)
	PPC_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F25C"))) PPC_WEAK_FUNC(sub_8314F25C);
PPC_FUNC_IMPL(__imp__sub_8314F25C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F260"))) PPC_WEAK_FUNC(sub_8314F260);
PPC_FUNC_IMPL(__imp__sub_8314F260) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// addi r31,r11,2948
	ctx.r31.s64 = ctx.r11.s64 + 2948;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x8314F280;
	sub_822CA9E8(ctx, base);
	// lis r10,-32152
	ctx.r10.s64 = -2107113472;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,19760
	ctx.r9.s64 = ctx.r10.s64 + 19760;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8314F298;
	sub_822CA060(ctx, base);
	// ld r8,88(r1)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r1.u32 + 88);
	// std r8,0(r3)
	PPC_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F2B4"))) PPC_WEAK_FUNC(sub_8314F2B4);
PPC_FUNC_IMPL(__imp__sub_8314F2B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F2B8"))) PPC_WEAK_FUNC(sub_8314F2B8);
PPC_FUNC_IMPL(__imp__sub_8314F2B8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// addi r31,r11,2984
	ctx.r31.s64 = ctx.r11.s64 + 2984;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x8314F2D8;
	sub_822CA9E8(ctx, base);
	// lis r10,-32150
	ctx.r10.s64 = -2106982400;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-14608
	ctx.r9.s64 = ctx.r10.s64 + -14608;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8314F2F0;
	sub_822CA060(ctx, base);
	// ld r8,88(r1)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r1.u32 + 88);
	// std r8,0(r3)
	PPC_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F30C"))) PPC_WEAK_FUNC(sub_8314F30C);
PPC_FUNC_IMPL(__imp__sub_8314F30C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F310"))) PPC_WEAK_FUNC(sub_8314F310);
PPC_FUNC_IMPL(__imp__sub_8314F310) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// addi r31,r11,3008
	ctx.r31.s64 = ctx.r11.s64 + 3008;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x8314F330;
	sub_822CA9E8(ctx, base);
	// lis r10,-32152
	ctx.r10.s64 = -2107113472;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,19952
	ctx.r9.s64 = ctx.r10.s64 + 19952;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8314F348;
	sub_822CA060(ctx, base);
	// ld r8,88(r1)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r1.u32 + 88);
	// std r8,0(r3)
	PPC_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F364"))) PPC_WEAK_FUNC(sub_8314F364);
PPC_FUNC_IMPL(__imp__sub_8314F364) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F368"))) PPC_WEAK_FUNC(sub_8314F368);
PPC_FUNC_IMPL(__imp__sub_8314F368) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// addi r31,r11,3032
	ctx.r31.s64 = ctx.r11.s64 + 3032;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x8314F388;
	sub_822CA9E8(ctx, base);
	// lis r10,-32152
	ctx.r10.s64 = -2107113472;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,20144
	ctx.r9.s64 = ctx.r10.s64 + 20144;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8314F3A0;
	sub_822CA060(ctx, base);
	// ld r8,88(r1)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r1.u32 + 88);
	// std r8,0(r3)
	PPC_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F3BC"))) PPC_WEAK_FUNC(sub_8314F3BC);
PPC_FUNC_IMPL(__imp__sub_8314F3BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F3C0"))) PPC_WEAK_FUNC(sub_8314F3C0);
PPC_FUNC_IMPL(__imp__sub_8314F3C0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// addi r31,r11,3056
	ctx.r31.s64 = ctx.r11.s64 + 3056;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x8314F3E0;
	sub_822CA9E8(ctx, base);
	// lis r10,-32152
	ctx.r10.s64 = -2107113472;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,20336
	ctx.r9.s64 = ctx.r10.s64 + 20336;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8314F3F8;
	sub_822CA060(ctx, base);
	// ld r8,88(r1)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r1.u32 + 88);
	// std r8,0(r3)
	PPC_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F414"))) PPC_WEAK_FUNC(sub_8314F414);
PPC_FUNC_IMPL(__imp__sub_8314F414) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F418"))) PPC_WEAK_FUNC(sub_8314F418);
PPC_FUNC_IMPL(__imp__sub_8314F418) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// addi r31,r11,3080
	ctx.r31.s64 = ctx.r11.s64 + 3080;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x8314F438;
	sub_822CA9E8(ctx, base);
	// lis r10,-32152
	ctx.r10.s64 = -2107113472;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,20536
	ctx.r9.s64 = ctx.r10.s64 + 20536;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8314F450;
	sub_822CA060(ctx, base);
	// ld r8,88(r1)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r1.u32 + 88);
	// std r8,0(r3)
	PPC_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F46C"))) PPC_WEAK_FUNC(sub_8314F46C);
PPC_FUNC_IMPL(__imp__sub_8314F46C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F470"))) PPC_WEAK_FUNC(sub_8314F470);
PPC_FUNC_IMPL(__imp__sub_8314F470) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// addi r31,r11,3108
	ctx.r31.s64 = ctx.r11.s64 + 3108;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x8314F490;
	sub_822CA9E8(ctx, base);
	// lis r10,-32152
	ctx.r10.s64 = -2107113472;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,20728
	ctx.r9.s64 = ctx.r10.s64 + 20728;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8314F4A8;
	sub_822CA060(ctx, base);
	// ld r8,88(r1)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r1.u32 + 88);
	// std r8,0(r3)
	PPC_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F4C4"))) PPC_WEAK_FUNC(sub_8314F4C4);
PPC_FUNC_IMPL(__imp__sub_8314F4C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F4C8"))) PPC_WEAK_FUNC(sub_8314F4C8);
PPC_FUNC_IMPL(__imp__sub_8314F4C8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// addi r31,r11,3132
	ctx.r31.s64 = ctx.r11.s64 + 3132;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x8314F4E8;
	sub_822CA9E8(ctx, base);
	// lis r10,-32152
	ctx.r10.s64 = -2107113472;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,20928
	ctx.r9.s64 = ctx.r10.s64 + 20928;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8314F500;
	sub_822CA060(ctx, base);
	// ld r8,88(r1)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r1.u32 + 88);
	// std r8,0(r3)
	PPC_STORE_U64(ctx.r3.u32 + 0, ctx.r8.u64);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F51C"))) PPC_WEAK_FUNC(sub_8314F51C);
PPC_FUNC_IMPL(__imp__sub_8314F51C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F520"))) PPC_WEAK_FUNC(sub_8314F520);
PPC_FUNC_IMPL(__imp__sub_8314F520) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// addi r3,r11,23308
	ctx.r3.s64 = ctx.r11.s64 + 23308;
	// bl 0x82661398
	ctx.lr = 0x8314F538;
	sub_82661398(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,28792
	ctx.r3.s64 = ctx.r10.s64 + 28792;
	// bl 0x82ae4088
	ctx.lr = 0x8314F544;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F554"))) PPC_WEAK_FUNC(sub_8314F554);
PPC_FUNC_IMPL(__imp__sub_8314F554) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F558"))) PPC_WEAK_FUNC(sub_8314F558);
PPC_FUNC_IMPL(__imp__sub_8314F558) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31958
	ctx.r10.s64 = -2094399488;
	// addi r4,r11,-7088
	ctx.r4.s64 = ctx.r11.s64 + -7088;
	// addi r3,r10,-3408
	ctx.r3.s64 = ctx.r10.s64 + -3408;
	// bl 0x82683d60
	ctx.lr = 0x8314F578;
	sub_82683D60(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,29328
	ctx.r3.s64 = ctx.r9.s64 + 29328;
	// bl 0x82ae4088
	ctx.lr = 0x8314F584;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F594"))) PPC_WEAK_FUNC(sub_8314F594);
PPC_FUNC_IMPL(__imp__sub_8314F594) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F598"))) PPC_WEAK_FUNC(sub_8314F598);
PPC_FUNC_IMPL(__imp__sub_8314F598) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,22831
	ctx.r10.s64 = 1496252416;
	// lis r9,-25085
	ctx.r9.s64 = -1643970560;
	// lis r8,-1917
	ctx.r8.s64 = -125632512;
	// lis r7,5345
	ctx.r7.s64 = 350289920;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8384
	ctx.r5.s64 = ctx.r11.s64 + 8384;
	// ori r4,r10,41035
	ctx.r4.u64 = ctx.r10.u64 | 41035;
	// ori r3,r9,30060
	ctx.r3.u64 = ctx.r9.u64 | 30060;
	// ori r11,r8,49882
	ctx.r11.u64 = ctx.r8.u64 | 49882;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,14007
	ctx.r10.u64 = ctx.r7.u64 | 14007;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F5E0"))) PPC_WEAK_FUNC(sub_8314F5E0);
PPC_FUNC_IMPL(__imp__sub_8314F5E0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,4096
	ctx.r10.s64 = 268435456;
	// lis r9,4097
	ctx.r9.s64 = 268500992;
	// lis r8,4098
	ctx.r8.s64 = 268566528;
	// lis r7,4099
	ctx.r7.s64 = 268632064;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8048
	ctx.r5.s64 = ctx.r11.s64 + 8048;
	// ori r4,r10,2566
	ctx.r4.u64 = ctx.r10.u64 | 2566;
	// ori r3,r9,2830
	ctx.r3.u64 = ctx.r9.u64 | 2830;
	// ori r11,r8,3080
	ctx.r11.u64 = ctx.r8.u64 | 3080;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,3343
	ctx.r10.u64 = ctx.r7.u64 | 3343;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F628"))) PPC_WEAK_FUNC(sub_8314F628);
PPC_FUNC_IMPL(__imp__sub_8314F628) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,8464
	ctx.r8.s64 = ctx.r10.s64 + 8464;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F648"))) PPC_WEAK_FUNC(sub_8314F648);
PPC_FUNC_IMPL(__imp__sub_8314F648) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,8096
	ctx.r8.s64 = ctx.r10.s64 + 8096;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F668"))) PPC_WEAK_FUNC(sub_8314F668);
PPC_FUNC_IMPL(__imp__sub_8314F668) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,7776
	ctx.r8.s64 = ctx.r10.s64 + 7776;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F688"))) PPC_WEAK_FUNC(sub_8314F688);
PPC_FUNC_IMPL(__imp__sub_8314F688) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,8192
	ctx.r8.s64 = ctx.r10.s64 + 8192;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F6A8"))) PPC_WEAK_FUNC(sub_8314F6A8);
PPC_FUNC_IMPL(__imp__sub_8314F6A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,7888
	ctx.r8.s64 = ctx.r10.s64 + 7888;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F6C8"))) PPC_WEAK_FUNC(sub_8314F6C8);
PPC_FUNC_IMPL(__imp__sub_8314F6C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,7792
	ctx.r8.s64 = ctx.r10.s64 + 7792;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F6E4"))) PPC_WEAK_FUNC(sub_8314F6E4);
PPC_FUNC_IMPL(__imp__sub_8314F6E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F6E8"))) PPC_WEAK_FUNC(sub_8314F6E8);
PPC_FUNC_IMPL(__imp__sub_8314F6E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,8144
	ctx.r8.s64 = ctx.r10.s64 + 8144;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F708"))) PPC_WEAK_FUNC(sub_8314F708);
PPC_FUNC_IMPL(__imp__sub_8314F708) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,7664
	ctx.r8.s64 = ctx.r10.s64 + 7664;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F728"))) PPC_WEAK_FUNC(sub_8314F728);
PPC_FUNC_IMPL(__imp__sub_8314F728) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,2047
	ctx.r10.s64 = 2047;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,11008
	ctx.r8.s64 = ctx.r9.s64 + 11008;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F74C"))) PPC_WEAK_FUNC(sub_8314F74C);
PPC_FUNC_IMPL(__imp__sub_8314F74C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F750"))) PPC_WEAK_FUNC(sub_8314F750);
PPC_FUNC_IMPL(__imp__sub_8314F750) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,1023
	ctx.r10.s64 = 1023;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,7760
	ctx.r8.s64 = ctx.r9.s64 + 7760;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F774"))) PPC_WEAK_FUNC(sub_8314F774);
PPC_FUNC_IMPL(__imp__sub_8314F774) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F778"))) PPC_WEAK_FUNC(sub_8314F778);
PPC_FUNC_IMPL(__imp__sub_8314F778) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,7808
	ctx.r10.s64 = ctx.r11.s64 + 7808;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F78C"))) PPC_WEAK_FUNC(sub_8314F78C);
PPC_FUNC_IMPL(__imp__sub_8314F78C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F790"))) PPC_WEAK_FUNC(sub_8314F790);
PPC_FUNC_IMPL(__imp__sub_8314F790) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,7696
	ctx.r10.s64 = ctx.r11.s64 + 7696;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F7A4"))) PPC_WEAK_FUNC(sub_8314F7A4);
PPC_FUNC_IMPL(__imp__sub_8314F7A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F7A8"))) PPC_WEAK_FUNC(sub_8314F7A8);
PPC_FUNC_IMPL(__imp__sub_8314F7A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,21
	ctx.r10.s64 = 21;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,7680
	ctx.r8.s64 = ctx.r9.s64 + 7680;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F7CC"))) PPC_WEAK_FUNC(sub_8314F7CC);
PPC_FUNC_IMPL(__imp__sub_8314F7CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F7D0"))) PPC_WEAK_FUNC(sub_8314F7D0);
PPC_FUNC_IMPL(__imp__sub_8314F7D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,22
	ctx.r10.s64 = 22;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,7936
	ctx.r8.s64 = ctx.r9.s64 + 7936;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F7F4"))) PPC_WEAK_FUNC(sub_8314F7F4);
PPC_FUNC_IMPL(__imp__sub_8314F7F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F7F8"))) PPC_WEAK_FUNC(sub_8314F7F8);
PPC_FUNC_IMPL(__imp__sub_8314F7F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,8304
	ctx.r8.s64 = ctx.r10.s64 + 8304;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F818"))) PPC_WEAK_FUNC(sub_8314F818);
PPC_FUNC_IMPL(__imp__sub_8314F818) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,8080
	ctx.r8.s64 = ctx.r10.s64 + 8080;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F838"))) PPC_WEAK_FUNC(sub_8314F838);
PPC_FUNC_IMPL(__imp__sub_8314F838) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,7712
	ctx.r8.s64 = ctx.r10.s64 + 7712;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F858"))) PPC_WEAK_FUNC(sub_8314F858);
PPC_FUNC_IMPL(__imp__sub_8314F858) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,7728
	ctx.r8.s64 = ctx.r10.s64 + 7728;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F878"))) PPC_WEAK_FUNC(sub_8314F878);
PPC_FUNC_IMPL(__imp__sub_8314F878) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r4,4660
	ctx.r4.s64 = 305397760;
	// addi r3,r11,8480
	ctx.r3.s64 = ctx.r11.s64 + 8480;
	// ori r4,r4,22136
	ctx.r4.u64 = ctx.r4.u64 | 22136;
	// bl 0x82bbccc0
	ctx.lr = 0x8314F898;
	sub_82BBCCC0(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29376
	ctx.r3.s64 = ctx.r10.s64 + 29376;
	// bl 0x82ae4088
	ctx.lr = 0x8314F8A4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F8B4"))) PPC_WEAK_FUNC(sub_8314F8B4);
PPC_FUNC_IMPL(__imp__sub_8314F8B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F8B8"))) PPC_WEAK_FUNC(sub_8314F8B8);
PPC_FUNC_IMPL(__imp__sub_8314F8B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,29384
	ctx.r3.s64 = ctx.r11.s64 + 29384;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8314F8C4"))) PPC_WEAK_FUNC(sub_8314F8C4);
PPC_FUNC_IMPL(__imp__sub_8314F8C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F8C8"))) PPC_WEAK_FUNC(sub_8314F8C8);
PPC_FUNC_IMPL(__imp__sub_8314F8C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
	// addi r9,r11,7840
	ctx.r9.s64 = ctx.r11.s64 + 7840;
	// lis r8,4096
	ctx.r8.s64 = 268435456;
	// lis r7,5120
	ctx.r7.s64 = 335544320;
	// lis r6,6144
	ctx.r6.s64 = 402653184;
	// stw r8,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r8.u32);
	// lis r5,7168
	ctx.r5.s64 = 469762048;
	// stw r7,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r7.u32);
	// stw r6,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r6.u32);
	// stw r5,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r5.u32);
	// lvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F900"))) PPC_WEAK_FUNC(sub_8314F900);
PPC_FUNC_IMPL(__imp__sub_8314F900) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
	// addi r9,r11,11024
	ctx.r9.s64 = ctx.r11.s64 + 11024;
	// lis r8,4352
	ctx.r8.s64 = 285212672;
	// lis r7,5376
	ctx.r7.s64 = 352321536;
	// lis r6,6400
	ctx.r6.s64 = 419430400;
	// stw r8,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r8.u32);
	// lis r5,7424
	ctx.r5.s64 = 486539264;
	// stw r7,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r7.u32);
	// stw r6,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r6.u32);
	// stw r5,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r5.u32);
	// lvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F938"))) PPC_WEAK_FUNC(sub_8314F938);
PPC_FUNC_IMPL(__imp__sub_8314F938) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
	// addi r9,r11,7824
	ctx.r9.s64 = ctx.r11.s64 + 7824;
	// lis r8,4608
	ctx.r8.s64 = 301989888;
	// lis r7,5632
	ctx.r7.s64 = 369098752;
	// lis r6,6656
	ctx.r6.s64 = 436207616;
	// stw r8,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r8.u32);
	// lis r5,7680
	ctx.r5.s64 = 503316480;
	// stw r7,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r7.u32);
	// stw r6,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r6.u32);
	// stw r5,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r5.u32);
	// lvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F970"))) PPC_WEAK_FUNC(sub_8314F970);
PPC_FUNC_IMPL(__imp__sub_8314F970) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// lis r9,1029
	ctx.r9.s64 = 67436544;
	// lis r8,4113
	ctx.r8.s64 = 269549568;
	// lis r7,5141
	ctx.r7.s64 = 336920576;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,7856
	ctx.r5.s64 = ctx.r11.s64 + 7856;
	// ori r4,r10,515
	ctx.r4.u64 = ctx.r10.u64 | 515;
	// ori r3,r9,1543
	ctx.r3.u64 = ctx.r9.u64 | 1543;
	// ori r11,r8,4627
	ctx.r11.u64 = ctx.r8.u64 | 4627;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,5655
	ctx.r10.u64 = ctx.r7.u64 | 5655;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F9B8"))) PPC_WEAK_FUNC(sub_8314F9B8);
PPC_FUNC_IMPL(__imp__sub_8314F9B8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,11152
	ctx.r3.s64 = ctx.r11.s64 + 11152;
	// bl 0x82bbe9b8
	ctx.lr = 0x8314F9D0;
	sub_82BBE9B8(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29392
	ctx.r3.s64 = ctx.r10.s64 + 29392;
	// bl 0x82ae4088
	ctx.lr = 0x8314F9DC;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314F9EC"))) PPC_WEAK_FUNC(sub_8314F9EC);
PPC_FUNC_IMPL(__imp__sub_8314F9EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314F9F0"))) PPC_WEAK_FUNC(sub_8314F9F0);
PPC_FUNC_IMPL(__imp__sub_8314F9F0) {
	PPC_FUNC_PROLOGUE();
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34a4
	ctx.lr = 0x8314F9F8;
	__savegprlr_19(ctx, base);
	// lis r10,0
	ctx.r10.s64 = 0;
	// li r11,0
	ctx.r11.s64 = 0;
	// ori r9,r10,65535
	ctx.r9.u64 = ctx.r10.u64 | 65535;
	// lis r8,-1
	ctx.r8.s64 = -65536;
	// stw r11,-176(r1)
	PPC_STORE_U32(ctx.r1.u32 + -176, ctx.r11.u32);
	// addi r7,r1,-224
	ctx.r7.s64 = ctx.r1.s64 + -224;
	// stw r11,-224(r1)
	PPC_STORE_U32(ctx.r1.u32 + -224, ctx.r11.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r11,-220(r1)
	PPC_STORE_U32(ctx.r1.u32 + -220, ctx.r11.u32);
	// addi r6,r1,-208
	ctx.r6.s64 = ctx.r1.s64 + -208;
	// stw r11,-216(r1)
	PPC_STORE_U32(ctx.r1.u32 + -216, ctx.r11.u32);
	// addi r5,r1,-192
	ctx.r5.s64 = ctx.r1.s64 + -192;
	// stw r11,-212(r1)
	PPC_STORE_U32(ctx.r1.u32 + -212, ctx.r11.u32);
	// addi r3,r1,-176
	ctx.r3.s64 = ctx.r1.s64 + -176;
	// stw r11,-208(r1)
	PPC_STORE_U32(ctx.r1.u32 + -208, ctx.r11.u32);
	// stw r11,-204(r1)
	PPC_STORE_U32(ctx.r1.u32 + -204, ctx.r11.u32);
	// addi r29,r1,-160
	ctx.r29.s64 = ctx.r1.s64 + -160;
	// stw r11,-200(r1)
	PPC_STORE_U32(ctx.r1.u32 + -200, ctx.r11.u32);
	// addi r28,r1,-144
	ctx.r28.s64 = ctx.r1.s64 + -144;
	// stw r9,-196(r1)
	PPC_STORE_U32(ctx.r1.u32 + -196, ctx.r9.u32);
	// addi r25,r1,-128
	ctx.r25.s64 = ctx.r1.s64 + -128;
	// stw r11,-192(r1)
	PPC_STORE_U32(ctx.r1.u32 + -192, ctx.r11.u32);
	// lis r4,-31948
	ctx.r4.s64 = -2093744128;
	// stw r11,-188(r1)
	PPC_STORE_U32(ctx.r1.u32 + -188, ctx.r11.u32);
	// li r31,16
	ctx.r31.s64 = 16;
	// stw r11,-184(r1)
	PPC_STORE_U32(ctx.r1.u32 + -184, ctx.r11.u32);
	// addi r4,r4,11200
	ctx.r4.s64 = ctx.r4.s64 + 11200;
	// stw r8,-180(r1)
	PPC_STORE_U32(ctx.r1.u32 + -180, ctx.r8.u32);
	// li r30,32
	ctx.r30.s64 = 32;
	// stw r11,-172(r1)
	PPC_STORE_U32(ctx.r1.u32 + -172, ctx.r11.u32);
	// li r27,48
	ctx.r27.s64 = 48;
	// stw r11,-168(r1)
	PPC_STORE_U32(ctx.r1.u32 + -168, ctx.r11.u32);
	// addi r26,r1,-208
	ctx.r26.s64 = ctx.r1.s64 + -208;
	// stw r10,-164(r1)
	PPC_STORE_U32(ctx.r1.u32 + -164, ctx.r10.u32);
	// addi r24,r1,-224
	ctx.r24.s64 = ctx.r1.s64 + -224;
	// stw r11,-160(r1)
	PPC_STORE_U32(ctx.r1.u32 + -160, ctx.r11.u32);
	// li r23,64
	ctx.r23.s64 = 64;
	// stw r11,-156(r1)
	PPC_STORE_U32(ctx.r1.u32 + -156, ctx.r11.u32);
	// li r22,80
	ctx.r22.s64 = 80;
	// stw r11,-148(r1)
	PPC_STORE_U32(ctx.r1.u32 + -148, ctx.r11.u32);
	// li r21,96
	ctx.r21.s64 = 96;
	// stw r9,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r9.u32);
	// li r20,112
	ctx.r20.s64 = 112;
	// stw r9,-152(r1)
	PPC_STORE_U32(ctx.r1.u32 + -152, ctx.r9.u32);
	// li r19,128
	ctx.r19.s64 = 128;
	// stw r11,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r11.u32);
	// stw r11,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r11.u32);
	// stw r11,-128(r1)
	PPC_STORE_U32(ctx.r1.u32 + -128, ctx.r11.u32);
	// lvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r9,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r9.u32);
	// stvx128 v63,r0,r4
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-124(r1)
	PPC_STORE_U32(ctx.r1.u32 + -124, ctx.r11.u32);
	// stw r9,-120(r1)
	PPC_STORE_U32(ctx.r1.u32 + -120, ctx.r9.u32);
	// stw r8,-116(r1)
	PPC_STORE_U32(ctx.r1.u32 + -116, ctx.r8.u32);
	// lvx128 v62,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-224(r1)
	PPC_STORE_U32(ctx.r1.u32 + -224, ctx.r11.u32);
	// stvx128 v62,r4,r31
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r31.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-220(r1)
	PPC_STORE_U32(ctx.r1.u32 + -220, ctx.r11.u32);
	// stw r9,-216(r1)
	PPC_STORE_U32(ctx.r1.u32 + -216, ctx.r9.u32);
	// stw r10,-212(r1)
	PPC_STORE_U32(ctx.r1.u32 + -212, ctx.r10.u32);
	// lvx128 v59,r0,r24
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r24.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v61,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r8,-200(r1)
	PPC_STORE_U32(ctx.r1.u32 + -200, ctx.r8.u32);
	// stvx128 v61,r4,r30
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r30.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-196(r1)
	PPC_STORE_U32(ctx.r1.u32 + -196, ctx.r11.u32);
	// stw r11,-208(r1)
	PPC_STORE_U32(ctx.r1.u32 + -208, ctx.r11.u32);
	// lvx128 v63,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-204(r1)
	PPC_STORE_U32(ctx.r1.u32 + -204, ctx.r11.u32);
	// stvx128 v63,r4,r27
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r27.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-192(r1)
	PPC_STORE_U32(ctx.r1.u32 + -192, ctx.r11.u32);
	// lvx128 v63,r0,r26
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r26.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-188(r1)
	PPC_STORE_U32(ctx.r1.u32 + -188, ctx.r11.u32);
	// stw r8,-184(r1)
	PPC_STORE_U32(ctx.r1.u32 + -184, ctx.r8.u32);
	// stw r9,-180(r1)
	PPC_STORE_U32(ctx.r1.u32 + -180, ctx.r9.u32);
	// lvx128 v62,r0,r29
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r29.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-160(r1)
	PPC_STORE_U32(ctx.r1.u32 + -160, ctx.r11.u32);
	// stvx128 v62,r4,r23
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r23.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-156(r1)
	PPC_STORE_U32(ctx.r1.u32 + -156, ctx.r11.u32);
	// lvx128 v61,r0,r28
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r28.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v60,r0,r25
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r25.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v61,r4,r22
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r22.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r3,r1,-192
	ctx.r3.s64 = ctx.r1.s64 + -192;
	// stvx128 v63,r4,r19
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r19.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r7,144
	ctx.r7.s64 = 144;
	// stvx128 v59,r4,r20
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r20.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r30,r1,-144
	ctx.r30.s64 = ctx.r1.s64 + -144;
	// stw r11,-128(r1)
	PPC_STORE_U32(ctx.r1.u32 + -128, ctx.r11.u32);
	// addi r5,r1,-160
	ctx.r5.s64 = ctx.r1.s64 + -160;
	// stw r8,-152(r1)
	PPC_STORE_U32(ctx.r1.u32 + -152, ctx.r8.u32);
	// addi r31,r1,-128
	ctx.r31.s64 = ctx.r1.s64 + -128;
	// stw r8,-148(r1)
	PPC_STORE_U32(ctx.r1.u32 + -148, ctx.r8.u32);
	// lvx128 v63,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r3,r1,-144
	ctx.r3.s64 = ctx.r1.s64 + -144;
	// stvx128 v63,r4,r7
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r7.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r6,r1,-144
	ctx.r6.s64 = ctx.r1.s64 + -144;
	// addi r7,r1,-144
	ctx.r7.s64 = ctx.r1.s64 + -144;
	// stw r9,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r9.u32);
	// stw r11,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r11.u32);
	// lvx128 v62,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r11.u32);
	// li r5,160
	ctx.r5.s64 = 160;
	// stw r10,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r10.u32);
	// lvx128 v59,r0,r30
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r30.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r8,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r8.u32);
	// li r9,176
	ctx.r9.s64 = 176;
	// stw r11,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r11.u32);
	// li r30,192
	ctx.r30.s64 = 192;
	// stw r11,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r11.u32);
	// li r29,240
	ctx.r29.s64 = 240;
	// stw r10,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r10.u32);
	// lvx128 v58,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v58.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r8,-120(r1)
	PPC_STORE_U32(ctx.r1.u32 + -120, ctx.r8.u32);
	// li r8,208
	ctx.r8.s64 = 208;
	// stw r11,-124(r1)
	PPC_STORE_U32(ctx.r1.u32 + -124, ctx.r11.u32);
	// li r3,224
	ctx.r3.s64 = 224;
	// stw r10,-116(r1)
	PPC_STORE_U32(ctx.r1.u32 + -116, ctx.r10.u32);
	// lvx128 v61,r0,r31
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r31.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r11.u32);
	// stvx128 v60,r4,r21
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r21.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r11.u32);
	// stw r10,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r10.u32);
	// stvx128 v59,r4,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r10,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r11.u32);
	// stvx128 v62,r4,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r11.u32);
	// stvx128 v63,r4,r29
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r29.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r10,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r10.u32);
	// stvx128 v61,r4,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r11.u32);
	// lvx128 v60,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v60,r4,r30
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r30.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v58,r4,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// b 0x82ae34f4
	__restgprlr_19(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8314FC14"))) PPC_WEAK_FUNC(sub_8314FC14);
PPC_FUNC_IMPL(__imp__sub_8314FC14) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314FC18"))) PPC_WEAK_FUNC(sub_8314FC18);
PPC_FUNC_IMPL(__imp__sub_8314FC18) {
	PPC_FUNC_PROLOGUE();
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34a4
	ctx.lr = 0x8314FC20;
	__savegprlr_19(ctx, base);
	// lis r10,0
	ctx.r10.s64 = 0;
	// li r11,0
	ctx.r11.s64 = 0;
	// ori r9,r10,65535
	ctx.r9.u64 = ctx.r10.u64 | 65535;
	// lis r8,-1
	ctx.r8.s64 = -65536;
	// stw r11,-176(r1)
	PPC_STORE_U32(ctx.r1.u32 + -176, ctx.r11.u32);
	// addi r7,r1,-224
	ctx.r7.s64 = ctx.r1.s64 + -224;
	// stw r11,-224(r1)
	PPC_STORE_U32(ctx.r1.u32 + -224, ctx.r11.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r11,-220(r1)
	PPC_STORE_U32(ctx.r1.u32 + -220, ctx.r11.u32);
	// addi r6,r1,-208
	ctx.r6.s64 = ctx.r1.s64 + -208;
	// stw r11,-216(r1)
	PPC_STORE_U32(ctx.r1.u32 + -216, ctx.r11.u32);
	// addi r5,r1,-192
	ctx.r5.s64 = ctx.r1.s64 + -192;
	// stw r11,-212(r1)
	PPC_STORE_U32(ctx.r1.u32 + -212, ctx.r11.u32);
	// addi r3,r1,-176
	ctx.r3.s64 = ctx.r1.s64 + -176;
	// stw r11,-208(r1)
	PPC_STORE_U32(ctx.r1.u32 + -208, ctx.r11.u32);
	// stw r9,-204(r1)
	PPC_STORE_U32(ctx.r1.u32 + -204, ctx.r9.u32);
	// addi r29,r1,-160
	ctx.r29.s64 = ctx.r1.s64 + -160;
	// stw r11,-200(r1)
	PPC_STORE_U32(ctx.r1.u32 + -200, ctx.r11.u32);
	// addi r28,r1,-144
	ctx.r28.s64 = ctx.r1.s64 + -144;
	// stw r11,-196(r1)
	PPC_STORE_U32(ctx.r1.u32 + -196, ctx.r11.u32);
	// addi r25,r1,-128
	ctx.r25.s64 = ctx.r1.s64 + -128;
	// stw r11,-192(r1)
	PPC_STORE_U32(ctx.r1.u32 + -192, ctx.r11.u32);
	// lis r4,-31948
	ctx.r4.s64 = -2093744128;
	// stw r8,-188(r1)
	PPC_STORE_U32(ctx.r1.u32 + -188, ctx.r8.u32);
	// li r31,16
	ctx.r31.s64 = 16;
	// stw r11,-184(r1)
	PPC_STORE_U32(ctx.r1.u32 + -184, ctx.r11.u32);
	// addi r4,r4,11664
	ctx.r4.s64 = ctx.r4.s64 + 11664;
	// stw r11,-180(r1)
	PPC_STORE_U32(ctx.r1.u32 + -180, ctx.r11.u32);
	// li r30,32
	ctx.r30.s64 = 32;
	// stw r10,-172(r1)
	PPC_STORE_U32(ctx.r1.u32 + -172, ctx.r10.u32);
	// li r27,48
	ctx.r27.s64 = 48;
	// stw r11,-168(r1)
	PPC_STORE_U32(ctx.r1.u32 + -168, ctx.r11.u32);
	// addi r26,r1,-208
	ctx.r26.s64 = ctx.r1.s64 + -208;
	// stw r11,-164(r1)
	PPC_STORE_U32(ctx.r1.u32 + -164, ctx.r11.u32);
	// addi r24,r1,-224
	ctx.r24.s64 = ctx.r1.s64 + -224;
	// stw r11,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r11.u32);
	// li r23,64
	ctx.r23.s64 = 64;
	// stw r11,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r11.u32);
	// li r22,80
	ctx.r22.s64 = 80;
	// stw r9,-160(r1)
	PPC_STORE_U32(ctx.r1.u32 + -160, ctx.r9.u32);
	// li r21,96
	ctx.r21.s64 = 96;
	// stw r11,-156(r1)
	PPC_STORE_U32(ctx.r1.u32 + -156, ctx.r11.u32);
	// li r20,112
	ctx.r20.s64 = 112;
	// stw r11,-152(r1)
	PPC_STORE_U32(ctx.r1.u32 + -152, ctx.r11.u32);
	// li r19,128
	ctx.r19.s64 = 128;
	// stw r11,-148(r1)
	PPC_STORE_U32(ctx.r1.u32 + -148, ctx.r11.u32);
	// stw r9,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r9.u32);
	// stw r9,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r9.u32);
	// stw r9,-128(r1)
	PPC_STORE_U32(ctx.r1.u32 + -128, ctx.r9.u32);
	// lvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-120(r1)
	PPC_STORE_U32(ctx.r1.u32 + -120, ctx.r11.u32);
	// stvx128 v63,r0,r4
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r8,-124(r1)
	PPC_STORE_U32(ctx.r1.u32 + -124, ctx.r8.u32);
	// stw r11,-116(r1)
	PPC_STORE_U32(ctx.r1.u32 + -116, ctx.r11.u32);
	// lvx128 v62,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r9,-224(r1)
	PPC_STORE_U32(ctx.r1.u32 + -224, ctx.r9.u32);
	// stvx128 v62,r4,r31
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r31.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r10,-220(r1)
	PPC_STORE_U32(ctx.r1.u32 + -220, ctx.r10.u32);
	// stw r11,-216(r1)
	PPC_STORE_U32(ctx.r1.u32 + -216, ctx.r11.u32);
	// stw r11,-212(r1)
	PPC_STORE_U32(ctx.r1.u32 + -212, ctx.r11.u32);
	// lvx128 v59,r0,r24
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r24.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v61,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-200(r1)
	PPC_STORE_U32(ctx.r1.u32 + -200, ctx.r11.u32);
	// stvx128 v61,r4,r30
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r30.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-196(r1)
	PPC_STORE_U32(ctx.r1.u32 + -196, ctx.r11.u32);
	// stw r8,-208(r1)
	PPC_STORE_U32(ctx.r1.u32 + -208, ctx.r8.u32);
	// lvx128 v63,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-204(r1)
	PPC_STORE_U32(ctx.r1.u32 + -204, ctx.r11.u32);
	// stvx128 v63,r4,r27
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r27.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r8,-192(r1)
	PPC_STORE_U32(ctx.r1.u32 + -192, ctx.r8.u32);
	// lvx128 v63,r0,r26
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r26.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r9,-188(r1)
	PPC_STORE_U32(ctx.r1.u32 + -188, ctx.r9.u32);
	// stw r11,-184(r1)
	PPC_STORE_U32(ctx.r1.u32 + -184, ctx.r11.u32);
	// stw r11,-180(r1)
	PPC_STORE_U32(ctx.r1.u32 + -180, ctx.r11.u32);
	// stw r8,-176(r1)
	PPC_STORE_U32(ctx.r1.u32 + -176, ctx.r8.u32);
	// lvx128 v62,r0,r29
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r29.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r8,-172(r1)
	PPC_STORE_U32(ctx.r1.u32 + -172, ctx.r8.u32);
	// stvx128 v62,r4,r23
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r23.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v61,r0,r28
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r28.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v61,r4,r22
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r22.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v60,r0,r25
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r25.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r3,r1,-192
	ctx.r3.s64 = ctx.r1.s64 + -192;
	// stvx128 v63,r4,r19
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r19.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r30,r1,-144
	ctx.r30.s64 = ctx.r1.s64 + -144;
	// stvx128 v59,r4,r20
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r20.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r6,r1,-144
	ctx.r6.s64 = ctx.r1.s64 + -144;
	// stw r8,-128(r1)
	PPC_STORE_U32(ctx.r1.u32 + -128, ctx.r8.u32);
	// addi r5,r1,-176
	ctx.r5.s64 = ctx.r1.s64 + -176;
	// stw r10,-124(r1)
	PPC_STORE_U32(ctx.r1.u32 + -124, ctx.r10.u32);
	// addi r31,r1,-128
	ctx.r31.s64 = ctx.r1.s64 + -128;
	// stw r11,-168(r1)
	PPC_STORE_U32(ctx.r1.u32 + -168, ctx.r11.u32);
	// lvx128 v63,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r3,r1,-144
	ctx.r3.s64 = ctx.r1.s64 + -144;
	// stw r9,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r9.u32);
	// addi r9,r1,-144
	ctx.r9.s64 = ctx.r1.s64 + -144;
	// stw r10,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r10.u32);
	// li r7,144
	ctx.r7.s64 = 144;
	// stw r11,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r11.u32);
	// li r29,240
	ctx.r29.s64 = 240;
	// stw r11,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r11.u32);
	// lvx128 v59,r0,r30
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r30.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r8,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r8.u32);
	// li r8,192
	ctx.r8.s64 = 192;
	// stw r10,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r10.u32);
	// li r30,224
	ctx.r30.s64 = 224;
	// stw r11,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r11.u32);
	// stvx128 v63,r4,r7
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r7.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r11.u32);
	// lvx128 v58,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v58.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-164(r1)
	PPC_STORE_U32(ctx.r1.u32 + -164, ctx.r11.u32);
	// lvx128 v62,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-120(r1)
	PPC_STORE_U32(ctx.r1.u32 + -120, ctx.r11.u32);
	// li r7,160
	ctx.r7.s64 = 160;
	// stw r11,-116(r1)
	PPC_STORE_U32(ctx.r1.u32 + -116, ctx.r11.u32);
	// lvx128 v61,r0,r31
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r31.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r5,176
	ctx.r5.s64 = 176;
	// stw r10,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r10.u32);
	// li r3,208
	ctx.r3.s64 = 208;
	// stw r10,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r10.u32);
	// stw r11,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r11.u32);
	// stvx128 v60,r4,r21
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r21.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r11.u32);
	// stvx128 v59,r4,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r10,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r10.u32);
	// stw r11,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r11.u32);
	// stvx128 v58,r4,r30
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r30.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r11.u32);
	// stvx128 v62,r4,r7
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r7.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r11.u32);
	// lvx128 v60,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v60,r4,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v61,r4,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r4,r29
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r29.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// b 0x82ae34f4
	__restgprlr_19(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8314FE3C"))) PPC_WEAK_FUNC(sub_8314FE3C);
PPC_FUNC_IMPL(__imp__sub_8314FE3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314FE40"))) PPC_WEAK_FUNC(sub_8314FE40);
PPC_FUNC_IMPL(__imp__sub_8314FE40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,4112
	ctx.r10.s64 = 269484032;
	// lis r9,4112
	ctx.r9.s64 = 269484032;
	// addi r8,r1,-16
	ctx.r8.s64 = ctx.r1.s64 + -16;
	// addi r7,r11,8288
	ctx.r7.s64 = ctx.r11.s64 + 8288;
	// ori r11,r10,4112
	ctx.r11.u64 = ctx.r10.u64 | 4112;
	// ori r6,r9,8
	ctx.r6.u64 = ctx.r9.u64 | 8;
	// stw r11,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r11.u32);
	// stw r6,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r6.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r11,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r11.u32);
	// lvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FE78"))) PPC_WEAK_FUNC(sub_8314FE78);
PPC_FUNC_IMPL(__imp__sub_8314FE78) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,-32704
	ctx.r10.s64 = -2143289344;
	// lis r9,2052
	ctx.r9.s64 = 134479872;
	// addi r8,r1,-16
	ctx.r8.s64 = ctx.r1.s64 + -16;
	// addi r7,r11,7952
	ctx.r7.s64 = ctx.r11.s64 + 7952;
	// ori r10,r10,8208
	ctx.r10.u64 = ctx.r10.u64 | 8208;
	// ori r11,r9,513
	ctx.r11.u64 = ctx.r9.u64 | 513;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// stw r11,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r11.u32);
	// stw r10,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r10.u32);
	// stw r11,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r11.u32);
	// lvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FEB0"))) PPC_WEAK_FUNC(sub_8314FEB0);
PPC_FUNC_IMPL(__imp__sub_8314FEB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// lwz r11,-1000(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -1000);
	// stw r11,8268(r10)
	PPC_STORE_U32(ctx.r10.u32 + 8268, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FEC4"))) PPC_WEAK_FUNC(sub_8314FEC4);
PPC_FUNC_IMPL(__imp__sub_8314FEC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314FEC8"))) PPC_WEAK_FUNC(sub_8314FEC8);
PPC_FUNC_IMPL(__imp__sub_8314FEC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// lwz r11,-1000(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -1000);
	// addi r11,r11,4096
	ctx.r11.s64 = ctx.r11.s64 + 4096;
	// stw r11,10988(r10)
	PPC_STORE_U32(ctx.r10.u32 + 10988, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FEE0"))) PPC_WEAK_FUNC(sub_8314FEE0);
PPC_FUNC_IMPL(__imp__sub_8314FEE0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// lwz r11,-1000(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -1000);
	// addi r11,r11,8192
	ctx.r11.s64 = ctx.r11.s64 + 8192;
	// stw r11,8264(r10)
	PPC_STORE_U32(ctx.r10.u32 + 8264, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FEF8"))) PPC_WEAK_FUNC(sub_8314FEF8);
PPC_FUNC_IMPL(__imp__sub_8314FEF8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// lwz r11,-1000(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -1000);
	// addi r11,r11,12288
	ctx.r11.s64 = ctx.r11.s64 + 12288;
	// stw r11,8412(r10)
	PPC_STORE_U32(ctx.r10.u32 + 8412, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FF10"))) PPC_WEAK_FUNC(sub_8314FF10);
PPC_FUNC_IMPL(__imp__sub_8314FF10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// lwz r11,-1000(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -1000);
	// addi r11,r11,16384
	ctx.r11.s64 = ctx.r11.s64 + 16384;
	// stw r11,7656(r10)
	PPC_STORE_U32(ctx.r10.u32 + 7656, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FF28"))) PPC_WEAK_FUNC(sub_8314FF28);
PPC_FUNC_IMPL(__imp__sub_8314FF28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// lwz r11,7656(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 7656);
	// stw r11,8408(r10)
	PPC_STORE_U32(ctx.r10.u32 + 8408, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FF3C"))) PPC_WEAK_FUNC(sub_8314FF3C);
PPC_FUNC_IMPL(__imp__sub_8314FF3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8314FF40"))) PPC_WEAK_FUNC(sub_8314FF40);
PPC_FUNC_IMPL(__imp__sub_8314FF40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// lwz r11,7656(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 7656);
	// addi r11,r11,1024
	ctx.r11.s64 = ctx.r11.s64 + 1024;
	// stw r11,8256(r10)
	PPC_STORE_U32(ctx.r10.u32 + 8256, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FF58"))) PPC_WEAK_FUNC(sub_8314FF58);
PPC_FUNC_IMPL(__imp__sub_8314FF58) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// lwz r11,7656(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 7656);
	// addi r11,r11,2048
	ctx.r11.s64 = ctx.r11.s64 + 2048;
	// stw r11,8260(r10)
	PPC_STORE_U32(ctx.r10.u32 + 8260, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FF70"))) PPC_WEAK_FUNC(sub_8314FF70);
PPC_FUNC_IMPL(__imp__sub_8314FF70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,4096
	ctx.r10.s64 = 268435456;
	// lis r9,4098
	ctx.r9.s64 = 268566528;
	// lis r8,4100
	ctx.r8.s64 = 268697600;
	// lis r7,4102
	ctx.r7.s64 = 268828672;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,11088
	ctx.r5.s64 = ctx.r11.s64 + 11088;
	// ori r4,r10,4097
	ctx.r4.u64 = ctx.r10.u64 | 4097;
	// ori r3,r9,4099
	ctx.r3.u64 = ctx.r9.u64 | 4099;
	// ori r11,r8,4101
	ctx.r11.u64 = ctx.r8.u64 | 4101;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,4103
	ctx.r10.u64 = ctx.r7.u64 | 4103;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314FFB8"))) PPC_WEAK_FUNC(sub_8314FFB8);
PPC_FUNC_IMPL(__imp__sub_8314FFB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,4104
	ctx.r10.s64 = 268959744;
	// lis r9,4106
	ctx.r9.s64 = 269090816;
	// lis r8,4108
	ctx.r8.s64 = 269221888;
	// lis r7,4110
	ctx.r7.s64 = 269352960;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,11056
	ctx.r5.s64 = ctx.r11.s64 + 11056;
	// ori r4,r10,4105
	ctx.r4.u64 = ctx.r10.u64 | 4105;
	// ori r3,r9,4107
	ctx.r3.u64 = ctx.r9.u64 | 4107;
	// ori r11,r8,4109
	ctx.r11.u64 = ctx.r8.u64 | 4109;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,4111
	ctx.r10.u64 = ctx.r7.u64 | 4111;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150000"))) PPC_WEAK_FUNC(sub_83150000);
PPC_FUNC_IMPL(__imp__sub_83150000) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,259
	ctx.r10.s64 = 16973824;
	// lis r9,2315
	ctx.r9.s64 = 151715840;
	// lis r8,4371
	ctx.r8.s64 = 286457856;
	// lis r7,6427
	ctx.r7.s64 = 421199872;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,11120
	ctx.r5.s64 = ctx.r11.s64 + 11120;
	// ori r4,r10,1287
	ctx.r4.u64 = ctx.r10.u64 | 1287;
	// ori r3,r9,3343
	ctx.r3.u64 = ctx.r9.u64 | 3343;
	// ori r11,r8,5399
	ctx.r11.u64 = ctx.r8.u64 | 5399;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,7455
	ctx.r10.u64 = ctx.r7.u64 | 7455;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150048"))) PPC_WEAK_FUNC(sub_83150048);
PPC_FUNC_IMPL(__imp__sub_83150048) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,775
	ctx.r10.s64 = 50790400;
	// addi r9,r1,-16
	ctx.r9.s64 = ctx.r1.s64 + -16;
	// addi r8,r11,11184
	ctx.r8.s64 = ctx.r11.s64 + 11184;
	// ori r11,r10,2832
	ctx.r11.u64 = ctx.r10.u64 | 2832;
	// stw r11,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r11.u32);
	// stw r11,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r11.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r11,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r11.u32);
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150078"))) PPC_WEAK_FUNC(sub_83150078);
PPC_FUNC_IMPL(__imp__sub_83150078) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,2
	ctx.r10.s64 = 131072;
	// lis r9,2058
	ctx.r9.s64 = 134873088;
	// lis r8,4114
	ctx.r8.s64 = 269615104;
	// lis r7,6170
	ctx.r7.s64 = 404357120;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8064
	ctx.r5.s64 = ctx.r11.s64 + 8064;
	// ori r4,r10,1030
	ctx.r4.u64 = ctx.r10.u64 | 1030;
	// ori r3,r9,3086
	ctx.r3.u64 = ctx.r9.u64 | 3086;
	// ori r11,r8,5142
	ctx.r11.u64 = ctx.r8.u64 | 5142;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,7198
	ctx.r10.u64 = ctx.r7.u64 | 7198;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831500C0"))) PPC_WEAK_FUNC(sub_831500C0);
PPC_FUNC_IMPL(__imp__sub_831500C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,4112
	ctx.r10.s64 = 269484032;
	// lis r9,4112
	ctx.r9.s64 = 269484032;
	// lis r8,4112
	ctx.r8.s64 = 269484032;
	// lis r7,4112
	ctx.r7.s64 = 269484032;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8176
	ctx.r5.s64 = ctx.r11.s64 + 8176;
	// ori r4,r10,1
	ctx.r4.u64 = ctx.r10.u64 | 1;
	// ori r3,r9,515
	ctx.r3.u64 = ctx.r9.u64 | 515;
	// ori r11,r8,1029
	ctx.r11.u64 = ctx.r8.u64 | 1029;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,1543
	ctx.r10.u64 = ctx.r7.u64 | 1543;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150108"))) PPC_WEAK_FUNC(sub_83150108);
PPC_FUNC_IMPL(__imp__sub_83150108) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,4112
	ctx.r10.s64 = 269484032;
	// lis r9,4112
	ctx.r9.s64 = 269484032;
	// lis r8,4112
	ctx.r8.s64 = 269484032;
	// lis r7,4112
	ctx.r7.s64 = 269484032;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,11104
	ctx.r5.s64 = ctx.r11.s64 + 11104;
	// ori r4,r10,2057
	ctx.r4.u64 = ctx.r10.u64 | 2057;
	// ori r3,r9,2571
	ctx.r3.u64 = ctx.r9.u64 | 2571;
	// ori r11,r8,3085
	ctx.r11.u64 = ctx.r8.u64 | 3085;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,3599
	ctx.r10.u64 = ctx.r7.u64 | 3599;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150150"))) PPC_WEAK_FUNC(sub_83150150);
PPC_FUNC_IMPL(__imp__sub_83150150) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// lis r9,515
	ctx.r9.s64 = 33751040;
	// lis r8,1029
	ctx.r8.s64 = 67436544;
	// lis r7,1543
	ctx.r7.s64 = 101122048;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8368
	ctx.r5.s64 = ctx.r11.s64 + 8368;
	// ori r4,r10,4112
	ctx.r4.u64 = ctx.r10.u64 | 4112;
	// ori r3,r9,4112
	ctx.r3.u64 = ctx.r9.u64 | 4112;
	// ori r11,r8,4112
	ctx.r11.u64 = ctx.r8.u64 | 4112;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,4112
	ctx.r10.u64 = ctx.r7.u64 | 4112;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150198"))) PPC_WEAK_FUNC(sub_83150198);
PPC_FUNC_IMPL(__imp__sub_83150198) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,2057
	ctx.r10.s64 = 134807552;
	// lis r9,2571
	ctx.r9.s64 = 168493056;
	// lis r8,3085
	ctx.r8.s64 = 202178560;
	// lis r7,3599
	ctx.r7.s64 = 235864064;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,7920
	ctx.r5.s64 = ctx.r11.s64 + 7920;
	// ori r4,r10,4112
	ctx.r4.u64 = ctx.r10.u64 | 4112;
	// ori r3,r9,4112
	ctx.r3.u64 = ctx.r9.u64 | 4112;
	// ori r11,r8,4112
	ctx.r11.u64 = ctx.r8.u64 | 4112;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,4112
	ctx.r10.u64 = ctx.r7.u64 | 4112;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831501E0"))) PPC_WEAK_FUNC(sub_831501E0);
PPC_FUNC_IMPL(__imp__sub_831501E0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,515
	ctx.r10.s64 = 33751040;
	// lis r9,1543
	ctx.r9.s64 = 101122048;
	// lis r8,2571
	ctx.r8.s64 = 168493056;
	// lis r7,3599
	ctx.r7.s64 = 235864064;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,11136
	ctx.r5.s64 = ctx.r11.s64 + 11136;
	// ori r4,r10,4627
	ctx.r4.u64 = ctx.r10.u64 | 4627;
	// ori r3,r9,5655
	ctx.r3.u64 = ctx.r9.u64 | 5655;
	// ori r11,r8,6683
	ctx.r11.u64 = ctx.r8.u64 | 6683;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,7711
	ctx.r10.u64 = ctx.r7.u64 | 7711;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150228"))) PPC_WEAK_FUNC(sub_83150228);
PPC_FUNC_IMPL(__imp__sub_83150228) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,515
	ctx.r10.s64 = 33751040;
	// lis r9,2571
	ctx.r9.s64 = 168493056;
	// lis r8,4627
	ctx.r8.s64 = 303235072;
	// lis r7,6683
	ctx.r7.s64 = 437977088;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8448
	ctx.r5.s64 = ctx.r11.s64 + 8448;
	// ori r4,r10,1543
	ctx.r4.u64 = ctx.r10.u64 | 1543;
	// ori r3,r9,3599
	ctx.r3.u64 = ctx.r9.u64 | 3599;
	// ori r11,r8,5655
	ctx.r11.u64 = ctx.r8.u64 | 5655;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,7711
	ctx.r10.u64 = ctx.r7.u64 | 7711;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150270"))) PPC_WEAK_FUNC(sub_83150270);
PPC_FUNC_IMPL(__imp__sub_83150270) {
	PPC_FUNC_PROLOGUE();
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34ac
	ctx.lr = 0x83150278;
	__savegprlr_21(ctx, base);
	// lis r11,16
	ctx.r11.s64 = 1048576;
	// lis r10,272
	ctx.r10.s64 = 17825792;
	// lis r6,528
	ctx.r6.s64 = 34603008;
	// lis r5,784
	ctx.r5.s64 = 51380224;
	// lis r4,1040
	ctx.r4.s64 = 68157440;
	// lis r3,1296
	ctx.r3.s64 = 84934656;
	// ori r8,r11,4112
	ctx.r8.u64 = ctx.r11.u64 | 4112;
	// ori r9,r10,4112
	ctx.r9.u64 = ctx.r10.u64 | 4112;
	// ori r10,r6,4112
	ctx.r10.u64 = ctx.r6.u64 | 4112;
	// stw r8,-112(r1)
	PPC_STORE_U32(ctx.r1.u32 + -112, ctx.r8.u32);
	// ori r11,r5,4112
	ctx.r11.u64 = ctx.r5.u64 | 4112;
	// stw r9,-108(r1)
	PPC_STORE_U32(ctx.r1.u32 + -108, ctx.r9.u32);
	// ori r6,r4,4112
	ctx.r6.u64 = ctx.r4.u64 | 4112;
	// ori r5,r3,4112
	ctx.r5.u64 = ctx.r3.u64 | 4112;
	// addi r23,r1,-160
	ctx.r23.s64 = ctx.r1.s64 + -160;
	// stw r6,-160(r1)
	PPC_STORE_U32(ctx.r1.u32 + -160, ctx.r6.u32);
	// stw r5,-156(r1)
	PPC_STORE_U32(ctx.r1.u32 + -156, ctx.r5.u32);
	// addi r7,r1,-176
	ctx.r7.s64 = ctx.r1.s64 + -176;
	// stw r9,-172(r1)
	PPC_STORE_U32(ctx.r1.u32 + -172, ctx.r9.u32);
	// lis r28,2832
	ctx.r28.s64 = 185597952;
	// stw r8,-176(r1)
	PPC_STORE_U32(ctx.r1.u32 + -176, ctx.r8.u32);
	// lis r9,1552
	ctx.r9.s64 = 101711872;
	// lis r8,1808
	ctx.r8.s64 = 118489088;
	// stw r10,-168(r1)
	PPC_STORE_U32(ctx.r1.u32 + -168, ctx.r10.u32);
	// lis r31,2064
	ctx.r31.s64 = 135266304;
	// stw r11,-164(r1)
	PPC_STORE_U32(ctx.r1.u32 + -164, ctx.r11.u32);
	// lis r30,2320
	ctx.r30.s64 = 152043520;
	// ori r5,r28,4112
	ctx.r5.u64 = ctx.r28.u64 | 4112;
	// ori r4,r9,4112
	ctx.r4.u64 = ctx.r9.u64 | 4112;
	// ori r3,r8,4112
	ctx.r3.u64 = ctx.r8.u64 | 4112;
	// addi r22,r1,-144
	ctx.r22.s64 = ctx.r1.s64 + -144;
	// stw r5,-132(r1)
	PPC_STORE_U32(ctx.r1.u32 + -132, ctx.r5.u32);
	// ori r9,r31,4112
	ctx.r9.u64 = ctx.r31.u64 | 4112;
	// stw r4,-152(r1)
	PPC_STORE_U32(ctx.r1.u32 + -152, ctx.r4.u32);
	// ori r8,r30,4112
	ctx.r8.u64 = ctx.r30.u64 | 4112;
	// stw r3,-148(r1)
	PPC_STORE_U32(ctx.r1.u32 + -148, ctx.r3.u32);
	// lis r27,3088
	ctx.r27.s64 = 202375168;
	// stw r9,-144(r1)
	PPC_STORE_U32(ctx.r1.u32 + -144, ctx.r9.u32);
	// lis r26,3344
	ctx.r26.s64 = 219152384;
	// stw r8,-140(r1)
	PPC_STORE_U32(ctx.r1.u32 + -140, ctx.r8.u32);
	// lis r25,3600
	ctx.r25.s64 = 235929600;
	// lis r24,3856
	ctx.r24.s64 = 252706816;
	// addi r21,r1,-128
	ctx.r21.s64 = ctx.r1.s64 + -128;
	// addi r5,r1,-112
	ctx.r5.s64 = ctx.r1.s64 + -112;
	// stw r10,-104(r1)
	PPC_STORE_U32(ctx.r1.u32 + -104, ctx.r10.u32);
	// ori r4,r27,4112
	ctx.r4.u64 = ctx.r27.u64 | 4112;
	// stw r11,-100(r1)
	PPC_STORE_U32(ctx.r1.u32 + -100, ctx.r11.u32);
	// ori r3,r26,4112
	ctx.r3.u64 = ctx.r26.u64 | 4112;
	// ori r9,r25,4112
	ctx.r9.u64 = ctx.r25.u64 | 4112;
	// stw r4,-128(r1)
	PPC_STORE_U32(ctx.r1.u32 + -128, ctx.r4.u32);
	// ori r8,r24,4112
	ctx.r8.u64 = ctx.r24.u64 | 4112;
	// stw r3,-124(r1)
	PPC_STORE_U32(ctx.r1.u32 + -124, ctx.r3.u32);
	// stw r9,-120(r1)
	PPC_STORE_U32(ctx.r1.u32 + -120, ctx.r9.u32);
	// lvx128 v62,r0,r23
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r23.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r8,-116(r1)
	PPC_STORE_U32(ctx.r1.u32 + -116, ctx.r8.u32);
	// lvx128 v60,r0,r21
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r21.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r29,2576
	ctx.r29.s64 = 168820736;
	// li r3,16
	ctx.r3.s64 = 16;
	// lvx128 v59,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// ori r6,r29,4112
	ctx.r6.u64 = ctx.r29.u64 | 4112;
	// li r11,32
	ctx.r11.s64 = 32;
	// stw r6,-136(r1)
	PPC_STORE_U32(ctx.r1.u32 + -136, ctx.r6.u32);
	// lis r6,-31948
	ctx.r6.s64 = -2093744128;
	// li r10,48
	ctx.r10.s64 = 48;
	// lvx128 v61,r0,r22
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r22.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r4,r6,11584
	ctx.r4.s64 = ctx.r6.s64 + 11584;
	// li r9,64
	ctx.r9.s64 = 64;
	// stvx128 v61,r4,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r4
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v62,r4,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v60,r4,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v59,r4,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// b 0x82ae34fc
	__restgprlr_21(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831503A0"))) PPC_WEAK_FUNC(sub_831503A0);
PPC_FUNC_IMPL(__imp__sub_831503A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
	// addi r9,r11,7904
	ctx.r9.s64 = ctx.r11.s64 + 7904;
	// lis r8,16
	ctx.r8.s64 = 1048576;
	// lis r7,273
	ctx.r7.s64 = 17891328;
	// lis r6,530
	ctx.r6.s64 = 34734080;
	// stw r8,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r8.u32);
	// lis r5,787
	ctx.r5.s64 = 51576832;
	// stw r7,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r7.u32);
	// stw r6,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r6.u32);
	// stw r5,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r5.u32);
	// lvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831503D8"))) PPC_WEAK_FUNC(sub_831503D8);
PPC_FUNC_IMPL(__imp__sub_831503D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
	// addi r9,r11,10992
	ctx.r9.s64 = ctx.r11.s64 + 10992;
	// lis r8,1044
	ctx.r8.s64 = 68419584;
	// lis r7,1301
	ctx.r7.s64 = 85262336;
	// lis r6,1558
	ctx.r6.s64 = 102105088;
	// stw r8,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r8.u32);
	// lis r5,1815
	ctx.r5.s64 = 118947840;
	// stw r7,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r7.u32);
	// stw r6,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r6.u32);
	// stw r5,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r5.u32);
	// lvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150410"))) PPC_WEAK_FUNC(sub_83150410);
PPC_FUNC_IMPL(__imp__sub_83150410) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
	// addi r9,r11,8208
	ctx.r9.s64 = ctx.r11.s64 + 8208;
	// lis r8,2072
	ctx.r8.s64 = 135790592;
	// lis r7,2329
	ctx.r7.s64 = 152633344;
	// lis r6,2586
	ctx.r6.s64 = 169476096;
	// stw r8,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r8.u32);
	// lis r5,2843
	ctx.r5.s64 = 186318848;
	// stw r7,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r7.u32);
	// stw r6,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r6.u32);
	// stw r5,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r5.u32);
	// lvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150448"))) PPC_WEAK_FUNC(sub_83150448);
PPC_FUNC_IMPL(__imp__sub_83150448) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
	// addi r9,r11,7872
	ctx.r9.s64 = ctx.r11.s64 + 7872;
	// lis r8,3100
	ctx.r8.s64 = 203161600;
	// lis r7,3357
	ctx.r7.s64 = 220004352;
	// lis r6,3614
	ctx.r6.s64 = 236847104;
	// stw r8,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r8.u32);
	// lis r5,3871
	ctx.r5.s64 = 253689856;
	// stw r7,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r7.u32);
	// stw r6,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r6.u32);
	// stw r5,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r5.u32);
	// lvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150480"))) PPC_WEAK_FUNC(sub_83150480);
PPC_FUNC_IMPL(__imp__sub_83150480) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// lis r9,1029
	ctx.r9.s64 = 67436544;
	// lis r8,2057
	ctx.r8.s64 = 134807552;
	// lis r7,3085
	ctx.r7.s64 = 202178560;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8272
	ctx.r5.s64 = ctx.r11.s64 + 8272;
	// ori r4,r10,4096
	ctx.r4.u64 = ctx.r10.u64 | 4096;
	// ori r3,r9,4352
	ctx.r3.u64 = ctx.r9.u64 | 4352;
	// ori r11,r8,4608
	ctx.r11.u64 = ctx.r8.u64 | 4608;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,4864
	ctx.r10.u64 = ctx.r7.u64 | 4864;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831504C8"))) PPC_WEAK_FUNC(sub_831504C8);
PPC_FUNC_IMPL(__imp__sub_831504C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// lis r9,1029
	ctx.r9.s64 = 67436544;
	// lis r8,2057
	ctx.r8.s64 = 134807552;
	// lis r7,3085
	ctx.r7.s64 = 202178560;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8128
	ctx.r5.s64 = ctx.r11.s64 + 8128;
	// ori r4,r10,5120
	ctx.r4.u64 = ctx.r10.u64 | 5120;
	// ori r3,r9,5376
	ctx.r3.u64 = ctx.r9.u64 | 5376;
	// ori r11,r8,5632
	ctx.r11.u64 = ctx.r8.u64 | 5632;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,5888
	ctx.r10.u64 = ctx.r7.u64 | 5888;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150510"))) PPC_WEAK_FUNC(sub_83150510);
PPC_FUNC_IMPL(__imp__sub_83150510) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// lis r9,1029
	ctx.r9.s64 = 67436544;
	// lis r8,2057
	ctx.r8.s64 = 134807552;
	// lis r7,3085
	ctx.r7.s64 = 202178560;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8160
	ctx.r5.s64 = ctx.r11.s64 + 8160;
	// ori r4,r10,6144
	ctx.r4.u64 = ctx.r10.u64 | 6144;
	// ori r3,r9,6400
	ctx.r3.u64 = ctx.r9.u64 | 6400;
	// ori r11,r8,6656
	ctx.r11.u64 = ctx.r8.u64 | 6656;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,6912
	ctx.r10.u64 = ctx.r7.u64 | 6912;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150558"))) PPC_WEAK_FUNC(sub_83150558);
PPC_FUNC_IMPL(__imp__sub_83150558) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// lis r9,1029
	ctx.r9.s64 = 67436544;
	// lis r8,2057
	ctx.r8.s64 = 134807552;
	// lis r7,3085
	ctx.r7.s64 = 202178560;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,11040
	ctx.r5.s64 = ctx.r11.s64 + 11040;
	// ori r4,r10,7168
	ctx.r4.u64 = ctx.r10.u64 | 7168;
	// ori r3,r9,7424
	ctx.r3.u64 = ctx.r9.u64 | 7424;
	// ori r11,r8,7680
	ctx.r11.u64 = ctx.r8.u64 | 7680;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,7936
	ctx.r10.u64 = ctx.r7.u64 | 7936;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831505A0"))) PPC_WEAK_FUNC(sub_831505A0);
PPC_FUNC_IMPL(__imp__sub_831505A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// lis r9,1029
	ctx.r9.s64 = 67436544;
	// lis r8,2057
	ctx.r8.s64 = 134807552;
	// lis r7,3085
	ctx.r7.s64 = 202178560;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8432
	ctx.r5.s64 = ctx.r11.s64 + 8432;
	// ori r4,r10,515
	ctx.r4.u64 = ctx.r10.u64 | 515;
	// ori r3,r9,1543
	ctx.r3.u64 = ctx.r9.u64 | 1543;
	// ori r11,r8,2571
	ctx.r11.u64 = ctx.r8.u64 | 2571;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,3599
	ctx.r10.u64 = ctx.r7.u64 | 3599;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831505E8"))) PPC_WEAK_FUNC(sub_831505E8);
PPC_FUNC_IMPL(__imp__sub_831505E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,258
	ctx.r10.s64 = 16908288;
	// lis r9,1286
	ctx.r9.s64 = 84279296;
	// lis r8,2314
	ctx.r8.s64 = 151650304;
	// lis r7,3342
	ctx.r7.s64 = 219021312;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,11072
	ctx.r5.s64 = ctx.r11.s64 + 11072;
	// ori r4,r10,772
	ctx.r4.u64 = ctx.r10.u64 | 772;
	// ori r3,r9,1800
	ctx.r3.u64 = ctx.r9.u64 | 1800;
	// ori r11,r8,2828
	ctx.r11.u64 = ctx.r8.u64 | 2828;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,3856
	ctx.r10.u64 = ctx.r7.u64 | 3856;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150630"))) PPC_WEAK_FUNC(sub_83150630);
PPC_FUNC_IMPL(__imp__sub_83150630) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,7936
	ctx.r10.s64 = 520093696;
	// lis r9,772
	ctx.r9.s64 = 50593792;
	// lis r8,1800
	ctx.r8.s64 = 117964800;
	// lis r7,2828
	ctx.r7.s64 = 185335808;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,8112
	ctx.r5.s64 = ctx.r11.s64 + 8112;
	// ori r4,r10,258
	ctx.r4.u64 = ctx.r10.u64 | 258;
	// ori r3,r9,1286
	ctx.r3.u64 = ctx.r9.u64 | 1286;
	// ori r11,r8,2314
	ctx.r11.u64 = ctx.r8.u64 | 2314;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,3342
	ctx.r10.u64 = ctx.r7.u64 | 3342;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150678"))) PPC_WEAK_FUNC(sub_83150678);
PPC_FUNC_IMPL(__imp__sub_83150678) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisb v0,0
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_set1_epi8(char(0x0)));
	// addi r10,r11,8416
	ctx.r10.s64 = ctx.r11.s64 + 8416;
	// stvx128 v0,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315068C"))) PPC_WEAK_FUNC(sub_8315068C);
PPC_FUNC_IMPL(__imp__sub_8315068C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150690"))) PPC_WEAK_FUNC(sub_83150690);
PPC_FUNC_IMPL(__imp__sub_83150690) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltish v0,1
	ctx.v0.s16[0] = int16_t(1);
	ctx.v0.s16[1] = int16_t(1);
	ctx.v0.s16[2] = int16_t(1);
	ctx.v0.s16[3] = int16_t(1);
	ctx.v0.s16[4] = int16_t(1);
	ctx.v0.s16[5] = int16_t(1);
	ctx.v0.s16[6] = int16_t(1);
	ctx.v0.s16[7] = int16_t(1);
	// addi r10,r11,8336
	ctx.r10.s64 = ctx.r11.s64 + 8336;
	// stvx128 v0,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831506A4"))) PPC_WEAK_FUNC(sub_831506A4);
PPC_FUNC_IMPL(__imp__sub_831506A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831506A8"))) PPC_WEAK_FUNC(sub_831506A8);
PPC_FUNC_IMPL(__imp__sub_831506A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltish v0,2
	ctx.v0.s16[0] = int16_t(2);
	ctx.v0.s16[1] = int16_t(2);
	ctx.v0.s16[2] = int16_t(2);
	ctx.v0.s16[3] = int16_t(2);
	ctx.v0.s16[4] = int16_t(2);
	ctx.v0.s16[5] = int16_t(2);
	ctx.v0.s16[6] = int16_t(2);
	ctx.v0.s16[7] = int16_t(2);
	// addi r10,r11,8352
	ctx.r10.s64 = ctx.r11.s64 + 8352;
	// stvx128 v0,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831506BC"))) PPC_WEAK_FUNC(sub_831506BC);
PPC_FUNC_IMPL(__imp__sub_831506BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831506C0"))) PPC_WEAK_FUNC(sub_831506C0);
PPC_FUNC_IMPL(__imp__sub_831506C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltish v0,3
	ctx.v0.s16[0] = int16_t(3);
	ctx.v0.s16[1] = int16_t(3);
	ctx.v0.s16[2] = int16_t(3);
	ctx.v0.s16[3] = int16_t(3);
	ctx.v0.s16[4] = int16_t(3);
	ctx.v0.s16[5] = int16_t(3);
	ctx.v0.s16[6] = int16_t(3);
	ctx.v0.s16[7] = int16_t(3);
	// addi r10,r11,7744
	ctx.r10.s64 = ctx.r11.s64 + 7744;
	// stvx128 v0,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831506D4"))) PPC_WEAK_FUNC(sub_831506D4);
PPC_FUNC_IMPL(__imp__sub_831506D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831506D8"))) PPC_WEAK_FUNC(sub_831506D8);
PPC_FUNC_IMPL(__imp__sub_831506D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltish v0,4
	ctx.v0.s16[0] = int16_t(4);
	ctx.v0.s16[1] = int16_t(4);
	ctx.v0.s16[2] = int16_t(4);
	ctx.v0.s16[3] = int16_t(4);
	ctx.v0.s16[4] = int16_t(4);
	ctx.v0.s16[5] = int16_t(4);
	ctx.v0.s16[6] = int16_t(4);
	ctx.v0.s16[7] = int16_t(4);
	// addi r10,r11,8240
	ctx.r10.s64 = ctx.r11.s64 + 8240;
	// stvx128 v0,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831506EC"))) PPC_WEAK_FUNC(sub_831506EC);
PPC_FUNC_IMPL(__imp__sub_831506EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831506F0"))) PPC_WEAK_FUNC(sub_831506F0);
PPC_FUNC_IMPL(__imp__sub_831506F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltish v0,5
	ctx.v0.s16[0] = int16_t(5);
	ctx.v0.s16[1] = int16_t(5);
	ctx.v0.s16[2] = int16_t(5);
	ctx.v0.s16[3] = int16_t(5);
	ctx.v0.s16[4] = int16_t(5);
	ctx.v0.s16[5] = int16_t(5);
	ctx.v0.s16[6] = int16_t(5);
	ctx.v0.s16[7] = int16_t(5);
	// addi r10,r11,8320
	ctx.r10.s64 = ctx.r11.s64 + 8320;
	// stvx128 v0,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150704"))) PPC_WEAK_FUNC(sub_83150704);
PPC_FUNC_IMPL(__imp__sub_83150704) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150708"))) PPC_WEAK_FUNC(sub_83150708);
PPC_FUNC_IMPL(__imp__sub_83150708) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltish v0,6
	ctx.v0.s16[0] = int16_t(6);
	ctx.v0.s16[1] = int16_t(6);
	ctx.v0.s16[2] = int16_t(6);
	ctx.v0.s16[3] = int16_t(6);
	ctx.v0.s16[4] = int16_t(6);
	ctx.v0.s16[5] = int16_t(6);
	ctx.v0.s16[6] = int16_t(6);
	ctx.v0.s16[7] = int16_t(6);
	// addi r10,r11,8224
	ctx.r10.s64 = ctx.r11.s64 + 8224;
	// stvx128 v0,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v0.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315071C"))) PPC_WEAK_FUNC(sub_8315071C);
PPC_FUNC_IMPL(__imp__sub_8315071C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150720"))) PPC_WEAK_FUNC(sub_83150720);
PPC_FUNC_IMPL(__imp__sub_83150720) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,8416
	ctx.r9.s64 = ctx.r11.s64 + 8416;
	// addi r11,r10,11456
	ctx.r11.s64 = ctx.r10.s64 + 11456;
	// li r5,112
	ctx.r5.s64 = 112;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,16
	ctx.r3.s64 = ctx.r11.s64 + 16;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// b 0x82ae4c10
	sub_82AE4C10(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83150748"))) PPC_WEAK_FUNC(sub_83150748);
PPC_FUNC_IMPL(__imp__sub_83150748) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r11,r11,30352
	ctx.r11.s64 = ctx.r11.s64 + 30352;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,32
	ctx.r3.s64 = ctx.r11.s64 + 32;
	// bl 0x82bbd0b0
	ctx.lr = 0x8315076C;
	sub_82BBD0B0(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29424
	ctx.r3.s64 = ctx.r10.s64 + 29424;
	// bl 0x82ae4088
	ctx.lr = 0x83150778;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150788"))) PPC_WEAK_FUNC(sub_83150788);
PPC_FUNC_IMPL(__imp__sub_83150788) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-32248
	ctx.r9.s64 = -2113404928;
	// lis r8,-31948
	ctx.r8.s64 = -2093744128;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32148
	ctx.r10.s64 = -2106851328;
	// addi r4,r9,10316
	ctx.r4.s64 = ctx.r9.s64 + 10316;
	// addi r3,r8,7968
	ctx.r3.s64 = ctx.r8.s64 + 7968;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,1200
	ctx.r5.s64 = ctx.r10.s64 + 1200;
	// bl 0x82d336b8
	ctx.lr = 0x831507C4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,29408
	ctx.r3.s64 = ctx.r7.s64 + 29408;
	// bl 0x82ae4088
	ctx.lr = 0x831507D0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831507E0"))) PPC_WEAK_FUNC(sub_831507E0);
PPC_FUNC_IMPL(__imp__sub_831507E0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// li r10,5381
	ctx.r10.s64 = 5381;
	// lwz r11,-996(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -996);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// lbz r8,0(r11)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r11.u32 + 0);
	// extsb r11,r8
	ctx.r11.s64 = ctx.r8.s8;
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x83150820
	if (ctx.cr6.eq) goto loc_83150820;
	// addi r9,r9,-1
	ctx.r9.s64 = ctx.r9.s64 + -1;
loc_83150804:
	// rlwinm r7,r10,5,0,26
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 5) & 0xFFFFFFE0;
	// lbzu r8,1(r9)
	ea = 1 + ctx.r9.u32;
	ctx.r8.u64 = PPC_LOAD_U8(ea);
	ctx.r9.u32 = ea;
	// add r10,r7,r10
	ctx.r10.u64 = ctx.r7.u64 + ctx.r10.u64;
	// add r10,r10,r11
	ctx.r10.u64 = ctx.r10.u64 + ctx.r11.u64;
	// extsb r11,r8
	ctx.r11.s64 = ctx.r8.s8;
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x83150804
	if (!ctx.cr6.eq) goto loc_83150804;
loc_83150820:
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// stw r10,7660(r11)
	PPC_STORE_U32(ctx.r11.u32 + 7660, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315082C"))) PPC_WEAK_FUNC(sub_8315082C);
PPC_FUNC_IMPL(__imp__sub_8315082C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150830"))) PPC_WEAK_FUNC(sub_83150830);
PPC_FUNC_IMPL(__imp__sub_83150830) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,22831
	ctx.r10.s64 = 1496252416;
	// lis r9,-25085
	ctx.r9.s64 = -1643970560;
	// lis r8,-1917
	ctx.r8.s64 = -125632512;
	// lis r7,5345
	ctx.r7.s64 = 350289920;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,13088
	ctx.r5.s64 = ctx.r11.s64 + 13088;
	// ori r4,r10,41035
	ctx.r4.u64 = ctx.r10.u64 | 41035;
	// ori r3,r9,30060
	ctx.r3.u64 = ctx.r9.u64 | 30060;
	// ori r11,r8,49882
	ctx.r11.u64 = ctx.r8.u64 | 49882;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,14007
	ctx.r10.u64 = ctx.r7.u64 | 14007;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150878"))) PPC_WEAK_FUNC(sub_83150878);
PPC_FUNC_IMPL(__imp__sub_83150878) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,4096
	ctx.r10.s64 = 268435456;
	// lis r9,4097
	ctx.r9.s64 = 268500992;
	// lis r8,4098
	ctx.r8.s64 = 268566528;
	// lis r7,4099
	ctx.r7.s64 = 268632064;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,12832
	ctx.r5.s64 = ctx.r11.s64 + 12832;
	// ori r4,r10,2566
	ctx.r4.u64 = ctx.r10.u64 | 2566;
	// ori r3,r9,2830
	ctx.r3.u64 = ctx.r9.u64 | 2830;
	// ori r11,r8,3080
	ctx.r11.u64 = ctx.r8.u64 | 3080;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,3343
	ctx.r10.u64 = ctx.r7.u64 | 3343;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831508C0"))) PPC_WEAK_FUNC(sub_831508C0);
PPC_FUNC_IMPL(__imp__sub_831508C0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,13104
	ctx.r8.s64 = ctx.r10.s64 + 13104;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831508E0"))) PPC_WEAK_FUNC(sub_831508E0);
PPC_FUNC_IMPL(__imp__sub_831508E0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,12864
	ctx.r8.s64 = ctx.r10.s64 + 12864;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150900"))) PPC_WEAK_FUNC(sub_83150900);
PPC_FUNC_IMPL(__imp__sub_83150900) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,12752
	ctx.r8.s64 = ctx.r10.s64 + 12752;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150920"))) PPC_WEAK_FUNC(sub_83150920);
PPC_FUNC_IMPL(__imp__sub_83150920) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,12896
	ctx.r8.s64 = ctx.r10.s64 + 12896;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150940"))) PPC_WEAK_FUNC(sub_83150940);
PPC_FUNC_IMPL(__imp__sub_83150940) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,12800
	ctx.r8.s64 = ctx.r10.s64 + 12800;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150960"))) PPC_WEAK_FUNC(sub_83150960);
PPC_FUNC_IMPL(__imp__sub_83150960) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,12768
	ctx.r8.s64 = ctx.r10.s64 + 12768;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315097C"))) PPC_WEAK_FUNC(sub_8315097C);
PPC_FUNC_IMPL(__imp__sub_8315097C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150980"))) PPC_WEAK_FUNC(sub_83150980);
PPC_FUNC_IMPL(__imp__sub_83150980) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,12880
	ctx.r8.s64 = ctx.r10.s64 + 12880;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831509A0"))) PPC_WEAK_FUNC(sub_831509A0);
PPC_FUNC_IMPL(__imp__sub_831509A0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,12656
	ctx.r8.s64 = ctx.r10.s64 + 12656;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831509C0"))) PPC_WEAK_FUNC(sub_831509C0);
PPC_FUNC_IMPL(__imp__sub_831509C0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,2047
	ctx.r10.s64 = 2047;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,13136
	ctx.r8.s64 = ctx.r9.s64 + 13136;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831509E4"))) PPC_WEAK_FUNC(sub_831509E4);
PPC_FUNC_IMPL(__imp__sub_831509E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831509E8"))) PPC_WEAK_FUNC(sub_831509E8);
PPC_FUNC_IMPL(__imp__sub_831509E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,1023
	ctx.r10.s64 = 1023;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,12736
	ctx.r8.s64 = ctx.r9.s64 + 12736;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150A0C"))) PPC_WEAK_FUNC(sub_83150A0C);
PPC_FUNC_IMPL(__imp__sub_83150A0C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150A10"))) PPC_WEAK_FUNC(sub_83150A10);
PPC_FUNC_IMPL(__imp__sub_83150A10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,12784
	ctx.r10.s64 = ctx.r11.s64 + 12784;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150A24"))) PPC_WEAK_FUNC(sub_83150A24);
PPC_FUNC_IMPL(__imp__sub_83150A24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150A28"))) PPC_WEAK_FUNC(sub_83150A28);
PPC_FUNC_IMPL(__imp__sub_83150A28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,12688
	ctx.r10.s64 = ctx.r11.s64 + 12688;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150A3C"))) PPC_WEAK_FUNC(sub_83150A3C);
PPC_FUNC_IMPL(__imp__sub_83150A3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150A40"))) PPC_WEAK_FUNC(sub_83150A40);
PPC_FUNC_IMPL(__imp__sub_83150A40) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,21
	ctx.r10.s64 = 21;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,12672
	ctx.r8.s64 = ctx.r9.s64 + 12672;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150A64"))) PPC_WEAK_FUNC(sub_83150A64);
PPC_FUNC_IMPL(__imp__sub_83150A64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150A68"))) PPC_WEAK_FUNC(sub_83150A68);
PPC_FUNC_IMPL(__imp__sub_83150A68) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,22
	ctx.r10.s64 = 22;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,12816
	ctx.r8.s64 = ctx.r9.s64 + 12816;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150A8C"))) PPC_WEAK_FUNC(sub_83150A8C);
PPC_FUNC_IMPL(__imp__sub_83150A8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150A90"))) PPC_WEAK_FUNC(sub_83150A90);
PPC_FUNC_IMPL(__imp__sub_83150A90) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,12912
	ctx.r8.s64 = ctx.r10.s64 + 12912;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150AB0"))) PPC_WEAK_FUNC(sub_83150AB0);
PPC_FUNC_IMPL(__imp__sub_83150AB0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,12848
	ctx.r8.s64 = ctx.r10.s64 + 12848;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150AD0"))) PPC_WEAK_FUNC(sub_83150AD0);
PPC_FUNC_IMPL(__imp__sub_83150AD0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,12704
	ctx.r8.s64 = ctx.r10.s64 + 12704;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150AF0"))) PPC_WEAK_FUNC(sub_83150AF0);
PPC_FUNC_IMPL(__imp__sub_83150AF0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,12720
	ctx.r8.s64 = ctx.r10.s64 + 12720;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150B10"))) PPC_WEAK_FUNC(sub_83150B10);
PPC_FUNC_IMPL(__imp__sub_83150B10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// lis r9,-32248
	ctx.r9.s64 = -2113404928;
	// addi r11,r11,32328
	ctx.r11.s64 = ctx.r11.s64 + 32328;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r8,r9,32716
	ctx.r8.s64 = ctx.r9.s64 + 32716;
	// li r9,1
	ctx.r9.s64 = 1;
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,23(r11)
	PPC_STORE_U8(ctx.r11.u32 + 23, ctx.r10.u8);
	// stw r8,28(r11)
	PPC_STORE_U32(ctx.r11.u32 + 28, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r9,24(r11)
	PPC_STORE_U32(ctx.r11.u32 + 24, ctx.r9.u32);
	// li r5,1
	ctx.r5.s64 = 1;
	// stb r9,35(r11)
	PPC_STORE_U8(ctx.r11.u32 + 35, ctx.r9.u8);
	// stb r9,40(r11)
	PPC_STORE_U8(ctx.r11.u32 + 40, ctx.r9.u8);
	// stb r9,45(r11)
	PPC_STORE_U8(ctx.r11.u32 + 45, ctx.r9.u8);
	// li r9,2
	ctx.r9.s64 = 2;
	// stb r7,32(r11)
	PPC_STORE_U8(ctx.r11.u32 + 32, ctx.r7.u8);
	// stb r7,37(r11)
	PPC_STORE_U8(ctx.r11.u32 + 37, ctx.r7.u8);
	// stb r7,42(r11)
	PPC_STORE_U8(ctx.r11.u32 + 42, ctx.r7.u8);
	// lis r7,-32248
	ctx.r7.s64 = -2113404928;
	// stb r8,36(r11)
	PPC_STORE_U8(ctx.r11.u32 + 36, ctx.r8.u8);
	// stb r8,41(r11)
	PPC_STORE_U8(ctx.r11.u32 + 41, ctx.r8.u8);
	// addi r7,r7,32696
	ctx.r7.s64 = ctx.r7.s64 + 32696;
	// stb r8,46(r11)
	PPC_STORE_U8(ctx.r11.u32 + 46, ctx.r8.u8);
	// stb r6,33(r11)
	PPC_STORE_U8(ctx.r11.u32 + 33, ctx.r6.u8);
	// stb r5,34(r11)
	PPC_STORE_U8(ctx.r11.u32 + 34, ctx.r5.u8);
	// stb r6,38(r11)
	PPC_STORE_U8(ctx.r11.u32 + 38, ctx.r6.u8);
	// stb r5,39(r11)
	PPC_STORE_U8(ctx.r11.u32 + 39, ctx.r5.u8);
	// stb r6,43(r11)
	PPC_STORE_U8(ctx.r11.u32 + 43, ctx.r6.u8);
	// stb r5,44(r11)
	PPC_STORE_U8(ctx.r11.u32 + 44, ctx.r5.u8);
	// stb r10,47(r11)
	PPC_STORE_U8(ctx.r11.u32 + 47, ctx.r10.u8);
	// stw r9,48(r11)
	PPC_STORE_U32(ctx.r11.u32 + 48, ctx.r9.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r7,52(r11)
	PPC_STORE_U32(ctx.r11.u32 + 52, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,58(r11)
	PPC_STORE_U8(ctx.r11.u32 + 58, ctx.r9.u8);
	// stb r9,62(r11)
	PPC_STORE_U8(ctx.r11.u32 + 62, ctx.r9.u8);
	// addi r9,r11,23
	ctx.r9.s64 = ctx.r11.s64 + 23;
	// addi r9,r11,47
	ctx.r9.s64 = ctx.r11.s64 + 47;
	// stb r8,56(r11)
	PPC_STORE_U8(ctx.r11.u32 + 56, ctx.r8.u8);
	// addi r9,r11,71
	ctx.r9.s64 = ctx.r11.s64 + 71;
	// stb r8,60(r11)
	PPC_STORE_U8(ctx.r11.u32 + 60, ctx.r8.u8);
	// addi r9,r11,95
	ctx.r9.s64 = ctx.r11.s64 + 95;
	// stb r8,64(r11)
	PPC_STORE_U8(ctx.r11.u32 + 64, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,61(r11)
	PPC_STORE_U8(ctx.r11.u32 + 61, ctx.r7.u8);
	// lis r8,-32248
	ctx.r8.s64 = -2113404928;
	// stb r7,65(r11)
	PPC_STORE_U8(ctx.r11.u32 + 65, ctx.r7.u8);
	// stb r9,69(r11)
	PPC_STORE_U8(ctx.r11.u32 + 69, ctx.r9.u8);
	// li r9,3
	ctx.r9.s64 = 3;
	// stb r6,57(r11)
	PPC_STORE_U8(ctx.r11.u32 + 57, ctx.r6.u8);
	// addi r8,r8,32680
	ctx.r8.s64 = ctx.r8.s64 + 32680;
	// stb r10,59(r11)
	PPC_STORE_U8(ctx.r11.u32 + 59, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r6,63(r11)
	PPC_STORE_U8(ctx.r11.u32 + 63, ctx.r6.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,68(r11)
	PPC_STORE_U8(ctx.r11.u32 + 68, ctx.r10.u8);
	// stb r5,66(r11)
	PPC_STORE_U8(ctx.r11.u32 + 66, ctx.r5.u8);
	// stb r6,67(r11)
	PPC_STORE_U8(ctx.r11.u32 + 67, ctx.r6.u8);
	// stb r10,70(r11)
	PPC_STORE_U8(ctx.r11.u32 + 70, ctx.r10.u8);
	// stb r10,71(r11)
	PPC_STORE_U8(ctx.r11.u32 + 71, ctx.r10.u8);
	// stw r9,72(r11)
	PPC_STORE_U32(ctx.r11.u32 + 72, ctx.r9.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,76(r11)
	PPC_STORE_U32(ctx.r11.u32 + 76, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,80(r11)
	PPC_STORE_U8(ctx.r11.u32 + 80, ctx.r7.u8);
	// stb r8,82(r11)
	PPC_STORE_U8(ctx.r11.u32 + 82, ctx.r8.u8);
	// stb r9,81(r11)
	PPC_STORE_U8(ctx.r11.u32 + 81, ctx.r9.u8);
	// stb r7,83(r11)
	PPC_STORE_U8(ctx.r11.u32 + 83, ctx.r7.u8);
	// stb r8,85(r11)
	PPC_STORE_U8(ctx.r11.u32 + 85, ctx.r8.u8);
	// stb r9,84(r11)
	PPC_STORE_U8(ctx.r11.u32 + 84, ctx.r9.u8);
	// stb r7,86(r11)
	PPC_STORE_U8(ctx.r11.u32 + 86, ctx.r7.u8);
	// stb r8,88(r11)
	PPC_STORE_U8(ctx.r11.u32 + 88, ctx.r8.u8);
	// stb r9,87(r11)
	PPC_STORE_U8(ctx.r11.u32 + 87, ctx.r9.u8);
	// stb r7,89(r11)
	PPC_STORE_U8(ctx.r11.u32 + 89, ctx.r7.u8);
	// stb r8,91(r11)
	PPC_STORE_U8(ctx.r11.u32 + 91, ctx.r8.u8);
	// stb r9,90(r11)
	PPC_STORE_U8(ctx.r11.u32 + 90, ctx.r9.u8);
	// stb r7,92(r11)
	PPC_STORE_U8(ctx.r11.u32 + 92, ctx.r7.u8);
	// lis r7,-32248
	ctx.r7.s64 = -2113404928;
	// stb r8,94(r11)
	PPC_STORE_U8(ctx.r11.u32 + 94, ctx.r8.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r9,93(r11)
	PPC_STORE_U8(ctx.r11.u32 + 93, ctx.r9.u8);
	// addi r8,r7,32648
	ctx.r8.s64 = ctx.r7.s64 + 32648;
	// stb r10,95(r11)
	PPC_STORE_U8(ctx.r11.u32 + 95, ctx.r10.u8);
	// stw r8,100(r11)
	PPC_STORE_U32(ctx.r11.u32 + 100, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// li r9,4
	ctx.r9.s64 = 4;
	// stb r10,106(r11)
	PPC_STORE_U8(ctx.r11.u32 + 106, ctx.r10.u8);
	// stb r8,105(r11)
	PPC_STORE_U8(ctx.r11.u32 + 105, ctx.r8.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,108(r11)
	PPC_STORE_U8(ctx.r11.u32 + 108, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r9,96(r11)
	PPC_STORE_U32(ctx.r11.u32 + 96, ctx.r9.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,104(r11)
	PPC_STORE_U8(ctx.r11.u32 + 104, ctx.r7.u8);
	// addi r9,r11,119
	ctx.r9.s64 = ctx.r11.s64 + 119;
	// stb r8,114(r11)
	PPC_STORE_U8(ctx.r11.u32 + 114, ctx.r8.u8);
	// addi r9,r11,143
	ctx.r9.s64 = ctx.r11.s64 + 143;
	// stb r10,107(r11)
	PPC_STORE_U8(ctx.r11.u32 + 107, ctx.r10.u8);
	// stb r10,109(r11)
	PPC_STORE_U8(ctx.r11.u32 + 109, ctx.r10.u8);
	// li r9,5
	ctx.r9.s64 = 5;
	// stb r10,110(r11)
	PPC_STORE_U8(ctx.r11.u32 + 110, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,111(r11)
	PPC_STORE_U8(ctx.r11.u32 + 111, ctx.r10.u8);
	// lis r8,-32248
	ctx.r8.s64 = -2113404928;
	// stb r10,112(r11)
	PPC_STORE_U8(ctx.r11.u32 + 112, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,113(r11)
	PPC_STORE_U8(ctx.r11.u32 + 113, ctx.r10.u8);
	// addi r8,r8,32620
	ctx.r8.s64 = ctx.r8.s64 + 32620;
	// stb r10,115(r11)
	PPC_STORE_U8(ctx.r11.u32 + 115, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,116(r11)
	PPC_STORE_U8(ctx.r11.u32 + 116, ctx.r10.u8);
	// stb r10,117(r11)
	PPC_STORE_U8(ctx.r11.u32 + 117, ctx.r10.u8);
	// stb r10,118(r11)
	PPC_STORE_U8(ctx.r11.u32 + 118, ctx.r10.u8);
	// stb r10,119(r11)
	PPC_STORE_U8(ctx.r11.u32 + 119, ctx.r10.u8);
	// stw r9,120(r11)
	PPC_STORE_U32(ctx.r11.u32 + 120, ctx.r9.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,124(r11)
	PPC_STORE_U32(ctx.r11.u32 + 124, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,129(r11)
	PPC_STORE_U8(ctx.r11.u32 + 129, ctx.r9.u8);
	// stb r9,132(r11)
	PPC_STORE_U8(ctx.r11.u32 + 132, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,130(r11)
	PPC_STORE_U8(ctx.r11.u32 + 130, ctx.r10.u8);
	// stb r10,131(r11)
	PPC_STORE_U8(ctx.r11.u32 + 131, ctx.r10.u8);
	// stb r9,138(r11)
	PPC_STORE_U8(ctx.r11.u32 + 138, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,133(r11)
	PPC_STORE_U8(ctx.r11.u32 + 133, ctx.r10.u8);
	// stb r7,128(r11)
	PPC_STORE_U8(ctx.r11.u32 + 128, ctx.r7.u8);
	// stb r10,134(r11)
	PPC_STORE_U8(ctx.r11.u32 + 134, ctx.r10.u8);
	// stb r10,135(r11)
	PPC_STORE_U8(ctx.r11.u32 + 135, ctx.r10.u8);
	// stb r10,136(r11)
	PPC_STORE_U8(ctx.r11.u32 + 136, ctx.r10.u8);
	// stb r10,137(r11)
	PPC_STORE_U8(ctx.r11.u32 + 137, ctx.r10.u8);
	// stb r10,139(r11)
	PPC_STORE_U8(ctx.r11.u32 + 139, ctx.r10.u8);
	// stb r10,140(r11)
	PPC_STORE_U8(ctx.r11.u32 + 140, ctx.r10.u8);
	// stb r10,141(r11)
	PPC_STORE_U8(ctx.r11.u32 + 141, ctx.r10.u8);
	// stb r10,142(r11)
	PPC_STORE_U8(ctx.r11.u32 + 142, ctx.r10.u8);
	// stb r10,143(r11)
	PPC_STORE_U8(ctx.r11.u32 + 143, ctx.r10.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83150D44"))) PPC_WEAK_FUNC(sub_83150D44);
PPC_FUNC_IMPL(__imp__sub_83150D44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83150D48"))) PPC_WEAK_FUNC(sub_83150D48);
PPC_FUNC_IMPL(__imp__sub_83150D48) {
	PPC_FUNC_PROLOGUE();
	// std r31,-8(r1)
	PPC_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// addi r11,r11,32472
	ctx.r11.s64 = ctx.r11.s64 + 32472;
	// li r10,0
	ctx.r10.s64 = 0;
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// addi r4,r9,13145
	ctx.r4.s64 = ctx.r9.s64 + 13145;
	// addi r7,r8,-30844
	ctx.r7.s64 = ctx.r8.s64 + -30844;
	// stb r10,33(r11)
	PPC_STORE_U8(ctx.r11.u32 + 33, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,34(r11)
	PPC_STORE_U8(ctx.r11.u32 + 34, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,35(r11)
	PPC_STORE_U8(ctx.r11.u32 + 35, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,40(r11)
	PPC_STORE_U32(ctx.r11.u32 + 40, ctx.r8.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r7,44(r11)
	PPC_STORE_U32(ctx.r11.u32 + 44, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r4,36(r11)
	PPC_STORE_U32(ctx.r11.u32 + 36, ctx.r4.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,55(r11)
	PPC_STORE_U8(ctx.r11.u32 + 55, ctx.r9.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,54(r11)
	PPC_STORE_U8(ctx.r11.u32 + 54, ctx.r7.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,69(r11)
	PPC_STORE_U8(ctx.r11.u32 + 69, ctx.r7.u8);
	// addi r9,r11,33
	ctx.r9.s64 = ctx.r11.s64 + 33;
	// stb r8,56(r11)
	PPC_STORE_U8(ctx.r11.u32 + 56, ctx.r8.u8);
	// stw r10,48(r11)
	PPC_STORE_U32(ctx.r11.u32 + 48, ctx.r10.u32);
	// lis r7,-32255
	ctx.r7.s64 = -2113863680;
	// stb r10,52(r11)
	PPC_STORE_U8(ctx.r11.u32 + 52, ctx.r10.u8);
	// addi r9,r11,73
	ctx.r9.s64 = ctx.r11.s64 + 73;
	// stb r10,53(r11)
	PPC_STORE_U8(ctx.r11.u32 + 53, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,57(r11)
	PPC_STORE_U8(ctx.r11.u32 + 57, ctx.r10.u8);
	// addi r9,r11,113
	ctx.r9.s64 = ctx.r11.s64 + 113;
	// stb r10,58(r11)
	PPC_STORE_U8(ctx.r11.u32 + 58, ctx.r10.u8);
	// li r9,2
	ctx.r9.s64 = 2;
	// stb r10,59(r11)
	PPC_STORE_U8(ctx.r11.u32 + 59, ctx.r10.u8);
	// mr r8,r4
	ctx.r8.u64 = ctx.r4.u64;
	// stb r10,60(r11)
	PPC_STORE_U8(ctx.r11.u32 + 60, ctx.r10.u8);
	// addi r8,r7,-32344
	ctx.r8.s64 = ctx.r7.s64 + -32344;
	// stb r10,61(r11)
	PPC_STORE_U8(ctx.r11.u32 + 61, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,62(r11)
	PPC_STORE_U8(ctx.r11.u32 + 62, ctx.r10.u8);
	// mr r3,r10
	ctx.r3.u64 = ctx.r10.u64;
	// stb r10,63(r11)
	PPC_STORE_U8(ctx.r11.u32 + 63, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,64(r11)
	PPC_STORE_U8(ctx.r11.u32 + 64, ctx.r10.u8);
	// stb r10,65(r11)
	PPC_STORE_U8(ctx.r11.u32 + 65, ctx.r10.u8);
	// stb r10,66(r11)
	PPC_STORE_U8(ctx.r11.u32 + 66, ctx.r10.u8);
	// stb r10,67(r11)
	PPC_STORE_U8(ctx.r11.u32 + 67, ctx.r10.u8);
	// stb r10,68(r11)
	PPC_STORE_U8(ctx.r11.u32 + 68, ctx.r10.u8);
	// stb r10,70(r11)
	PPC_STORE_U8(ctx.r11.u32 + 70, ctx.r10.u8);
	// stb r10,71(r11)
	PPC_STORE_U8(ctx.r11.u32 + 71, ctx.r10.u8);
	// stb r10,72(r11)
	PPC_STORE_U8(ctx.r11.u32 + 72, ctx.r10.u8);
	// stb r10,73(r11)
	PPC_STORE_U8(ctx.r11.u32 + 73, ctx.r10.u8);
	// stb r10,74(r11)
	PPC_STORE_U8(ctx.r11.u32 + 74, ctx.r10.u8);
	// stb r10,75(r11)
	PPC_STORE_U8(ctx.r11.u32 + 75, ctx.r10.u8);
	// stw r9,80(r11)
	PPC_STORE_U32(ctx.r11.u32 + 80, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,84(r11)
	PPC_STORE_U32(ctx.r11.u32 + 84, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r4,76(r11)
	PPC_STORE_U32(ctx.r11.u32 + 76, ctx.r4.u32);
	// stw r8,88(r11)
	PPC_STORE_U32(ctx.r11.u32 + 88, ctx.r8.u32);
	// stb r10,92(r11)
	PPC_STORE_U8(ctx.r11.u32 + 92, ctx.r10.u8);
	// stb r10,93(r11)
	PPC_STORE_U8(ctx.r11.u32 + 93, ctx.r10.u8);
	// stb r8,94(r11)
	PPC_STORE_U8(ctx.r11.u32 + 94, ctx.r8.u8);
	// stb r7,95(r11)
	PPC_STORE_U8(ctx.r11.u32 + 95, ctx.r7.u8);
	// stb r9,96(r11)
	PPC_STORE_U8(ctx.r11.u32 + 96, ctx.r9.u8);
	// stb r8,98(r11)
	PPC_STORE_U8(ctx.r11.u32 + 98, ctx.r8.u8);
	// stb r9,99(r11)
	PPC_STORE_U8(ctx.r11.u32 + 99, ctx.r9.u8);
	// stb r7,100(r11)
	PPC_STORE_U8(ctx.r11.u32 + 100, ctx.r7.u8);
	// stb r8,101(r11)
	PPC_STORE_U8(ctx.r11.u32 + 101, ctx.r8.u8);
	// stb r9,102(r11)
	PPC_STORE_U8(ctx.r11.u32 + 102, ctx.r9.u8);
	// stb r7,103(r11)
	PPC_STORE_U8(ctx.r11.u32 + 103, ctx.r7.u8);
	// stb r8,104(r11)
	PPC_STORE_U8(ctx.r11.u32 + 104, ctx.r8.u8);
	// stb r9,105(r11)
	PPC_STORE_U8(ctx.r11.u32 + 105, ctx.r9.u8);
	// stb r7,106(r11)
	PPC_STORE_U8(ctx.r11.u32 + 106, ctx.r7.u8);
	// stb r8,107(r11)
	PPC_STORE_U8(ctx.r11.u32 + 107, ctx.r8.u8);
	// stb r8,110(r11)
	PPC_STORE_U8(ctx.r11.u32 + 110, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,108(r11)
	PPC_STORE_U8(ctx.r11.u32 + 108, ctx.r9.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r9,111(r11)
	PPC_STORE_U8(ctx.r11.u32 + 111, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,109(r11)
	PPC_STORE_U8(ctx.r11.u32 + 109, ctx.r7.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,112(r11)
	PPC_STORE_U8(ctx.r11.u32 + 112, ctx.r7.u8);
	// addi r7,r8,-30856
	ctx.r7.s64 = ctx.r8.s64 + -30856;
	// stb r10,97(r11)
	PPC_STORE_U8(ctx.r11.u32 + 97, ctx.r10.u8);
	// li r8,3
	ctx.r8.s64 = 3;
	// stb r10,113(r11)
	PPC_STORE_U8(ctx.r11.u32 + 113, ctx.r10.u8);
	// addi r9,r11,153
	ctx.r9.s64 = ctx.r11.s64 + 153;
	// stb r10,114(r11)
	PPC_STORE_U8(ctx.r11.u32 + 114, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,115(r11)
	PPC_STORE_U8(ctx.r11.u32 + 115, ctx.r10.u8);
	// stw r7,124(r11)
	PPC_STORE_U32(ctx.r11.u32 + 124, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,120(r11)
	PPC_STORE_U32(ctx.r11.u32 + 120, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,135(r11)
	PPC_STORE_U8(ctx.r11.u32 + 135, ctx.r7.u8);
	// mr r5,r10
	ctx.r5.u64 = ctx.r10.u64;
	// stb r7,139(r11)
	PPC_STORE_U8(ctx.r11.u32 + 139, ctx.r7.u8);
	// li r5,1
	ctx.r5.s64 = 1;
	// stb r7,144(r11)
	PPC_STORE_U8(ctx.r11.u32 + 144, ctx.r7.u8);
	// mr r31,r10
	ctx.r31.u64 = ctx.r10.u64;
	// stb r7,147(r11)
	PPC_STORE_U8(ctx.r11.u32 + 147, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,140(r11)
	PPC_STORE_U8(ctx.r11.u32 + 140, ctx.r9.u8);
	// stb r9,143(r11)
	PPC_STORE_U8(ctx.r11.u32 + 143, ctx.r9.u8);
	// addi r7,r7,-30872
	ctx.r7.s64 = ctx.r7.s64 + -30872;
	// stb r9,146(r11)
	PPC_STORE_U8(ctx.r11.u32 + 146, ctx.r9.u8);
	// stb r9,149(r11)
	PPC_STORE_U8(ctx.r11.u32 + 149, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,134(r11)
	PPC_STORE_U8(ctx.r11.u32 + 134, ctx.r8.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,138(r11)
	PPC_STORE_U8(ctx.r11.u32 + 138, ctx.r8.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,142(r11)
	PPC_STORE_U8(ctx.r11.u32 + 142, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,145(r11)
	PPC_STORE_U8(ctx.r11.u32 + 145, ctx.r8.u8);
	// stb r8,148(r11)
	PPC_STORE_U8(ctx.r11.u32 + 148, ctx.r8.u8);
	// stb r8,151(r11)
	PPC_STORE_U8(ctx.r11.u32 + 151, ctx.r8.u8);
	// li r8,4
	ctx.r8.s64 = 4;
	// stw r4,116(r11)
	PPC_STORE_U32(ctx.r11.u32 + 116, ctx.r4.u32);
	// stb r10,132(r11)
	PPC_STORE_U8(ctx.r11.u32 + 132, ctx.r10.u8);
	// stb r10,133(r11)
	PPC_STORE_U8(ctx.r11.u32 + 133, ctx.r10.u8);
	// stw r6,128(r11)
	PPC_STORE_U32(ctx.r11.u32 + 128, ctx.r6.u32);
	// stb r10,137(r11)
	PPC_STORE_U8(ctx.r11.u32 + 137, ctx.r10.u8);
	// stb r6,136(r11)
	PPC_STORE_U8(ctx.r11.u32 + 136, ctx.r6.u8);
	// stb r10,141(r11)
	PPC_STORE_U8(ctx.r11.u32 + 141, ctx.r10.u8);
	// stb r10,150(r11)
	PPC_STORE_U8(ctx.r11.u32 + 150, ctx.r10.u8);
	// stb r10,152(r11)
	PPC_STORE_U8(ctx.r11.u32 + 152, ctx.r10.u8);
	// stb r10,153(r11)
	PPC_STORE_U8(ctx.r11.u32 + 153, ctx.r10.u8);
	// stb r10,154(r11)
	PPC_STORE_U8(ctx.r11.u32 + 154, ctx.r10.u8);
	// stb r10,155(r11)
	PPC_STORE_U8(ctx.r11.u32 + 155, ctx.r10.u8);
	// stw r7,164(r11)
	PPC_STORE_U32(ctx.r11.u32 + 164, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,160(r11)
	PPC_STORE_U32(ctx.r11.u32 + 160, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,175(r11)
	PPC_STORE_U8(ctx.r11.u32 + 175, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,174(r11)
	PPC_STORE_U8(ctx.r11.u32 + 174, ctx.r8.u8);
	// stw r4,156(r11)
	PPC_STORE_U32(ctx.r11.u32 + 156, ctx.r4.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,172(r11)
	PPC_STORE_U8(ctx.r11.u32 + 172, ctx.r10.u8);
	// stb r10,173(r11)
	PPC_STORE_U8(ctx.r11.u32 + 173, ctx.r10.u8);
	// stb r10,176(r11)
	PPC_STORE_U8(ctx.r11.u32 + 176, ctx.r10.u8);
	// stb r10,177(r11)
	PPC_STORE_U8(ctx.r11.u32 + 177, ctx.r10.u8);
	// stb r10,178(r11)
	PPC_STORE_U8(ctx.r11.u32 + 178, ctx.r10.u8);
	// stb r10,179(r11)
	PPC_STORE_U8(ctx.r11.u32 + 179, ctx.r10.u8);
	// stb r10,180(r11)
	PPC_STORE_U8(ctx.r11.u32 + 180, ctx.r10.u8);
	// stw r6,168(r11)
	PPC_STORE_U32(ctx.r11.u32 + 168, ctx.r6.u32);
	// stb r10,181(r11)
	PPC_STORE_U8(ctx.r11.u32 + 181, ctx.r10.u8);
	// stb r7,183(r11)
	PPC_STORE_U8(ctx.r11.u32 + 183, ctx.r7.u8);
	// stb r10,190(r11)
	PPC_STORE_U8(ctx.r11.u32 + 190, ctx.r10.u8);
	// stb r9,185(r11)
	PPC_STORE_U8(ctx.r11.u32 + 185, ctx.r9.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,187(r11)
	PPC_STORE_U8(ctx.r11.u32 + 187, ctx.r7.u8);
	// stb r5,189(r11)
	PPC_STORE_U8(ctx.r11.u32 + 189, ctx.r5.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r8,186(r11)
	PPC_STORE_U8(ctx.r11.u32 + 186, ctx.r8.u8);
	// li r8,5
	ctx.r8.s64 = 5;
	// stb r10,182(r11)
	PPC_STORE_U8(ctx.r11.u32 + 182, ctx.r10.u8);
	// addi r7,r7,-30884
	ctx.r7.s64 = ctx.r7.s64 + -30884;
	// stb r6,184(r11)
	PPC_STORE_U8(ctx.r11.u32 + 184, ctx.r6.u8);
	// addi r9,r11,193
	ctx.r9.s64 = ctx.r11.s64 + 193;
	// stb r10,191(r11)
	PPC_STORE_U8(ctx.r11.u32 + 191, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r6,188(r11)
	PPC_STORE_U8(ctx.r11.u32 + 188, ctx.r6.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,192(r11)
	PPC_STORE_U8(ctx.r11.u32 + 192, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,193(r11)
	PPC_STORE_U8(ctx.r11.u32 + 193, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,194(r11)
	PPC_STORE_U8(ctx.r11.u32 + 194, ctx.r10.u8);
	// mr r5,r10
	ctx.r5.u64 = ctx.r10.u64;
	// stb r10,195(r11)
	PPC_STORE_U8(ctx.r11.u32 + 195, ctx.r10.u8);
	// stw r8,200(r11)
	PPC_STORE_U32(ctx.r11.u32 + 200, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,204(r11)
	PPC_STORE_U32(ctx.r11.u32 + 204, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,214(r11)
	PPC_STORE_U8(ctx.r11.u32 + 214, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,215(r11)
	PPC_STORE_U8(ctx.r11.u32 + 215, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r9,225(r11)
	PPC_STORE_U8(ctx.r11.u32 + 225, ctx.r9.u8);
	// stb r8,226(r11)
	PPC_STORE_U8(ctx.r11.u32 + 226, ctx.r8.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,229(r11)
	PPC_STORE_U8(ctx.r11.u32 + 229, ctx.r9.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,223(r11)
	PPC_STORE_U8(ctx.r11.u32 + 223, ctx.r7.u8);
	// stb r7,227(r11)
	PPC_STORE_U8(ctx.r11.u32 + 227, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,196(r11)
	PPC_STORE_U32(ctx.r11.u32 + 196, ctx.r4.u32);
	// addi r7,r8,-30896
	ctx.r7.s64 = ctx.r8.s64 + -30896;
	// stb r10,212(r11)
	PPC_STORE_U8(ctx.r11.u32 + 212, ctx.r10.u8);
	// li r8,6
	ctx.r8.s64 = 6;
	// stb r10,213(r11)
	PPC_STORE_U8(ctx.r11.u32 + 213, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,216(r11)
	PPC_STORE_U8(ctx.r11.u32 + 216, ctx.r10.u8);
	// addi r9,r11,233
	ctx.r9.s64 = ctx.r11.s64 + 233;
	// stw r6,208(r11)
	PPC_STORE_U32(ctx.r11.u32 + 208, ctx.r6.u32);
	// addi r9,r11,273
	ctx.r9.s64 = ctx.r11.s64 + 273;
	// stb r10,217(r11)
	PPC_STORE_U8(ctx.r11.u32 + 217, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,218(r11)
	PPC_STORE_U8(ctx.r11.u32 + 218, ctx.r10.u8);
	// stb r10,219(r11)
	PPC_STORE_U8(ctx.r11.u32 + 219, ctx.r10.u8);
	// stb r10,220(r11)
	PPC_STORE_U8(ctx.r11.u32 + 220, ctx.r10.u8);
	// stb r10,221(r11)
	PPC_STORE_U8(ctx.r11.u32 + 221, ctx.r10.u8);
	// stb r10,222(r11)
	PPC_STORE_U8(ctx.r11.u32 + 222, ctx.r10.u8);
	// stb r6,224(r11)
	PPC_STORE_U8(ctx.r11.u32 + 224, ctx.r6.u8);
	// stb r10,230(r11)
	PPC_STORE_U8(ctx.r11.u32 + 230, ctx.r10.u8);
	// stb r6,228(r11)
	PPC_STORE_U8(ctx.r11.u32 + 228, ctx.r6.u8);
	// stb r10,231(r11)
	PPC_STORE_U8(ctx.r11.u32 + 231, ctx.r10.u8);
	// stb r10,232(r11)
	PPC_STORE_U8(ctx.r11.u32 + 232, ctx.r10.u8);
	// stb r10,233(r11)
	PPC_STORE_U8(ctx.r11.u32 + 233, ctx.r10.u8);
	// stb r10,234(r11)
	PPC_STORE_U8(ctx.r11.u32 + 234, ctx.r10.u8);
	// stb r10,235(r11)
	PPC_STORE_U8(ctx.r11.u32 + 235, ctx.r10.u8);
	// stw r8,240(r11)
	PPC_STORE_U32(ctx.r11.u32 + 240, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,244(r11)
	PPC_STORE_U32(ctx.r11.u32 + 244, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,254(r11)
	PPC_STORE_U8(ctx.r11.u32 + 254, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,236(r11)
	PPC_STORE_U32(ctx.r11.u32 + 236, ctx.r4.u32);
	// stb r10,252(r11)
	PPC_STORE_U8(ctx.r11.u32 + 252, ctx.r10.u8);
	// stb r10,253(r11)
	PPC_STORE_U8(ctx.r11.u32 + 253, ctx.r10.u8);
	// stw r6,248(r11)
	PPC_STORE_U32(ctx.r11.u32 + 248, ctx.r6.u32);
	// stb r10,256(r11)
	PPC_STORE_U8(ctx.r11.u32 + 256, ctx.r10.u8);
	// stb r10,257(r11)
	PPC_STORE_U8(ctx.r11.u32 + 257, ctx.r10.u8);
	// stb r10,258(r11)
	PPC_STORE_U8(ctx.r11.u32 + 258, ctx.r10.u8);
	// stb r10,259(r11)
	PPC_STORE_U8(ctx.r11.u32 + 259, ctx.r10.u8);
	// stb r7,255(r11)
	PPC_STORE_U8(ctx.r11.u32 + 255, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,265(r11)
	PPC_STORE_U8(ctx.r11.u32 + 265, ctx.r7.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,268(r11)
	PPC_STORE_U8(ctx.r11.u32 + 268, ctx.r7.u8);
	// stb r9,263(r11)
	PPC_STORE_U8(ctx.r11.u32 + 263, ctx.r9.u8);
	// lis r7,-32256
	ctx.r7.s64 = -2113929216;
	// stb r9,266(r11)
	PPC_STORE_U8(ctx.r11.u32 + 266, ctx.r9.u8);
	// li r5,1
	ctx.r5.s64 = 1;
	// stb r9,269(r11)
	PPC_STORE_U8(ctx.r11.u32 + 269, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,264(r11)
	PPC_STORE_U8(ctx.r11.u32 + 264, ctx.r8.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,267(r11)
	PPC_STORE_U8(ctx.r11.u32 + 267, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,260(r11)
	PPC_STORE_U8(ctx.r11.u32 + 260, ctx.r10.u8);
	// li r8,7
	ctx.r8.s64 = 7;
	// stb r10,261(r11)
	PPC_STORE_U8(ctx.r11.u32 + 261, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,262(r11)
	PPC_STORE_U8(ctx.r11.u32 + 262, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,270(r11)
	PPC_STORE_U8(ctx.r11.u32 + 270, ctx.r10.u8);
	// addi r7,r7,17876
	ctx.r7.s64 = ctx.r7.s64 + 17876;
	// stb r10,271(r11)
	PPC_STORE_U8(ctx.r11.u32 + 271, ctx.r10.u8);
	// stb r10,272(r11)
	PPC_STORE_U8(ctx.r11.u32 + 272, ctx.r10.u8);
	// stb r10,273(r11)
	PPC_STORE_U8(ctx.r11.u32 + 273, ctx.r10.u8);
	// stb r10,274(r11)
	PPC_STORE_U8(ctx.r11.u32 + 274, ctx.r10.u8);
	// stb r10,275(r11)
	PPC_STORE_U8(ctx.r11.u32 + 275, ctx.r10.u8);
	// stw r8,280(r11)
	PPC_STORE_U32(ctx.r11.u32 + 280, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,297(r11)
	PPC_STORE_U8(ctx.r11.u32 + 297, ctx.r9.u8);
	// addi r9,r11,313
	ctx.r9.s64 = ctx.r11.s64 + 313;
	// stw r7,284(r11)
	PPC_STORE_U32(ctx.r11.u32 + 284, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,294(r11)
	PPC_STORE_U8(ctx.r11.u32 + 294, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,298(r11)
	PPC_STORE_U8(ctx.r11.u32 + 298, ctx.r8.u8);
	// stb r8,302(r11)
	PPC_STORE_U8(ctx.r11.u32 + 302, ctx.r8.u8);
	// stb r8,304(r11)
	PPC_STORE_U8(ctx.r11.u32 + 304, ctx.r8.u8);
	// stb r8,307(r11)
	PPC_STORE_U8(ctx.r11.u32 + 307, ctx.r8.u8);
	// stb r8,310(r11)
	PPC_STORE_U8(ctx.r11.u32 + 310, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,303(r11)
	PPC_STORE_U8(ctx.r11.u32 + 303, ctx.r9.u8);
	// stb r9,305(r11)
	PPC_STORE_U8(ctx.r11.u32 + 305, ctx.r9.u8);
	// stb r9,308(r11)
	PPC_STORE_U8(ctx.r11.u32 + 308, ctx.r9.u8);
	// stb r9,311(r11)
	PPC_STORE_U8(ctx.r11.u32 + 311, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,295(r11)
	PPC_STORE_U8(ctx.r11.u32 + 295, ctx.r7.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,299(r11)
	PPC_STORE_U8(ctx.r11.u32 + 299, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,306(r11)
	PPC_STORE_U8(ctx.r11.u32 + 306, ctx.r7.u8);
	// stb r7,309(r11)
	PPC_STORE_U8(ctx.r11.u32 + 309, ctx.r7.u8);
	// stb r7,312(r11)
	PPC_STORE_U8(ctx.r11.u32 + 312, ctx.r7.u8);
	// addi r7,r8,-30908
	ctx.r7.s64 = ctx.r8.s64 + -30908;
	// stw r4,276(r11)
	PPC_STORE_U32(ctx.r11.u32 + 276, ctx.r4.u32);
	// li r8,8
	ctx.r8.s64 = 8;
	// stb r10,293(r11)
	PPC_STORE_U8(ctx.r11.u32 + 293, ctx.r10.u8);
	// stw r6,288(r11)
	PPC_STORE_U32(ctx.r11.u32 + 288, ctx.r6.u32);
	// stb r6,296(r11)
	PPC_STORE_U8(ctx.r11.u32 + 296, ctx.r6.u8);
	// stb r10,292(r11)
	PPC_STORE_U8(ctx.r11.u32 + 292, ctx.r10.u8);
	// stb r6,300(r11)
	PPC_STORE_U8(ctx.r11.u32 + 300, ctx.r6.u8);
	// stb r5,301(r11)
	PPC_STORE_U8(ctx.r11.u32 + 301, ctx.r5.u8);
	// stb r10,313(r11)
	PPC_STORE_U8(ctx.r11.u32 + 313, ctx.r10.u8);
	// stb r10,314(r11)
	PPC_STORE_U8(ctx.r11.u32 + 314, ctx.r10.u8);
	// stb r10,315(r11)
	PPC_STORE_U8(ctx.r11.u32 + 315, ctx.r10.u8);
	// stw r8,320(r11)
	PPC_STORE_U32(ctx.r11.u32 + 320, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,324(r11)
	PPC_STORE_U32(ctx.r11.u32 + 324, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r4,316(r11)
	PPC_STORE_U32(ctx.r11.u32 + 316, ctx.r4.u32);
	// stb r10,333(r11)
	PPC_STORE_U8(ctx.r11.u32 + 333, ctx.r10.u8);
	// stb r8,334(r11)
	PPC_STORE_U8(ctx.r11.u32 + 334, ctx.r8.u8);
	// stb r10,332(r11)
	PPC_STORE_U8(ctx.r11.u32 + 332, ctx.r10.u8);
	// stb r9,338(r11)
	PPC_STORE_U8(ctx.r11.u32 + 338, ctx.r9.u8);
	// stb r8,339(r11)
	PPC_STORE_U8(ctx.r11.u32 + 339, ctx.r8.u8);
	// stb r7,335(r11)
	PPC_STORE_U8(ctx.r11.u32 + 335, ctx.r7.u8);
	// stw r6,328(r11)
	PPC_STORE_U32(ctx.r11.u32 + 328, ctx.r6.u32);
	// stb r10,337(r11)
	PPC_STORE_U8(ctx.r11.u32 + 337, ctx.r10.u8);
	// stb r9,342(r11)
	PPC_STORE_U8(ctx.r11.u32 + 342, ctx.r9.u8);
	// stb r8,343(r11)
	PPC_STORE_U8(ctx.r11.u32 + 343, ctx.r8.u8);
	// mr r5,r10
	ctx.r5.u64 = ctx.r10.u64;
	// stb r8,347(r11)
	PPC_STORE_U8(ctx.r11.u32 + 347, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// stb r9,346(r11)
	PPC_STORE_U8(ctx.r11.u32 + 346, ctx.r9.u8);
	// stb r9,351(r11)
	PPC_STORE_U8(ctx.r11.u32 + 351, ctx.r9.u8);
	// addi r9,r11,353
	ctx.r9.s64 = ctx.r11.s64 + 353;
	// stb r7,340(r11)
	PPC_STORE_U8(ctx.r11.u32 + 340, ctx.r7.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,344(r11)
	PPC_STORE_U8(ctx.r11.u32 + 344, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,348(r11)
	PPC_STORE_U8(ctx.r11.u32 + 348, ctx.r7.u8);
	// addi r7,r8,13148
	ctx.r7.s64 = ctx.r8.s64 + 13148;
	// stb r6,336(r11)
	PPC_STORE_U8(ctx.r11.u32 + 336, ctx.r6.u8);
	// li r8,9
	ctx.r8.s64 = 9;
	// stb r10,341(r11)
	PPC_STORE_U8(ctx.r11.u32 + 341, ctx.r10.u8);
	// stb r6,345(r11)
	PPC_STORE_U8(ctx.r11.u32 + 345, ctx.r6.u8);
	// stb r10,352(r11)
	PPC_STORE_U8(ctx.r11.u32 + 352, ctx.r10.u8);
	// stb r10,350(r11)
	PPC_STORE_U8(ctx.r11.u32 + 350, ctx.r10.u8);
	// stb r6,349(r11)
	PPC_STORE_U8(ctx.r11.u32 + 349, ctx.r6.u8);
	// stb r10,353(r11)
	PPC_STORE_U8(ctx.r11.u32 + 353, ctx.r10.u8);
	// stb r10,354(r11)
	PPC_STORE_U8(ctx.r11.u32 + 354, ctx.r10.u8);
	// stb r10,355(r11)
	PPC_STORE_U8(ctx.r11.u32 + 355, ctx.r10.u8);
	// stw r8,360(r11)
	PPC_STORE_U32(ctx.r11.u32 + 360, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r9,368(r11)
	PPC_STORE_U32(ctx.r11.u32 + 368, ctx.r9.u32);
	// stb r8,373(r11)
	PPC_STORE_U8(ctx.r11.u32 + 373, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,374(r11)
	PPC_STORE_U8(ctx.r11.u32 + 374, ctx.r9.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,364(r11)
	PPC_STORE_U32(ctx.r11.u32 + 364, ctx.r7.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,379(r11)
	PPC_STORE_U8(ctx.r11.u32 + 379, ctx.r8.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,382(r11)
	PPC_STORE_U8(ctx.r11.u32 + 382, ctx.r8.u8);
	// stb r8,385(r11)
	PPC_STORE_U8(ctx.r11.u32 + 385, ctx.r8.u8);
	// stb r8,388(r11)
	PPC_STORE_U8(ctx.r11.u32 + 388, ctx.r8.u8);
	// stb r8,391(r11)
	PPC_STORE_U8(ctx.r11.u32 + 391, ctx.r8.u8);
	// lis r8,-32253
	ctx.r8.s64 = -2113732608;
	// stb r9,380(r11)
	PPC_STORE_U8(ctx.r11.u32 + 380, ctx.r9.u8);
	// stb r9,383(r11)
	PPC_STORE_U8(ctx.r11.u32 + 383, ctx.r9.u8);
	// stb r9,386(r11)
	PPC_STORE_U8(ctx.r11.u32 + 386, ctx.r9.u8);
	// stb r9,389(r11)
	PPC_STORE_U8(ctx.r11.u32 + 389, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,378(r11)
	PPC_STORE_U8(ctx.r11.u32 + 378, ctx.r7.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,384(r11)
	PPC_STORE_U8(ctx.r11.u32 + 384, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,387(r11)
	PPC_STORE_U8(ctx.r11.u32 + 387, ctx.r7.u8);
	// addi r7,r8,16268
	ctx.r7.s64 = ctx.r8.s64 + 16268;
	// stw r4,356(r11)
	PPC_STORE_U32(ctx.r11.u32 + 356, ctx.r4.u32);
	// li r8,10
	ctx.r8.s64 = 10;
	// stb r10,372(r11)
	PPC_STORE_U8(ctx.r11.u32 + 372, ctx.r10.u8);
	// stb r10,375(r11)
	PPC_STORE_U8(ctx.r11.u32 + 375, ctx.r10.u8);
	// stb r10,376(r11)
	PPC_STORE_U8(ctx.r11.u32 + 376, ctx.r10.u8);
	// stb r10,377(r11)
	PPC_STORE_U8(ctx.r11.u32 + 377, ctx.r10.u8);
	// stb r10,381(r11)
	PPC_STORE_U8(ctx.r11.u32 + 381, ctx.r10.u8);
	// stb r10,390(r11)
	PPC_STORE_U8(ctx.r11.u32 + 390, ctx.r10.u8);
	// stb r10,392(r11)
	PPC_STORE_U8(ctx.r11.u32 + 392, ctx.r10.u8);
	// stb r10,393(r11)
	PPC_STORE_U8(ctx.r11.u32 + 393, ctx.r10.u8);
	// stb r10,394(r11)
	PPC_STORE_U8(ctx.r11.u32 + 394, ctx.r10.u8);
	// stb r10,395(r11)
	PPC_STORE_U8(ctx.r11.u32 + 395, ctx.r10.u8);
	// stw r7,404(r11)
	PPC_STORE_U32(ctx.r11.u32 + 404, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r9,408(r11)
	PPC_STORE_U32(ctx.r11.u32 + 408, ctx.r9.u32);
	// addi r9,r11,393
	ctx.r9.s64 = ctx.r11.s64 + 393;
	// stw r8,400(r11)
	PPC_STORE_U32(ctx.r11.u32 + 400, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// addi r9,r11,433
	ctx.r9.s64 = ctx.r11.s64 + 433;
	// stw r4,396(r11)
	PPC_STORE_U32(ctx.r11.u32 + 396, ctx.r4.u32);
	// stb r10,412(r11)
	PPC_STORE_U8(ctx.r11.u32 + 412, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,413(r11)
	PPC_STORE_U8(ctx.r11.u32 + 413, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r6,415(r11)
	PPC_STORE_U8(ctx.r11.u32 + 415, ctx.r6.u8);
	// stb r10,416(r11)
	PPC_STORE_U8(ctx.r11.u32 + 416, ctx.r10.u8);
	// stb r7,414(r11)
	PPC_STORE_U8(ctx.r11.u32 + 414, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,418(r11)
	PPC_STORE_U8(ctx.r11.u32 + 418, ctx.r8.u8);
	// stb r8,421(r11)
	PPC_STORE_U8(ctx.r11.u32 + 421, ctx.r8.u8);
	// stb r8,424(r11)
	PPC_STORE_U8(ctx.r11.u32 + 424, ctx.r8.u8);
	// stb r8,427(r11)
	PPC_STORE_U8(ctx.r11.u32 + 427, ctx.r8.u8);
	// stb r8,430(r11)
	PPC_STORE_U8(ctx.r11.u32 + 430, ctx.r8.u8);
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// stb r9,420(r11)
	PPC_STORE_U8(ctx.r11.u32 + 420, ctx.r9.u8);
	// stb r9,423(r11)
	PPC_STORE_U8(ctx.r11.u32 + 423, ctx.r9.u8);
	// stb r9,426(r11)
	PPC_STORE_U8(ctx.r11.u32 + 426, ctx.r9.u8);
	// stb r9,429(r11)
	PPC_STORE_U8(ctx.r11.u32 + 429, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,419(r11)
	PPC_STORE_U8(ctx.r11.u32 + 419, ctx.r7.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,422(r11)
	PPC_STORE_U8(ctx.r11.u32 + 422, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,425(r11)
	PPC_STORE_U8(ctx.r11.u32 + 425, ctx.r7.u8);
	// stb r7,428(r11)
	PPC_STORE_U8(ctx.r11.u32 + 428, ctx.r7.u8);
	// stb r7,431(r11)
	PPC_STORE_U8(ctx.r11.u32 + 431, ctx.r7.u8);
	// addi r7,r8,13124
	ctx.r7.s64 = ctx.r8.s64 + 13124;
	// stb r10,417(r11)
	PPC_STORE_U8(ctx.r11.u32 + 417, ctx.r10.u8);
	// li r8,11
	ctx.r8.s64 = 11;
	// stb r10,432(r11)
	PPC_STORE_U8(ctx.r11.u32 + 432, ctx.r10.u8);
	// stb r10,433(r11)
	PPC_STORE_U8(ctx.r11.u32 + 433, ctx.r10.u8);
	// stb r10,434(r11)
	PPC_STORE_U8(ctx.r11.u32 + 434, ctx.r10.u8);
	// stb r10,435(r11)
	PPC_STORE_U8(ctx.r11.u32 + 435, ctx.r10.u8);
	// stw r7,444(r11)
	PPC_STORE_U32(ctx.r11.u32 + 444, ctx.r7.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r8,440(r11)
	PPC_STORE_U32(ctx.r11.u32 + 440, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,462(r11)
	PPC_STORE_U8(ctx.r11.u32 + 462, ctx.r9.u8);
	// stb r9,466(r11)
	PPC_STORE_U8(ctx.r11.u32 + 466, ctx.r9.u8);
	// stb r9,469(r11)
	PPC_STORE_U8(ctx.r11.u32 + 469, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,454(r11)
	PPC_STORE_U8(ctx.r11.u32 + 454, ctx.r8.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,458(r11)
	PPC_STORE_U8(ctx.r11.u32 + 458, ctx.r8.u8);
	// li r9,3
	ctx.r9.s64 = 3;
	// stb r8,463(r11)
	PPC_STORE_U8(ctx.r11.u32 + 463, ctx.r8.u8);
	// stb r8,467(r11)
	PPC_STORE_U8(ctx.r11.u32 + 467, ctx.r8.u8);
	// stb r8,471(r11)
	PPC_STORE_U8(ctx.r11.u32 + 471, ctx.r8.u8);
	// lis r8,-32249
	ctx.r8.s64 = -2113470464;
	// stb r7,459(r11)
	PPC_STORE_U8(ctx.r11.u32 + 459, ctx.r7.u8);
	// stb r7,464(r11)
	PPC_STORE_U8(ctx.r11.u32 + 464, ctx.r7.u8);
	// stb r7,468(r11)
	PPC_STORE_U8(ctx.r11.u32 + 468, ctx.r7.u8);
	// addi r7,r8,14584
	ctx.r7.s64 = ctx.r8.s64 + 14584;
	// stw r4,436(r11)
	PPC_STORE_U32(ctx.r11.u32 + 436, ctx.r4.u32);
	// li r8,12
	ctx.r8.s64 = 12;
	// stb r10,452(r11)
	PPC_STORE_U8(ctx.r11.u32 + 452, ctx.r10.u8);
	// stb r10,453(r11)
	PPC_STORE_U8(ctx.r11.u32 + 453, ctx.r10.u8);
	// stb r10,455(r11)
	PPC_STORE_U8(ctx.r11.u32 + 455, ctx.r10.u8);
	// stb r10,457(r11)
	PPC_STORE_U8(ctx.r11.u32 + 457, ctx.r10.u8);
	// stb r10,456(r11)
	PPC_STORE_U8(ctx.r11.u32 + 456, ctx.r10.u8);
	// stw r6,448(r11)
	PPC_STORE_U32(ctx.r11.u32 + 448, ctx.r6.u32);
	// stb r10,461(r11)
	PPC_STORE_U8(ctx.r11.u32 + 461, ctx.r10.u8);
	// stb r6,460(r11)
	PPC_STORE_U8(ctx.r11.u32 + 460, ctx.r6.u8);
	// stb r10,472(r11)
	PPC_STORE_U8(ctx.r11.u32 + 472, ctx.r10.u8);
	// stb r6,465(r11)
	PPC_STORE_U8(ctx.r11.u32 + 465, ctx.r6.u8);
	// stb r10,470(r11)
	PPC_STORE_U8(ctx.r11.u32 + 470, ctx.r10.u8);
	// stb r10,473(r11)
	PPC_STORE_U8(ctx.r11.u32 + 473, ctx.r10.u8);
	// stb r10,474(r11)
	PPC_STORE_U8(ctx.r11.u32 + 474, ctx.r10.u8);
	// stb r10,475(r11)
	PPC_STORE_U8(ctx.r11.u32 + 475, ctx.r10.u8);
	// stw r9,488(r11)
	PPC_STORE_U32(ctx.r11.u32 + 488, ctx.r9.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r7,484(r11)
	PPC_STORE_U32(ctx.r11.u32 + 484, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,494(r11)
	PPC_STORE_U8(ctx.r11.u32 + 494, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,480(r11)
	PPC_STORE_U32(ctx.r11.u32 + 480, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,476(r11)
	PPC_STORE_U32(ctx.r11.u32 + 476, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,492(r11)
	PPC_STORE_U8(ctx.r11.u32 + 492, ctx.r10.u8);
	// stb r10,493(r11)
	PPC_STORE_U8(ctx.r11.u32 + 493, ctx.r10.u8);
	// stb r10,495(r11)
	PPC_STORE_U8(ctx.r11.u32 + 495, ctx.r10.u8);
	// stb r7,498(r11)
	PPC_STORE_U8(ctx.r11.u32 + 498, ctx.r7.u8);
	// stb r10,497(r11)
	PPC_STORE_U8(ctx.r11.u32 + 497, ctx.r10.u8);
	// stb r10,496(r11)
	PPC_STORE_U8(ctx.r11.u32 + 496, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,500(r11)
	PPC_STORE_U8(ctx.r11.u32 + 500, ctx.r9.u8);
	// stb r9,503(r11)
	PPC_STORE_U8(ctx.r11.u32 + 503, ctx.r9.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r8,499(r11)
	PPC_STORE_U8(ctx.r11.u32 + 499, ctx.r8.u8);
	// stb r8,502(r11)
	PPC_STORE_U8(ctx.r11.u32 + 502, ctx.r8.u8);
	// stb r8,505(r11)
	PPC_STORE_U8(ctx.r11.u32 + 505, ctx.r8.u8);
	// stb r8,508(r11)
	PPC_STORE_U8(ctx.r11.u32 + 508, ctx.r8.u8);
	// stb r8,511(r11)
	PPC_STORE_U8(ctx.r11.u32 + 511, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,506(r11)
	PPC_STORE_U8(ctx.r11.u32 + 506, ctx.r9.u8);
	// stb r9,509(r11)
	PPC_STORE_U8(ctx.r11.u32 + 509, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,504(r11)
	PPC_STORE_U8(ctx.r11.u32 + 504, ctx.r7.u8);
	// addi r9,r11,473
	ctx.r9.s64 = ctx.r11.s64 + 473;
	// stb r7,507(r11)
	PPC_STORE_U8(ctx.r11.u32 + 507, ctx.r7.u8);
	// addi r7,r8,-30920
	ctx.r7.s64 = ctx.r8.s64 + -30920;
	// stb r10,501(r11)
	PPC_STORE_U8(ctx.r11.u32 + 501, ctx.r10.u8);
	// addi r9,r11,513
	ctx.r9.s64 = ctx.r11.s64 + 513;
	// stb r10,510(r11)
	PPC_STORE_U8(ctx.r11.u32 + 510, ctx.r10.u8);
	// li r8,13
	ctx.r8.s64 = 13;
	// stb r10,512(r11)
	PPC_STORE_U8(ctx.r11.u32 + 512, ctx.r10.u8);
	// addi r9,r11,553
	ctx.r9.s64 = ctx.r11.s64 + 553;
	// stb r10,513(r11)
	PPC_STORE_U8(ctx.r11.u32 + 513, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,514(r11)
	PPC_STORE_U8(ctx.r11.u32 + 514, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,515(r11)
	PPC_STORE_U8(ctx.r11.u32 + 515, ctx.r10.u8);
	// stw r8,520(r11)
	PPC_STORE_U32(ctx.r11.u32 + 520, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r9,528(r11)
	PPC_STORE_U32(ctx.r11.u32 + 528, ctx.r9.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,534(r11)
	PPC_STORE_U8(ctx.r11.u32 + 534, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,524(r11)
	PPC_STORE_U32(ctx.r11.u32 + 524, ctx.r7.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,539(r11)
	PPC_STORE_U8(ctx.r11.u32 + 539, ctx.r8.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,542(r11)
	PPC_STORE_U8(ctx.r11.u32 + 542, ctx.r8.u8);
	// stb r8,545(r11)
	PPC_STORE_U8(ctx.r11.u32 + 545, ctx.r8.u8);
	// stb r8,548(r11)
	PPC_STORE_U8(ctx.r11.u32 + 548, ctx.r8.u8);
	// stb r8,551(r11)
	PPC_STORE_U8(ctx.r11.u32 + 551, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,540(r11)
	PPC_STORE_U8(ctx.r11.u32 + 540, ctx.r9.u8);
	// stb r9,543(r11)
	PPC_STORE_U8(ctx.r11.u32 + 543, ctx.r9.u8);
	// stb r9,546(r11)
	PPC_STORE_U8(ctx.r11.u32 + 546, ctx.r9.u8);
	// stb r9,549(r11)
	PPC_STORE_U8(ctx.r11.u32 + 549, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,538(r11)
	PPC_STORE_U8(ctx.r11.u32 + 538, ctx.r7.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,544(r11)
	PPC_STORE_U8(ctx.r11.u32 + 544, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,547(r11)
	PPC_STORE_U8(ctx.r11.u32 + 547, ctx.r7.u8);
	// addi r7,r8,-30932
	ctx.r7.s64 = ctx.r8.s64 + -30932;
	// stw r4,516(r11)
	PPC_STORE_U32(ctx.r11.u32 + 516, ctx.r4.u32);
	// li r8,14
	ctx.r8.s64 = 14;
	// stb r10,532(r11)
	PPC_STORE_U8(ctx.r11.u32 + 532, ctx.r10.u8);
	// stb r10,533(r11)
	PPC_STORE_U8(ctx.r11.u32 + 533, ctx.r10.u8);
	// stb r10,535(r11)
	PPC_STORE_U8(ctx.r11.u32 + 535, ctx.r10.u8);
	// stb r10,536(r11)
	PPC_STORE_U8(ctx.r11.u32 + 536, ctx.r10.u8);
	// stb r10,537(r11)
	PPC_STORE_U8(ctx.r11.u32 + 537, ctx.r10.u8);
	// stb r10,541(r11)
	PPC_STORE_U8(ctx.r11.u32 + 541, ctx.r10.u8);
	// stb r10,550(r11)
	PPC_STORE_U8(ctx.r11.u32 + 550, ctx.r10.u8);
	// stb r10,552(r11)
	PPC_STORE_U8(ctx.r11.u32 + 552, ctx.r10.u8);
	// stb r10,553(r11)
	PPC_STORE_U8(ctx.r11.u32 + 553, ctx.r10.u8);
	// stb r10,554(r11)
	PPC_STORE_U8(ctx.r11.u32 + 554, ctx.r10.u8);
	// stb r10,555(r11)
	PPC_STORE_U8(ctx.r11.u32 + 555, ctx.r10.u8);
	// stw r8,560(r11)
	PPC_STORE_U32(ctx.r11.u32 + 560, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r9,568(r11)
	PPC_STORE_U32(ctx.r11.u32 + 568, ctx.r9.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,574(r11)
	PPC_STORE_U8(ctx.r11.u32 + 574, ctx.r9.u8);
	// addi r9,r11,593
	ctx.r9.s64 = ctx.r11.s64 + 593;
	// stw r4,556(r11)
	PPC_STORE_U32(ctx.r11.u32 + 556, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,572(r11)
	PPC_STORE_U8(ctx.r11.u32 + 572, ctx.r10.u8);
	// stb r10,573(r11)
	PPC_STORE_U8(ctx.r11.u32 + 573, ctx.r10.u8);
	// stb r10,576(r11)
	PPC_STORE_U8(ctx.r11.u32 + 576, ctx.r10.u8);
	// stw r7,564(r11)
	PPC_STORE_U32(ctx.r11.u32 + 564, ctx.r7.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r9,579(r11)
	PPC_STORE_U8(ctx.r11.u32 + 579, ctx.r9.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,582(r11)
	PPC_STORE_U8(ctx.r11.u32 + 582, ctx.r9.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r9,585(r11)
	PPC_STORE_U8(ctx.r11.u32 + 585, ctx.r9.u8);
	// stb r7,584(r11)
	PPC_STORE_U8(ctx.r11.u32 + 584, ctx.r7.u8);
	// stb r7,587(r11)
	PPC_STORE_U8(ctx.r11.u32 + 587, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,588(r11)
	PPC_STORE_U8(ctx.r11.u32 + 588, ctx.r9.u8);
	// stb r9,591(r11)
	PPC_STORE_U8(ctx.r11.u32 + 591, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,580(r11)
	PPC_STORE_U8(ctx.r11.u32 + 580, ctx.r8.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,583(r11)
	PPC_STORE_U8(ctx.r11.u32 + 583, ctx.r8.u8);
	// addi r7,r7,-30948
	ctx.r7.s64 = ctx.r7.s64 + -30948;
	// stb r8,586(r11)
	PPC_STORE_U8(ctx.r11.u32 + 586, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,589(r11)
	PPC_STORE_U8(ctx.r11.u32 + 589, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,577(r11)
	PPC_STORE_U8(ctx.r11.u32 + 577, ctx.r10.u8);
	// li r8,15
	ctx.r8.s64 = 15;
	// stb r10,575(r11)
	PPC_STORE_U8(ctx.r11.u32 + 575, ctx.r10.u8);
	// stb r6,578(r11)
	PPC_STORE_U8(ctx.r11.u32 + 578, ctx.r6.u8);
	// stb r10,581(r11)
	PPC_STORE_U8(ctx.r11.u32 + 581, ctx.r10.u8);
	// stb r10,590(r11)
	PPC_STORE_U8(ctx.r11.u32 + 590, ctx.r10.u8);
	// stb r10,592(r11)
	PPC_STORE_U8(ctx.r11.u32 + 592, ctx.r10.u8);
	// stb r10,593(r11)
	PPC_STORE_U8(ctx.r11.u32 + 593, ctx.r10.u8);
	// stb r10,594(r11)
	PPC_STORE_U8(ctx.r11.u32 + 594, ctx.r10.u8);
	// stb r10,595(r11)
	PPC_STORE_U8(ctx.r11.u32 + 595, ctx.r10.u8);
	// stw r8,600(r11)
	PPC_STORE_U32(ctx.r11.u32 + 600, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,604(r11)
	PPC_STORE_U32(ctx.r11.u32 + 604, ctx.r7.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r9,622(r11)
	PPC_STORE_U8(ctx.r11.u32 + 622, ctx.r9.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,626(r11)
	PPC_STORE_U8(ctx.r11.u32 + 626, ctx.r9.u8);
	// addi r9,r11,633
	ctx.r9.s64 = ctx.r11.s64 + 633;
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,614(r11)
	PPC_STORE_U8(ctx.r11.u32 + 614, ctx.r8.u8);
	// stb r8,618(r11)
	PPC_STORE_U8(ctx.r11.u32 + 618, ctx.r8.u8);
	// stb r8,623(r11)
	PPC_STORE_U8(ctx.r11.u32 + 623, ctx.r8.u8);
	// stb r8,627(r11)
	PPC_STORE_U8(ctx.r11.u32 + 627, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,619(r11)
	PPC_STORE_U8(ctx.r11.u32 + 619, ctx.r7.u8);
	// stb r7,624(r11)
	PPC_STORE_U8(ctx.r11.u32 + 624, ctx.r7.u8);
	// stb r7,628(r11)
	PPC_STORE_U8(ctx.r11.u32 + 628, ctx.r7.u8);
	// addi r7,r8,-30960
	ctx.r7.s64 = ctx.r8.s64 + -30960;
	// stb r9,631(r11)
	PPC_STORE_U8(ctx.r11.u32 + 631, ctx.r9.u8);
	// li r8,16
	ctx.r8.s64 = 16;
	// stw r4,596(r11)
	PPC_STORE_U32(ctx.r11.u32 + 596, ctx.r4.u32);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,612(r11)
	PPC_STORE_U8(ctx.r11.u32 + 612, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,613(r11)
	PPC_STORE_U8(ctx.r11.u32 + 613, ctx.r10.u8);
	// stb r10,615(r11)
	PPC_STORE_U8(ctx.r11.u32 + 615, ctx.r10.u8);
	// stb r10,617(r11)
	PPC_STORE_U8(ctx.r11.u32 + 617, ctx.r10.u8);
	// stb r10,616(r11)
	PPC_STORE_U8(ctx.r11.u32 + 616, ctx.r10.u8);
	// stw r6,608(r11)
	PPC_STORE_U32(ctx.r11.u32 + 608, ctx.r6.u32);
	// stb r10,621(r11)
	PPC_STORE_U8(ctx.r11.u32 + 621, ctx.r10.u8);
	// stb r6,620(r11)
	PPC_STORE_U8(ctx.r11.u32 + 620, ctx.r6.u8);
	// stb r10,630(r11)
	PPC_STORE_U8(ctx.r11.u32 + 630, ctx.r10.u8);
	// stb r6,625(r11)
	PPC_STORE_U8(ctx.r11.u32 + 625, ctx.r6.u8);
	// stb r10,632(r11)
	PPC_STORE_U8(ctx.r11.u32 + 632, ctx.r10.u8);
	// stb r6,629(r11)
	PPC_STORE_U8(ctx.r11.u32 + 629, ctx.r6.u8);
	// stb r10,633(r11)
	PPC_STORE_U8(ctx.r11.u32 + 633, ctx.r10.u8);
	// stb r10,634(r11)
	PPC_STORE_U8(ctx.r11.u32 + 634, ctx.r10.u8);
	// stb r10,635(r11)
	PPC_STORE_U8(ctx.r11.u32 + 635, ctx.r10.u8);
	// stw r7,644(r11)
	PPC_STORE_U32(ctx.r11.u32 + 644, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,640(r11)
	PPC_STORE_U32(ctx.r11.u32 + 640, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,654(r11)
	PPC_STORE_U8(ctx.r11.u32 + 654, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,636(r11)
	PPC_STORE_U32(ctx.r11.u32 + 636, ctx.r4.u32);
	// stw r10,648(r11)
	PPC_STORE_U32(ctx.r11.u32 + 648, ctx.r10.u32);
	// stb r10,652(r11)
	PPC_STORE_U8(ctx.r11.u32 + 652, ctx.r10.u8);
	// stb r10,653(r11)
	PPC_STORE_U8(ctx.r11.u32 + 653, ctx.r10.u8);
	// stb r10,655(r11)
	PPC_STORE_U8(ctx.r11.u32 + 655, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,656(r11)
	PPC_STORE_U8(ctx.r11.u32 + 656, ctx.r10.u8);
	// stb r10,657(r11)
	PPC_STORE_U8(ctx.r11.u32 + 657, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,658(r11)
	PPC_STORE_U8(ctx.r11.u32 + 658, ctx.r10.u8);
	// addi r7,r8,-30976
	ctx.r7.s64 = ctx.r8.s64 + -30976;
	// stb r10,659(r11)
	PPC_STORE_U8(ctx.r11.u32 + 659, ctx.r10.u8);
	// li r8,17
	ctx.r8.s64 = 17;
	// stb r10,660(r11)
	PPC_STORE_U8(ctx.r11.u32 + 660, ctx.r10.u8);
	// addi r9,r11,673
	ctx.r9.s64 = ctx.r11.s64 + 673;
	// stb r10,661(r11)
	PPC_STORE_U8(ctx.r11.u32 + 661, ctx.r10.u8);
	// addi r9,r11,713
	ctx.r9.s64 = ctx.r11.s64 + 713;
	// stb r10,662(r11)
	PPC_STORE_U8(ctx.r11.u32 + 662, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,663(r11)
	PPC_STORE_U8(ctx.r11.u32 + 663, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,664(r11)
	PPC_STORE_U8(ctx.r11.u32 + 664, ctx.r10.u8);
	// stb r10,665(r11)
	PPC_STORE_U8(ctx.r11.u32 + 665, ctx.r10.u8);
	// stb r10,666(r11)
	PPC_STORE_U8(ctx.r11.u32 + 666, ctx.r10.u8);
	// stb r10,667(r11)
	PPC_STORE_U8(ctx.r11.u32 + 667, ctx.r10.u8);
	// stb r10,668(r11)
	PPC_STORE_U8(ctx.r11.u32 + 668, ctx.r10.u8);
	// stb r10,669(r11)
	PPC_STORE_U8(ctx.r11.u32 + 669, ctx.r10.u8);
	// stb r10,670(r11)
	PPC_STORE_U8(ctx.r11.u32 + 670, ctx.r10.u8);
	// stb r10,671(r11)
	PPC_STORE_U8(ctx.r11.u32 + 671, ctx.r10.u8);
	// stb r10,672(r11)
	PPC_STORE_U8(ctx.r11.u32 + 672, ctx.r10.u8);
	// stb r10,673(r11)
	PPC_STORE_U8(ctx.r11.u32 + 673, ctx.r10.u8);
	// stb r10,674(r11)
	PPC_STORE_U8(ctx.r11.u32 + 674, ctx.r10.u8);
	// stb r10,675(r11)
	PPC_STORE_U8(ctx.r11.u32 + 675, ctx.r10.u8);
	// stw r7,684(r11)
	PPC_STORE_U32(ctx.r11.u32 + 684, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,680(r11)
	PPC_STORE_U32(ctx.r11.u32 + 680, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,695(r11)
	PPC_STORE_U8(ctx.r11.u32 + 695, ctx.r7.u8);
	// stb r7,699(r11)
	PPC_STORE_U8(ctx.r11.u32 + 699, ctx.r7.u8);
	// stb r7,704(r11)
	PPC_STORE_U8(ctx.r11.u32 + 704, ctx.r7.u8);
	// stb r7,707(r11)
	PPC_STORE_U8(ctx.r11.u32 + 707, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,700(r11)
	PPC_STORE_U8(ctx.r11.u32 + 700, ctx.r9.u8);
	// stb r9,703(r11)
	PPC_STORE_U8(ctx.r11.u32 + 703, ctx.r9.u8);
	// addi r7,r7,-30992
	ctx.r7.s64 = ctx.r7.s64 + -30992;
	// stb r9,706(r11)
	PPC_STORE_U8(ctx.r11.u32 + 706, ctx.r9.u8);
	// stb r9,709(r11)
	PPC_STORE_U8(ctx.r11.u32 + 709, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,694(r11)
	PPC_STORE_U8(ctx.r11.u32 + 694, ctx.r8.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,698(r11)
	PPC_STORE_U8(ctx.r11.u32 + 698, ctx.r8.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,702(r11)
	PPC_STORE_U8(ctx.r11.u32 + 702, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,705(r11)
	PPC_STORE_U8(ctx.r11.u32 + 705, ctx.r8.u8);
	// stb r8,708(r11)
	PPC_STORE_U8(ctx.r11.u32 + 708, ctx.r8.u8);
	// stb r8,711(r11)
	PPC_STORE_U8(ctx.r11.u32 + 711, ctx.r8.u8);
	// li r8,18
	ctx.r8.s64 = 18;
	// stw r4,676(r11)
	PPC_STORE_U32(ctx.r11.u32 + 676, ctx.r4.u32);
	// stb r10,692(r11)
	PPC_STORE_U8(ctx.r11.u32 + 692, ctx.r10.u8);
	// stw r6,688(r11)
	PPC_STORE_U32(ctx.r11.u32 + 688, ctx.r6.u32);
	// stb r10,693(r11)
	PPC_STORE_U8(ctx.r11.u32 + 693, ctx.r10.u8);
	// stb r10,696(r11)
	PPC_STORE_U8(ctx.r11.u32 + 696, ctx.r10.u8);
	// stb r10,697(r11)
	PPC_STORE_U8(ctx.r11.u32 + 697, ctx.r10.u8);
	// stb r10,701(r11)
	PPC_STORE_U8(ctx.r11.u32 + 701, ctx.r10.u8);
	// stb r10,712(r11)
	PPC_STORE_U8(ctx.r11.u32 + 712, ctx.r10.u8);
	// stb r10,710(r11)
	PPC_STORE_U8(ctx.r11.u32 + 710, ctx.r10.u8);
	// stb r10,713(r11)
	PPC_STORE_U8(ctx.r11.u32 + 713, ctx.r10.u8);
	// stb r10,714(r11)
	PPC_STORE_U8(ctx.r11.u32 + 714, ctx.r10.u8);
	// stb r10,715(r11)
	PPC_STORE_U8(ctx.r11.u32 + 715, ctx.r10.u8);
	// stw r8,720(r11)
	PPC_STORE_U32(ctx.r11.u32 + 720, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r7,724(r11)
	PPC_STORE_U32(ctx.r11.u32 + 724, ctx.r7.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,737(r11)
	PPC_STORE_U8(ctx.r11.u32 + 737, ctx.r9.u8);
	// addi r9,r11,753
	ctx.r9.s64 = ctx.r11.s64 + 753;
	// stw r4,716(r11)
	PPC_STORE_U32(ctx.r11.u32 + 716, ctx.r4.u32);
	// stb r10,733(r11)
	PPC_STORE_U8(ctx.r11.u32 + 733, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,734(r11)
	PPC_STORE_U8(ctx.r11.u32 + 734, ctx.r10.u8);
	// stb r8,738(r11)
	PPC_STORE_U8(ctx.r11.u32 + 738, ctx.r8.u8);
	// stb r10,732(r11)
	PPC_STORE_U8(ctx.r11.u32 + 732, ctx.r10.u8);
	// stb r7,735(r11)
	PPC_STORE_U8(ctx.r11.u32 + 735, ctx.r7.u8);
	// stb r7,739(r11)
	PPC_STORE_U8(ctx.r11.u32 + 739, ctx.r7.u8);
	// stb r7,745(r11)
	PPC_STORE_U8(ctx.r11.u32 + 745, ctx.r7.u8);
	// stb r7,748(r11)
	PPC_STORE_U8(ctx.r11.u32 + 748, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,743(r11)
	PPC_STORE_U8(ctx.r11.u32 + 743, ctx.r9.u8);
	// stb r9,746(r11)
	PPC_STORE_U8(ctx.r11.u32 + 746, ctx.r9.u8);
	// addi r7,r7,-31008
	ctx.r7.s64 = ctx.r7.s64 + -31008;
	// stb r9,749(r11)
	PPC_STORE_U8(ctx.r11.u32 + 749, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,742(r11)
	PPC_STORE_U8(ctx.r11.u32 + 742, ctx.r8.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,744(r11)
	PPC_STORE_U8(ctx.r11.u32 + 744, ctx.r8.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,747(r11)
	PPC_STORE_U8(ctx.r11.u32 + 747, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,751(r11)
	PPC_STORE_U8(ctx.r11.u32 + 751, ctx.r8.u8);
	// li r8,19
	ctx.r8.s64 = 19;
	// stw r6,728(r11)
	PPC_STORE_U32(ctx.r11.u32 + 728, ctx.r6.u32);
	// stb r10,741(r11)
	PPC_STORE_U8(ctx.r11.u32 + 741, ctx.r10.u8);
	// stb r6,736(r11)
	PPC_STORE_U8(ctx.r11.u32 + 736, ctx.r6.u8);
	// stb r10,750(r11)
	PPC_STORE_U8(ctx.r11.u32 + 750, ctx.r10.u8);
	// stb r6,740(r11)
	PPC_STORE_U8(ctx.r11.u32 + 740, ctx.r6.u8);
	// stb r10,752(r11)
	PPC_STORE_U8(ctx.r11.u32 + 752, ctx.r10.u8);
	// stb r10,753(r11)
	PPC_STORE_U8(ctx.r11.u32 + 753, ctx.r10.u8);
	// stb r10,754(r11)
	PPC_STORE_U8(ctx.r11.u32 + 754, ctx.r10.u8);
	// stb r10,755(r11)
	PPC_STORE_U8(ctx.r11.u32 + 755, ctx.r10.u8);
	// stw r7,764(r11)
	PPC_STORE_U32(ctx.r11.u32 + 764, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,760(r11)
	PPC_STORE_U32(ctx.r11.u32 + 760, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,775(r11)
	PPC_STORE_U8(ctx.r11.u32 + 775, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r9,785(r11)
	PPC_STORE_U8(ctx.r11.u32 + 785, ctx.r9.u8);
	// stb r8,786(r11)
	PPC_STORE_U8(ctx.r11.u32 + 786, ctx.r8.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,789(r11)
	PPC_STORE_U8(ctx.r11.u32 + 789, ctx.r9.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,783(r11)
	PPC_STORE_U8(ctx.r11.u32 + 783, ctx.r7.u8);
	// stb r7,787(r11)
	PPC_STORE_U8(ctx.r11.u32 + 787, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,756(r11)
	PPC_STORE_U32(ctx.r11.u32 + 756, ctx.r4.u32);
	// addi r7,r8,-31028
	ctx.r7.s64 = ctx.r8.s64 + -31028;
	// stb r10,772(r11)
	PPC_STORE_U8(ctx.r11.u32 + 772, ctx.r10.u8);
	// addi r9,r11,793
	ctx.r9.s64 = ctx.r11.s64 + 793;
	// stb r10,773(r11)
	PPC_STORE_U8(ctx.r11.u32 + 773, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,774(r11)
	PPC_STORE_U8(ctx.r11.u32 + 774, ctx.r10.u8);
	// li r8,20
	ctx.r8.s64 = 20;
	// stb r10,776(r11)
	PPC_STORE_U8(ctx.r11.u32 + 776, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r6,768(r11)
	PPC_STORE_U32(ctx.r11.u32 + 768, ctx.r6.u32);
	// stb r10,777(r11)
	PPC_STORE_U8(ctx.r11.u32 + 777, ctx.r10.u8);
	// stb r10,778(r11)
	PPC_STORE_U8(ctx.r11.u32 + 778, ctx.r10.u8);
	// stb r10,779(r11)
	PPC_STORE_U8(ctx.r11.u32 + 779, ctx.r10.u8);
	// stb r10,780(r11)
	PPC_STORE_U8(ctx.r11.u32 + 780, ctx.r10.u8);
	// stb r10,781(r11)
	PPC_STORE_U8(ctx.r11.u32 + 781, ctx.r10.u8);
	// stb r10,782(r11)
	PPC_STORE_U8(ctx.r11.u32 + 782, ctx.r10.u8);
	// stb r6,784(r11)
	PPC_STORE_U8(ctx.r11.u32 + 784, ctx.r6.u8);
	// stb r10,790(r11)
	PPC_STORE_U8(ctx.r11.u32 + 790, ctx.r10.u8);
	// stb r10,791(r11)
	PPC_STORE_U8(ctx.r11.u32 + 791, ctx.r10.u8);
	// stb r10,792(r11)
	PPC_STORE_U8(ctx.r11.u32 + 792, ctx.r10.u8);
	// stb r6,788(r11)
	PPC_STORE_U8(ctx.r11.u32 + 788, ctx.r6.u8);
	// stb r10,793(r11)
	PPC_STORE_U8(ctx.r11.u32 + 793, ctx.r10.u8);
	// stb r10,794(r11)
	PPC_STORE_U8(ctx.r11.u32 + 794, ctx.r10.u8);
	// stb r10,795(r11)
	PPC_STORE_U8(ctx.r11.u32 + 795, ctx.r10.u8);
	// stw r7,804(r11)
	PPC_STORE_U32(ctx.r11.u32 + 804, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,800(r11)
	PPC_STORE_U32(ctx.r11.u32 + 800, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r9,808(r11)
	PPC_STORE_U32(ctx.r11.u32 + 808, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r4,796(r11)
	PPC_STORE_U32(ctx.r11.u32 + 796, ctx.r4.u32);
	// stb r10,812(r11)
	PPC_STORE_U8(ctx.r11.u32 + 812, ctx.r10.u8);
	// stb r10,814(r11)
	PPC_STORE_U8(ctx.r11.u32 + 814, ctx.r10.u8);
	// stb r10,813(r11)
	PPC_STORE_U8(ctx.r11.u32 + 813, ctx.r10.u8);
	// stb r10,816(r11)
	PPC_STORE_U8(ctx.r11.u32 + 816, ctx.r10.u8);
	// stb r7,815(r11)
	PPC_STORE_U8(ctx.r11.u32 + 815, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,825(r11)
	PPC_STORE_U8(ctx.r11.u32 + 825, ctx.r7.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,828(r11)
	PPC_STORE_U8(ctx.r11.u32 + 828, ctx.r7.u8);
	// stb r9,823(r11)
	PPC_STORE_U8(ctx.r11.u32 + 823, ctx.r9.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r9,826(r11)
	PPC_STORE_U8(ctx.r11.u32 + 826, ctx.r9.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r9,829(r11)
	PPC_STORE_U8(ctx.r11.u32 + 829, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,824(r11)
	PPC_STORE_U8(ctx.r11.u32 + 824, ctx.r8.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,827(r11)
	PPC_STORE_U8(ctx.r11.u32 + 827, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,817(r11)
	PPC_STORE_U8(ctx.r11.u32 + 817, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,818(r11)
	PPC_STORE_U8(ctx.r11.u32 + 818, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,819(r11)
	PPC_STORE_U8(ctx.r11.u32 + 819, ctx.r10.u8);
	// stb r10,820(r11)
	PPC_STORE_U8(ctx.r11.u32 + 820, ctx.r10.u8);
	// addi r7,r8,-31048
	ctx.r7.s64 = ctx.r8.s64 + -31048;
	// stb r10,821(r11)
	PPC_STORE_U8(ctx.r11.u32 + 821, ctx.r10.u8);
	// li r8,21
	ctx.r8.s64 = 21;
	// stb r10,822(r11)
	PPC_STORE_U8(ctx.r11.u32 + 822, ctx.r10.u8);
	// stb r10,830(r11)
	PPC_STORE_U8(ctx.r11.u32 + 830, ctx.r10.u8);
	// stb r10,831(r11)
	PPC_STORE_U8(ctx.r11.u32 + 831, ctx.r10.u8);
	// stb r10,832(r11)
	PPC_STORE_U8(ctx.r11.u32 + 832, ctx.r10.u8);
	// stb r10,833(r11)
	PPC_STORE_U8(ctx.r11.u32 + 833, ctx.r10.u8);
	// stb r10,834(r11)
	PPC_STORE_U8(ctx.r11.u32 + 834, ctx.r10.u8);
	// stb r10,835(r11)
	PPC_STORE_U8(ctx.r11.u32 + 835, ctx.r10.u8);
	// stw r9,848(r11)
	PPC_STORE_U32(ctx.r11.u32 + 848, ctx.r9.u32);
	// addi r9,r11,833
	ctx.r9.s64 = ctx.r11.s64 + 833;
	// addi r9,r11,873
	ctx.r9.s64 = ctx.r11.s64 + 873;
	// stw r8,840(r11)
	PPC_STORE_U32(ctx.r11.u32 + 840, ctx.r8.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r7,844(r11)
	PPC_STORE_U32(ctx.r11.u32 + 844, ctx.r7.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,836(r11)
	PPC_STORE_U32(ctx.r11.u32 + 836, ctx.r4.u32);
	// stb r9,855(r11)
	PPC_STORE_U8(ctx.r11.u32 + 855, ctx.r9.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,852(r11)
	PPC_STORE_U8(ctx.r11.u32 + 852, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,853(r11)
	PPC_STORE_U8(ctx.r11.u32 + 853, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,854(r11)
	PPC_STORE_U8(ctx.r11.u32 + 854, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,858(r11)
	PPC_STORE_U8(ctx.r11.u32 + 858, ctx.r8.u8);
	// stb r9,860(r11)
	PPC_STORE_U8(ctx.r11.u32 + 860, ctx.r9.u8);
	// stb r9,863(r11)
	PPC_STORE_U8(ctx.r11.u32 + 863, ctx.r9.u8);
	// stb r9,866(r11)
	PPC_STORE_U8(ctx.r11.u32 + 866, ctx.r9.u8);
	// stb r9,869(r11)
	PPC_STORE_U8(ctx.r11.u32 + 869, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,859(r11)
	PPC_STORE_U8(ctx.r11.u32 + 859, ctx.r7.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,862(r11)
	PPC_STORE_U8(ctx.r11.u32 + 862, ctx.r8.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,864(r11)
	PPC_STORE_U8(ctx.r11.u32 + 864, ctx.r7.u8);
	// stb r8,865(r11)
	PPC_STORE_U8(ctx.r11.u32 + 865, ctx.r8.u8);
	// stb r8,868(r11)
	PPC_STORE_U8(ctx.r11.u32 + 868, ctx.r8.u8);
	// stb r7,867(r11)
	PPC_STORE_U8(ctx.r11.u32 + 867, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r8,871(r11)
	PPC_STORE_U8(ctx.r11.u32 + 871, ctx.r8.u8);
	// li r8,22
	ctx.r8.s64 = 22;
	// stb r10,856(r11)
	PPC_STORE_U8(ctx.r11.u32 + 856, ctx.r10.u8);
	// addi r7,r7,-31068
	ctx.r7.s64 = ctx.r7.s64 + -31068;
	// stb r10,857(r11)
	PPC_STORE_U8(ctx.r11.u32 + 857, ctx.r10.u8);
	// stb r10,861(r11)
	PPC_STORE_U8(ctx.r11.u32 + 861, ctx.r10.u8);
	// stb r10,870(r11)
	PPC_STORE_U8(ctx.r11.u32 + 870, ctx.r10.u8);
	// stb r10,872(r11)
	PPC_STORE_U8(ctx.r11.u32 + 872, ctx.r10.u8);
	// stb r10,873(r11)
	PPC_STORE_U8(ctx.r11.u32 + 873, ctx.r10.u8);
	// stb r10,874(r11)
	PPC_STORE_U8(ctx.r11.u32 + 874, ctx.r10.u8);
	// stb r10,875(r11)
	PPC_STORE_U8(ctx.r11.u32 + 875, ctx.r10.u8);
	// stw r8,880(r11)
	PPC_STORE_U32(ctx.r11.u32 + 880, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,876(r11)
	PPC_STORE_U32(ctx.r11.u32 + 876, ctx.r4.u32);
	// stb r10,892(r11)
	PPC_STORE_U8(ctx.r11.u32 + 892, ctx.r10.u8);
	// stb r10,893(r11)
	PPC_STORE_U8(ctx.r11.u32 + 893, ctx.r10.u8);
	// stb r10,894(r11)
	PPC_STORE_U8(ctx.r11.u32 + 894, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,884(r11)
	PPC_STORE_U32(ctx.r11.u32 + 884, ctx.r7.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,897(r11)
	PPC_STORE_U8(ctx.r11.u32 + 897, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,898(r11)
	PPC_STORE_U8(ctx.r11.u32 + 898, ctx.r8.u8);
	// stb r8,903(r11)
	PPC_STORE_U8(ctx.r11.u32 + 903, ctx.r8.u8);
	// stb r8,907(r11)
	PPC_STORE_U8(ctx.r11.u32 + 907, ctx.r8.u8);
	// stb r8,909(r11)
	PPC_STORE_U8(ctx.r11.u32 + 909, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,902(r11)
	PPC_STORE_U8(ctx.r11.u32 + 902, ctx.r9.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,906(r11)
	PPC_STORE_U8(ctx.r11.u32 + 906, ctx.r9.u8);
	// stb r9,908(r11)
	PPC_STORE_U8(ctx.r11.u32 + 908, ctx.r9.u8);
	// stb r9,911(r11)
	PPC_STORE_U8(ctx.r11.u32 + 911, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,895(r11)
	PPC_STORE_U8(ctx.r11.u32 + 895, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,899(r11)
	PPC_STORE_U8(ctx.r11.u32 + 899, ctx.r7.u8);
	// stb r7,904(r11)
	PPC_STORE_U8(ctx.r11.u32 + 904, ctx.r7.u8);
	// addi r7,r8,-31084
	ctx.r7.s64 = ctx.r8.s64 + -31084;
	// stb r10,896(r11)
	PPC_STORE_U8(ctx.r11.u32 + 896, ctx.r10.u8);
	// li r8,23
	ctx.r8.s64 = 23;
	// stw r6,888(r11)
	PPC_STORE_U32(ctx.r11.u32 + 888, ctx.r6.u32);
	// stb r10,901(r11)
	PPC_STORE_U8(ctx.r11.u32 + 901, ctx.r10.u8);
	// stb r6,900(r11)
	PPC_STORE_U8(ctx.r11.u32 + 900, ctx.r6.u8);
	// stb r10,912(r11)
	PPC_STORE_U8(ctx.r11.u32 + 912, ctx.r10.u8);
	// stb r10,910(r11)
	PPC_STORE_U8(ctx.r11.u32 + 910, ctx.r10.u8);
	// stb r6,905(r11)
	PPC_STORE_U8(ctx.r11.u32 + 905, ctx.r6.u8);
	// stb r10,913(r11)
	PPC_STORE_U8(ctx.r11.u32 + 913, ctx.r10.u8);
	// stb r10,914(r11)
	PPC_STORE_U8(ctx.r11.u32 + 914, ctx.r10.u8);
	// stb r10,915(r11)
	PPC_STORE_U8(ctx.r11.u32 + 915, ctx.r10.u8);
	// stw r9,928(r11)
	PPC_STORE_U32(ctx.r11.u32 + 928, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,924(r11)
	PPC_STORE_U32(ctx.r11.u32 + 924, ctx.r7.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,920(r11)
	PPC_STORE_U32(ctx.r11.u32 + 920, ctx.r8.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,937(r11)
	PPC_STORE_U8(ctx.r11.u32 + 937, ctx.r9.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,940(r11)
	PPC_STORE_U8(ctx.r11.u32 + 940, ctx.r9.u8);
	// stb r9,943(r11)
	PPC_STORE_U8(ctx.r11.u32 + 943, ctx.r9.u8);
	// stb r9,946(r11)
	PPC_STORE_U8(ctx.r11.u32 + 946, ctx.r9.u8);
	// stb r9,949(r11)
	PPC_STORE_U8(ctx.r11.u32 + 949, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,935(r11)
	PPC_STORE_U8(ctx.r11.u32 + 935, ctx.r7.u8);
	// addi r9,r11,913
	ctx.r9.s64 = ctx.r11.s64 + 913;
	// stb r7,938(r11)
	PPC_STORE_U8(ctx.r11.u32 + 938, ctx.r7.u8);
	// addi r9,r11,953
	ctx.r9.s64 = ctx.r11.s64 + 953;
	// stb r7,944(r11)
	PPC_STORE_U8(ctx.r11.u32 + 944, ctx.r7.u8);
	// li r9,24
	ctx.r9.s64 = 24;
	// stb r7,947(r11)
	PPC_STORE_U8(ctx.r11.u32 + 947, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r8,936(r11)
	PPC_STORE_U8(ctx.r11.u32 + 936, ctx.r8.u8);
	// stb r8,939(r11)
	PPC_STORE_U8(ctx.r11.u32 + 939, ctx.r8.u8);
	// stb r8,942(r11)
	PPC_STORE_U8(ctx.r11.u32 + 942, ctx.r8.u8);
	// stb r8,945(r11)
	PPC_STORE_U8(ctx.r11.u32 + 945, ctx.r8.u8);
	// stb r8,948(r11)
	PPC_STORE_U8(ctx.r11.u32 + 948, ctx.r8.u8);
	// stb r8,951(r11)
	PPC_STORE_U8(ctx.r11.u32 + 951, ctx.r8.u8);
	// mr r8,r4
	ctx.r8.u64 = ctx.r4.u64;
	// stw r4,916(r11)
	PPC_STORE_U32(ctx.r11.u32 + 916, ctx.r4.u32);
	// addi r8,r7,-31104
	ctx.r8.s64 = ctx.r7.s64 + -31104;
	// stb r10,933(r11)
	PPC_STORE_U8(ctx.r11.u32 + 933, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,934(r11)
	PPC_STORE_U8(ctx.r11.u32 + 934, ctx.r10.u8);
	// stb r10,932(r11)
	PPC_STORE_U8(ctx.r11.u32 + 932, ctx.r10.u8);
	// stb r10,941(r11)
	PPC_STORE_U8(ctx.r11.u32 + 941, ctx.r10.u8);
	// stb r10,952(r11)
	PPC_STORE_U8(ctx.r11.u32 + 952, ctx.r10.u8);
	// stb r10,950(r11)
	PPC_STORE_U8(ctx.r11.u32 + 950, ctx.r10.u8);
	// stb r10,953(r11)
	PPC_STORE_U8(ctx.r11.u32 + 953, ctx.r10.u8);
	// stb r10,954(r11)
	PPC_STORE_U8(ctx.r11.u32 + 954, ctx.r10.u8);
	// stb r10,955(r11)
	PPC_STORE_U8(ctx.r11.u32 + 955, ctx.r10.u8);
	// stw r9,960(r11)
	PPC_STORE_U32(ctx.r11.u32 + 960, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,964(r11)
	PPC_STORE_U32(ctx.r11.u32 + 964, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r4,956(r11)
	PPC_STORE_U32(ctx.r11.u32 + 956, ctx.r4.u32);
	// stb r10,972(r11)
	PPC_STORE_U8(ctx.r11.u32 + 972, ctx.r10.u8);
	// stw r8,968(r11)
	PPC_STORE_U32(ctx.r11.u32 + 968, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,975(r11)
	PPC_STORE_U8(ctx.r11.u32 + 975, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,979(r11)
	PPC_STORE_U8(ctx.r11.u32 + 979, ctx.r7.u8);
	// stb r8,978(r11)
	PPC_STORE_U8(ctx.r11.u32 + 978, ctx.r8.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r9,980(r11)
	PPC_STORE_U8(ctx.r11.u32 + 980, ctx.r9.u8);
	// stb r9,983(r11)
	PPC_STORE_U8(ctx.r11.u32 + 983, ctx.r9.u8);
	// stb r9,986(r11)
	PPC_STORE_U8(ctx.r11.u32 + 986, ctx.r9.u8);
	// stb r9,989(r11)
	PPC_STORE_U8(ctx.r11.u32 + 989, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,982(r11)
	PPC_STORE_U8(ctx.r11.u32 + 982, ctx.r8.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,985(r11)
	PPC_STORE_U8(ctx.r11.u32 + 985, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,988(r11)
	PPC_STORE_U8(ctx.r11.u32 + 988, ctx.r8.u8);
	// stb r8,991(r11)
	PPC_STORE_U8(ctx.r11.u32 + 991, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,984(r11)
	PPC_STORE_U8(ctx.r11.u32 + 984, ctx.r7.u8);
	// stb r7,987(r11)
	PPC_STORE_U8(ctx.r11.u32 + 987, ctx.r7.u8);
	// addi r7,r8,-31124
	ctx.r7.s64 = ctx.r8.s64 + -31124;
	// stb r10,973(r11)
	PPC_STORE_U8(ctx.r11.u32 + 973, ctx.r10.u8);
	// li r8,25
	ctx.r8.s64 = 25;
	// stb r10,974(r11)
	PPC_STORE_U8(ctx.r11.u32 + 974, ctx.r10.u8);
	// stb r10,977(r11)
	PPC_STORE_U8(ctx.r11.u32 + 977, ctx.r10.u8);
	// stb r10,976(r11)
	PPC_STORE_U8(ctx.r11.u32 + 976, ctx.r10.u8);
	// stb r10,981(r11)
	PPC_STORE_U8(ctx.r11.u32 + 981, ctx.r10.u8);
	// stb r10,992(r11)
	PPC_STORE_U8(ctx.r11.u32 + 992, ctx.r10.u8);
	// stb r10,990(r11)
	PPC_STORE_U8(ctx.r11.u32 + 990, ctx.r10.u8);
	// stb r10,993(r11)
	PPC_STORE_U8(ctx.r11.u32 + 993, ctx.r10.u8);
	// stb r10,994(r11)
	PPC_STORE_U8(ctx.r11.u32 + 994, ctx.r10.u8);
	// stb r10,995(r11)
	PPC_STORE_U8(ctx.r11.u32 + 995, ctx.r10.u8);
	// stw r9,1008(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1008, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,1000(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1000, ctx.r8.u32);
	// addi r9,r11,993
	ctx.r9.s64 = ctx.r11.s64 + 993;
	// stw r7,1004(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1004, ctx.r7.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// addi r9,r11,1033
	ctx.r9.s64 = ctx.r11.s64 + 1033;
	// stw r4,996(r11)
	PPC_STORE_U32(ctx.r11.u32 + 996, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1012(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1012, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,1014(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1014, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,1019(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1019, ctx.r9.u8);
	// stb r8,1020(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1020, ctx.r8.u8);
	// stb r8,1023(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1023, ctx.r8.u8);
	// stb r8,1026(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1026, ctx.r8.u8);
	// stb r8,1029(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1029, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,1015(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1015, ctx.r7.u8);
	// li r8,26
	ctx.r8.s64 = 26;
	// stb r9,1022(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1022, ctx.r9.u8);
	// stb r7,1018(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1018, ctx.r7.u8);
	// stb r9,1025(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1025, ctx.r9.u8);
	// stb r7,1024(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1024, ctx.r7.u8);
	// stb r9,1028(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1028, ctx.r9.u8);
	// stb r7,1027(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1027, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,1031(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1031, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1013(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1013, ctx.r10.u8);
	// addi r7,r7,-31148
	ctx.r7.s64 = ctx.r7.s64 + -31148;
	// stb r10,1017(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1017, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,1016(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1016, ctx.r10.u8);
	// stb r10,1021(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1021, ctx.r10.u8);
	// stb r10,1030(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1030, ctx.r10.u8);
	// stb r10,1032(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1032, ctx.r10.u8);
	// stb r10,1033(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1033, ctx.r10.u8);
	// stb r10,1034(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1034, ctx.r10.u8);
	// stb r10,1035(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1035, ctx.r10.u8);
	// stw r8,1040(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1040, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,1036(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1036, ctx.r4.u32);
	// stb r10,1052(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1052, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r7,1044(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1044, ctx.r7.u32);
	// li r6,3
	ctx.r6.s64 = 3;
	// stb r10,1053(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1053, ctx.r10.u8);
	// stb r9,1061(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1061, ctx.r9.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,1065(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1065, ctx.r9.u8);
	// addi r9,r11,1073
	ctx.r9.s64 = ctx.r11.s64 + 1073;
	// stw r6,1048(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1048, ctx.r6.u32);
	// li r6,1
	ctx.r6.s64 = 1;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,1055(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1055, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,1059(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1059, ctx.r7.u8);
	// li r5,1
	ctx.r5.s64 = 1;
	// stb r7,1063(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1063, ctx.r7.u8);
	// stb r7,1067(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1067, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,1070(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1070, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,1058(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1058, ctx.r8.u8);
	// addi r7,r7,-31168
	ctx.r7.s64 = ctx.r7.s64 + -31168;
	// stb r8,1062(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1062, ctx.r8.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,1066(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1066, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,1071(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1071, ctx.r8.u8);
	// li r8,27
	ctx.r8.s64 = 27;
	// stb r5,1069(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1069, ctx.r5.u8);
	// mr r5,r10
	ctx.r5.u64 = ctx.r10.u64;
	// stb r10,1054(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1054, ctx.r10.u8);
	// stb r10,1057(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1057, ctx.r10.u8);
	// stb r6,1060(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1060, ctx.r6.u8);
	// stb r10,1056(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1056, ctx.r10.u8);
	// stb r6,1064(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1064, ctx.r6.u8);
	// stb r10,1072(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1072, ctx.r10.u8);
	// stb r6,1068(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1068, ctx.r6.u8);
	// stb r10,1073(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1073, ctx.r10.u8);
	// stb r10,1074(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1074, ctx.r10.u8);
	// stb r10,1075(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1075, ctx.r10.u8);
	// stw r8,1080(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1080, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r7,1084(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1084, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,1102(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1102, ctx.r9.u8);
	// stb r9,1106(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1106, ctx.r9.u8);
	// stb r9,1111(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1111, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,1098(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1098, ctx.r8.u8);
	// addi r9,r11,1113
	ctx.r9.s64 = ctx.r11.s64 + 1113;
	// stb r8,1103(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1103, ctx.r8.u8);
	// addi r9,r11,1153
	ctx.r9.s64 = ctx.r11.s64 + 1153;
	// stb r8,1107(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1107, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,1095(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1095, ctx.r7.u8);
	// li r8,28
	ctx.r8.s64 = 28;
	// stb r7,1099(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1099, ctx.r7.u8);
	// stb r7,1104(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1104, ctx.r7.u8);
	// stb r7,1108(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1108, ctx.r7.u8);
	// lis r7,-32253
	ctx.r7.s64 = -2113732608;
	// stw r4,1076(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1076, ctx.r4.u32);
	// stb r10,1092(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1092, ctx.r10.u8);
	// stb r10,1093(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1093, ctx.r10.u8);
	// stb r10,1094(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1094, ctx.r10.u8);
	// stw r6,1088(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1088, ctx.r6.u32);
	// stb r10,1097(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1097, ctx.r10.u8);
	// stb r10,1096(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1096, ctx.r10.u8);
	// stb r6,1100(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1100, ctx.r6.u8);
	// stb r10,1101(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1101, ctx.r10.u8);
	// stb r6,1105(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1105, ctx.r6.u8);
	// stb r10,1112(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1112, ctx.r10.u8);
	// stb r10,1110(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1110, ctx.r10.u8);
	// stb r6,1109(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1109, ctx.r6.u8);
	// stb r10,1113(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1113, ctx.r10.u8);
	// stb r10,1114(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1114, ctx.r10.u8);
	// stb r10,1115(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1115, ctx.r10.u8);
	// stw r4,1116(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1116, ctx.r4.u32);
	// stw r8,1120(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1120, ctx.r8.u32);
	// addi r7,r7,-13504
	ctx.r7.s64 = ctx.r7.s64 + -13504;
	// stb r10,1132(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1132, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1134(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1134, ctx.r10.u8);
	// stw r7,1124(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1124, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r9,1128(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1128, ctx.r9.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,1138(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1138, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,1141(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1141, ctx.r7.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,1144(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1144, ctx.r7.u8);
	// stb r7,1147(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1147, ctx.r7.u8);
	// li r6,2
	ctx.r6.s64 = 2;
	// stb r7,1150(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1150, ctx.r7.u8);
	// lis r7,-32248
	ctx.r7.s64 = -2113404928;
	// stb r9,1139(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1139, ctx.r9.u8);
	// stb r8,1140(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1140, ctx.r8.u8);
	// addi r7,r7,19504
	ctx.r7.s64 = ctx.r7.s64 + 19504;
	// stb r9,1142(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1142, ctx.r9.u8);
	// stb r8,1143(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1143, ctx.r8.u8);
	// stb r9,1145(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1145, ctx.r9.u8);
	// stb r8,1146(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1146, ctx.r8.u8);
	// stb r9,1148(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1148, ctx.r9.u8);
	// stb r8,1149(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1149, ctx.r8.u8);
	// stb r9,1151(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1151, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,1152(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1152, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1133(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1133, ctx.r10.u8);
	// li r8,29
	ctx.r8.s64 = 29;
	// stb r10,1135(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1135, ctx.r10.u8);
	// stb r10,1136(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1136, ctx.r10.u8);
	// stb r10,1137(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1137, ctx.r10.u8);
	// stb r10,1153(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1153, ctx.r10.u8);
	// stb r10,1154(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1154, ctx.r10.u8);
	// stb r10,1155(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1155, ctx.r10.u8);
	// stw r8,1160(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1160, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r7,1164(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1164, ctx.r7.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r9,1173(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1173, ctx.r9.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,1177(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1177, ctx.r9.u8);
	// addi r9,r11,1193
	ctx.r9.s64 = ctx.r11.s64 + 1193;
	// stw r6,1168(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1168, ctx.r6.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,1178(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1178, ctx.r8.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r8,1183(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1183, ctx.r8.u8);
	// stb r7,1179(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1179, ctx.r7.u8);
	// stb r8,1186(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1186, ctx.r8.u8);
	// stb r7,1185(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1185, ctx.r7.u8);
	// stb r8,1189(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1189, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,1188(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1188, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,1182(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1182, ctx.r9.u8);
	// li r8,30
	ctx.r8.s64 = 30;
	// stb r9,1184(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1184, ctx.r9.u8);
	// addi r7,r7,-31188
	ctx.r7.s64 = ctx.r7.s64 + -31188;
	// stb r9,1187(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1187, ctx.r9.u8);
	// stb r9,1191(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1191, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stw r4,1156(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1156, ctx.r4.u32);
	// stb r10,1174(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1174, ctx.r10.u8);
	// stb r10,1172(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1172, ctx.r10.u8);
	// stb r10,1175(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1175, ctx.r10.u8);
	// stb r10,1181(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1181, ctx.r10.u8);
	// stb r6,1176(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1176, ctx.r6.u8);
	// stb r10,1190(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1190, ctx.r10.u8);
	// stb r6,1180(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1180, ctx.r6.u8);
	// stb r10,1192(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1192, ctx.r10.u8);
	// stb r10,1193(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1193, ctx.r10.u8);
	// stb r10,1194(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1194, ctx.r10.u8);
	// stb r10,1195(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1195, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,1200(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1200, ctx.r8.u32);
	// li r6,2
	ctx.r6.s64 = 2;
	// stw r7,1204(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1204, ctx.r7.u32);
	// stb r9,1212(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1212, ctx.r9.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r6,1208(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1208, ctx.r6.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r4,1196(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1196, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1213(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1213, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r8,1218(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1218, ctx.r8.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,1220(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1220, ctx.r9.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r9,1224(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1224, ctx.r9.u8);
	// stb r9,1228(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1228, ctx.r9.u8);
	// addi r9,r11,1233
	ctx.r9.s64 = ctx.r11.s64 + 1233;
	// stb r8,1222(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1222, ctx.r8.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,1226(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1226, ctx.r8.u8);
	// li r9,2
	ctx.r9.s64 = 2;
	// stb r8,1231(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1231, ctx.r8.u8);
	// lis r8,-32248
	ctx.r8.s64 = -2113404928;
	// stb r7,1219(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1219, ctx.r7.u8);
	// stb r7,1223(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1223, ctx.r7.u8);
	// stb r7,1227(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1227, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,1214(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1214, ctx.r10.u8);
	// addi r7,r8,19588
	ctx.r7.s64 = ctx.r8.s64 + 19588;
	// stb r10,1215(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1215, ctx.r10.u8);
	// li r8,31
	ctx.r8.s64 = 31;
	// stb r10,1216(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1216, ctx.r10.u8);
	// stb r10,1217(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1217, ctx.r10.u8);
	// stb r10,1221(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1221, ctx.r10.u8);
	// stb r6,1225(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1225, ctx.r6.u8);
	// stb r10,1230(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1230, ctx.r10.u8);
	// stb r10,1232(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1232, ctx.r10.u8);
	// stb r6,1229(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1229, ctx.r6.u8);
	// stb r10,1233(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1233, ctx.r10.u8);
	// stb r10,1234(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1234, ctx.r10.u8);
	// stb r10,1235(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1235, ctx.r10.u8);
	// stw r9,1248(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1248, ctx.r9.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,1240(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1240, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,1254(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1254, ctx.r9.u8);
	// stw r7,1244(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1244, ctx.r7.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,1258(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1258, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,1261(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1261, ctx.r8.u8);
	// stb r8,1264(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1264, ctx.r8.u8);
	// stb r8,1267(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1267, ctx.r8.u8);
	// stb r8,1270(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1270, ctx.r8.u8);
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// stb r7,1255(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1255, ctx.r7.u8);
	// stb r7,1259(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1259, ctx.r7.u8);
	// stb r9,1260(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1260, ctx.r9.u8);
	// stb r9,1263(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1263, ctx.r9.u8);
	// stb r7,1262(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1262, ctx.r7.u8);
	// stb r9,1266(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1266, ctx.r9.u8);
	// stb r7,1265(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1265, ctx.r7.u8);
	// stb r9,1269(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1269, ctx.r9.u8);
	// stb r7,1268(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1268, ctx.r7.u8);
	// stb r9,1272(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1272, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,1271(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1271, ctx.r7.u8);
	// addi r7,r8,5996
	ctx.r7.s64 = ctx.r8.s64 + 5996;
	// stw r4,1236(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1236, ctx.r4.u32);
	// stb r10,1252(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1252, ctx.r10.u8);
	// stb r10,1253(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1253, ctx.r10.u8);
	// stb r10,1257(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1257, ctx.r10.u8);
	// stb r10,1256(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1256, ctx.r10.u8);
	// stb r10,1273(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1273, ctx.r10.u8);
	// stb r10,1274(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1274, ctx.r10.u8);
	// stb r10,1275(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1275, ctx.r10.u8);
	// li r8,32
	ctx.r8.s64 = 32;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,1280(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1280, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r9,1288(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1288, ctx.r9.u32);
	// addi r9,r11,1273
	ctx.r9.s64 = ctx.r11.s64 + 1273;
	// stb r8,1293(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1293, ctx.r8.u8);
	// addi r9,r11,1313
	ctx.r9.s64 = ctx.r11.s64 + 1313;
	// stw r7,1284(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1284, ctx.r7.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r4,1276(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1276, ctx.r4.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,1292(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1292, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,1294(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1294, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1295(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1295, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,1298(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1298, ctx.r7.u8);
	// stb r9,1299(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1299, ctx.r9.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r8,1300(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1300, ctx.r8.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r8,1303(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1303, ctx.r8.u8);
	// stb r8,1306(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1306, ctx.r8.u8);
	// stb r8,1309(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1309, ctx.r8.u8);
	// stb r8,1312(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1312, ctx.r8.u8);
	// li r8,33
	ctx.r8.s64 = 33;
	// stb r7,1301(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1301, ctx.r7.u8);
	// stb r9,1302(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1302, ctx.r9.u8);
	// stb r7,1304(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1304, ctx.r7.u8);
	// stb r9,1305(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1305, ctx.r9.u8);
	// stb r7,1307(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1307, ctx.r7.u8);
	// stb r9,1308(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1308, ctx.r9.u8);
	// stb r7,1310(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1310, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,1311(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1311, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1296(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1296, ctx.r10.u8);
	// addi r7,r7,-31200
	ctx.r7.s64 = ctx.r7.s64 + -31200;
	// stb r10,1297(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1297, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1313(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1313, ctx.r10.u8);
	// stb r10,1314(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1314, ctx.r10.u8);
	// stb r10,1315(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1315, ctx.r10.u8);
	// stw r8,1320(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1320, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,1324(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1324, ctx.r7.u32);
	// stb r9,1333(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1333, ctx.r9.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r8,1338(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1338, ctx.r8.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,1343(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1343, ctx.r8.u8);
	// addi r8,r11,1353
	ctx.r8.s64 = ctx.r11.s64 + 1353;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r4,1316(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1316, ctx.r4.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,1332(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1332, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,1334(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1334, ctx.r10.u8);
	// stb r10,1335(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1335, ctx.r10.u8);
	// stb r10,1337(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1337, ctx.r10.u8);
	// stb r9,1342(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1342, ctx.r9.u8);
	// stb r10,1336(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1336, ctx.r10.u8);
	// stb r7,1339(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1339, ctx.r7.u8);
	// stb r9,1346(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1346, ctx.r9.u8);
	// stw r6,1328(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1328, ctx.r6.u32);
	// stb r10,1341(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1341, ctx.r10.u8);
	// stb r6,1340(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1340, ctx.r6.u8);
	// stb r7,1344(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1344, ctx.r7.u8);
	// stb r9,1347(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1347, ctx.r9.u8);
	// stb r8,1348(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1348, ctx.r8.u8);
	// stb r10,1350(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1350, ctx.r10.u8);
	// stb r7,1349(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1349, ctx.r7.u8);
	// stb r9,1351(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1351, ctx.r9.u8);
	// stb r8,1352(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1352, ctx.r8.u8);
	// lis r8,-32254
	ctx.r8.s64 = -2113798144;
	// stb r6,1345(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1345, ctx.r6.u8);
	// stb r10,1353(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1353, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1354(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1354, ctx.r10.u8);
	// addi r7,r8,-4984
	ctx.r7.s64 = ctx.r8.s64 + -4984;
	// stb r10,1355(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1355, ctx.r10.u8);
	// li r8,34
	ctx.r8.s64 = 34;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,1360(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1360, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r9,1368(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1368, ctx.r9.u32);
	// stb r9,1374(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1374, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,1364(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1364, ctx.r7.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,1373(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1373, ctx.r8.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,1378(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1378, ctx.r8.u8);
	// stb r8,1382(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1382, ctx.r8.u8);
	// stb r8,1385(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1385, ctx.r8.u8);
	// stb r8,1388(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1388, ctx.r8.u8);
	// stb r8,1391(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1391, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,1380(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1380, ctx.r9.u8);
	// stb r9,1383(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1383, ctx.r9.u8);
	// stb r9,1386(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1386, ctx.r9.u8);
	// stb r9,1389(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1389, ctx.r9.u8);
	// stb r9,1392(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1392, ctx.r9.u8);
	// addi r9,r11,1393
	ctx.r9.s64 = ctx.r11.s64 + 1393;
	// stb r7,1375(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1375, ctx.r7.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,1379(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1379, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r7,1384(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1384, ctx.r7.u8);
	// stb r7,1387(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1387, ctx.r7.u8);
	// addi r7,r8,-31212
	ctx.r7.s64 = ctx.r8.s64 + -31212;
	// stw r4,1356(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1356, ctx.r4.u32);
	// li r8,35
	ctx.r8.s64 = 35;
	// stb r10,1372(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1372, ctx.r10.u8);
	// stb r10,1376(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1376, ctx.r10.u8);
	// stb r10,1377(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1377, ctx.r10.u8);
	// stb r10,1381(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1381, ctx.r10.u8);
	// stb r10,1390(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1390, ctx.r10.u8);
	// stb r10,1393(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1393, ctx.r10.u8);
	// stb r10,1394(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1394, ctx.r10.u8);
	// stb r10,1395(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1395, ctx.r10.u8);
	// stw r8,1400(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1400, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r9,1408(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1408, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,1413(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1413, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r7,1404(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1404, ctx.r7.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,1420(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1420, ctx.r9.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,1423(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1423, ctx.r9.u8);
	// stb r9,1426(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1426, ctx.r9.u8);
	// stb r9,1429(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1429, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r4,1396(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1396, ctx.r4.u32);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1412(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1412, ctx.r10.u8);
	// stb r10,1414(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1414, ctx.r10.u8);
	// stb r10,1415(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1415, ctx.r10.u8);
	// stb r10,1416(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1416, ctx.r10.u8);
	// stb r10,1417(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1417, ctx.r10.u8);
	// stb r8,1419(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1419, ctx.r8.u8);
	// stb r7,1418(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1418, ctx.r7.u8);
	// stb r8,1422(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1422, ctx.r8.u8);
	// stb r7,1424(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1424, ctx.r7.u8);
	// stb r8,1425(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1425, ctx.r8.u8);
	// stb r10,1421(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1421, ctx.r10.u8);
	// stb r7,1427(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1427, ctx.r7.u8);
	// stb r8,1428(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1428, ctx.r8.u8);
	// stb r10,1430(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1430, ctx.r10.u8);
	// stb r10,1432(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1432, ctx.r10.u8);
	// stb r8,1431(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1431, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,1433(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1433, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1434(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1434, ctx.r10.u8);
	// addi r7,r8,-31224
	ctx.r7.s64 = ctx.r8.s64 + -31224;
	// stb r10,1435(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1435, ctx.r10.u8);
	// li r8,36
	ctx.r8.s64 = 36;
	// stw r9,1448(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1448, ctx.r9.u32);
	// stw r8,1440(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1440, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,1444(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1444, ctx.r7.u32);
	// addi r9,r11,1433
	ctx.r9.s64 = ctx.r11.s64 + 1433;
	// stb r8,1453(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1453, ctx.r8.u8);
	// addi r9,r11,1473
	ctx.r9.s64 = ctx.r11.s64 + 1473;
	// stw r4,1436(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1436, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1452(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1452, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,1454(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1454, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r9,1458(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1458, ctx.r9.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,1460(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1460, ctx.r9.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,1463(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1463, ctx.r9.u8);
	// stb r9,1466(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1466, ctx.r9.u8);
	// stb r9,1469(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1469, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,1464(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1464, ctx.r7.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,1467(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1467, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,1459(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1459, ctx.r8.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r8,1462(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1462, ctx.r8.u8);
	// stb r8,1465(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1465, ctx.r8.u8);
	// addi r7,r7,-31240
	ctx.r7.s64 = ctx.r7.s64 + -31240;
	// stb r8,1468(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1468, ctx.r8.u8);
	// stb r8,1471(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1471, ctx.r8.u8);
	// li r8,37
	ctx.r8.s64 = 37;
	// stb r10,1455(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1455, ctx.r10.u8);
	// stb r10,1456(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1456, ctx.r10.u8);
	// stb r10,1457(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1457, ctx.r10.u8);
	// stb r10,1461(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1461, ctx.r10.u8);
	// stb r10,1470(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1470, ctx.r10.u8);
	// stb r10,1472(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1472, ctx.r10.u8);
	// stb r10,1473(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1473, ctx.r10.u8);
	// stb r10,1474(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1474, ctx.r10.u8);
	// stb r10,1475(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1475, ctx.r10.u8);
	// stb r9,1493(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1493, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,1480(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1480, ctx.r8.u32);
	// stw r7,1484(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1484, ctx.r7.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,1501(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1501, ctx.r9.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r9,1505(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1505, ctx.r9.u8);
	// addi r9,r11,1513
	ctx.r9.s64 = ctx.r11.s64 + 1513;
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r4,1476(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1476, ctx.r4.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,1492(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1492, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1494(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1494, ctx.r10.u8);
	// stb r10,1495(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1495, ctx.r10.u8);
	// stw r6,1488(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1488, ctx.r6.u32);
	// stb r8,1498(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1498, ctx.r8.u8);
	// stb r10,1497(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1497, ctx.r10.u8);
	// stb r8,1502(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1502, ctx.r8.u8);
	// stb r7,1499(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1499, ctx.r7.u8);
	// stb r6,1500(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1500, ctx.r6.u8);
	// stb r8,1506(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1506, ctx.r8.u8);
	// stb r10,1496(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1496, ctx.r10.u8);
	// stb r7,1503(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1503, ctx.r7.u8);
	// stb r6,1504(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1504, ctx.r6.u8);
	// stb r9,1509(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1509, ctx.r9.u8);
	// stb r8,1510(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1510, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,1511(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1511, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,1507(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1507, ctx.r7.u8);
	// addi r7,r8,-31256
	ctx.r7.s64 = ctx.r8.s64 + -31256;
	// stb r6,1508(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1508, ctx.r6.u8);
	// li r8,38
	ctx.r8.s64 = 38;
	// stb r10,1512(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1512, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1513(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1513, ctx.r10.u8);
	// stb r10,1514(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1514, ctx.r10.u8);
	// stb r10,1515(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1515, ctx.r10.u8);
	// stw r8,1520(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1520, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,1533(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1533, ctx.r9.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,1524(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1524, ctx.r7.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,1546(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1546, ctx.r8.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r6,1528(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1528, ctx.r6.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,1545(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1545, ctx.r9.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,1549(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1549, ctx.r9.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,1543(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1543, ctx.r7.u8);
	// stb r7,1547(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1547, ctx.r7.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r6,1544(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1544, ctx.r6.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r6,1548(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1548, ctx.r6.u8);
	// addi r9,r11,1553
	ctx.r9.s64 = ctx.r11.s64 + 1553;
	// stw r4,1516(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1516, ctx.r4.u32);
	// addi r7,r8,-31272
	ctx.r7.s64 = ctx.r8.s64 + -31272;
	// stb r10,1532(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1532, ctx.r10.u8);
	// addi r9,r11,1593
	ctx.r9.s64 = ctx.r11.s64 + 1593;
	// stb r10,1534(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1534, ctx.r10.u8);
	// li r8,39
	ctx.r8.s64 = 39;
	// stb r10,1535(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1535, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1536(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1536, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,1537(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1537, ctx.r10.u8);
	// stb r10,1538(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1538, ctx.r10.u8);
	// stb r10,1539(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1539, ctx.r10.u8);
	// stb r10,1540(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1540, ctx.r10.u8);
	// stb r10,1541(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1541, ctx.r10.u8);
	// stb r10,1542(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1542, ctx.r10.u8);
	// stb r10,1551(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1551, ctx.r10.u8);
	// stb r10,1550(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1550, ctx.r10.u8);
	// stb r10,1552(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1552, ctx.r10.u8);
	// stb r10,1553(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1553, ctx.r10.u8);
	// stb r10,1554(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1554, ctx.r10.u8);
	// stb r10,1555(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1555, ctx.r10.u8);
	// stw r8,1560(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1560, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r9,1568(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1568, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,1564(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1564, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r8,1573(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1573, ctx.r8.u8);
	// stw r4,1556(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1556, ctx.r4.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,1572(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1572, ctx.r10.u8);
	// stb r10,1574(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1574, ctx.r10.u8);
	// stb r10,1575(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1575, ctx.r10.u8);
	// stb r7,1584(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1584, ctx.r7.u8);
	// stb r10,1576(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1576, ctx.r10.u8);
	// stb r10,1577(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1577, ctx.r10.u8);
	// stb r10,1578(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1578, ctx.r10.u8);
	// stb r7,1587(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1587, ctx.r7.u8);
	// stb r10,1579(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1579, ctx.r10.u8);
	// stb r10,1580(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1580, ctx.r10.u8);
	// stb r10,1581(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1581, ctx.r10.u8);
	// stb r9,1583(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1583, ctx.r9.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,1586(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1586, ctx.r9.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,1589(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1589, ctx.r9.u8);
	// stb r8,1585(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1585, ctx.r8.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,1588(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1588, ctx.r8.u8);
	// addi r7,r7,-31288
	ctx.r7.s64 = ctx.r7.s64 + -31288;
	// stb r10,1582(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1582, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1590(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1590, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1591(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1591, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,1592(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1592, ctx.r10.u8);
	// li r8,40
	ctx.r8.s64 = 40;
	// stb r10,1593(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1593, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,1594(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1594, ctx.r10.u8);
	// stb r10,1595(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1595, ctx.r10.u8);
	// stw r7,1604(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1604, ctx.r7.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r9,1613(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1613, ctx.r9.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,1600(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1600, ctx.r8.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,1625(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1625, ctx.r7.u8);
	// addi r9,r11,1633
	ctx.r9.s64 = ctx.r11.s64 + 1633;
	// stb r7,1628(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1628, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r6,1608(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1608, ctx.r6.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r4,1596(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1596, ctx.r4.u32);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,1623(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1623, ctx.r9.u8);
	// stb r8,1624(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1624, ctx.r8.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r9,1626(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1626, ctx.r9.u8);
	// addi r7,r7,-31304
	ctx.r7.s64 = ctx.r7.s64 + -31304;
	// stb r8,1627(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1627, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,1629(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1629, ctx.r9.u8);
	// li r8,41
	ctx.r8.s64 = 41;
	// stb r10,1612(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1612, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,1614(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1614, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,1615(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1615, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1616(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1616, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,1617(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1617, ctx.r10.u8);
	// stb r10,1618(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1618, ctx.r10.u8);
	// stb r10,1619(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1619, ctx.r10.u8);
	// stb r10,1620(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1620, ctx.r10.u8);
	// stb r10,1621(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1621, ctx.r10.u8);
	// stb r10,1622(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1622, ctx.r10.u8);
	// stb r10,1630(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1630, ctx.r10.u8);
	// stb r10,1631(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1631, ctx.r10.u8);
	// stb r10,1632(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1632, ctx.r10.u8);
	// stb r10,1633(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1633, ctx.r10.u8);
	// stb r10,1634(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1634, ctx.r10.u8);
	// stb r10,1635(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1635, ctx.r10.u8);
	// stw r7,1644(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1644, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,1640(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1640, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,1655(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1655, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,1636(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1636, ctx.r4.u32);
	// stb r10,1652(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1652, ctx.r10.u8);
	// stb r10,1653(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1653, ctx.r10.u8);
	// stb r10,1654(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1654, ctx.r10.u8);
	// stw r6,1648(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1648, ctx.r6.u32);
	// stb r10,1656(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1656, ctx.r10.u8);
	// stb r10,1657(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1657, ctx.r10.u8);
	// stb r10,1658(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1658, ctx.r10.u8);
	// stb r10,1659(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1659, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,1660(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1660, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,1661(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1661, ctx.r10.u8);
	// stb r7,1671(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1671, ctx.r7.u8);
	// addi r9,r11,1673
	ctx.r9.s64 = ctx.r11.s64 + 1673;
	// stb r10,1662(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1662, ctx.r10.u8);
	// addi r7,r8,-31328
	ctx.r7.s64 = ctx.r8.s64 + -31328;
	// stb r10,1663(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1663, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1664(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1664, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1665(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1665, ctx.r10.u8);
	// li r8,42
	ctx.r8.s64 = 42;
	// stb r10,1666(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1666, ctx.r10.u8);
	// stb r10,1667(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1667, ctx.r10.u8);
	// stb r10,1668(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1668, ctx.r10.u8);
	// stb r10,1669(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1669, ctx.r10.u8);
	// stb r10,1670(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1670, ctx.r10.u8);
	// stb r10,1672(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1672, ctx.r10.u8);
	// stb r10,1673(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1673, ctx.r10.u8);
	// stb r10,1674(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1674, ctx.r10.u8);
	// stb r10,1675(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1675, ctx.r10.u8);
	// stw r7,1684(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1684, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r9,1688(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1688, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,1680(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1680, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,1695(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1695, ctx.r7.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r7,1711(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1711, ctx.r7.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stw r4,1676(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1676, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1692(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1692, ctx.r10.u8);
	// addi r7,r8,-31352
	ctx.r7.s64 = ctx.r8.s64 + -31352;
	// stb r10,1693(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1693, ctx.r10.u8);
	// li r8,43
	ctx.r8.s64 = 43;
	// stb r10,1694(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1694, ctx.r10.u8);
	// stb r10,1696(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1696, ctx.r10.u8);
	// stb r10,1697(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1697, ctx.r10.u8);
	// stb r10,1698(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1698, ctx.r10.u8);
	// stb r10,1699(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1699, ctx.r10.u8);
	// stb r10,1700(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1700, ctx.r10.u8);
	// stb r10,1701(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1701, ctx.r10.u8);
	// stb r10,1702(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1702, ctx.r10.u8);
	// stb r10,1703(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1703, ctx.r10.u8);
	// stb r10,1704(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1704, ctx.r10.u8);
	// stb r10,1705(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1705, ctx.r10.u8);
	// stb r10,1706(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1706, ctx.r10.u8);
	// stb r10,1707(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1707, ctx.r10.u8);
	// stb r10,1708(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1708, ctx.r10.u8);
	// stb r10,1709(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1709, ctx.r10.u8);
	// stb r10,1710(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1710, ctx.r10.u8);
	// stb r10,1712(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1712, ctx.r10.u8);
	// stb r10,1713(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1713, ctx.r10.u8);
	// stb r10,1714(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1714, ctx.r10.u8);
	// stb r10,1715(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1715, ctx.r10.u8);
	// stw r9,1728(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1728, ctx.r9.u32);
	// addi r9,r11,1713
	ctx.r9.s64 = ctx.r11.s64 + 1713;
	// addi r9,r11,1753
	ctx.r9.s64 = ctx.r11.s64 + 1753;
	// stw r7,1724(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1724, ctx.r7.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,1720(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1720, ctx.r8.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r4,1716(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1716, ctx.r4.u32);
	// stb r9,1735(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1735, ctx.r9.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,1732(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1732, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,1733(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1733, ctx.r10.u8);
	// stb r10,1734(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1734, ctx.r10.u8);
	// stb r10,1736(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1736, ctx.r10.u8);
	// stb r7,1751(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1751, ctx.r7.u8);
	// stb r10,1737(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1737, ctx.r10.u8);
	// stb r10,1738(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1738, ctx.r10.u8);
	// stb r10,1739(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1739, ctx.r10.u8);
	// stb r10,1740(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1740, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,1741(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1741, ctx.r10.u8);
	// stb r10,1742(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1742, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1743(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1743, ctx.r10.u8);
	// addi r7,r8,-31368
	ctx.r7.s64 = ctx.r8.s64 + -31368;
	// stb r10,1744(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1744, ctx.r10.u8);
	// li r8,44
	ctx.r8.s64 = 44;
	// stb r10,1745(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1745, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,1746(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1746, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1747(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1747, ctx.r10.u8);
	// stb r10,1748(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1748, ctx.r10.u8);
	// stb r10,1749(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1749, ctx.r10.u8);
	// stb r10,1750(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1750, ctx.r10.u8);
	// stb r10,1752(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1752, ctx.r10.u8);
	// stb r10,1753(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1753, ctx.r10.u8);
	// stb r10,1754(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1754, ctx.r10.u8);
	// stb r10,1755(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1755, ctx.r10.u8);
	// stw r7,1764(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1764, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,1760(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1760, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,1775(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1775, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,1781(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1781, ctx.r9.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stw r4,1756(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1756, ctx.r4.u32);
	// stb r7,1790(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1790, ctx.r7.u8);
	// addi r9,r11,1793
	ctx.r9.s64 = ctx.r11.s64 + 1793;
	// stb r10,1772(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1772, ctx.r10.u8);
	// addi r7,r8,-31384
	ctx.r7.s64 = ctx.r8.s64 + -31384;
	// stb r10,1773(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1773, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,1774(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1774, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1776(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1776, ctx.r10.u8);
	// li r8,45
	ctx.r8.s64 = 45;
	// stw r6,1768(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1768, ctx.r6.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,1777(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1777, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1778(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1778, ctx.r10.u8);
	// stb r10,1779(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1779, ctx.r10.u8);
	// stb r10,1780(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1780, ctx.r10.u8);
	// stb r10,1782(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1782, ctx.r10.u8);
	// stb r10,1783(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1783, ctx.r10.u8);
	// stb r10,1784(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1784, ctx.r10.u8);
	// stb r10,1785(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1785, ctx.r10.u8);
	// stb r10,1786(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1786, ctx.r10.u8);
	// stb r10,1787(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1787, ctx.r10.u8);
	// stb r10,1788(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1788, ctx.r10.u8);
	// stb r10,1789(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1789, ctx.r10.u8);
	// stb r10,1791(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1791, ctx.r10.u8);
	// stb r10,1792(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1792, ctx.r10.u8);
	// stb r10,1793(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1793, ctx.r10.u8);
	// stb r10,1794(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1794, ctx.r10.u8);
	// stb r10,1795(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1795, ctx.r10.u8);
	// stw r7,1804(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1804, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,1800(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1800, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,1815(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1815, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,1796(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1796, ctx.r4.u32);
	// stb r10,1812(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1812, ctx.r10.u8);
	// stb r10,1813(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1813, ctx.r10.u8);
	// stb r10,1814(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1814, ctx.r10.u8);
	// stb r10,1816(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1816, ctx.r10.u8);
	// stb r10,1817(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1817, ctx.r10.u8);
	// stb r10,1818(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1818, ctx.r10.u8);
	// stb r10,1819(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1819, ctx.r10.u8);
	// stw r6,1808(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1808, ctx.r6.u32);
	// stb r10,1820(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1820, ctx.r10.u8);
	// stb r9,1821(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1821, ctx.r9.u8);
	// stb r10,1822(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1822, ctx.r10.u8);
	// stb r10,1823(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1823, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,1824(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1824, ctx.r10.u8);
	// stb r10,1825(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1825, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,1830(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1830, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,1826(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1826, ctx.r10.u8);
	// addi r9,r11,1833
	ctx.r9.s64 = ctx.r11.s64 + 1833;
	// stb r10,1827(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1827, ctx.r10.u8);
	// addi r7,r8,-31404
	ctx.r7.s64 = ctx.r8.s64 + -31404;
	// stb r10,1828(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1828, ctx.r10.u8);
	// li r8,46
	ctx.r8.s64 = 46;
	// stb r10,1829(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1829, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1831(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1831, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1832(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1832, ctx.r10.u8);
	// stb r10,1833(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1833, ctx.r10.u8);
	// stb r10,1834(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1834, ctx.r10.u8);
	// stb r10,1835(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1835, ctx.r10.u8);
	// stw r8,1840(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1840, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,1844(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1844, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r9,1848(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1848, ctx.r9.u32);
	// stb r8,1861(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1861, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,1855(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1855, ctx.r7.u8);
	// stw r4,1836(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1836, ctx.r4.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,1870(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1870, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,1852(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1852, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1853(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1853, ctx.r10.u8);
	// addi r7,r8,-31424
	ctx.r7.s64 = ctx.r8.s64 + -31424;
	// stb r10,1854(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1854, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1856(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1856, ctx.r10.u8);
	// li r8,47
	ctx.r8.s64 = 47;
	// stb r10,1857(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1857, ctx.r10.u8);
	// stb r10,1858(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1858, ctx.r10.u8);
	// stb r10,1859(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1859, ctx.r10.u8);
	// stb r10,1860(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1860, ctx.r10.u8);
	// stb r10,1862(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1862, ctx.r10.u8);
	// stb r10,1863(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1863, ctx.r10.u8);
	// stb r10,1864(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1864, ctx.r10.u8);
	// stb r10,1865(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1865, ctx.r10.u8);
	// stb r10,1866(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1866, ctx.r10.u8);
	// stb r10,1867(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1867, ctx.r10.u8);
	// stb r10,1868(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1868, ctx.r10.u8);
	// stb r10,1869(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1869, ctx.r10.u8);
	// stb r10,1871(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1871, ctx.r10.u8);
	// stb r10,1872(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1872, ctx.r10.u8);
	// stb r10,1873(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1873, ctx.r10.u8);
	// stb r10,1874(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1874, ctx.r10.u8);
	// stb r10,1875(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1875, ctx.r10.u8);
	// stw r9,1888(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1888, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,1884(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1884, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// addi r9,r11,1873
	ctx.r9.s64 = ctx.r11.s64 + 1873;
	// stw r8,1880(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1880, ctx.r8.u32);
	// addi r9,r11,1913
	ctx.r9.s64 = ctx.r11.s64 + 1913;
	// stw r4,1876(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1876, ctx.r4.u32);
	// stb r10,1892(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1892, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,1895(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1895, ctx.r7.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,1893(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1893, ctx.r10.u8);
	// stb r10,1894(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1894, ctx.r10.u8);
	// stb r10,1896(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1896, ctx.r10.u8);
	// stb r10,1897(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1897, ctx.r10.u8);
	// stb r10,1898(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1898, ctx.r10.u8);
	// stb r10,1899(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1899, ctx.r10.u8);
	// stb r10,1900(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1900, ctx.r10.u8);
	// stb r10,1902(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1902, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,1901(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1901, ctx.r7.u8);
	// stb r10,1903(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1903, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,1910(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1910, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,1904(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1904, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,1905(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1905, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1906(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1906, ctx.r10.u8);
	// addi r7,r8,-31444
	ctx.r7.s64 = ctx.r8.s64 + -31444;
	// stb r10,1907(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1907, ctx.r10.u8);
	// li r8,48
	ctx.r8.s64 = 48;
	// stb r10,1908(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1908, ctx.r10.u8);
	// stb r10,1909(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1909, ctx.r10.u8);
	// stb r10,1911(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1911, ctx.r10.u8);
	// stb r10,1912(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1912, ctx.r10.u8);
	// stb r10,1913(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1913, ctx.r10.u8);
	// stb r10,1914(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1914, ctx.r10.u8);
	// stb r10,1915(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1915, ctx.r10.u8);
	// stb r9,1941(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1941, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,1924(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1924, ctx.r7.u32);
	// addi r9,r11,1953
	ctx.r9.s64 = ctx.r11.s64 + 1953;
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,1920(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1920, ctx.r8.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r6,1928(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1928, ctx.r6.u32);
	// stb r7,1935(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1935, ctx.r7.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,1950(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1950, ctx.r9.u8);
	// li r8,49
	ctx.r8.s64 = 49;
	// stw r4,1916(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1916, ctx.r4.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,1932(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1932, ctx.r10.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r10,1933(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1933, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1934(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1934, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,1936(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1936, ctx.r10.u8);
	// addi r7,r7,-31464
	ctx.r7.s64 = ctx.r7.s64 + -31464;
	// stb r10,1937(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1937, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,1938(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1938, ctx.r10.u8);
	// stb r10,1939(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1939, ctx.r10.u8);
	// stb r10,1940(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1940, ctx.r10.u8);
	// stb r10,1942(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1942, ctx.r10.u8);
	// stb r10,1943(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1943, ctx.r10.u8);
	// stb r10,1944(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1944, ctx.r10.u8);
	// stb r10,1945(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1945, ctx.r10.u8);
	// stb r10,1946(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1946, ctx.r10.u8);
	// stb r10,1948(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1948, ctx.r10.u8);
	// stb r10,1947(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1947, ctx.r10.u8);
	// stb r10,1949(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1949, ctx.r10.u8);
	// stb r10,1951(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1951, ctx.r10.u8);
	// stb r10,1952(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1952, ctx.r10.u8);
	// stb r10,1953(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1953, ctx.r10.u8);
	// stb r10,1954(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1954, ctx.r10.u8);
	// stb r10,1955(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1955, ctx.r10.u8);
	// stw r8,1960(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1960, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r9,1968(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1968, ctx.r9.u32);
	// stw r4,1956(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1956, ctx.r4.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,1981(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1981, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,1972(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1972, ctx.r10.u8);
	// stb r10,1974(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1974, ctx.r10.u8);
	// stb r10,1973(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1973, ctx.r10.u8);
	// stb r10,1976(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1976, ctx.r10.u8);
	// stb r10,1977(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1977, ctx.r10.u8);
	// stb r10,1978(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1978, ctx.r10.u8);
	// stb r10,1979(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1979, ctx.r10.u8);
	// stb r10,1980(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1980, ctx.r10.u8);
	// stb r10,1982(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1982, ctx.r10.u8);
	// stw r7,1964(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1964, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,1983(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1983, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,1984(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1984, ctx.r10.u8);
	// stb r7,1975(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1975, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r8,1990(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1990, ctx.r8.u8);
	// li r8,50
	ctx.r8.s64 = 50;
	// stb r10,1985(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1985, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,1986(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1986, ctx.r10.u8);
	// addi r9,r11,1993
	ctx.r9.s64 = ctx.r11.s64 + 1993;
	// stb r10,1988(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1988, ctx.r10.u8);
	// addi r9,r11,2033
	ctx.r9.s64 = ctx.r11.s64 + 2033;
	// stb r10,1989(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1989, ctx.r10.u8);
	// addi r9,r7,-31480
	ctx.r9.s64 = ctx.r7.s64 + -31480;
	// stb r10,1987(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1987, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,1991(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1991, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,1992(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1992, ctx.r10.u8);
	// stb r10,1993(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1993, ctx.r10.u8);
	// stb r10,1994(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1994, ctx.r10.u8);
	// stb r10,1995(r11)
	PPC_STORE_U8(ctx.r11.u32 + 1995, ctx.r10.u8);
	// stw r8,2000(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2000, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,2015(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2015, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stw r8,2008(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2008, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r9,2004(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2004, ctx.r9.u32);
	// stw r4,1996(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1996, ctx.r4.u32);
	// addi r7,r7,-31496
	ctx.r7.s64 = ctx.r7.s64 + -31496;
	// stb r8,2021(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2021, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,2012(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2012, ctx.r10.u8);
	// stb r10,2013(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2013, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r8,2030(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2030, ctx.r8.u8);
	// li r8,51
	ctx.r8.s64 = 51;
	// stb r10,2014(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2014, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2016(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2016, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2017(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2017, ctx.r10.u8);
	// addi r9,r11,2073
	ctx.r9.s64 = ctx.r11.s64 + 2073;
	// stb r10,2018(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2018, ctx.r10.u8);
	// stb r10,2019(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2019, ctx.r10.u8);
	// stb r10,2020(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2020, ctx.r10.u8);
	// stb r10,2022(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2022, ctx.r10.u8);
	// stb r10,2023(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2023, ctx.r10.u8);
	// stb r10,2024(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2024, ctx.r10.u8);
	// stb r10,2025(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2025, ctx.r10.u8);
	// stb r10,2026(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2026, ctx.r10.u8);
	// stb r10,2027(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2027, ctx.r10.u8);
	// stb r10,2028(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2028, ctx.r10.u8);
	// stb r10,2029(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2029, ctx.r10.u8);
	// stb r10,2031(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2031, ctx.r10.u8);
	// stb r10,2032(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2032, ctx.r10.u8);
	// stb r10,2033(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2033, ctx.r10.u8);
	// stb r10,2034(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2034, ctx.r10.u8);
	// stb r10,2035(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2035, ctx.r10.u8);
	// stw r7,2044(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2044, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2040(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2040, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,2055(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2055, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,2036(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2036, ctx.r4.u32);
	// stb r10,2052(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2052, ctx.r10.u8);
	// stb r10,2053(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2053, ctx.r10.u8);
	// stb r10,2054(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2054, ctx.r10.u8);
	// stb r10,2056(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2056, ctx.r10.u8);
	// stb r10,2057(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2057, ctx.r10.u8);
	// stb r10,2058(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2058, ctx.r10.u8);
	// stb r10,2060(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2060, ctx.r10.u8);
	// stb r10,2059(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2059, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r6,2048(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2048, ctx.r6.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2062(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2062, ctx.r10.u8);
	// stb r8,2070(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2070, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,2061(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2061, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2063(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2063, ctx.r10.u8);
	// addi r7,r8,-31512
	ctx.r7.s64 = ctx.r8.s64 + -31512;
	// stb r10,2064(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2064, ctx.r10.u8);
	// li r8,52
	ctx.r8.s64 = 52;
	// stb r10,2065(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2065, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2066(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2066, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2067(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2067, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2068(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2068, ctx.r10.u8);
	// stb r10,2069(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2069, ctx.r10.u8);
	// stb r10,2071(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2071, ctx.r10.u8);
	// stb r10,2072(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2072, ctx.r10.u8);
	// stb r10,2073(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2073, ctx.r10.u8);
	// stb r10,2074(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2074, ctx.r10.u8);
	// stb r10,2075(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2075, ctx.r10.u8);
	// stw r8,2080(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2080, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,2084(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2084, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r9,2101(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2101, ctx.r9.u8);
	// stb r8,2110(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2110, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,2095(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2095, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r6,2088(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2088, ctx.r6.u32);
	// addi r7,r8,-31532
	ctx.r7.s64 = ctx.r8.s64 + -31532;
	// stw r4,2076(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2076, ctx.r4.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2092(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2092, ctx.r10.u8);
	// addi r9,r11,2113
	ctx.r9.s64 = ctx.r11.s64 + 2113;
	// stb r10,2093(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2093, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2094(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2094, ctx.r10.u8);
	// li r8,53
	ctx.r8.s64 = 53;
	// stb r10,2096(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2096, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2097(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2097, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,2098(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2098, ctx.r10.u8);
	// stb r10,2099(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2099, ctx.r10.u8);
	// stb r10,2100(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2100, ctx.r10.u8);
	// stb r10,2102(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2102, ctx.r10.u8);
	// stb r10,2103(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2103, ctx.r10.u8);
	// stb r10,2104(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2104, ctx.r10.u8);
	// stb r10,2106(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2106, ctx.r10.u8);
	// stb r10,2107(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2107, ctx.r10.u8);
	// stb r10,2108(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2108, ctx.r10.u8);
	// stb r10,2105(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2105, ctx.r10.u8);
	// stb r10,2111(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2111, ctx.r10.u8);
	// stb r10,2109(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2109, ctx.r10.u8);
	// stb r10,2112(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2112, ctx.r10.u8);
	// stb r10,2113(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2113, ctx.r10.u8);
	// stb r10,2114(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2114, ctx.r10.u8);
	// stb r10,2115(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2115, ctx.r10.u8);
	// stw r7,2124(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2124, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2120(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2120, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r9,2128(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2128, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r4,2116(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2116, ctx.r4.u32);
	// stb r10,2132(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2132, ctx.r10.u8);
	// stb r10,2133(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2133, ctx.r10.u8);
	// stb r10,2134(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2134, ctx.r10.u8);
	// stb r10,2136(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2136, ctx.r10.u8);
	// stb r7,2135(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2135, ctx.r7.u8);
	// stb r10,2137(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2137, ctx.r10.u8);
	// stb r10,2138(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2138, ctx.r10.u8);
	// stb r10,2139(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2139, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2140(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2140, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2141(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2141, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,2142(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2142, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,2143(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2143, ctx.r10.u8);
	// addi r7,r8,-31552
	ctx.r7.s64 = ctx.r8.s64 + -31552;
	// stb r10,2144(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2144, ctx.r10.u8);
	// li r8,54
	ctx.r8.s64 = 54;
	// stb r10,2145(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2145, ctx.r10.u8);
	// stb r10,2146(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2146, ctx.r10.u8);
	// stb r10,2147(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2147, ctx.r10.u8);
	// stb r10,2148(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2148, ctx.r10.u8);
	// stb r10,2149(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2149, ctx.r10.u8);
	// stb r10,2150(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2150, ctx.r10.u8);
	// stb r10,2151(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2151, ctx.r10.u8);
	// stb r10,2152(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2152, ctx.r10.u8);
	// stb r10,2153(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2153, ctx.r10.u8);
	// stb r10,2154(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2154, ctx.r10.u8);
	// stb r10,2155(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2155, ctx.r10.u8);
	// stw r9,2168(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2168, ctx.r9.u32);
	// addi r9,r11,2153
	ctx.r9.s64 = ctx.r11.s64 + 2153;
	// addi r9,r11,2193
	ctx.r9.s64 = ctx.r11.s64 + 2193;
	// stw r7,2164(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2164, ctx.r7.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,2160(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2160, ctx.r8.u32);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stw r4,2156(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2156, ctx.r4.u32);
	// stb r9,2175(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2175, ctx.r9.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,2172(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2172, ctx.r10.u8);
	// addi r7,r7,-31564
	ctx.r7.s64 = ctx.r7.s64 + -31564;
	// stb r10,2173(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2173, ctx.r10.u8);
	// li r8,55
	ctx.r8.s64 = 55;
	// stb r10,2174(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2174, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2176(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2176, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2177(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2177, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2178(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2178, ctx.r10.u8);
	// stb r10,2179(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2179, ctx.r10.u8);
	// stb r10,2180(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2180, ctx.r10.u8);
	// stb r10,2181(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2181, ctx.r10.u8);
	// stb r10,2182(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2182, ctx.r10.u8);
	// stb r10,2183(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2183, ctx.r10.u8);
	// stb r10,2184(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2184, ctx.r10.u8);
	// stb r10,2185(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2185, ctx.r10.u8);
	// stb r10,2186(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2186, ctx.r10.u8);
	// stb r10,2187(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2187, ctx.r10.u8);
	// stb r10,2188(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2188, ctx.r10.u8);
	// stb r10,2189(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2189, ctx.r10.u8);
	// stb r10,2190(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2190, ctx.r10.u8);
	// stb r10,2191(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2191, ctx.r10.u8);
	// stb r10,2192(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2192, ctx.r10.u8);
	// stb r10,2193(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2193, ctx.r10.u8);
	// stb r10,2194(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2194, ctx.r10.u8);
	// stb r10,2195(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2195, ctx.r10.u8);
	// stw r7,2204(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2204, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2200(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2200, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,2215(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2215, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,2196(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2196, ctx.r4.u32);
	// stb r10,2212(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2212, ctx.r10.u8);
	// stw r6,2208(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2208, ctx.r6.u32);
	// stb r10,2213(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2213, ctx.r10.u8);
	// stb r10,2214(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2214, ctx.r10.u8);
	// stb r10,2216(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2216, ctx.r10.u8);
	// stb r10,2217(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2217, ctx.r10.u8);
	// stb r10,2218(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2218, ctx.r10.u8);
	// stb r10,2219(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2219, ctx.r10.u8);
	// stb r10,2220(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2220, ctx.r10.u8);
	// stb r10,2221(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2221, ctx.r10.u8);
	// stb r10,2222(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2222, ctx.r10.u8);
	// addi r9,r11,2233
	ctx.r9.s64 = ctx.r11.s64 + 2233;
	// stb r10,2223(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2223, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2224(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2224, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2225(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2225, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,2226(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2226, ctx.r10.u8);
	// stb r9,2232(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2232, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2227(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2227, ctx.r10.u8);
	// addi r7,r8,-31584
	ctx.r7.s64 = ctx.r8.s64 + -31584;
	// stb r10,2228(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2228, ctx.r10.u8);
	// li r8,56
	ctx.r8.s64 = 56;
	// stb r10,2229(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2229, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2230(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2230, ctx.r10.u8);
	// addi r9,r11,2273
	ctx.r9.s64 = ctx.r11.s64 + 2273;
	// stb r10,2231(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2231, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2233(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2233, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2234(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2234, ctx.r10.u8);
	// stb r10,2235(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2235, ctx.r10.u8);
	// stw r7,2244(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2244, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2240(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2240, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,2255(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2255, ctx.r7.u8);
	// stw r4,2236(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2236, ctx.r4.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,2252(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2252, ctx.r10.u8);
	// addi r7,r8,-31604
	ctx.r7.s64 = ctx.r8.s64 + -31604;
	// stb r10,2253(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2253, ctx.r10.u8);
	// li r8,57
	ctx.r8.s64 = 57;
	// stb r10,2254(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2254, ctx.r10.u8);
	// stb r10,2256(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2256, ctx.r10.u8);
	// stb r10,2257(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2257, ctx.r10.u8);
	// stb r10,2258(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2258, ctx.r10.u8);
	// stb r10,2259(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2259, ctx.r10.u8);
	// stb r10,2260(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2260, ctx.r10.u8);
	// stw r6,2248(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2248, ctx.r6.u32);
	// stb r10,2261(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2261, ctx.r10.u8);
	// stb r10,2262(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2262, ctx.r10.u8);
	// stb r10,2263(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2263, ctx.r10.u8);
	// stb r10,2264(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2264, ctx.r10.u8);
	// stb r10,2266(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2266, ctx.r10.u8);
	// stb r10,2265(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2265, ctx.r10.u8);
	// stb r10,2267(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2267, ctx.r10.u8);
	// stb r10,2268(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2268, ctx.r10.u8);
	// stb r10,2270(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2270, ctx.r10.u8);
	// stb r10,2269(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2269, ctx.r10.u8);
	// stb r10,2271(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2271, ctx.r10.u8);
	// stb r6,2272(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2272, ctx.r6.u8);
	// stb r10,2273(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2273, ctx.r10.u8);
	// stb r10,2274(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2274, ctx.r10.u8);
	// stb r10,2275(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2275, ctx.r10.u8);
	// stw r7,2284(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2284, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2280(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2280, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,2295(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2295, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,2276(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2276, ctx.r4.u32);
	// stb r10,2292(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2292, ctx.r10.u8);
	// stb r10,2293(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2293, ctx.r10.u8);
	// stb r10,2294(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2294, ctx.r10.u8);
	// stb r10,2296(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2296, ctx.r10.u8);
	// stb r10,2297(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2297, ctx.r10.u8);
	// stb r10,2298(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2298, ctx.r10.u8);
	// stb r10,2299(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2299, ctx.r10.u8);
	// stb r10,2300(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2300, ctx.r10.u8);
	// stw r6,2288(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2288, ctx.r6.u32);
	// stb r10,2301(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2301, ctx.r10.u8);
	// stb r10,2302(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2302, ctx.r10.u8);
	// stb r10,2303(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2303, ctx.r10.u8);
	// stb r10,2304(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2304, ctx.r10.u8);
	// stb r6,2312(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2312, ctx.r6.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,2305(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2305, ctx.r10.u8);
	// stb r10,2306(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2306, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2307(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2307, ctx.r10.u8);
	// addi r7,r8,-31624
	ctx.r7.s64 = ctx.r8.s64 + -31624;
	// stb r10,2308(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2308, ctx.r10.u8);
	// li r8,58
	ctx.r8.s64 = 58;
	// stb r10,2310(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2310, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2309(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2309, ctx.r10.u8);
	// stb r10,2311(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2311, ctx.r10.u8);
	// stb r10,2313(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2313, ctx.r10.u8);
	// stb r10,2314(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2314, ctx.r10.u8);
	// stb r10,2315(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2315, ctx.r10.u8);
	// stw r7,2324(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2324, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2320(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2320, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r7,2335(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2335, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stw r9,2328(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2328, ctx.r9.u32);
	// stb r8,2352(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2352, ctx.r8.u8);
	// li r8,59
	ctx.r8.s64 = 59;
	// stw r4,2316(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2316, ctx.r4.u32);
	// addi r7,r7,-31644
	ctx.r7.s64 = ctx.r7.s64 + -31644;
	// stb r10,2332(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2332, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2333(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2333, ctx.r10.u8);
	// addi r9,r11,2313
	ctx.r9.s64 = ctx.r11.s64 + 2313;
	// stb r10,2334(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2334, ctx.r10.u8);
	// addi r9,r11,2353
	ctx.r9.s64 = ctx.r11.s64 + 2353;
	// stb r10,2336(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2336, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2337(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2337, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2338(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2338, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2339(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2339, ctx.r10.u8);
	// stb r10,2340(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2340, ctx.r10.u8);
	// stb r10,2341(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2341, ctx.r10.u8);
	// stb r10,2342(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2342, ctx.r10.u8);
	// stb r10,2343(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2343, ctx.r10.u8);
	// stb r10,2344(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2344, ctx.r10.u8);
	// stb r10,2345(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2345, ctx.r10.u8);
	// stb r10,2346(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2346, ctx.r10.u8);
	// stb r10,2347(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2347, ctx.r10.u8);
	// stb r10,2348(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2348, ctx.r10.u8);
	// stb r10,2349(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2349, ctx.r10.u8);
	// stb r10,2350(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2350, ctx.r10.u8);
	// stb r10,2351(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2351, ctx.r10.u8);
	// stb r10,2353(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2353, ctx.r10.u8);
	// stb r10,2354(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2354, ctx.r10.u8);
	// stb r10,2355(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2355, ctx.r10.u8);
	// stw r7,2364(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2364, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2360(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2360, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,2375(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2375, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,2356(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2356, ctx.r4.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,2372(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2372, ctx.r10.u8);
	// stb r10,2373(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2373, ctx.r10.u8);
	// stb r10,2374(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2374, ctx.r10.u8);
	// stb r10,2376(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2376, ctx.r10.u8);
	// stb r10,2377(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2377, ctx.r10.u8);
	// stb r10,2378(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2378, ctx.r10.u8);
	// stw r6,2368(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2368, ctx.r6.u32);
	// stb r10,2379(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2379, ctx.r10.u8);
	// stb r10,2380(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2380, ctx.r10.u8);
	// stb r10,2381(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2381, ctx.r10.u8);
	// stb r10,2382(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2382, ctx.r10.u8);
	// stb r10,2383(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2383, ctx.r10.u8);
	// stb r10,2384(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2384, ctx.r10.u8);
	// stb r10,2385(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2385, ctx.r10.u8);
	// stb r10,2386(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2386, ctx.r10.u8);
	// stb r10,2388(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2388, ctx.r10.u8);
	// stb r8,2392(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2392, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,2389(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2389, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2390(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2390, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2387(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2387, ctx.r10.u8);
	// addi r7,r8,-31668
	ctx.r7.s64 = ctx.r8.s64 + -31668;
	// stb r10,2391(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2391, ctx.r10.u8);
	// li r8,60
	ctx.r8.s64 = 60;
	// stb r10,2393(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2393, ctx.r10.u8);
	// stb r10,2394(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2394, ctx.r10.u8);
	// stb r10,2395(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2395, ctx.r10.u8);
	// stw r9,2408(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2408, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,2404(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2404, ctx.r7.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2400(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2400, ctx.r8.u32);
	// stb r9,2432(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2432, ctx.r9.u8);
	// addi r9,r11,2393
	ctx.r9.s64 = ctx.r11.s64 + 2393;
	// stb r7,2415(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2415, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stw r4,2396(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2396, ctx.r4.u32);
	// addi r9,r11,2433
	ctx.r9.s64 = ctx.r11.s64 + 2433;
	// stb r10,2412(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2412, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,2414(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2414, ctx.r10.u8);
	// addi r9,r11,2473
	ctx.r9.s64 = ctx.r11.s64 + 2473;
	// stb r10,2413(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2413, ctx.r10.u8);
	// li r9,61
	ctx.r9.s64 = 61;
	// stb r10,2416(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2416, ctx.r10.u8);
	// mr r8,r4
	ctx.r8.u64 = ctx.r4.u64;
	// stb r10,2417(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2417, ctx.r10.u8);
	// addi r8,r7,-31688
	ctx.r8.s64 = ctx.r7.s64 + -31688;
	// stb r10,2418(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2418, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,2419(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2419, ctx.r10.u8);
	// stb r10,2420(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2420, ctx.r10.u8);
	// stb r10,2421(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2421, ctx.r10.u8);
	// stb r10,2422(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2422, ctx.r10.u8);
	// stb r10,2423(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2423, ctx.r10.u8);
	// stb r10,2424(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2424, ctx.r10.u8);
	// stb r10,2425(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2425, ctx.r10.u8);
	// stb r10,2426(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2426, ctx.r10.u8);
	// stb r10,2427(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2427, ctx.r10.u8);
	// stb r10,2428(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2428, ctx.r10.u8);
	// stb r10,2429(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2429, ctx.r10.u8);
	// stb r10,2430(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2430, ctx.r10.u8);
	// stb r10,2431(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2431, ctx.r10.u8);
	// stb r10,2433(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2433, ctx.r10.u8);
	// stb r10,2434(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2434, ctx.r10.u8);
	// stb r10,2435(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2435, ctx.r10.u8);
	// stw r9,2440(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2440, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,2444(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2444, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,2436(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2436, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2452(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2452, ctx.r10.u8);
	// stw r7,2448(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2448, ctx.r7.u32);
	// stb r10,2453(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2453, ctx.r10.u8);
	// stb r10,2454(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2454, ctx.r10.u8);
	// stb r10,2456(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2456, ctx.r10.u8);
	// stb r7,2455(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2455, ctx.r7.u8);
	// stb r10,2457(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2457, ctx.r10.u8);
	// stb r10,2458(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2458, ctx.r10.u8);
	// stb r10,2459(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2459, ctx.r10.u8);
	// stb r10,2460(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2460, ctx.r10.u8);
	// stb r10,2461(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2461, ctx.r10.u8);
	// stb r10,2462(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2462, ctx.r10.u8);
	// stb r10,2463(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2463, ctx.r10.u8);
	// stb r10,2464(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2464, ctx.r10.u8);
	// stb r10,2465(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2465, ctx.r10.u8);
	// stb r10,2466(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2466, ctx.r10.u8);
	// stb r10,2467(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2467, ctx.r10.u8);
	// stb r10,2468(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2468, ctx.r10.u8);
	// stb r10,2469(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2469, ctx.r10.u8);
	// stb r10,2470(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2470, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,2472(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2472, ctx.r9.u8);
	// stb r10,2471(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2471, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2473(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2473, ctx.r10.u8);
	// addi r7,r8,-31708
	ctx.r7.s64 = ctx.r8.s64 + -31708;
	// stb r10,2474(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2474, ctx.r10.u8);
	// li r8,62
	ctx.r8.s64 = 62;
	// stb r10,2475(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2475, ctx.r10.u8);
	// stw r7,2484(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2484, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2480(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2480, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,2495(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2495, ctx.r7.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r6,2488(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2488, ctx.r6.u32);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r8,2512(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2512, ctx.r8.u8);
	// stw r4,2476(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2476, ctx.r4.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2492(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2492, ctx.r10.u8);
	// addi r7,r7,-31720
	ctx.r7.s64 = ctx.r7.s64 + -31720;
	// stb r10,2493(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2493, ctx.r10.u8);
	// li r8,63
	ctx.r8.s64 = 63;
	// stb r10,2494(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2494, ctx.r10.u8);
	// addi r9,r11,2513
	ctx.r9.s64 = ctx.r11.s64 + 2513;
	// stb r10,2496(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2496, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2497(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2497, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2498(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2498, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2500(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2500, ctx.r10.u8);
	// addi r9,r11,2553
	ctx.r9.s64 = ctx.r11.s64 + 2553;
	// stb r10,2499(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2499, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2501(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2501, ctx.r10.u8);
	// stb r10,2502(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2502, ctx.r10.u8);
	// stb r10,2503(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2503, ctx.r10.u8);
	// stb r10,2504(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2504, ctx.r10.u8);
	// stb r10,2505(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2505, ctx.r10.u8);
	// stb r10,2506(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2506, ctx.r10.u8);
	// stb r10,2507(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2507, ctx.r10.u8);
	// stb r10,2508(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2508, ctx.r10.u8);
	// stb r10,2509(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2509, ctx.r10.u8);
	// stb r10,2510(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2510, ctx.r10.u8);
	// stb r10,2511(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2511, ctx.r10.u8);
	// stb r10,2513(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2513, ctx.r10.u8);
	// stb r10,2514(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2514, ctx.r10.u8);
	// stb r10,2515(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2515, ctx.r10.u8);
	// stw r7,2524(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2524, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2520(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2520, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,2535(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2535, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r6,2528(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2528, ctx.r6.u32);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stw r4,2516(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2516, ctx.r4.u32);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,2532(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2532, ctx.r10.u8);
	// stb r10,2533(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2533, ctx.r10.u8);
	// stb r10,2534(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2534, ctx.r10.u8);
	// stb r10,2536(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2536, ctx.r10.u8);
	// stb r10,2537(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2537, ctx.r10.u8);
	// stb r10,2538(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2538, ctx.r10.u8);
	// stb r10,2539(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2539, ctx.r10.u8);
	// stb r10,2540(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2540, ctx.r10.u8);
	// stb r10,2541(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2541, ctx.r10.u8);
	// stb r10,2542(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2542, ctx.r10.u8);
	// stb r10,2543(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2543, ctx.r10.u8);
	// stb r10,2544(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2544, ctx.r10.u8);
	// stb r10,2546(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2546, ctx.r10.u8);
	// stb r10,2545(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2545, ctx.r10.u8);
	// stb r10,2547(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2547, ctx.r10.u8);
	// stb r10,2548(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2548, ctx.r10.u8);
	// stb r10,2550(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2550, ctx.r10.u8);
	// stb r10,2549(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2549, ctx.r10.u8);
	// stb r9,2552(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2552, ctx.r9.u8);
	// addi r7,r8,-31732
	ctx.r7.s64 = ctx.r8.s64 + -31732;
	// stb r10,2551(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2551, ctx.r10.u8);
	// li r8,64
	ctx.r8.s64 = 64;
	// stb r10,2553(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2553, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,2554(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2554, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2555(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2555, ctx.r10.u8);
	// stw r7,2564(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2564, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2560(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2560, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,2575(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2575, ctx.r7.u8);
	// stw r4,2556(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2556, ctx.r4.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,2572(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2572, ctx.r10.u8);
	// addi r7,r8,-31748
	ctx.r7.s64 = ctx.r8.s64 + -31748;
	// stb r10,2574(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2574, ctx.r10.u8);
	// li r8,65
	ctx.r8.s64 = 65;
	// stb r10,2573(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2573, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2576(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2576, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2577(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2577, ctx.r10.u8);
	// addi r9,r11,2593
	ctx.r9.s64 = ctx.r11.s64 + 2593;
	// stb r10,2578(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2578, ctx.r10.u8);
	// addi r9,r11,2633
	ctx.r9.s64 = ctx.r11.s64 + 2633;
	// stb r10,2579(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2579, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2580(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2580, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r6,2568(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2568, ctx.r6.u32);
	// stb r10,2581(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2581, ctx.r10.u8);
	// stb r10,2582(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2582, ctx.r10.u8);
	// stb r10,2583(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2583, ctx.r10.u8);
	// stb r10,2584(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2584, ctx.r10.u8);
	// stb r6,2592(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2592, ctx.r6.u8);
	// stb r10,2585(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2585, ctx.r10.u8);
	// stb r10,2586(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2586, ctx.r10.u8);
	// stb r10,2587(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2587, ctx.r10.u8);
	// stb r10,2588(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2588, ctx.r10.u8);
	// stb r10,2590(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2590, ctx.r10.u8);
	// stb r10,2589(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2589, ctx.r10.u8);
	// stb r10,2591(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2591, ctx.r10.u8);
	// stb r10,2593(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2593, ctx.r10.u8);
	// stb r10,2594(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2594, ctx.r10.u8);
	// stb r10,2595(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2595, ctx.r10.u8);
	// stw r8,2600(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2600, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r9,2632(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2632, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r8,2615(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2615, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,2596(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2596, ctx.r4.u32);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stw r7,2604(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2604, ctx.r7.u32);
	// stw r6,2608(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2608, ctx.r6.u32);
	// stb r10,2612(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2612, ctx.r10.u8);
	// stb r10,2613(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2613, ctx.r10.u8);
	// stb r10,2614(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2614, ctx.r10.u8);
	// stb r10,2616(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2616, ctx.r10.u8);
	// stb r10,2617(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2617, ctx.r10.u8);
	// stb r10,2618(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2618, ctx.r10.u8);
	// stb r10,2619(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2619, ctx.r10.u8);
	// stb r10,2620(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2620, ctx.r10.u8);
	// stb r10,2621(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2621, ctx.r10.u8);
	// stb r10,2622(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2622, ctx.r10.u8);
	// stb r10,2623(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2623, ctx.r10.u8);
	// stb r10,2624(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2624, ctx.r10.u8);
	// stb r10,2625(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2625, ctx.r10.u8);
	// stb r10,2626(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2626, ctx.r10.u8);
	// stb r10,2627(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2627, ctx.r10.u8);
	// stb r10,2628(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2628, ctx.r10.u8);
	// stb r10,2629(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2629, ctx.r10.u8);
	// stb r10,2630(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2630, ctx.r10.u8);
	// stb r10,2631(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2631, ctx.r10.u8);
	// stb r10,2633(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2633, ctx.r10.u8);
	// stb r10,2634(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2634, ctx.r10.u8);
	// addi r7,r8,-31764
	ctx.r7.s64 = ctx.r8.s64 + -31764;
	// stb r10,2635(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2635, ctx.r10.u8);
	// stw r7,2644(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2644, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// li r8,66
	ctx.r8.s64 = 66;
	// stw r6,2648(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2648, ctx.r6.u32);
	// stb r7,2655(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2655, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r8,2640(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2640, ctx.r8.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,2636(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2636, ctx.r4.u32);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,2672(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2672, ctx.r7.u8);
	// stb r10,2652(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2652, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2654(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2654, ctx.r10.u8);
	// addi r7,r8,-31780
	ctx.r7.s64 = ctx.r8.s64 + -31780;
	// stb r10,2653(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2653, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,2656(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2656, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,2658(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2658, ctx.r10.u8);
	// li r8,67
	ctx.r8.s64 = 67;
	// stb r10,2657(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2657, ctx.r10.u8);
	// addi r9,r11,2673
	ctx.r9.s64 = ctx.r11.s64 + 2673;
	// stb r10,2659(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2659, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2660(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2660, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2662(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2662, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2663(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2663, ctx.r10.u8);
	// addi r9,r11,2713
	ctx.r9.s64 = ctx.r11.s64 + 2713;
	// stb r10,2661(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2661, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2664(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2664, ctx.r10.u8);
	// stb r10,2665(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2665, ctx.r10.u8);
	// stb r10,2666(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2666, ctx.r10.u8);
	// stb r10,2667(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2667, ctx.r10.u8);
	// stb r10,2668(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2668, ctx.r10.u8);
	// stb r10,2669(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2669, ctx.r10.u8);
	// stb r10,2670(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2670, ctx.r10.u8);
	// stb r10,2671(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2671, ctx.r10.u8);
	// stb r10,2673(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2673, ctx.r10.u8);
	// stb r10,2674(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2674, ctx.r10.u8);
	// stb r10,2675(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2675, ctx.r10.u8);
	// stw r7,2684(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2684, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,2680(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2680, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,2695(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2695, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,2676(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2676, ctx.r4.u32);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,2692(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2692, ctx.r10.u8);
	// stb r10,2693(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2693, ctx.r10.u8);
	// stb r10,2694(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2694, ctx.r10.u8);
	// stb r10,2696(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2696, ctx.r10.u8);
	// stb r10,2697(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2697, ctx.r10.u8);
	// stb r10,2698(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2698, ctx.r10.u8);
	// stb r10,2699(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2699, ctx.r10.u8);
	// stb r10,2700(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2700, ctx.r10.u8);
	// stw r6,2688(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2688, ctx.r6.u32);
	// stb r10,2701(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2701, ctx.r10.u8);
	// stb r10,2702(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2702, ctx.r10.u8);
	// stb r10,2703(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2703, ctx.r10.u8);
	// stb r10,2704(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2704, ctx.r10.u8);
	// stb r10,2705(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2705, ctx.r10.u8);
	// stb r10,2706(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2706, ctx.r10.u8);
	// stb r10,2707(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2707, ctx.r10.u8);
	// stb r10,2708(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2708, ctx.r10.u8);
	// stb r10,2709(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2709, ctx.r10.u8);
	// stb r10,2710(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2710, ctx.r10.u8);
	// stb r10,2711(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2711, ctx.r10.u8);
	// stb r6,2712(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2712, ctx.r6.u8);
	// stb r10,2713(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2713, ctx.r10.u8);
	// stb r10,2714(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2714, ctx.r10.u8);
	// stb r10,2715(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2715, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// addi r7,r8,-31796
	ctx.r7.s64 = ctx.r8.s64 + -31796;
	// li r8,68
	ctx.r8.s64 = 68;
	// stw r9,2728(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2728, ctx.r9.u32);
	// stw r7,2724(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2724, ctx.r7.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,2720(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2720, ctx.r8.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r4,2716(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2716, ctx.r4.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,2735(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2735, ctx.r7.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,2752(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2752, ctx.r9.u8);
	// stb r10,2732(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2732, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2733(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2733, ctx.r10.u8);
	// addi r7,r8,-31812
	ctx.r7.s64 = ctx.r8.s64 + -31812;
	// stb r10,2734(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2734, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2736(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2736, ctx.r10.u8);
	// li r8,69
	ctx.r8.s64 = 69;
	// stb r10,2737(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2737, ctx.r10.u8);
	// lis r6,-32247
	ctx.r6.s64 = -2113339392;
	// stb r10,2738(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2738, ctx.r10.u8);
	// stb r10,2739(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2739, ctx.r10.u8);
	// stb r10,2740(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2740, ctx.r10.u8);
	// stb r10,2741(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2741, ctx.r10.u8);
	// stb r10,2742(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2742, ctx.r10.u8);
	// stb r10,2743(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2743, ctx.r10.u8);
	// stb r10,2744(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2744, ctx.r10.u8);
	// stb r10,2745(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2745, ctx.r10.u8);
	// stb r10,2746(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2746, ctx.r10.u8);
	// stb r10,2747(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2747, ctx.r10.u8);
	// stb r10,2748(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2748, ctx.r10.u8);
	// stb r10,2749(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2749, ctx.r10.u8);
	// stb r10,2750(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2750, ctx.r10.u8);
	// stb r10,2751(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2751, ctx.r10.u8);
	// stb r10,2753(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2753, ctx.r10.u8);
	// stb r10,2754(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2754, ctx.r10.u8);
	// stb r10,2755(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2755, ctx.r10.u8);
	// stw r7,2764(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2764, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r9,2768(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2768, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// addi r9,r11,2753
	ctx.r9.s64 = ctx.r11.s64 + 2753;
	// stw r8,2760(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2760, ctx.r8.u32);
	// stb r7,2775(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2775, ctx.r7.u8);
	// addi r9,r11,2793
	ctx.r9.s64 = ctx.r11.s64 + 2793;
	// stb r7,2792(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2792, ctx.r7.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,2756(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2756, ctx.r4.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2772(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2772, ctx.r10.u8);
	// addi r7,r6,-31828
	ctx.r7.s64 = ctx.r6.s64 + -31828;
	// stb r10,2774(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2774, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,2773(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2773, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2776(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2776, ctx.r10.u8);
	// li r8,70
	ctx.r8.s64 = 70;
	// stb r10,2777(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2777, ctx.r10.u8);
	// stb r10,2778(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2778, ctx.r10.u8);
	// stb r10,2779(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2779, ctx.r10.u8);
	// stb r10,2780(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2780, ctx.r10.u8);
	// stb r10,2781(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2781, ctx.r10.u8);
	// stb r10,2782(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2782, ctx.r10.u8);
	// stb r10,2783(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2783, ctx.r10.u8);
	// stb r10,2784(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2784, ctx.r10.u8);
	// stb r10,2785(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2785, ctx.r10.u8);
	// stb r10,2786(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2786, ctx.r10.u8);
	// stb r10,2787(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2787, ctx.r10.u8);
	// stb r10,2788(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2788, ctx.r10.u8);
	// stb r10,2789(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2789, ctx.r10.u8);
	// stb r10,2790(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2790, ctx.r10.u8);
	// stb r10,2791(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2791, ctx.r10.u8);
	// stb r10,2793(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2793, ctx.r10.u8);
	// stb r10,2794(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2794, ctx.r10.u8);
	// stb r10,2795(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2795, ctx.r10.u8);
	// stw r8,2800(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2800, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r7,2804(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2804, ctx.r7.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r4,2796(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2796, ctx.r4.u32);
	// stb r8,2832(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2832, ctx.r8.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,2815(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2815, ctx.r7.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2812(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2812, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2813(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2813, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2814(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2814, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,2816(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2816, ctx.r10.u8);
	// addi r7,r8,-31844
	ctx.r7.s64 = ctx.r8.s64 + -31844;
	// stb r10,2817(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2817, ctx.r10.u8);
	// li r8,71
	ctx.r8.s64 = 71;
	// stb r10,2818(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2818, ctx.r10.u8);
	// stb r10,2819(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2819, ctx.r10.u8);
	// stb r10,2820(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2820, ctx.r10.u8);
	// stw r6,2808(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2808, ctx.r6.u32);
	// stb r10,2821(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2821, ctx.r10.u8);
	// stb r10,2822(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2822, ctx.r10.u8);
	// stb r10,2823(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2823, ctx.r10.u8);
	// stb r10,2824(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2824, ctx.r10.u8);
	// stb r10,2825(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2825, ctx.r10.u8);
	// stb r10,2826(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2826, ctx.r10.u8);
	// stb r10,2828(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2828, ctx.r10.u8);
	// stb r10,2829(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2829, ctx.r10.u8);
	// stb r10,2830(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2830, ctx.r10.u8);
	// stb r10,2827(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2827, ctx.r10.u8);
	// stb r10,2831(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2831, ctx.r10.u8);
	// stb r10,2833(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2833, ctx.r10.u8);
	// stb r10,2834(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2834, ctx.r10.u8);
	// stb r10,2835(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2835, ctx.r10.u8);
	// stw r9,2848(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2848, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,2844(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2844, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,2840(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2840, ctx.r8.u32);
	// stb r7,2855(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2855, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,2872(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2872, ctx.r9.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,2836(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2836, ctx.r4.u32);
	// addi r9,r11,2833
	ctx.r9.s64 = ctx.r11.s64 + 2833;
	// stb r10,2852(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2852, ctx.r10.u8);
	// addi r9,r11,2873
	ctx.r9.s64 = ctx.r11.s64 + 2873;
	// stb r10,2854(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2854, ctx.r10.u8);
	// mr r8,r4
	ctx.r8.u64 = ctx.r4.u64;
	// stb r10,2853(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2853, ctx.r10.u8);
	// addi r9,r11,2913
	ctx.r9.s64 = ctx.r11.s64 + 2913;
	// stb r10,2856(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2856, ctx.r10.u8);
	// addi r8,r7,-31860
	ctx.r8.s64 = ctx.r7.s64 + -31860;
	// stb r10,2857(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2857, ctx.r10.u8);
	// stb r10,2858(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2858, ctx.r10.u8);
	// stb r10,2859(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2859, ctx.r10.u8);
	// stb r10,2860(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2860, ctx.r10.u8);
	// stb r10,2861(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2861, ctx.r10.u8);
	// stb r10,2862(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2862, ctx.r10.u8);
	// stb r10,2863(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2863, ctx.r10.u8);
	// stb r10,2864(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2864, ctx.r10.u8);
	// stb r10,2865(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2865, ctx.r10.u8);
	// stb r10,2866(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2866, ctx.r10.u8);
	// stb r10,2867(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2867, ctx.r10.u8);
	// stb r10,2868(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2868, ctx.r10.u8);
	// stb r10,2869(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2869, ctx.r10.u8);
	// stb r10,2870(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2870, ctx.r10.u8);
	// stb r10,2871(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2871, ctx.r10.u8);
	// stb r10,2873(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2873, ctx.r10.u8);
	// stb r10,2874(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2874, ctx.r10.u8);
	// stb r10,2875(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2875, ctx.r10.u8);
	// stw r4,2876(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2876, ctx.r4.u32);
	// stw r8,2884(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2884, ctx.r8.u32);
	// li r9,72
	ctx.r9.s64 = 72;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,2892(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2892, ctx.r10.u8);
	// stw r9,2880(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2880, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,2888(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2888, ctx.r8.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2893(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2893, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,2895(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2895, ctx.r7.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,2912(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2912, ctx.r9.u8);
	// stb r10,2894(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2894, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2896(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2896, ctx.r10.u8);
	// addi r7,r8,-31876
	ctx.r7.s64 = ctx.r8.s64 + -31876;
	// stb r10,2897(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2897, ctx.r10.u8);
	// li r8,73
	ctx.r8.s64 = 73;
	// stb r10,2898(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2898, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2899(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2899, ctx.r10.u8);
	// addi r9,r11,2953
	ctx.r9.s64 = ctx.r11.s64 + 2953;
	// stb r10,2900(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2900, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2901(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2901, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2902(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2902, ctx.r10.u8);
	// stb r10,2903(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2903, ctx.r10.u8);
	// stb r10,2904(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2904, ctx.r10.u8);
	// stb r10,2905(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2905, ctx.r10.u8);
	// stb r10,2906(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2906, ctx.r10.u8);
	// stb r10,2907(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2907, ctx.r10.u8);
	// stb r10,2908(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2908, ctx.r10.u8);
	// stb r10,2909(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2909, ctx.r10.u8);
	// stb r10,2910(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2910, ctx.r10.u8);
	// stb r10,2911(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2911, ctx.r10.u8);
	// stb r10,2913(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2913, ctx.r10.u8);
	// stb r10,2914(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2914, ctx.r10.u8);
	// stb r10,2915(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2915, ctx.r10.u8);
	// stw r8,2920(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2920, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r7,2924(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2924, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r6,2928(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2928, ctx.r6.u32);
	// stb r7,2935(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2935, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r8,2952(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2952, ctx.r8.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stw r4,2916(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2916, ctx.r4.u32);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,2932(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2932, ctx.r10.u8);
	// addi r7,r7,-31892
	ctx.r7.s64 = ctx.r7.s64 + -31892;
	// stb r10,2934(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2934, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,2933(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2933, ctx.r10.u8);
	// li r8,74
	ctx.r8.s64 = 74;
	// stb r10,2936(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2936, ctx.r10.u8);
	// stb r10,2937(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2937, ctx.r10.u8);
	// stb r10,2938(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2938, ctx.r10.u8);
	// stb r10,2939(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2939, ctx.r10.u8);
	// stb r10,2940(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2940, ctx.r10.u8);
	// stb r10,2941(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2941, ctx.r10.u8);
	// stb r10,2942(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2942, ctx.r10.u8);
	// stb r10,2943(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2943, ctx.r10.u8);
	// stb r10,2944(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2944, ctx.r10.u8);
	// stb r10,2945(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2945, ctx.r10.u8);
	// stb r10,2946(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2946, ctx.r10.u8);
	// stb r10,2947(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2947, ctx.r10.u8);
	// stb r10,2948(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2948, ctx.r10.u8);
	// stb r10,2949(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2949, ctx.r10.u8);
	// stb r10,2950(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2950, ctx.r10.u8);
	// stb r10,2951(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2951, ctx.r10.u8);
	// stb r10,2953(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2953, ctx.r10.u8);
	// stb r10,2954(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2954, ctx.r10.u8);
	// stb r10,2955(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2955, ctx.r10.u8);
	// stw r4,2956(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2956, ctx.r4.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,2964(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2964, ctx.r7.u32);
	// addi r9,r11,2993
	ctx.r9.s64 = ctx.r11.s64 + 2993;
	// stw r8,2960(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2960, ctx.r8.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r6,2968(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2968, ctx.r6.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,2972(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2972, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,2975(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2975, ctx.r7.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,2992(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2992, ctx.r9.u8);
	// stb r10,2973(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2973, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,2974(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2974, ctx.r10.u8);
	// addi r7,r8,-31904
	ctx.r7.s64 = ctx.r8.s64 + -31904;
	// stb r10,2976(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2976, ctx.r10.u8);
	// li r8,75
	ctx.r8.s64 = 75;
	// stb r10,2977(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2977, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,2978(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2978, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,2979(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2979, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2980(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2980, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,2981(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2981, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,2982(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2982, ctx.r10.u8);
	// addi r9,r11,3033
	ctx.r9.s64 = ctx.r11.s64 + 3033;
	// stb r10,2983(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2983, ctx.r10.u8);
	// addi r9,r11,3073
	ctx.r9.s64 = ctx.r11.s64 + 3073;
	// stb r10,2984(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2984, ctx.r10.u8);
	// stb r10,2985(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2985, ctx.r10.u8);
	// stb r10,2986(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2986, ctx.r10.u8);
	// stb r10,2987(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2987, ctx.r10.u8);
	// stb r10,2988(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2988, ctx.r10.u8);
	// stb r10,2989(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2989, ctx.r10.u8);
	// stb r10,2990(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2990, ctx.r10.u8);
	// stb r10,2991(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2991, ctx.r10.u8);
	// stb r10,2993(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2993, ctx.r10.u8);
	// stb r10,2994(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2994, ctx.r10.u8);
	// stb r10,2995(r11)
	PPC_STORE_U8(ctx.r11.u32 + 2995, ctx.r10.u8);
	// stw r7,3004(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3004, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3000(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3000, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,3015(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3015, ctx.r7.u8);
	// stw r4,2996(r11)
	PPC_STORE_U32(ctx.r11.u32 + 2996, ctx.r4.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,3012(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3012, ctx.r10.u8);
	// addi r7,r8,-31916
	ctx.r7.s64 = ctx.r8.s64 + -31916;
	// stb r10,3013(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3013, ctx.r10.u8);
	// li r8,76
	ctx.r8.s64 = 76;
	// stb r10,3014(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3014, ctx.r10.u8);
	// stb r10,3016(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3016, ctx.r10.u8);
	// stb r10,3017(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3017, ctx.r10.u8);
	// stb r10,3018(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3018, ctx.r10.u8);
	// stb r10,3019(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3019, ctx.r10.u8);
	// stb r10,3020(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3020, ctx.r10.u8);
	// stw r6,3008(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3008, ctx.r6.u32);
	// stb r10,3021(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3021, ctx.r10.u8);
	// stb r10,3022(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3022, ctx.r10.u8);
	// stb r10,3023(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3023, ctx.r10.u8);
	// stb r10,3024(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3024, ctx.r10.u8);
	// stb r6,3032(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3032, ctx.r6.u8);
	// stb r10,3025(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3025, ctx.r10.u8);
	// stb r10,3026(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3026, ctx.r10.u8);
	// stb r10,3027(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3027, ctx.r10.u8);
	// stb r10,3028(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3028, ctx.r10.u8);
	// stb r10,3029(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3029, ctx.r10.u8);
	// stb r10,3030(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3030, ctx.r10.u8);
	// stb r10,3031(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3031, ctx.r10.u8);
	// stb r10,3033(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3033, ctx.r10.u8);
	// stb r10,3034(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3034, ctx.r10.u8);
	// stb r10,3035(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3035, ctx.r10.u8);
	// stw r4,3036(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3036, ctx.r4.u32);
	// stw r7,3044(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3044, ctx.r7.u32);
	// stw r8,3040(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3040, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r6,3048(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3048, ctx.r6.u32);
	// stb r8,3055(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3055, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,3052(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3052, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,3072(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3072, ctx.r9.u8);
	// stb r10,3053(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3053, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3054(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3054, ctx.r10.u8);
	// addi r7,r8,-31928
	ctx.r7.s64 = ctx.r8.s64 + -31928;
	// stb r10,3056(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3056, ctx.r10.u8);
	// li r8,77
	ctx.r8.s64 = 77;
	// stb r10,3057(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3057, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3058(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3058, ctx.r10.u8);
	// addi r9,r11,3113
	ctx.r9.s64 = ctx.r11.s64 + 3113;
	// stb r10,3059(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3059, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3060(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3060, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3061(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3061, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3062(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3062, ctx.r10.u8);
	// stb r10,3063(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3063, ctx.r10.u8);
	// stb r10,3064(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3064, ctx.r10.u8);
	// stb r10,3065(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3065, ctx.r10.u8);
	// stb r10,3066(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3066, ctx.r10.u8);
	// stb r10,3067(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3067, ctx.r10.u8);
	// stb r10,3068(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3068, ctx.r10.u8);
	// stb r10,3069(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3069, ctx.r10.u8);
	// stb r10,3070(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3070, ctx.r10.u8);
	// stb r10,3071(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3071, ctx.r10.u8);
	// stb r10,3073(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3073, ctx.r10.u8);
	// stb r10,3074(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3074, ctx.r10.u8);
	// stb r10,3075(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3075, ctx.r10.u8);
	// stw r7,3084(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3084, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3080(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3080, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,3095(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3095, ctx.r7.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r6,3088(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3088, ctx.r6.u32);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r8,3112(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3112, ctx.r8.u8);
	// stw r4,3076(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3076, ctx.r4.u32);
	// li r8,78
	ctx.r8.s64 = 78;
	// stb r10,3092(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3092, ctx.r10.u8);
	// addi r7,r7,-31940
	ctx.r7.s64 = ctx.r7.s64 + -31940;
	// stb r10,3093(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3093, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,3094(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3094, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,3096(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3096, ctx.r10.u8);
	// stb r10,3098(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3098, ctx.r10.u8);
	// stb r10,3097(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3097, ctx.r10.u8);
	// stb r10,3099(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3099, ctx.r10.u8);
	// stb r10,3100(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3100, ctx.r10.u8);
	// stb r10,3101(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3101, ctx.r10.u8);
	// stb r10,3102(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3102, ctx.r10.u8);
	// stb r10,3103(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3103, ctx.r10.u8);
	// stb r10,3104(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3104, ctx.r10.u8);
	// stb r10,3105(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3105, ctx.r10.u8);
	// stb r10,3106(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3106, ctx.r10.u8);
	// stb r10,3107(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3107, ctx.r10.u8);
	// stb r10,3108(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3108, ctx.r10.u8);
	// stb r10,3109(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3109, ctx.r10.u8);
	// stb r10,3110(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3110, ctx.r10.u8);
	// stb r10,3111(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3111, ctx.r10.u8);
	// stb r10,3113(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3113, ctx.r10.u8);
	// stb r10,3114(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3114, ctx.r10.u8);
	// stb r10,3115(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3115, ctx.r10.u8);
	// stw r4,3116(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3116, ctx.r4.u32);
	// stw r7,3124(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3124, ctx.r7.u32);
	// stw r8,3120(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3120, ctx.r8.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,3132(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3132, ctx.r10.u8);
	// stb r10,3133(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3133, ctx.r10.u8);
	// addi r9,r11,3153
	ctx.r9.s64 = ctx.r11.s64 + 3153;
	// stb r7,3135(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3135, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r10,3134(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3134, ctx.r10.u8);
	// stb r10,3136(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3136, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3137(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3137, ctx.r10.u8);
	// addi r9,r7,-31964
	ctx.r9.s64 = ctx.r7.s64 + -31964;
	// stb r10,3138(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3138, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,3139(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3139, ctx.r10.u8);
	// li r8,79
	ctx.r8.s64 = 79;
	// stb r10,3140(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3140, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r6,3128(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3128, ctx.r6.u32);
	// stb r10,3141(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3141, ctx.r10.u8);
	// stb r10,3142(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3142, ctx.r10.u8);
	// stb r10,3143(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3143, ctx.r10.u8);
	// stb r10,3144(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3144, ctx.r10.u8);
	// stb r6,3152(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3152, ctx.r6.u8);
	// stb r10,3145(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3145, ctx.r10.u8);
	// stb r10,3146(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3146, ctx.r10.u8);
	// stb r10,3147(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3147, ctx.r10.u8);
	// stb r10,3148(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3148, ctx.r10.u8);
	// stb r10,3149(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3149, ctx.r10.u8);
	// stb r10,3151(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3151, ctx.r10.u8);
	// stb r10,3150(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3150, ctx.r10.u8);
	// stb r10,3153(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3153, ctx.r10.u8);
	// stb r10,3154(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3154, ctx.r10.u8);
	// stb r10,3155(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3155, ctx.r10.u8);
	// stw r9,3164(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3164, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,3160(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3160, ctx.r8.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r7,3168(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3168, ctx.r7.u32);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,3192(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3192, ctx.r9.u8);
	// stb r7,3175(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3175, ctx.r7.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stw r4,3156(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3156, ctx.r4.u32);
	// addi r7,r8,-31988
	ctx.r7.s64 = ctx.r8.s64 + -31988;
	// stb r10,3172(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3172, ctx.r10.u8);
	// li r8,80
	ctx.r8.s64 = 80;
	// stb r10,3173(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3173, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3174(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3174, ctx.r10.u8);
	// stb r10,3176(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3176, ctx.r10.u8);
	// stb r10,3177(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3177, ctx.r10.u8);
	// stb r10,3178(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3178, ctx.r10.u8);
	// stb r10,3179(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3179, ctx.r10.u8);
	// stb r10,3180(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3180, ctx.r10.u8);
	// stb r10,3181(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3181, ctx.r10.u8);
	// stb r10,3182(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3182, ctx.r10.u8);
	// stb r10,3183(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3183, ctx.r10.u8);
	// stb r10,3184(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3184, ctx.r10.u8);
	// stb r10,3185(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3185, ctx.r10.u8);
	// stb r10,3186(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3186, ctx.r10.u8);
	// stb r10,3187(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3187, ctx.r10.u8);
	// stb r10,3188(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3188, ctx.r10.u8);
	// stb r10,3189(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3189, ctx.r10.u8);
	// stb r10,3190(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3190, ctx.r10.u8);
	// stb r10,3191(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3191, ctx.r10.u8);
	// stb r10,3193(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3193, ctx.r10.u8);
	// stb r10,3194(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3194, ctx.r10.u8);
	// stb r10,3195(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3195, ctx.r10.u8);
	// stw r7,3204(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3204, ctx.r7.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r9,3208(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3208, ctx.r9.u32);
	// addi r9,r11,3193
	ctx.r9.s64 = ctx.r11.s64 + 3193;
	// stw r8,3200(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3200, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,3196(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3196, ctx.r4.u32);
	// stb r10,3212(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3212, ctx.r10.u8);
	// stb r10,3213(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3213, ctx.r10.u8);
	// addi r9,r11,3233
	ctx.r9.s64 = ctx.r11.s64 + 3233;
	// stb r10,3214(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3214, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r6,3215(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3215, ctx.r6.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3216(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3216, ctx.r10.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r10,3217(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3217, ctx.r10.u8);
	// stb r9,3232(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3232, ctx.r9.u8);
	// li r8,81
	ctx.r8.s64 = 81;
	// stb r10,3218(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3218, ctx.r10.u8);
	// addi r7,r7,-32016
	ctx.r7.s64 = ctx.r7.s64 + -32016;
	// stb r10,3219(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3219, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3220(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3220, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3221(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3221, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3222(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3222, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3223(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3223, ctx.r10.u8);
	// stb r10,3224(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3224, ctx.r10.u8);
	// stb r10,3225(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3225, ctx.r10.u8);
	// stb r10,3226(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3226, ctx.r10.u8);
	// stb r10,3227(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3227, ctx.r10.u8);
	// stb r10,3228(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3228, ctx.r10.u8);
	// stb r10,3229(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3229, ctx.r10.u8);
	// stb r10,3230(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3230, ctx.r10.u8);
	// stb r10,3231(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3231, ctx.r10.u8);
	// stb r10,3233(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3233, ctx.r10.u8);
	// stb r10,3234(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3234, ctx.r10.u8);
	// stb r10,3235(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3235, ctx.r10.u8);
	// stw r7,3244(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3244, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3240(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3240, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,3255(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3255, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r4,3236(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3236, ctx.r4.u32);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,3252(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3252, ctx.r10.u8);
	// stb r7,3272(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3272, ctx.r7.u8);
	// stb r10,3253(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3253, ctx.r10.u8);
	// addi r7,r8,-32040
	ctx.r7.s64 = ctx.r8.s64 + -32040;
	// stb r10,3254(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3254, ctx.r10.u8);
	// li r8,82
	ctx.r8.s64 = 82;
	// stb r10,3256(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3256, ctx.r10.u8);
	// stb r10,3257(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3257, ctx.r10.u8);
	// stb r10,3258(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3258, ctx.r10.u8);
	// stb r10,3259(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3259, ctx.r10.u8);
	// stb r10,3260(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3260, ctx.r10.u8);
	// stw r6,3248(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3248, ctx.r6.u32);
	// stb r10,3261(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3261, ctx.r10.u8);
	// stb r10,3262(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3262, ctx.r10.u8);
	// stb r10,3263(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3263, ctx.r10.u8);
	// stb r10,3264(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3264, ctx.r10.u8);
	// stb r10,3265(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3265, ctx.r10.u8);
	// stb r10,3266(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3266, ctx.r10.u8);
	// stb r10,3267(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3267, ctx.r10.u8);
	// stb r10,3268(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3268, ctx.r10.u8);
	// stb r10,3269(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3269, ctx.r10.u8);
	// stb r10,3270(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3270, ctx.r10.u8);
	// stb r10,3271(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3271, ctx.r10.u8);
	// stb r10,3273(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3273, ctx.r10.u8);
	// stb r10,3274(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3274, ctx.r10.u8);
	// stb r10,3275(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3275, ctx.r10.u8);
	// stw r7,3284(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3284, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3280(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3280, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r9,3288(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3288, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r4,3276(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3276, ctx.r4.u32);
	// stb r10,3292(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3292, ctx.r10.u8);
	// stb r10,3293(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3293, ctx.r10.u8);
	// stb r10,3294(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3294, ctx.r10.u8);
	// stb r10,3296(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3296, ctx.r10.u8);
	// stb r7,3295(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3295, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3297(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3297, ctx.r10.u8);
	// stb r10,3298(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3298, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,3312(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3312, ctx.r9.u8);
	// addi r9,r11,3273
	ctx.r9.s64 = ctx.r11.s64 + 3273;
	// addi r9,r11,3313
	ctx.r9.s64 = ctx.r11.s64 + 3313;
	// stb r10,3299(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3299, ctx.r10.u8);
	// stb r10,3300(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3300, ctx.r10.u8);
	// addi r9,r11,3353
	ctx.r9.s64 = ctx.r11.s64 + 3353;
	// stb r10,3301(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3301, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3302(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3302, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3303(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3303, ctx.r10.u8);
	// addi r7,r8,-32064
	ctx.r7.s64 = ctx.r8.s64 + -32064;
	// stb r10,3304(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3304, ctx.r10.u8);
	// li r8,83
	ctx.r8.s64 = 83;
	// stb r10,3305(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3305, ctx.r10.u8);
	// stb r10,3306(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3306, ctx.r10.u8);
	// stb r10,3307(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3307, ctx.r10.u8);
	// stb r10,3308(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3308, ctx.r10.u8);
	// stb r10,3309(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3309, ctx.r10.u8);
	// stb r10,3310(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3310, ctx.r10.u8);
	// stb r10,3311(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3311, ctx.r10.u8);
	// stb r10,3313(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3313, ctx.r10.u8);
	// stb r10,3314(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3314, ctx.r10.u8);
	// stb r10,3315(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3315, ctx.r10.u8);
	// stw r9,3328(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3328, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,3324(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3324, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3320(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3320, ctx.r8.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,3335(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3335, ctx.r7.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,3352(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3352, ctx.r9.u8);
	// stw r4,3316(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3316, ctx.r4.u32);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3332(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3332, ctx.r10.u8);
	// addi r7,r8,-32092
	ctx.r7.s64 = ctx.r8.s64 + -32092;
	// stb r10,3334(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3334, ctx.r10.u8);
	// li r8,84
	ctx.r8.s64 = 84;
	// stb r10,3333(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3333, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3336(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3336, ctx.r10.u8);
	// stb r10,3337(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3337, ctx.r10.u8);
	// stb r10,3338(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3338, ctx.r10.u8);
	// stb r10,3339(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3339, ctx.r10.u8);
	// stb r10,3340(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3340, ctx.r10.u8);
	// stb r10,3341(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3341, ctx.r10.u8);
	// stb r10,3342(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3342, ctx.r10.u8);
	// stb r10,3343(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3343, ctx.r10.u8);
	// stb r10,3344(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3344, ctx.r10.u8);
	// stb r10,3345(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3345, ctx.r10.u8);
	// stb r10,3346(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3346, ctx.r10.u8);
	// stb r10,3347(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3347, ctx.r10.u8);
	// stb r10,3348(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3348, ctx.r10.u8);
	// stb r10,3349(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3349, ctx.r10.u8);
	// stb r10,3350(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3350, ctx.r10.u8);
	// stb r10,3351(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3351, ctx.r10.u8);
	// stb r10,3353(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3353, ctx.r10.u8);
	// stb r10,3354(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3354, ctx.r10.u8);
	// stb r10,3355(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3355, ctx.r10.u8);
	// stw r7,3364(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3364, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3360(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3360, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r6,3368(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3368, ctx.r6.u32);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r7,3375(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3375, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,3356(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3356, ctx.r4.u32);
	// stb r10,3372(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3372, ctx.r10.u8);
	// stb r10,3374(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3374, ctx.r10.u8);
	// stb r10,3376(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3376, ctx.r10.u8);
	// stb r10,3373(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3373, ctx.r10.u8);
	// stb r10,3378(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3378, ctx.r10.u8);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,3377(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3377, ctx.r10.u8);
	// lis r6,-32247
	ctx.r6.s64 = -2113339392;
	// stb r10,3379(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3379, ctx.r10.u8);
	// stb r7,3392(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3392, ctx.r7.u8);
	// addi r9,r11,3393
	ctx.r9.s64 = ctx.r11.s64 + 3393;
	// stb r10,3380(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3380, ctx.r10.u8);
	// addi r7,r6,-32116
	ctx.r7.s64 = ctx.r6.s64 + -32116;
	// stb r10,3381(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3381, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3382(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3382, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3383(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3383, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3384(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3384, ctx.r10.u8);
	// addi r9,r11,3433
	ctx.r9.s64 = ctx.r11.s64 + 3433;
	// stb r10,3385(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3385, ctx.r10.u8);
	// li r8,85
	ctx.r8.s64 = 85;
	// stb r10,3386(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3386, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,3387(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3387, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3388(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3388, ctx.r10.u8);
	// stb r10,3389(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3389, ctx.r10.u8);
	// stb r10,3390(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3390, ctx.r10.u8);
	// stb r10,3391(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3391, ctx.r10.u8);
	// stb r10,3393(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3393, ctx.r10.u8);
	// stb r10,3394(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3394, ctx.r10.u8);
	// stb r10,3395(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3395, ctx.r10.u8);
	// stw r7,3404(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3404, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3400(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3400, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,3415(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3415, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stw r6,3408(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3408, ctx.r6.u32);
	// stb r9,3432(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3432, ctx.r9.u8);
	// li r8,86
	ctx.r8.s64 = 86;
	// stw r4,3396(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3396, ctx.r4.u32);
	// addi r7,r7,-32136
	ctx.r7.s64 = ctx.r7.s64 + -32136;
	// stb r10,3412(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3412, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,3413(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3413, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,3414(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3414, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3416(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3416, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3417(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3417, ctx.r10.u8);
	// stb r10,3418(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3418, ctx.r10.u8);
	// stb r10,3419(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3419, ctx.r10.u8);
	// stb r10,3420(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3420, ctx.r10.u8);
	// stb r10,3421(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3421, ctx.r10.u8);
	// stb r10,3422(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3422, ctx.r10.u8);
	// stb r10,3423(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3423, ctx.r10.u8);
	// stb r10,3424(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3424, ctx.r10.u8);
	// stb r10,3425(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3425, ctx.r10.u8);
	// stb r10,3426(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3426, ctx.r10.u8);
	// stb r10,3427(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3427, ctx.r10.u8);
	// stb r10,3428(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3428, ctx.r10.u8);
	// stb r10,3429(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3429, ctx.r10.u8);
	// stb r10,3430(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3430, ctx.r10.u8);
	// stb r10,3431(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3431, ctx.r10.u8);
	// stb r10,3433(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3433, ctx.r10.u8);
	// stb r10,3434(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3434, ctx.r10.u8);
	// stb r10,3435(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3435, ctx.r10.u8);
	// stw r7,3444(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3444, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3440(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3440, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,3455(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3455, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,3436(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3436, ctx.r4.u32);
	// stb r10,3452(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3452, ctx.r10.u8);
	// stb r10,3453(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3453, ctx.r10.u8);
	// stb r10,3454(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3454, ctx.r10.u8);
	// stb r10,3456(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3456, ctx.r10.u8);
	// stw r6,3448(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3448, ctx.r6.u32);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r6,3472(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3472, ctx.r6.u8);
	// stb r10,3457(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3457, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3458(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3458, ctx.r10.u8);
	// addi r7,r8,-32160
	ctx.r7.s64 = ctx.r8.s64 + -32160;
	// stb r10,3459(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3459, ctx.r10.u8);
	// li r8,87
	ctx.r8.s64 = 87;
	// stb r10,3460(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3460, ctx.r10.u8);
	// addi r9,r11,3473
	ctx.r9.s64 = ctx.r11.s64 + 3473;
	// stb r10,3461(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3461, ctx.r10.u8);
	// addi r9,r11,3513
	ctx.r9.s64 = ctx.r11.s64 + 3513;
	// stb r10,3462(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3462, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3463(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3463, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3464(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3464, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3465(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3465, ctx.r10.u8);
	// addi r9,r11,3553
	ctx.r9.s64 = ctx.r11.s64 + 3553;
	// stb r10,3466(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3466, ctx.r10.u8);
	// stb r10,3467(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3467, ctx.r10.u8);
	// stb r10,3468(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3468, ctx.r10.u8);
	// stb r10,3469(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3469, ctx.r10.u8);
	// stb r10,3470(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3470, ctx.r10.u8);
	// stb r10,3471(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3471, ctx.r10.u8);
	// stb r10,3473(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3473, ctx.r10.u8);
	// stb r10,3474(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3474, ctx.r10.u8);
	// stb r10,3475(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3475, ctx.r10.u8);
	// stw r8,3480(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3480, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r7,3484(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3484, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r8,3495(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3495, ctx.r8.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,3512(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3512, ctx.r7.u8);
	// stw r6,3488(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3488, ctx.r6.u32);
	// stw r4,3476(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3476, ctx.r4.u32);
	// addi r7,r8,-32180
	ctx.r7.s64 = ctx.r8.s64 + -32180;
	// stb r10,3492(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3492, ctx.r10.u8);
	// li r8,88
	ctx.r8.s64 = 88;
	// stb r10,3493(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3493, ctx.r10.u8);
	// stb r10,3494(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3494, ctx.r10.u8);
	// stb r10,3496(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3496, ctx.r10.u8);
	// stb r10,3497(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3497, ctx.r10.u8);
	// stb r10,3498(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3498, ctx.r10.u8);
	// stb r10,3499(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3499, ctx.r10.u8);
	// stb r10,3500(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3500, ctx.r10.u8);
	// stb r10,3501(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3501, ctx.r10.u8);
	// stb r10,3502(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3502, ctx.r10.u8);
	// stb r10,3503(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3503, ctx.r10.u8);
	// stb r10,3504(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3504, ctx.r10.u8);
	// stb r10,3505(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3505, ctx.r10.u8);
	// stb r10,3506(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3506, ctx.r10.u8);
	// stb r10,3507(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3507, ctx.r10.u8);
	// stb r10,3508(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3508, ctx.r10.u8);
	// stb r10,3509(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3509, ctx.r10.u8);
	// stb r10,3510(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3510, ctx.r10.u8);
	// stb r10,3511(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3511, ctx.r10.u8);
	// stb r10,3513(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3513, ctx.r10.u8);
	// stb r10,3514(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3514, ctx.r10.u8);
	// stb r10,3515(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3515, ctx.r10.u8);
	// stw r7,3524(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3524, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3520(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3520, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,3535(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3535, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r6,3528(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3528, ctx.r6.u32);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stw r4,3516(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3516, ctx.r4.u32);
	// stb r10,3532(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3532, ctx.r10.u8);
	// stb r10,3533(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3533, ctx.r10.u8);
	// stb r10,3534(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3534, ctx.r10.u8);
	// stb r10,3536(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3536, ctx.r10.u8);
	// stb r10,3538(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3538, ctx.r10.u8);
	// stb r10,3537(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3537, ctx.r10.u8);
	// stb r10,3540(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3540, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,3539(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3539, ctx.r10.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r10,3542(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3542, ctx.r10.u8);
	// stb r8,3552(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3552, ctx.r8.u8);
	// li r8,89
	ctx.r8.s64 = 89;
	// stb r10,3541(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3541, ctx.r10.u8);
	// addi r7,r7,-32196
	ctx.r7.s64 = ctx.r7.s64 + -32196;
	// stb r10,3543(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3543, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,3544(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3544, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3545(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3545, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3546(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3546, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3547(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3547, ctx.r10.u8);
	// addi r9,r11,3593
	ctx.r9.s64 = ctx.r11.s64 + 3593;
	// stb r10,3548(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3548, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3549(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3549, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3550(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3550, ctx.r10.u8);
	// stb r10,3551(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3551, ctx.r10.u8);
	// stb r10,3553(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3553, ctx.r10.u8);
	// stb r10,3554(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3554, ctx.r10.u8);
	// stb r10,3555(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3555, ctx.r10.u8);
	// stw r7,3564(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3564, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3560(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3560, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,3575(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3575, ctx.r7.u8);
	// stw r4,3556(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3556, ctx.r4.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,3572(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3572, ctx.r10.u8);
	// addi r7,r8,-32216
	ctx.r7.s64 = ctx.r8.s64 + -32216;
	// stb r10,3573(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3573, ctx.r10.u8);
	// li r8,90
	ctx.r8.s64 = 90;
	// stb r10,3574(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3574, ctx.r10.u8);
	// stb r10,3576(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3576, ctx.r10.u8);
	// stb r10,3577(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3577, ctx.r10.u8);
	// stb r10,3578(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3578, ctx.r10.u8);
	// stb r10,3579(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3579, ctx.r10.u8);
	// stb r10,3580(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3580, ctx.r10.u8);
	// stw r6,3568(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3568, ctx.r6.u32);
	// stb r10,3581(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3581, ctx.r10.u8);
	// stb r10,3582(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3582, ctx.r10.u8);
	// stb r10,3583(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3583, ctx.r10.u8);
	// stb r10,3584(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3584, ctx.r10.u8);
	// stb r6,3592(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3592, ctx.r6.u8);
	// stb r10,3585(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3585, ctx.r10.u8);
	// stb r10,3586(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3586, ctx.r10.u8);
	// stb r10,3587(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3587, ctx.r10.u8);
	// stb r10,3588(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3588, ctx.r10.u8);
	// stb r10,3590(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3590, ctx.r10.u8);
	// stb r10,3589(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3589, ctx.r10.u8);
	// stb r10,3591(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3591, ctx.r10.u8);
	// stb r10,3593(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3593, ctx.r10.u8);
	// stb r10,3594(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3594, ctx.r10.u8);
	// stb r10,3595(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3595, ctx.r10.u8);
	// stw r7,3604(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3604, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3600(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3600, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r9,3608(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3608, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r4,3596(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3596, ctx.r4.u32);
	// stb r10,3612(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3612, ctx.r10.u8);
	// stb r10,3614(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3614, ctx.r10.u8);
	// stb r10,3613(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3613, ctx.r10.u8);
	// stb r10,3616(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3616, ctx.r10.u8);
	// stb r10,3617(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3617, ctx.r10.u8);
	// stb r10,3618(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3618, ctx.r10.u8);
	// stb r10,3619(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3619, ctx.r10.u8);
	// stb r7,3615(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3615, ctx.r7.u8);
	// stb r10,3620(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3620, ctx.r10.u8);
	// stb r10,3621(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3621, ctx.r10.u8);
	// stb r10,3622(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3622, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3623(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3623, ctx.r10.u8);
	// stb r10,3624(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3624, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,3632(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3632, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3625(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3625, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3626(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3626, ctx.r10.u8);
	// addi r7,r8,-32236
	ctx.r7.s64 = ctx.r8.s64 + -32236;
	// stb r10,3627(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3627, ctx.r10.u8);
	// li r8,91
	ctx.r8.s64 = 91;
	// stb r10,3628(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3628, ctx.r10.u8);
	// stb r10,3629(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3629, ctx.r10.u8);
	// stb r10,3630(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3630, ctx.r10.u8);
	// stb r10,3631(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3631, ctx.r10.u8);
	// stb r10,3633(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3633, ctx.r10.u8);
	// stb r10,3634(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3634, ctx.r10.u8);
	// stb r10,3635(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3635, ctx.r10.u8);
	// stw r9,3648(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3648, ctx.r9.u32);
	// addi r9,r11,3633
	ctx.r9.s64 = ctx.r11.s64 + 3633;
	// addi r9,r11,3673
	ctx.r9.s64 = ctx.r11.s64 + 3673;
	// stw r8,3640(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3640, ctx.r8.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,3644(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3644, ctx.r7.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r4,3636(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3636, ctx.r4.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,3652(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3652, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,3672(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3672, ctx.r9.u8);
	// stb r10,3653(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3653, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,3654(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3654, ctx.r10.u8);
	// addi r7,r8,-32256
	ctx.r7.s64 = ctx.r8.s64 + -32256;
	// stb r6,3655(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3655, ctx.r6.u8);
	// li r8,92
	ctx.r8.s64 = 92;
	// stb r10,3656(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3656, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3657(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3657, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3658(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3658, ctx.r10.u8);
	// stb r10,3659(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3659, ctx.r10.u8);
	// stb r10,3660(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3660, ctx.r10.u8);
	// stb r10,3661(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3661, ctx.r10.u8);
	// stb r10,3662(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3662, ctx.r10.u8);
	// stb r10,3663(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3663, ctx.r10.u8);
	// stb r10,3664(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3664, ctx.r10.u8);
	// stb r10,3665(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3665, ctx.r10.u8);
	// stb r10,3666(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3666, ctx.r10.u8);
	// stb r10,3667(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3667, ctx.r10.u8);
	// stb r10,3668(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3668, ctx.r10.u8);
	// stb r10,3669(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3669, ctx.r10.u8);
	// stb r10,3670(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3670, ctx.r10.u8);
	// stb r10,3671(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3671, ctx.r10.u8);
	// stb r10,3673(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3673, ctx.r10.u8);
	// stb r10,3674(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3674, ctx.r10.u8);
	// stb r10,3675(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3675, ctx.r10.u8);
	// stw r7,3684(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3684, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3680(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3680, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,3695(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3695, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,3676(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3676, ctx.r4.u32);
	// stb r10,3692(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3692, ctx.r10.u8);
	// stb r10,3693(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3693, ctx.r10.u8);
	// stb r10,3694(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3694, ctx.r10.u8);
	// stb r10,3696(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3696, ctx.r10.u8);
	// stb r10,3697(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3697, ctx.r10.u8);
	// stb r10,3698(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3698, ctx.r10.u8);
	// stb r10,3699(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3699, ctx.r10.u8);
	// stb r10,3700(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3700, ctx.r10.u8);
	// stw r6,3688(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3688, ctx.r6.u32);
	// stb r10,3701(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3701, ctx.r10.u8);
	// stb r10,3702(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3702, ctx.r10.u8);
	// stb r10,3703(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3703, ctx.r10.u8);
	// stb r10,3704(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3704, ctx.r10.u8);
	// stb r10,3705(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3705, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3706(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3706, ctx.r10.u8);
	// stb r10,3707(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3707, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,3712(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3712, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3708(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3708, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3709(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3709, ctx.r10.u8);
	// addi r7,r8,-32280
	ctx.r7.s64 = ctx.r8.s64 + -32280;
	// stb r10,3710(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3710, ctx.r10.u8);
	// li r8,93
	ctx.r8.s64 = 93;
	// stb r10,3711(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3711, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,3713(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3713, ctx.r10.u8);
	// stb r10,3714(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3714, ctx.r10.u8);
	// stb r10,3715(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3715, ctx.r10.u8);
	// stw r9,3728(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3728, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,3724(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3724, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3720(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3720, ctx.r8.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,3735(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3735, ctx.r7.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,3752(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3752, ctx.r9.u8);
	// stw r4,3716(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3716, ctx.r4.u32);
	// addi r9,r11,3713
	ctx.r9.s64 = ctx.r11.s64 + 3713;
	// stb r10,3732(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3732, ctx.r10.u8);
	// addi r7,r8,-32304
	ctx.r7.s64 = ctx.r8.s64 + -32304;
	// stb r10,3733(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3733, ctx.r10.u8);
	// addi r9,r11,3753
	ctx.r9.s64 = ctx.r11.s64 + 3753;
	// stb r10,3734(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3734, ctx.r10.u8);
	// addi r9,r11,3793
	ctx.r9.s64 = ctx.r11.s64 + 3793;
	// stb r10,3736(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3736, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3737(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3737, ctx.r10.u8);
	// li r8,94
	ctx.r8.s64 = 94;
	// stb r10,3738(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3738, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3739(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3739, ctx.r10.u8);
	// stb r10,3740(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3740, ctx.r10.u8);
	// stb r10,3741(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3741, ctx.r10.u8);
	// stb r10,3742(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3742, ctx.r10.u8);
	// stb r10,3743(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3743, ctx.r10.u8);
	// stb r10,3744(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3744, ctx.r10.u8);
	// stb r10,3745(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3745, ctx.r10.u8);
	// stb r10,3746(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3746, ctx.r10.u8);
	// stb r10,3747(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3747, ctx.r10.u8);
	// stb r10,3748(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3748, ctx.r10.u8);
	// stb r10,3749(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3749, ctx.r10.u8);
	// stb r10,3750(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3750, ctx.r10.u8);
	// stb r10,3751(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3751, ctx.r10.u8);
	// stb r10,3753(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3753, ctx.r10.u8);
	// stb r10,3754(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3754, ctx.r10.u8);
	// stb r10,3755(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3755, ctx.r10.u8);
	// stw r7,3764(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3764, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3760(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3760, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r9,3768(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3768, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r4,3756(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3756, ctx.r4.u32);
	// stb r10,3772(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3772, ctx.r10.u8);
	// stb r7,3775(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3775, ctx.r7.u8);
	// stb r10,3774(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3774, ctx.r10.u8);
	// stb r10,3773(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3773, ctx.r10.u8);
	// stb r10,3776(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3776, ctx.r10.u8);
	// stb r10,3777(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3777, ctx.r10.u8);
	// stb r10,3778(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3778, ctx.r10.u8);
	// stb r10,3779(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3779, ctx.r10.u8);
	// stb r10,3780(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3780, ctx.r10.u8);
	// stb r10,3781(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3781, ctx.r10.u8);
	// stb r10,3782(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3782, ctx.r10.u8);
	// stb r10,3783(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3783, ctx.r10.u8);
	// stb r10,3784(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3784, ctx.r10.u8);
	// stb r10,3785(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3785, ctx.r10.u8);
	// stb r10,3786(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3786, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3787(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3787, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,3788(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3788, ctx.r10.u8);
	// stb r9,3792(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3792, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3789(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3789, ctx.r10.u8);
	// addi r7,r8,-32324
	ctx.r7.s64 = ctx.r8.s64 + -32324;
	// stb r10,3790(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3790, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3791(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3791, ctx.r10.u8);
	// li r8,95
	ctx.r8.s64 = 95;
	// stb r10,3793(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3793, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,3794(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3794, ctx.r10.u8);
	// stb r10,3795(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3795, ctx.r10.u8);
	// stw r9,3808(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3808, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,3804(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3804, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// addi r9,r11,3833
	ctx.r9.s64 = ctx.r11.s64 + 3833;
	// stw r8,3800(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3800, ctx.r8.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,3815(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3815, ctx.r7.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r4,3796(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3796, ctx.r4.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,3812(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3812, ctx.r10.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r9,3832(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3832, ctx.r9.u8);
	// stb r10,3813(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3813, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,3816(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3816, ctx.r10.u8);
	// addi r7,r7,-32344
	ctx.r7.s64 = ctx.r7.s64 + -32344;
	// stb r10,3814(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3814, ctx.r10.u8);
	// li r8,96
	ctx.r8.s64 = 96;
	// stb r10,3817(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3817, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3818(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3818, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3819(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3819, ctx.r10.u8);
	// addi r9,r11,3873
	ctx.r9.s64 = ctx.r11.s64 + 3873;
	// stb r10,3820(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3820, ctx.r10.u8);
	// stb r10,3821(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3821, ctx.r10.u8);
	// stb r10,3822(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3822, ctx.r10.u8);
	// stb r10,3823(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3823, ctx.r10.u8);
	// stb r10,3824(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3824, ctx.r10.u8);
	// stb r10,3825(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3825, ctx.r10.u8);
	// stb r10,3826(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3826, ctx.r10.u8);
	// stb r10,3827(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3827, ctx.r10.u8);
	// stb r10,3829(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3829, ctx.r10.u8);
	// stb r10,3828(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3828, ctx.r10.u8);
	// stb r10,3830(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3830, ctx.r10.u8);
	// stb r10,3831(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3831, ctx.r10.u8);
	// stb r10,3833(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3833, ctx.r10.u8);
	// stb r10,3834(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3834, ctx.r10.u8);
	// stb r10,3835(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3835, ctx.r10.u8);
	// stw r7,3844(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3844, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3840(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3840, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,3855(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3855, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,3836(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3836, ctx.r4.u32);
	// stb r10,3852(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3852, ctx.r10.u8);
	// stb r10,3853(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3853, ctx.r10.u8);
	// stb r10,3854(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3854, ctx.r10.u8);
	// stb r10,3856(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3856, ctx.r10.u8);
	// stb r10,3857(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3857, ctx.r10.u8);
	// stb r10,3858(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3858, ctx.r10.u8);
	// stb r10,3859(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3859, ctx.r10.u8);
	// stb r10,3860(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3860, ctx.r10.u8);
	// stw r6,3848(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3848, ctx.r6.u32);
	// stb r10,3861(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3861, ctx.r10.u8);
	// stb r10,3862(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3862, ctx.r10.u8);
	// stb r10,3863(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3863, ctx.r10.u8);
	// stb r10,3864(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3864, ctx.r10.u8);
	// stb r10,3865(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3865, ctx.r10.u8);
	// stb r10,3866(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3866, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,3867(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3867, ctx.r10.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r10,3868(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3868, ctx.r10.u8);
	// stb r8,3872(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3872, ctx.r8.u8);
	// li r8,97
	ctx.r8.s64 = 97;
	// stb r10,3869(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3869, ctx.r10.u8);
	// addi r7,r7,-32368
	ctx.r7.s64 = ctx.r7.s64 + -32368;
	// stb r10,3870(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3870, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,3871(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3871, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,3873(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3873, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3874(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3874, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3875(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3875, ctx.r10.u8);
	// stw r7,3884(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3884, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3880(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3880, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r7,3895(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3895, ctx.r7.u8);
	// stw r4,3876(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3876, ctx.r4.u32);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,3892(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3892, ctx.r10.u8);
	// addi r7,r8,-32388
	ctx.r7.s64 = ctx.r8.s64 + -32388;
	// stb r10,3893(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3893, ctx.r10.u8);
	// li r8,98
	ctx.r8.s64 = 98;
	// stb r10,3894(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3894, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3896(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3896, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3897(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3897, ctx.r10.u8);
	// addi r9,r11,3913
	ctx.r9.s64 = ctx.r11.s64 + 3913;
	// stb r10,3898(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3898, ctx.r10.u8);
	// addi r9,r11,3953
	ctx.r9.s64 = ctx.r11.s64 + 3953;
	// stb r10,3899(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3899, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3900(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3900, ctx.r10.u8);
	// stw r6,3888(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3888, ctx.r6.u32);
	// stb r10,3901(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3901, ctx.r10.u8);
	// stb r10,3902(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3902, ctx.r10.u8);
	// stb r10,3903(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3903, ctx.r10.u8);
	// stb r10,3904(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3904, ctx.r10.u8);
	// stb r6,3912(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3912, ctx.r6.u8);
	// stb r10,3905(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3905, ctx.r10.u8);
	// stb r10,3906(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3906, ctx.r10.u8);
	// stb r10,3907(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3907, ctx.r10.u8);
	// stb r10,3908(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3908, ctx.r10.u8);
	// stb r10,3909(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3909, ctx.r10.u8);
	// stb r10,3910(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3910, ctx.r10.u8);
	// stb r10,3911(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3911, ctx.r10.u8);
	// stb r10,3913(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3913, ctx.r10.u8);
	// stb r10,3914(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3914, ctx.r10.u8);
	// stb r10,3915(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3915, ctx.r10.u8);
	// stw r7,3924(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3924, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3920(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3920, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,3916(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3916, ctx.r4.u32);
	// stw r6,3928(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3928, ctx.r6.u32);
	// stb r10,3932(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3932, ctx.r10.u8);
	// stb r10,3933(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3933, ctx.r10.u8);
	// stb r10,3934(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3934, ctx.r10.u8);
	// stb r10,3936(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3936, ctx.r10.u8);
	// stb r7,3935(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3935, ctx.r7.u8);
	// stb r10,3937(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3937, ctx.r10.u8);
	// stb r10,3938(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3938, ctx.r10.u8);
	// stb r10,3939(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3939, ctx.r10.u8);
	// stb r10,3940(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3940, ctx.r10.u8);
	// stb r10,3941(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3941, ctx.r10.u8);
	// stb r10,3942(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3942, ctx.r10.u8);
	// stb r10,3943(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3943, ctx.r10.u8);
	// stb r10,3944(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3944, ctx.r10.u8);
	// stb r10,3945(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3945, ctx.r10.u8);
	// stb r10,3946(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3946, ctx.r10.u8);
	// stb r10,3947(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3947, ctx.r10.u8);
	// stb r10,3948(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3948, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,3949(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3949, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,3950(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3950, ctx.r10.u8);
	// stb r9,3952(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3952, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3951(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3951, ctx.r10.u8);
	// addi r7,r8,-32408
	ctx.r7.s64 = ctx.r8.s64 + -32408;
	// stb r10,3953(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3953, ctx.r10.u8);
	// li r8,99
	ctx.r8.s64 = 99;
	// stb r10,3954(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3954, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3955(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3955, ctx.r10.u8);
	// stw r7,3964(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3964, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r6,3968(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3968, ctx.r6.u32);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r7,3975(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3975, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,3960(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3960, ctx.r8.u32);
	// lis r6,-32247
	ctx.r6.s64 = -2113339392;
	// stw r4,3956(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3956, ctx.r4.u32);
	// stb r7,3992(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3992, ctx.r7.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,3972(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3972, ctx.r10.u8);
	// addi r7,r6,-32428
	ctx.r7.s64 = ctx.r6.s64 + -32428;
	// stb r10,3973(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3973, ctx.r10.u8);
	// li r8,100
	ctx.r8.s64 = 100;
	// stb r10,3974(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3974, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,3976(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3976, ctx.r10.u8);
	// addi r9,r11,3993
	ctx.r9.s64 = ctx.r11.s64 + 3993;
	// stb r10,3978(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3978, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3977(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3977, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,3980(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3980, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,3979(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3979, ctx.r10.u8);
	// stb r10,3981(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3981, ctx.r10.u8);
	// stb r10,3982(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3982, ctx.r10.u8);
	// stb r10,3983(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3983, ctx.r10.u8);
	// stb r10,3984(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3984, ctx.r10.u8);
	// stb r10,3985(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3985, ctx.r10.u8);
	// stb r10,3986(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3986, ctx.r10.u8);
	// stb r10,3987(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3987, ctx.r10.u8);
	// stb r10,3988(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3988, ctx.r10.u8);
	// stb r10,3989(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3989, ctx.r10.u8);
	// stb r10,3990(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3990, ctx.r10.u8);
	// stb r10,3991(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3991, ctx.r10.u8);
	// stb r10,3993(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3993, ctx.r10.u8);
	// stb r10,3994(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3994, ctx.r10.u8);
	// stb r10,3995(r11)
	PPC_STORE_U8(ctx.r11.u32 + 3995, ctx.r10.u8);
	// stw r7,4004(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4004, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,4000(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4000, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,4015(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4015, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,3996(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3996, ctx.r4.u32);
	// stb r10,4012(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4012, ctx.r10.u8);
	// stb r10,4013(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4013, ctx.r10.u8);
	// stb r10,4014(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4014, ctx.r10.u8);
	// stb r10,4016(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4016, ctx.r10.u8);
	// stb r10,4017(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4017, ctx.r10.u8);
	// stb r10,4018(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4018, ctx.r10.u8);
	// stb r10,4019(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4019, ctx.r10.u8);
	// stb r10,4020(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4020, ctx.r10.u8);
	// stw r6,4008(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4008, ctx.r6.u32);
	// stb r10,4021(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4021, ctx.r10.u8);
	// stb r10,4022(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4022, ctx.r10.u8);
	// stb r10,4023(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4023, ctx.r10.u8);
	// stb r10,4024(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4024, ctx.r10.u8);
	// stb r6,4032(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4032, ctx.r6.u8);
	// stb r10,4025(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4025, ctx.r10.u8);
	// stb r10,4026(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4026, ctx.r10.u8);
	// stb r10,4027(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4027, ctx.r10.u8);
	// stb r10,4028(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4028, ctx.r10.u8);
	// stb r10,4029(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4029, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,4030(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4030, ctx.r10.u8);
	// addi r9,r11,4033
	ctx.r9.s64 = ctx.r11.s64 + 4033;
	// stb r10,4031(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4031, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4033(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4033, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4034(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4034, ctx.r10.u8);
	// addi r7,r8,-32452
	ctx.r7.s64 = ctx.r8.s64 + -32452;
	// stb r10,4035(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4035, ctx.r10.u8);
	// stw r9,4048(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4048, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,4044(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4044, ctx.r7.u32);
	// li r8,101
	ctx.r8.s64 = 101;
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r4,4036(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4036, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,4040(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4040, ctx.r8.u32);
	// stb r7,4055(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4055, ctx.r7.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,4072(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4072, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4052(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4052, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4054(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4054, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,4053(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4053, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,4056(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4056, ctx.r10.u8);
	// addi r7,r8,-32472
	ctx.r7.s64 = ctx.r8.s64 + -32472;
	// stb r10,4057(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4057, ctx.r10.u8);
	// li r8,102
	ctx.r8.s64 = 102;
	// stb r10,4058(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4058, ctx.r10.u8);
	// stb r10,4059(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4059, ctx.r10.u8);
	// stb r10,4060(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4060, ctx.r10.u8);
	// stb r10,4061(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4061, ctx.r10.u8);
	// stb r10,4062(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4062, ctx.r10.u8);
	// stb r10,4063(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4063, ctx.r10.u8);
	// stb r10,4064(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4064, ctx.r10.u8);
	// stb r10,4065(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4065, ctx.r10.u8);
	// stb r10,4066(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4066, ctx.r10.u8);
	// stb r10,4067(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4067, ctx.r10.u8);
	// stb r10,4068(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4068, ctx.r10.u8);
	// stb r10,4069(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4069, ctx.r10.u8);
	// stb r10,4070(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4070, ctx.r10.u8);
	// stb r10,4071(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4071, ctx.r10.u8);
	// stb r10,4073(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4073, ctx.r10.u8);
	// stb r10,4074(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4074, ctx.r10.u8);
	// stb r10,4075(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4075, ctx.r10.u8);
	// stw r9,4088(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4088, ctx.r9.u32);
	// addi r9,r11,4073
	ctx.r9.s64 = ctx.r11.s64 + 4073;
	// addi r9,r11,4113
	ctx.r9.s64 = ctx.r11.s64 + 4113;
	// stw r8,4080(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4080, ctx.r8.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r7,4084(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4084, ctx.r7.u32);
	// stw r4,4076(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4076, ctx.r4.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,4095(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4095, ctx.r9.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,4092(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4092, ctx.r10.u8);
	// stb r10,4093(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4093, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4094(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4094, ctx.r10.u8);
	// stb r10,4096(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4096, ctx.r10.u8);
	// stb r10,4097(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4097, ctx.r10.u8);
	// stb r10,4098(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4098, ctx.r10.u8);
	// stb r10,4099(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4099, ctx.r10.u8);
	// stb r10,4100(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4100, ctx.r10.u8);
	// stb r10,4101(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4101, ctx.r10.u8);
	// stb r10,4102(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4102, ctx.r10.u8);
	// stb r10,4103(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4103, ctx.r10.u8);
	// stb r10,4104(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4104, ctx.r10.u8);
	// stb r10,4105(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4105, ctx.r10.u8);
	// stb r10,4106(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4106, ctx.r10.u8);
	// stb r10,4107(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4107, ctx.r10.u8);
	// stb r10,4109(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4109, ctx.r10.u8);
	// stb r10,4108(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4108, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,4112(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4112, ctx.r9.u8);
	// stb r10,4110(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4110, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4111(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4111, ctx.r10.u8);
	// addi r7,r8,-32492
	ctx.r7.s64 = ctx.r8.s64 + -32492;
	// stb r10,4113(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4113, ctx.r10.u8);
	// li r8,103
	ctx.r8.s64 = 103;
	// stb r10,4114(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4114, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,4115(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4115, ctx.r10.u8);
	// stw r7,4124(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4124, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,4120(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4120, ctx.r8.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r7,4135(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4135, ctx.r7.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,4152(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4152, ctx.r9.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stw r4,4116(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4116, ctx.r4.u32);
	// stb r10,4132(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4132, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,4133(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4133, ctx.r10.u8);
	// addi r7,r8,-32516
	ctx.r7.s64 = ctx.r8.s64 + -32516;
	// stb r10,4134(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4134, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4136(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4136, ctx.r10.u8);
	// li r8,104
	ctx.r8.s64 = 104;
	// stb r10,4137(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4137, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4138(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4138, ctx.r10.u8);
	// stb r10,4139(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4139, ctx.r10.u8);
	// stb r10,4140(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4140, ctx.r10.u8);
	// stw r6,4128(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4128, ctx.r6.u32);
	// stb r10,4141(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4141, ctx.r10.u8);
	// stb r10,4142(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4142, ctx.r10.u8);
	// stb r10,4143(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4143, ctx.r10.u8);
	// stb r10,4144(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4144, ctx.r10.u8);
	// stb r10,4145(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4145, ctx.r10.u8);
	// stb r10,4146(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4146, ctx.r10.u8);
	// stb r10,4147(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4147, ctx.r10.u8);
	// stb r10,4148(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4148, ctx.r10.u8);
	// stb r10,4149(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4149, ctx.r10.u8);
	// stb r10,4150(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4150, ctx.r10.u8);
	// stb r10,4151(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4151, ctx.r10.u8);
	// stb r10,4153(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4153, ctx.r10.u8);
	// stb r10,4154(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4154, ctx.r10.u8);
	// stb r10,4155(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4155, ctx.r10.u8);
	// stw r7,4164(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4164, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,4160(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4160, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r9,4168(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4168, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r7,4175(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4175, ctx.r7.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stw r4,4156(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4156, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4172(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4172, ctx.r10.u8);
	// mr r8,r4
	ctx.r8.u64 = ctx.r4.u64;
	// stb r10,4173(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4173, ctx.r10.u8);
	// stb r10,4174(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4174, ctx.r10.u8);
	// stb r10,4176(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4176, ctx.r10.u8);
	// stb r10,4177(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4177, ctx.r10.u8);
	// stb r10,4178(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4178, ctx.r10.u8);
	// stb r10,4179(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4179, ctx.r10.u8);
	// stb r10,4180(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4180, ctx.r10.u8);
	// stb r10,4181(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4181, ctx.r10.u8);
	// stb r10,4182(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4182, ctx.r10.u8);
	// stb r10,4183(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4183, ctx.r10.u8);
	// stb r10,4184(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4184, ctx.r10.u8);
	// stb r10,4185(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4185, ctx.r10.u8);
	// stb r10,4186(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4186, ctx.r10.u8);
	// stb r10,4187(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4187, ctx.r10.u8);
	// stb r10,4188(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4188, ctx.r10.u8);
	// stb r10,4189(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4189, ctx.r10.u8);
	// stb r10,4190(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4190, ctx.r10.u8);
	// stb r10,4191(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4191, ctx.r10.u8);
	// stb r9,4192(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4192, ctx.r9.u8);
	// addi r8,r7,-32540
	ctx.r8.s64 = ctx.r7.s64 + -32540;
	// stb r10,4193(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4193, ctx.r10.u8);
	// addi r9,r11,4153
	ctx.r9.s64 = ctx.r11.s64 + 4153;
	// stb r10,4194(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4194, ctx.r10.u8);
	// addi r9,r11,4193
	ctx.r9.s64 = ctx.r11.s64 + 4193;
	// stb r10,4195(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4195, ctx.r10.u8);
	// li r9,105
	ctx.r9.s64 = 105;
	// stw r8,4204(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4204, ctx.r8.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r4,4196(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4196, ctx.r4.u32);
	// stw r9,4200(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4200, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,4208(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4208, ctx.r8.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4212(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4212, ctx.r10.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,4215(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4215, ctx.r7.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,4232(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4232, ctx.r9.u8);
	// stb r10,4213(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4213, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4214(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4214, ctx.r10.u8);
	// addi r7,r8,-32560
	ctx.r7.s64 = ctx.r8.s64 + -32560;
	// stb r10,4216(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4216, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4217(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4217, ctx.r10.u8);
	// li r8,106
	ctx.r8.s64 = 106;
	// stb r10,4218(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4218, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,4219(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4219, ctx.r10.u8);
	// stb r10,4220(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4220, ctx.r10.u8);
	// stb r10,4221(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4221, ctx.r10.u8);
	// stb r10,4222(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4222, ctx.r10.u8);
	// stb r10,4223(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4223, ctx.r10.u8);
	// stb r10,4224(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4224, ctx.r10.u8);
	// stb r10,4225(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4225, ctx.r10.u8);
	// stb r10,4226(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4226, ctx.r10.u8);
	// stb r10,4227(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4227, ctx.r10.u8);
	// stb r10,4228(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4228, ctx.r10.u8);
	// stb r10,4229(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4229, ctx.r10.u8);
	// stb r10,4230(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4230, ctx.r10.u8);
	// stb r10,4231(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4231, ctx.r10.u8);
	// stb r10,4233(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4233, ctx.r10.u8);
	// stb r10,4234(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4234, ctx.r10.u8);
	// stb r10,4235(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4235, ctx.r10.u8);
	// stw r9,4248(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4248, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,4244(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4244, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// addi r9,r11,4233
	ctx.r9.s64 = ctx.r11.s64 + 4233;
	// stw r8,4240(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4240, ctx.r8.u32);
	// addi r9,r11,4273
	ctx.r9.s64 = ctx.r11.s64 + 4273;
	// stb r7,4255(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4255, ctx.r7.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r4,4236(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4236, ctx.r4.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,4252(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4252, ctx.r10.u8);
	// stb r10,4254(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4254, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,4253(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4253, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4256(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4256, ctx.r10.u8);
	// stb r10,4257(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4257, ctx.r10.u8);
	// stb r10,4258(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4258, ctx.r10.u8);
	// stb r10,4259(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4259, ctx.r10.u8);
	// stb r10,4260(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4260, ctx.r10.u8);
	// stb r10,4261(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4261, ctx.r10.u8);
	// stb r10,4262(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4262, ctx.r10.u8);
	// stb r10,4263(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4263, ctx.r10.u8);
	// stb r10,4264(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4264, ctx.r10.u8);
	// stb r10,4265(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4265, ctx.r10.u8);
	// stb r10,4266(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4266, ctx.r10.u8);
	// stb r10,4267(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4267, ctx.r10.u8);
	// stb r10,4268(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4268, ctx.r10.u8);
	// stb r10,4269(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4269, ctx.r10.u8);
	// stb r10,4270(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4270, ctx.r10.u8);
	// stb r10,4271(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4271, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,4272(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4272, ctx.r9.u8);
	// stb r10,4273(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4273, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,4274(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4274, ctx.r10.u8);
	// addi r7,r8,-32580
	ctx.r7.s64 = ctx.r8.s64 + -32580;
	// stb r10,4275(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4275, ctx.r10.u8);
	// li r8,107
	ctx.r8.s64 = 107;
	// stw r7,4284(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4284, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r6,4288(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4288, ctx.r6.u32);
	// stw r8,4280(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4280, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,4295(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4295, ctx.r7.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,4276(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4276, ctx.r4.u32);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r8,4312(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4312, ctx.r8.u8);
	// stb r10,4292(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4292, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4293(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4293, ctx.r10.u8);
	// addi r7,r7,-32604
	ctx.r7.s64 = ctx.r7.s64 + -32604;
	// stb r10,4294(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4294, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,4296(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4296, ctx.r10.u8);
	// li r8,108
	ctx.r8.s64 = 108;
	// stb r10,4297(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4297, ctx.r10.u8);
	// addi r9,r11,4313
	ctx.r9.s64 = ctx.r11.s64 + 4313;
	// stb r10,4298(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4298, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,4299(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4299, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,4300(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4300, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,4301(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4301, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4302(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4302, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,4303(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4303, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4304(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4304, ctx.r10.u8);
	// stb r10,4305(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4305, ctx.r10.u8);
	// stb r10,4306(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4306, ctx.r10.u8);
	// stb r10,4307(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4307, ctx.r10.u8);
	// stb r10,4308(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4308, ctx.r10.u8);
	// stb r10,4309(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4309, ctx.r10.u8);
	// stb r10,4310(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4310, ctx.r10.u8);
	// stb r10,4311(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4311, ctx.r10.u8);
	// stb r10,4313(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4313, ctx.r10.u8);
	// stb r10,4314(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4314, ctx.r10.u8);
	// stb r10,4315(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4315, ctx.r10.u8);
	// stw r7,4324(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4324, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,4320(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4320, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,4335(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4335, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stw r4,4316(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4316, ctx.r4.u32);
	// stb r10,4332(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4332, ctx.r10.u8);
	// stb r10,4333(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4333, ctx.r10.u8);
	// stb r10,4334(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4334, ctx.r10.u8);
	// stw r6,4328(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4328, ctx.r6.u32);
	// stb r10,4336(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4336, ctx.r10.u8);
	// stb r10,4337(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4337, ctx.r10.u8);
	// stb r10,4338(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4338, ctx.r10.u8);
	// stb r10,4339(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4339, ctx.r10.u8);
	// stb r10,4340(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4340, ctx.r10.u8);
	// stb r10,4341(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4341, ctx.r10.u8);
	// stb r10,4342(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4342, ctx.r10.u8);
	// stb r10,4343(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4343, ctx.r10.u8);
	// stb r10,4344(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4344, ctx.r10.u8);
	// stb r6,4352(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4352, ctx.r6.u8);
	// stb r10,4345(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4345, ctx.r10.u8);
	// stb r10,4346(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4346, ctx.r10.u8);
	// stb r10,4347(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4347, ctx.r10.u8);
	// stb r10,4348(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4348, ctx.r10.u8);
	// stb r10,4349(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4349, ctx.r10.u8);
	// stb r10,4350(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4350, ctx.r10.u8);
	// stb r10,4351(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4351, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,4353(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4353, ctx.r10.u8);
	// addi r9,r11,4353
	ctx.r9.s64 = ctx.r11.s64 + 4353;
	// stb r10,4354(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4354, ctx.r10.u8);
	// addi r9,r11,4393
	ctx.r9.s64 = ctx.r11.s64 + 4393;
	// stb r10,4355(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4355, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// addi r7,r8,-32624
	ctx.r7.s64 = ctx.r8.s64 + -32624;
	// li r8,109
	ctx.r8.s64 = 109;
	// stw r9,4368(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4368, ctx.r9.u32);
	// stw r7,4364(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4364, ctx.r7.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r8,4360(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4360, ctx.r8.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r4,4356(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4356, ctx.r4.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,4375(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4375, ctx.r7.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r9,4392(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4392, ctx.r9.u8);
	// stb r10,4372(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4372, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,4373(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4373, ctx.r10.u8);
	// addi r7,r8,-32648
	ctx.r7.s64 = ctx.r8.s64 + -32648;
	// stb r10,4374(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4374, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,4376(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4376, ctx.r10.u8);
	// li r8,110
	ctx.r8.s64 = 110;
	// stb r10,4377(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4377, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4378(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4378, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,4379(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4379, ctx.r10.u8);
	// addi r9,r11,4433
	ctx.r9.s64 = ctx.r11.s64 + 4433;
	// stb r10,4380(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4380, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,4381(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4381, ctx.r10.u8);
	// stb r10,4382(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4382, ctx.r10.u8);
	// stb r10,4383(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4383, ctx.r10.u8);
	// stb r10,4384(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4384, ctx.r10.u8);
	// stb r10,4385(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4385, ctx.r10.u8);
	// stb r10,4386(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4386, ctx.r10.u8);
	// stb r10,4387(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4387, ctx.r10.u8);
	// stb r10,4389(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4389, ctx.r10.u8);
	// stb r10,4388(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4388, ctx.r10.u8);
	// stb r10,4390(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4390, ctx.r10.u8);
	// stb r10,4391(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4391, ctx.r10.u8);
	// stb r10,4393(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4393, ctx.r10.u8);
	// stb r10,4394(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4394, ctx.r10.u8);
	// stb r10,4395(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4395, ctx.r10.u8);
	// stw r7,4404(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4404, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r6,4408(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4408, ctx.r6.u32);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r7,4415(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4415, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stw r8,4400(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4400, ctx.r8.u32);
	// stw r4,4396(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4396, ctx.r4.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r10,4412(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4412, ctx.r10.u8);
	// addi r7,r7,-32672
	ctx.r7.s64 = ctx.r7.s64 + -32672;
	// stb r10,4413(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4413, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,4414(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4414, ctx.r10.u8);
	// stb r10,4416(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4416, ctx.r10.u8);
	// stb r10,4417(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4417, ctx.r10.u8);
	// stb r10,4418(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4418, ctx.r10.u8);
	// stb r10,4420(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4420, ctx.r10.u8);
	// stb r10,4419(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4419, ctx.r10.u8);
	// stb r10,4421(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4421, ctx.r10.u8);
	// stb r10,4422(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4422, ctx.r10.u8);
	// stb r10,4423(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4423, ctx.r10.u8);
	// stb r10,4424(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4424, ctx.r10.u8);
	// stb r10,4425(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4425, ctx.r10.u8);
	// stb r10,4426(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4426, ctx.r10.u8);
	// stb r10,4427(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4427, ctx.r10.u8);
	// stb r10,4428(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4428, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4429(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4429, ctx.r10.u8);
	// stb r10,4430(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4430, ctx.r10.u8);
	// li r8,111
	ctx.r8.s64 = 111;
	// stb r9,4432(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4432, ctx.r9.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4431(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4431, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,4433(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4433, ctx.r10.u8);
	// addi r9,r11,4473
	ctx.r9.s64 = ctx.r11.s64 + 4473;
	// stb r10,4434(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4434, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4435(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4435, ctx.r10.u8);
	// stw r7,4444(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4444, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,4440(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4440, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,4455(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4455, ctx.r7.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stw r4,4436(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4436, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4452(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4452, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r10,4453(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4453, ctx.r10.u8);
	// addi r7,r8,-32696
	ctx.r7.s64 = ctx.r8.s64 + -32696;
	// stb r10,4454(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4454, ctx.r10.u8);
	// li r8,112
	ctx.r8.s64 = 112;
	// stb r10,4456(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4456, ctx.r10.u8);
	// stb r10,4457(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4457, ctx.r10.u8);
	// stb r10,4458(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4458, ctx.r10.u8);
	// stb r10,4459(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4459, ctx.r10.u8);
	// stb r10,4460(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4460, ctx.r10.u8);
	// stw r6,4448(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4448, ctx.r6.u32);
	// stb r10,4461(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4461, ctx.r10.u8);
	// stb r10,4462(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4462, ctx.r10.u8);
	// stb r10,4463(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4463, ctx.r10.u8);
	// stb r10,4464(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4464, ctx.r10.u8);
	// stb r6,4472(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4472, ctx.r6.u8);
	// stb r10,4465(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4465, ctx.r10.u8);
	// stb r10,4466(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4466, ctx.r10.u8);
	// stb r10,4467(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4467, ctx.r10.u8);
	// stb r10,4468(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4468, ctx.r10.u8);
	// stb r10,4469(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4469, ctx.r10.u8);
	// stb r10,4470(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4470, ctx.r10.u8);
	// stb r10,4471(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4471, ctx.r10.u8);
	// stb r10,4473(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4473, ctx.r10.u8);
	// stb r10,4474(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4474, ctx.r10.u8);
	// stb r10,4475(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4475, ctx.r10.u8);
	// stw r9,4488(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4488, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r7,4484(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4484, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,4480(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4480, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r9,4512(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4512, ctx.r9.u8);
	// stw r4,4476(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4476, ctx.r4.u32);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,4492(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4492, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4493(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4493, ctx.r10.u8);
	// stb r10,4494(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4494, ctx.r10.u8);
	// stb r10,4496(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4496, ctx.r10.u8);
	// stb r7,4495(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4495, ctx.r7.u8);
	// stb r10,4497(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4497, ctx.r10.u8);
	// stb r10,4498(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4498, ctx.r10.u8);
	// stb r10,4499(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4499, ctx.r10.u8);
	// stb r10,4500(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4500, ctx.r10.u8);
	// stb r10,4501(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4501, ctx.r10.u8);
	// stb r10,4502(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4502, ctx.r10.u8);
	// stb r10,4503(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4503, ctx.r10.u8);
	// stb r10,4504(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4504, ctx.r10.u8);
	// stb r10,4505(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4505, ctx.r10.u8);
	// stb r10,4506(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4506, ctx.r10.u8);
	// stb r10,4507(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4507, ctx.r10.u8);
	// stb r10,4508(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4508, ctx.r10.u8);
	// stb r10,4509(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4509, ctx.r10.u8);
	// stb r10,4510(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4510, ctx.r10.u8);
	// stb r10,4511(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4511, ctx.r10.u8);
	// stb r10,4513(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4513, ctx.r10.u8);
	// addi r7,r8,-32716
	ctx.r7.s64 = ctx.r8.s64 + -32716;
	// stb r10,4514(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4514, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4515(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4515, ctx.r10.u8);
	// li r8,113
	ctx.r8.s64 = 113;
	// stw r9,4528(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4528, ctx.r9.u32);
	// addi r9,r11,4513
	ctx.r9.s64 = ctx.r11.s64 + 4513;
	// stw r7,4524(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4524, ctx.r7.u32);
	// stw r8,4520(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4520, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// addi r9,r11,4553
	ctx.r9.s64 = ctx.r11.s64 + 4553;
	// stw r4,4516(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4516, ctx.r4.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4532(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4532, ctx.r10.u8);
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r10,4533(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4533, ctx.r10.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r9,4535(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4535, ctx.r9.u8);
	// lis r7,-32247
	ctx.r7.s64 = -2113339392;
	// stb r8,4552(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4552, ctx.r8.u8);
	// stb r10,4534(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4534, ctx.r10.u8);
	// li r8,114
	ctx.r8.s64 = 114;
	// stb r10,4536(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4536, ctx.r10.u8);
	// addi r7,r7,-32740
	ctx.r7.s64 = ctx.r7.s64 + -32740;
	// stb r10,4537(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4537, ctx.r10.u8);
	// mr r6,r10
	ctx.r6.u64 = ctx.r10.u64;
	// stb r10,4538(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4538, ctx.r10.u8);
	// li r6,1
	ctx.r6.s64 = 1;
	// stb r10,4539(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4539, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,4540(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4540, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4541(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4541, ctx.r10.u8);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stb r10,4542(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4542, ctx.r10.u8);
	// stb r10,4543(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4543, ctx.r10.u8);
	// stb r10,4544(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4544, ctx.r10.u8);
	// stb r10,4545(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4545, ctx.r10.u8);
	// stb r10,4546(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4546, ctx.r10.u8);
	// stb r10,4547(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4547, ctx.r10.u8);
	// stb r10,4548(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4548, ctx.r10.u8);
	// stb r10,4549(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4549, ctx.r10.u8);
	// stb r10,4550(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4550, ctx.r10.u8);
	// stb r10,4551(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4551, ctx.r10.u8);
	// stb r10,4553(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4553, ctx.r10.u8);
	// stb r10,4554(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4554, ctx.r10.u8);
	// stb r10,4555(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4555, ctx.r10.u8);
	// stw r8,4560(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4560, ctx.r8.u32);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r7,4564(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4564, ctx.r7.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// li r8,1
	ctx.r8.s64 = 1;
	// stw r4,4556(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4556, ctx.r4.u32);
	// stb r7,4575(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4575, ctx.r7.u8);
	// mr r7,r10
	ctx.r7.u64 = ctx.r10.u64;
	// stb r8,4592(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4592, ctx.r8.u8);
	// addi r7,r11,4593
	ctx.r7.s64 = ctx.r11.s64 + 4593;
	// stb r10,4572(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4572, ctx.r10.u8);
	// lis r8,-32247
	ctx.r8.s64 = -2113339392;
	// stb r10,4573(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4573, ctx.r10.u8);
	// stb r10,4574(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4574, ctx.r10.u8);
	// stb r10,4576(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4576, ctx.r10.u8);
	// stb r10,4577(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4577, ctx.r10.u8);
	// stb r10,4578(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4578, ctx.r10.u8);
	// stb r10,4579(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4579, ctx.r10.u8);
	// stb r10,4580(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4580, ctx.r10.u8);
	// stw r6,4568(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4568, ctx.r6.u32);
	// stb r10,4581(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4581, ctx.r10.u8);
	// stb r10,4582(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4582, ctx.r10.u8);
	// stb r10,4583(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4583, ctx.r10.u8);
	// stb r10,4584(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4584, ctx.r10.u8);
	// stb r10,4585(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4585, ctx.r10.u8);
	// stb r10,4586(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4586, ctx.r10.u8);
	// stb r10,4587(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4587, ctx.r10.u8);
	// stb r10,4588(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4588, ctx.r10.u8);
	// stb r10,4589(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4589, ctx.r10.u8);
	// stb r10,4590(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4590, ctx.r10.u8);
	// stb r10,4591(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4591, ctx.r10.u8);
	// stb r10,4593(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4593, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4594(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4594, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4595(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4595, ctx.r10.u8);
	// addi r7,r8,-32764
	ctx.r7.s64 = ctx.r8.s64 + -32764;
	// stw r9,4608(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4608, ctx.r9.u32);
	// li r8,115
	ctx.r8.s64 = 115;
	// stw r4,4596(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4596, ctx.r4.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,4604(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4604, ctx.r7.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r8,4600(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4600, ctx.r8.u32);
	// li r7,1
	ctx.r7.s64 = 1;
	// stb r10,4612(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4612, ctx.r10.u8);
	// stb r9,4632(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4632, ctx.r9.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stb r7,4615(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4615, ctx.r7.u8);
	// lis r8,-32248
	ctx.r8.s64 = -2113404928;
	// stb r10,4614(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4614, ctx.r10.u8);
	// addi r9,r11,4633
	ctx.r9.s64 = ctx.r11.s64 + 4633;
	// stb r10,4613(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4613, ctx.r10.u8);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4616(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4616, ctx.r10.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stb r10,4617(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4617, ctx.r10.u8);
	// addi r7,r8,32748
	ctx.r7.s64 = ctx.r8.s64 + 32748;
	// stb r10,4618(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4618, ctx.r10.u8);
	// li r8,116
	ctx.r8.s64 = 116;
	// stb r10,4619(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4619, ctx.r10.u8);
	// stb r10,4620(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4620, ctx.r10.u8);
	// stb r10,4621(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4621, ctx.r10.u8);
	// stb r10,4622(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4622, ctx.r10.u8);
	// stb r10,4623(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4623, ctx.r10.u8);
	// stb r10,4624(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4624, ctx.r10.u8);
	// stb r10,4625(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4625, ctx.r10.u8);
	// stb r10,4626(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4626, ctx.r10.u8);
	// stb r10,4627(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4627, ctx.r10.u8);
	// stb r10,4628(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4628, ctx.r10.u8);
	// stb r10,4629(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4629, ctx.r10.u8);
	// stb r10,4630(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4630, ctx.r10.u8);
	// stb r10,4631(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4631, ctx.r10.u8);
	// stb r10,4633(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4633, ctx.r10.u8);
	// stb r10,4634(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4634, ctx.r10.u8);
	// stb r10,4635(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4635, ctx.r10.u8);
	// stw r9,4648(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4648, ctx.r9.u32);
	// mr r9,r10
	ctx.r9.u64 = ctx.r10.u64;
	// stw r7,4644(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4644, ctx.r7.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// li r7,1
	ctx.r7.s64 = 1;
	// stw r8,4640(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4640, ctx.r8.u32);
	// stb r9,4672(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4672, ctx.r9.u8);
	// mr r8,r10
	ctx.r8.u64 = ctx.r10.u64;
	// stw r4,4636(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4636, ctx.r4.u32);
	// mr r9,r4
	ctx.r9.u64 = ctx.r4.u64;
	// stb r10,4652(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4652, ctx.r10.u8);
	// stb r10,4653(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4653, ctx.r10.u8);
	// stb r10,4654(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4654, ctx.r10.u8);
	// stb r10,4656(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4656, ctx.r10.u8);
	// stb r7,4655(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4655, ctx.r7.u8);
	// stb r10,4657(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4657, ctx.r10.u8);
	// stb r10,4658(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4658, ctx.r10.u8);
	// stb r10,4659(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4659, ctx.r10.u8);
	// stb r10,4660(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4660, ctx.r10.u8);
	// stb r10,4661(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4661, ctx.r10.u8);
	// stb r10,4662(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4662, ctx.r10.u8);
	// stb r10,4663(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4663, ctx.r10.u8);
	// stb r10,4664(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4664, ctx.r10.u8);
	// stb r10,4665(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4665, ctx.r10.u8);
	// stb r10,4666(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4666, ctx.r10.u8);
	// stb r10,4667(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4667, ctx.r10.u8);
	// stb r10,4668(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4668, ctx.r10.u8);
	// stb r10,4669(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4669, ctx.r10.u8);
	// stb r10,4671(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4671, ctx.r10.u8);
	// stb r10,4670(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4670, ctx.r10.u8);
	// stb r10,4673(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4673, ctx.r10.u8);
	// stb r10,4674(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4674, ctx.r10.u8);
	// stb r10,4675(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4675, ctx.r10.u8);
	// addi r10,r11,4673
	ctx.r10.s64 = ctx.r11.s64 + 4673;
	// stw r4,4676(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4676, ctx.r4.u32);
	// ld r31,-8(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831554F0"))) PPC_WEAK_FUNC(sub_831554F0);
PPC_FUNC_IMPL(__imp__sub_831554F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12967
	ctx.r3.s64 = ctx.r11.s64 + 12967;
	// b 0x8270dbc8
	sub_8270DBC8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831554FC"))) PPC_WEAK_FUNC(sub_831554FC);
PPC_FUNC_IMPL(__imp__sub_831554FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155500"))) PPC_WEAK_FUNC(sub_83155500);
PPC_FUNC_IMPL(__imp__sub_83155500) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,13128
	ctx.r3.s64 = ctx.r11.s64 + 13128;
	// b 0x8270dc40
	sub_8270DC40(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315550C"))) PPC_WEAK_FUNC(sub_8315550C);
PPC_FUNC_IMPL(__imp__sub_8315550C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155510"))) PPC_WEAK_FUNC(sub_83155510);
PPC_FUNC_IMPL(__imp__sub_83155510) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12652
	ctx.r3.s64 = ctx.r11.s64 + 12652;
	// b 0x8270dcb8
	sub_8270DCB8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315551C"))) PPC_WEAK_FUNC(sub_8315551C);
PPC_FUNC_IMPL(__imp__sub_8315551C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155520"))) PPC_WEAK_FUNC(sub_83155520);
PPC_FUNC_IMPL(__imp__sub_83155520) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,13014
	ctx.r3.s64 = ctx.r11.s64 + 13014;
	// b 0x8272f640
	sub_8272F640(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315552C"))) PPC_WEAK_FUNC(sub_8315552C);
PPC_FUNC_IMPL(__imp__sub_8315552C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155530"))) PPC_WEAK_FUNC(sub_83155530);
PPC_FUNC_IMPL(__imp__sub_83155530) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,13013
	ctx.r3.s64 = ctx.r11.s64 + 13013;
	// b 0x8270dd30
	sub_8270DD30(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315553C"))) PPC_WEAK_FUNC(sub_8315553C);
PPC_FUNC_IMPL(__imp__sub_8315553C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155540"))) PPC_WEAK_FUNC(sub_83155540);
PPC_FUNC_IMPL(__imp__sub_83155540) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12966
	ctx.r3.s64 = ctx.r11.s64 + 12966;
	// b 0x8270dda8
	sub_8270DDA8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315554C"))) PPC_WEAK_FUNC(sub_8315554C);
PPC_FUNC_IMPL(__imp__sub_8315554C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155550"))) PPC_WEAK_FUNC(sub_83155550);
PPC_FUNC_IMPL(__imp__sub_83155550) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12940
	ctx.r3.s64 = ctx.r11.s64 + 12940;
	// b 0x8270de20
	sub_8270DE20(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315555C"))) PPC_WEAK_FUNC(sub_8315555C);
PPC_FUNC_IMPL(__imp__sub_8315555C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155560"))) PPC_WEAK_FUNC(sub_83155560);
PPC_FUNC_IMPL(__imp__sub_83155560) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,13015
	ctx.r3.s64 = ctx.r11.s64 + 13015;
	// b 0x8270de98
	sub_8270DE98(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315556C"))) PPC_WEAK_FUNC(sub_8315556C);
PPC_FUNC_IMPL(__imp__sub_8315556C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155570"))) PPC_WEAK_FUNC(sub_83155570);
PPC_FUNC_IMPL(__imp__sub_83155570) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12654
	ctx.r3.s64 = ctx.r11.s64 + 12654;
	// b 0x8270df10
	sub_8270DF10(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315557C"))) PPC_WEAK_FUNC(sub_8315557C);
PPC_FUNC_IMPL(__imp__sub_8315557C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155580"))) PPC_WEAK_FUNC(sub_83155580);
PPC_FUNC_IMPL(__imp__sub_83155580) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// lhz r11,-19156(r11)
	ctx.r11.u64 = PPC_LOAD_U16(ctx.r11.u32 + -19156);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// sth r9,13016(r10)
	PPC_STORE_U16(ctx.r10.u32 + 13016, ctx.r9.u16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155598"))) PPC_WEAK_FUNC(sub_83155598);
PPC_FUNC_IMPL(__imp__sub_83155598) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,13012
	ctx.r3.s64 = ctx.r11.s64 + 13012;
	// b 0x8270df90
	sub_8270DF90(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831555A4"))) PPC_WEAK_FUNC(sub_831555A4);
PPC_FUNC_IMPL(__imp__sub_831555A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831555A8"))) PPC_WEAK_FUNC(sub_831555A8);
PPC_FUNC_IMPL(__imp__sub_831555A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,13130
	ctx.r3.s64 = ctx.r11.s64 + 13130;
	// b 0x8270e008
	sub_8270E008(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831555B4"))) PPC_WEAK_FUNC(sub_831555B4);
PPC_FUNC_IMPL(__imp__sub_831555B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831555B8"))) PPC_WEAK_FUNC(sub_831555B8);
PPC_FUNC_IMPL(__imp__sub_831555B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// lis r10,-31958
	ctx.r10.s64 = -2094399488;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// lfs f0,31548(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 31548);
	ctx.f0.f64 = double(temp.f32);
	// lfs f13,31552(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 31552);
	ctx.f13.f64 = double(temp.f32);
	// fmuls f0,f0,f13
	ctx.f0.f64 = double(float(ctx.f0.f64 * ctx.f13.f64));
	// stfs f0,12972(r9)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r9.u32 + 12972, temp.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831555D8"))) PPC_WEAK_FUNC(sub_831555D8);
PPC_FUNC_IMPL(__imp__sub_831555D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31958
	ctx.r11.s64 = -2094399488;
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// lfs f0,31564(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 31564);
	ctx.f0.f64 = double(temp.f32);
	// lfs f13,-30824(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + -30824);
	ctx.f13.f64 = double(temp.f32);
	// fmuls f0,f0,f13
	ctx.f0.f64 = double(float(ctx.f0.f64 * ctx.f13.f64));
	// stfs f0,12952(r9)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r9.u32 + 12952, temp.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831555F8"))) PPC_WEAK_FUNC(sub_831555F8);
PPC_FUNC_IMPL(__imp__sub_831555F8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,13129
	ctx.r3.s64 = ctx.r11.s64 + 13129;
	// b 0x8270e080
	sub_8270E080(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83155604"))) PPC_WEAK_FUNC(sub_83155604);
PPC_FUNC_IMPL(__imp__sub_83155604) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155608"))) PPC_WEAK_FUNC(sub_83155608);
PPC_FUNC_IMPL(__imp__sub_83155608) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12943
	ctx.r3.s64 = ctx.r11.s64 + 12943;
	// b 0x8270e0f8
	sub_8270E0F8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83155614"))) PPC_WEAK_FUNC(sub_83155614);
PPC_FUNC_IMPL(__imp__sub_83155614) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155618"))) PPC_WEAK_FUNC(sub_83155618);
PPC_FUNC_IMPL(__imp__sub_83155618) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,13018
	ctx.r3.s64 = ctx.r11.s64 + 13018;
	// b 0x8270e170
	sub_8270E170(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83155624"))) PPC_WEAK_FUNC(sub_83155624);
PPC_FUNC_IMPL(__imp__sub_83155624) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155628"))) PPC_WEAK_FUNC(sub_83155628);
PPC_FUNC_IMPL(__imp__sub_83155628) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// lhz r11,-19156(r11)
	ctx.r11.u64 = PPC_LOAD_U16(ctx.r11.u32 + -19156);
	// sth r11,12964(r10)
	PPC_STORE_U16(ctx.r10.u32 + 12964, ctx.r11.u16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315563C"))) PPC_WEAK_FUNC(sub_8315563C);
PPC_FUNC_IMPL(__imp__sub_8315563C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155640"))) PPC_WEAK_FUNC(sub_83155640);
PPC_FUNC_IMPL(__imp__sub_83155640) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,13019
	ctx.r3.s64 = ctx.r11.s64 + 13019;
	// b 0x8270e1e8
	sub_8270E1E8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315564C"))) PPC_WEAK_FUNC(sub_8315564C);
PPC_FUNC_IMPL(__imp__sub_8315564C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155650"))) PPC_WEAK_FUNC(sub_83155650);
PPC_FUNC_IMPL(__imp__sub_83155650) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r11,-30820
	ctx.r3.s64 = ctx.r11.s64 + -30820;
	// bl 0x826e0738
	ctx.lr = 0x83155668;
	sub_826E0738(ctx, base);
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// stw r3,14624(r10)
	PPC_STORE_U32(ctx.r10.u32 + 14624, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155680"))) PPC_WEAK_FUNC(sub_83155680);
PPC_FUNC_IMPL(__imp__sub_83155680) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r11,-30780
	ctx.r3.s64 = ctx.r11.s64 + -30780;
	// bl 0x826e0738
	ctx.lr = 0x83155698;
	sub_826E0738(ctx, base);
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// stw r3,14628(r10)
	PPC_STORE_U32(ctx.r10.u32 + 14628, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831556B0"))) PPC_WEAK_FUNC(sub_831556B0);
PPC_FUNC_IMPL(__imp__sub_831556B0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r11,-30724
	ctx.r3.s64 = ctx.r11.s64 + -30724;
	// bl 0x826e0738
	ctx.lr = 0x831556C8;
	sub_826E0738(ctx, base);
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// stw r3,14548(r10)
	PPC_STORE_U32(ctx.r10.u32 + 14548, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831556E0"))) PPC_WEAK_FUNC(sub_831556E0);
PPC_FUNC_IMPL(__imp__sub_831556E0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r11,-30680
	ctx.r3.s64 = ctx.r11.s64 + -30680;
	// bl 0x826e0738
	ctx.lr = 0x831556F8;
	sub_826E0738(ctx, base);
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// stw r3,14544(r10)
	PPC_STORE_U32(ctx.r10.u32 + 14544, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155710"))) PPC_WEAK_FUNC(sub_83155710);
PPC_FUNC_IMPL(__imp__sub_83155710) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r11,-30628
	ctx.r3.s64 = ctx.r11.s64 + -30628;
	// bl 0x826e0738
	ctx.lr = 0x83155728;
	sub_826E0738(ctx, base);
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// stw r3,14540(r10)
	PPC_STORE_U32(ctx.r10.u32 + 14540, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155740"))) PPC_WEAK_FUNC(sub_83155740);
PPC_FUNC_IMPL(__imp__sub_83155740) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12942
	ctx.r3.s64 = ctx.r11.s64 + 12942;
	// b 0x8270e260
	sub_8270E260(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315574C"))) PPC_WEAK_FUNC(sub_8315574C);
PPC_FUNC_IMPL(__imp__sub_8315574C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155750"))) PPC_WEAK_FUNC(sub_83155750);
PPC_FUNC_IMPL(__imp__sub_83155750) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12655
	ctx.r3.s64 = ctx.r11.s64 + 12655;
	// b 0x8272f7c0
	sub_8272F7C0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315575C"))) PPC_WEAK_FUNC(sub_8315575C);
PPC_FUNC_IMPL(__imp__sub_8315575C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155760"))) PPC_WEAK_FUNC(sub_83155760);
PPC_FUNC_IMPL(__imp__sub_83155760) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12941
	ctx.r3.s64 = ctx.r11.s64 + 12941;
	// b 0x8270e2d8
	sub_8270E2D8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315576C"))) PPC_WEAK_FUNC(sub_8315576C);
PPC_FUNC_IMPL(__imp__sub_8315576C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155770"))) PPC_WEAK_FUNC(sub_83155770);
PPC_FUNC_IMPL(__imp__sub_83155770) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12653
	ctx.r3.s64 = ctx.r11.s64 + 12653;
	// b 0x8270e350
	sub_8270E350(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315577C"))) PPC_WEAK_FUNC(sub_8315577C);
PPC_FUNC_IMPL(__imp__sub_8315577C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155780"))) PPC_WEAK_FUNC(sub_83155780);
PPC_FUNC_IMPL(__imp__sub_83155780) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,12976
	ctx.r3.s64 = ctx.r11.s64 + 12976;
	// bl 0x82bbe9b8
	ctx.lr = 0x83155798;
	sub_82BBE9B8(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29504
	ctx.r3.s64 = ctx.r10.s64 + 29504;
	// bl 0x82ae4088
	ctx.lr = 0x831557A4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831557B4"))) PPC_WEAK_FUNC(sub_831557B4);
PPC_FUNC_IMPL(__imp__sub_831557B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831557B8"))) PPC_WEAK_FUNC(sub_831557B8);
PPC_FUNC_IMPL(__imp__sub_831557B8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,14480
	ctx.r3.s64 = ctx.r11.s64 + 14480;
	// bl 0x82dd8728
	ctx.lr = 0x831557D0;
	sub_82DD8728(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29536
	ctx.r3.s64 = ctx.r10.s64 + 29536;
	// bl 0x82ae4088
	ctx.lr = 0x831557DC;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831557EC"))) PPC_WEAK_FUNC(sub_831557EC);
PPC_FUNC_IMPL(__imp__sub_831557EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831557F0"))) PPC_WEAK_FUNC(sub_831557F0);
PPC_FUNC_IMPL(__imp__sub_831557F0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// addi r3,r11,14560
	ctx.r3.s64 = ctx.r11.s64 + 14560;
	// bl 0x82ddf250
	ctx.lr = 0x83155808;
	sub_82DDF250(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29520
	ctx.r3.s64 = ctx.r10.s64 + 29520;
	// bl 0x82ae4088
	ctx.lr = 0x83155814;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155824"))) PPC_WEAK_FUNC(sub_83155824);
PPC_FUNC_IMPL(__imp__sub_83155824) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155828"))) PPC_WEAK_FUNC(sub_83155828);
PPC_FUNC_IMPL(__imp__sub_83155828) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,22831
	ctx.r10.s64 = 1496252416;
	// lis r9,-25085
	ctx.r9.s64 = -1643970560;
	// lis r8,-1917
	ctx.r8.s64 = -125632512;
	// lis r7,5345
	ctx.r7.s64 = 350289920;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,14912
	ctx.r5.s64 = ctx.r11.s64 + 14912;
	// ori r4,r10,41035
	ctx.r4.u64 = ctx.r10.u64 | 41035;
	// ori r3,r9,30060
	ctx.r3.u64 = ctx.r9.u64 | 30060;
	// ori r11,r8,49882
	ctx.r11.u64 = ctx.r8.u64 | 49882;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,14007
	ctx.r10.u64 = ctx.r7.u64 | 14007;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155870"))) PPC_WEAK_FUNC(sub_83155870);
PPC_FUNC_IMPL(__imp__sub_83155870) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,4096
	ctx.r10.s64 = 268435456;
	// lis r9,4097
	ctx.r9.s64 = 268500992;
	// lis r8,4098
	ctx.r8.s64 = 268566528;
	// lis r7,4099
	ctx.r7.s64 = 268632064;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,14816
	ctx.r5.s64 = ctx.r11.s64 + 14816;
	// ori r4,r10,2566
	ctx.r4.u64 = ctx.r10.u64 | 2566;
	// ori r3,r9,2830
	ctx.r3.u64 = ctx.r9.u64 | 2830;
	// ori r11,r8,3080
	ctx.r11.u64 = ctx.r8.u64 | 3080;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,3343
	ctx.r10.u64 = ctx.r7.u64 | 3343;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831558B8"))) PPC_WEAK_FUNC(sub_831558B8);
PPC_FUNC_IMPL(__imp__sub_831558B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,14928
	ctx.r8.s64 = ctx.r10.s64 + 14928;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831558D8"))) PPC_WEAK_FUNC(sub_831558D8);
PPC_FUNC_IMPL(__imp__sub_831558D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,14848
	ctx.r8.s64 = ctx.r10.s64 + 14848;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831558F8"))) PPC_WEAK_FUNC(sub_831558F8);
PPC_FUNC_IMPL(__imp__sub_831558F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,14736
	ctx.r8.s64 = ctx.r10.s64 + 14736;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155918"))) PPC_WEAK_FUNC(sub_83155918);
PPC_FUNC_IMPL(__imp__sub_83155918) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,14880
	ctx.r8.s64 = ctx.r10.s64 + 14880;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155938"))) PPC_WEAK_FUNC(sub_83155938);
PPC_FUNC_IMPL(__imp__sub_83155938) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,14784
	ctx.r8.s64 = ctx.r10.s64 + 14784;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155958"))) PPC_WEAK_FUNC(sub_83155958);
PPC_FUNC_IMPL(__imp__sub_83155958) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,14752
	ctx.r8.s64 = ctx.r10.s64 + 14752;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155974"))) PPC_WEAK_FUNC(sub_83155974);
PPC_FUNC_IMPL(__imp__sub_83155974) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155978"))) PPC_WEAK_FUNC(sub_83155978);
PPC_FUNC_IMPL(__imp__sub_83155978) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,14864
	ctx.r8.s64 = ctx.r10.s64 + 14864;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155998"))) PPC_WEAK_FUNC(sub_83155998);
PPC_FUNC_IMPL(__imp__sub_83155998) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,14640
	ctx.r8.s64 = ctx.r10.s64 + 14640;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831559B8"))) PPC_WEAK_FUNC(sub_831559B8);
PPC_FUNC_IMPL(__imp__sub_831559B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,2047
	ctx.r10.s64 = 2047;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,14944
	ctx.r8.s64 = ctx.r9.s64 + 14944;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831559DC"))) PPC_WEAK_FUNC(sub_831559DC);
PPC_FUNC_IMPL(__imp__sub_831559DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831559E0"))) PPC_WEAK_FUNC(sub_831559E0);
PPC_FUNC_IMPL(__imp__sub_831559E0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,1023
	ctx.r10.s64 = 1023;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,14720
	ctx.r8.s64 = ctx.r9.s64 + 14720;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155A04"))) PPC_WEAK_FUNC(sub_83155A04);
PPC_FUNC_IMPL(__imp__sub_83155A04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155A08"))) PPC_WEAK_FUNC(sub_83155A08);
PPC_FUNC_IMPL(__imp__sub_83155A08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,14768
	ctx.r10.s64 = ctx.r11.s64 + 14768;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155A1C"))) PPC_WEAK_FUNC(sub_83155A1C);
PPC_FUNC_IMPL(__imp__sub_83155A1C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155A20"))) PPC_WEAK_FUNC(sub_83155A20);
PPC_FUNC_IMPL(__imp__sub_83155A20) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,14672
	ctx.r10.s64 = ctx.r11.s64 + 14672;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155A34"))) PPC_WEAK_FUNC(sub_83155A34);
PPC_FUNC_IMPL(__imp__sub_83155A34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155A38"))) PPC_WEAK_FUNC(sub_83155A38);
PPC_FUNC_IMPL(__imp__sub_83155A38) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,21
	ctx.r10.s64 = 21;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,14656
	ctx.r8.s64 = ctx.r9.s64 + 14656;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155A5C"))) PPC_WEAK_FUNC(sub_83155A5C);
PPC_FUNC_IMPL(__imp__sub_83155A5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155A60"))) PPC_WEAK_FUNC(sub_83155A60);
PPC_FUNC_IMPL(__imp__sub_83155A60) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,22
	ctx.r10.s64 = 22;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,14800
	ctx.r8.s64 = ctx.r9.s64 + 14800;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155A84"))) PPC_WEAK_FUNC(sub_83155A84);
PPC_FUNC_IMPL(__imp__sub_83155A84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155A88"))) PPC_WEAK_FUNC(sub_83155A88);
PPC_FUNC_IMPL(__imp__sub_83155A88) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,14896
	ctx.r8.s64 = ctx.r10.s64 + 14896;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155AA8"))) PPC_WEAK_FUNC(sub_83155AA8);
PPC_FUNC_IMPL(__imp__sub_83155AA8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,14832
	ctx.r8.s64 = ctx.r10.s64 + 14832;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155AC8"))) PPC_WEAK_FUNC(sub_83155AC8);
PPC_FUNC_IMPL(__imp__sub_83155AC8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,14688
	ctx.r8.s64 = ctx.r10.s64 + 14688;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155AE8"))) PPC_WEAK_FUNC(sub_83155AE8);
PPC_FUNC_IMPL(__imp__sub_83155AE8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,14704
	ctx.r8.s64 = ctx.r10.s64 + 14704;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155B08"))) PPC_WEAK_FUNC(sub_83155B08);
PPC_FUNC_IMPL(__imp__sub_83155B08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,22831
	ctx.r10.s64 = 1496252416;
	// lis r9,-25085
	ctx.r9.s64 = -1643970560;
	// lis r8,-1917
	ctx.r8.s64 = -125632512;
	// lis r7,5345
	ctx.r7.s64 = 350289920;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,21792
	ctx.r5.s64 = ctx.r11.s64 + 21792;
	// ori r4,r10,41035
	ctx.r4.u64 = ctx.r10.u64 | 41035;
	// ori r3,r9,30060
	ctx.r3.u64 = ctx.r9.u64 | 30060;
	// ori r11,r8,49882
	ctx.r11.u64 = ctx.r8.u64 | 49882;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,14007
	ctx.r10.u64 = ctx.r7.u64 | 14007;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155B50"))) PPC_WEAK_FUNC(sub_83155B50);
PPC_FUNC_IMPL(__imp__sub_83155B50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// lis r10,4096
	ctx.r10.s64 = 268435456;
	// lis r9,4097
	ctx.r9.s64 = 268500992;
	// lis r8,4098
	ctx.r8.s64 = 268566528;
	// lis r7,4099
	ctx.r7.s64 = 268632064;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// addi r5,r11,17744
	ctx.r5.s64 = ctx.r11.s64 + 17744;
	// ori r4,r10,2566
	ctx.r4.u64 = ctx.r10.u64 | 2566;
	// ori r3,r9,2830
	ctx.r3.u64 = ctx.r9.u64 | 2830;
	// ori r11,r8,3080
	ctx.r11.u64 = ctx.r8.u64 | 3080;
	// stw r4,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r4.u32);
	// ori r10,r7,3343
	ctx.r10.u64 = ctx.r7.u64 | 3343;
	// stw r3,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r3.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r10,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r10.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155B98"))) PPC_WEAK_FUNC(sub_83155B98);
PPC_FUNC_IMPL(__imp__sub_83155B98) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,21808
	ctx.r8.s64 = ctx.r10.s64 + 21808;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155BB8"))) PPC_WEAK_FUNC(sub_83155BB8);
PPC_FUNC_IMPL(__imp__sub_83155BB8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,17776
	ctx.r8.s64 = ctx.r10.s64 + 17776;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155BD8"))) PPC_WEAK_FUNC(sub_83155BD8);
PPC_FUNC_IMPL(__imp__sub_83155BD8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,15152
	ctx.r8.s64 = ctx.r10.s64 + 15152;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155BF8"))) PPC_WEAK_FUNC(sub_83155BF8);
PPC_FUNC_IMPL(__imp__sub_83155BF8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,20320
	ctx.r8.s64 = ctx.r10.s64 + 20320;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155C18"))) PPC_WEAK_FUNC(sub_83155C18);
PPC_FUNC_IMPL(__imp__sub_83155C18) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,15200
	ctx.r8.s64 = ctx.r10.s64 + 15200;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155C38"))) PPC_WEAK_FUNC(sub_83155C38);
PPC_FUNC_IMPL(__imp__sub_83155C38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,15168
	ctx.r8.s64 = ctx.r10.s64 + 15168;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155C54"))) PPC_WEAK_FUNC(sub_83155C54);
PPC_FUNC_IMPL(__imp__sub_83155C54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155C58"))) PPC_WEAK_FUNC(sub_83155C58);
PPC_FUNC_IMPL(__imp__sub_83155C58) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,17792
	ctx.r8.s64 = ctx.r10.s64 + 17792;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155C78"))) PPC_WEAK_FUNC(sub_83155C78);
PPC_FUNC_IMPL(__imp__sub_83155C78) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,15056
	ctx.r8.s64 = ctx.r10.s64 + 15056;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155C98"))) PPC_WEAK_FUNC(sub_83155C98);
PPC_FUNC_IMPL(__imp__sub_83155C98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// li r4,80
	ctx.r4.s64 = 80;
	// addi r3,r11,21776
	ctx.r3.s64 = ctx.r11.s64 + 21776;
	// b 0x82bbc7f0
	sub_82BBC7F0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83155CA8"))) PPC_WEAK_FUNC(sub_83155CA8);
PPC_FUNC_IMPL(__imp__sub_83155CA8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,2047
	ctx.r10.s64 = 2047;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,21824
	ctx.r8.s64 = ctx.r9.s64 + 21824;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155CCC"))) PPC_WEAK_FUNC(sub_83155CCC);
PPC_FUNC_IMPL(__imp__sub_83155CCC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155CD0"))) PPC_WEAK_FUNC(sub_83155CD0);
PPC_FUNC_IMPL(__imp__sub_83155CD0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,1023
	ctx.r10.s64 = 1023;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,15136
	ctx.r8.s64 = ctx.r9.s64 + 15136;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155CF4"))) PPC_WEAK_FUNC(sub_83155CF4);
PPC_FUNC_IMPL(__imp__sub_83155CF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155CF8"))) PPC_WEAK_FUNC(sub_83155CF8);
PPC_FUNC_IMPL(__imp__sub_83155CF8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,15184
	ctx.r10.s64 = ctx.r11.s64 + 15184;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155D0C"))) PPC_WEAK_FUNC(sub_83155D0C);
PPC_FUNC_IMPL(__imp__sub_83155D0C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155D10"))) PPC_WEAK_FUNC(sub_83155D10);
PPC_FUNC_IMPL(__imp__sub_83155D10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,15088
	ctx.r10.s64 = ctx.r11.s64 + 15088;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155D24"))) PPC_WEAK_FUNC(sub_83155D24);
PPC_FUNC_IMPL(__imp__sub_83155D24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155D28"))) PPC_WEAK_FUNC(sub_83155D28);
PPC_FUNC_IMPL(__imp__sub_83155D28) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,21
	ctx.r10.s64 = 21;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,15072
	ctx.r8.s64 = ctx.r9.s64 + 15072;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155D4C"))) PPC_WEAK_FUNC(sub_83155D4C);
PPC_FUNC_IMPL(__imp__sub_83155D4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155D50"))) PPC_WEAK_FUNC(sub_83155D50);
PPC_FUNC_IMPL(__imp__sub_83155D50) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,22
	ctx.r10.s64 = 22;
	// lis r9,-31948
	ctx.r9.s64 = -2093744128;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,15216
	ctx.r8.s64 = ctx.r9.s64 + 15216;
	// lvlx128 v63,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155D74"))) PPC_WEAK_FUNC(sub_83155D74);
PPC_FUNC_IMPL(__imp__sub_83155D74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155D78"))) PPC_WEAK_FUNC(sub_83155D78);
PPC_FUNC_IMPL(__imp__sub_83155D78) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,20336
	ctx.r8.s64 = ctx.r10.s64 + 20336;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83155D98"))) PPC_WEAK_FUNC(sub_83155D98);
PPC_FUNC_IMPL(__imp__sub_83155D98) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,17760
	ctx.r8.s64 = ctx.r10.s64 + 17760;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

