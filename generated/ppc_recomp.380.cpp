#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_831588C8"))) PPC_WEAK_FUNC(sub_831588C8);
PPC_FUNC_IMPL(__imp__sub_831588C8) {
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
	// lis r9,-32246
	ctx.r9.s64 = -2113273856;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32130
	ctx.r10.s64 = -2105671680;
	// addi r4,r9,-28748
	ctx.r4.s64 = ctx.r9.s64 + -28748;
	// addi r3,r8,4832
	ctx.r3.s64 = ctx.r8.s64 + 4832;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,5760
	ctx.r5.s64 = ctx.r10.s64 + 5760;
	// bl 0x82d336b8
	ctx.lr = 0x83158904;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,32288
	ctx.r3.s64 = ctx.r7.s64 + 32288;
	// bl 0x82ae4088
	ctx.lr = 0x83158910;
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

__attribute__((alias("__imp__sub_83158920"))) PPC_WEAK_FUNC(sub_83158920);
PPC_FUNC_IMPL(__imp__sub_83158920) {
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
	// lis r9,-32247
	ctx.r9.s64 = -2113339392;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32130
	ctx.r10.s64 = -2105671680;
	// addi r4,r9,29668
	ctx.r4.s64 = ctx.r9.s64 + 29668;
	// addi r3,r8,8864
	ctx.r3.s64 = ctx.r8.s64 + 8864;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,6048
	ctx.r5.s64 = ctx.r10.s64 + 6048;
	// bl 0x82d336b8
	ctx.lr = 0x8315895C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,32304
	ctx.r3.s64 = ctx.r7.s64 + 32304;
	// bl 0x82ae4088
	ctx.lr = 0x83158968;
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

__attribute__((alias("__imp__sub_83158978"))) PPC_WEAK_FUNC(sub_83158978);
PPC_FUNC_IMPL(__imp__sub_83158978) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// addi r8,r9,8240
	ctx.r8.s64 = ctx.r9.s64 + 8240;
	// lfs f0,9884(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// stfs f0,-16(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -16, temp.u32);
	// lvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831589A0"))) PPC_WEAK_FUNC(sub_831589A0);
PPC_FUNC_IMPL(__imp__sub_831589A0) {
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
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// addi r3,r11,4576
	ctx.r3.s64 = ctx.r11.s64 + 4576;
	// bl 0x82cf60b8
	ctx.lr = 0x831589B8;
	sub_82CF60B8(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,32320
	ctx.r3.s64 = ctx.r10.s64 + 32320;
	// bl 0x82ae4088
	ctx.lr = 0x831589C4;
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

__attribute__((alias("__imp__sub_831589D4"))) PPC_WEAK_FUNC(sub_831589D4);
PPC_FUNC_IMPL(__imp__sub_831589D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831589D8"))) PPC_WEAK_FUNC(sub_831589D8);
PPC_FUNC_IMPL(__imp__sub_831589D8) {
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
	// lis r9,-32246
	ctx.r9.s64 = -2113273856;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32129
	ctx.r10.s64 = -2105606144;
	// addi r4,r9,-28716
	ctx.r4.s64 = ctx.r9.s64 + -28716;
	// addi r3,r8,4096
	ctx.r3.s64 = ctx.r8.s64 + 4096;
	// addi r6,r11,12000
	ctx.r6.s64 = ctx.r11.s64 + 12000;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-7016
	ctx.r5.s64 = ctx.r10.s64 + -7016;
	// bl 0x82d336b8
	ctx.lr = 0x83158A14;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,32336
	ctx.r3.s64 = ctx.r7.s64 + 32336;
	// bl 0x82ae4088
	ctx.lr = 0x83158A20;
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

__attribute__((alias("__imp__sub_83158A30"))) PPC_WEAK_FUNC(sub_83158A30);
PPC_FUNC_IMPL(__imp__sub_83158A30) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,32352
	ctx.r3.s64 = ctx.r11.s64 + 32352;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158A3C"))) PPC_WEAK_FUNC(sub_83158A3C);
PPC_FUNC_IMPL(__imp__sub_83158A3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158A40"))) PPC_WEAK_FUNC(sub_83158A40);
PPC_FUNC_IMPL(__imp__sub_83158A40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,32376
	ctx.r3.s64 = ctx.r11.s64 + 32376;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158A4C"))) PPC_WEAK_FUNC(sub_83158A4C);
PPC_FUNC_IMPL(__imp__sub_83158A4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158A50"))) PPC_WEAK_FUNC(sub_83158A50);
PPC_FUNC_IMPL(__imp__sub_83158A50) {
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
	// lis r9,-32247
	ctx.r9.s64 = -2113339392;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32130
	ctx.r10.s64 = -2105671680;
	// addi r4,r9,30696
	ctx.r4.s64 = ctx.r9.s64 + 30696;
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
	// addi r5,r10,6296
	ctx.r5.s64 = ctx.r10.s64 + 6296;
	// bl 0x82d336b8
	ctx.lr = 0x83158A8C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,32384
	ctx.r3.s64 = ctx.r7.s64 + 32384;
	// bl 0x82ae4088
	ctx.lr = 0x83158A98;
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

__attribute__((alias("__imp__sub_83158AA8"))) PPC_WEAK_FUNC(sub_83158AA8);
PPC_FUNC_IMPL(__imp__sub_83158AA8) {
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
	// lis r31,-31945
	ctx.r31.s64 = -2093547520;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,8944
	ctx.r30.s64 = ctx.r31.s64 + 8944;
	// addi r4,r11,28096
	ctx.r4.s64 = ctx.r11.s64 + 28096;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83158AD4;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,28048
	ctx.r10.s64 = ctx.r10.s64 + 28048;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// stw r10,8944(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8944, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stb r9,156(r30)
	PPC_STORE_U8(ctx.r30.u32 + 156, ctx.r9.u8);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stb r11,157(r30)
	PPC_STORE_U8(ctx.r30.u32 + 157, ctx.r11.u8);
	// stb r10,158(r30)
	PPC_STORE_U8(ctx.r30.u32 + 158, ctx.r10.u8);
	// addi r3,r9,32520
	ctx.r3.s64 = ctx.r9.s64 + 32520;
	// bl 0x82ae4088
	ctx.lr = 0x83158B08;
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

__attribute__((alias("__imp__sub_83158B20"))) PPC_WEAK_FUNC(sub_83158B20);
PPC_FUNC_IMPL(__imp__sub_83158B20) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,31348
	ctx.r4.s64 = ctx.r11.s64 + 31348;
	// addi r3,r10,8304
	ctx.r3.s64 = ctx.r10.s64 + 8304;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158B38"))) PPC_WEAK_FUNC(sub_83158B38);
PPC_FUNC_IMPL(__imp__sub_83158B38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28680
	ctx.r4.s64 = ctx.r11.s64 + -28680;
	// addi r3,r10,5200
	ctx.r3.s64 = ctx.r10.s64 + 5200;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158B50"))) PPC_WEAK_FUNC(sub_83158B50);
PPC_FUNC_IMPL(__imp__sub_83158B50) {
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
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// addi r3,r11,8352
	ctx.r3.s64 = ctx.r11.s64 + 8352;
	// bl 0x82cf60b8
	ctx.lr = 0x83158B68;
	sub_82CF60B8(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,32408
	ctx.r3.s64 = ctx.r10.s64 + 32408;
	// bl 0x82ae4088
	ctx.lr = 0x83158B74;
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

__attribute__((alias("__imp__sub_83158B84"))) PPC_WEAK_FUNC(sub_83158B84);
PPC_FUNC_IMPL(__imp__sub_83158B84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158B88"))) PPC_WEAK_FUNC(sub_83158B88);
PPC_FUNC_IMPL(__imp__sub_83158B88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28672
	ctx.r9.s64 = ctx.r11.s64 + -28672;
	// addi r8,r10,5408
	ctx.r8.s64 = ctx.r10.s64 + 5408;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158BA4"))) PPC_WEAK_FUNC(sub_83158BA4);
PPC_FUNC_IMPL(__imp__sub_83158BA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158BA8"))) PPC_WEAK_FUNC(sub_83158BA8);
PPC_FUNC_IMPL(__imp__sub_83158BA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28656
	ctx.r9.s64 = ctx.r11.s64 + -28656;
	// addi r8,r10,4608
	ctx.r8.s64 = ctx.r10.s64 + 4608;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158BC4"))) PPC_WEAK_FUNC(sub_83158BC4);
PPC_FUNC_IMPL(__imp__sub_83158BC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158BC8"))) PPC_WEAK_FUNC(sub_83158BC8);
PPC_FUNC_IMPL(__imp__sub_83158BC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28640
	ctx.r9.s64 = ctx.r11.s64 + -28640;
	// addi r8,r10,8048
	ctx.r8.s64 = ctx.r10.s64 + 8048;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158BE4"))) PPC_WEAK_FUNC(sub_83158BE4);
PPC_FUNC_IMPL(__imp__sub_83158BE4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158BE8"))) PPC_WEAK_FUNC(sub_83158BE8);
PPC_FUNC_IMPL(__imp__sub_83158BE8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28624
	ctx.r9.s64 = ctx.r11.s64 + -28624;
	// addi r8,r10,8336
	ctx.r8.s64 = ctx.r10.s64 + 8336;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158C04"))) PPC_WEAK_FUNC(sub_83158C04);
PPC_FUNC_IMPL(__imp__sub_83158C04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158C08"))) PPC_WEAK_FUNC(sub_83158C08);
PPC_FUNC_IMPL(__imp__sub_83158C08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28608
	ctx.r9.s64 = ctx.r11.s64 + -28608;
	// addi r8,r10,8752
	ctx.r8.s64 = ctx.r10.s64 + 8752;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158C24"))) PPC_WEAK_FUNC(sub_83158C24);
PPC_FUNC_IMPL(__imp__sub_83158C24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158C28"))) PPC_WEAK_FUNC(sub_83158C28);
PPC_FUNC_IMPL(__imp__sub_83158C28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28592
	ctx.r9.s64 = ctx.r11.s64 + -28592;
	// addi r8,r10,4416
	ctx.r8.s64 = ctx.r10.s64 + 4416;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158C44"))) PPC_WEAK_FUNC(sub_83158C44);
PPC_FUNC_IMPL(__imp__sub_83158C44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158C48"))) PPC_WEAK_FUNC(sub_83158C48);
PPC_FUNC_IMPL(__imp__sub_83158C48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28576
	ctx.r9.s64 = ctx.r11.s64 + -28576;
	// addi r8,r10,8080
	ctx.r8.s64 = ctx.r10.s64 + 8080;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158C64"))) PPC_WEAK_FUNC(sub_83158C64);
PPC_FUNC_IMPL(__imp__sub_83158C64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158C68"))) PPC_WEAK_FUNC(sub_83158C68);
PPC_FUNC_IMPL(__imp__sub_83158C68) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28560
	ctx.r9.s64 = ctx.r11.s64 + -28560;
	// addi r8,r10,4560
	ctx.r8.s64 = ctx.r10.s64 + 4560;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158C84"))) PPC_WEAK_FUNC(sub_83158C84);
PPC_FUNC_IMPL(__imp__sub_83158C84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158C88"))) PPC_WEAK_FUNC(sub_83158C88);
PPC_FUNC_IMPL(__imp__sub_83158C88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28544
	ctx.r9.s64 = ctx.r11.s64 + -28544;
	// addi r8,r10,4176
	ctx.r8.s64 = ctx.r10.s64 + 4176;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158CA4"))) PPC_WEAK_FUNC(sub_83158CA4);
PPC_FUNC_IMPL(__imp__sub_83158CA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158CA8"))) PPC_WEAK_FUNC(sub_83158CA8);
PPC_FUNC_IMPL(__imp__sub_83158CA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28528
	ctx.r9.s64 = ctx.r11.s64 + -28528;
	// addi r8,r10,4912
	ctx.r8.s64 = ctx.r10.s64 + 4912;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158CC4"))) PPC_WEAK_FUNC(sub_83158CC4);
PPC_FUNC_IMPL(__imp__sub_83158CC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158CC8"))) PPC_WEAK_FUNC(sub_83158CC8);
PPC_FUNC_IMPL(__imp__sub_83158CC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28512
	ctx.r9.s64 = ctx.r11.s64 + -28512;
	// addi r8,r10,4304
	ctx.r8.s64 = ctx.r10.s64 + 4304;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158CE4"))) PPC_WEAK_FUNC(sub_83158CE4);
PPC_FUNC_IMPL(__imp__sub_83158CE4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158CE8"))) PPC_WEAK_FUNC(sub_83158CE8);
PPC_FUNC_IMPL(__imp__sub_83158CE8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28496
	ctx.r9.s64 = ctx.r11.s64 + -28496;
	// addi r8,r10,4784
	ctx.r8.s64 = ctx.r10.s64 + 4784;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158D04"))) PPC_WEAK_FUNC(sub_83158D04);
PPC_FUNC_IMPL(__imp__sub_83158D04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158D08"))) PPC_WEAK_FUNC(sub_83158D08);
PPC_FUNC_IMPL(__imp__sub_83158D08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28672
	ctx.r9.s64 = ctx.r11.s64 + -28672;
	// addi r8,r10,4432
	ctx.r8.s64 = ctx.r10.s64 + 4432;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158D24"))) PPC_WEAK_FUNC(sub_83158D24);
PPC_FUNC_IMPL(__imp__sub_83158D24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158D28"))) PPC_WEAK_FUNC(sub_83158D28);
PPC_FUNC_IMPL(__imp__sub_83158D28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28656
	ctx.r9.s64 = ctx.r11.s64 + -28656;
	// addi r8,r10,8800
	ctx.r8.s64 = ctx.r10.s64 + 8800;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158D44"))) PPC_WEAK_FUNC(sub_83158D44);
PPC_FUNC_IMPL(__imp__sub_83158D44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158D48"))) PPC_WEAK_FUNC(sub_83158D48);
PPC_FUNC_IMPL(__imp__sub_83158D48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28640
	ctx.r9.s64 = ctx.r11.s64 + -28640;
	// addi r8,r10,5232
	ctx.r8.s64 = ctx.r10.s64 + 5232;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158D64"))) PPC_WEAK_FUNC(sub_83158D64);
PPC_FUNC_IMPL(__imp__sub_83158D64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158D68"))) PPC_WEAK_FUNC(sub_83158D68);
PPC_FUNC_IMPL(__imp__sub_83158D68) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28624
	ctx.r9.s64 = ctx.r11.s64 + -28624;
	// addi r8,r10,4080
	ctx.r8.s64 = ctx.r10.s64 + 4080;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158D84"))) PPC_WEAK_FUNC(sub_83158D84);
PPC_FUNC_IMPL(__imp__sub_83158D84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158D88"))) PPC_WEAK_FUNC(sub_83158D88);
PPC_FUNC_IMPL(__imp__sub_83158D88) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// addi r7,r8,-21772
	ctx.r7.s64 = ctx.r8.s64 + -21772;
	// lwz r11,3596(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 3596);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,3596(r9)
	PPC_STORE_U32(ctx.r9.u32 + 3596, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158DA8"))) PPC_WEAK_FUNC(sub_83158DA8);
PPC_FUNC_IMPL(__imp__sub_83158DA8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// addi r7,r8,-21756
	ctx.r7.s64 = ctx.r8.s64 + -21756;
	// lwz r11,3596(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 3596);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,3596(r9)
	PPC_STORE_U32(ctx.r9.u32 + 3596, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158DC8"))) PPC_WEAK_FUNC(sub_83158DC8);
PPC_FUNC_IMPL(__imp__sub_83158DC8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// addi r7,r8,-21740
	ctx.r7.s64 = ctx.r8.s64 + -21740;
	// lwz r11,3596(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 3596);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,3596(r9)
	PPC_STORE_U32(ctx.r9.u32 + 3596, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158DE8"))) PPC_WEAK_FUNC(sub_83158DE8);
PPC_FUNC_IMPL(__imp__sub_83158DE8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// addi r7,r8,-21724
	ctx.r7.s64 = ctx.r8.s64 + -21724;
	// lwz r11,3596(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 3596);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,3596(r9)
	PPC_STORE_U32(ctx.r9.u32 + 3596, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158E08"))) PPC_WEAK_FUNC(sub_83158E08);
PPC_FUNC_IMPL(__imp__sub_83158E08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28368
	ctx.r9.s64 = ctx.r11.s64 + -28368;
	// addi r8,r10,4688
	ctx.r8.s64 = ctx.r10.s64 + 4688;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158E24"))) PPC_WEAK_FUNC(sub_83158E24);
PPC_FUNC_IMPL(__imp__sub_83158E24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158E28"))) PPC_WEAK_FUNC(sub_83158E28);
PPC_FUNC_IMPL(__imp__sub_83158E28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,32424
	ctx.r3.s64 = ctx.r11.s64 + 32424;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158E34"))) PPC_WEAK_FUNC(sub_83158E34);
PPC_FUNC_IMPL(__imp__sub_83158E34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158E38"))) PPC_WEAK_FUNC(sub_83158E38);
PPC_FUNC_IMPL(__imp__sub_83158E38) {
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
	// lis r31,-31945
	ctx.r31.s64 = -2093547520;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,5040
	ctx.r30.s64 = ctx.r31.s64 + 5040;
	// addi r4,r11,19320
	ctx.r4.s64 = ctx.r11.s64 + 19320;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83158E64;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,28380
	ctx.r10.s64 = ctx.r10.s64 + 28380;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// stw r10,5040(r31)
	PPC_STORE_U32(ctx.r31.u32 + 5040, ctx.r10.u32);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// stb r9,156(r30)
	PPC_STORE_U8(ctx.r30.u32 + 156, ctx.r9.u8);
	// stb r11,157(r30)
	PPC_STORE_U8(ctx.r30.u32 + 157, ctx.r11.u8);
	// addi r3,r10,32536
	ctx.r3.s64 = ctx.r10.s64 + 32536;
	// bl 0x82ae4088
	ctx.lr = 0x83158E90;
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

__attribute__((alias("__imp__sub_83158EA8"))) PPC_WEAK_FUNC(sub_83158EA8);
PPC_FUNC_IMPL(__imp__sub_83158EA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28352
	ctx.r4.s64 = ctx.r11.s64 + -28352;
	// addi r3,r10,4352
	ctx.r3.s64 = ctx.r10.s64 + 4352;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158EC0"))) PPC_WEAK_FUNC(sub_83158EC0);
PPC_FUNC_IMPL(__imp__sub_83158EC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28340
	ctx.r4.s64 = ctx.r11.s64 + -28340;
	// addi r3,r10,4400
	ctx.r3.s64 = ctx.r10.s64 + 4400;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158ED8"))) PPC_WEAK_FUNC(sub_83158ED8);
PPC_FUNC_IMPL(__imp__sub_83158ED8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28328
	ctx.r4.s64 = ctx.r11.s64 + -28328;
	// addi r3,r10,4816
	ctx.r3.s64 = ctx.r10.s64 + 4816;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158EF0"))) PPC_WEAK_FUNC(sub_83158EF0);
PPC_FUNC_IMPL(__imp__sub_83158EF0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28316
	ctx.r4.s64 = ctx.r11.s64 + -28316;
	// addi r3,r10,8816
	ctx.r3.s64 = ctx.r10.s64 + 8816;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158F08"))) PPC_WEAK_FUNC(sub_83158F08);
PPC_FUNC_IMPL(__imp__sub_83158F08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28308
	ctx.r4.s64 = ctx.r11.s64 + -28308;
	// addi r3,r10,4800
	ctx.r3.s64 = ctx.r10.s64 + 4800;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158F20"))) PPC_WEAK_FUNC(sub_83158F20);
PPC_FUNC_IMPL(__imp__sub_83158F20) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,17088
	ctx.r4.s64 = ctx.r11.s64 + 17088;
	// addi r3,r10,4672
	ctx.r3.s64 = ctx.r10.s64 + 4672;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158F38"))) PPC_WEAK_FUNC(sub_83158F38);
PPC_FUNC_IMPL(__imp__sub_83158F38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28300
	ctx.r4.s64 = ctx.r11.s64 + -28300;
	// addi r3,r10,5280
	ctx.r3.s64 = ctx.r10.s64 + 5280;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158F50"))) PPC_WEAK_FUNC(sub_83158F50);
PPC_FUNC_IMPL(__imp__sub_83158F50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,7008
	ctx.r4.s64 = ctx.r11.s64 + 7008;
	// addi r3,r10,4752
	ctx.r3.s64 = ctx.r10.s64 + 4752;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158F68"))) PPC_WEAK_FUNC(sub_83158F68);
PPC_FUNC_IMPL(__imp__sub_83158F68) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,31652
	ctx.r4.s64 = ctx.r11.s64 + 31652;
	// addi r3,r10,9144
	ctx.r3.s64 = ctx.r10.s64 + 9144;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158F80"))) PPC_WEAK_FUNC(sub_83158F80);
PPC_FUNC_IMPL(__imp__sub_83158F80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-15864
	ctx.r4.s64 = ctx.r11.s64 + -15864;
	// addi r3,r10,5424
	ctx.r3.s64 = ctx.r10.s64 + 5424;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158F98"))) PPC_WEAK_FUNC(sub_83158F98);
PPC_FUNC_IMPL(__imp__sub_83158F98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,31644
	ctx.r4.s64 = ctx.r11.s64 + 31644;
	// addi r3,r10,4368
	ctx.r3.s64 = ctx.r10.s64 + 4368;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158FB0"))) PPC_WEAK_FUNC(sub_83158FB0);
PPC_FUNC_IMPL(__imp__sub_83158FB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,10484
	ctx.r4.s64 = ctx.r11.s64 + 10484;
	// addi r3,r10,8288
	ctx.r3.s64 = ctx.r10.s64 + 8288;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158FC8"))) PPC_WEAK_FUNC(sub_83158FC8);
PPC_FUNC_IMPL(__imp__sub_83158FC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,31628
	ctx.r4.s64 = ctx.r11.s64 + 31628;
	// addi r3,r10,4736
	ctx.r3.s64 = ctx.r10.s64 + 4736;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158FE0"))) PPC_WEAK_FUNC(sub_83158FE0);
PPC_FUNC_IMPL(__imp__sub_83158FE0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28288
	ctx.r4.s64 = ctx.r11.s64 + -28288;
	// addi r3,r10,8848
	ctx.r3.s64 = ctx.r10.s64 + 8848;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83158FF8"))) PPC_WEAK_FUNC(sub_83158FF8);
PPC_FUNC_IMPL(__imp__sub_83158FF8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,31576
	ctx.r4.s64 = ctx.r11.s64 + 31576;
	// addi r3,r10,4656
	ctx.r3.s64 = ctx.r10.s64 + 4656;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159010"))) PPC_WEAK_FUNC(sub_83159010);
PPC_FUNC_IMPL(__imp__sub_83159010) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,31568
	ctx.r4.s64 = ctx.r11.s64 + 31568;
	// addi r3,r10,5264
	ctx.r3.s64 = ctx.r10.s64 + 5264;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159028"))) PPC_WEAK_FUNC(sub_83159028);
PPC_FUNC_IMPL(__imp__sub_83159028) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,12984
	ctx.r4.s64 = ctx.r11.s64 + 12984;
	// addi r3,r10,4064
	ctx.r3.s64 = ctx.r10.s64 + 4064;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159040"))) PPC_WEAK_FUNC(sub_83159040);
PPC_FUNC_IMPL(__imp__sub_83159040) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29564
	ctx.r4.s64 = ctx.r11.s64 + -29564;
	// addi r3,r10,9256
	ctx.r3.s64 = ctx.r10.s64 + 9256;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159058"))) PPC_WEAK_FUNC(sub_83159058);
PPC_FUNC_IMPL(__imp__sub_83159058) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,13180
	ctx.r4.s64 = ctx.r11.s64 + 13180;
	// addi r3,r10,4048
	ctx.r3.s64 = ctx.r10.s64 + 4048;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159070"))) PPC_WEAK_FUNC(sub_83159070);
PPC_FUNC_IMPL(__imp__sub_83159070) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,7008
	ctx.r4.s64 = ctx.r11.s64 + 7008;
	// addi r3,r10,5024
	ctx.r3.s64 = ctx.r10.s64 + 5024;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159088"))) PPC_WEAK_FUNC(sub_83159088);
PPC_FUNC_IMPL(__imp__sub_83159088) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,31308
	ctx.r4.s64 = ctx.r11.s64 + 31308;
	// addi r3,r10,4384
	ctx.r3.s64 = ctx.r10.s64 + 4384;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831590A0"))) PPC_WEAK_FUNC(sub_831590A0);
PPC_FUNC_IMPL(__imp__sub_831590A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-10352
	ctx.r4.s64 = ctx.r11.s64 + -10352;
	// addi r3,r10,5216
	ctx.r3.s64 = ctx.r10.s64 + 5216;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831590B8"))) PPC_WEAK_FUNC(sub_831590B8);
PPC_FUNC_IMPL(__imp__sub_831590B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,31324
	ctx.r4.s64 = ctx.r11.s64 + 31324;
	// addi r3,r10,4624
	ctx.r3.s64 = ctx.r10.s64 + 4624;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831590D0"))) PPC_WEAK_FUNC(sub_831590D0);
PPC_FUNC_IMPL(__imp__sub_831590D0) {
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
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// lis r4,4660
	ctx.r4.s64 = 305397760;
	// addi r3,r11,5456
	ctx.r3.s64 = ctx.r11.s64 + 5456;
	// ori r4,r4,22136
	ctx.r4.u64 = ctx.r4.u64 | 22136;
	// bl 0x82bbccc0
	ctx.lr = 0x831590F0;
	sub_82BBCCC0(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,32432
	ctx.r3.s64 = ctx.r10.s64 + 32432;
	// bl 0x82ae4088
	ctx.lr = 0x831590FC;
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

__attribute__((alias("__imp__sub_8315910C"))) PPC_WEAK_FUNC(sub_8315910C);
PPC_FUNC_IMPL(__imp__sub_8315910C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159110"))) PPC_WEAK_FUNC(sub_83159110);
PPC_FUNC_IMPL(__imp__sub_83159110) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,17088
	ctx.r4.s64 = ctx.r11.s64 + 17088;
	// addi r3,r10,4336
	ctx.r3.s64 = ctx.r10.s64 + 4336;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159128"))) PPC_WEAK_FUNC(sub_83159128);
PPC_FUNC_IMPL(__imp__sub_83159128) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29944
	ctx.r4.s64 = ctx.r11.s64 + -29944;
	// addi r3,r10,8224
	ctx.r3.s64 = ctx.r10.s64 + 8224;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159140"))) PPC_WEAK_FUNC(sub_83159140);
PPC_FUNC_IMPL(__imp__sub_83159140) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,13180
	ctx.r4.s64 = ctx.r11.s64 + 13180;
	// addi r3,r10,3872
	ctx.r3.s64 = ctx.r10.s64 + 3872;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159158"))) PPC_WEAK_FUNC(sub_83159158);
PPC_FUNC_IMPL(__imp__sub_83159158) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28276
	ctx.r4.s64 = ctx.r11.s64 + -28276;
	// addi r3,r10,5248
	ctx.r3.s64 = ctx.r10.s64 + 5248;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159170"))) PPC_WEAK_FUNC(sub_83159170);
PPC_FUNC_IMPL(__imp__sub_83159170) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28260
	ctx.r4.s64 = ctx.r11.s64 + -28260;
	// addi r3,r10,8768
	ctx.r3.s64 = ctx.r10.s64 + 8768;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159188"))) PPC_WEAK_FUNC(sub_83159188);
PPC_FUNC_IMPL(__imp__sub_83159188) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-21880
	ctx.r4.s64 = ctx.r11.s64 + -21880;
	// addi r3,r10,4544
	ctx.r3.s64 = ctx.r10.s64 + 4544;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831591A0"))) PPC_WEAK_FUNC(sub_831591A0);
PPC_FUNC_IMPL(__imp__sub_831591A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,13180
	ctx.r4.s64 = ctx.r11.s64 + 13180;
	// addi r3,r10,5392
	ctx.r3.s64 = ctx.r10.s64 + 5392;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831591B8"))) PPC_WEAK_FUNC(sub_831591B8);
PPC_FUNC_IMPL(__imp__sub_831591B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,7008
	ctx.r4.s64 = ctx.r11.s64 + 7008;
	// addi r3,r10,8720
	ctx.r3.s64 = ctx.r10.s64 + 8720;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831591D0"))) PPC_WEAK_FUNC(sub_831591D0);
PPC_FUNC_IMPL(__imp__sub_831591D0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29764
	ctx.r4.s64 = ctx.r11.s64 + -29764;
	// addi r3,r10,4704
	ctx.r3.s64 = ctx.r10.s64 + 4704;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831591E8"))) PPC_WEAK_FUNC(sub_831591E8);
PPC_FUNC_IMPL(__imp__sub_831591E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29780
	ctx.r4.s64 = ctx.r11.s64 + -29780;
	// addi r3,r10,4272
	ctx.r3.s64 = ctx.r10.s64 + 4272;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159200"))) PPC_WEAK_FUNC(sub_83159200);
PPC_FUNC_IMPL(__imp__sub_83159200) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29796
	ctx.r4.s64 = ctx.r11.s64 + -29796;
	// addi r3,r10,4192
	ctx.r3.s64 = ctx.r10.s64 + 4192;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159218"))) PPC_WEAK_FUNC(sub_83159218);
PPC_FUNC_IMPL(__imp__sub_83159218) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,31592
	ctx.r4.s64 = ctx.r11.s64 + 31592;
	// addi r3,r10,4640
	ctx.r3.s64 = ctx.r10.s64 + 4640;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159230"))) PPC_WEAK_FUNC(sub_83159230);
PPC_FUNC_IMPL(__imp__sub_83159230) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29812
	ctx.r4.s64 = ctx.r11.s64 + -29812;
	// addi r3,r10,4208
	ctx.r3.s64 = ctx.r10.s64 + 4208;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159248"))) PPC_WEAK_FUNC(sub_83159248);
PPC_FUNC_IMPL(__imp__sub_83159248) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29824
	ctx.r4.s64 = ctx.r11.s64 + -29824;
	// addi r3,r10,4224
	ctx.r3.s64 = ctx.r10.s64 + 4224;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159260"))) PPC_WEAK_FUNC(sub_83159260);
PPC_FUNC_IMPL(__imp__sub_83159260) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29836
	ctx.r4.s64 = ctx.r11.s64 + -29836;
	// addi r3,r10,9128
	ctx.r3.s64 = ctx.r10.s64 + 9128;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159278"))) PPC_WEAK_FUNC(sub_83159278);
PPC_FUNC_IMPL(__imp__sub_83159278) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29852
	ctx.r4.s64 = ctx.r11.s64 + -29852;
	// addi r3,r10,4320
	ctx.r3.s64 = ctx.r10.s64 + 4320;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159290"))) PPC_WEAK_FUNC(sub_83159290);
PPC_FUNC_IMPL(__imp__sub_83159290) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28244
	ctx.r4.s64 = ctx.r11.s64 + -28244;
	// addi r3,r10,8624
	ctx.r3.s64 = ctx.r10.s64 + 8624;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831592A8"))) PPC_WEAK_FUNC(sub_831592A8);
PPC_FUNC_IMPL(__imp__sub_831592A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28232
	ctx.r4.s64 = ctx.r11.s64 + -28232;
	// addi r3,r10,8208
	ctx.r3.s64 = ctx.r10.s64 + 8208;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831592C0"))) PPC_WEAK_FUNC(sub_831592C0);
PPC_FUNC_IMPL(__imp__sub_831592C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,6404
	ctx.r4.s64 = ctx.r11.s64 + 6404;
	// addi r3,r10,8320
	ctx.r3.s64 = ctx.r10.s64 + 8320;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831592D8"))) PPC_WEAK_FUNC(sub_831592D8);
PPC_FUNC_IMPL(__imp__sub_831592D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-28224
	ctx.r4.s64 = ctx.r11.s64 + -28224;
	// addi r3,r10,4288
	ctx.r3.s64 = ctx.r10.s64 + 4288;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831592F0"))) PPC_WEAK_FUNC(sub_831592F0);
PPC_FUNC_IMPL(__imp__sub_831592F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29896
	ctx.r4.s64 = ctx.r11.s64 + -29896;
	// addi r3,r10,4720
	ctx.r3.s64 = ctx.r10.s64 + 4720;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159308"))) PPC_WEAK_FUNC(sub_83159308);
PPC_FUNC_IMPL(__imp__sub_83159308) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29908
	ctx.r4.s64 = ctx.r11.s64 + -29908;
	// addi r3,r10,9112
	ctx.r3.s64 = ctx.r10.s64 + 9112;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159320"))) PPC_WEAK_FUNC(sub_83159320);
PPC_FUNC_IMPL(__imp__sub_83159320) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29916
	ctx.r4.s64 = ctx.r11.s64 + -29916;
	// addi r3,r10,8736
	ctx.r3.s64 = ctx.r10.s64 + 8736;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159338"))) PPC_WEAK_FUNC(sub_83159338);
PPC_FUNC_IMPL(__imp__sub_83159338) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29928
	ctx.r4.s64 = ctx.r11.s64 + -29928;
	// addi r3,r10,9240
	ctx.r3.s64 = ctx.r10.s64 + 9240;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159350"))) PPC_WEAK_FUNC(sub_83159350);
PPC_FUNC_IMPL(__imp__sub_83159350) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-29940
	ctx.r4.s64 = ctx.r11.s64 + -29940;
	// addi r3,r10,4768
	ctx.r3.s64 = ctx.r10.s64 + 4768;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83159368"))) PPC_WEAK_FUNC(sub_83159368);
PPC_FUNC_IMPL(__imp__sub_83159368) {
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
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// addi r3,r11,4240
	ctx.r3.s64 = ctx.r11.s64 + 4240;
	// bl 0x82cf60b8
	ctx.lr = 0x83159380;
	sub_82CF60B8(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,32440
	ctx.r3.s64 = ctx.r10.s64 + 32440;
	// bl 0x82ae4088
	ctx.lr = 0x8315938C;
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

__attribute__((alias("__imp__sub_8315939C"))) PPC_WEAK_FUNC(sub_8315939C);
PPC_FUNC_IMPL(__imp__sub_8315939C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831593A0"))) PPC_WEAK_FUNC(sub_831593A0);
PPC_FUNC_IMPL(__imp__sub_831593A0) {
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
	// lis r31,-31945
	ctx.r31.s64 = -2093547520;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,8448
	ctx.r30.s64 = ctx.r31.s64 + 8448;
	// addi r4,r11,19292
	ctx.r4.s64 = ctx.r11.s64 + 19292;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x831593CC;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,28436
	ctx.r10.s64 = ctx.r10.s64 + 28436;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r10,8448(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8448, ctx.r10.u32);
	// addi r3,r9,32488
	ctx.r3.s64 = ctx.r9.s64 + 32488;
	// bl 0x82ae4088
	ctx.lr = 0x831593EC;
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

__attribute__((alias("__imp__sub_83159404"))) PPC_WEAK_FUNC(sub_83159404);
PPC_FUNC_IMPL(__imp__sub_83159404) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159408"))) PPC_WEAK_FUNC(sub_83159408);
PPC_FUNC_IMPL(__imp__sub_83159408) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// addi r7,r8,-21692
	ctx.r7.s64 = ctx.r8.s64 + -21692;
	// lwz r11,3596(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 3596);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,3596(r9)
	PPC_STORE_U32(ctx.r9.u32 + 3596, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83159428"))) PPC_WEAK_FUNC(sub_83159428);
PPC_FUNC_IMPL(__imp__sub_83159428) {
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
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,28080
	ctx.r4.s64 = ctx.r11.s64 + 28080;
	// addi r3,r10,9160
	ctx.r3.s64 = ctx.r10.s64 + 9160;
	// bl 0x82d33638
	ctx.lr = 0x83159448;
	sub_82D33638(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,32456
	ctx.r3.s64 = ctx.r9.s64 + 32456;
	// bl 0x82ae4088
	ctx.lr = 0x83159454;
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

__attribute__((alias("__imp__sub_83159464"))) PPC_WEAK_FUNC(sub_83159464);
PPC_FUNC_IMPL(__imp__sub_83159464) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159468"))) PPC_WEAK_FUNC(sub_83159468);
PPC_FUNC_IMPL(__imp__sub_83159468) {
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
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,28080
	ctx.r4.s64 = ctx.r11.s64 + 28080;
	// addi r3,r10,4448
	ctx.r3.s64 = ctx.r10.s64 + 4448;
	// bl 0x82d33638
	ctx.lr = 0x83159488;
	sub_82D33638(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,32472
	ctx.r3.s64 = ctx.r9.s64 + 32472;
	// bl 0x82ae4088
	ctx.lr = 0x83159494;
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

__attribute__((alias("__imp__sub_831594A4"))) PPC_WEAK_FUNC(sub_831594A4);
PPC_FUNC_IMPL(__imp__sub_831594A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831594A8"))) PPC_WEAK_FUNC(sub_831594A8);
PPC_FUNC_IMPL(__imp__sub_831594A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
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
	// addi r5,r11,11152
	ctx.r5.s64 = ctx.r11.s64 + 11152;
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

__attribute__((alias("__imp__sub_831594F0"))) PPC_WEAK_FUNC(sub_831594F0);
PPC_FUNC_IMPL(__imp__sub_831594F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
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
	// addi r5,r11,10720
	ctx.r5.s64 = ctx.r11.s64 + 10720;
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

__attribute__((alias("__imp__sub_83159538"))) PPC_WEAK_FUNC(sub_83159538);
PPC_FUNC_IMPL(__imp__sub_83159538) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,11168
	ctx.r8.s64 = ctx.r10.s64 + 11168;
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

__attribute__((alias("__imp__sub_83159558"))) PPC_WEAK_FUNC(sub_83159558);
PPC_FUNC_IMPL(__imp__sub_83159558) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,10800
	ctx.r8.s64 = ctx.r10.s64 + 10800;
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

__attribute__((alias("__imp__sub_83159578"))) PPC_WEAK_FUNC(sub_83159578);
PPC_FUNC_IMPL(__imp__sub_83159578) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,10320
	ctx.r8.s64 = ctx.r10.s64 + 10320;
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

__attribute__((alias("__imp__sub_83159598"))) PPC_WEAK_FUNC(sub_83159598);
PPC_FUNC_IMPL(__imp__sub_83159598) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,10928
	ctx.r8.s64 = ctx.r10.s64 + 10928;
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

__attribute__((alias("__imp__sub_831595B8"))) PPC_WEAK_FUNC(sub_831595B8);
PPC_FUNC_IMPL(__imp__sub_831595B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,10640
	ctx.r8.s64 = ctx.r10.s64 + 10640;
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

__attribute__((alias("__imp__sub_831595D8"))) PPC_WEAK_FUNC(sub_831595D8);
PPC_FUNC_IMPL(__imp__sub_831595D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,10336
	ctx.r8.s64 = ctx.r10.s64 + 10336;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831595F4"))) PPC_WEAK_FUNC(sub_831595F4);
PPC_FUNC_IMPL(__imp__sub_831595F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831595F8"))) PPC_WEAK_FUNC(sub_831595F8);
PPC_FUNC_IMPL(__imp__sub_831595F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,10864
	ctx.r8.s64 = ctx.r10.s64 + 10864;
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

__attribute__((alias("__imp__sub_83159618"))) PPC_WEAK_FUNC(sub_83159618);
PPC_FUNC_IMPL(__imp__sub_83159618) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,10224
	ctx.r8.s64 = ctx.r10.s64 + 10224;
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

__attribute__((alias("__imp__sub_83159638"))) PPC_WEAK_FUNC(sub_83159638);
PPC_FUNC_IMPL(__imp__sub_83159638) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-1712
	ctx.r9.s64 = ctx.r11.s64 + -1712;
	// addi r8,r10,10528
	ctx.r8.s64 = ctx.r10.s64 + 10528;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83159654"))) PPC_WEAK_FUNC(sub_83159654);
PPC_FUNC_IMPL(__imp__sub_83159654) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159658"))) PPC_WEAK_FUNC(sub_83159658);
PPC_FUNC_IMPL(__imp__sub_83159658) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,2047
	ctx.r10.s64 = 2047;
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,11328
	ctx.r8.s64 = ctx.r9.s64 + 11328;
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

__attribute__((alias("__imp__sub_8315967C"))) PPC_WEAK_FUNC(sub_8315967C);
PPC_FUNC_IMPL(__imp__sub_8315967C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159680"))) PPC_WEAK_FUNC(sub_83159680);
PPC_FUNC_IMPL(__imp__sub_83159680) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,1023
	ctx.r10.s64 = 1023;
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,10304
	ctx.r8.s64 = ctx.r9.s64 + 10304;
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

__attribute__((alias("__imp__sub_831596A4"))) PPC_WEAK_FUNC(sub_831596A4);
PPC_FUNC_IMPL(__imp__sub_831596A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831596A8"))) PPC_WEAK_FUNC(sub_831596A8);
PPC_FUNC_IMPL(__imp__sub_831596A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,10352
	ctx.r10.s64 = ctx.r11.s64 + 10352;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831596BC"))) PPC_WEAK_FUNC(sub_831596BC);
PPC_FUNC_IMPL(__imp__sub_831596BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831596C0"))) PPC_WEAK_FUNC(sub_831596C0);
PPC_FUNC_IMPL(__imp__sub_831596C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,10256
	ctx.r10.s64 = ctx.r11.s64 + 10256;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831596D4"))) PPC_WEAK_FUNC(sub_831596D4);
PPC_FUNC_IMPL(__imp__sub_831596D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831596D8"))) PPC_WEAK_FUNC(sub_831596D8);
PPC_FUNC_IMPL(__imp__sub_831596D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,21
	ctx.r10.s64 = 21;
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,10240
	ctx.r8.s64 = ctx.r9.s64 + 10240;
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

__attribute__((alias("__imp__sub_831596FC"))) PPC_WEAK_FUNC(sub_831596FC);
PPC_FUNC_IMPL(__imp__sub_831596FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159700"))) PPC_WEAK_FUNC(sub_83159700);
PPC_FUNC_IMPL(__imp__sub_83159700) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,22
	ctx.r10.s64 = 22;
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,10704
	ctx.r8.s64 = ctx.r9.s64 + 10704;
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

__attribute__((alias("__imp__sub_83159724"))) PPC_WEAK_FUNC(sub_83159724);
PPC_FUNC_IMPL(__imp__sub_83159724) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159728"))) PPC_WEAK_FUNC(sub_83159728);
PPC_FUNC_IMPL(__imp__sub_83159728) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,10992
	ctx.r8.s64 = ctx.r10.s64 + 10992;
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

__attribute__((alias("__imp__sub_83159748"))) PPC_WEAK_FUNC(sub_83159748);
PPC_FUNC_IMPL(__imp__sub_83159748) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,10784
	ctx.r8.s64 = ctx.r10.s64 + 10784;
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

__attribute__((alias("__imp__sub_83159768"))) PPC_WEAK_FUNC(sub_83159768);
PPC_FUNC_IMPL(__imp__sub_83159768) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,10272
	ctx.r8.s64 = ctx.r10.s64 + 10272;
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

__attribute__((alias("__imp__sub_83159788"))) PPC_WEAK_FUNC(sub_83159788);
PPC_FUNC_IMPL(__imp__sub_83159788) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,10288
	ctx.r8.s64 = ctx.r10.s64 + 10288;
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

__attribute__((alias("__imp__sub_831597A8"))) PPC_WEAK_FUNC(sub_831597A8);
PPC_FUNC_IMPL(__imp__sub_831597A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// li r10,0
	ctx.r10.s64 = 0;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,32632
	ctx.r3.s64 = ctx.r9.s64 + 32632;
	// stw r10,10520(r11)
	PPC_STORE_U32(ctx.r11.u32 + 10520, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831597C0"))) PPC_WEAK_FUNC(sub_831597C0);
PPC_FUNC_IMPL(__imp__sub_831597C0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r31,r11,-20536
	ctx.r31.s64 = ctx.r11.s64 + -20536;
	// addi r4,r10,15312
	ctx.r4.s64 = ctx.r10.s64 + 15312;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r31,20
	ctx.r3.s64 = ctx.r31.s64 + 20;
	// bl 0x82bbd8a8
	ctx.lr = 0x831597EC;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,32640
	ctx.r3.s64 = ctx.r9.s64 + 32640;
	// stw r11,8(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83159804;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83159818"))) PPC_WEAK_FUNC(sub_83159818);
PPC_FUNC_IMPL(__imp__sub_83159818) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32125
	ctx.r11.s64 = -2105344000;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,15880
	ctx.r9.s64 = ctx.r11.s64 + 15880;
	// lis r11,-32125
	ctx.r11.s64 = -2105344000;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,15880
	ctx.r31.s64 = ctx.r11.s64 + 15880;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x83159854;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-9536
	ctx.r4.s64 = ctx.r4.s64 + -9536;
	// bl 0x828588f8
	ctx.lr = 0x8315986C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_83159884"))) PPC_WEAK_FUNC(sub_83159884);
PPC_FUNC_IMPL(__imp__sub_83159884) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159888"))) PPC_WEAK_FUNC(sub_83159888);
PPC_FUNC_IMPL(__imp__sub_83159888) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32125
	ctx.r11.s64 = -2105344000;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,16112
	ctx.r9.s64 = ctx.r11.s64 + 16112;
	// lis r11,-32125
	ctx.r11.s64 = -2105344000;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,16112
	ctx.r31.s64 = ctx.r11.s64 + 16112;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x831598C4;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-9516
	ctx.r4.s64 = ctx.r4.s64 + -9516;
	// bl 0x828588f8
	ctx.lr = 0x831598DC;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_831598F4"))) PPC_WEAK_FUNC(sub_831598F4);
PPC_FUNC_IMPL(__imp__sub_831598F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831598F8"))) PPC_WEAK_FUNC(sub_831598F8);
PPC_FUNC_IMPL(__imp__sub_831598F8) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9480
	ctx.r4.s64 = ctx.r11.s64 + -9480;
	// addi r3,r10,11232
	ctx.r3.s64 = ctx.r10.s64 + 11232;
	// bl 0x8283f200
	ctx.lr = 0x83159918;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32456
	ctx.r3.s64 = ctx.r9.s64 + -32456;
	// bl 0x82ae4088
	ctx.lr = 0x83159924;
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

__attribute__((alias("__imp__sub_83159934"))) PPC_WEAK_FUNC(sub_83159934);
PPC_FUNC_IMPL(__imp__sub_83159934) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159938"))) PPC_WEAK_FUNC(sub_83159938);
PPC_FUNC_IMPL(__imp__sub_83159938) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9456
	ctx.r4.s64 = ctx.r11.s64 + -9456;
	// addi r3,r10,11008
	ctx.r3.s64 = ctx.r10.s64 + 11008;
	// bl 0x8283f200
	ctx.lr = 0x83159958;
	sub_8283F200(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,32680
	ctx.r3.s64 = ctx.r9.s64 + 32680;
	// bl 0x82ae4088
	ctx.lr = 0x83159964;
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

__attribute__((alias("__imp__sub_83159974"))) PPC_WEAK_FUNC(sub_83159974);
PPC_FUNC_IMPL(__imp__sub_83159974) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159978"))) PPC_WEAK_FUNC(sub_83159978);
PPC_FUNC_IMPL(__imp__sub_83159978) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9428
	ctx.r4.s64 = ctx.r11.s64 + -9428;
	// addi r3,r10,11056
	ctx.r3.s64 = ctx.r10.s64 + 11056;
	// bl 0x8283f200
	ctx.lr = 0x83159998;
	sub_8283F200(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,32704
	ctx.r3.s64 = ctx.r9.s64 + 32704;
	// bl 0x82ae4088
	ctx.lr = 0x831599A4;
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

__attribute__((alias("__imp__sub_831599B4"))) PPC_WEAK_FUNC(sub_831599B4);
PPC_FUNC_IMPL(__imp__sub_831599B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831599B8"))) PPC_WEAK_FUNC(sub_831599B8);
PPC_FUNC_IMPL(__imp__sub_831599B8) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9404
	ctx.r4.s64 = ctx.r11.s64 + -9404;
	// addi r3,r10,10656
	ctx.r3.s64 = ctx.r10.s64 + 10656;
	// bl 0x8283f200
	ctx.lr = 0x831599D8;
	sub_8283F200(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,32728
	ctx.r3.s64 = ctx.r9.s64 + 32728;
	// bl 0x82ae4088
	ctx.lr = 0x831599E4;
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

__attribute__((alias("__imp__sub_831599F4"))) PPC_WEAK_FUNC(sub_831599F4);
PPC_FUNC_IMPL(__imp__sub_831599F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831599F8"))) PPC_WEAK_FUNC(sub_831599F8);
PPC_FUNC_IMPL(__imp__sub_831599F8) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9380
	ctx.r4.s64 = ctx.r11.s64 + -9380;
	// addi r3,r10,10592
	ctx.r3.s64 = ctx.r10.s64 + 10592;
	// bl 0x8283f200
	ctx.lr = 0x83159A18;
	sub_8283F200(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,32752
	ctx.r3.s64 = ctx.r9.s64 + 32752;
	// bl 0x82ae4088
	ctx.lr = 0x83159A24;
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

__attribute__((alias("__imp__sub_83159A34"))) PPC_WEAK_FUNC(sub_83159A34);
PPC_FUNC_IMPL(__imp__sub_83159A34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159A38"))) PPC_WEAK_FUNC(sub_83159A38);
PPC_FUNC_IMPL(__imp__sub_83159A38) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9356
	ctx.r4.s64 = ctx.r11.s64 + -9356;
	// addi r3,r10,10368
	ctx.r3.s64 = ctx.r10.s64 + 10368;
	// bl 0x8283f200
	ctx.lr = 0x83159A58;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32760
	ctx.r3.s64 = ctx.r9.s64 + -32760;
	// bl 0x82ae4088
	ctx.lr = 0x83159A64;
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

__attribute__((alias("__imp__sub_83159A74"))) PPC_WEAK_FUNC(sub_83159A74);
PPC_FUNC_IMPL(__imp__sub_83159A74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159A78"))) PPC_WEAK_FUNC(sub_83159A78);
PPC_FUNC_IMPL(__imp__sub_83159A78) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9336
	ctx.r4.s64 = ctx.r11.s64 + -9336;
	// addi r3,r10,10944
	ctx.r3.s64 = ctx.r10.s64 + 10944;
	// bl 0x8283f200
	ctx.lr = 0x83159A98;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32736
	ctx.r3.s64 = ctx.r9.s64 + -32736;
	// bl 0x82ae4088
	ctx.lr = 0x83159AA4;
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

__attribute__((alias("__imp__sub_83159AB4"))) PPC_WEAK_FUNC(sub_83159AB4);
PPC_FUNC_IMPL(__imp__sub_83159AB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159AB8"))) PPC_WEAK_FUNC(sub_83159AB8);
PPC_FUNC_IMPL(__imp__sub_83159AB8) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9308
	ctx.r4.s64 = ctx.r11.s64 + -9308;
	// addi r3,r10,11280
	ctx.r3.s64 = ctx.r10.s64 + 11280;
	// bl 0x8283f200
	ctx.lr = 0x83159AD8;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32712
	ctx.r3.s64 = ctx.r9.s64 + -32712;
	// bl 0x82ae4088
	ctx.lr = 0x83159AE4;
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

__attribute__((alias("__imp__sub_83159AF4"))) PPC_WEAK_FUNC(sub_83159AF4);
PPC_FUNC_IMPL(__imp__sub_83159AF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159AF8"))) PPC_WEAK_FUNC(sub_83159AF8);
PPC_FUNC_IMPL(__imp__sub_83159AF8) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9284
	ctx.r4.s64 = ctx.r11.s64 + -9284;
	// addi r3,r10,10736
	ctx.r3.s64 = ctx.r10.s64 + 10736;
	// bl 0x8283f200
	ctx.lr = 0x83159B18;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32688
	ctx.r3.s64 = ctx.r9.s64 + -32688;
	// bl 0x82ae4088
	ctx.lr = 0x83159B24;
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

__attribute__((alias("__imp__sub_83159B34"))) PPC_WEAK_FUNC(sub_83159B34);
PPC_FUNC_IMPL(__imp__sub_83159B34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159B38"))) PPC_WEAK_FUNC(sub_83159B38);
PPC_FUNC_IMPL(__imp__sub_83159B38) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9260
	ctx.r4.s64 = ctx.r11.s64 + -9260;
	// addi r3,r10,10816
	ctx.r3.s64 = ctx.r10.s64 + 10816;
	// bl 0x8283f200
	ctx.lr = 0x83159B58;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32664
	ctx.r3.s64 = ctx.r9.s64 + -32664;
	// bl 0x82ae4088
	ctx.lr = 0x83159B64;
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

__attribute__((alias("__imp__sub_83159B74"))) PPC_WEAK_FUNC(sub_83159B74);
PPC_FUNC_IMPL(__imp__sub_83159B74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159B78"))) PPC_WEAK_FUNC(sub_83159B78);
PPC_FUNC_IMPL(__imp__sub_83159B78) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9236
	ctx.r4.s64 = ctx.r11.s64 + -9236;
	// addi r3,r10,10880
	ctx.r3.s64 = ctx.r10.s64 + 10880;
	// bl 0x8283f200
	ctx.lr = 0x83159B98;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32640
	ctx.r3.s64 = ctx.r9.s64 + -32640;
	// bl 0x82ae4088
	ctx.lr = 0x83159BA4;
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

__attribute__((alias("__imp__sub_83159BB4"))) PPC_WEAK_FUNC(sub_83159BB4);
PPC_FUNC_IMPL(__imp__sub_83159BB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159BB8"))) PPC_WEAK_FUNC(sub_83159BB8);
PPC_FUNC_IMPL(__imp__sub_83159BB8) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9212
	ctx.r4.s64 = ctx.r11.s64 + -9212;
	// addi r3,r10,11184
	ctx.r3.s64 = ctx.r10.s64 + 11184;
	// bl 0x8283f200
	ctx.lr = 0x83159BD8;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32616
	ctx.r3.s64 = ctx.r9.s64 + -32616;
	// bl 0x82ae4088
	ctx.lr = 0x83159BE4;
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

__attribute__((alias("__imp__sub_83159BF4"))) PPC_WEAK_FUNC(sub_83159BF4);
PPC_FUNC_IMPL(__imp__sub_83159BF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159BF8"))) PPC_WEAK_FUNC(sub_83159BF8);
PPC_FUNC_IMPL(__imp__sub_83159BF8) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9188
	ctx.r4.s64 = ctx.r11.s64 + -9188;
	// addi r3,r10,10468
	ctx.r3.s64 = ctx.r10.s64 + 10468;
	// bl 0x8283f200
	ctx.lr = 0x83159C18;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32592
	ctx.r3.s64 = ctx.r9.s64 + -32592;
	// bl 0x82ae4088
	ctx.lr = 0x83159C24;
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

__attribute__((alias("__imp__sub_83159C34"))) PPC_WEAK_FUNC(sub_83159C34);
PPC_FUNC_IMPL(__imp__sub_83159C34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159C38"))) PPC_WEAK_FUNC(sub_83159C38);
PPC_FUNC_IMPL(__imp__sub_83159C38) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9164
	ctx.r4.s64 = ctx.r11.s64 + -9164;
	// addi r3,r10,10544
	ctx.r3.s64 = ctx.r10.s64 + 10544;
	// bl 0x8283f200
	ctx.lr = 0x83159C58;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32568
	ctx.r3.s64 = ctx.r9.s64 + -32568;
	// bl 0x82ae4088
	ctx.lr = 0x83159C64;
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

__attribute__((alias("__imp__sub_83159C74"))) PPC_WEAK_FUNC(sub_83159C74);
PPC_FUNC_IMPL(__imp__sub_83159C74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159C78"))) PPC_WEAK_FUNC(sub_83159C78);
PPC_FUNC_IMPL(__imp__sub_83159C78) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9148
	ctx.r4.s64 = ctx.r11.s64 + -9148;
	// addi r3,r10,11104
	ctx.r3.s64 = ctx.r10.s64 + 11104;
	// bl 0x8283f200
	ctx.lr = 0x83159C98;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32544
	ctx.r3.s64 = ctx.r9.s64 + -32544;
	// bl 0x82ae4088
	ctx.lr = 0x83159CA4;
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

__attribute__((alias("__imp__sub_83159CB4"))) PPC_WEAK_FUNC(sub_83159CB4);
PPC_FUNC_IMPL(__imp__sub_83159CB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159CB8"))) PPC_WEAK_FUNC(sub_83159CB8);
PPC_FUNC_IMPL(__imp__sub_83159CB8) {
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
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-9136
	ctx.r4.s64 = ctx.r11.s64 + -9136;
	// addi r3,r10,10416
	ctx.r3.s64 = ctx.r10.s64 + 10416;
	// bl 0x8283f200
	ctx.lr = 0x83159CD8;
	sub_8283F200(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-32520
	ctx.r3.s64 = ctx.r9.s64 + -32520;
	// bl 0x82ae4088
	ctx.lr = 0x83159CE4;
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

__attribute__((alias("__imp__sub_83159CF4"))) PPC_WEAK_FUNC(sub_83159CF4);
PPC_FUNC_IMPL(__imp__sub_83159CF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159CF8"))) PPC_WEAK_FUNC(sub_83159CF8);
PPC_FUNC_IMPL(__imp__sub_83159CF8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r31,r11,-20304
	ctx.r31.s64 = ctx.r11.s64 + -20304;
	// addi r4,r10,15312
	ctx.r4.s64 = ctx.r10.s64 + 15312;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r31,20
	ctx.r3.s64 = ctx.r31.s64 + 20;
	// bl 0x82bbd8a8
	ctx.lr = 0x83159D24;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,-32496
	ctx.r3.s64 = ctx.r9.s64 + -32496;
	// stw r11,8(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83159D3C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83159D50"))) PPC_WEAK_FUNC(sub_83159D50);
PPC_FUNC_IMPL(__imp__sub_83159D50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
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
	// addi r5,r11,12160
	ctx.r5.s64 = ctx.r11.s64 + 12160;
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

__attribute__((alias("__imp__sub_83159D98"))) PPC_WEAK_FUNC(sub_83159D98);
PPC_FUNC_IMPL(__imp__sub_83159D98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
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
	// addi r5,r11,11696
	ctx.r5.s64 = ctx.r11.s64 + 11696;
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

__attribute__((alias("__imp__sub_83159DE0"))) PPC_WEAK_FUNC(sub_83159DE0);
PPC_FUNC_IMPL(__imp__sub_83159DE0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,12176
	ctx.r8.s64 = ctx.r10.s64 + 12176;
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

__attribute__((alias("__imp__sub_83159E00"))) PPC_WEAK_FUNC(sub_83159E00);
PPC_FUNC_IMPL(__imp__sub_83159E00) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,11728
	ctx.r8.s64 = ctx.r10.s64 + 11728;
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

__attribute__((alias("__imp__sub_83159E20"))) PPC_WEAK_FUNC(sub_83159E20);
PPC_FUNC_IMPL(__imp__sub_83159E20) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,11584
	ctx.r8.s64 = ctx.r10.s64 + 11584;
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

__attribute__((alias("__imp__sub_83159E40"))) PPC_WEAK_FUNC(sub_83159E40);
PPC_FUNC_IMPL(__imp__sub_83159E40) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,11760
	ctx.r8.s64 = ctx.r10.s64 + 11760;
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

__attribute__((alias("__imp__sub_83159E60"))) PPC_WEAK_FUNC(sub_83159E60);
PPC_FUNC_IMPL(__imp__sub_83159E60) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,11648
	ctx.r8.s64 = ctx.r10.s64 + 11648;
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

__attribute__((alias("__imp__sub_83159E80"))) PPC_WEAK_FUNC(sub_83159E80);
PPC_FUNC_IMPL(__imp__sub_83159E80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,11600
	ctx.r8.s64 = ctx.r10.s64 + 11600;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83159E9C"))) PPC_WEAK_FUNC(sub_83159E9C);
PPC_FUNC_IMPL(__imp__sub_83159E9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159EA0"))) PPC_WEAK_FUNC(sub_83159EA0);
PPC_FUNC_IMPL(__imp__sub_83159EA0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,11744
	ctx.r8.s64 = ctx.r10.s64 + 11744;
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

__attribute__((alias("__imp__sub_83159EC0"))) PPC_WEAK_FUNC(sub_83159EC0);
PPC_FUNC_IMPL(__imp__sub_83159EC0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,11488
	ctx.r8.s64 = ctx.r10.s64 + 11488;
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

__attribute__((alias("__imp__sub_83159EE0"))) PPC_WEAK_FUNC(sub_83159EE0);
PPC_FUNC_IMPL(__imp__sub_83159EE0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,2047
	ctx.r10.s64 = 2047;
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,12192
	ctx.r8.s64 = ctx.r9.s64 + 12192;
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

__attribute__((alias("__imp__sub_83159F04"))) PPC_WEAK_FUNC(sub_83159F04);
PPC_FUNC_IMPL(__imp__sub_83159F04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159F08"))) PPC_WEAK_FUNC(sub_83159F08);
PPC_FUNC_IMPL(__imp__sub_83159F08) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,1023
	ctx.r10.s64 = 1023;
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,11568
	ctx.r8.s64 = ctx.r9.s64 + 11568;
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

__attribute__((alias("__imp__sub_83159F2C"))) PPC_WEAK_FUNC(sub_83159F2C);
PPC_FUNC_IMPL(__imp__sub_83159F2C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159F30"))) PPC_WEAK_FUNC(sub_83159F30);
PPC_FUNC_IMPL(__imp__sub_83159F30) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,11616
	ctx.r10.s64 = ctx.r11.s64 + 11616;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83159F44"))) PPC_WEAK_FUNC(sub_83159F44);
PPC_FUNC_IMPL(__imp__sub_83159F44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159F48"))) PPC_WEAK_FUNC(sub_83159F48);
PPC_FUNC_IMPL(__imp__sub_83159F48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,11520
	ctx.r10.s64 = ctx.r11.s64 + 11520;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83159F5C"))) PPC_WEAK_FUNC(sub_83159F5C);
PPC_FUNC_IMPL(__imp__sub_83159F5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159F60"))) PPC_WEAK_FUNC(sub_83159F60);
PPC_FUNC_IMPL(__imp__sub_83159F60) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,21
	ctx.r10.s64 = 21;
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,11504
	ctx.r8.s64 = ctx.r9.s64 + 11504;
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

__attribute__((alias("__imp__sub_83159F84"))) PPC_WEAK_FUNC(sub_83159F84);
PPC_FUNC_IMPL(__imp__sub_83159F84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159F88"))) PPC_WEAK_FUNC(sub_83159F88);
PPC_FUNC_IMPL(__imp__sub_83159F88) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,22
	ctx.r10.s64 = 22;
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,11680
	ctx.r8.s64 = ctx.r9.s64 + 11680;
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

__attribute__((alias("__imp__sub_83159FAC"))) PPC_WEAK_FUNC(sub_83159FAC);
PPC_FUNC_IMPL(__imp__sub_83159FAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83159FB0"))) PPC_WEAK_FUNC(sub_83159FB0);
PPC_FUNC_IMPL(__imp__sub_83159FB0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,11776
	ctx.r8.s64 = ctx.r10.s64 + 11776;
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

__attribute__((alias("__imp__sub_83159FD0"))) PPC_WEAK_FUNC(sub_83159FD0);
PPC_FUNC_IMPL(__imp__sub_83159FD0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,11712
	ctx.r8.s64 = ctx.r10.s64 + 11712;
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

__attribute__((alias("__imp__sub_83159FF0"))) PPC_WEAK_FUNC(sub_83159FF0);
PPC_FUNC_IMPL(__imp__sub_83159FF0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,11536
	ctx.r8.s64 = ctx.r10.s64 + 11536;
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

__attribute__((alias("__imp__sub_8315A010"))) PPC_WEAK_FUNC(sub_8315A010);
PPC_FUNC_IMPL(__imp__sub_8315A010) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,11552
	ctx.r8.s64 = ctx.r10.s64 + 11552;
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

__attribute__((alias("__imp__sub_8315A030"))) PPC_WEAK_FUNC(sub_8315A030);
PPC_FUNC_IMPL(__imp__sub_8315A030) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31957
	ctx.r10.s64 = -2094333952;
	// addi r9,r10,-19680
	ctx.r9.s64 = ctx.r10.s64 + -19680;
	// lwz r11,-27784(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -27784);
	// stw r11,12(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315A048"))) PPC_WEAK_FUNC(sub_8315A048);
PPC_FUNC_IMPL(__imp__sub_8315A048) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// lis r10,-32122
	ctx.r10.s64 = -2105147392;
	// addi r9,r11,-29336
	ctx.r9.s64 = ctx.r11.s64 + -29336;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,4440
	ctx.r6.s64 = ctx.r10.s64 + 4440;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-29336
	ctx.r31.s64 = ctx.r11.s64 + -29336;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x8286bf30
	ctx.lr = 0x8315A084;
	sub_8286BF30(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-7904
	ctx.r4.s64 = ctx.r4.s64 + -7904;
	// bl 0x828588f8
	ctx.lr = 0x8315A09C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A0B4"))) PPC_WEAK_FUNC(sub_8315A0B4);
PPC_FUNC_IMPL(__imp__sub_8315A0B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A0B8"))) PPC_WEAK_FUNC(sub_8315A0B8);
PPC_FUNC_IMPL(__imp__sub_8315A0B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// lis r10,-32122
	ctx.r10.s64 = -2105147392;
	// addi r9,r11,-29216
	ctx.r9.s64 = ctx.r11.s64 + -29216;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,4440
	ctx.r6.s64 = ctx.r10.s64 + 4440;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-29216
	ctx.r31.s64 = ctx.r11.s64 + -29216;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x8286bf30
	ctx.lr = 0x8315A0F4;
	sub_8286BF30(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-7944
	ctx.r4.s64 = ctx.r4.s64 + -7944;
	// bl 0x828588f8
	ctx.lr = 0x8315A10C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A124"))) PPC_WEAK_FUNC(sub_8315A124);
PPC_FUNC_IMPL(__imp__sub_8315A124) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A128"))) PPC_WEAK_FUNC(sub_8315A128);
PPC_FUNC_IMPL(__imp__sub_8315A128) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// lis r10,-32122
	ctx.r10.s64 = -2105147392;
	// addi r9,r11,-29096
	ctx.r9.s64 = ctx.r11.s64 + -29096;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,4440
	ctx.r6.s64 = ctx.r10.s64 + 4440;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-29096
	ctx.r31.s64 = ctx.r11.s64 + -29096;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x8286bf30
	ctx.lr = 0x8315A164;
	sub_8286BF30(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-7920
	ctx.r4.s64 = ctx.r4.s64 + -7920;
	// bl 0x828588f8
	ctx.lr = 0x8315A17C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A194"))) PPC_WEAK_FUNC(sub_8315A194);
PPC_FUNC_IMPL(__imp__sub_8315A194) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A198"))) PPC_WEAK_FUNC(sub_8315A198);
PPC_FUNC_IMPL(__imp__sub_8315A198) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// lis r10,-32122
	ctx.r10.s64 = -2105147392;
	// addi r9,r11,-28760
	ctx.r9.s64 = ctx.r11.s64 + -28760;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,4440
	ctx.r6.s64 = ctx.r10.s64 + 4440;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-28760
	ctx.r31.s64 = ctx.r11.s64 + -28760;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x8286bf30
	ctx.lr = 0x8315A1D4;
	sub_8286BF30(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-7964
	ctx.r4.s64 = ctx.r4.s64 + -7964;
	// bl 0x828588f8
	ctx.lr = 0x8315A1EC;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A204"))) PPC_WEAK_FUNC(sub_8315A204);
PPC_FUNC_IMPL(__imp__sub_8315A204) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A208"))) PPC_WEAK_FUNC(sub_8315A208);
PPC_FUNC_IMPL(__imp__sub_8315A208) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-16712
	ctx.r9.s64 = ctx.r11.s64 + -16712;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-16712
	ctx.r31.s64 = ctx.r11.s64 + -16712;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A244;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8028
	ctx.r4.s64 = ctx.r4.s64 + -8028;
	// bl 0x828588f8
	ctx.lr = 0x8315A25C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A274"))) PPC_WEAK_FUNC(sub_8315A274);
PPC_FUNC_IMPL(__imp__sub_8315A274) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A278"))) PPC_WEAK_FUNC(sub_8315A278);
PPC_FUNC_IMPL(__imp__sub_8315A278) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-19912
	ctx.r9.s64 = ctx.r11.s64 + -19912;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-19912
	ctx.r31.s64 = ctx.r11.s64 + -19912;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A2B4;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8288
	ctx.r4.s64 = ctx.r4.s64 + -8288;
	// bl 0x828588f8
	ctx.lr = 0x8315A2CC;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A2E4"))) PPC_WEAK_FUNC(sub_8315A2E4);
PPC_FUNC_IMPL(__imp__sub_8315A2E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A2E8"))) PPC_WEAK_FUNC(sub_8315A2E8);
PPC_FUNC_IMPL(__imp__sub_8315A2E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-22848
	ctx.r9.s64 = ctx.r11.s64 + -22848;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-22848
	ctx.r31.s64 = ctx.r11.s64 + -22848;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A324;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8608
	ctx.r4.s64 = ctx.r4.s64 + -8608;
	// bl 0x828588f8
	ctx.lr = 0x8315A33C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A354"))) PPC_WEAK_FUNC(sub_8315A354);
PPC_FUNC_IMPL(__imp__sub_8315A354) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A358"))) PPC_WEAK_FUNC(sub_8315A358);
PPC_FUNC_IMPL(__imp__sub_8315A358) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-19752
	ctx.r9.s64 = ctx.r11.s64 + -19752;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-19752
	ctx.r31.s64 = ctx.r11.s64 + -19752;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A394;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8168
	ctx.r4.s64 = ctx.r4.s64 + -8168;
	// bl 0x828588f8
	ctx.lr = 0x8315A3AC;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A3C4"))) PPC_WEAK_FUNC(sub_8315A3C4);
PPC_FUNC_IMPL(__imp__sub_8315A3C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A3C8"))) PPC_WEAK_FUNC(sub_8315A3C8);
PPC_FUNC_IMPL(__imp__sub_8315A3C8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-10752
	ctx.r9.s64 = ctx.r11.s64 + -10752;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-10752
	ctx.r31.s64 = ctx.r11.s64 + -10752;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A404;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8244
	ctx.r4.s64 = ctx.r4.s64 + -8244;
	// bl 0x828588f8
	ctx.lr = 0x8315A41C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A434"))) PPC_WEAK_FUNC(sub_8315A434);
PPC_FUNC_IMPL(__imp__sub_8315A434) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A438"))) PPC_WEAK_FUNC(sub_8315A438);
PPC_FUNC_IMPL(__imp__sub_8315A438) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-10616
	ctx.r9.s64 = ctx.r11.s64 + -10616;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-10616
	ctx.r31.s64 = ctx.r11.s64 + -10616;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A474;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8116
	ctx.r4.s64 = ctx.r4.s64 + -8116;
	// bl 0x828588f8
	ctx.lr = 0x8315A48C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A4A4"))) PPC_WEAK_FUNC(sub_8315A4A4);
PPC_FUNC_IMPL(__imp__sub_8315A4A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A4A8"))) PPC_WEAK_FUNC(sub_8315A4A8);
PPC_FUNC_IMPL(__imp__sub_8315A4A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-18024
	ctx.r9.s64 = ctx.r11.s64 + -18024;
	// lis r11,-32121
	ctx.r11.s64 = -2105081856;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-18024
	ctx.r31.s64 = ctx.r11.s64 + -18024;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A4E4;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8208
	ctx.r4.s64 = ctx.r4.s64 + -8208;
	// bl 0x828588f8
	ctx.lr = 0x8315A4FC;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A514"))) PPC_WEAK_FUNC(sub_8315A514);
PPC_FUNC_IMPL(__imp__sub_8315A514) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A518"))) PPC_WEAK_FUNC(sub_8315A518);
PPC_FUNC_IMPL(__imp__sub_8315A518) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-10368
	ctx.r9.s64 = ctx.r11.s64 + -10368;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-10368
	ctx.r31.s64 = ctx.r11.s64 + -10368;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A554;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8268
	ctx.r4.s64 = ctx.r4.s64 + -8268;
	// bl 0x828588f8
	ctx.lr = 0x8315A56C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A584"))) PPC_WEAK_FUNC(sub_8315A584);
PPC_FUNC_IMPL(__imp__sub_8315A584) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A588"))) PPC_WEAK_FUNC(sub_8315A588);
PPC_FUNC_IMPL(__imp__sub_8315A588) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,14224
	ctx.r9.s64 = ctx.r11.s64 + 14224;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,14224
	ctx.r31.s64 = ctx.r11.s64 + 14224;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A5C4;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8136
	ctx.r4.s64 = ctx.r4.s64 + -8136;
	// bl 0x828588f8
	ctx.lr = 0x8315A5DC;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A5F4"))) PPC_WEAK_FUNC(sub_8315A5F4);
PPC_FUNC_IMPL(__imp__sub_8315A5F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A5F8"))) PPC_WEAK_FUNC(sub_8315A5F8);
PPC_FUNC_IMPL(__imp__sub_8315A5F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-9712
	ctx.r9.s64 = ctx.r11.s64 + -9712;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-9712
	ctx.r31.s64 = ctx.r11.s64 + -9712;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A634;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8188
	ctx.r4.s64 = ctx.r4.s64 + -8188;
	// bl 0x828588f8
	ctx.lr = 0x8315A64C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A664"))) PPC_WEAK_FUNC(sub_8315A664);
PPC_FUNC_IMPL(__imp__sub_8315A664) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A668"))) PPC_WEAK_FUNC(sub_8315A668);
PPC_FUNC_IMPL(__imp__sub_8315A668) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-9152
	ctx.r9.s64 = ctx.r11.s64 + -9152;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-9152
	ctx.r31.s64 = ctx.r11.s64 + -9152;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A6A4;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8048
	ctx.r4.s64 = ctx.r4.s64 + -8048;
	// bl 0x828588f8
	ctx.lr = 0x8315A6BC;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A6D4"))) PPC_WEAK_FUNC(sub_8315A6D4);
PPC_FUNC_IMPL(__imp__sub_8315A6D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A6D8"))) PPC_WEAK_FUNC(sub_8315A6D8);
PPC_FUNC_IMPL(__imp__sub_8315A6D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-8472
	ctx.r9.s64 = ctx.r11.s64 + -8472;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-8472
	ctx.r31.s64 = ctx.r11.s64 + -8472;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A714;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8068
	ctx.r4.s64 = ctx.r4.s64 + -8068;
	// bl 0x828588f8
	ctx.lr = 0x8315A72C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A744"))) PPC_WEAK_FUNC(sub_8315A744);
PPC_FUNC_IMPL(__imp__sub_8315A744) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A748"))) PPC_WEAK_FUNC(sub_8315A748);
PPC_FUNC_IMPL(__imp__sub_8315A748) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-8112
	ctx.r9.s64 = ctx.r11.s64 + -8112;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-8112
	ctx.r31.s64 = ctx.r11.s64 + -8112;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A784;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8096
	ctx.r4.s64 = ctx.r4.s64 + -8096;
	// bl 0x828588f8
	ctx.lr = 0x8315A79C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A7B4"))) PPC_WEAK_FUNC(sub_8315A7B4);
PPC_FUNC_IMPL(__imp__sub_8315A7B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A7B8"))) PPC_WEAK_FUNC(sub_8315A7B8);
PPC_FUNC_IMPL(__imp__sub_8315A7B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-7968
	ctx.r9.s64 = ctx.r11.s64 + -7968;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-7968
	ctx.r31.s64 = ctx.r11.s64 + -7968;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A7F4;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8340
	ctx.r4.s64 = ctx.r4.s64 + -8340;
	// bl 0x828588f8
	ctx.lr = 0x8315A80C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A824"))) PPC_WEAK_FUNC(sub_8315A824);
PPC_FUNC_IMPL(__imp__sub_8315A824) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A828"))) PPC_WEAK_FUNC(sub_8315A828);
PPC_FUNC_IMPL(__imp__sub_8315A828) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-7840
	ctx.r9.s64 = ctx.r11.s64 + -7840;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-7840
	ctx.r31.s64 = ctx.r11.s64 + -7840;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A864;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8312
	ctx.r4.s64 = ctx.r4.s64 + -8312;
	// bl 0x828588f8
	ctx.lr = 0x8315A87C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A894"))) PPC_WEAK_FUNC(sub_8315A894);
PPC_FUNC_IMPL(__imp__sub_8315A894) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A898"))) PPC_WEAK_FUNC(sub_8315A898);
PPC_FUNC_IMPL(__imp__sub_8315A898) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-7616
	ctx.r9.s64 = ctx.r11.s64 + -7616;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-7616
	ctx.r31.s64 = ctx.r11.s64 + -7616;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A8D4;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8376
	ctx.r4.s64 = ctx.r4.s64 + -8376;
	// bl 0x828588f8
	ctx.lr = 0x8315A8EC;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A904"))) PPC_WEAK_FUNC(sub_8315A904);
PPC_FUNC_IMPL(__imp__sub_8315A904) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A908"))) PPC_WEAK_FUNC(sub_8315A908);
PPC_FUNC_IMPL(__imp__sub_8315A908) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-7488
	ctx.r9.s64 = ctx.r11.s64 + -7488;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-7488
	ctx.r31.s64 = ctx.r11.s64 + -7488;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A944;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8404
	ctx.r4.s64 = ctx.r4.s64 + -8404;
	// bl 0x828588f8
	ctx.lr = 0x8315A95C;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A974"))) PPC_WEAK_FUNC(sub_8315A974);
PPC_FUNC_IMPL(__imp__sub_8315A974) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315A978"))) PPC_WEAK_FUNC(sub_8315A978);
PPC_FUNC_IMPL(__imp__sub_8315A978) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-7304
	ctx.r9.s64 = ctx.r11.s64 + -7304;
	// lis r11,-32122
	ctx.r11.s64 = -2105147392;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-7304
	ctx.r31.s64 = ctx.r11.s64 + -7304;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x82858c08
	ctx.lr = 0x8315A9B4;
	sub_82858C08(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-8432
	ctx.r4.s64 = ctx.r4.s64 + -8432;
	// bl 0x828588f8
	ctx.lr = 0x8315A9CC;
	sub_828588F8(ctx, base);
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

__attribute__((alias("__imp__sub_8315A9E4"))) PPC_WEAK_FUNC(sub_8315A9E4);
PPC_FUNC_IMPL(__imp__sub_8315A9E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

