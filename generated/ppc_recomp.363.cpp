#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_831243B4"))) PPC_WEAK_FUNC(sub_831243B4);
PPC_FUNC_IMPL(__imp__sub_831243B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831243B8"))) PPC_WEAK_FUNC(sub_831243B8);
PPC_FUNC_IMPL(__imp__sub_831243B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,-1920
	ctx.r8.s64 = ctx.r10.s64 + -1920;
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

__attribute__((alias("__imp__sub_831243D8"))) PPC_WEAK_FUNC(sub_831243D8);
PPC_FUNC_IMPL(__imp__sub_831243D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,-1984
	ctx.r8.s64 = ctx.r10.s64 + -1984;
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

__attribute__((alias("__imp__sub_831243F8"))) PPC_WEAK_FUNC(sub_831243F8);
PPC_FUNC_IMPL(__imp__sub_831243F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,-2128
	ctx.r8.s64 = ctx.r10.s64 + -2128;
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

__attribute__((alias("__imp__sub_83124418"))) PPC_WEAK_FUNC(sub_83124418);
PPC_FUNC_IMPL(__imp__sub_83124418) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,-2112
	ctx.r8.s64 = ctx.r10.s64 + -2112;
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

__attribute__((alias("__imp__sub_83124438"))) PPC_WEAK_FUNC(sub_83124438);
PPC_FUNC_IMPL(__imp__sub_83124438) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19844
	ctx.r31.s64 = ctx.r11.s64 + -19844;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83124458;
	sub_822CA960(ctx, base);
	// lis r10,-32208
	ctx.r10.s64 = -2110783488;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,3928
	ctx.r9.s64 = ctx.r10.s64 + 3928;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124470;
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

__attribute__((alias("__imp__sub_8312448C"))) PPC_WEAK_FUNC(sub_8312448C);
PPC_FUNC_IMPL(__imp__sub_8312448C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124490"))) PPC_WEAK_FUNC(sub_83124490);
PPC_FUNC_IMPL(__imp__sub_83124490) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19820
	ctx.r31.s64 = ctx.r11.s64 + -19820;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x831244B0;
	sub_822CA960(ctx, base);
	// lis r10,-32208
	ctx.r10.s64 = -2110783488;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,3752
	ctx.r9.s64 = ctx.r10.s64 + 3752;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831244C8;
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

__attribute__((alias("__imp__sub_831244E4"))) PPC_WEAK_FUNC(sub_831244E4);
PPC_FUNC_IMPL(__imp__sub_831244E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831244E8"))) PPC_WEAK_FUNC(sub_831244E8);
PPC_FUNC_IMPL(__imp__sub_831244E8) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19780
	ctx.r31.s64 = ctx.r11.s64 + -19780;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83124508;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-32272
	ctx.r9.s64 = ctx.r10.s64 + -32272;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124520;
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

__attribute__((alias("__imp__sub_8312453C"))) PPC_WEAK_FUNC(sub_8312453C);
PPC_FUNC_IMPL(__imp__sub_8312453C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124540"))) PPC_WEAK_FUNC(sub_83124540);
PPC_FUNC_IMPL(__imp__sub_83124540) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19760
	ctx.r31.s64 = ctx.r11.s64 + -19760;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83124560;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-31360
	ctx.r9.s64 = ctx.r10.s64 + -31360;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124578;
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

__attribute__((alias("__imp__sub_83124594"))) PPC_WEAK_FUNC(sub_83124594);
PPC_FUNC_IMPL(__imp__sub_83124594) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124598"))) PPC_WEAK_FUNC(sub_83124598);
PPC_FUNC_IMPL(__imp__sub_83124598) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19744
	ctx.r31.s64 = ctx.r11.s64 + -19744;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x831245B8;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-32120
	ctx.r9.s64 = ctx.r10.s64 + -32120;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831245D0;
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

__attribute__((alias("__imp__sub_831245EC"))) PPC_WEAK_FUNC(sub_831245EC);
PPC_FUNC_IMPL(__imp__sub_831245EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831245F0"))) PPC_WEAK_FUNC(sub_831245F0);
PPC_FUNC_IMPL(__imp__sub_831245F0) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19720
	ctx.r31.s64 = ctx.r11.s64 + -19720;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83124610;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-31968
	ctx.r9.s64 = ctx.r10.s64 + -31968;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124628;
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

__attribute__((alias("__imp__sub_83124644"))) PPC_WEAK_FUNC(sub_83124644);
PPC_FUNC_IMPL(__imp__sub_83124644) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124648"))) PPC_WEAK_FUNC(sub_83124648);
PPC_FUNC_IMPL(__imp__sub_83124648) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19692
	ctx.r31.s64 = ctx.r11.s64 + -19692;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83124668;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-31816
	ctx.r9.s64 = ctx.r10.s64 + -31816;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124680;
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

__attribute__((alias("__imp__sub_8312469C"))) PPC_WEAK_FUNC(sub_8312469C);
PPC_FUNC_IMPL(__imp__sub_8312469C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831246A0"))) PPC_WEAK_FUNC(sub_831246A0);
PPC_FUNC_IMPL(__imp__sub_831246A0) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19676
	ctx.r31.s64 = ctx.r11.s64 + -19676;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x831246C0;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-31512
	ctx.r9.s64 = ctx.r10.s64 + -31512;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831246D8;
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

__attribute__((alias("__imp__sub_831246F4"))) PPC_WEAK_FUNC(sub_831246F4);
PPC_FUNC_IMPL(__imp__sub_831246F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831246F8"))) PPC_WEAK_FUNC(sub_831246F8);
PPC_FUNC_IMPL(__imp__sub_831246F8) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19656
	ctx.r31.s64 = ctx.r11.s64 + -19656;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83124718;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-31664
	ctx.r9.s64 = ctx.r10.s64 + -31664;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124730;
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

__attribute__((alias("__imp__sub_8312474C"))) PPC_WEAK_FUNC(sub_8312474C);
PPC_FUNC_IMPL(__imp__sub_8312474C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124750"))) PPC_WEAK_FUNC(sub_83124750);
PPC_FUNC_IMPL(__imp__sub_83124750) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19640
	ctx.r31.s64 = ctx.r11.s64 + -19640;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83124770;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-31208
	ctx.r9.s64 = ctx.r10.s64 + -31208;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124788;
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

__attribute__((alias("__imp__sub_831247A4"))) PPC_WEAK_FUNC(sub_831247A4);
PPC_FUNC_IMPL(__imp__sub_831247A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831247A8"))) PPC_WEAK_FUNC(sub_831247A8);
PPC_FUNC_IMPL(__imp__sub_831247A8) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19612
	ctx.r31.s64 = ctx.r11.s64 + -19612;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x831247C8;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-31056
	ctx.r9.s64 = ctx.r10.s64 + -31056;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831247E0;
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

__attribute__((alias("__imp__sub_831247FC"))) PPC_WEAK_FUNC(sub_831247FC);
PPC_FUNC_IMPL(__imp__sub_831247FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124800"))) PPC_WEAK_FUNC(sub_83124800);
PPC_FUNC_IMPL(__imp__sub_83124800) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19596
	ctx.r31.s64 = ctx.r11.s64 + -19596;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83124820;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-30904
	ctx.r9.s64 = ctx.r10.s64 + -30904;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124838;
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

__attribute__((alias("__imp__sub_83124854"))) PPC_WEAK_FUNC(sub_83124854);
PPC_FUNC_IMPL(__imp__sub_83124854) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124858"))) PPC_WEAK_FUNC(sub_83124858);
PPC_FUNC_IMPL(__imp__sub_83124858) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19580
	ctx.r31.s64 = ctx.r11.s64 + -19580;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83124878;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-30752
	ctx.r9.s64 = ctx.r10.s64 + -30752;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124890;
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

__attribute__((alias("__imp__sub_831248AC"))) PPC_WEAK_FUNC(sub_831248AC);
PPC_FUNC_IMPL(__imp__sub_831248AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831248B0"))) PPC_WEAK_FUNC(sub_831248B0);
PPC_FUNC_IMPL(__imp__sub_831248B0) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19560
	ctx.r31.s64 = ctx.r11.s64 + -19560;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x831248D0;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-30600
	ctx.r9.s64 = ctx.r10.s64 + -30600;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831248E8;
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

__attribute__((alias("__imp__sub_83124904"))) PPC_WEAK_FUNC(sub_83124904);
PPC_FUNC_IMPL(__imp__sub_83124904) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124908"))) PPC_WEAK_FUNC(sub_83124908);
PPC_FUNC_IMPL(__imp__sub_83124908) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19536
	ctx.r31.s64 = ctx.r11.s64 + -19536;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83124928;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-30448
	ctx.r9.s64 = ctx.r10.s64 + -30448;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124940;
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

__attribute__((alias("__imp__sub_8312495C"))) PPC_WEAK_FUNC(sub_8312495C);
PPC_FUNC_IMPL(__imp__sub_8312495C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124960"))) PPC_WEAK_FUNC(sub_83124960);
PPC_FUNC_IMPL(__imp__sub_83124960) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19516
	ctx.r31.s64 = ctx.r11.s64 + -19516;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83124980;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-30296
	ctx.r9.s64 = ctx.r10.s64 + -30296;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124998;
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

__attribute__((alias("__imp__sub_831249B4"))) PPC_WEAK_FUNC(sub_831249B4);
PPC_FUNC_IMPL(__imp__sub_831249B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831249B8"))) PPC_WEAK_FUNC(sub_831249B8);
PPC_FUNC_IMPL(__imp__sub_831249B8) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19492
	ctx.r31.s64 = ctx.r11.s64 + -19492;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x831249D8;
	sub_822CAC08(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-30144
	ctx.r9.s64 = ctx.r10.s64 + -30144;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831249F0;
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

__attribute__((alias("__imp__sub_83124A0C"))) PPC_WEAK_FUNC(sub_83124A0C);
PPC_FUNC_IMPL(__imp__sub_83124A0C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124A10"))) PPC_WEAK_FUNC(sub_83124A10);
PPC_FUNC_IMPL(__imp__sub_83124A10) {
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
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r31,r11,-19464
	ctx.r31.s64 = ctx.r11.s64 + -19464;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca9e8
	ctx.lr = 0x83124A30;
	sub_822CA9E8(ctx, base);
	// lis r10,-32209
	ctx.r10.s64 = -2110849024;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,2944
	ctx.r9.s64 = ctx.r10.s64 + 2944;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83124A48;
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

__attribute__((alias("__imp__sub_83124A64"))) PPC_WEAK_FUNC(sub_83124A64);
PPC_FUNC_IMPL(__imp__sub_83124A64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83124A68"))) PPC_WEAK_FUNC(sub_83124A68);
PPC_FUNC_IMPL(__imp__sub_83124A68) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1752
	ctx.r3.s64 = ctx.r10.s64 + -1752;
	// li r5,76
	ctx.r5.s64 = 76;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124A80"))) PPC_WEAK_FUNC(sub_83124A80);
PPC_FUNC_IMPL(__imp__sub_83124A80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1368
	ctx.r3.s64 = ctx.r10.s64 + -1368;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124A98"))) PPC_WEAK_FUNC(sub_83124A98);
PPC_FUNC_IMPL(__imp__sub_83124A98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1592
	ctx.r3.s64 = ctx.r10.s64 + -1592;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124AB0"))) PPC_WEAK_FUNC(sub_83124AB0);
PPC_FUNC_IMPL(__imp__sub_83124AB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1312
	ctx.r3.s64 = ctx.r10.s64 + -1312;
	// li r5,40
	ctx.r5.s64 = 40;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124AC8"))) PPC_WEAK_FUNC(sub_83124AC8);
PPC_FUNC_IMPL(__imp__sub_83124AC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1536
	ctx.r3.s64 = ctx.r10.s64 + -1536;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124AE0"))) PPC_WEAK_FUNC(sub_83124AE0);
PPC_FUNC_IMPL(__imp__sub_83124AE0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1848
	ctx.r3.s64 = ctx.r10.s64 + -1848;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124AF8"))) PPC_WEAK_FUNC(sub_83124AF8);
PPC_FUNC_IMPL(__imp__sub_83124AF8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1824
	ctx.r3.s64 = ctx.r10.s64 + -1824;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124B10"))) PPC_WEAK_FUNC(sub_83124B10);
PPC_FUNC_IMPL(__imp__sub_83124B10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1252
	ctx.r3.s64 = ctx.r10.s64 + -1252;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124B28"))) PPC_WEAK_FUNC(sub_83124B28);
PPC_FUNC_IMPL(__imp__sub_83124B28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1616
	ctx.r3.s64 = ctx.r10.s64 + -1616;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124B40"))) PPC_WEAK_FUNC(sub_83124B40);
PPC_FUNC_IMPL(__imp__sub_83124B40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1656
	ctx.r3.s64 = ctx.r10.s64 + -1656;
	// li r5,20
	ctx.r5.s64 = 20;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124B58"))) PPC_WEAK_FUNC(sub_83124B58);
PPC_FUNC_IMPL(__imp__sub_83124B58) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1784
	ctx.r3.s64 = ctx.r10.s64 + -1784;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124B70"))) PPC_WEAK_FUNC(sub_83124B70);
PPC_FUNC_IMPL(__imp__sub_83124B70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1672
	ctx.r3.s64 = ctx.r10.s64 + -1672;
	// li r5,160
	ctx.r5.s64 = 160;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124B88"))) PPC_WEAK_FUNC(sub_83124B88);
PPC_FUNC_IMPL(__imp__sub_83124B88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1300
	ctx.r3.s64 = ctx.r10.s64 + -1300;
	// li r5,4
	ctx.r5.s64 = 4;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124BA0"))) PPC_WEAK_FUNC(sub_83124BA0);
PPC_FUNC_IMPL(__imp__sub_83124BA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1872
	ctx.r3.s64 = ctx.r10.s64 + -1872;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124BB8"))) PPC_WEAK_FUNC(sub_83124BB8);
PPC_FUNC_IMPL(__imp__sub_83124BB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1520
	ctx.r3.s64 = ctx.r10.s64 + -1520;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124BD0"))) PPC_WEAK_FUNC(sub_83124BD0);
PPC_FUNC_IMPL(__imp__sub_83124BD0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1584
	ctx.r3.s64 = ctx.r10.s64 + -1584;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124BE8"))) PPC_WEAK_FUNC(sub_83124BE8);
PPC_FUNC_IMPL(__imp__sub_83124BE8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1688
	ctx.r3.s64 = ctx.r10.s64 + -1688;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124C00"))) PPC_WEAK_FUNC(sub_83124C00);
PPC_FUNC_IMPL(__imp__sub_83124C00) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1648
	ctx.r3.s64 = ctx.r10.s64 + -1648;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124C18"))) PPC_WEAK_FUNC(sub_83124C18);
PPC_FUNC_IMPL(__imp__sub_83124C18) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1608
	ctx.r3.s64 = ctx.r10.s64 + -1608;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124C30"))) PPC_WEAK_FUNC(sub_83124C30);
PPC_FUNC_IMPL(__imp__sub_83124C30) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1904
	ctx.r3.s64 = ctx.r10.s64 + -1904;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124C48"))) PPC_WEAK_FUNC(sub_83124C48);
PPC_FUNC_IMPL(__imp__sub_83124C48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1744
	ctx.r3.s64 = ctx.r10.s64 + -1744;
	// li r5,48
	ctx.r5.s64 = 48;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124C60"))) PPC_WEAK_FUNC(sub_83124C60);
PPC_FUNC_IMPL(__imp__sub_83124C60) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-30252
	ctx.r4.s64 = ctx.r11.s64 + -30252;
	// addi r3,r10,-1344
	ctx.r3.s64 = ctx.r10.s64 + -1344;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124C78"))) PPC_WEAK_FUNC(sub_83124C78);
PPC_FUNC_IMPL(__imp__sub_83124C78) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-30252
	ctx.r4.s64 = ctx.r11.s64 + -30252;
	// addi r3,r10,-1336
	ctx.r3.s64 = ctx.r10.s64 + -1336;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124C90"))) PPC_WEAK_FUNC(sub_83124C90);
PPC_FUNC_IMPL(__imp__sub_83124C90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1864
	ctx.r3.s64 = ctx.r10.s64 + -1864;
	// li r5,4
	ctx.r5.s64 = 4;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124CA8"))) PPC_WEAK_FUNC(sub_83124CA8);
PPC_FUNC_IMPL(__imp__sub_83124CA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1880
	ctx.r3.s64 = ctx.r10.s64 + -1880;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124CC0"))) PPC_WEAK_FUNC(sub_83124CC0);
PPC_FUNC_IMPL(__imp__sub_83124CC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1392
	ctx.r3.s64 = ctx.r10.s64 + -1392;
	// li r5,4
	ctx.r5.s64 = 4;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124CD8"))) PPC_WEAK_FUNC(sub_83124CD8);
PPC_FUNC_IMPL(__imp__sub_83124CD8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1264
	ctx.r3.s64 = ctx.r10.s64 + -1264;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124CF0"))) PPC_WEAK_FUNC(sub_83124CF0);
PPC_FUNC_IMPL(__imp__sub_83124CF0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1560
	ctx.r3.s64 = ctx.r10.s64 + -1560;
	// li r5,40
	ctx.r5.s64 = 40;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124D08"))) PPC_WEAK_FUNC(sub_83124D08);
PPC_FUNC_IMPL(__imp__sub_83124D08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1420
	ctx.r3.s64 = ctx.r10.s64 + -1420;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124D20"))) PPC_WEAK_FUNC(sub_83124D20);
PPC_FUNC_IMPL(__imp__sub_83124D20) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1576
	ctx.r3.s64 = ctx.r10.s64 + -1576;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124D38"))) PPC_WEAK_FUNC(sub_83124D38);
PPC_FUNC_IMPL(__imp__sub_83124D38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-30252
	ctx.r4.s64 = ctx.r11.s64 + -30252;
	// addi r3,r10,-1832
	ctx.r3.s64 = ctx.r10.s64 + -1832;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124D50"))) PPC_WEAK_FUNC(sub_83124D50);
PPC_FUNC_IMPL(__imp__sub_83124D50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-30276
	ctx.r4.s64 = ctx.r11.s64 + -30276;
	// addi r3,r10,-1528
	ctx.r3.s64 = ctx.r10.s64 + -1528;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124D68"))) PPC_WEAK_FUNC(sub_83124D68);
PPC_FUNC_IMPL(__imp__sub_83124D68) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-30276
	ctx.r4.s64 = ctx.r11.s64 + -30276;
	// addi r3,r10,-1696
	ctx.r3.s64 = ctx.r10.s64 + -1696;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124D80"))) PPC_WEAK_FUNC(sub_83124D80);
PPC_FUNC_IMPL(__imp__sub_83124D80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1664
	ctx.r3.s64 = ctx.r10.s64 + -1664;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124D98"))) PPC_WEAK_FUNC(sub_83124D98);
PPC_FUNC_IMPL(__imp__sub_83124D98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1292
	ctx.r3.s64 = ctx.r10.s64 + -1292;
	// li r5,40
	ctx.r5.s64 = 40;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124DB0"))) PPC_WEAK_FUNC(sub_83124DB0);
PPC_FUNC_IMPL(__imp__sub_83124DB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1776
	ctx.r3.s64 = ctx.r10.s64 + -1776;
	// li r5,36
	ctx.r5.s64 = 36;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124DC8"))) PPC_WEAK_FUNC(sub_83124DC8);
PPC_FUNC_IMPL(__imp__sub_83124DC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1736
	ctx.r3.s64 = ctx.r10.s64 + -1736;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124DE0"))) PPC_WEAK_FUNC(sub_83124DE0);
PPC_FUNC_IMPL(__imp__sub_83124DE0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1552
	ctx.r3.s64 = ctx.r10.s64 + -1552;
	// li r5,96
	ctx.r5.s64 = 96;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124DF8"))) PPC_WEAK_FUNC(sub_83124DF8);
PPC_FUNC_IMPL(__imp__sub_83124DF8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1712
	ctx.r3.s64 = ctx.r10.s64 + -1712;
	// li r5,576
	ctx.r5.s64 = 576;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124E10"))) PPC_WEAK_FUNC(sub_83124E10);
PPC_FUNC_IMPL(__imp__sub_83124E10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1600
	ctx.r3.s64 = ctx.r10.s64 + -1600;
	// li r5,4
	ctx.r5.s64 = 4;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124E28"))) PPC_WEAK_FUNC(sub_83124E28);
PPC_FUNC_IMPL(__imp__sub_83124E28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1632
	ctx.r3.s64 = ctx.r10.s64 + -1632;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124E40"))) PPC_WEAK_FUNC(sub_83124E40);
PPC_FUNC_IMPL(__imp__sub_83124E40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1800
	ctx.r3.s64 = ctx.r10.s64 + -1800;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124E58"))) PPC_WEAK_FUNC(sub_83124E58);
PPC_FUNC_IMPL(__imp__sub_83124E58) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1544
	ctx.r3.s64 = ctx.r10.s64 + -1544;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124E70"))) PPC_WEAK_FUNC(sub_83124E70);
PPC_FUNC_IMPL(__imp__sub_83124E70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-30252
	ctx.r4.s64 = ctx.r11.s64 + -30252;
	// addi r3,r10,-1888
	ctx.r3.s64 = ctx.r10.s64 + -1888;
	// li r5,140
	ctx.r5.s64 = 140;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124E88"))) PPC_WEAK_FUNC(sub_83124E88);
PPC_FUNC_IMPL(__imp__sub_83124E88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1840
	ctx.r3.s64 = ctx.r10.s64 + -1840;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124EA0"))) PPC_WEAK_FUNC(sub_83124EA0);
PPC_FUNC_IMPL(__imp__sub_83124EA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1384
	ctx.r3.s64 = ctx.r10.s64 + -1384;
	// li r5,4
	ctx.r5.s64 = 4;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124EB8"))) PPC_WEAK_FUNC(sub_83124EB8);
PPC_FUNC_IMPL(__imp__sub_83124EB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-30252
	ctx.r4.s64 = ctx.r11.s64 + -30252;
	// addi r3,r10,-1624
	ctx.r3.s64 = ctx.r10.s64 + -1624;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124ED0"))) PPC_WEAK_FUNC(sub_83124ED0);
PPC_FUNC_IMPL(__imp__sub_83124ED0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-30252
	ctx.r4.s64 = ctx.r11.s64 + -30252;
	// addi r3,r10,-1792
	ctx.r3.s64 = ctx.r10.s64 + -1792;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124EE8"))) PPC_WEAK_FUNC(sub_83124EE8);
PPC_FUNC_IMPL(__imp__sub_83124EE8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-30252
	ctx.r4.s64 = ctx.r11.s64 + -30252;
	// addi r3,r10,-1720
	ctx.r3.s64 = ctx.r10.s64 + -1720;
	// li r5,12
	ctx.r5.s64 = 12;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124F00"))) PPC_WEAK_FUNC(sub_83124F00);
PPC_FUNC_IMPL(__imp__sub_83124F00) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1896
	ctx.r3.s64 = ctx.r10.s64 + -1896;
	// li r5,40
	ctx.r5.s64 = 40;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124F18"))) PPC_WEAK_FUNC(sub_83124F18);
PPC_FUNC_IMPL(__imp__sub_83124F18) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1704
	ctx.r3.s64 = ctx.r10.s64 + -1704;
	// li r5,4
	ctx.r5.s64 = 4;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124F30"))) PPC_WEAK_FUNC(sub_83124F30);
PPC_FUNC_IMPL(__imp__sub_83124F30) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1856
	ctx.r3.s64 = ctx.r10.s64 + -1856;
	// li r5,4
	ctx.r5.s64 = 4;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124F48"))) PPC_WEAK_FUNC(sub_83124F48);
PPC_FUNC_IMPL(__imp__sub_83124F48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1280
	ctx.r3.s64 = ctx.r10.s64 + -1280;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124F60"))) PPC_WEAK_FUNC(sub_83124F60);
PPC_FUNC_IMPL(__imp__sub_83124F60) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1680
	ctx.r3.s64 = ctx.r10.s64 + -1680;
	// li r5,48
	ctx.r5.s64 = 48;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124F78"))) PPC_WEAK_FUNC(sub_83124F78);
PPC_FUNC_IMPL(__imp__sub_83124F78) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1816
	ctx.r3.s64 = ctx.r10.s64 + -1816;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124F90"))) PPC_WEAK_FUNC(sub_83124F90);
PPC_FUNC_IMPL(__imp__sub_83124F90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1640
	ctx.r3.s64 = ctx.r10.s64 + -1640;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124FA8"))) PPC_WEAK_FUNC(sub_83124FA8);
PPC_FUNC_IMPL(__imp__sub_83124FA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1768
	ctx.r3.s64 = ctx.r10.s64 + -1768;
	// li r5,20
	ctx.r5.s64 = 20;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124FC0"))) PPC_WEAK_FUNC(sub_83124FC0);
PPC_FUNC_IMPL(__imp__sub_83124FC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1728
	ctx.r3.s64 = ctx.r10.s64 + -1728;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124FD8"))) PPC_WEAK_FUNC(sub_83124FD8);
PPC_FUNC_IMPL(__imp__sub_83124FD8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1376
	ctx.r3.s64 = ctx.r10.s64 + -1376;
	// li r5,236
	ctx.r5.s64 = 236;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83124FF0"))) PPC_WEAK_FUNC(sub_83124FF0);
PPC_FUNC_IMPL(__imp__sub_83124FF0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1808
	ctx.r3.s64 = ctx.r10.s64 + -1808;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83125008"))) PPC_WEAK_FUNC(sub_83125008);
PPC_FUNC_IMPL(__imp__sub_83125008) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1568
	ctx.r3.s64 = ctx.r10.s64 + -1568;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83125020"))) PPC_WEAK_FUNC(sub_83125020);
PPC_FUNC_IMPL(__imp__sub_83125020) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1272
	ctx.r3.s64 = ctx.r10.s64 + -1272;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83125038"))) PPC_WEAK_FUNC(sub_83125038);
PPC_FUNC_IMPL(__imp__sub_83125038) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r4,r11,-29556
	ctx.r4.s64 = ctx.r11.s64 + -29556;
	// addi r3,r10,-1760
	ctx.r3.s64 = ctx.r10.s64 + -1760;
	// li r5,8
	ctx.r5.s64 = 8;
	// b 0x82d9f6e0
	sub_82D9F6E0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83125050"))) PPC_WEAK_FUNC(sub_83125050);
PPC_FUNC_IMPL(__imp__sub_83125050) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125088
	if (!ctx.cr6.eq) goto loc_83125088;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-680(r8)
	PPC_STORE_U32(ctx.r8.u32 + -680, ctx.r11.u32);
	// blr 
	return;
loc_83125088:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-680(r9)
	PPC_STORE_U32(ctx.r9.u32 + -680, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831250A4"))) PPC_WEAK_FUNC(sub_831250A4);
PPC_FUNC_IMPL(__imp__sub_831250A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831250A8"))) PPC_WEAK_FUNC(sub_831250A8);
PPC_FUNC_IMPL(__imp__sub_831250A8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831250e0
	if (!ctx.cr6.eq) goto loc_831250E0;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-840(r8)
	PPC_STORE_U32(ctx.r8.u32 + -840, ctx.r11.u32);
	// blr 
	return;
loc_831250E0:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-840(r9)
	PPC_STORE_U32(ctx.r9.u32 + -840, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831250FC"))) PPC_WEAK_FUNC(sub_831250FC);
PPC_FUNC_IMPL(__imp__sub_831250FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125100"))) PPC_WEAK_FUNC(sub_83125100);
PPC_FUNC_IMPL(__imp__sub_83125100) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125138
	if (!ctx.cr6.eq) goto loc_83125138;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-880(r8)
	PPC_STORE_U32(ctx.r8.u32 + -880, ctx.r11.u32);
	// blr 
	return;
loc_83125138:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-880(r9)
	PPC_STORE_U32(ctx.r9.u32 + -880, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125154"))) PPC_WEAK_FUNC(sub_83125154);
PPC_FUNC_IMPL(__imp__sub_83125154) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125158"))) PPC_WEAK_FUNC(sub_83125158);
PPC_FUNC_IMPL(__imp__sub_83125158) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125190
	if (!ctx.cr6.eq) goto loc_83125190;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-320(r8)
	PPC_STORE_U32(ctx.r8.u32 + -320, ctx.r11.u32);
	// blr 
	return;
loc_83125190:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-320(r9)
	PPC_STORE_U32(ctx.r9.u32 + -320, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831251AC"))) PPC_WEAK_FUNC(sub_831251AC);
PPC_FUNC_IMPL(__imp__sub_831251AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831251B0"))) PPC_WEAK_FUNC(sub_831251B0);
PPC_FUNC_IMPL(__imp__sub_831251B0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831251e8
	if (!ctx.cr6.eq) goto loc_831251E8;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-328(r8)
	PPC_STORE_U32(ctx.r8.u32 + -328, ctx.r11.u32);
	// blr 
	return;
loc_831251E8:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-328(r9)
	PPC_STORE_U32(ctx.r9.u32 + -328, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125204"))) PPC_WEAK_FUNC(sub_83125204);
PPC_FUNC_IMPL(__imp__sub_83125204) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125208"))) PPC_WEAK_FUNC(sub_83125208);
PPC_FUNC_IMPL(__imp__sub_83125208) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125240
	if (!ctx.cr6.eq) goto loc_83125240;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-964(r8)
	PPC_STORE_U32(ctx.r8.u32 + -964, ctx.r11.u32);
	// blr 
	return;
loc_83125240:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-964(r9)
	PPC_STORE_U32(ctx.r9.u32 + -964, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312525C"))) PPC_WEAK_FUNC(sub_8312525C);
PPC_FUNC_IMPL(__imp__sub_8312525C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125260"))) PPC_WEAK_FUNC(sub_83125260);
PPC_FUNC_IMPL(__imp__sub_83125260) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125298
	if (!ctx.cr6.eq) goto loc_83125298;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-608(r8)
	PPC_STORE_U32(ctx.r8.u32 + -608, ctx.r11.u32);
	// blr 
	return;
loc_83125298:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-608(r9)
	PPC_STORE_U32(ctx.r9.u32 + -608, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831252B4"))) PPC_WEAK_FUNC(sub_831252B4);
PPC_FUNC_IMPL(__imp__sub_831252B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831252B8"))) PPC_WEAK_FUNC(sub_831252B8);
PPC_FUNC_IMPL(__imp__sub_831252B8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831252f0
	if (!ctx.cr6.eq) goto loc_831252F0;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-1036(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1036, ctx.r11.u32);
	// blr 
	return;
loc_831252F0:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-1036(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1036, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312530C"))) PPC_WEAK_FUNC(sub_8312530C);
PPC_FUNC_IMPL(__imp__sub_8312530C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125310"))) PPC_WEAK_FUNC(sub_83125310);
PPC_FUNC_IMPL(__imp__sub_83125310) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125348
	if (!ctx.cr6.eq) goto loc_83125348;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-312(r8)
	PPC_STORE_U32(ctx.r8.u32 + -312, ctx.r11.u32);
	// blr 
	return;
loc_83125348:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-312(r9)
	PPC_STORE_U32(ctx.r9.u32 + -312, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125364"))) PPC_WEAK_FUNC(sub_83125364);
PPC_FUNC_IMPL(__imp__sub_83125364) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125368"))) PPC_WEAK_FUNC(sub_83125368);
PPC_FUNC_IMPL(__imp__sub_83125368) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831253a0
	if (!ctx.cr6.eq) goto loc_831253A0;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-748(r8)
	PPC_STORE_U32(ctx.r8.u32 + -748, ctx.r11.u32);
	// blr 
	return;
loc_831253A0:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-748(r9)
	PPC_STORE_U32(ctx.r9.u32 + -748, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831253BC"))) PPC_WEAK_FUNC(sub_831253BC);
PPC_FUNC_IMPL(__imp__sub_831253BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831253C0"))) PPC_WEAK_FUNC(sub_831253C0);
PPC_FUNC_IMPL(__imp__sub_831253C0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831253f8
	if (!ctx.cr6.eq) goto loc_831253F8;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-1080(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1080, ctx.r11.u32);
	// blr 
	return;
loc_831253F8:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-1080(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1080, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125414"))) PPC_WEAK_FUNC(sub_83125414);
PPC_FUNC_IMPL(__imp__sub_83125414) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125418"))) PPC_WEAK_FUNC(sub_83125418);
PPC_FUNC_IMPL(__imp__sub_83125418) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125450
	if (!ctx.cr6.eq) goto loc_83125450;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-1040(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1040, ctx.r11.u32);
	// blr 
	return;
loc_83125450:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-1040(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1040, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312546C"))) PPC_WEAK_FUNC(sub_8312546C);
PPC_FUNC_IMPL(__imp__sub_8312546C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125470"))) PPC_WEAK_FUNC(sub_83125470);
PPC_FUNC_IMPL(__imp__sub_83125470) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831254a8
	if (!ctx.cr6.eq) goto loc_831254A8;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-444(r8)
	PPC_STORE_U32(ctx.r8.u32 + -444, ctx.r11.u32);
	// blr 
	return;
loc_831254A8:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-444(r9)
	PPC_STORE_U32(ctx.r9.u32 + -444, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831254C4"))) PPC_WEAK_FUNC(sub_831254C4);
PPC_FUNC_IMPL(__imp__sub_831254C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831254C8"))) PPC_WEAK_FUNC(sub_831254C8);
PPC_FUNC_IMPL(__imp__sub_831254C8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125500
	if (!ctx.cr6.eq) goto loc_83125500;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-428(r8)
	PPC_STORE_U32(ctx.r8.u32 + -428, ctx.r11.u32);
	// blr 
	return;
loc_83125500:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-428(r9)
	PPC_STORE_U32(ctx.r9.u32 + -428, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312551C"))) PPC_WEAK_FUNC(sub_8312551C);
PPC_FUNC_IMPL(__imp__sub_8312551C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125520"))) PPC_WEAK_FUNC(sub_83125520);
PPC_FUNC_IMPL(__imp__sub_83125520) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125558
	if (!ctx.cr6.eq) goto loc_83125558;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-432(r8)
	PPC_STORE_U32(ctx.r8.u32 + -432, ctx.r11.u32);
	// blr 
	return;
loc_83125558:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-432(r9)
	PPC_STORE_U32(ctx.r9.u32 + -432, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125574"))) PPC_WEAK_FUNC(sub_83125574);
PPC_FUNC_IMPL(__imp__sub_83125574) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125578"))) PPC_WEAK_FUNC(sub_83125578);
PPC_FUNC_IMPL(__imp__sub_83125578) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831255b0
	if (!ctx.cr6.eq) goto loc_831255B0;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-524(r8)
	PPC_STORE_U32(ctx.r8.u32 + -524, ctx.r11.u32);
	// blr 
	return;
loc_831255B0:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-524(r9)
	PPC_STORE_U32(ctx.r9.u32 + -524, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831255CC"))) PPC_WEAK_FUNC(sub_831255CC);
PPC_FUNC_IMPL(__imp__sub_831255CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831255D0"))) PPC_WEAK_FUNC(sub_831255D0);
PPC_FUNC_IMPL(__imp__sub_831255D0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125608
	if (!ctx.cr6.eq) goto loc_83125608;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-568(r8)
	PPC_STORE_U32(ctx.r8.u32 + -568, ctx.r11.u32);
	// blr 
	return;
loc_83125608:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-568(r9)
	PPC_STORE_U32(ctx.r9.u32 + -568, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125624"))) PPC_WEAK_FUNC(sub_83125624);
PPC_FUNC_IMPL(__imp__sub_83125624) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125628"))) PPC_WEAK_FUNC(sub_83125628);
PPC_FUNC_IMPL(__imp__sub_83125628) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125660
	if (!ctx.cr6.eq) goto loc_83125660;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-888(r8)
	PPC_STORE_U32(ctx.r8.u32 + -888, ctx.r11.u32);
	// blr 
	return;
loc_83125660:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-888(r9)
	PPC_STORE_U32(ctx.r9.u32 + -888, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312567C"))) PPC_WEAK_FUNC(sub_8312567C);
PPC_FUNC_IMPL(__imp__sub_8312567C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125680"))) PPC_WEAK_FUNC(sub_83125680);
PPC_FUNC_IMPL(__imp__sub_83125680) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831256b8
	if (!ctx.cr6.eq) goto loc_831256B8;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-876(r8)
	PPC_STORE_U32(ctx.r8.u32 + -876, ctx.r11.u32);
	// blr 
	return;
loc_831256B8:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-876(r9)
	PPC_STORE_U32(ctx.r9.u32 + -876, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831256D4"))) PPC_WEAK_FUNC(sub_831256D4);
PPC_FUNC_IMPL(__imp__sub_831256D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831256D8"))) PPC_WEAK_FUNC(sub_831256D8);
PPC_FUNC_IMPL(__imp__sub_831256D8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125710
	if (!ctx.cr6.eq) goto loc_83125710;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-452(r8)
	PPC_STORE_U32(ctx.r8.u32 + -452, ctx.r11.u32);
	// blr 
	return;
loc_83125710:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-452(r9)
	PPC_STORE_U32(ctx.r9.u32 + -452, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312572C"))) PPC_WEAK_FUNC(sub_8312572C);
PPC_FUNC_IMPL(__imp__sub_8312572C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125730"))) PPC_WEAK_FUNC(sub_83125730);
PPC_FUNC_IMPL(__imp__sub_83125730) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125768
	if (!ctx.cr6.eq) goto loc_83125768;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-1160(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1160, ctx.r11.u32);
	// blr 
	return;
loc_83125768:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-1160(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1160, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125784"))) PPC_WEAK_FUNC(sub_83125784);
PPC_FUNC_IMPL(__imp__sub_83125784) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125788"))) PPC_WEAK_FUNC(sub_83125788);
PPC_FUNC_IMPL(__imp__sub_83125788) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831257c0
	if (!ctx.cr6.eq) goto loc_831257C0;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-436(r8)
	PPC_STORE_U32(ctx.r8.u32 + -436, ctx.r11.u32);
	// blr 
	return;
loc_831257C0:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-436(r9)
	PPC_STORE_U32(ctx.r9.u32 + -436, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831257DC"))) PPC_WEAK_FUNC(sub_831257DC);
PPC_FUNC_IMPL(__imp__sub_831257DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831257E0"))) PPC_WEAK_FUNC(sub_831257E0);
PPC_FUNC_IMPL(__imp__sub_831257E0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125818
	if (!ctx.cr6.eq) goto loc_83125818;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-604(r8)
	PPC_STORE_U32(ctx.r8.u32 + -604, ctx.r11.u32);
	// blr 
	return;
loc_83125818:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-604(r9)
	PPC_STORE_U32(ctx.r9.u32 + -604, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125834"))) PPC_WEAK_FUNC(sub_83125834);
PPC_FUNC_IMPL(__imp__sub_83125834) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125838"))) PPC_WEAK_FUNC(sub_83125838);
PPC_FUNC_IMPL(__imp__sub_83125838) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125870
	if (!ctx.cr6.eq) goto loc_83125870;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-1120(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1120, ctx.r11.u32);
	// blr 
	return;
loc_83125870:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-1120(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1120, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312588C"))) PPC_WEAK_FUNC(sub_8312588C);
PPC_FUNC_IMPL(__imp__sub_8312588C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125890"))) PPC_WEAK_FUNC(sub_83125890);
PPC_FUNC_IMPL(__imp__sub_83125890) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831258c8
	if (!ctx.cr6.eq) goto loc_831258C8;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-528(r8)
	PPC_STORE_U32(ctx.r8.u32 + -528, ctx.r11.u32);
	// blr 
	return;
loc_831258C8:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-528(r9)
	PPC_STORE_U32(ctx.r9.u32 + -528, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831258E4"))) PPC_WEAK_FUNC(sub_831258E4);
PPC_FUNC_IMPL(__imp__sub_831258E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831258E8"))) PPC_WEAK_FUNC(sub_831258E8);
PPC_FUNC_IMPL(__imp__sub_831258E8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125920
	if (!ctx.cr6.eq) goto loc_83125920;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-832(r8)
	PPC_STORE_U32(ctx.r8.u32 + -832, ctx.r11.u32);
	// blr 
	return;
loc_83125920:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-832(r9)
	PPC_STORE_U32(ctx.r9.u32 + -832, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312593C"))) PPC_WEAK_FUNC(sub_8312593C);
PPC_FUNC_IMPL(__imp__sub_8312593C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125940"))) PPC_WEAK_FUNC(sub_83125940);
PPC_FUNC_IMPL(__imp__sub_83125940) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125978
	if (!ctx.cr6.eq) goto loc_83125978;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-968(r8)
	PPC_STORE_U32(ctx.r8.u32 + -968, ctx.r11.u32);
	// blr 
	return;
loc_83125978:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-968(r9)
	PPC_STORE_U32(ctx.r9.u32 + -968, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125994"))) PPC_WEAK_FUNC(sub_83125994);
PPC_FUNC_IMPL(__imp__sub_83125994) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125998"))) PPC_WEAK_FUNC(sub_83125998);
PPC_FUNC_IMPL(__imp__sub_83125998) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831259d0
	if (!ctx.cr6.eq) goto loc_831259D0;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-324(r8)
	PPC_STORE_U32(ctx.r8.u32 + -324, ctx.r11.u32);
	// blr 
	return;
loc_831259D0:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-324(r9)
	PPC_STORE_U32(ctx.r9.u32 + -324, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831259EC"))) PPC_WEAK_FUNC(sub_831259EC);
PPC_FUNC_IMPL(__imp__sub_831259EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831259F0"))) PPC_WEAK_FUNC(sub_831259F0);
PPC_FUNC_IMPL(__imp__sub_831259F0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125a28
	if (!ctx.cr6.eq) goto loc_83125A28;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-316(r8)
	PPC_STORE_U32(ctx.r8.u32 + -316, ctx.r11.u32);
	// blr 
	return;
loc_83125A28:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-316(r9)
	PPC_STORE_U32(ctx.r9.u32 + -316, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125A44"))) PPC_WEAK_FUNC(sub_83125A44);
PPC_FUNC_IMPL(__imp__sub_83125A44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125A48"))) PPC_WEAK_FUNC(sub_83125A48);
PPC_FUNC_IMPL(__imp__sub_83125A48) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125a80
	if (!ctx.cr6.eq) goto loc_83125A80;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-752(r8)
	PPC_STORE_U32(ctx.r8.u32 + -752, ctx.r11.u32);
	// blr 
	return;
loc_83125A80:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-752(r9)
	PPC_STORE_U32(ctx.r9.u32 + -752, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125A9C"))) PPC_WEAK_FUNC(sub_83125A9C);
PPC_FUNC_IMPL(__imp__sub_83125A9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125AA0"))) PPC_WEAK_FUNC(sub_83125AA0);
PPC_FUNC_IMPL(__imp__sub_83125AA0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125ad8
	if (!ctx.cr6.eq) goto loc_83125AD8;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-756(r8)
	PPC_STORE_U32(ctx.r8.u32 + -756, ctx.r11.u32);
	// blr 
	return;
loc_83125AD8:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-756(r9)
	PPC_STORE_U32(ctx.r9.u32 + -756, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125AF4"))) PPC_WEAK_FUNC(sub_83125AF4);
PPC_FUNC_IMPL(__imp__sub_83125AF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125AF8"))) PPC_WEAK_FUNC(sub_83125AF8);
PPC_FUNC_IMPL(__imp__sub_83125AF8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125b30
	if (!ctx.cr6.eq) goto loc_83125B30;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-928(r8)
	PPC_STORE_U32(ctx.r8.u32 + -928, ctx.r11.u32);
	// blr 
	return;
loc_83125B30:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-928(r9)
	PPC_STORE_U32(ctx.r9.u32 + -928, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125B4C"))) PPC_WEAK_FUNC(sub_83125B4C);
PPC_FUNC_IMPL(__imp__sub_83125B4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125B50"))) PPC_WEAK_FUNC(sub_83125B50);
PPC_FUNC_IMPL(__imp__sub_83125B50) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125b88
	if (!ctx.cr6.eq) goto loc_83125B88;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-760(r8)
	PPC_STORE_U32(ctx.r8.u32 + -760, ctx.r11.u32);
	// blr 
	return;
loc_83125B88:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-760(r9)
	PPC_STORE_U32(ctx.r9.u32 + -760, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125BA4"))) PPC_WEAK_FUNC(sub_83125BA4);
PPC_FUNC_IMPL(__imp__sub_83125BA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125BA8"))) PPC_WEAK_FUNC(sub_83125BA8);
PPC_FUNC_IMPL(__imp__sub_83125BA8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125be0
	if (!ctx.cr6.eq) goto loc_83125BE0;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-456(r8)
	PPC_STORE_U32(ctx.r8.u32 + -456, ctx.r11.u32);
	// blr 
	return;
loc_83125BE0:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-456(r9)
	PPC_STORE_U32(ctx.r9.u32 + -456, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125BFC"))) PPC_WEAK_FUNC(sub_83125BFC);
PPC_FUNC_IMPL(__imp__sub_83125BFC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125C00"))) PPC_WEAK_FUNC(sub_83125C00);
PPC_FUNC_IMPL(__imp__sub_83125C00) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125c38
	if (!ctx.cr6.eq) goto loc_83125C38;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-308(r8)
	PPC_STORE_U32(ctx.r8.u32 + -308, ctx.r11.u32);
	// blr 
	return;
loc_83125C38:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-308(r9)
	PPC_STORE_U32(ctx.r9.u32 + -308, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125C54"))) PPC_WEAK_FUNC(sub_83125C54);
PPC_FUNC_IMPL(__imp__sub_83125C54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125C58"))) PPC_WEAK_FUNC(sub_83125C58);
PPC_FUNC_IMPL(__imp__sub_83125C58) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125c90
	if (!ctx.cr6.eq) goto loc_83125C90;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-884(r8)
	PPC_STORE_U32(ctx.r8.u32 + -884, ctx.r11.u32);
	// blr 
	return;
loc_83125C90:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-884(r9)
	PPC_STORE_U32(ctx.r9.u32 + -884, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125CAC"))) PPC_WEAK_FUNC(sub_83125CAC);
PPC_FUNC_IMPL(__imp__sub_83125CAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125CB0"))) PPC_WEAK_FUNC(sub_83125CB0);
PPC_FUNC_IMPL(__imp__sub_83125CB0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125ce8
	if (!ctx.cr6.eq) goto loc_83125CE8;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-836(r8)
	PPC_STORE_U32(ctx.r8.u32 + -836, ctx.r11.u32);
	// blr 
	return;
loc_83125CE8:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-836(r9)
	PPC_STORE_U32(ctx.r9.u32 + -836, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125D04"))) PPC_WEAK_FUNC(sub_83125D04);
PPC_FUNC_IMPL(__imp__sub_83125D04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125D08"))) PPC_WEAK_FUNC(sub_83125D08);
PPC_FUNC_IMPL(__imp__sub_83125D08) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125d40
	if (!ctx.cr6.eq) goto loc_83125D40;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-448(r8)
	PPC_STORE_U32(ctx.r8.u32 + -448, ctx.r11.u32);
	// blr 
	return;
loc_83125D40:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-448(r9)
	PPC_STORE_U32(ctx.r9.u32 + -448, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125D5C"))) PPC_WEAK_FUNC(sub_83125D5C);
PPC_FUNC_IMPL(__imp__sub_83125D5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125D60"))) PPC_WEAK_FUNC(sub_83125D60);
PPC_FUNC_IMPL(__imp__sub_83125D60) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83125d98
	if (!ctx.cr6.eq) goto loc_83125D98;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// ori r11,r11,1
	ctx.r11.u64 = ctx.r11.u64 | 1;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// stw r11,-12232(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12232, ctx.r11.u32);
	// lwz r11,-12252(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r9)
	PPC_STORE_U32(ctx.r9.u32 + -12252, ctx.r11.u32);
	// stw r11,-440(r8)
	PPC_STORE_U32(ctx.r8.u32 + -440, ctx.r11.u32);
	// blr 
	return;
loc_83125D98:
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lwz r11,-12252(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12252);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,-12252(r10)
	PPC_STORE_U32(ctx.r10.u32 + -12252, ctx.r11.u32);
	// stw r11,-440(r9)
	PPC_STORE_U32(ctx.r9.u32 + -440, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125DB4"))) PPC_WEAK_FUNC(sub_83125DB4);
PPC_FUNC_IMPL(__imp__sub_83125DB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125DB8"))) PPC_WEAK_FUNC(sub_83125DB8);
PPC_FUNC_IMPL(__imp__sub_83125DB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,-19008
	ctx.r9.s64 = ctx.r11.s64 + -19008;
	// addi r8,r10,-1456
	ctx.r8.s64 = ctx.r10.s64 + -1456;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83125DD4"))) PPC_WEAK_FUNC(sub_83125DD4);
PPC_FUNC_IMPL(__imp__sub_83125DD4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125DD8"))) PPC_WEAK_FUNC(sub_83125DD8);
PPC_FUNC_IMPL(__imp__sub_83125DD8) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10028
	ctx.r4.s64 = ctx.r10.s64 + 10028;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83125E08;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-520
	ctx.r3.s64 = ctx.r31.s64 + -520;
	// bl 0x82df5e18
	ctx.lr = 0x83125E18;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30728
	ctx.r11.s64 = ctx.r11.s64 + 30728;
	// addi r3,r9,19856
	ctx.r3.s64 = ctx.r9.s64 + 19856;
	// stw r11,-520(r31)
	PPC_STORE_U32(ctx.r31.u32 + -520, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83125E30;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83125E44"))) PPC_WEAK_FUNC(sub_83125E44);
PPC_FUNC_IMPL(__imp__sub_83125E44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125E48"))) PPC_WEAK_FUNC(sub_83125E48);
PPC_FUNC_IMPL(__imp__sub_83125E48) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10084
	ctx.r4.s64 = ctx.r10.s64 + 10084;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83125E78;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-1152
	ctx.r3.s64 = ctx.r31.s64 + -1152;
	// bl 0x82df5e18
	ctx.lr = 0x83125E88;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30756
	ctx.r11.s64 = ctx.r11.s64 + 30756;
	// addi r3,r9,19840
	ctx.r3.s64 = ctx.r9.s64 + 19840;
	// stw r11,-1152(r31)
	PPC_STORE_U32(ctx.r31.u32 + -1152, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83125EA0;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83125EB4"))) PPC_WEAK_FUNC(sub_83125EB4);
PPC_FUNC_IMPL(__imp__sub_83125EB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125EB8"))) PPC_WEAK_FUNC(sub_83125EB8);
PPC_FUNC_IMPL(__imp__sub_83125EB8) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10120
	ctx.r4.s64 = ctx.r10.s64 + 10120;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83125EE8;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-488
	ctx.r3.s64 = ctx.r31.s64 + -488;
	// bl 0x82df5e18
	ctx.lr = 0x83125EF8;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30784
	ctx.r11.s64 = ctx.r11.s64 + 30784;
	// addi r3,r9,19824
	ctx.r3.s64 = ctx.r9.s64 + 19824;
	// stw r11,-488(r31)
	PPC_STORE_U32(ctx.r31.u32 + -488, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83125F10;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83125F24"))) PPC_WEAK_FUNC(sub_83125F24);
PPC_FUNC_IMPL(__imp__sub_83125F24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125F28"))) PPC_WEAK_FUNC(sub_83125F28);
PPC_FUNC_IMPL(__imp__sub_83125F28) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10156
	ctx.r4.s64 = ctx.r10.s64 + 10156;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83125F58;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-1192
	ctx.r3.s64 = ctx.r31.s64 + -1192;
	// bl 0x82df5e18
	ctx.lr = 0x83125F68;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30812
	ctx.r11.s64 = ctx.r11.s64 + 30812;
	// addi r3,r9,19808
	ctx.r3.s64 = ctx.r9.s64 + 19808;
	// stw r11,-1192(r31)
	PPC_STORE_U32(ctx.r31.u32 + -1192, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83125F80;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83125F94"))) PPC_WEAK_FUNC(sub_83125F94);
PPC_FUNC_IMPL(__imp__sub_83125F94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83125F98"))) PPC_WEAK_FUNC(sub_83125F98);
PPC_FUNC_IMPL(__imp__sub_83125F98) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10192
	ctx.r4.s64 = ctx.r10.s64 + 10192;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83125FC8;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-712
	ctx.r3.s64 = ctx.r31.s64 + -712;
	// bl 0x82df5e18
	ctx.lr = 0x83125FD8;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30840
	ctx.r11.s64 = ctx.r11.s64 + 30840;
	// addi r3,r9,19792
	ctx.r3.s64 = ctx.r9.s64 + 19792;
	// stw r11,-712(r31)
	PPC_STORE_U32(ctx.r31.u32 + -712, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83125FF0;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126004"))) PPC_WEAK_FUNC(sub_83126004);
PPC_FUNC_IMPL(__imp__sub_83126004) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126008"))) PPC_WEAK_FUNC(sub_83126008);
PPC_FUNC_IMPL(__imp__sub_83126008) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10228
	ctx.r4.s64 = ctx.r10.s64 + 10228;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126038;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-1000
	ctx.r3.s64 = ctx.r31.s64 + -1000;
	// bl 0x82df5e18
	ctx.lr = 0x83126048;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30868
	ctx.r11.s64 = ctx.r11.s64 + 30868;
	// addi r3,r9,19776
	ctx.r3.s64 = ctx.r9.s64 + 19776;
	// stw r11,-1000(r31)
	PPC_STORE_U32(ctx.r31.u32 + -1000, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126060;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126074"))) PPC_WEAK_FUNC(sub_83126074);
PPC_FUNC_IMPL(__imp__sub_83126074) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126078"))) PPC_WEAK_FUNC(sub_83126078);
PPC_FUNC_IMPL(__imp__sub_83126078) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10264
	ctx.r4.s64 = ctx.r10.s64 + 10264;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x831260A8;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-1032
	ctx.r3.s64 = ctx.r31.s64 + -1032;
	// bl 0x82df5e18
	ctx.lr = 0x831260B8;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30896
	ctx.r11.s64 = ctx.r11.s64 + 30896;
	// addi r3,r9,19760
	ctx.r3.s64 = ctx.r9.s64 + 19760;
	// stw r11,-1032(r31)
	PPC_STORE_U32(ctx.r31.u32 + -1032, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831260D0;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_831260E4"))) PPC_WEAK_FUNC(sub_831260E4);
PPC_FUNC_IMPL(__imp__sub_831260E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831260E8"))) PPC_WEAK_FUNC(sub_831260E8);
PPC_FUNC_IMPL(__imp__sub_831260E8) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10300
	ctx.r4.s64 = ctx.r10.s64 + 10300;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126118;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-560
	ctx.r3.s64 = ctx.r31.s64 + -560;
	// bl 0x82df5e18
	ctx.lr = 0x83126128;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30924
	ctx.r11.s64 = ctx.r11.s64 + 30924;
	// addi r3,r9,19744
	ctx.r3.s64 = ctx.r9.s64 + 19744;
	// stw r11,-560(r31)
	PPC_STORE_U32(ctx.r31.u32 + -560, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126140;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126154"))) PPC_WEAK_FUNC(sub_83126154);
PPC_FUNC_IMPL(__imp__sub_83126154) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126158"))) PPC_WEAK_FUNC(sub_83126158);
PPC_FUNC_IMPL(__imp__sub_83126158) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10336
	ctx.r4.s64 = ctx.r10.s64 + 10336;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126188;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-424
	ctx.r3.s64 = ctx.r31.s64 + -424;
	// bl 0x82df5e18
	ctx.lr = 0x83126198;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30952
	ctx.r11.s64 = ctx.r11.s64 + 30952;
	// addi r3,r9,19728
	ctx.r3.s64 = ctx.r9.s64 + 19728;
	// stw r11,-424(r31)
	PPC_STORE_U32(ctx.r31.u32 + -424, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831261B0;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_831261C4"))) PPC_WEAK_FUNC(sub_831261C4);
PPC_FUNC_IMPL(__imp__sub_831261C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831261C8"))) PPC_WEAK_FUNC(sub_831261C8);
PPC_FUNC_IMPL(__imp__sub_831261C8) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10372
	ctx.r4.s64 = ctx.r10.s64 + 10372;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x831261F8;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-872
	ctx.r3.s64 = ctx.r31.s64 + -872;
	// bl 0x82df5e18
	ctx.lr = 0x83126208;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30980
	ctx.r11.s64 = ctx.r11.s64 + 30980;
	// addi r3,r9,19712
	ctx.r3.s64 = ctx.r9.s64 + 19712;
	// stw r11,-872(r31)
	PPC_STORE_U32(ctx.r31.u32 + -872, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126220;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126234"))) PPC_WEAK_FUNC(sub_83126234);
PPC_FUNC_IMPL(__imp__sub_83126234) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126238"))) PPC_WEAK_FUNC(sub_83126238);
PPC_FUNC_IMPL(__imp__sub_83126238) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10408
	ctx.r4.s64 = ctx.r10.s64 + 10408;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126268;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-640
	ctx.r3.s64 = ctx.r31.s64 + -640;
	// bl 0x82df5e18
	ctx.lr = 0x83126278;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31008
	ctx.r11.s64 = ctx.r11.s64 + 31008;
	// addi r3,r9,19696
	ctx.r3.s64 = ctx.r9.s64 + 19696;
	// stw r11,-640(r31)
	PPC_STORE_U32(ctx.r31.u32 + -640, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126290;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_831262A4"))) PPC_WEAK_FUNC(sub_831262A4);
PPC_FUNC_IMPL(__imp__sub_831262A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831262A8"))) PPC_WEAK_FUNC(sub_831262A8);
PPC_FUNC_IMPL(__imp__sub_831262A8) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10444
	ctx.r4.s64 = ctx.r10.s64 + 10444;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x831262D8;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-744
	ctx.r3.s64 = ctx.r31.s64 + -744;
	// bl 0x82df5e18
	ctx.lr = 0x831262E8;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31036
	ctx.r11.s64 = ctx.r11.s64 + 31036;
	// addi r3,r9,19680
	ctx.r3.s64 = ctx.r9.s64 + 19680;
	// stw r11,-744(r31)
	PPC_STORE_U32(ctx.r31.u32 + -744, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126300;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126314"))) PPC_WEAK_FUNC(sub_83126314);
PPC_FUNC_IMPL(__imp__sub_83126314) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126318"))) PPC_WEAK_FUNC(sub_83126318);
PPC_FUNC_IMPL(__imp__sub_83126318) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10480
	ctx.r4.s64 = ctx.r10.s64 + 10480;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126348;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-392
	ctx.r3.s64 = ctx.r31.s64 + -392;
	// bl 0x82df5e18
	ctx.lr = 0x83126358;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31064
	ctx.r11.s64 = ctx.r11.s64 + 31064;
	// addi r3,r9,19664
	ctx.r3.s64 = ctx.r9.s64 + 19664;
	// stw r11,-392(r31)
	PPC_STORE_U32(ctx.r31.u32 + -392, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126370;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126384"))) PPC_WEAK_FUNC(sub_83126384);
PPC_FUNC_IMPL(__imp__sub_83126384) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126388"))) PPC_WEAK_FUNC(sub_83126388);
PPC_FUNC_IMPL(__imp__sub_83126388) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10516
	ctx.r4.s64 = ctx.r10.s64 + 10516;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x831263B8;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-600
	ctx.r3.s64 = ctx.r31.s64 + -600;
	// bl 0x82df5e18
	ctx.lr = 0x831263C8;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31092
	ctx.r11.s64 = ctx.r11.s64 + 31092;
	// addi r3,r9,19648
	ctx.r3.s64 = ctx.r9.s64 + 19648;
	// stw r11,-600(r31)
	PPC_STORE_U32(ctx.r31.u32 + -600, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831263E0;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_831263F4"))) PPC_WEAK_FUNC(sub_831263F4);
PPC_FUNC_IMPL(__imp__sub_831263F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831263F8"))) PPC_WEAK_FUNC(sub_831263F8);
PPC_FUNC_IMPL(__imp__sub_831263F8) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10552
	ctx.r4.s64 = ctx.r10.s64 + 10552;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126428;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-824
	ctx.r3.s64 = ctx.r31.s64 + -824;
	// bl 0x82df5e18
	ctx.lr = 0x83126438;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31120
	ctx.r11.s64 = ctx.r11.s64 + 31120;
	// addi r3,r9,19632
	ctx.r3.s64 = ctx.r9.s64 + 19632;
	// stw r11,-824(r31)
	PPC_STORE_U32(ctx.r31.u32 + -824, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126450;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126464"))) PPC_WEAK_FUNC(sub_83126464);
PPC_FUNC_IMPL(__imp__sub_83126464) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126468"))) PPC_WEAK_FUNC(sub_83126468);
PPC_FUNC_IMPL(__imp__sub_83126468) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10588
	ctx.r4.s64 = ctx.r10.s64 + 10588;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126498;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-360
	ctx.r3.s64 = ctx.r31.s64 + -360;
	// bl 0x82df5e18
	ctx.lr = 0x831264A8;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31148
	ctx.r11.s64 = ctx.r11.s64 + 31148;
	// addi r3,r9,19616
	ctx.r3.s64 = ctx.r9.s64 + 19616;
	// stw r11,-360(r31)
	PPC_STORE_U32(ctx.r31.u32 + -360, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831264C0;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_831264D4"))) PPC_WEAK_FUNC(sub_831264D4);
PPC_FUNC_IMPL(__imp__sub_831264D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831264D8"))) PPC_WEAK_FUNC(sub_831264D8);
PPC_FUNC_IMPL(__imp__sub_831264D8) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10628
	ctx.r4.s64 = ctx.r10.s64 + 10628;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126508;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-672
	ctx.r3.s64 = ctx.r31.s64 + -672;
	// bl 0x82df5e18
	ctx.lr = 0x83126518;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31176
	ctx.r11.s64 = ctx.r11.s64 + 31176;
	// addi r3,r9,19600
	ctx.r3.s64 = ctx.r9.s64 + 19600;
	// stw r11,-672(r31)
	PPC_STORE_U32(ctx.r31.u32 + -672, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126530;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126544"))) PPC_WEAK_FUNC(sub_83126544);
PPC_FUNC_IMPL(__imp__sub_83126544) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126548"))) PPC_WEAK_FUNC(sub_83126548);
PPC_FUNC_IMPL(__imp__sub_83126548) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10664
	ctx.r4.s64 = ctx.r10.s64 + 10664;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126578;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-792
	ctx.r3.s64 = ctx.r31.s64 + -792;
	// bl 0x82df5e18
	ctx.lr = 0x83126588;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31204
	ctx.r11.s64 = ctx.r11.s64 + 31204;
	// addi r3,r9,19584
	ctx.r3.s64 = ctx.r9.s64 + 19584;
	// stw r11,-792(r31)
	PPC_STORE_U32(ctx.r31.u32 + -792, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831265A0;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_831265B4"))) PPC_WEAK_FUNC(sub_831265B4);
PPC_FUNC_IMPL(__imp__sub_831265B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831265B8"))) PPC_WEAK_FUNC(sub_831265B8);
PPC_FUNC_IMPL(__imp__sub_831265B8) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10700
	ctx.r4.s64 = ctx.r10.s64 + 10700;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x831265E8;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-1072
	ctx.r3.s64 = ctx.r31.s64 + -1072;
	// bl 0x82df5e18
	ctx.lr = 0x831265F8;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31232
	ctx.r11.s64 = ctx.r11.s64 + 31232;
	// addi r3,r9,19568
	ctx.r3.s64 = ctx.r9.s64 + 19568;
	// stw r11,-1072(r31)
	PPC_STORE_U32(ctx.r31.u32 + -1072, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126610;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126624"))) PPC_WEAK_FUNC(sub_83126624);
PPC_FUNC_IMPL(__imp__sub_83126624) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126628"))) PPC_WEAK_FUNC(sub_83126628);
PPC_FUNC_IMPL(__imp__sub_83126628) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,31288
	ctx.r4.s64 = ctx.r10.s64 + 31288;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126658;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-960
	ctx.r3.s64 = ctx.r31.s64 + -960;
	// bl 0x82df5e18
	ctx.lr = 0x83126668;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31260
	ctx.r11.s64 = ctx.r11.s64 + 31260;
	// addi r3,r9,19552
	ctx.r3.s64 = ctx.r9.s64 + 19552;
	// stw r11,-960(r31)
	PPC_STORE_U32(ctx.r31.u32 + -960, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126680;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126694"))) PPC_WEAK_FUNC(sub_83126694);
PPC_FUNC_IMPL(__imp__sub_83126694) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126698"))) PPC_WEAK_FUNC(sub_83126698);
PPC_FUNC_IMPL(__imp__sub_83126698) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,10808
	ctx.r4.s64 = ctx.r10.s64 + 10808;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x831266C8;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-920
	ctx.r3.s64 = ctx.r31.s64 + -920;
	// bl 0x82df5e18
	ctx.lr = 0x831266D8;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31320
	ctx.r11.s64 = ctx.r11.s64 + 31320;
	// addi r3,r9,19536
	ctx.r3.s64 = ctx.r9.s64 + 19536;
	// stw r11,-920(r31)
	PPC_STORE_U32(ctx.r31.u32 + -920, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831266F0;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126704"))) PPC_WEAK_FUNC(sub_83126704);
PPC_FUNC_IMPL(__imp__sub_83126704) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126708"))) PPC_WEAK_FUNC(sub_83126708);
PPC_FUNC_IMPL(__imp__sub_83126708) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,31376
	ctx.r4.s64 = ctx.r10.s64 + 31376;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x83126738;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-1112
	ctx.r3.s64 = ctx.r31.s64 + -1112;
	// bl 0x82df5e18
	ctx.lr = 0x83126748;
	sub_82DF5E18(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31348
	ctx.r11.s64 = ctx.r11.s64 + 31348;
	// addi r3,r9,19520
	ctx.r3.s64 = ctx.r9.s64 + 19520;
	// stw r11,-1112(r31)
	PPC_STORE_U32(ctx.r31.u32 + -1112, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83126760;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_83126774"))) PPC_WEAK_FUNC(sub_83126774);
PPC_FUNC_IMPL(__imp__sub_83126774) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126778"))) PPC_WEAK_FUNC(sub_83126778);
PPC_FUNC_IMPL(__imp__sub_83126778) {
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
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// std r11,88(r1)
	PPC_STORE_U64(ctx.r1.u32 + 88, ctx.r11.u64);
	// li r5,16
	ctx.r5.s64 = 16;
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// addi r4,r10,31376
	ctx.r4.s64 = ctx.r10.s64 + 31376;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82bbd8a8
	ctx.lr = 0x831267A8;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31953
	ctx.r31.s64 = -2094071808;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,-1224
	ctx.r3.s64 = ctx.r31.s64 + -1224;
	// bl 0x82bf2250
	ctx.lr = 0x831267B8;
	sub_82BF2250(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,31392
	ctx.r11.s64 = ctx.r11.s64 + 31392;
	// addi r3,r9,19504
	ctx.r3.s64 = ctx.r9.s64 + 19504;
	// stw r11,-1224(r31)
	PPC_STORE_U32(ctx.r31.u32 + -1224, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831267D0;
	sub_82AE4088(ctx, base);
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

__attribute__((alias("__imp__sub_831267E4"))) PPC_WEAK_FUNC(sub_831267E4);
PPC_FUNC_IMPL(__imp__sub_831267E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831267E8"))) PPC_WEAK_FUNC(sub_831267E8);
PPC_FUNC_IMPL(__imp__sub_831267E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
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
	// addi r5,r11,656
	ctx.r5.s64 = ctx.r11.s64 + 656;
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

__attribute__((alias("__imp__sub_83126830"))) PPC_WEAK_FUNC(sub_83126830);
PPC_FUNC_IMPL(__imp__sub_83126830) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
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
	// addi r5,r11,0
	ctx.r5.s64 = ctx.r11.s64 + 0;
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

__attribute__((alias("__imp__sub_83126878"))) PPC_WEAK_FUNC(sub_83126878);
PPC_FUNC_IMPL(__imp__sub_83126878) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,720
	ctx.r8.s64 = ctx.r10.s64 + 720;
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

__attribute__((alias("__imp__sub_83126898"))) PPC_WEAK_FUNC(sub_83126898);
PPC_FUNC_IMPL(__imp__sub_83126898) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,-9004
	ctx.r9.s64 = ctx.r11.s64 + -9004;
	// addi r8,r10,48
	ctx.r8.s64 = ctx.r10.s64 + 48;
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

__attribute__((alias("__imp__sub_831268B8"))) PPC_WEAK_FUNC(sub_831268B8);
PPC_FUNC_IMPL(__imp__sub_831268B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,-9524
	ctx.r9.s64 = ctx.r11.s64 + -9524;
	// addi r8,r10,-80
	ctx.r8.s64 = ctx.r10.s64 + -80;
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

__attribute__((alias("__imp__sub_831268D8"))) PPC_WEAK_FUNC(sub_831268D8);
PPC_FUNC_IMPL(__imp__sub_831268D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,80
	ctx.r8.s64 = ctx.r10.s64 + 80;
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

__attribute__((alias("__imp__sub_831268F8"))) PPC_WEAK_FUNC(sub_831268F8);
PPC_FUNC_IMPL(__imp__sub_831268F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,-32
	ctx.r8.s64 = ctx.r10.s64 + -32;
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

__attribute__((alias("__imp__sub_83126918"))) PPC_WEAK_FUNC(sub_83126918);
PPC_FUNC_IMPL(__imp__sub_83126918) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-64
	ctx.r8.s64 = ctx.r10.s64 + -64;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83126934"))) PPC_WEAK_FUNC(sub_83126934);
PPC_FUNC_IMPL(__imp__sub_83126934) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126938"))) PPC_WEAK_FUNC(sub_83126938);
PPC_FUNC_IMPL(__imp__sub_83126938) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,64
	ctx.r8.s64 = ctx.r10.s64 + 64;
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

__attribute__((alias("__imp__sub_83126958"))) PPC_WEAK_FUNC(sub_83126958);
PPC_FUNC_IMPL(__imp__sub_83126958) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-176
	ctx.r8.s64 = ctx.r10.s64 + -176;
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

__attribute__((alias("__imp__sub_83126978"))) PPC_WEAK_FUNC(sub_83126978);
PPC_FUNC_IMPL(__imp__sub_83126978) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,2047
	ctx.r10.s64 = 2047;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,752
	ctx.r8.s64 = ctx.r9.s64 + 752;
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

__attribute__((alias("__imp__sub_8312699C"))) PPC_WEAK_FUNC(sub_8312699C);
PPC_FUNC_IMPL(__imp__sub_8312699C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831269A0"))) PPC_WEAK_FUNC(sub_831269A0);
PPC_FUNC_IMPL(__imp__sub_831269A0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,1023
	ctx.r10.s64 = 1023;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-96
	ctx.r8.s64 = ctx.r9.s64 + -96;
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

__attribute__((alias("__imp__sub_831269C4"))) PPC_WEAK_FUNC(sub_831269C4);
PPC_FUNC_IMPL(__imp__sub_831269C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831269C8"))) PPC_WEAK_FUNC(sub_831269C8);
PPC_FUNC_IMPL(__imp__sub_831269C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,-48
	ctx.r10.s64 = ctx.r11.s64 + -48;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831269DC"))) PPC_WEAK_FUNC(sub_831269DC);
PPC_FUNC_IMPL(__imp__sub_831269DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831269E0"))) PPC_WEAK_FUNC(sub_831269E0);
PPC_FUNC_IMPL(__imp__sub_831269E0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,-144
	ctx.r10.s64 = ctx.r11.s64 + -144;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831269F4"))) PPC_WEAK_FUNC(sub_831269F4);
PPC_FUNC_IMPL(__imp__sub_831269F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831269F8"))) PPC_WEAK_FUNC(sub_831269F8);
PPC_FUNC_IMPL(__imp__sub_831269F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,21
	ctx.r10.s64 = 21;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-160
	ctx.r8.s64 = ctx.r9.s64 + -160;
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

__attribute__((alias("__imp__sub_83126A1C"))) PPC_WEAK_FUNC(sub_83126A1C);
PPC_FUNC_IMPL(__imp__sub_83126A1C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126A20"))) PPC_WEAK_FUNC(sub_83126A20);
PPC_FUNC_IMPL(__imp__sub_83126A20) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,22
	ctx.r10.s64 = 22;
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-16
	ctx.r8.s64 = ctx.r9.s64 + -16;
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

__attribute__((alias("__imp__sub_83126A44"))) PPC_WEAK_FUNC(sub_83126A44);
PPC_FUNC_IMPL(__imp__sub_83126A44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83126A48"))) PPC_WEAK_FUNC(sub_83126A48);
PPC_FUNC_IMPL(__imp__sub_83126A48) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,96
	ctx.r8.s64 = ctx.r10.s64 + 96;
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

__attribute__((alias("__imp__sub_83126A68"))) PPC_WEAK_FUNC(sub_83126A68);
PPC_FUNC_IMPL(__imp__sub_83126A68) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,32
	ctx.r8.s64 = ctx.r10.s64 + 32;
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

__attribute__((alias("__imp__sub_83126A88"))) PPC_WEAK_FUNC(sub_83126A88);
PPC_FUNC_IMPL(__imp__sub_83126A88) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,-128
	ctx.r8.s64 = ctx.r10.s64 + -128;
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

