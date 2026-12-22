#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_8311EBF4"))) PPC_WEAK_FUNC(sub_8311EBF4);
PPC_FUNC_IMPL(__imp__sub_8311EBF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EBF8"))) PPC_WEAK_FUNC(sub_8311EBF8);
PPC_FUNC_IMPL(__imp__sub_8311EBF8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,-18208
	ctx.r10.s64 = ctx.r11.s64 + -18208;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311EC0C"))) PPC_WEAK_FUNC(sub_8311EC0C);
PPC_FUNC_IMPL(__imp__sub_8311EC0C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EC10"))) PPC_WEAK_FUNC(sub_8311EC10);
PPC_FUNC_IMPL(__imp__sub_8311EC10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,-18304
	ctx.r10.s64 = ctx.r11.s64 + -18304;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311EC24"))) PPC_WEAK_FUNC(sub_8311EC24);
PPC_FUNC_IMPL(__imp__sub_8311EC24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EC28"))) PPC_WEAK_FUNC(sub_8311EC28);
PPC_FUNC_IMPL(__imp__sub_8311EC28) {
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
	// addi r8,r9,-18320
	ctx.r8.s64 = ctx.r9.s64 + -18320;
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

__attribute__((alias("__imp__sub_8311EC4C"))) PPC_WEAK_FUNC(sub_8311EC4C);
PPC_FUNC_IMPL(__imp__sub_8311EC4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EC50"))) PPC_WEAK_FUNC(sub_8311EC50);
PPC_FUNC_IMPL(__imp__sub_8311EC50) {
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
	// addi r8,r9,-18176
	ctx.r8.s64 = ctx.r9.s64 + -18176;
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

__attribute__((alias("__imp__sub_8311EC74"))) PPC_WEAK_FUNC(sub_8311EC74);
PPC_FUNC_IMPL(__imp__sub_8311EC74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EC78"))) PPC_WEAK_FUNC(sub_8311EC78);
PPC_FUNC_IMPL(__imp__sub_8311EC78) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,-18080
	ctx.r8.s64 = ctx.r10.s64 + -18080;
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

__attribute__((alias("__imp__sub_8311EC98"))) PPC_WEAK_FUNC(sub_8311EC98);
PPC_FUNC_IMPL(__imp__sub_8311EC98) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,-18144
	ctx.r8.s64 = ctx.r10.s64 + -18144;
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

__attribute__((alias("__imp__sub_8311ECB8"))) PPC_WEAK_FUNC(sub_8311ECB8);
PPC_FUNC_IMPL(__imp__sub_8311ECB8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,-18288
	ctx.r8.s64 = ctx.r10.s64 + -18288;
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

__attribute__((alias("__imp__sub_8311ECD8"))) PPC_WEAK_FUNC(sub_8311ECD8);
PPC_FUNC_IMPL(__imp__sub_8311ECD8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,-18272
	ctx.r8.s64 = ctx.r10.s64 + -18272;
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

__attribute__((alias("__imp__sub_8311ECF8"))) PPC_WEAK_FUNC(sub_8311ECF8);
PPC_FUNC_IMPL(__imp__sub_8311ECF8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	PPC_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r30,-31964
	ctx.r30.s64 = -2094792704;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r30,32200
	ctx.r31.s64 = ctx.r30.s64 + 32200;
	// addi r4,r11,-26944
	ctx.r4.s64 = ctx.r11.s64 + -26944;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r31,12
	ctx.r3.s64 = ctx.r31.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x8311ED28;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r10,-31964
	ctx.r10.s64 = -2094792704;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r10,r10,29632
	ctx.r10.s64 = ctx.r10.s64 + 29632;
	// stw r11,32200(r30)
	PPC_STORE_U32(ctx.r30.u32 + 32200, ctx.r11.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r10,44(r31)
	PPC_STORE_U32(ctx.r31.u32 + 44, ctx.r10.u32);
	// addi r3,r9,17304
	ctx.r3.s64 = ctx.r9.s64 + 17304;
	// bl 0x82ae4088
	ctx.lr = 0x8311ED4C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311ED64"))) PPC_WEAK_FUNC(sub_8311ED64);
PPC_FUNC_IMPL(__imp__sub_8311ED64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311ED68"))) PPC_WEAK_FUNC(sub_8311ED68);
PPC_FUNC_IMPL(__imp__sub_8311ED68) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	PPC_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r30,-31964
	ctx.r30.s64 = -2094792704;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r30,32248
	ctx.r31.s64 = ctx.r30.s64 + 32248;
	// addi r4,r11,-26944
	ctx.r4.s64 = ctx.r11.s64 + -26944;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r31,12
	ctx.r3.s64 = ctx.r31.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x8311ED98;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r10,-31964
	ctx.r10.s64 = -2094792704;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r10,r10,29632
	ctx.r10.s64 = ctx.r10.s64 + 29632;
	// stw r11,32248(r30)
	PPC_STORE_U32(ctx.r30.u32 + 32248, ctx.r11.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r10,44(r31)
	PPC_STORE_U32(ctx.r31.u32 + 44, ctx.r10.u32);
	// addi r3,r9,17256
	ctx.r3.s64 = ctx.r9.s64 + 17256;
	// bl 0x82ae4088
	ctx.lr = 0x8311EDBC;
	sub_82AE4088(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311EDD4"))) PPC_WEAK_FUNC(sub_8311EDD4);
PPC_FUNC_IMPL(__imp__sub_8311EDD4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EDD8"))) PPC_WEAK_FUNC(sub_8311EDD8);
PPC_FUNC_IMPL(__imp__sub_8311EDD8) {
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
	// addi r5,r11,-17104
	ctx.r5.s64 = ctx.r11.s64 + -17104;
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

__attribute__((alias("__imp__sub_8311EE20"))) PPC_WEAK_FUNC(sub_8311EE20);
PPC_FUNC_IMPL(__imp__sub_8311EE20) {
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
	// addi r5,r11,-17200
	ctx.r5.s64 = ctx.r11.s64 + -17200;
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

__attribute__((alias("__imp__sub_8311EE68"))) PPC_WEAK_FUNC(sub_8311EE68);
PPC_FUNC_IMPL(__imp__sub_8311EE68) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,-17088
	ctx.r8.s64 = ctx.r10.s64 + -17088;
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

__attribute__((alias("__imp__sub_8311EE88"))) PPC_WEAK_FUNC(sub_8311EE88);
PPC_FUNC_IMPL(__imp__sub_8311EE88) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-17168
	ctx.r8.s64 = ctx.r10.s64 + -17168;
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

__attribute__((alias("__imp__sub_8311EEA8"))) PPC_WEAK_FUNC(sub_8311EEA8);
PPC_FUNC_IMPL(__imp__sub_8311EEA8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,-17280
	ctx.r8.s64 = ctx.r10.s64 + -17280;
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

__attribute__((alias("__imp__sub_8311EEC8"))) PPC_WEAK_FUNC(sub_8311EEC8);
PPC_FUNC_IMPL(__imp__sub_8311EEC8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,-17136
	ctx.r8.s64 = ctx.r10.s64 + -17136;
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

__attribute__((alias("__imp__sub_8311EEE8"))) PPC_WEAK_FUNC(sub_8311EEE8);
PPC_FUNC_IMPL(__imp__sub_8311EEE8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,-17232
	ctx.r8.s64 = ctx.r10.s64 + -17232;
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

__attribute__((alias("__imp__sub_8311EF08"))) PPC_WEAK_FUNC(sub_8311EF08);
PPC_FUNC_IMPL(__imp__sub_8311EF08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-17264
	ctx.r8.s64 = ctx.r10.s64 + -17264;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311EF24"))) PPC_WEAK_FUNC(sub_8311EF24);
PPC_FUNC_IMPL(__imp__sub_8311EF24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EF28"))) PPC_WEAK_FUNC(sub_8311EF28);
PPC_FUNC_IMPL(__imp__sub_8311EF28) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-17152
	ctx.r8.s64 = ctx.r10.s64 + -17152;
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

__attribute__((alias("__imp__sub_8311EF48"))) PPC_WEAK_FUNC(sub_8311EF48);
PPC_FUNC_IMPL(__imp__sub_8311EF48) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-17376
	ctx.r8.s64 = ctx.r10.s64 + -17376;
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

__attribute__((alias("__imp__sub_8311EF68"))) PPC_WEAK_FUNC(sub_8311EF68);
PPC_FUNC_IMPL(__imp__sub_8311EF68) {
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
	// addi r8,r9,-17072
	ctx.r8.s64 = ctx.r9.s64 + -17072;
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

__attribute__((alias("__imp__sub_8311EF8C"))) PPC_WEAK_FUNC(sub_8311EF8C);
PPC_FUNC_IMPL(__imp__sub_8311EF8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EF90"))) PPC_WEAK_FUNC(sub_8311EF90);
PPC_FUNC_IMPL(__imp__sub_8311EF90) {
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
	// addi r8,r9,-17296
	ctx.r8.s64 = ctx.r9.s64 + -17296;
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

__attribute__((alias("__imp__sub_8311EFB4"))) PPC_WEAK_FUNC(sub_8311EFB4);
PPC_FUNC_IMPL(__imp__sub_8311EFB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EFB8"))) PPC_WEAK_FUNC(sub_8311EFB8);
PPC_FUNC_IMPL(__imp__sub_8311EFB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,-17248
	ctx.r10.s64 = ctx.r11.s64 + -17248;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311EFCC"))) PPC_WEAK_FUNC(sub_8311EFCC);
PPC_FUNC_IMPL(__imp__sub_8311EFCC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EFD0"))) PPC_WEAK_FUNC(sub_8311EFD0);
PPC_FUNC_IMPL(__imp__sub_8311EFD0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,-17344
	ctx.r10.s64 = ctx.r11.s64 + -17344;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311EFE4"))) PPC_WEAK_FUNC(sub_8311EFE4);
PPC_FUNC_IMPL(__imp__sub_8311EFE4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311EFE8"))) PPC_WEAK_FUNC(sub_8311EFE8);
PPC_FUNC_IMPL(__imp__sub_8311EFE8) {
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
	// addi r8,r9,-17360
	ctx.r8.s64 = ctx.r9.s64 + -17360;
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

__attribute__((alias("__imp__sub_8311F00C"))) PPC_WEAK_FUNC(sub_8311F00C);
PPC_FUNC_IMPL(__imp__sub_8311F00C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F010"))) PPC_WEAK_FUNC(sub_8311F010);
PPC_FUNC_IMPL(__imp__sub_8311F010) {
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
	// addi r8,r9,-17216
	ctx.r8.s64 = ctx.r9.s64 + -17216;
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

__attribute__((alias("__imp__sub_8311F034"))) PPC_WEAK_FUNC(sub_8311F034);
PPC_FUNC_IMPL(__imp__sub_8311F034) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F038"))) PPC_WEAK_FUNC(sub_8311F038);
PPC_FUNC_IMPL(__imp__sub_8311F038) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,-17120
	ctx.r8.s64 = ctx.r10.s64 + -17120;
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

__attribute__((alias("__imp__sub_8311F058"))) PPC_WEAK_FUNC(sub_8311F058);
PPC_FUNC_IMPL(__imp__sub_8311F058) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,-17184
	ctx.r8.s64 = ctx.r10.s64 + -17184;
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

__attribute__((alias("__imp__sub_8311F078"))) PPC_WEAK_FUNC(sub_8311F078);
PPC_FUNC_IMPL(__imp__sub_8311F078) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,-17328
	ctx.r8.s64 = ctx.r10.s64 + -17328;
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

__attribute__((alias("__imp__sub_8311F098"))) PPC_WEAK_FUNC(sub_8311F098);
PPC_FUNC_IMPL(__imp__sub_8311F098) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,-17312
	ctx.r8.s64 = ctx.r10.s64 + -17312;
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

__attribute__((alias("__imp__sub_8311F0B8"))) PPC_WEAK_FUNC(sub_8311F0B8);
PPC_FUNC_IMPL(__imp__sub_8311F0B8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r30,-24(r1)
	PPC_STORE_U64(ctx.r1.u32 + -24, ctx.r30.u64);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r30,-31963
	ctx.r30.s64 = -2094727168;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r30,-32592
	ctx.r31.s64 = ctx.r30.s64 + -32592;
	// addi r4,r11,-25768
	ctx.r4.s64 = ctx.r11.s64 + -25768;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r31,12
	ctx.r3.s64 = ctx.r31.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x8311F0E8;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r10,-31964
	ctx.r10.s64 = -2094792704;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r10,r10,29632
	ctx.r10.s64 = ctx.r10.s64 + 29632;
	// stw r11,-32592(r30)
	PPC_STORE_U32(ctx.r30.u32 + -32592, ctx.r11.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r10,44(r31)
	PPC_STORE_U32(ctx.r31.u32 + 44, ctx.r10.u32);
	// addi r3,r9,17336
	ctx.r3.s64 = ctx.r9.s64 + 17336;
	// bl 0x82ae4088
	ctx.lr = 0x8311F10C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r30,-24(r1)
	ctx.r30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311F124"))) PPC_WEAK_FUNC(sub_8311F124);
PPC_FUNC_IMPL(__imp__sub_8311F124) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F128"))) PPC_WEAK_FUNC(sub_8311F128);
PPC_FUNC_IMPL(__imp__sub_8311F128) {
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
	// addi r5,r11,-13440
	ctx.r5.s64 = ctx.r11.s64 + -13440;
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

__attribute__((alias("__imp__sub_8311F170"))) PPC_WEAK_FUNC(sub_8311F170);
PPC_FUNC_IMPL(__imp__sub_8311F170) {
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
	// addi r5,r11,-14384
	ctx.r5.s64 = ctx.r11.s64 + -14384;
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

__attribute__((alias("__imp__sub_8311F1B8"))) PPC_WEAK_FUNC(sub_8311F1B8);
PPC_FUNC_IMPL(__imp__sub_8311F1B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,-13216
	ctx.r8.s64 = ctx.r10.s64 + -13216;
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

__attribute__((alias("__imp__sub_8311F1D8"))) PPC_WEAK_FUNC(sub_8311F1D8);
PPC_FUNC_IMPL(__imp__sub_8311F1D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-14336
	ctx.r8.s64 = ctx.r10.s64 + -14336;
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

__attribute__((alias("__imp__sub_8311F1F8"))) PPC_WEAK_FUNC(sub_8311F1F8);
PPC_FUNC_IMPL(__imp__sub_8311F1F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,-15488
	ctx.r8.s64 = ctx.r10.s64 + -15488;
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

__attribute__((alias("__imp__sub_8311F218"))) PPC_WEAK_FUNC(sub_8311F218);
PPC_FUNC_IMPL(__imp__sub_8311F218) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,-13968
	ctx.r8.s64 = ctx.r10.s64 + -13968;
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

__attribute__((alias("__imp__sub_8311F238"))) PPC_WEAK_FUNC(sub_8311F238);
PPC_FUNC_IMPL(__imp__sub_8311F238) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,-15088
	ctx.r8.s64 = ctx.r10.s64 + -15088;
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

__attribute__((alias("__imp__sub_8311F258"))) PPC_WEAK_FUNC(sub_8311F258);
PPC_FUNC_IMPL(__imp__sub_8311F258) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-15376
	ctx.r8.s64 = ctx.r10.s64 + -15376;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311F274"))) PPC_WEAK_FUNC(sub_8311F274);
PPC_FUNC_IMPL(__imp__sub_8311F274) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F278"))) PPC_WEAK_FUNC(sub_8311F278);
PPC_FUNC_IMPL(__imp__sub_8311F278) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-14160
	ctx.r8.s64 = ctx.r10.s64 + -14160;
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

__attribute__((alias("__imp__sub_8311F298"))) PPC_WEAK_FUNC(sub_8311F298);
PPC_FUNC_IMPL(__imp__sub_8311F298) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-16352
	ctx.r8.s64 = ctx.r10.s64 + -16352;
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

__attribute__((alias("__imp__sub_8311F2B8"))) PPC_WEAK_FUNC(sub_8311F2B8);
PPC_FUNC_IMPL(__imp__sub_8311F2B8) {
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
	// addi r8,r9,-13120
	ctx.r8.s64 = ctx.r9.s64 + -13120;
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

__attribute__((alias("__imp__sub_8311F2DC"))) PPC_WEAK_FUNC(sub_8311F2DC);
PPC_FUNC_IMPL(__imp__sub_8311F2DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F2E0"))) PPC_WEAK_FUNC(sub_8311F2E0);
PPC_FUNC_IMPL(__imp__sub_8311F2E0) {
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
	// addi r8,r9,-15504
	ctx.r8.s64 = ctx.r9.s64 + -15504;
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

__attribute__((alias("__imp__sub_8311F304"))) PPC_WEAK_FUNC(sub_8311F304);
PPC_FUNC_IMPL(__imp__sub_8311F304) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F308"))) PPC_WEAK_FUNC(sub_8311F308);
PPC_FUNC_IMPL(__imp__sub_8311F308) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,-15360
	ctx.r10.s64 = ctx.r11.s64 + -15360;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311F31C"))) PPC_WEAK_FUNC(sub_8311F31C);
PPC_FUNC_IMPL(__imp__sub_8311F31C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F320"))) PPC_WEAK_FUNC(sub_8311F320);
PPC_FUNC_IMPL(__imp__sub_8311F320) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,-16320
	ctx.r10.s64 = ctx.r11.s64 + -16320;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311F334"))) PPC_WEAK_FUNC(sub_8311F334);
PPC_FUNC_IMPL(__imp__sub_8311F334) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F338"))) PPC_WEAK_FUNC(sub_8311F338);
PPC_FUNC_IMPL(__imp__sub_8311F338) {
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
	// addi r8,r9,-16336
	ctx.r8.s64 = ctx.r9.s64 + -16336;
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

__attribute__((alias("__imp__sub_8311F35C"))) PPC_WEAK_FUNC(sub_8311F35C);
PPC_FUNC_IMPL(__imp__sub_8311F35C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F360"))) PPC_WEAK_FUNC(sub_8311F360);
PPC_FUNC_IMPL(__imp__sub_8311F360) {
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
	// addi r8,r9,-14560
	ctx.r8.s64 = ctx.r9.s64 + -14560;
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

__attribute__((alias("__imp__sub_8311F384"))) PPC_WEAK_FUNC(sub_8311F384);
PPC_FUNC_IMPL(__imp__sub_8311F384) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F388"))) PPC_WEAK_FUNC(sub_8311F388);
PPC_FUNC_IMPL(__imp__sub_8311F388) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,-13792
	ctx.r8.s64 = ctx.r10.s64 + -13792;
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

__attribute__((alias("__imp__sub_8311F3A8"))) PPC_WEAK_FUNC(sub_8311F3A8);
PPC_FUNC_IMPL(__imp__sub_8311F3A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,-14352
	ctx.r8.s64 = ctx.r10.s64 + -14352;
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

__attribute__((alias("__imp__sub_8311F3C8"))) PPC_WEAK_FUNC(sub_8311F3C8);
PPC_FUNC_IMPL(__imp__sub_8311F3C8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,-16224
	ctx.r8.s64 = ctx.r10.s64 + -16224;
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

__attribute__((alias("__imp__sub_8311F3E8"))) PPC_WEAK_FUNC(sub_8311F3E8);
PPC_FUNC_IMPL(__imp__sub_8311F3E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,-16032
	ctx.r8.s64 = ctx.r10.s64 + -16032;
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

__attribute__((alias("__imp__sub_8311F408"))) PPC_WEAK_FUNC(sub_8311F408);
PPC_FUNC_IMPL(__imp__sub_8311F408) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32217
	ctx.r10.s64 = -2111373312;
	// addi r4,r9,20852
	ctx.r4.s64 = ctx.r9.s64 + 20852;
	// addi r3,r8,-15912
	ctx.r3.s64 = ctx.r8.s64 + -15912;
	// addi r6,r11,12400
	ctx.r6.s64 = ctx.r11.s64 + 12400;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,8656
	ctx.r5.s64 = ctx.r10.s64 + 8656;
	// bl 0x82d336b8
	ctx.lr = 0x8311F444;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17360
	ctx.r3.s64 = ctx.r7.s64 + 17360;
	// bl 0x82ae4088
	ctx.lr = 0x8311F450;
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

__attribute__((alias("__imp__sub_8311F460"))) PPC_WEAK_FUNC(sub_8311F460);
PPC_FUNC_IMPL(__imp__sub_8311F460) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,20872
	ctx.r4.s64 = ctx.r9.s64 + 20872;
	// addi r3,r8,-16016
	ctx.r3.s64 = ctx.r8.s64 + -16016;
	// addi r6,r11,21232
	ctx.r6.s64 = ctx.r11.s64 + 21232;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,29152
	ctx.r5.s64 = ctx.r10.s64 + 29152;
	// bl 0x82d336b8
	ctx.lr = 0x8311F49C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17376
	ctx.r3.s64 = ctx.r7.s64 + 17376;
	// bl 0x82ae4088
	ctx.lr = 0x8311F4A8;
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

__attribute__((alias("__imp__sub_8311F4B8"))) PPC_WEAK_FUNC(sub_8311F4B8);
PPC_FUNC_IMPL(__imp__sub_8311F4B8) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,20884
	ctx.r4.s64 = ctx.r9.s64 + 20884;
	// addi r3,r8,-14912
	ctx.r3.s64 = ctx.r8.s64 + -14912;
	// addi r6,r11,12400
	ctx.r6.s64 = ctx.r11.s64 + 12400;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,29336
	ctx.r5.s64 = ctx.r10.s64 + 29336;
	// bl 0x82d336b8
	ctx.lr = 0x8311F4F4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17392
	ctx.r3.s64 = ctx.r7.s64 + 17392;
	// bl 0x82ae4088
	ctx.lr = 0x8311F500;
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

__attribute__((alias("__imp__sub_8311F510"))) PPC_WEAK_FUNC(sub_8311F510);
PPC_FUNC_IMPL(__imp__sub_8311F510) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,20900
	ctx.r4.s64 = ctx.r9.s64 + 20900;
	// addi r3,r8,-15072
	ctx.r3.s64 = ctx.r8.s64 + -15072;
	// addi r6,r11,12400
	ctx.r6.s64 = ctx.r11.s64 + 12400;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,10760
	ctx.r5.s64 = ctx.r10.s64 + 10760;
	// bl 0x82d336b8
	ctx.lr = 0x8311F54C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17408
	ctx.r3.s64 = ctx.r7.s64 + 17408;
	// bl 0x82ae4088
	ctx.lr = 0x8311F558;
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

__attribute__((alias("__imp__sub_8311F568"))) PPC_WEAK_FUNC(sub_8311F568);
PPC_FUNC_IMPL(__imp__sub_8311F568) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,20920
	ctx.r4.s64 = ctx.r9.s64 + 20920;
	// addi r3,r8,-13600
	ctx.r3.s64 = ctx.r8.s64 + -13600;
	// addi r6,r11,12400
	ctx.r6.s64 = ctx.r11.s64 + 12400;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,30792
	ctx.r5.s64 = ctx.r10.s64 + 30792;
	// bl 0x82d336b8
	ctx.lr = 0x8311F5A4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17424
	ctx.r3.s64 = ctx.r7.s64 + 17424;
	// bl 0x82ae4088
	ctx.lr = 0x8311F5B0;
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

__attribute__((alias("__imp__sub_8311F5C0"))) PPC_WEAK_FUNC(sub_8311F5C0);
PPC_FUNC_IMPL(__imp__sub_8311F5C0) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,20936
	ctx.r4.s64 = ctx.r9.s64 + 20936;
	// addi r3,r8,-16440
	ctx.r3.s64 = ctx.r8.s64 + -16440;
	// addi r6,r11,30112
	ctx.r6.s64 = ctx.r11.s64 + 30112;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,21800
	ctx.r5.s64 = ctx.r10.s64 + 21800;
	// bl 0x82d336b8
	ctx.lr = 0x8311F5FC;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17440
	ctx.r3.s64 = ctx.r7.s64 + 17440;
	// bl 0x82ae4088
	ctx.lr = 0x8311F608;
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

__attribute__((alias("__imp__sub_8311F618"))) PPC_WEAK_FUNC(sub_8311F618);
PPC_FUNC_IMPL(__imp__sub_8311F618) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,14592
	ctx.r9.s64 = ctx.r11.s64 + 14592;
	// addi r8,r10,-15936
	ctx.r8.s64 = ctx.r10.s64 + -15936;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8311F634"))) PPC_WEAK_FUNC(sub_8311F634);
PPC_FUNC_IMPL(__imp__sub_8311F634) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F638"))) PPC_WEAK_FUNC(sub_8311F638);
PPC_FUNC_IMPL(__imp__sub_8311F638) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,20952
	ctx.r4.s64 = ctx.r9.s64 + 20952;
	// addi r3,r8,-13688
	ctx.r3.s64 = ctx.r8.s64 + -13688;
	// addi r6,r11,12240
	ctx.r6.s64 = ctx.r11.s64 + 12240;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,27584
	ctx.r5.s64 = ctx.r10.s64 + 27584;
	// bl 0x82d336b8
	ctx.lr = 0x8311F674;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17456
	ctx.r3.s64 = ctx.r7.s64 + 17456;
	// bl 0x82ae4088
	ctx.lr = 0x8311F680;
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

__attribute__((alias("__imp__sub_8311F690"))) PPC_WEAK_FUNC(sub_8311F690);
PPC_FUNC_IMPL(__imp__sub_8311F690) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,20976
	ctx.r31.s64 = ctx.r11.s64 + 20976;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311F6B0;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-13016
	ctx.r9.s64 = ctx.r10.s64 + -13016;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311F6C8;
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

__attribute__((alias("__imp__sub_8311F6E4"))) PPC_WEAK_FUNC(sub_8311F6E4);
PPC_FUNC_IMPL(__imp__sub_8311F6E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F6E8"))) PPC_WEAK_FUNC(sub_8311F6E8);
PPC_FUNC_IMPL(__imp__sub_8311F6E8) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,20992
	ctx.r31.s64 = ctx.r11.s64 + 20992;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311F708;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-12848
	ctx.r9.s64 = ctx.r10.s64 + -12848;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311F720;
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

__attribute__((alias("__imp__sub_8311F73C"))) PPC_WEAK_FUNC(sub_8311F73C);
PPC_FUNC_IMPL(__imp__sub_8311F73C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F740"))) PPC_WEAK_FUNC(sub_8311F740);
PPC_FUNC_IMPL(__imp__sub_8311F740) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21016
	ctx.r31.s64 = ctx.r11.s64 + 21016;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311F760;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-12680
	ctx.r9.s64 = ctx.r10.s64 + -12680;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311F778;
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

__attribute__((alias("__imp__sub_8311F794"))) PPC_WEAK_FUNC(sub_8311F794);
PPC_FUNC_IMPL(__imp__sub_8311F794) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F798"))) PPC_WEAK_FUNC(sub_8311F798);
PPC_FUNC_IMPL(__imp__sub_8311F798) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21028
	ctx.r31.s64 = ctx.r11.s64 + 21028;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311F7B8;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-12496
	ctx.r9.s64 = ctx.r10.s64 + -12496;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311F7D0;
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

__attribute__((alias("__imp__sub_8311F7EC"))) PPC_WEAK_FUNC(sub_8311F7EC);
PPC_FUNC_IMPL(__imp__sub_8311F7EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F7F0"))) PPC_WEAK_FUNC(sub_8311F7F0);
PPC_FUNC_IMPL(__imp__sub_8311F7F0) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21036
	ctx.r31.s64 = ctx.r11.s64 + 21036;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311F810;
	sub_822CA960(ctx, base);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-13680
	ctx.r9.s64 = ctx.r10.s64 + -13680;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311F828;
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

__attribute__((alias("__imp__sub_8311F844"))) PPC_WEAK_FUNC(sub_8311F844);
PPC_FUNC_IMPL(__imp__sub_8311F844) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F848"))) PPC_WEAK_FUNC(sub_8311F848);
PPC_FUNC_IMPL(__imp__sub_8311F848) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21056
	ctx.r31.s64 = ctx.r11.s64 + 21056;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311F868;
	sub_822CA960(ctx, base);
	// lis r10,-32213
	ctx.r10.s64 = -2111111168;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,7656
	ctx.r9.s64 = ctx.r10.s64 + 7656;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311F880;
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

__attribute__((alias("__imp__sub_8311F89C"))) PPC_WEAK_FUNC(sub_8311F89C);
PPC_FUNC_IMPL(__imp__sub_8311F89C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F8A0"))) PPC_WEAK_FUNC(sub_8311F8A0);
PPC_FUNC_IMPL(__imp__sub_8311F8A0) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21080
	ctx.r31.s64 = ctx.r11.s64 + 21080;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311F8C0;
	sub_822CA960(ctx, base);
	// lis r10,-32213
	ctx.r10.s64 = -2111111168;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,7840
	ctx.r9.s64 = ctx.r10.s64 + 7840;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311F8D8;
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

__attribute__((alias("__imp__sub_8311F8F4"))) PPC_WEAK_FUNC(sub_8311F8F4);
PPC_FUNC_IMPL(__imp__sub_8311F8F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F8F8"))) PPC_WEAK_FUNC(sub_8311F8F8);
PPC_FUNC_IMPL(__imp__sub_8311F8F8) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21100
	ctx.r31.s64 = ctx.r11.s64 + 21100;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311F918;
	sub_822CA960(ctx, base);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,26408
	ctx.r9.s64 = ctx.r10.s64 + 26408;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311F930;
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

__attribute__((alias("__imp__sub_8311F94C"))) PPC_WEAK_FUNC(sub_8311F94C);
PPC_FUNC_IMPL(__imp__sub_8311F94C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F950"))) PPC_WEAK_FUNC(sub_8311F950);
PPC_FUNC_IMPL(__imp__sub_8311F950) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21120
	ctx.r31.s64 = ctx.r11.s64 + 21120;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311F970;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-11960
	ctx.r9.s64 = ctx.r10.s64 + -11960;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311F988;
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

__attribute__((alias("__imp__sub_8311F9A4"))) PPC_WEAK_FUNC(sub_8311F9A4);
PPC_FUNC_IMPL(__imp__sub_8311F9A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311F9A8"))) PPC_WEAK_FUNC(sub_8311F9A8);
PPC_FUNC_IMPL(__imp__sub_8311F9A8) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21144
	ctx.r31.s64 = ctx.r11.s64 + 21144;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311F9C8;
	sub_822CA960(ctx, base);
	// lis r10,-32213
	ctx.r10.s64 = -2111111168;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,8200
	ctx.r9.s64 = ctx.r10.s64 + 8200;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311F9E0;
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

__attribute__((alias("__imp__sub_8311F9FC"))) PPC_WEAK_FUNC(sub_8311F9FC);
PPC_FUNC_IMPL(__imp__sub_8311F9FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FA00"))) PPC_WEAK_FUNC(sub_8311FA00);
PPC_FUNC_IMPL(__imp__sub_8311FA00) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21172
	ctx.r31.s64 = ctx.r11.s64 + 21172;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FA20;
	sub_822CA960(ctx, base);
	// lis r10,-32213
	ctx.r10.s64 = -2111111168;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,8376
	ctx.r9.s64 = ctx.r10.s64 + 8376;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FA38;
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

__attribute__((alias("__imp__sub_8311FA54"))) PPC_WEAK_FUNC(sub_8311FA54);
PPC_FUNC_IMPL(__imp__sub_8311FA54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FA58"))) PPC_WEAK_FUNC(sub_8311FA58);
PPC_FUNC_IMPL(__imp__sub_8311FA58) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21204
	ctx.r31.s64 = ctx.r11.s64 + 21204;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FA78;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-11784
	ctx.r9.s64 = ctx.r10.s64 + -11784;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FA90;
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

__attribute__((alias("__imp__sub_8311FAAC"))) PPC_WEAK_FUNC(sub_8311FAAC);
PPC_FUNC_IMPL(__imp__sub_8311FAAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FAB0"))) PPC_WEAK_FUNC(sub_8311FAB0);
PPC_FUNC_IMPL(__imp__sub_8311FAB0) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21244
	ctx.r31.s64 = ctx.r11.s64 + 21244;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FAD0;
	sub_822CA960(ctx, base);
	// lis r10,-32213
	ctx.r10.s64 = -2111111168;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,8016
	ctx.r9.s64 = ctx.r10.s64 + 8016;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FAE8;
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

__attribute__((alias("__imp__sub_8311FB04"))) PPC_WEAK_FUNC(sub_8311FB04);
PPC_FUNC_IMPL(__imp__sub_8311FB04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FB08"))) PPC_WEAK_FUNC(sub_8311FB08);
PPC_FUNC_IMPL(__imp__sub_8311FB08) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21276
	ctx.r31.s64 = ctx.r11.s64 + 21276;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FB28;
	sub_822CA960(ctx, base);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-13504
	ctx.r9.s64 = ctx.r10.s64 + -13504;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FB40;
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

__attribute__((alias("__imp__sub_8311FB5C"))) PPC_WEAK_FUNC(sub_8311FB5C);
PPC_FUNC_IMPL(__imp__sub_8311FB5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FB60"))) PPC_WEAK_FUNC(sub_8311FB60);
PPC_FUNC_IMPL(__imp__sub_8311FB60) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21300
	ctx.r31.s64 = ctx.r11.s64 + 21300;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FB80;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-12328
	ctx.r9.s64 = ctx.r10.s64 + -12328;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FB98;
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

__attribute__((alias("__imp__sub_8311FBB4"))) PPC_WEAK_FUNC(sub_8311FBB4);
PPC_FUNC_IMPL(__imp__sub_8311FBB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FBB8"))) PPC_WEAK_FUNC(sub_8311FBB8);
PPC_FUNC_IMPL(__imp__sub_8311FBB8) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21324
	ctx.r31.s64 = ctx.r11.s64 + 21324;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FBD8;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-12152
	ctx.r9.s64 = ctx.r10.s64 + -12152;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FBF0;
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

__attribute__((alias("__imp__sub_8311FC0C"))) PPC_WEAK_FUNC(sub_8311FC0C);
PPC_FUNC_IMPL(__imp__sub_8311FC0C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FC10"))) PPC_WEAK_FUNC(sub_8311FC10);
PPC_FUNC_IMPL(__imp__sub_8311FC10) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21356
	ctx.r31.s64 = ctx.r11.s64 + 21356;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FC30;
	sub_822CA960(ctx, base);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,23200
	ctx.r9.s64 = ctx.r10.s64 + 23200;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FC48;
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

__attribute__((alias("__imp__sub_8311FC64"))) PPC_WEAK_FUNC(sub_8311FC64);
PPC_FUNC_IMPL(__imp__sub_8311FC64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FC68"))) PPC_WEAK_FUNC(sub_8311FC68);
PPC_FUNC_IMPL(__imp__sub_8311FC68) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21368
	ctx.r31.s64 = ctx.r11.s64 + 21368;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FC88;
	sub_822CA960(ctx, base);
	// lis r10,-32211
	ctx.r10.s64 = -2110980096;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-27000
	ctx.r9.s64 = ctx.r10.s64 + -27000;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FCA0;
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

__attribute__((alias("__imp__sub_8311FCBC"))) PPC_WEAK_FUNC(sub_8311FCBC);
PPC_FUNC_IMPL(__imp__sub_8311FCBC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FCC0"))) PPC_WEAK_FUNC(sub_8311FCC0);
PPC_FUNC_IMPL(__imp__sub_8311FCC0) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21388
	ctx.r31.s64 = ctx.r11.s64 + 21388;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FCE0;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-11608
	ctx.r9.s64 = ctx.r10.s64 + -11608;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FCF8;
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

__attribute__((alias("__imp__sub_8311FD14"))) PPC_WEAK_FUNC(sub_8311FD14);
PPC_FUNC_IMPL(__imp__sub_8311FD14) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FD18"))) PPC_WEAK_FUNC(sub_8311FD18);
PPC_FUNC_IMPL(__imp__sub_8311FD18) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21400
	ctx.r31.s64 = ctx.r11.s64 + 21400;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FD38;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-14072
	ctx.r9.s64 = ctx.r10.s64 + -14072;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FD50;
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

__attribute__((alias("__imp__sub_8311FD6C"))) PPC_WEAK_FUNC(sub_8311FD6C);
PPC_FUNC_IMPL(__imp__sub_8311FD6C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FD70"))) PPC_WEAK_FUNC(sub_8311FD70);
PPC_FUNC_IMPL(__imp__sub_8311FD70) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21416
	ctx.r31.s64 = ctx.r11.s64 + 21416;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FD90;
	sub_822CA960(ctx, base);
	// lis r10,-32213
	ctx.r10.s64 = -2111111168;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-9432
	ctx.r9.s64 = ctx.r10.s64 + -9432;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FDA8;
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

__attribute__((alias("__imp__sub_8311FDC4"))) PPC_WEAK_FUNC(sub_8311FDC4);
PPC_FUNC_IMPL(__imp__sub_8311FDC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FDC8"))) PPC_WEAK_FUNC(sub_8311FDC8);
PPC_FUNC_IMPL(__imp__sub_8311FDC8) {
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
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// addi r3,r11,-14656
	ctx.r3.s64 = ctx.r11.s64 + -14656;
	// bl 0x82bbd060
	ctx.lr = 0x8311FDE0;
	sub_82BBD060(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,17472
	ctx.r3.s64 = ctx.r10.s64 + 17472;
	// bl 0x82ae4088
	ctx.lr = 0x8311FDEC;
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

__attribute__((alias("__imp__sub_8311FDFC"))) PPC_WEAK_FUNC(sub_8311FDFC);
PPC_FUNC_IMPL(__imp__sub_8311FDFC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FE00"))) PPC_WEAK_FUNC(sub_8311FE00);
PPC_FUNC_IMPL(__imp__sub_8311FE00) {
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
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// addi r3,r11,-16452
	ctx.r3.s64 = ctx.r11.s64 + -16452;
	// bl 0x82bbd060
	ctx.lr = 0x8311FE18;
	sub_82BBD060(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,17488
	ctx.r3.s64 = ctx.r10.s64 + 17488;
	// bl 0x82ae4088
	ctx.lr = 0x8311FE24;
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

__attribute__((alias("__imp__sub_8311FE34"))) PPC_WEAK_FUNC(sub_8311FE34);
PPC_FUNC_IMPL(__imp__sub_8311FE34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FE38"))) PPC_WEAK_FUNC(sub_8311FE38);
PPC_FUNC_IMPL(__imp__sub_8311FE38) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21436
	ctx.r31.s64 = ctx.r11.s64 + 21436;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FE58;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-13192
	ctx.r9.s64 = ctx.r10.s64 + -13192;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FE70;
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

__attribute__((alias("__imp__sub_8311FE8C"))) PPC_WEAK_FUNC(sub_8311FE8C);
PPC_FUNC_IMPL(__imp__sub_8311FE8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FE90"))) PPC_WEAK_FUNC(sub_8311FE90);
PPC_FUNC_IMPL(__imp__sub_8311FE90) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21456
	ctx.r31.s64 = ctx.r11.s64 + 21456;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FEB0;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-13896
	ctx.r9.s64 = ctx.r10.s64 + -13896;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FEC8;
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

__attribute__((alias("__imp__sub_8311FEE4"))) PPC_WEAK_FUNC(sub_8311FEE4);
PPC_FUNC_IMPL(__imp__sub_8311FEE4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FEE8"))) PPC_WEAK_FUNC(sub_8311FEE8);
PPC_FUNC_IMPL(__imp__sub_8311FEE8) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21472
	ctx.r31.s64 = ctx.r11.s64 + 21472;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FF08;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-13720
	ctx.r9.s64 = ctx.r10.s64 + -13720;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FF20;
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

__attribute__((alias("__imp__sub_8311FF3C"))) PPC_WEAK_FUNC(sub_8311FF3C);
PPC_FUNC_IMPL(__imp__sub_8311FF3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FF40"))) PPC_WEAK_FUNC(sub_8311FF40);
PPC_FUNC_IMPL(__imp__sub_8311FF40) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21492
	ctx.r31.s64 = ctx.r11.s64 + 21492;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FF60;
	sub_822CA960(ctx, base);
	// lis r10,-32212
	ctx.r10.s64 = -2111045632;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,7144
	ctx.r9.s64 = ctx.r10.s64 + 7144;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FF78;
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

__attribute__((alias("__imp__sub_8311FF94"))) PPC_WEAK_FUNC(sub_8311FF94);
PPC_FUNC_IMPL(__imp__sub_8311FF94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FF98"))) PPC_WEAK_FUNC(sub_8311FF98);
PPC_FUNC_IMPL(__imp__sub_8311FF98) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21512
	ctx.r31.s64 = ctx.r11.s64 + 21512;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x8311FFB8;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-13544
	ctx.r9.s64 = ctx.r10.s64 + -13544;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8311FFD0;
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

__attribute__((alias("__imp__sub_8311FFEC"))) PPC_WEAK_FUNC(sub_8311FFEC);
PPC_FUNC_IMPL(__imp__sub_8311FFEC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8311FFF0"))) PPC_WEAK_FUNC(sub_8311FFF0);
PPC_FUNC_IMPL(__imp__sub_8311FFF0) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21528
	ctx.r31.s64 = ctx.r11.s64 + 21528;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83120010;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-13376
	ctx.r9.s64 = ctx.r10.s64 + -13376;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83120028;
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

__attribute__((alias("__imp__sub_83120044"))) PPC_WEAK_FUNC(sub_83120044);
PPC_FUNC_IMPL(__imp__sub_83120044) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120048"))) PPC_WEAK_FUNC(sub_83120048);
PPC_FUNC_IMPL(__imp__sub_83120048) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21556
	ctx.r31.s64 = ctx.r11.s64 + 21556;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83120068;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-11432
	ctx.r9.s64 = ctx.r10.s64 + -11432;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83120080;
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

__attribute__((alias("__imp__sub_8312009C"))) PPC_WEAK_FUNC(sub_8312009C);
PPC_FUNC_IMPL(__imp__sub_8312009C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831200A0"))) PPC_WEAK_FUNC(sub_831200A0);
PPC_FUNC_IMPL(__imp__sub_831200A0) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21576
	ctx.r31.s64 = ctx.r11.s64 + 21576;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x831200C0;
	sub_822CA960(ctx, base);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-13296
	ctx.r9.s64 = ctx.r10.s64 + -13296;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831200D8;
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

__attribute__((alias("__imp__sub_831200F4"))) PPC_WEAK_FUNC(sub_831200F4);
PPC_FUNC_IMPL(__imp__sub_831200F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831200F8"))) PPC_WEAK_FUNC(sub_831200F8);
PPC_FUNC_IMPL(__imp__sub_831200F8) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21608
	ctx.r31.s64 = ctx.r11.s64 + 21608;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83120118;
	sub_822CA960(ctx, base);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-13096
	ctx.r9.s64 = ctx.r10.s64 + -13096;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83120130;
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

__attribute__((alias("__imp__sub_8312014C"))) PPC_WEAK_FUNC(sub_8312014C);
PPC_FUNC_IMPL(__imp__sub_8312014C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120150"))) PPC_WEAK_FUNC(sub_83120150);
PPC_FUNC_IMPL(__imp__sub_83120150) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21652
	ctx.r31.s64 = ctx.r11.s64 + 21652;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83120170;
	sub_822CA960(ctx, base);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-12920
	ctx.r9.s64 = ctx.r10.s64 + -12920;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83120188;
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

__attribute__((alias("__imp__sub_831201A4"))) PPC_WEAK_FUNC(sub_831201A4);
PPC_FUNC_IMPL(__imp__sub_831201A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831201A8"))) PPC_WEAK_FUNC(sub_831201A8);
PPC_FUNC_IMPL(__imp__sub_831201A8) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21692
	ctx.r31.s64 = ctx.r11.s64 + 21692;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x831201C8;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-11248
	ctx.r9.s64 = ctx.r10.s64 + -11248;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831201E0;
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

__attribute__((alias("__imp__sub_831201FC"))) PPC_WEAK_FUNC(sub_831201FC);
PPC_FUNC_IMPL(__imp__sub_831201FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120200"))) PPC_WEAK_FUNC(sub_83120200);
PPC_FUNC_IMPL(__imp__sub_83120200) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21704
	ctx.r31.s64 = ctx.r11.s64 + 21704;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83120220;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-11080
	ctx.r9.s64 = ctx.r10.s64 + -11080;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83120238;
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

__attribute__((alias("__imp__sub_83120254"))) PPC_WEAK_FUNC(sub_83120254);
PPC_FUNC_IMPL(__imp__sub_83120254) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120258"))) PPC_WEAK_FUNC(sub_83120258);
PPC_FUNC_IMPL(__imp__sub_83120258) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21720
	ctx.r31.s64 = ctx.r11.s64 + 21720;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83120278;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-10912
	ctx.r9.s64 = ctx.r10.s64 + -10912;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83120290;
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

__attribute__((alias("__imp__sub_831202AC"))) PPC_WEAK_FUNC(sub_831202AC);
PPC_FUNC_IMPL(__imp__sub_831202AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831202B0"))) PPC_WEAK_FUNC(sub_831202B0);
PPC_FUNC_IMPL(__imp__sub_831202B0) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21736
	ctx.r31.s64 = ctx.r11.s64 + 21736;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x831202D0;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-10728
	ctx.r9.s64 = ctx.r10.s64 + -10728;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831202E8;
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

__attribute__((alias("__imp__sub_83120304"))) PPC_WEAK_FUNC(sub_83120304);
PPC_FUNC_IMPL(__imp__sub_83120304) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120308"))) PPC_WEAK_FUNC(sub_83120308);
PPC_FUNC_IMPL(__imp__sub_83120308) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21752
	ctx.r31.s64 = ctx.r11.s64 + 21752;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83120328;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-10544
	ctx.r9.s64 = ctx.r10.s64 + -10544;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83120340;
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

__attribute__((alias("__imp__sub_8312035C"))) PPC_WEAK_FUNC(sub_8312035C);
PPC_FUNC_IMPL(__imp__sub_8312035C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120360"))) PPC_WEAK_FUNC(sub_83120360);
PPC_FUNC_IMPL(__imp__sub_83120360) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21784
	ctx.r31.s64 = ctx.r11.s64 + 21784;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83120380;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-10376
	ctx.r9.s64 = ctx.r10.s64 + -10376;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83120398;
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

__attribute__((alias("__imp__sub_831203B4"))) PPC_WEAK_FUNC(sub_831203B4);
PPC_FUNC_IMPL(__imp__sub_831203B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831203B8"))) PPC_WEAK_FUNC(sub_831203B8);
PPC_FUNC_IMPL(__imp__sub_831203B8) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21808
	ctx.r31.s64 = ctx.r11.s64 + 21808;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x831203D8;
	sub_822CA960(ctx, base);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-12712
	ctx.r9.s64 = ctx.r10.s64 + -12712;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831203F0;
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

__attribute__((alias("__imp__sub_8312040C"))) PPC_WEAK_FUNC(sub_8312040C);
PPC_FUNC_IMPL(__imp__sub_8312040C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120410"))) PPC_WEAK_FUNC(sub_83120410);
PPC_FUNC_IMPL(__imp__sub_83120410) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21820
	ctx.r31.s64 = ctx.r11.s64 + 21820;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83120430;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-10208
	ctx.r9.s64 = ctx.r10.s64 + -10208;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83120448;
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

__attribute__((alias("__imp__sub_83120464"))) PPC_WEAK_FUNC(sub_83120464);
PPC_FUNC_IMPL(__imp__sub_83120464) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120468"))) PPC_WEAK_FUNC(sub_83120468);
PPC_FUNC_IMPL(__imp__sub_83120468) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21836
	ctx.r31.s64 = ctx.r11.s64 + 21836;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x83120488;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-10040
	ctx.r9.s64 = ctx.r10.s64 + -10040;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831204A0;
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

__attribute__((alias("__imp__sub_831204BC"))) PPC_WEAK_FUNC(sub_831204BC);
PPC_FUNC_IMPL(__imp__sub_831204BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831204C0"))) PPC_WEAK_FUNC(sub_831204C0);
PPC_FUNC_IMPL(__imp__sub_831204C0) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21856
	ctx.r31.s64 = ctx.r11.s64 + 21856;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x831204E0;
	sub_822CA960(ctx, base);
	// lis r10,-32215
	ctx.r10.s64 = -2111242240;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-14384
	ctx.r9.s64 = ctx.r10.s64 + -14384;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831204F8;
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

__attribute__((alias("__imp__sub_83120514"))) PPC_WEAK_FUNC(sub_83120514);
PPC_FUNC_IMPL(__imp__sub_83120514) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120518"))) PPC_WEAK_FUNC(sub_83120518);
PPC_FUNC_IMPL(__imp__sub_83120518) {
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
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// addi r3,r11,-13264
	ctx.r3.s64 = ctx.r11.s64 + -13264;
	// bl 0x82bbe9b8
	ctx.lr = 0x83120530;
	sub_82BBE9B8(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,17504
	ctx.r3.s64 = ctx.r10.s64 + 17504;
	// bl 0x82ae4088
	ctx.lr = 0x8312053C;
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

__attribute__((alias("__imp__sub_8312054C"))) PPC_WEAK_FUNC(sub_8312054C);
PPC_FUNC_IMPL(__imp__sub_8312054C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120550"))) PPC_WEAK_FUNC(sub_83120550);
PPC_FUNC_IMPL(__imp__sub_83120550) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21872
	ctx.r31.s64 = ctx.r11.s64 + 21872;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x83120570;
	sub_822CAC08(ctx, base);
	// lis r10,-32216
	ctx.r10.s64 = -2111307776;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-17464
	ctx.r9.s64 = ctx.r10.s64 + -17464;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x83120588;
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

__attribute__((alias("__imp__sub_831205A4"))) PPC_WEAK_FUNC(sub_831205A4);
PPC_FUNC_IMPL(__imp__sub_831205A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831205A8"))) PPC_WEAK_FUNC(sub_831205A8);
PPC_FUNC_IMPL(__imp__sub_831205A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,18296
	ctx.r3.s64 = ctx.r11.s64 + 18296;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831205B4"))) PPC_WEAK_FUNC(sub_831205B4);
PPC_FUNC_IMPL(__imp__sub_831205B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831205B8"))) PPC_WEAK_FUNC(sub_831205B8);
PPC_FUNC_IMPL(__imp__sub_831205B8) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r11,21888
	ctx.r31.s64 = ctx.r11.s64 + 21888;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822ca960
	ctx.lr = 0x831205D8;
	sub_822CA960(ctx, base);
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,26232
	ctx.r9.s64 = ctx.r10.s64 + 26232;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x831205F0;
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

__attribute__((alias("__imp__sub_8312060C"))) PPC_WEAK_FUNC(sub_8312060C);
PPC_FUNC_IMPL(__imp__sub_8312060C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120610"))) PPC_WEAK_FUNC(sub_83120610);
PPC_FUNC_IMPL(__imp__sub_83120610) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x83120644
	if (ctx.cr6.eq) goto loc_83120644;
loc_83120624:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x83120644
	if (!ctx.cr6.lt) goto loc_83120644;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83120624
	if (!ctx.cr6.eq) goto loc_83120624;
loc_83120644:
	// lis r8,-31963
	ctx.r8.s64 = -2094727168;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// addi r7,r8,-29360
	ctx.r7.s64 = ctx.r8.s64 + -29360;
	// addi r9,r9,-20720
	ctx.r9.s64 = ctx.r9.s64 + -20720;
	// lis r6,-31977
	ctx.r6.s64 = -2095644672;
	// addi r3,r6,17520
	ctx.r3.s64 = ctx.r6.s64 + 17520;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,-29360(r8)
	PPC_STORE_U32(ctx.r8.u32 + -29360, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83120670"))) PPC_WEAK_FUNC(sub_83120670);
PPC_FUNC_IMPL(__imp__sub_83120670) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,21916
	ctx.r4.s64 = ctx.r9.s64 + 21916;
	// addi r3,r8,-14736
	ctx.r3.s64 = ctx.r8.s64 + -14736;
	// addi r6,r11,12240
	ctx.r6.s64 = ctx.r11.s64 + 12240;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,22024
	ctx.r5.s64 = ctx.r10.s64 + 22024;
	// bl 0x82d336b8
	ctx.lr = 0x831206AC;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17544
	ctx.r3.s64 = ctx.r7.s64 + 17544;
	// bl 0x82ae4088
	ctx.lr = 0x831206B8;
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

__attribute__((alias("__imp__sub_831206C8"))) PPC_WEAK_FUNC(sub_831206C8);
PPC_FUNC_IMPL(__imp__sub_831206C8) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,21928
	ctx.r4.s64 = ctx.r9.s64 + 21928;
	// addi r3,r8,-16536
	ctx.r3.s64 = ctx.r8.s64 + -16536;
	// addi r6,r11,-14736
	ctx.r6.s64 = ctx.r11.s64 + -14736;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,22376
	ctx.r5.s64 = ctx.r10.s64 + 22376;
	// bl 0x82d336b8
	ctx.lr = 0x83120704;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17560
	ctx.r3.s64 = ctx.r7.s64 + 17560;
	// bl 0x82ae4088
	ctx.lr = 0x83120710;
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

__attribute__((alias("__imp__sub_83120720"))) PPC_WEAK_FUNC(sub_83120720);
PPC_FUNC_IMPL(__imp__sub_83120720) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,21944
	ctx.r4.s64 = ctx.r9.s64 + 21944;
	// addi r3,r8,-15264
	ctx.r3.s64 = ctx.r8.s64 + -15264;
	// addi r6,r11,-14736
	ctx.r6.s64 = ctx.r11.s64 + -14736;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,22616
	ctx.r5.s64 = ctx.r10.s64 + 22616;
	// bl 0x82d336b8
	ctx.lr = 0x8312075C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17576
	ctx.r3.s64 = ctx.r7.s64 + 17576;
	// bl 0x82ae4088
	ctx.lr = 0x83120768;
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

__attribute__((alias("__imp__sub_83120778"))) PPC_WEAK_FUNC(sub_83120778);
PPC_FUNC_IMPL(__imp__sub_83120778) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,21960
	ctx.r4.s64 = ctx.r9.s64 + 21960;
	// addi r3,r8,-15752
	ctx.r3.s64 = ctx.r8.s64 + -15752;
	// addi r6,r11,-14736
	ctx.r6.s64 = ctx.r11.s64 + -14736;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,22800
	ctx.r5.s64 = ctx.r10.s64 + 22800;
	// bl 0x82d336b8
	ctx.lr = 0x831207B4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17592
	ctx.r3.s64 = ctx.r7.s64 + 17592;
	// bl 0x82ae4088
	ctx.lr = 0x831207C0;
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

__attribute__((alias("__imp__sub_831207D0"))) PPC_WEAK_FUNC(sub_831207D0);
PPC_FUNC_IMPL(__imp__sub_831207D0) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,21976
	ctx.r4.s64 = ctx.r9.s64 + 21976;
	// addi r3,r8,-14240
	ctx.r3.s64 = ctx.r8.s64 + -14240;
	// addi r6,r11,-14736
	ctx.r6.s64 = ctx.r11.s64 + -14736;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,22984
	ctx.r5.s64 = ctx.r10.s64 + 22984;
	// bl 0x82d336b8
	ctx.lr = 0x8312080C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17608
	ctx.r3.s64 = ctx.r7.s64 + 17608;
	// bl 0x82ae4088
	ctx.lr = 0x83120818;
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

__attribute__((alias("__imp__sub_83120828"))) PPC_WEAK_FUNC(sub_83120828);
PPC_FUNC_IMPL(__imp__sub_83120828) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,21992
	ctx.r4.s64 = ctx.r9.s64 + 21992;
	// addi r3,r8,-15672
	ctx.r3.s64 = ctx.r8.s64 + -15672;
	// addi r6,r11,-14736
	ctx.r6.s64 = ctx.r11.s64 + -14736;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,23168
	ctx.r5.s64 = ctx.r10.s64 + 23168;
	// bl 0x82d336b8
	ctx.lr = 0x83120864;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17624
	ctx.r3.s64 = ctx.r7.s64 + 17624;
	// bl 0x82ae4088
	ctx.lr = 0x83120870;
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

__attribute__((alias("__imp__sub_83120880"))) PPC_WEAK_FUNC(sub_83120880);
PPC_FUNC_IMPL(__imp__sub_83120880) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,22004
	ctx.r4.s64 = ctx.r9.s64 + 22004;
	// addi r3,r8,-14544
	ctx.r3.s64 = ctx.r8.s64 + -14544;
	// addi r6,r11,-14736
	ctx.r6.s64 = ctx.r11.s64 + -14736;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,23352
	ctx.r5.s64 = ctx.r10.s64 + 23352;
	// bl 0x82d336b8
	ctx.lr = 0x831208BC;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17640
	ctx.r3.s64 = ctx.r7.s64 + 17640;
	// bl 0x82ae4088
	ctx.lr = 0x831208C8;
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

__attribute__((alias("__imp__sub_831208D8"))) PPC_WEAK_FUNC(sub_831208D8);
PPC_FUNC_IMPL(__imp__sub_831208D8) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,22020
	ctx.r4.s64 = ctx.r9.s64 + 22020;
	// addi r3,r8,-15832
	ctx.r3.s64 = ctx.r8.s64 + -15832;
	// addi r6,r11,-14736
	ctx.r6.s64 = ctx.r11.s64 + -14736;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,23536
	ctx.r5.s64 = ctx.r10.s64 + 23536;
	// bl 0x82d336b8
	ctx.lr = 0x83120914;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17656
	ctx.r3.s64 = ctx.r7.s64 + 17656;
	// bl 0x82ae4088
	ctx.lr = 0x83120920;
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

__attribute__((alias("__imp__sub_83120930"))) PPC_WEAK_FUNC(sub_83120930);
PPC_FUNC_IMPL(__imp__sub_83120930) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,22036
	ctx.r4.s64 = ctx.r9.s64 + 22036;
	// addi r3,r8,-12520
	ctx.r3.s64 = ctx.r8.s64 + -12520;
	// addi r6,r11,-14736
	ctx.r6.s64 = ctx.r11.s64 + -14736;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,23720
	ctx.r5.s64 = ctx.r10.s64 + 23720;
	// bl 0x82d336b8
	ctx.lr = 0x8312096C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17672
	ctx.r3.s64 = ctx.r7.s64 + 17672;
	// bl 0x82ae4088
	ctx.lr = 0x83120978;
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

__attribute__((alias("__imp__sub_83120988"))) PPC_WEAK_FUNC(sub_83120988);
PPC_FUNC_IMPL(__imp__sub_83120988) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,22052
	ctx.r4.s64 = ctx.r9.s64 + 22052;
	// addi r3,r8,-15176
	ctx.r3.s64 = ctx.r8.s64 + -15176;
	// addi r6,r11,-12520
	ctx.r6.s64 = ctx.r11.s64 + -12520;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,23904
	ctx.r5.s64 = ctx.r10.s64 + 23904;
	// bl 0x82d336b8
	ctx.lr = 0x831209C4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17688
	ctx.r3.s64 = ctx.r7.s64 + 17688;
	// bl 0x82ae4088
	ctx.lr = 0x831209D0;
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

__attribute__((alias("__imp__sub_831209E0"))) PPC_WEAK_FUNC(sub_831209E0);
PPC_FUNC_IMPL(__imp__sub_831209E0) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31888
	ctx.r7.s64 = ctx.r11.s64 + -31888;
	// addi r6,r10,-14736
	ctx.r6.s64 = ctx.r10.s64 + -14736;
	// addi r4,r4,22068
	ctx.r4.s64 = ctx.r4.s64 + 22068;
	// addi r3,r3,-13768
	ctx.r3.s64 = ctx.r3.s64 + -13768;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,22184
	ctx.r5.s64 = ctx.r5.s64 + 22184;
	// bl 0x82d336b8
	ctx.lr = 0x83120A20;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17704
	ctx.r3.s64 = ctx.r11.s64 + 17704;
	// bl 0x82ae4088
	ctx.lr = 0x83120A2C;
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

__attribute__((alias("__imp__sub_83120A3C"))) PPC_WEAK_FUNC(sub_83120A3C);
PPC_FUNC_IMPL(__imp__sub_83120A3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120A40"))) PPC_WEAK_FUNC(sub_83120A40);
PPC_FUNC_IMPL(__imp__sub_83120A40) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31876
	ctx.r7.s64 = ctx.r11.s64 + -31876;
	// addi r6,r10,-14736
	ctx.r6.s64 = ctx.r10.s64 + -14736;
	// addi r4,r4,22080
	ctx.r4.s64 = ctx.r4.s64 + 22080;
	// addi r3,r3,-14992
	ctx.r3.s64 = ctx.r3.s64 + -14992;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,24216
	ctx.r5.s64 = ctx.r5.s64 + 24216;
	// bl 0x82d336b8
	ctx.lr = 0x83120A80;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17720
	ctx.r3.s64 = ctx.r11.s64 + 17720;
	// bl 0x82ae4088
	ctx.lr = 0x83120A8C;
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

__attribute__((alias("__imp__sub_83120A9C"))) PPC_WEAK_FUNC(sub_83120A9C);
PPC_FUNC_IMPL(__imp__sub_83120A9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120AA0"))) PPC_WEAK_FUNC(sub_83120AA0);
PPC_FUNC_IMPL(__imp__sub_83120AA0) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31852
	ctx.r7.s64 = ctx.r11.s64 + -31852;
	// addi r6,r10,-14736
	ctx.r6.s64 = ctx.r10.s64 + -14736;
	// addi r4,r4,22092
	ctx.r4.s64 = ctx.r4.s64 + 22092;
	// addi r3,r3,-16208
	ctx.r3.s64 = ctx.r3.s64 + -16208;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,24504
	ctx.r5.s64 = ctx.r5.s64 + 24504;
	// bl 0x82d336b8
	ctx.lr = 0x83120AE0;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17736
	ctx.r3.s64 = ctx.r11.s64 + 17736;
	// bl 0x82ae4088
	ctx.lr = 0x83120AEC;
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

__attribute__((alias("__imp__sub_83120AFC"))) PPC_WEAK_FUNC(sub_83120AFC);
PPC_FUNC_IMPL(__imp__sub_83120AFC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120B00"))) PPC_WEAK_FUNC(sub_83120B00);
PPC_FUNC_IMPL(__imp__sub_83120B00) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31840
	ctx.r7.s64 = ctx.r11.s64 + -31840;
	// addi r6,r10,-14736
	ctx.r6.s64 = ctx.r10.s64 + -14736;
	// addi r4,r4,22108
	ctx.r4.s64 = ctx.r4.s64 + 22108;
	// addi r3,r3,-15592
	ctx.r3.s64 = ctx.r3.s64 + -15592;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,24696
	ctx.r5.s64 = ctx.r5.s64 + 24696;
	// bl 0x82d336b8
	ctx.lr = 0x83120B40;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17752
	ctx.r3.s64 = ctx.r11.s64 + 17752;
	// bl 0x82ae4088
	ctx.lr = 0x83120B4C;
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

__attribute__((alias("__imp__sub_83120B5C"))) PPC_WEAK_FUNC(sub_83120B5C);
PPC_FUNC_IMPL(__imp__sub_83120B5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120B60"))) PPC_WEAK_FUNC(sub_83120B60);
PPC_FUNC_IMPL(__imp__sub_83120B60) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31828
	ctx.r7.s64 = ctx.r11.s64 + -31828;
	// addi r6,r10,-14736
	ctx.r6.s64 = ctx.r10.s64 + -14736;
	// addi r4,r4,22124
	ctx.r4.s64 = ctx.r4.s64 + 22124;
	// addi r3,r3,-13344
	ctx.r3.s64 = ctx.r3.s64 + -13344;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,24888
	ctx.r5.s64 = ctx.r5.s64 + 24888;
	// bl 0x82d336b8
	ctx.lr = 0x83120BA0;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17768
	ctx.r3.s64 = ctx.r11.s64 + 17768;
	// bl 0x82ae4088
	ctx.lr = 0x83120BAC;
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

__attribute__((alias("__imp__sub_83120BBC"))) PPC_WEAK_FUNC(sub_83120BBC);
PPC_FUNC_IMPL(__imp__sub_83120BBC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120BC0"))) PPC_WEAK_FUNC(sub_83120BC0);
PPC_FUNC_IMPL(__imp__sub_83120BC0) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31816
	ctx.r7.s64 = ctx.r11.s64 + -31816;
	// addi r6,r10,-14736
	ctx.r6.s64 = ctx.r10.s64 + -14736;
	// addi r4,r4,22140
	ctx.r4.s64 = ctx.r4.s64 + 22140;
	// addi r3,r3,-14816
	ctx.r3.s64 = ctx.r3.s64 + -14816;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,25176
	ctx.r5.s64 = ctx.r5.s64 + 25176;
	// bl 0x82d336b8
	ctx.lr = 0x83120C00;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17784
	ctx.r3.s64 = ctx.r11.s64 + 17784;
	// bl 0x82ae4088
	ctx.lr = 0x83120C0C;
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

__attribute__((alias("__imp__sub_83120C1C"))) PPC_WEAK_FUNC(sub_83120C1C);
PPC_FUNC_IMPL(__imp__sub_83120C1C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120C20"))) PPC_WEAK_FUNC(sub_83120C20);
PPC_FUNC_IMPL(__imp__sub_83120C20) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31792
	ctx.r7.s64 = ctx.r11.s64 + -31792;
	// addi r6,r10,-14816
	ctx.r6.s64 = ctx.r10.s64 + -14816;
	// addi r4,r4,22152
	ctx.r4.s64 = ctx.r4.s64 + 22152;
	// addi r3,r3,-14144
	ctx.r3.s64 = ctx.r3.s64 + -14144;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,9
	ctx.r8.s64 = 9;
	// addi r5,r5,25552
	ctx.r5.s64 = ctx.r5.s64 + 25552;
	// bl 0x82d336b8
	ctx.lr = 0x83120C60;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17800
	ctx.r3.s64 = ctx.r11.s64 + 17800;
	// bl 0x82ae4088
	ctx.lr = 0x83120C6C;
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

__attribute__((alias("__imp__sub_83120C7C"))) PPC_WEAK_FUNC(sub_83120C7C);
PPC_FUNC_IMPL(__imp__sub_83120C7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120C80"))) PPC_WEAK_FUNC(sub_83120C80);
PPC_FUNC_IMPL(__imp__sub_83120C80) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31684
	ctx.r7.s64 = ctx.r11.s64 + -31684;
	// addi r6,r10,-14736
	ctx.r6.s64 = ctx.r10.s64 + -14736;
	// addi r4,r4,22168
	ctx.r4.s64 = ctx.r4.s64 + 22168;
	// addi r3,r3,-16304
	ctx.r3.s64 = ctx.r3.s64 + -16304;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,3
	ctx.r8.s64 = 3;
	// addi r5,r5,25856
	ctx.r5.s64 = ctx.r5.s64 + 25856;
	// bl 0x82d336b8
	ctx.lr = 0x83120CC0;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17816
	ctx.r3.s64 = ctx.r11.s64 + 17816;
	// bl 0x82ae4088
	ctx.lr = 0x83120CCC;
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

__attribute__((alias("__imp__sub_83120CDC"))) PPC_WEAK_FUNC(sub_83120CDC);
PPC_FUNC_IMPL(__imp__sub_83120CDC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120CE0"))) PPC_WEAK_FUNC(sub_83120CE0);
PPC_FUNC_IMPL(__imp__sub_83120CE0) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31648
	ctx.r7.s64 = ctx.r11.s64 + -31648;
	// addi r6,r10,-14736
	ctx.r6.s64 = ctx.r10.s64 + -14736;
	// addi r4,r4,22184
	ctx.r4.s64 = ctx.r4.s64 + 22184;
	// addi r3,r3,-12936
	ctx.r3.s64 = ctx.r3.s64 + -12936;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,10
	ctx.r8.s64 = 10;
	// addi r5,r5,26152
	ctx.r5.s64 = ctx.r5.s64 + 26152;
	// bl 0x82d336b8
	ctx.lr = 0x83120D20;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17832
	ctx.r3.s64 = ctx.r11.s64 + 17832;
	// bl 0x82ae4088
	ctx.lr = 0x83120D2C;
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

__attribute__((alias("__imp__sub_83120D3C"))) PPC_WEAK_FUNC(sub_83120D3C);
PPC_FUNC_IMPL(__imp__sub_83120D3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120D40"))) PPC_WEAK_FUNC(sub_83120D40);
PPC_FUNC_IMPL(__imp__sub_83120D40) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31528
	ctx.r7.s64 = ctx.r11.s64 + -31528;
	// addi r6,r10,-12936
	ctx.r6.s64 = ctx.r10.s64 + -12936;
	// addi r4,r4,22196
	ctx.r4.s64 = ctx.r4.s64 + 22196;
	// addi r3,r3,-16112
	ctx.r3.s64 = ctx.r3.s64 + -16112;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,26416
	ctx.r5.s64 = ctx.r5.s64 + 26416;
	// bl 0x82d336b8
	ctx.lr = 0x83120D80;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17848
	ctx.r3.s64 = ctx.r11.s64 + 17848;
	// bl 0x82ae4088
	ctx.lr = 0x83120D8C;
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

__attribute__((alias("__imp__sub_83120D9C"))) PPC_WEAK_FUNC(sub_83120D9C);
PPC_FUNC_IMPL(__imp__sub_83120D9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120DA0"))) PPC_WEAK_FUNC(sub_83120DA0);
PPC_FUNC_IMPL(__imp__sub_83120DA0) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31516
	ctx.r7.s64 = ctx.r11.s64 + -31516;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,22212
	ctx.r4.s64 = ctx.r4.s64 + 22212;
	// addi r3,r3,-13872
	ctx.r3.s64 = ctx.r3.s64 + -13872;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,26744
	ctx.r5.s64 = ctx.r5.s64 + 26744;
	// bl 0x82d336b8
	ctx.lr = 0x83120DE0;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17864
	ctx.r3.s64 = ctx.r11.s64 + 17864;
	// bl 0x82ae4088
	ctx.lr = 0x83120DEC;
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

__attribute__((alias("__imp__sub_83120DFC"))) PPC_WEAK_FUNC(sub_83120DFC);
PPC_FUNC_IMPL(__imp__sub_83120DFC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120E00"))) PPC_WEAK_FUNC(sub_83120E00);
PPC_FUNC_IMPL(__imp__sub_83120E00) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,22224
	ctx.r4.s64 = ctx.r9.s64 + 22224;
	// addi r3,r8,-14056
	ctx.r3.s64 = ctx.r8.s64 + -14056;
	// addi r6,r11,12240
	ctx.r6.s64 = ctx.r11.s64 + 12240;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,26920
	ctx.r5.s64 = ctx.r10.s64 + 26920;
	// bl 0x82d336b8
	ctx.lr = 0x83120E3C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17880
	ctx.r3.s64 = ctx.r7.s64 + 17880;
	// bl 0x82ae4088
	ctx.lr = 0x83120E48;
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

__attribute__((alias("__imp__sub_83120E58"))) PPC_WEAK_FUNC(sub_83120E58);
PPC_FUNC_IMPL(__imp__sub_83120E58) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,22236
	ctx.r4.s64 = ctx.r9.s64 + 22236;
	// addi r3,r8,-13200
	ctx.r3.s64 = ctx.r8.s64 + -13200;
	// addi r6,r11,12240
	ctx.r6.s64 = ctx.r11.s64 + 12240;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,27080
	ctx.r5.s64 = ctx.r10.s64 + 27080;
	// bl 0x82d336b8
	ctx.lr = 0x83120E94;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17896
	ctx.r3.s64 = ctx.r7.s64 + 17896;
	// bl 0x82ae4088
	ctx.lr = 0x83120EA0;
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

__attribute__((alias("__imp__sub_83120EB0"))) PPC_WEAK_FUNC(sub_83120EB0);
PPC_FUNC_IMPL(__imp__sub_83120EB0) {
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
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// addi r3,r9,-12776
	ctx.r3.s64 = ctx.r9.s64 + -12776;
	// addi r7,r11,-31492
	ctx.r7.s64 = ctx.r11.s64 + -31492;
	// addi r4,r10,22248
	ctx.r4.s64 = ctx.r10.s64 + 22248;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,5
	ctx.r8.s64 = 5;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83120EE8;
	sub_82D336B8(ctx, base);
	// lis r8,-31977
	ctx.r8.s64 = -2095644672;
	// addi r3,r8,17912
	ctx.r3.s64 = ctx.r8.s64 + 17912;
	// bl 0x82ae4088
	ctx.lr = 0x83120EF4;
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

__attribute__((alias("__imp__sub_83120F04"))) PPC_WEAK_FUNC(sub_83120F04);
PPC_FUNC_IMPL(__imp__sub_83120F04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120F08"))) PPC_WEAK_FUNC(sub_83120F08);
PPC_FUNC_IMPL(__imp__sub_83120F08) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31432
	ctx.r7.s64 = ctx.r11.s64 + -31432;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,22264
	ctx.r4.s64 = ctx.r4.s64 + 22264;
	// addi r3,r3,-13016
	ctx.r3.s64 = ctx.r3.s64 + -13016;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,27360
	ctx.r5.s64 = ctx.r5.s64 + 27360;
	// bl 0x82d336b8
	ctx.lr = 0x83120F48;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17928
	ctx.r3.s64 = ctx.r11.s64 + 17928;
	// bl 0x82ae4088
	ctx.lr = 0x83120F54;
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

__attribute__((alias("__imp__sub_83120F64"))) PPC_WEAK_FUNC(sub_83120F64);
PPC_FUNC_IMPL(__imp__sub_83120F64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120F68"))) PPC_WEAK_FUNC(sub_83120F68);
PPC_FUNC_IMPL(__imp__sub_83120F68) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32218
	ctx.r5.s64 = -2111438848;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31408
	ctx.r7.s64 = ctx.r11.s64 + -31408;
	// addi r6,r10,12400
	ctx.r6.s64 = ctx.r10.s64 + 12400;
	// addi r4,r4,22276
	ctx.r4.s64 = ctx.r4.s64 + 22276;
	// addi r3,r3,-13104
	ctx.r3.s64 = ctx.r3.s64 + -13104;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,11
	ctx.r8.s64 = 11;
	// addi r5,r5,28912
	ctx.r5.s64 = ctx.r5.s64 + 28912;
	// bl 0x82d336b8
	ctx.lr = 0x83120FA8;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,17944
	ctx.r3.s64 = ctx.r11.s64 + 17944;
	// bl 0x82ae4088
	ctx.lr = 0x83120FB4;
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

__attribute__((alias("__imp__sub_83120FC4"))) PPC_WEAK_FUNC(sub_83120FC4);
PPC_FUNC_IMPL(__imp__sub_83120FC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83120FC8"))) PPC_WEAK_FUNC(sub_83120FC8);
PPC_FUNC_IMPL(__imp__sub_83120FC8) {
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
	// lis r9,-31953
	ctx.r9.s64 = -2094071808;
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// addi r3,r9,-15344
	ctx.r3.s64 = ctx.r9.s64 + -15344;
	// addi r7,r11,-31276
	ctx.r7.s64 = ctx.r11.s64 + -31276;
	// addi r4,r10,22284
	ctx.r4.s64 = ctx.r10.s64 + 22284;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83121000;
	sub_82D336B8(ctx, base);
	// lis r8,-31977
	ctx.r8.s64 = -2095644672;
	// addi r3,r8,17960
	ctx.r3.s64 = ctx.r8.s64 + 17960;
	// bl 0x82ae4088
	ctx.lr = 0x8312100C;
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

__attribute__((alias("__imp__sub_8312101C"))) PPC_WEAK_FUNC(sub_8312101C);
PPC_FUNC_IMPL(__imp__sub_8312101C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83121020"))) PPC_WEAK_FUNC(sub_83121020);
PPC_FUNC_IMPL(__imp__sub_83121020) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// addi r4,r9,22304
	ctx.r4.s64 = ctx.r9.s64 + 22304;
	// addi r3,r8,-13952
	ctx.r3.s64 = ctx.r8.s64 + -13952;
	// addi r6,r11,-13104
	ctx.r6.s64 = ctx.r11.s64 + -13104;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-6424
	ctx.r5.s64 = ctx.r10.s64 + -6424;
	// bl 0x82d336b8
	ctx.lr = 0x8312105C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17976
	ctx.r3.s64 = ctx.r7.s64 + 17976;
	// bl 0x82ae4088
	ctx.lr = 0x83121068;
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

__attribute__((alias("__imp__sub_83121078"))) PPC_WEAK_FUNC(sub_83121078);
PPC_FUNC_IMPL(__imp__sub_83121078) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// addi r4,r9,22320
	ctx.r4.s64 = ctx.r9.s64 + 22320;
	// addi r3,r8,-12696
	ctx.r3.s64 = ctx.r8.s64 + -12696;
	// addi r6,r11,-13104
	ctx.r6.s64 = ctx.r11.s64 + -13104;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-6208
	ctx.r5.s64 = ctx.r10.s64 + -6208;
	// bl 0x82d336b8
	ctx.lr = 0x831210B4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,17992
	ctx.r3.s64 = ctx.r7.s64 + 17992;
	// bl 0x82ae4088
	ctx.lr = 0x831210C0;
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

__attribute__((alias("__imp__sub_831210D0"))) PPC_WEAK_FUNC(sub_831210D0);
PPC_FUNC_IMPL(__imp__sub_831210D0) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32214
	ctx.r5.s64 = -2111176704;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31252
	ctx.r7.s64 = ctx.r11.s64 + -31252;
	// addi r6,r10,-13104
	ctx.r6.s64 = ctx.r10.s64 + -13104;
	// addi r4,r4,22332
	ctx.r4.s64 = ctx.r4.s64 + 22332;
	// addi r3,r3,-13424
	ctx.r3.s64 = ctx.r3.s64 + -13424;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,3
	ctx.r8.s64 = 3;
	// addi r5,r5,-5992
	ctx.r5.s64 = ctx.r5.s64 + -5992;
	// bl 0x82d336b8
	ctx.lr = 0x83121110;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,18008
	ctx.r3.s64 = ctx.r11.s64 + 18008;
	// bl 0x82ae4088
	ctx.lr = 0x8312111C;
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

__attribute__((alias("__imp__sub_8312112C"))) PPC_WEAK_FUNC(sub_8312112C);
PPC_FUNC_IMPL(__imp__sub_8312112C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83121130"))) PPC_WEAK_FUNC(sub_83121130);
PPC_FUNC_IMPL(__imp__sub_83121130) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// addi r4,r9,22352
	ctx.r4.s64 = ctx.r9.s64 + 22352;
	// addi r3,r8,-16616
	ctx.r3.s64 = ctx.r8.s64 + -16616;
	// addi r6,r11,-13104
	ctx.r6.s64 = ctx.r11.s64 + -13104;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-5752
	ctx.r5.s64 = ctx.r10.s64 + -5752;
	// bl 0x82d336b8
	ctx.lr = 0x8312116C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,18024
	ctx.r3.s64 = ctx.r7.s64 + 18024;
	// bl 0x82ae4088
	ctx.lr = 0x83121178;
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

__attribute__((alias("__imp__sub_83121188"))) PPC_WEAK_FUNC(sub_83121188);
PPC_FUNC_IMPL(__imp__sub_83121188) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32214
	ctx.r5.s64 = -2111176704;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31216
	ctx.r7.s64 = ctx.r11.s64 + -31216;
	// addi r6,r10,-13104
	ctx.r6.s64 = ctx.r10.s64 + -13104;
	// addi r4,r4,22368
	ctx.r4.s64 = ctx.r4.s64 + 22368;
	// addi r3,r3,-13520
	ctx.r3.s64 = ctx.r3.s64 + -13520;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,-5536
	ctx.r5.s64 = ctx.r5.s64 + -5536;
	// bl 0x82d336b8
	ctx.lr = 0x831211C8;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,18040
	ctx.r3.s64 = ctx.r11.s64 + 18040;
	// bl 0x82ae4088
	ctx.lr = 0x831211D4;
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

__attribute__((alias("__imp__sub_831211E4"))) PPC_WEAK_FUNC(sub_831211E4);
PPC_FUNC_IMPL(__imp__sub_831211E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831211E8"))) PPC_WEAK_FUNC(sub_831211E8);
PPC_FUNC_IMPL(__imp__sub_831211E8) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32214
	ctx.r5.s64 = -2111176704;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31204
	ctx.r7.s64 = ctx.r11.s64 + -31204;
	// addi r6,r10,-13104
	ctx.r6.s64 = ctx.r10.s64 + -13104;
	// addi r4,r4,22388
	ctx.r4.s64 = ctx.r4.s64 + 22388;
	// addi r3,r3,-14640
	ctx.r3.s64 = ctx.r3.s64 + -14640;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,-5312
	ctx.r5.s64 = ctx.r5.s64 + -5312;
	// bl 0x82d336b8
	ctx.lr = 0x83121228;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,18056
	ctx.r3.s64 = ctx.r11.s64 + 18056;
	// bl 0x82ae4088
	ctx.lr = 0x83121234;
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

__attribute__((alias("__imp__sub_83121244"))) PPC_WEAK_FUNC(sub_83121244);
PPC_FUNC_IMPL(__imp__sub_83121244) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83121248"))) PPC_WEAK_FUNC(sub_83121248);
PPC_FUNC_IMPL(__imp__sub_83121248) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32214
	ctx.r5.s64 = -2111176704;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31180
	ctx.r7.s64 = ctx.r11.s64 + -31180;
	// addi r6,r10,-13104
	ctx.r6.s64 = ctx.r10.s64 + -13104;
	// addi r4,r4,22408
	ctx.r4.s64 = ctx.r4.s64 + 22408;
	// addi r3,r3,-15464
	ctx.r3.s64 = ctx.r3.s64 + -15464;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,-5080
	ctx.r5.s64 = ctx.r5.s64 + -5080;
	// bl 0x82d336b8
	ctx.lr = 0x83121288;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,18072
	ctx.r3.s64 = ctx.r11.s64 + 18072;
	// bl 0x82ae4088
	ctx.lr = 0x83121294;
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

__attribute__((alias("__imp__sub_831212A4"))) PPC_WEAK_FUNC(sub_831212A4);
PPC_FUNC_IMPL(__imp__sub_831212A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831212A8"))) PPC_WEAK_FUNC(sub_831212A8);
PPC_FUNC_IMPL(__imp__sub_831212A8) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// addi r4,r9,22420
	ctx.r4.s64 = ctx.r9.s64 + 22420;
	// addi r3,r8,-12856
	ctx.r3.s64 = ctx.r8.s64 + -12856;
	// addi r6,r11,-13104
	ctx.r6.s64 = ctx.r11.s64 + -13104;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-4848
	ctx.r5.s64 = ctx.r10.s64 + -4848;
	// bl 0x82d336b8
	ctx.lr = 0x831212E4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,18088
	ctx.r3.s64 = ctx.r7.s64 + 18088;
	// bl 0x82ae4088
	ctx.lr = 0x831212F0;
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

__attribute__((alias("__imp__sub_83121300"))) PPC_WEAK_FUNC(sub_83121300);
PPC_FUNC_IMPL(__imp__sub_83121300) {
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
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lis r5,-32214
	ctx.r5.s64 = -2111176704;
	// lis r4,-32255
	ctx.r4.s64 = -2113863680;
	// lis r3,-31953
	ctx.r3.s64 = -2094071808;
	// addi r7,r11,-31156
	ctx.r7.s64 = ctx.r11.s64 + -31156;
	// addi r6,r10,-13104
	ctx.r6.s64 = ctx.r10.s64 + -13104;
	// addi r4,r4,22436
	ctx.r4.s64 = ctx.r4.s64 + 22436;
	// addi r3,r3,-14464
	ctx.r3.s64 = ctx.r3.s64 + -14464;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,-4632
	ctx.r5.s64 = ctx.r5.s64 + -4632;
	// bl 0x82d336b8
	ctx.lr = 0x83121340;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,18104
	ctx.r3.s64 = ctx.r11.s64 + 18104;
	// bl 0x82ae4088
	ctx.lr = 0x8312134C;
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

__attribute__((alias("__imp__sub_8312135C"))) PPC_WEAK_FUNC(sub_8312135C);
PPC_FUNC_IMPL(__imp__sub_8312135C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83121360"))) PPC_WEAK_FUNC(sub_83121360);
PPC_FUNC_IMPL(__imp__sub_83121360) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lis r10,-32214
	ctx.r10.s64 = -2111176704;
	// addi r4,r9,22448
	ctx.r4.s64 = ctx.r9.s64 + 22448;
	// addi r3,r8,-16704
	ctx.r3.s64 = ctx.r8.s64 + -16704;
	// addi r6,r11,-13104
	ctx.r6.s64 = ctx.r11.s64 + -13104;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-4416
	ctx.r5.s64 = ctx.r10.s64 + -4416;
	// bl 0x82d336b8
	ctx.lr = 0x8312139C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,18120
	ctx.r3.s64 = ctx.r7.s64 + 18120;
	// bl 0x82ae4088
	ctx.lr = 0x831213A8;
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

__attribute__((alias("__imp__sub_831213B8"))) PPC_WEAK_FUNC(sub_831213B8);
PPC_FUNC_IMPL(__imp__sub_831213B8) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,22464
	ctx.r4.s64 = ctx.r9.s64 + 22464;
	// addi r3,r8,-12608
	ctx.r3.s64 = ctx.r8.s64 + -12608;
	// addi r6,r11,13136
	ctx.r6.s64 = ctx.r11.s64 + 13136;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,10536
	ctx.r5.s64 = ctx.r10.s64 + 10536;
	// bl 0x82d336b8
	ctx.lr = 0x831213F4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,18136
	ctx.r3.s64 = ctx.r7.s64 + 18136;
	// bl 0x82ae4088
	ctx.lr = 0x83121400;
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

__attribute__((alias("__imp__sub_83121410"))) PPC_WEAK_FUNC(sub_83121410);
PPC_FUNC_IMPL(__imp__sub_83121410) {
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
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r8,-31953
	ctx.r8.s64 = -2094071808;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32218
	ctx.r10.s64 = -2111438848;
	// addi r4,r9,22492
	ctx.r4.s64 = ctx.r9.s64 + 22492;
	// addi r3,r8,-14320
	ctx.r3.s64 = ctx.r8.s64 + -14320;
	// addi r6,r11,13376
	ctx.r6.s64 = ctx.r11.s64 + 13376;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,10416
	ctx.r5.s64 = ctx.r10.s64 + 10416;
	// bl 0x82d336b8
	ctx.lr = 0x8312144C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,18152
	ctx.r3.s64 = ctx.r7.s64 + 18152;
	// bl 0x82ae4088
	ctx.lr = 0x83121458;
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

__attribute__((alias("__imp__sub_83121468"))) PPC_WEAK_FUNC(sub_83121468);
PPC_FUNC_IMPL(__imp__sub_83121468) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// addi r9,r11,14592
	ctx.r9.s64 = ctx.r11.s64 + 14592;
	// addi r8,r10,-16128
	ctx.r8.s64 = ctx.r10.s64 + -16128;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83121484"))) PPC_WEAK_FUNC(sub_83121484);
PPC_FUNC_IMPL(__imp__sub_83121484) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83121488"))) PPC_WEAK_FUNC(sub_83121488);
PPC_FUNC_IMPL(__imp__sub_83121488) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831214c0
	if (!ctx.cr6.eq) goto loc_831214C0;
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
	// stw r11,-11856(r8)
	PPC_STORE_U32(ctx.r8.u32 + -11856, ctx.r11.u32);
	// blr 
	return;
loc_831214C0:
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
	// stw r11,-11856(r9)
	PPC_STORE_U32(ctx.r9.u32 + -11856, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831214DC"))) PPC_WEAK_FUNC(sub_831214DC);
PPC_FUNC_IMPL(__imp__sub_831214DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831214E0"))) PPC_WEAK_FUNC(sub_831214E0);
PPC_FUNC_IMPL(__imp__sub_831214E0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83121518
	if (!ctx.cr6.eq) goto loc_83121518;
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
	// stw r11,-11864(r8)
	PPC_STORE_U32(ctx.r8.u32 + -11864, ctx.r11.u32);
	// blr 
	return;
loc_83121518:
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
	// stw r11,-11864(r9)
	PPC_STORE_U32(ctx.r9.u32 + -11864, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83121534"))) PPC_WEAK_FUNC(sub_83121534);
PPC_FUNC_IMPL(__imp__sub_83121534) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83121538"))) PPC_WEAK_FUNC(sub_83121538);
PPC_FUNC_IMPL(__imp__sub_83121538) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83121570
	if (!ctx.cr6.eq) goto loc_83121570;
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
	// stw r11,-11900(r8)
	PPC_STORE_U32(ctx.r8.u32 + -11900, ctx.r11.u32);
	// blr 
	return;
loc_83121570:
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
	// stw r11,-11900(r9)
	PPC_STORE_U32(ctx.r9.u32 + -11900, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312158C"))) PPC_WEAK_FUNC(sub_8312158C);
PPC_FUNC_IMPL(__imp__sub_8312158C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83121590"))) PPC_WEAK_FUNC(sub_83121590);
PPC_FUNC_IMPL(__imp__sub_83121590) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831215c8
	if (!ctx.cr6.eq) goto loc_831215C8;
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
	// stw r11,-3568(r8)
	PPC_STORE_U32(ctx.r8.u32 + -3568, ctx.r11.u32);
	// blr 
	return;
loc_831215C8:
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
	// stw r11,-3568(r9)
	PPC_STORE_U32(ctx.r9.u32 + -3568, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831215E4"))) PPC_WEAK_FUNC(sub_831215E4);
PPC_FUNC_IMPL(__imp__sub_831215E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831215E8"))) PPC_WEAK_FUNC(sub_831215E8);
PPC_FUNC_IMPL(__imp__sub_831215E8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83121620
	if (!ctx.cr6.eq) goto loc_83121620;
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
	// stw r11,-11836(r8)
	PPC_STORE_U32(ctx.r8.u32 + -11836, ctx.r11.u32);
	// blr 
	return;
loc_83121620:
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
	// stw r11,-11836(r9)
	PPC_STORE_U32(ctx.r9.u32 + -11836, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312163C"))) PPC_WEAK_FUNC(sub_8312163C);
PPC_FUNC_IMPL(__imp__sub_8312163C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83121640"))) PPC_WEAK_FUNC(sub_83121640);
PPC_FUNC_IMPL(__imp__sub_83121640) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83121678
	if (!ctx.cr6.eq) goto loc_83121678;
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
	// stw r11,-11812(r8)
	PPC_STORE_U32(ctx.r8.u32 + -11812, ctx.r11.u32);
	// blr 
	return;
loc_83121678:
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
	// stw r11,-11812(r9)
	PPC_STORE_U32(ctx.r9.u32 + -11812, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83121694"))) PPC_WEAK_FUNC(sub_83121694);
PPC_FUNC_IMPL(__imp__sub_83121694) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83121698"))) PPC_WEAK_FUNC(sub_83121698);
PPC_FUNC_IMPL(__imp__sub_83121698) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831216d0
	if (!ctx.cr6.eq) goto loc_831216D0;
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
	// stw r11,-11800(r8)
	PPC_STORE_U32(ctx.r8.u32 + -11800, ctx.r11.u32);
	// blr 
	return;
loc_831216D0:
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
	// stw r11,-11800(r9)
	PPC_STORE_U32(ctx.r9.u32 + -11800, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831216EC"))) PPC_WEAK_FUNC(sub_831216EC);
PPC_FUNC_IMPL(__imp__sub_831216EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831216F0"))) PPC_WEAK_FUNC(sub_831216F0);
PPC_FUNC_IMPL(__imp__sub_831216F0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83121728
	if (!ctx.cr6.eq) goto loc_83121728;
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
	// stw r11,-11840(r8)
	PPC_STORE_U32(ctx.r8.u32 + -11840, ctx.r11.u32);
	// blr 
	return;
loc_83121728:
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
	// stw r11,-11840(r9)
	PPC_STORE_U32(ctx.r9.u32 + -11840, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83121744"))) PPC_WEAK_FUNC(sub_83121744);
PPC_FUNC_IMPL(__imp__sub_83121744) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83121748"))) PPC_WEAK_FUNC(sub_83121748);
PPC_FUNC_IMPL(__imp__sub_83121748) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// lwz r11,-12232(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12232);
	// clrlwi r9,r11,31
	ctx.r9.u64 = ctx.r11.u32 & 0x1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83121780
	if (!ctx.cr6.eq) goto loc_83121780;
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
	// stw r11,-11844(r8)
	PPC_STORE_U32(ctx.r8.u32 + -11844, ctx.r11.u32);
	// blr 
	return;
loc_83121780:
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
	// stw r11,-11844(r9)
	PPC_STORE_U32(ctx.r9.u32 + -11844, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8312179C"))) PPC_WEAK_FUNC(sub_8312179C);
PPC_FUNC_IMPL(__imp__sub_8312179C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

