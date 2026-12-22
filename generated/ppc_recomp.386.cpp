#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_831657C4"))) PPC_WEAK_FUNC(sub_831657C4);
PPC_FUNC_IMPL(__imp__sub_831657C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831657C8"))) PPC_WEAK_FUNC(sub_831657C8);
PPC_FUNC_IMPL(__imp__sub_831657C8) {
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
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r4,r11,12416
	ctx.r4.s64 = ctx.r11.s64 + 12416;
	// addi r3,r10,21392
	ctx.r3.s64 = ctx.r10.s64 + 21392;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831657FC;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-26936
	ctx.r3.s64 = ctx.r9.s64 + -26936;
	// bl 0x82ae4088
	ctx.lr = 0x83165808;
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

__attribute__((alias("__imp__sub_83165818"))) PPC_WEAK_FUNC(sub_83165818);
PPC_FUNC_IMPL(__imp__sub_83165818) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,12436
	ctx.r4.s64 = ctx.r9.s64 + 12436;
	// addi r3,r8,26160
	ctx.r3.s64 = ctx.r8.s64 + 26160;
	// addi r6,r11,23408
	ctx.r6.s64 = ctx.r11.s64 + 23408;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,6024
	ctx.r5.s64 = ctx.r10.s64 + 6024;
	// bl 0x82d336b8
	ctx.lr = 0x83165854;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26920
	ctx.r3.s64 = ctx.r7.s64 + -26920;
	// bl 0x82ae4088
	ctx.lr = 0x83165860;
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

__attribute__((alias("__imp__sub_83165870"))) PPC_WEAK_FUNC(sub_83165870);
PPC_FUNC_IMPL(__imp__sub_83165870) {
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
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r4,r11,12452
	ctx.r4.s64 = ctx.r11.s64 + 12452;
	// addi r3,r10,20992
	ctx.r3.s64 = ctx.r10.s64 + 20992;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831658A4;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-26904
	ctx.r3.s64 = ctx.r9.s64 + -26904;
	// bl 0x82ae4088
	ctx.lr = 0x831658B0;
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

__attribute__((alias("__imp__sub_831658C0"))) PPC_WEAK_FUNC(sub_831658C0);
PPC_FUNC_IMPL(__imp__sub_831658C0) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,12472
	ctx.r4.s64 = ctx.r9.s64 + 12472;
	// addi r3,r8,25344
	ctx.r3.s64 = ctx.r8.s64 + 25344;
	// addi r6,r11,23408
	ctx.r6.s64 = ctx.r11.s64 + 23408;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,6248
	ctx.r5.s64 = ctx.r10.s64 + 6248;
	// bl 0x82d336b8
	ctx.lr = 0x831658FC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26888
	ctx.r3.s64 = ctx.r7.s64 + -26888;
	// bl 0x82ae4088
	ctx.lr = 0x83165908;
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

__attribute__((alias("__imp__sub_83165918"))) PPC_WEAK_FUNC(sub_83165918);
PPC_FUNC_IMPL(__imp__sub_83165918) {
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
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r4,r11,12488
	ctx.r4.s64 = ctx.r11.s64 + 12488;
	// addi r3,r10,20912
	ctx.r3.s64 = ctx.r10.s64 + 20912;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x8316594C;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-26872
	ctx.r3.s64 = ctx.r9.s64 + -26872;
	// bl 0x82ae4088
	ctx.lr = 0x83165958;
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

__attribute__((alias("__imp__sub_83165968"))) PPC_WEAK_FUNC(sub_83165968);
PPC_FUNC_IMPL(__imp__sub_83165968) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,12512
	ctx.r4.s64 = ctx.r9.s64 + 12512;
	// addi r3,r8,29712
	ctx.r3.s64 = ctx.r8.s64 + 29712;
	// addi r6,r11,23408
	ctx.r6.s64 = ctx.r11.s64 + 23408;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,6696
	ctx.r5.s64 = ctx.r10.s64 + 6696;
	// bl 0x82d336b8
	ctx.lr = 0x831659A4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26856
	ctx.r3.s64 = ctx.r7.s64 + -26856;
	// bl 0x82ae4088
	ctx.lr = 0x831659B0;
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

__attribute__((alias("__imp__sub_831659C0"))) PPC_WEAK_FUNC(sub_831659C0);
PPC_FUNC_IMPL(__imp__sub_831659C0) {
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
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r4,r11,12532
	ctx.r4.s64 = ctx.r11.s64 + 12532;
	// addi r3,r10,20672
	ctx.r3.s64 = ctx.r10.s64 + 20672;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831659F4;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-26840
	ctx.r3.s64 = ctx.r9.s64 + -26840;
	// bl 0x82ae4088
	ctx.lr = 0x83165A00;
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

__attribute__((alias("__imp__sub_83165A10"))) PPC_WEAK_FUNC(sub_83165A10);
PPC_FUNC_IMPL(__imp__sub_83165A10) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,12556
	ctx.r4.s64 = ctx.r9.s64 + 12556;
	// addi r3,r8,21312
	ctx.r3.s64 = ctx.r8.s64 + 21312;
	// addi r6,r11,23408
	ctx.r6.s64 = ctx.r11.s64 + 23408;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,6472
	ctx.r5.s64 = ctx.r10.s64 + 6472;
	// bl 0x82d336b8
	ctx.lr = 0x83165A4C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26824
	ctx.r3.s64 = ctx.r7.s64 + -26824;
	// bl 0x82ae4088
	ctx.lr = 0x83165A58;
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

__attribute__((alias("__imp__sub_83165A68"))) PPC_WEAK_FUNC(sub_83165A68);
PPC_FUNC_IMPL(__imp__sub_83165A68) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// addi r10,r1,-16
	ctx.r10.s64 = ctx.r1.s64 + -16;
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// addi r8,r9,23232
	ctx.r8.s64 = ctx.r9.s64 + 23232;
	// lfs f0,-8820(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + -8820);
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

__attribute__((alias("__imp__sub_83165A90"))) PPC_WEAK_FUNC(sub_83165A90);
PPC_FUNC_IMPL(__imp__sub_83165A90) {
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
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r4,r11,12576
	ctx.r4.s64 = ctx.r11.s64 + 12576;
	// addi r3,r10,19168
	ctx.r3.s64 = ctx.r10.s64 + 19168;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83165AC4;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-26808
	ctx.r3.s64 = ctx.r9.s64 + -26808;
	// bl 0x82ae4088
	ctx.lr = 0x83165AD0;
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

__attribute__((alias("__imp__sub_83165AE0"))) PPC_WEAK_FUNC(sub_83165AE0);
PPC_FUNC_IMPL(__imp__sub_83165AE0) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,12596
	ctx.r4.s64 = ctx.r9.s64 + 12596;
	// addi r3,r8,22944
	ctx.r3.s64 = ctx.r8.s64 + 22944;
	// addi r6,r11,23408
	ctx.r6.s64 = ctx.r11.s64 + 23408;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,9720
	ctx.r5.s64 = ctx.r10.s64 + 9720;
	// bl 0x82d336b8
	ctx.lr = 0x83165B1C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26792
	ctx.r3.s64 = ctx.r7.s64 + -26792;
	// bl 0x82ae4088
	ctx.lr = 0x83165B28;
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

__attribute__((alias("__imp__sub_83165B38"))) PPC_WEAK_FUNC(sub_83165B38);
PPC_FUNC_IMPL(__imp__sub_83165B38) {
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
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r4,r11,12612
	ctx.r4.s64 = ctx.r11.s64 + 12612;
	// addi r3,r10,19248
	ctx.r3.s64 = ctx.r10.s64 + 19248;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83165B6C;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-26776
	ctx.r3.s64 = ctx.r9.s64 + -26776;
	// bl 0x82ae4088
	ctx.lr = 0x83165B78;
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

__attribute__((alias("__imp__sub_83165B88"))) PPC_WEAK_FUNC(sub_83165B88);
PPC_FUNC_IMPL(__imp__sub_83165B88) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,12636
	ctx.r4.s64 = ctx.r9.s64 + 12636;
	// addi r3,r8,25104
	ctx.r3.s64 = ctx.r8.s64 + 25104;
	// addi r6,r11,23408
	ctx.r6.s64 = ctx.r11.s64 + 23408;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,9944
	ctx.r5.s64 = ctx.r10.s64 + 9944;
	// bl 0x82d336b8
	ctx.lr = 0x83165BC4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26760
	ctx.r3.s64 = ctx.r7.s64 + -26760;
	// bl 0x82ae4088
	ctx.lr = 0x83165BD0;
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

__attribute__((alias("__imp__sub_83165BE0"))) PPC_WEAK_FUNC(sub_83165BE0);
PPC_FUNC_IMPL(__imp__sub_83165BE0) {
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
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r4,r11,12656
	ctx.r4.s64 = ctx.r11.s64 + 12656;
	// addi r3,r10,20752
	ctx.r3.s64 = ctx.r10.s64 + 20752;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83165C14;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-26744
	ctx.r3.s64 = ctx.r9.s64 + -26744;
	// bl 0x82ae4088
	ctx.lr = 0x83165C20;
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

__attribute__((alias("__imp__sub_83165C30"))) PPC_WEAK_FUNC(sub_83165C30);
PPC_FUNC_IMPL(__imp__sub_83165C30) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,12680
	ctx.r4.s64 = ctx.r9.s64 + 12680;
	// addi r3,r8,25264
	ctx.r3.s64 = ctx.r8.s64 + 25264;
	// addi r6,r11,23408
	ctx.r6.s64 = ctx.r11.s64 + 23408;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,10168
	ctx.r5.s64 = ctx.r10.s64 + 10168;
	// bl 0x82d336b8
	ctx.lr = 0x83165C6C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26728
	ctx.r3.s64 = ctx.r7.s64 + -26728;
	// bl 0x82ae4088
	ctx.lr = 0x83165C78;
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

__attribute__((alias("__imp__sub_83165C88"))) PPC_WEAK_FUNC(sub_83165C88);
PPC_FUNC_IMPL(__imp__sub_83165C88) {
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
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r4,r11,12700
	ctx.r4.s64 = ctx.r11.s64 + 12700;
	// addi r3,r10,21152
	ctx.r3.s64 = ctx.r10.s64 + 21152;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83165CBC;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-26712
	ctx.r3.s64 = ctx.r9.s64 + -26712;
	// bl 0x82ae4088
	ctx.lr = 0x83165CC8;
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

__attribute__((alias("__imp__sub_83165CD8"))) PPC_WEAK_FUNC(sub_83165CD8);
PPC_FUNC_IMPL(__imp__sub_83165CD8) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,12724
	ctx.r4.s64 = ctx.r9.s64 + 12724;
	// addi r3,r8,20512
	ctx.r3.s64 = ctx.r8.s64 + 20512;
	// addi r6,r11,23408
	ctx.r6.s64 = ctx.r11.s64 + 23408;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,10392
	ctx.r5.s64 = ctx.r10.s64 + 10392;
	// bl 0x82d336b8
	ctx.lr = 0x83165D14;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26696
	ctx.r3.s64 = ctx.r7.s64 + -26696;
	// bl 0x82ae4088
	ctx.lr = 0x83165D20;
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

__attribute__((alias("__imp__sub_83165D30"))) PPC_WEAK_FUNC(sub_83165D30);
PPC_FUNC_IMPL(__imp__sub_83165D30) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,24384
	ctx.r3.s64 = ctx.r9.s64 + 24384;
	// addi r7,r11,-12456
	ctx.r7.s64 = ctx.r11.s64 + -12456;
	// addi r4,r10,12744
	ctx.r4.s64 = ctx.r10.s64 + 12744;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83165D68;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-26680
	ctx.r3.s64 = ctx.r8.s64 + -26680;
	// bl 0x82ae4088
	ctx.lr = 0x83165D74;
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

__attribute__((alias("__imp__sub_83165D84"))) PPC_WEAK_FUNC(sub_83165D84);
PPC_FUNC_IMPL(__imp__sub_83165D84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83165D88"))) PPC_WEAK_FUNC(sub_83165D88);
PPC_FUNC_IMPL(__imp__sub_83165D88) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r4,r9,12776
	ctx.r4.s64 = ctx.r9.s64 + 12776;
	// addi r3,r8,25184
	ctx.r3.s64 = ctx.r8.s64 + 25184;
	// addi r7,r11,-12480
	ctx.r7.s64 = ctx.r11.s64 + -12480;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83165DC4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26664
	ctx.r3.s64 = ctx.r7.s64 + -26664;
	// bl 0x82ae4088
	ctx.lr = 0x83165DD0;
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

__attribute__((alias("__imp__sub_83165DE0"))) PPC_WEAK_FUNC(sub_83165DE0);
PPC_FUNC_IMPL(__imp__sub_83165DE0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// lis r5,-32060
	ctx.r5.s64 = -2101084160;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-12468
	ctx.r7.s64 = ctx.r11.s64 + -12468;
	// addi r6,r10,25184
	ctx.r6.s64 = ctx.r10.s64 + 25184;
	// addi r4,r4,12796
	ctx.r4.s64 = ctx.r4.s64 + 12796;
	// addi r3,r3,23488
	ctx.r3.s64 = ctx.r3.s64 + 23488;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,4496
	ctx.r5.s64 = ctx.r5.s64 + 4496;
	// bl 0x82d336b8
	ctx.lr = 0x83165E20;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26648
	ctx.r3.s64 = ctx.r11.s64 + -26648;
	// bl 0x82ae4088
	ctx.lr = 0x83165E2C;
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

__attribute__((alias("__imp__sub_83165E3C"))) PPC_WEAK_FUNC(sub_83165E3C);
PPC_FUNC_IMPL(__imp__sub_83165E3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83165E40"))) PPC_WEAK_FUNC(sub_83165E40);
PPC_FUNC_IMPL(__imp__sub_83165E40) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,25744
	ctx.r3.s64 = ctx.r9.s64 + 25744;
	// addi r7,r11,-12428
	ctx.r7.s64 = ctx.r11.s64 + -12428;
	// addi r4,r10,12824
	ctx.r4.s64 = ctx.r10.s64 + 12824;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83165E78;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-26632
	ctx.r3.s64 = ctx.r8.s64 + -26632;
	// bl 0x82ae4088
	ctx.lr = 0x83165E84;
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

__attribute__((alias("__imp__sub_83165E94"))) PPC_WEAK_FUNC(sub_83165E94);
PPC_FUNC_IMPL(__imp__sub_83165E94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83165E98"))) PPC_WEAK_FUNC(sub_83165E98);
PPC_FUNC_IMPL(__imp__sub_83165E98) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32062
	ctx.r5.s64 = -2101215232;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-12440
	ctx.r7.s64 = ctx.r11.s64 + -12440;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,12844
	ctx.r4.s64 = ctx.r4.s64 + 12844;
	// addi r3,r3,25584
	ctx.r3.s64 = ctx.r3.s64 + 25584;
	// li r9,1
	ctx.r9.s64 = 1;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,15936
	ctx.r5.s64 = ctx.r5.s64 + 15936;
	// bl 0x82d336b8
	ctx.lr = 0x83165ED8;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26616
	ctx.r3.s64 = ctx.r11.s64 + -26616;
	// bl 0x82ae4088
	ctx.lr = 0x83165EE4;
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

__attribute__((alias("__imp__sub_83165EF4"))) PPC_WEAK_FUNC(sub_83165EF4);
PPC_FUNC_IMPL(__imp__sub_83165EF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83165EF8"))) PPC_WEAK_FUNC(sub_83165EF8);
PPC_FUNC_IMPL(__imp__sub_83165EF8) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r4,r9,12856
	ctx.r4.s64 = ctx.r9.s64 + 12856;
	// addi r3,r8,22784
	ctx.r3.s64 = ctx.r8.s64 + 22784;
	// addi r7,r11,-12416
	ctx.r7.s64 = ctx.r11.s64 + -12416;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83165F34;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26600
	ctx.r3.s64 = ctx.r7.s64 + -26600;
	// bl 0x82ae4088
	ctx.lr = 0x83165F40;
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

__attribute__((alias("__imp__sub_83165F50"))) PPC_WEAK_FUNC(sub_83165F50);
PPC_FUNC_IMPL(__imp__sub_83165F50) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32060
	ctx.r10.s64 = -2101084160;
	// addi r4,r9,12880
	ctx.r4.s64 = ctx.r9.s64 + 12880;
	// addi r3,r8,24464
	ctx.r3.s64 = ctx.r8.s64 + 24464;
	// addi r6,r11,22784
	ctx.r6.s64 = ctx.r11.s64 + 22784;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,5104
	ctx.r5.s64 = ctx.r10.s64 + 5104;
	// bl 0x82d336b8
	ctx.lr = 0x83165F8C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26584
	ctx.r3.s64 = ctx.r7.s64 + -26584;
	// bl 0x82ae4088
	ctx.lr = 0x83165F98;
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

__attribute__((alias("__imp__sub_83165FA8"))) PPC_WEAK_FUNC(sub_83165FA8);
PPC_FUNC_IMPL(__imp__sub_83165FA8) {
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
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// addi r3,r11,24816
	ctx.r3.s64 = ctx.r11.s64 + 24816;
	// bl 0x82cf60b8
	ctx.lr = 0x83165FC0;
	sub_82CF60B8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-26568
	ctx.r3.s64 = ctx.r10.s64 + -26568;
	// bl 0x82ae4088
	ctx.lr = 0x83165FCC;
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

__attribute__((alias("__imp__sub_83165FDC"))) PPC_WEAK_FUNC(sub_83165FDC);
PPC_FUNC_IMPL(__imp__sub_83165FDC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83165FE0"))) PPC_WEAK_FUNC(sub_83165FE0);
PPC_FUNC_IMPL(__imp__sub_83165FE0) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,25664
	ctx.r3.s64 = ctx.r9.s64 + 25664;
	// addi r7,r11,-12392
	ctx.r7.s64 = ctx.r11.s64 + -12392;
	// addi r4,r10,12912
	ctx.r4.s64 = ctx.r10.s64 + 12912;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83166018;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-26552
	ctx.r3.s64 = ctx.r8.s64 + -26552;
	// bl 0x82ae4088
	ctx.lr = 0x83166024;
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

__attribute__((alias("__imp__sub_83166034"))) PPC_WEAK_FUNC(sub_83166034);
PPC_FUNC_IMPL(__imp__sub_83166034) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166038"))) PPC_WEAK_FUNC(sub_83166038);
PPC_FUNC_IMPL(__imp__sub_83166038) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,23120
	ctx.r3.s64 = ctx.r9.s64 + 23120;
	// addi r7,r11,-12380
	ctx.r7.s64 = ctx.r11.s64 + -12380;
	// addi r4,r10,12928
	ctx.r4.s64 = ctx.r10.s64 + 12928;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83166070;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-26536
	ctx.r3.s64 = ctx.r8.s64 + -26536;
	// bl 0x82ae4088
	ctx.lr = 0x8316607C;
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

__attribute__((alias("__imp__sub_8316608C"))) PPC_WEAK_FUNC(sub_8316608C);
PPC_FUNC_IMPL(__imp__sub_8316608C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166090"))) PPC_WEAK_FUNC(sub_83166090);
PPC_FUNC_IMPL(__imp__sub_83166090) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,26080
	ctx.r3.s64 = ctx.r9.s64 + 26080;
	// addi r7,r11,-12344
	ctx.r7.s64 = ctx.r11.s64 + -12344;
	// addi r4,r10,12952
	ctx.r4.s64 = ctx.r10.s64 + 12952;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831660C8;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-26520
	ctx.r3.s64 = ctx.r8.s64 + -26520;
	// bl 0x82ae4088
	ctx.lr = 0x831660D4;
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

__attribute__((alias("__imp__sub_831660E4"))) PPC_WEAK_FUNC(sub_831660E4);
PPC_FUNC_IMPL(__imp__sub_831660E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831660E8"))) PPC_WEAK_FUNC(sub_831660E8);
PPC_FUNC_IMPL(__imp__sub_831660E8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32059
	ctx.r5.s64 = -2101018624;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-12368
	ctx.r7.s64 = ctx.r11.s64 + -12368;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,12972
	ctx.r4.s64 = ctx.r4.s64 + 12972;
	// addi r3,r3,23568
	ctx.r3.s64 = ctx.r3.s64 + 23568;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,18776
	ctx.r5.s64 = ctx.r5.s64 + 18776;
	// bl 0x82d336b8
	ctx.lr = 0x83166128;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26504
	ctx.r3.s64 = ctx.r11.s64 + -26504;
	// bl 0x82ae4088
	ctx.lr = 0x83166134;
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

__attribute__((alias("__imp__sub_83166144"))) PPC_WEAK_FUNC(sub_83166144);
PPC_FUNC_IMPL(__imp__sub_83166144) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166148"))) PPC_WEAK_FUNC(sub_83166148);
PPC_FUNC_IMPL(__imp__sub_83166148) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32060
	ctx.r5.s64 = -2101084160;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-12404
	ctx.r7.s64 = ctx.r11.s64 + -12404;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,12992
	ctx.r4.s64 = ctx.r4.s64 + 12992;
	// addi r3,r3,20592
	ctx.r3.s64 = ctx.r3.s64 + 20592;
	// li r9,1
	ctx.r9.s64 = 1;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,30696
	ctx.r5.s64 = ctx.r5.s64 + 30696;
	// bl 0x82d336b8
	ctx.lr = 0x83166188;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26488
	ctx.r3.s64 = ctx.r11.s64 + -26488;
	// bl 0x82ae4088
	ctx.lr = 0x83166194;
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

__attribute__((alias("__imp__sub_831661A4"))) PPC_WEAK_FUNC(sub_831661A4);
PPC_FUNC_IMPL(__imp__sub_831661A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831661A8"))) PPC_WEAK_FUNC(sub_831661A8);
PPC_FUNC_IMPL(__imp__sub_831661A8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32061
	ctx.r5.s64 = -2101149696;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-12332
	ctx.r7.s64 = ctx.r11.s64 + -12332;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,13008
	ctx.r4.s64 = ctx.r4.s64 + 13008;
	// addi r3,r3,21232
	ctx.r3.s64 = ctx.r3.s64 + 21232;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,5
	ctx.r8.s64 = 5;
	// addi r5,r5,-22016
	ctx.r5.s64 = ctx.r5.s64 + -22016;
	// bl 0x82d336b8
	ctx.lr = 0x831661E8;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26472
	ctx.r3.s64 = ctx.r11.s64 + -26472;
	// bl 0x82ae4088
	ctx.lr = 0x831661F4;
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

__attribute__((alias("__imp__sub_83166204"))) PPC_WEAK_FUNC(sub_83166204);
PPC_FUNC_IMPL(__imp__sub_83166204) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166208"))) PPC_WEAK_FUNC(sub_83166208);
PPC_FUNC_IMPL(__imp__sub_83166208) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316623c
	if (ctx.cr6.eq) goto loc_8316623C;
loc_8316621C:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316623c
	if (!ctx.cr6.lt) goto loc_8316623C;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316621c
	if (!ctx.cr6.eq) goto loc_8316621C;
loc_8316623C:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// addi r7,r8,-11700
	ctx.r7.s64 = ctx.r8.s64 + -11700;
	// addi r9,r9,-2588
	ctx.r9.s64 = ctx.r9.s64 + -2588;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-26456
	ctx.r3.s64 = ctx.r6.s64 + -26456;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,-11700(r8)
	PPC_STORE_U32(ctx.r8.u32 + -11700, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83166268"))) PPC_WEAK_FUNC(sub_83166268);
PPC_FUNC_IMPL(__imp__sub_83166268) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,26240
	ctx.r8.s64 = ctx.r10.s64 + 26240;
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

__attribute__((alias("__imp__sub_83166288"))) PPC_WEAK_FUNC(sub_83166288);
PPC_FUNC_IMPL(__imp__sub_83166288) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,24544
	ctx.r8.s64 = ctx.r10.s64 + 24544;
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

__attribute__((alias("__imp__sub_831662A8"))) PPC_WEAK_FUNC(sub_831662A8);
PPC_FUNC_IMPL(__imp__sub_831662A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,22192
	ctx.r8.s64 = ctx.r10.s64 + 22192;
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

__attribute__((alias("__imp__sub_831662C8"))) PPC_WEAK_FUNC(sub_831662C8);
PPC_FUNC_IMPL(__imp__sub_831662C8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,25088
	ctx.r8.s64 = ctx.r10.s64 + 25088;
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

__attribute__((alias("__imp__sub_831662E8"))) PPC_WEAK_FUNC(sub_831662E8);
PPC_FUNC_IMPL(__imp__sub_831662E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,23104
	ctx.r8.s64 = ctx.r10.s64 + 23104;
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

__attribute__((alias("__imp__sub_83166308"))) PPC_WEAK_FUNC(sub_83166308);
PPC_FUNC_IMPL(__imp__sub_83166308) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,22368
	ctx.r8.s64 = ctx.r10.s64 + 22368;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83166324"))) PPC_WEAK_FUNC(sub_83166324);
PPC_FUNC_IMPL(__imp__sub_83166324) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166328"))) PPC_WEAK_FUNC(sub_83166328);
PPC_FUNC_IMPL(__imp__sub_83166328) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,24640
	ctx.r8.s64 = ctx.r10.s64 + 24640;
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

__attribute__((alias("__imp__sub_83166348"))) PPC_WEAK_FUNC(sub_83166348);
PPC_FUNC_IMPL(__imp__sub_83166348) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,18992
	ctx.r8.s64 = ctx.r10.s64 + 18992;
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

__attribute__((alias("__imp__sub_83166368"))) PPC_WEAK_FUNC(sub_83166368);
PPC_FUNC_IMPL(__imp__sub_83166368) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32061
	ctx.r5.s64 = -2101149696;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-12264
	ctx.r7.s64 = ctx.r11.s64 + -12264;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,13020
	ctx.r4.s64 = ctx.r4.s64 + 13020;
	// addi r3,r3,25984
	ctx.r3.s64 = ctx.r3.s64 + 25984;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,-19656
	ctx.r5.s64 = ctx.r5.s64 + -19656;
	// bl 0x82d336b8
	ctx.lr = 0x831663A8;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26432
	ctx.r3.s64 = ctx.r11.s64 + -26432;
	// bl 0x82ae4088
	ctx.lr = 0x831663B4;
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

__attribute__((alias("__imp__sub_831663C4"))) PPC_WEAK_FUNC(sub_831663C4);
PPC_FUNC_IMPL(__imp__sub_831663C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831663C8"))) PPC_WEAK_FUNC(sub_831663C8);
PPC_FUNC_IMPL(__imp__sub_831663C8) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,23024
	ctx.r3.s64 = ctx.r9.s64 + 23024;
	// addi r6,r11,12240
	ctx.r6.s64 = ctx.r11.s64 + 12240;
	// addi r4,r10,13028
	ctx.r4.s64 = ctx.r10.s64 + 13028;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83166400;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-26416
	ctx.r3.s64 = ctx.r8.s64 + -26416;
	// bl 0x82ae4088
	ctx.lr = 0x8316640C;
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

__attribute__((alias("__imp__sub_8316641C"))) PPC_WEAK_FUNC(sub_8316641C);
PPC_FUNC_IMPL(__imp__sub_8316641C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166420"))) PPC_WEAK_FUNC(sub_83166420);
PPC_FUNC_IMPL(__imp__sub_83166420) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32061
	ctx.r5.s64 = -2101149696;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-12208
	ctx.r7.s64 = ctx.r11.s64 + -12208;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,13040
	ctx.r4.s64 = ctx.r4.s64 + 13040;
	// addi r3,r3,21552
	ctx.r3.s64 = ctx.r3.s64 + 21552;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,6
	ctx.r8.s64 = 6;
	// addi r5,r5,-15400
	ctx.r5.s64 = ctx.r5.s64 + -15400;
	// bl 0x82d336b8
	ctx.lr = 0x83166460;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26400
	ctx.r3.s64 = ctx.r11.s64 + -26400;
	// bl 0x82ae4088
	ctx.lr = 0x8316646C;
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

__attribute__((alias("__imp__sub_8316647C"))) PPC_WEAK_FUNC(sub_8316647C);
PPC_FUNC_IMPL(__imp__sub_8316647C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166480"))) PPC_WEAK_FUNC(sub_83166480);
PPC_FUNC_IMPL(__imp__sub_83166480) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,23648
	ctx.r3.s64 = ctx.r9.s64 + 23648;
	// addi r7,r11,-12136
	ctx.r7.s64 = ctx.r11.s64 + -12136;
	// addi r4,r10,13056
	ctx.r4.s64 = ctx.r10.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831664B8;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-26384
	ctx.r3.s64 = ctx.r8.s64 + -26384;
	// bl 0x82ae4088
	ctx.lr = 0x831664C4;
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

__attribute__((alias("__imp__sub_831664D4"))) PPC_WEAK_FUNC(sub_831664D4);
PPC_FUNC_IMPL(__imp__sub_831664D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831664D8"))) PPC_WEAK_FUNC(sub_831664D8);
PPC_FUNC_IMPL(__imp__sub_831664D8) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r4,r9,13076
	ctx.r4.s64 = ctx.r9.s64 + 13076;
	// addi r3,r8,23728
	ctx.r3.s64 = ctx.r8.s64 + 23728;
	// addi r7,r11,-12124
	ctx.r7.s64 = ctx.r11.s64 + -12124;
	// addi r6,r10,23024
	ctx.r6.s64 = ctx.r10.s64 + 23024;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83166514;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26368
	ctx.r3.s64 = ctx.r7.s64 + -26368;
	// bl 0x82ae4088
	ctx.lr = 0x83166520;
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

__attribute__((alias("__imp__sub_83166530"))) PPC_WEAK_FUNC(sub_83166530);
PPC_FUNC_IMPL(__imp__sub_83166530) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32061
	ctx.r5.s64 = -2101149696;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-12100
	ctx.r7.s64 = ctx.r11.s64 + -12100;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,13096
	ctx.r4.s64 = ctx.r4.s64 + 13096;
	// addi r3,r3,22208
	ctx.r3.s64 = ctx.r3.s64 + 22208;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,-13512
	ctx.r5.s64 = ctx.r5.s64 + -13512;
	// bl 0x82d336b8
	ctx.lr = 0x83166570;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26352
	ctx.r3.s64 = ctx.r11.s64 + -26352;
	// bl 0x82ae4088
	ctx.lr = 0x8316657C;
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

__attribute__((alias("__imp__sub_8316658C"))) PPC_WEAK_FUNC(sub_8316658C);
PPC_FUNC_IMPL(__imp__sub_8316658C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166590"))) PPC_WEAK_FUNC(sub_83166590);
PPC_FUNC_IMPL(__imp__sub_83166590) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,23968
	ctx.r3.s64 = ctx.r9.s64 + 23968;
	// addi r7,r11,-12088
	ctx.r7.s64 = ctx.r11.s64 + -12088;
	// addi r4,r10,13108
	ctx.r4.s64 = ctx.r10.s64 + 13108;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831665C8;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-26336
	ctx.r3.s64 = ctx.r8.s64 + -26336;
	// bl 0x82ae4088
	ctx.lr = 0x831665D4;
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

__attribute__((alias("__imp__sub_831665E4"))) PPC_WEAK_FUNC(sub_831665E4);
PPC_FUNC_IMPL(__imp__sub_831665E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831665E8"))) PPC_WEAK_FUNC(sub_831665E8);
PPC_FUNC_IMPL(__imp__sub_831665E8) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,13124
	ctx.r4.s64 = ctx.r9.s64 + 13124;
	// addi r3,r8,29872
	ctx.r3.s64 = ctx.r8.s64 + 29872;
	// addi r6,r11,12240
	ctx.r6.s64 = ctx.r11.s64 + 12240;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-18208
	ctx.r5.s64 = ctx.r10.s64 + -18208;
	// bl 0x82d336b8
	ctx.lr = 0x83166624;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26320
	ctx.r3.s64 = ctx.r7.s64 + -26320;
	// bl 0x82ae4088
	ctx.lr = 0x83166630;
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

__attribute__((alias("__imp__sub_83166640"))) PPC_WEAK_FUNC(sub_83166640);
PPC_FUNC_IMPL(__imp__sub_83166640) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32061
	ctx.r5.s64 = -2101149696;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-12064
	ctx.r7.s64 = ctx.r11.s64 + -12064;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,13140
	ctx.r4.s64 = ctx.r4.s64 + 13140;
	// addi r3,r3,22112
	ctx.r3.s64 = ctx.r3.s64 + 22112;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,7
	ctx.r8.s64 = 7;
	// addi r5,r5,-15240
	ctx.r5.s64 = ctx.r5.s64 + -15240;
	// bl 0x82d336b8
	ctx.lr = 0x83166680;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26304
	ctx.r3.s64 = ctx.r11.s64 + -26304;
	// bl 0x82ae4088
	ctx.lr = 0x8316668C;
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

__attribute__((alias("__imp__sub_8316669C"))) PPC_WEAK_FUNC(sub_8316669C);
PPC_FUNC_IMPL(__imp__sub_8316669C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831666A0"))) PPC_WEAK_FUNC(sub_831666A0);
PPC_FUNC_IMPL(__imp__sub_831666A0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// lis r5,-32060
	ctx.r5.s64 = -2101084160;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-11968
	ctx.r7.s64 = ctx.r11.s64 + -11968;
	// addi r6,r10,23728
	ctx.r6.s64 = ctx.r10.s64 + 23728;
	// addi r4,r4,13156
	ctx.r4.s64 = ctx.r4.s64 + 13156;
	// addi r3,r3,24848
	ctx.r3.s64 = ctx.r3.s64 + 24848;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,6224
	ctx.r5.s64 = ctx.r5.s64 + 6224;
	// bl 0x82d336b8
	ctx.lr = 0x831666E0;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26288
	ctx.r3.s64 = ctx.r11.s64 + -26288;
	// bl 0x82ae4088
	ctx.lr = 0x831666EC;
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

__attribute__((alias("__imp__sub_831666FC"))) PPC_WEAK_FUNC(sub_831666FC);
PPC_FUNC_IMPL(__imp__sub_831666FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166700"))) PPC_WEAK_FUNC(sub_83166700);
PPC_FUNC_IMPL(__imp__sub_83166700) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// lis r5,-32061
	ctx.r5.s64 = -2101149696;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-11956
	ctx.r7.s64 = ctx.r11.s64 + -11956;
	// addi r6,r10,23024
	ctx.r6.s64 = ctx.r10.s64 + 23024;
	// addi r4,r4,13172
	ctx.r4.s64 = ctx.r4.s64 + 13172;
	// addi r3,r3,30112
	ctx.r3.s64 = ctx.r3.s64 + 30112;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,-17408
	ctx.r5.s64 = ctx.r5.s64 + -17408;
	// bl 0x82d336b8
	ctx.lr = 0x83166740;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26272
	ctx.r3.s64 = ctx.r11.s64 + -26272;
	// bl 0x82ae4088
	ctx.lr = 0x8316674C;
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

__attribute__((alias("__imp__sub_8316675C"))) PPC_WEAK_FUNC(sub_8316675C);
PPC_FUNC_IMPL(__imp__sub_8316675C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166760"))) PPC_WEAK_FUNC(sub_83166760);
PPC_FUNC_IMPL(__imp__sub_83166760) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r4,r9,13196
	ctx.r4.s64 = ctx.r9.s64 + 13196;
	// addi r3,r8,22624
	ctx.r3.s64 = ctx.r8.s64 + 22624;
	// addi r7,r11,-11944
	ctx.r7.s64 = ctx.r11.s64 + -11944;
	// addi r6,r10,23248
	ctx.r6.s64 = ctx.r10.s64 + 23248;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x8316679C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26256
	ctx.r3.s64 = ctx.r7.s64 + -26256;
	// bl 0x82ae4088
	ctx.lr = 0x831667A8;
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

__attribute__((alias("__imp__sub_831667B8"))) PPC_WEAK_FUNC(sub_831667B8);
PPC_FUNC_IMPL(__imp__sub_831667B8) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32060
	ctx.r10.s64 = -2101084160;
	// addi r4,r9,13212
	ctx.r4.s64 = ctx.r9.s64 + 13212;
	// addi r3,r8,24736
	ctx.r3.s64 = ctx.r8.s64 + 24736;
	// addi r6,r11,22624
	ctx.r6.s64 = ctx.r11.s64 + 22624;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,24456
	ctx.r5.s64 = ctx.r10.s64 + 24456;
	// bl 0x82d336b8
	ctx.lr = 0x831667F4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26240
	ctx.r3.s64 = ctx.r7.s64 + -26240;
	// bl 0x82ae4088
	ctx.lr = 0x83166800;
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

__attribute__((alias("__imp__sub_83166810"))) PPC_WEAK_FUNC(sub_83166810);
PPC_FUNC_IMPL(__imp__sub_83166810) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32060
	ctx.r10.s64 = -2101084160;
	// addi r4,r9,13232
	ctx.r4.s64 = ctx.r9.s64 + 13232;
	// addi r3,r8,19088
	ctx.r3.s64 = ctx.r8.s64 + 19088;
	// addi r6,r11,22624
	ctx.r6.s64 = ctx.r11.s64 + 22624;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,24320
	ctx.r5.s64 = ctx.r10.s64 + 24320;
	// bl 0x82d336b8
	ctx.lr = 0x8316684C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26224
	ctx.r3.s64 = ctx.r7.s64 + -26224;
	// bl 0x82ae4088
	ctx.lr = 0x83166858;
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

__attribute__((alias("__imp__sub_83166868"))) PPC_WEAK_FUNC(sub_83166868);
PPC_FUNC_IMPL(__imp__sub_83166868) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,19008
	ctx.r3.s64 = ctx.r9.s64 + 19008;
	// addi r6,r11,12240
	ctx.r6.s64 = ctx.r11.s64 + 12240;
	// addi r4,r10,13252
	ctx.r4.s64 = ctx.r10.s64 + 13252;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831668A0;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-26208
	ctx.r3.s64 = ctx.r8.s64 + -26208;
	// bl 0x82ae4088
	ctx.lr = 0x831668AC;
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

__attribute__((alias("__imp__sub_831668BC"))) PPC_WEAK_FUNC(sub_831668BC);
PPC_FUNC_IMPL(__imp__sub_831668BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831668C0"))) PPC_WEAK_FUNC(sub_831668C0);
PPC_FUNC_IMPL(__imp__sub_831668C0) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,13272
	ctx.r4.s64 = ctx.r9.s64 + 13272;
	// addi r3,r8,24656
	ctx.r3.s64 = ctx.r8.s64 + 24656;
	// addi r6,r11,19008
	ctx.r6.s64 = ctx.r11.s64 + 19008;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-19488
	ctx.r5.s64 = ctx.r10.s64 + -19488;
	// bl 0x82d336b8
	ctx.lr = 0x831668FC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26192
	ctx.r3.s64 = ctx.r7.s64 + -26192;
	// bl 0x82ae4088
	ctx.lr = 0x83166908;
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

__attribute__((alias("__imp__sub_83166918"))) PPC_WEAK_FUNC(sub_83166918);
PPC_FUNC_IMPL(__imp__sub_83166918) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,13296
	ctx.r4.s64 = ctx.r9.s64 + 13296;
	// addi r3,r8,21632
	ctx.r3.s64 = ctx.r8.s64 + 21632;
	// addi r6,r11,19008
	ctx.r6.s64 = ctx.r11.s64 + 19008;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-19288
	ctx.r5.s64 = ctx.r10.s64 + -19288;
	// bl 0x82d336b8
	ctx.lr = 0x83166954;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26176
	ctx.r3.s64 = ctx.r7.s64 + -26176;
	// bl 0x82ae4088
	ctx.lr = 0x83166960;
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

__attribute__((alias("__imp__sub_83166970"))) PPC_WEAK_FUNC(sub_83166970);
PPC_FUNC_IMPL(__imp__sub_83166970) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,13316
	ctx.r4.s64 = ctx.r9.s64 + 13316;
	// addi r3,r8,22864
	ctx.r3.s64 = ctx.r8.s64 + 22864;
	// addi r6,r11,24656
	ctx.r6.s64 = ctx.r11.s64 + 24656;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-19016
	ctx.r5.s64 = ctx.r10.s64 + -19016;
	// bl 0x82d336b8
	ctx.lr = 0x831669AC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26160
	ctx.r3.s64 = ctx.r7.s64 + -26160;
	// bl 0x82ae4088
	ctx.lr = 0x831669B8;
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

__attribute__((alias("__imp__sub_831669C8"))) PPC_WEAK_FUNC(sub_831669C8);
PPC_FUNC_IMPL(__imp__sub_831669C8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// li r10,201
	ctx.r10.s64 = 201;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r11,26256
	ctx.r11.s64 = ctx.r11.s64 + 26256;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// addi r11,r11,-4
	ctx.r11.s64 = ctx.r11.s64 + -4;
	// li r10,-1
	ctx.r10.s64 = -1;
loc_831669E4:
	// stb r9,4(r11)
	PPC_STORE_U8(ctx.r11.u32 + 4, ctx.r9.u8);
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// stbu r9,16(r11)
	ea = 16 + ctx.r11.u32;
	PPC_STORE_U8(ea, ctx.r9.u8);
	ctx.r11.u32 = ea;
	// bdnz 0x831669e4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_831669E4;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831669F8"))) PPC_WEAK_FUNC(sub_831669F8);
PPC_FUNC_IMPL(__imp__sub_831669F8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32061
	ctx.r5.s64 = -2101149696;
	// lis r4,-32247
	ctx.r4.s64 = -2113339392;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-11896
	ctx.r7.s64 = ctx.r11.s64 + -11896;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,-432
	ctx.r4.s64 = ctx.r4.s64 + -432;
	// addi r3,r3,24560
	ctx.r3.s64 = ctx.r3.s64 + 24560;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,11
	ctx.r8.s64 = 11;
	// addi r5,r5,17608
	ctx.r5.s64 = ctx.r5.s64 + 17608;
	// bl 0x82d336b8
	ctx.lr = 0x83166A38;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-26144
	ctx.r3.s64 = ctx.r11.s64 + -26144;
	// bl 0x82ae4088
	ctx.lr = 0x83166A44;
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

__attribute__((alias("__imp__sub_83166A54"))) PPC_WEAK_FUNC(sub_83166A54);
PPC_FUNC_IMPL(__imp__sub_83166A54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166A58"))) PPC_WEAK_FUNC(sub_83166A58);
PPC_FUNC_IMPL(__imp__sub_83166A58) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r4,r9,13340
	ctx.r4.s64 = ctx.r9.s64 + 13340;
	// addi r3,r8,23248
	ctx.r3.s64 = ctx.r8.s64 + 23248;
	// addi r7,r11,-11932
	ctx.r7.s64 = ctx.r11.s64 + -11932;
	// addi r6,r10,13776
	ctx.r6.s64 = ctx.r10.s64 + 13776;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,3
	ctx.r8.s64 = 3;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83166A94;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26128
	ctx.r3.s64 = ctx.r7.s64 + -26128;
	// bl 0x82ae4088
	ctx.lr = 0x83166AA0;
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

__attribute__((alias("__imp__sub_83166AB0"))) PPC_WEAK_FUNC(sub_83166AB0);
PPC_FUNC_IMPL(__imp__sub_83166AB0) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,13352
	ctx.r4.s64 = ctx.r9.s64 + 13352;
	// addi r3,r8,25824
	ctx.r3.s64 = ctx.r8.s64 + 25824;
	// addi r6,r11,13776
	ctx.r6.s64 = ctx.r11.s64 + 13776;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,17768
	ctx.r5.s64 = ctx.r10.s64 + 17768;
	// bl 0x82d336b8
	ctx.lr = 0x83166AEC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26112
	ctx.r3.s64 = ctx.r7.s64 + -26112;
	// bl 0x82ae4088
	ctx.lr = 0x83166AF8;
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

__attribute__((alias("__imp__sub_83166B08"))) PPC_WEAK_FUNC(sub_83166B08);
PPC_FUNC_IMPL(__imp__sub_83166B08) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,13364
	ctx.r4.s64 = ctx.r9.s64 + 13364;
	// addi r3,r8,22384
	ctx.r3.s64 = ctx.r8.s64 + 22384;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-17240
	ctx.r5.s64 = ctx.r10.s64 + -17240;
	// bl 0x82d336b8
	ctx.lr = 0x83166B44;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26096
	ctx.r3.s64 = ctx.r7.s64 + -26096;
	// bl 0x82ae4088
	ctx.lr = 0x83166B50;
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

__attribute__((alias("__imp__sub_83166B60"))) PPC_WEAK_FUNC(sub_83166B60);
PPC_FUNC_IMPL(__imp__sub_83166B60) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,13388
	ctx.r4.s64 = ctx.r9.s64 + 13388;
	// addi r3,r8,25008
	ctx.r3.s64 = ctx.r8.s64 + 25008;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-17024
	ctx.r5.s64 = ctx.r10.s64 + -17024;
	// bl 0x82d336b8
	ctx.lr = 0x83166B9C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26080
	ctx.r3.s64 = ctx.r7.s64 + -26080;
	// bl 0x82ae4088
	ctx.lr = 0x83166BA8;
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

__attribute__((alias("__imp__sub_83166BB8"))) PPC_WEAK_FUNC(sub_83166BB8);
PPC_FUNC_IMPL(__imp__sub_83166BB8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x83166bec
	if (ctx.cr6.eq) goto loc_83166BEC;
loc_83166BCC:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x83166bec
	if (!ctx.cr6.lt) goto loc_83166BEC;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x83166bcc
	if (!ctx.cr6.eq) goto loc_83166BCC;
loc_83166BEC:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// addi r7,r8,-11684
	ctx.r7.s64 = ctx.r8.s64 + -11684;
	// addi r9,r9,-764
	ctx.r9.s64 = ctx.r9.s64 + -764;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-25912
	ctx.r3.s64 = ctx.r6.s64 + -25912;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,-11684(r8)
	PPC_STORE_U32(ctx.r8.u32 + -11684, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83166C18"))) PPC_WEAK_FUNC(sub_83166C18);
PPC_FUNC_IMPL(__imp__sub_83166C18) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,-11668
	ctx.r3.s64 = ctx.r11.s64 + -11668;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// b 0x82bbe5d8
	sub_82BBE5D8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83166C28"))) PPC_WEAK_FUNC(sub_83166C28);
PPC_FUNC_IMPL(__imp__sub_83166C28) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32060
	ctx.r10.s64 = -2101084160;
	// addi r4,r9,13424
	ctx.r4.s64 = ctx.r9.s64 + 13424;
	// addi r3,r8,24128
	ctx.r3.s64 = ctx.r8.s64 + 24128;
	// addi r6,r11,23728
	ctx.r6.s64 = ctx.r11.s64 + 23728;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,6032
	ctx.r5.s64 = ctx.r10.s64 + 6032;
	// bl 0x82d336b8
	ctx.lr = 0x83166C64;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26064
	ctx.r3.s64 = ctx.r7.s64 + -26064;
	// bl 0x82ae4088
	ctx.lr = 0x83166C70;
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

__attribute__((alias("__imp__sub_83166C80"))) PPC_WEAK_FUNC(sub_83166C80);
PPC_FUNC_IMPL(__imp__sub_83166C80) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,2128
	ctx.r4.s64 = ctx.r9.s64 + 2128;
	// addi r3,r8,25424
	ctx.r3.s64 = ctx.r8.s64 + 25424;
	// addi r6,r11,13776
	ctx.r6.s64 = ctx.r11.s64 + 13776;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-12584
	ctx.r5.s64 = ctx.r10.s64 + -12584;
	// bl 0x82d336b8
	ctx.lr = 0x83166CBC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26048
	ctx.r3.s64 = ctx.r7.s64 + -26048;
	// bl 0x82ae4088
	ctx.lr = 0x83166CC8;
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

__attribute__((alias("__imp__sub_83166CD8"))) PPC_WEAK_FUNC(sub_83166CD8);
PPC_FUNC_IMPL(__imp__sub_83166CD8) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32061
	ctx.r10.s64 = -2101149696;
	// addi r4,r9,13444
	ctx.r4.s64 = ctx.r9.s64 + 13444;
	// addi r3,r8,29472
	ctx.r3.s64 = ctx.r8.s64 + 29472;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,17416
	ctx.r5.s64 = ctx.r10.s64 + 17416;
	// bl 0x82d336b8
	ctx.lr = 0x83166D14;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26032
	ctx.r3.s64 = ctx.r7.s64 + -26032;
	// bl 0x82ae4088
	ctx.lr = 0x83166D20;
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

__attribute__((alias("__imp__sub_83166D30"))) PPC_WEAK_FUNC(sub_83166D30);
PPC_FUNC_IMPL(__imp__sub_83166D30) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r4,r9,13472
	ctx.r4.s64 = ctx.r9.s64 + 13472;
	// addi r3,r8,29792
	ctx.r3.s64 = ctx.r8.s64 + 29792;
	// addi r7,r11,-11752
	ctx.r7.s64 = ctx.r11.s64 + -11752;
	// addi r6,r10,13056
	ctx.r6.s64 = ctx.r10.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,3
	ctx.r8.s64 = 3;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83166D6C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26016
	ctx.r3.s64 = ctx.r7.s64 + -26016;
	// bl 0x82ae4088
	ctx.lr = 0x83166D78;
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

__attribute__((alias("__imp__sub_83166D88"))) PPC_WEAK_FUNC(sub_83166D88);
PPC_FUNC_IMPL(__imp__sub_83166D88) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32060
	ctx.r10.s64 = -2101084160;
	// addi r4,r9,13496
	ctx.r4.s64 = ctx.r9.s64 + 13496;
	// addi r3,r8,21952
	ctx.r3.s64 = ctx.r8.s64 + 21952;
	// addi r6,r11,29792
	ctx.r6.s64 = ctx.r11.s64 + 29792;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,10672
	ctx.r5.s64 = ctx.r10.s64 + 10672;
	// bl 0x82d336b8
	ctx.lr = 0x83166DC4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-26000
	ctx.r3.s64 = ctx.r7.s64 + -26000;
	// bl 0x82ae4088
	ctx.lr = 0x83166DD0;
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

__attribute__((alias("__imp__sub_83166DE0"))) PPC_WEAK_FUNC(sub_83166DE0);
PPC_FUNC_IMPL(__imp__sub_83166DE0) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32060
	ctx.r10.s64 = -2101084160;
	// addi r4,r9,13520
	ctx.r4.s64 = ctx.r9.s64 + 13520;
	// addi r3,r8,21792
	ctx.r3.s64 = ctx.r8.s64 + 21792;
	// addi r6,r11,29792
	ctx.r6.s64 = ctx.r11.s64 + 29792;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,11008
	ctx.r5.s64 = ctx.r10.s64 + 11008;
	// bl 0x82d336b8
	ctx.lr = 0x83166E1C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-25984
	ctx.r3.s64 = ctx.r7.s64 + -25984;
	// bl 0x82ae4088
	ctx.lr = 0x83166E28;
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

__attribute__((alias("__imp__sub_83166E38"))) PPC_WEAK_FUNC(sub_83166E38);
PPC_FUNC_IMPL(__imp__sub_83166E38) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,25904
	ctx.r3.s64 = ctx.r9.s64 + 25904;
	// addi r6,r11,23248
	ctx.r6.s64 = ctx.r11.s64 + 23248;
	// addi r4,r10,13544
	ctx.r4.s64 = ctx.r10.s64 + 13544;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83166E70;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-25968
	ctx.r3.s64 = ctx.r8.s64 + -25968;
	// bl 0x82ae4088
	ctx.lr = 0x83166E7C;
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

__attribute__((alias("__imp__sub_83166E8C"))) PPC_WEAK_FUNC(sub_83166E8C);
PPC_FUNC_IMPL(__imp__sub_83166E8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83166E90"))) PPC_WEAK_FUNC(sub_83166E90);
PPC_FUNC_IMPL(__imp__sub_83166E90) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32060
	ctx.r10.s64 = -2101084160;
	// addi r4,r9,13564
	ctx.r4.s64 = ctx.r9.s64 + 13564;
	// addi r3,r8,22464
	ctx.r3.s64 = ctx.r8.s64 + 22464;
	// addi r6,r11,25904
	ctx.r6.s64 = ctx.r11.s64 + 25904;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,20152
	ctx.r5.s64 = ctx.r10.s64 + 20152;
	// bl 0x82d336b8
	ctx.lr = 0x83166ECC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-25952
	ctx.r3.s64 = ctx.r7.s64 + -25952;
	// bl 0x82ae4088
	ctx.lr = 0x83166ED8;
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

__attribute__((alias("__imp__sub_83166EE8"))) PPC_WEAK_FUNC(sub_83166EE8);
PPC_FUNC_IMPL(__imp__sub_83166EE8) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32060
	ctx.r10.s64 = -2101084160;
	// addi r4,r9,13584
	ctx.r4.s64 = ctx.r9.s64 + 13584;
	// addi r3,r8,22544
	ctx.r3.s64 = ctx.r8.s64 + 22544;
	// addi r6,r11,25904
	ctx.r6.s64 = ctx.r11.s64 + 25904;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,20288
	ctx.r5.s64 = ctx.r10.s64 + 20288;
	// bl 0x82d336b8
	ctx.lr = 0x83166F24;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-25936
	ctx.r3.s64 = ctx.r7.s64 + -25936;
	// bl 0x82ae4088
	ctx.lr = 0x83166F30;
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

__attribute__((alias("__imp__sub_83166F40"))) PPC_WEAK_FUNC(sub_83166F40);
PPC_FUNC_IMPL(__imp__sub_83166F40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// li r10,0
	ctx.r10.s64 = 0;
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25920
	ctx.r3.s64 = ctx.r9.s64 + -25920;
	// stw r10,18988(r11)
	PPC_STORE_U32(ctx.r11.u32 + 18988, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83166F58"))) PPC_WEAK_FUNC(sub_83166F58);
PPC_FUNC_IMPL(__imp__sub_83166F58) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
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
	// addi r5,r11,31088
	ctx.r5.s64 = ctx.r11.s64 + 31088;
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

__attribute__((alias("__imp__sub_83166FA0"))) PPC_WEAK_FUNC(sub_83166FA0);
PPC_FUNC_IMPL(__imp__sub_83166FA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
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
	// addi r5,r11,30864
	ctx.r5.s64 = ctx.r11.s64 + 30864;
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

__attribute__((alias("__imp__sub_83166FE8"))) PPC_WEAK_FUNC(sub_83166FE8);
PPC_FUNC_IMPL(__imp__sub_83166FE8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,31184
	ctx.r8.s64 = ctx.r10.s64 + 31184;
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

__attribute__((alias("__imp__sub_83167008"))) PPC_WEAK_FUNC(sub_83167008);
PPC_FUNC_IMPL(__imp__sub_83167008) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,30960
	ctx.r8.s64 = ctx.r10.s64 + 30960;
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

__attribute__((alias("__imp__sub_83167028"))) PPC_WEAK_FUNC(sub_83167028);
PPC_FUNC_IMPL(__imp__sub_83167028) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,30544
	ctx.r8.s64 = ctx.r10.s64 + 30544;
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

__attribute__((alias("__imp__sub_83167048"))) PPC_WEAK_FUNC(sub_83167048);
PPC_FUNC_IMPL(__imp__sub_83167048) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,30992
	ctx.r8.s64 = ctx.r10.s64 + 30992;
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

__attribute__((alias("__imp__sub_83167068"))) PPC_WEAK_FUNC(sub_83167068);
PPC_FUNC_IMPL(__imp__sub_83167068) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,30576
	ctx.r8.s64 = ctx.r10.s64 + 30576;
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

__attribute__((alias("__imp__sub_83167088"))) PPC_WEAK_FUNC(sub_83167088);
PPC_FUNC_IMPL(__imp__sub_83167088) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,30560
	ctx.r8.s64 = ctx.r10.s64 + 30560;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831670A4"))) PPC_WEAK_FUNC(sub_831670A4);
PPC_FUNC_IMPL(__imp__sub_831670A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831670A8"))) PPC_WEAK_FUNC(sub_831670A8);
PPC_FUNC_IMPL(__imp__sub_831670A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,30976
	ctx.r8.s64 = ctx.r10.s64 + 30976;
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

__attribute__((alias("__imp__sub_831670C8"))) PPC_WEAK_FUNC(sub_831670C8);
PPC_FUNC_IMPL(__imp__sub_831670C8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31942
	ctx.r10.s64 = -2093350912;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,30528
	ctx.r8.s64 = ctx.r10.s64 + 30528;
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

__attribute__((alias("__imp__sub_831670E8"))) PPC_WEAK_FUNC(sub_831670E8);
PPC_FUNC_IMPL(__imp__sub_831670E8) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32058
	ctx.r10.s64 = -2100953088;
	// addi r4,r9,17532
	ctx.r4.s64 = ctx.r9.s64 + 17532;
	// addi r3,r8,31008
	ctx.r3.s64 = ctx.r8.s64 + 31008;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,15192
	ctx.r5.s64 = ctx.r10.s64 + 15192;
	// bl 0x82d336b8
	ctx.lr = 0x83167124;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-25872
	ctx.r3.s64 = ctx.r7.s64 + -25872;
	// bl 0x82ae4088
	ctx.lr = 0x83167130;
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

__attribute__((alias("__imp__sub_83167140"))) PPC_WEAK_FUNC(sub_83167140);
PPC_FUNC_IMPL(__imp__sub_83167140) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32058
	ctx.r10.s64 = -2100953088;
	// addi r4,r9,17556
	ctx.r4.s64 = ctx.r9.s64 + 17556;
	// addi r3,r8,30704
	ctx.r3.s64 = ctx.r8.s64 + 30704;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,15384
	ctx.r5.s64 = ctx.r10.s64 + 15384;
	// bl 0x82d336b8
	ctx.lr = 0x8316717C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-25856
	ctx.r3.s64 = ctx.r7.s64 + -25856;
	// bl 0x82ae4088
	ctx.lr = 0x83167188;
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

__attribute__((alias("__imp__sub_83167198"))) PPC_WEAK_FUNC(sub_83167198);
PPC_FUNC_IMPL(__imp__sub_83167198) {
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
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// lis r8,-31942
	ctx.r8.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32058
	ctx.r10.s64 = -2100953088;
	// addi r4,r9,17580
	ctx.r4.s64 = ctx.r9.s64 + 17580;
	// addi r3,r8,31104
	ctx.r3.s64 = ctx.r8.s64 + 31104;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-8320
	ctx.r5.s64 = ctx.r10.s64 + -8320;
	// bl 0x82d336b8
	ctx.lr = 0x831671D4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-25840
	ctx.r3.s64 = ctx.r7.s64 + -25840;
	// bl 0x82ae4088
	ctx.lr = 0x831671E0;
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

__attribute__((alias("__imp__sub_831671F0"))) PPC_WEAK_FUNC(sub_831671F0);
PPC_FUNC_IMPL(__imp__sub_831671F0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32058
	ctx.r5.s64 = -2100953088;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-11364
	ctx.r7.s64 = ctx.r11.s64 + -11364;
	// addi r6,r10,15008
	ctx.r6.s64 = ctx.r10.s64 + 15008;
	// addi r4,r4,17608
	ctx.r4.s64 = ctx.r4.s64 + 17608;
	// addi r3,r3,30880
	ctx.r3.s64 = ctx.r3.s64 + 30880;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,-1232
	ctx.r5.s64 = ctx.r5.s64 + -1232;
	// bl 0x82d336b8
	ctx.lr = 0x83167230;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25824
	ctx.r3.s64 = ctx.r11.s64 + -25824;
	// bl 0x82ae4088
	ctx.lr = 0x8316723C;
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

__attribute__((alias("__imp__sub_8316724C"))) PPC_WEAK_FUNC(sub_8316724C);
PPC_FUNC_IMPL(__imp__sub_8316724C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83167250"))) PPC_WEAK_FUNC(sub_83167250);
PPC_FUNC_IMPL(__imp__sub_83167250) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32058
	ctx.r5.s64 = -2100953088;
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// lis r3,-31942
	ctx.r3.s64 = -2093350912;
	// addi r7,r11,-11352
	ctx.r7.s64 = ctx.r11.s64 + -11352;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,17628
	ctx.r4.s64 = ctx.r4.s64 + 17628;
	// addi r3,r3,30624
	ctx.r3.s64 = ctx.r3.s64 + 30624;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,-1024
	ctx.r5.s64 = ctx.r5.s64 + -1024;
	// bl 0x82d336b8
	ctx.lr = 0x83167290;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25808
	ctx.r3.s64 = ctx.r11.s64 + -25808;
	// bl 0x82ae4088
	ctx.lr = 0x8316729C;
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

__attribute__((alias("__imp__sub_831672AC"))) PPC_WEAK_FUNC(sub_831672AC);
PPC_FUNC_IMPL(__imp__sub_831672AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831672B0"))) PPC_WEAK_FUNC(sub_831672B0);
PPC_FUNC_IMPL(__imp__sub_831672B0) {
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
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r3,r9,30784
	ctx.r3.s64 = ctx.r9.s64 + 30784;
	// addi r7,r11,-11340
	ctx.r7.s64 = ctx.r11.s64 + -11340;
	// addi r4,r10,17648
	ctx.r4.s64 = ctx.r10.s64 + 17648;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831672E8;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-25792
	ctx.r3.s64 = ctx.r8.s64 + -25792;
	// bl 0x82ae4088
	ctx.lr = 0x831672F4;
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

__attribute__((alias("__imp__sub_83167304"))) PPC_WEAK_FUNC(sub_83167304);
PPC_FUNC_IMPL(__imp__sub_83167304) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83167308"))) PPC_WEAK_FUNC(sub_83167308);
PPC_FUNC_IMPL(__imp__sub_83167308) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316733c
	if (ctx.cr6.eq) goto loc_8316733C;
loc_8316731C:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316733c
	if (!ctx.cr6.lt) goto loc_8316733C;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316731c
	if (!ctx.cr6.eq) goto loc_8316731C;
loc_8316733C:
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// addi r4,r5,-11216
	ctx.r4.s64 = ctx.r5.s64 + -11216;
	// lis r8,-32241
	ctx.r8.s64 = -2112946176;
	// addi r9,r9,14860
	ctx.r9.s64 = ctx.r9.s64 + 14860;
	// addi r8,r8,15784
	ctx.r8.s64 = ctx.r8.s64 + 15784;
	// li r7,0
	ctx.r7.s64 = 0;
	// stw r10,4(r4)
	PPC_STORE_U32(ctx.r4.u32 + 4, ctx.r10.u32);
	// li r6,0
	ctx.r6.s64 = 0;
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r4,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r4.u32);
	// lis r3,-31976
	ctx.r3.s64 = -2095579136;
	// stw r9,-11216(r5)
	PPC_STORE_U32(ctx.r5.u32 + -11216, ctx.r9.u32);
	// stw r8,20(r4)
	PPC_STORE_U32(ctx.r4.u32 + 20, ctx.r8.u32);
	// stw r7,16(r4)
	PPC_STORE_U32(ctx.r4.u32 + 16, ctx.r7.u32);
	// addi r3,r3,-25776
	ctx.r3.s64 = ctx.r3.s64 + -25776;
	// stw r6,24(r4)
	PPC_STORE_U32(ctx.r4.u32 + 24, ctx.r6.u32);
	// stw r10,28(r4)
	PPC_STORE_U32(ctx.r4.u32 + 28, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316738C"))) PPC_WEAK_FUNC(sub_8316738C);
PPC_FUNC_IMPL(__imp__sub_8316738C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83167390"))) PPC_WEAK_FUNC(sub_83167390);
PPC_FUNC_IMPL(__imp__sub_83167390) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25752
	ctx.r3.s64 = ctx.r11.s64 + -25752;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316739C"))) PPC_WEAK_FUNC(sub_8316739C);
PPC_FUNC_IMPL(__imp__sub_8316739C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831673A0"))) PPC_WEAK_FUNC(sub_831673A0);
PPC_FUNC_IMPL(__imp__sub_831673A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// lis r9,-31942
	ctx.r9.s64 = -2093350912;
	// addi r5,r11,-10304
	ctx.r5.s64 = ctx.r11.s64 + -10304;
	// addi r4,r10,17664
	ctx.r4.s64 = ctx.r10.s64 + 17664;
	// addi r3,r9,30592
	ctx.r3.s64 = ctx.r9.s64 + 30592;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831673BC"))) PPC_WEAK_FUNC(sub_831673BC);
PPC_FUNC_IMPL(__imp__sub_831673BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831673C0"))) PPC_WEAK_FUNC(sub_831673C0);
PPC_FUNC_IMPL(__imp__sub_831673C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31941
	ctx.r11.s64 = -2093285376;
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
	// addi r5,r11,-15792
	ctx.r5.s64 = ctx.r11.s64 + -15792;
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

__attribute__((alias("__imp__sub_83167408"))) PPC_WEAK_FUNC(sub_83167408);
PPC_FUNC_IMPL(__imp__sub_83167408) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31941
	ctx.r11.s64 = -2093285376;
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
	// addi r5,r11,-15872
	ctx.r5.s64 = ctx.r11.s64 + -15872;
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

__attribute__((alias("__imp__sub_83167450"))) PPC_WEAK_FUNC(sub_83167450);
PPC_FUNC_IMPL(__imp__sub_83167450) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,-15760
	ctx.r8.s64 = ctx.r10.s64 + -15760;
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

__attribute__((alias("__imp__sub_83167470"))) PPC_WEAK_FUNC(sub_83167470);
PPC_FUNC_IMPL(__imp__sub_83167470) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-15856
	ctx.r8.s64 = ctx.r10.s64 + -15856;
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

__attribute__((alias("__imp__sub_83167490"))) PPC_WEAK_FUNC(sub_83167490);
PPC_FUNC_IMPL(__imp__sub_83167490) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,-16544
	ctx.r8.s64 = ctx.r10.s64 + -16544;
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

__attribute__((alias("__imp__sub_831674B0"))) PPC_WEAK_FUNC(sub_831674B0);
PPC_FUNC_IMPL(__imp__sub_831674B0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,-15824
	ctx.r8.s64 = ctx.r10.s64 + -15824;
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

__attribute__((alias("__imp__sub_831674D0"))) PPC_WEAK_FUNC(sub_831674D0);
PPC_FUNC_IMPL(__imp__sub_831674D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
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

__attribute__((alias("__imp__sub_831674F0"))) PPC_WEAK_FUNC(sub_831674F0);
PPC_FUNC_IMPL(__imp__sub_831674F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-16512
	ctx.r8.s64 = ctx.r10.s64 + -16512;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316750C"))) PPC_WEAK_FUNC(sub_8316750C);
PPC_FUNC_IMPL(__imp__sub_8316750C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83167510"))) PPC_WEAK_FUNC(sub_83167510);
PPC_FUNC_IMPL(__imp__sub_83167510) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-15840
	ctx.r8.s64 = ctx.r10.s64 + -15840;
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

__attribute__((alias("__imp__sub_83167530"))) PPC_WEAK_FUNC(sub_83167530);
PPC_FUNC_IMPL(__imp__sub_83167530) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-16592
	ctx.r8.s64 = ctx.r10.s64 + -16592;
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

__attribute__((alias("__imp__sub_83167550"))) PPC_WEAK_FUNC(sub_83167550);
PPC_FUNC_IMPL(__imp__sub_83167550) {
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
	// lis r11,-31941
	ctx.r11.s64 = -2093285376;
	// addi r3,r11,-16576
	ctx.r3.s64 = ctx.r11.s64 + -16576;
	// bl 0x82cf60b8
	ctx.lr = 0x83167568;
	sub_82CF60B8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-25728
	ctx.r3.s64 = ctx.r10.s64 + -25728;
	// bl 0x82ae4088
	ctx.lr = 0x83167574;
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

__attribute__((alias("__imp__sub_83167584"))) PPC_WEAK_FUNC(sub_83167584);
PPC_FUNC_IMPL(__imp__sub_83167584) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83167588"))) PPC_WEAK_FUNC(sub_83167588);
PPC_FUNC_IMPL(__imp__sub_83167588) {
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
	// lis r11,-31941
	ctx.r11.s64 = -2093285376;
	// addi r3,r11,-16016
	ctx.r3.s64 = ctx.r11.s64 + -16016;
	// bl 0x82cf60b8
	ctx.lr = 0x831675A0;
	sub_82CF60B8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-25712
	ctx.r3.s64 = ctx.r10.s64 + -25712;
	// bl 0x82ae4088
	ctx.lr = 0x831675AC;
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

__attribute__((alias("__imp__sub_831675BC"))) PPC_WEAK_FUNC(sub_831675BC);
PPC_FUNC_IMPL(__imp__sub_831675BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831675C0"))) PPC_WEAK_FUNC(sub_831675C0);
PPC_FUNC_IMPL(__imp__sub_831675C0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34cc
	ctx.lr = 0x831675C8;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31941
	ctx.r11.s64 = -2093285376;
	// li r30,22
	ctx.r30.s64 = 22;
	// addi r31,r11,-16496
	ctx.r31.s64 = ctx.r11.s64 + -16496;
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// addi r29,r11,19092
	ctx.r29.s64 = ctx.r11.s64 + 19092;
loc_831675E0:
	// stw r29,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r29.u32);
	// addi r3,r31,12
	ctx.r3.s64 = ctx.r31.s64 + 12;
	// bl 0x82bbd060
	ctx.lr = 0x831675EC;
	sub_82BBD060(ctx, base);
	// addic. r30,r30,-1
	ctx.xer.ca = ctx.r30.u32 > 0;
	ctx.r30.s64 = ctx.r30.s64 + -1;
	ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
	// addi r31,r31,20
	ctx.r31.s64 = ctx.r31.s64 + 20;
	// bge 0x831675e0
	if (!ctx.cr0.lt) goto loc_831675E0;
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25696
	ctx.r3.s64 = ctx.r11.s64 + -25696;
	// bl 0x82ae4088
	ctx.lr = 0x83167604;
	sub_82AE4088(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316760C"))) PPC_WEAK_FUNC(sub_8316760C);
PPC_FUNC_IMPL(__imp__sub_8316760C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83167610"))) PPC_WEAK_FUNC(sub_83167610);
PPC_FUNC_IMPL(__imp__sub_83167610) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32237
	ctx.r11.s64 = -2112684032;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r1,-16
	ctx.r9.s64 = ctx.r1.s64 + -16;
	// addi r8,r10,-15728
	ctx.r8.s64 = ctx.r10.s64 + -15728;
	// lfs f0,-19812(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + -19812);
	ctx.f0.f64 = double(temp.f32);
	// stfs f0,-16(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -16, temp.u32);
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83167634"))) PPC_WEAK_FUNC(sub_83167634);
PPC_FUNC_IMPL(__imp__sub_83167634) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83167638"))) PPC_WEAK_FUNC(sub_83167638);
PPC_FUNC_IMPL(__imp__sub_83167638) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32237
	ctx.r11.s64 = -2112684032;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r1,-16
	ctx.r9.s64 = ctx.r1.s64 + -16;
	// addi r8,r10,-15744
	ctx.r8.s64 = ctx.r10.s64 + -15744;
	// lfs f0,-19812(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + -19812);
	ctx.f0.f64 = double(temp.f32);
	// stfs f0,-16(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -16, temp.u32);
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316765C"))) PPC_WEAK_FUNC(sub_8316765C);
PPC_FUNC_IMPL(__imp__sub_8316765C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83167660"))) PPC_WEAK_FUNC(sub_83167660);
PPC_FUNC_IMPL(__imp__sub_83167660) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34c4
	ctx.lr = 0x83167668;
	__savegprlr_27(ctx, base);
	// stfd f29,-72(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -72, ctx.f29.u64);
	// stfd f30,-64(r1)
	PPC_STORE_U64(ctx.r1.u32 + -64, ctx.f30.u64);
	// stfd f31,-56(r1)
	PPC_STORE_U64(ctx.r1.u32 + -56, ctx.f31.u64);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r29,-31956
	ctx.r29.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r31,r29,-10732
	ctx.r31.s64 = ctx.r29.s64 + -10732;
	// addi r4,r11,-32228
	ctx.r4.s64 = ctx.r11.s64 + -32228;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r31,12
	ctx.r3.s64 = ctx.r31.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167694;
	sub_82BBD8A8(ctx, base);
	// lis r7,-32256
	ctx.r7.s64 = -2113929216;
	// lis r10,-32245
	ctx.r10.s64 = -2113208320;
	// lis r9,-32245
	ctx.r9.s64 = -2113208320;
	// addi r28,r10,30324
	ctx.r28.s64 = ctx.r10.s64 + 30324;
	// addi r27,r9,30324
	ctx.r27.s64 = ctx.r9.s64 + 30324;
	// lfs f31,9884(r7)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r7.u32 + 9884);
	ctx.f31.f64 = double(temp.f32);
	// li r30,-1
	ctx.r30.s64 = -1;
	// li r10,0
	ctx.r10.s64 = 0;
	// stfs f31,48(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 48, temp.u32);
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,52(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 52, temp.u32);
	// addi r6,r31,72
	ctx.r6.s64 = ctx.r31.s64 + 72;
	// stw r28,-10732(r29)
	PPC_STORE_U32(ctx.r29.u32 + -10732, ctx.r28.u32);
	// stw r10,44(r31)
	PPC_STORE_U32(ctx.r31.u32 + 44, ctx.r10.u32);
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// stw r30,56(r31)
	PPC_STORE_U32(ctx.r31.u32 + 56, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,60(r31)
	PPC_STORE_U32(ctx.r31.u32 + 60, ctx.r27.u32);
	// addi r4,r4,-32244
	ctx.r4.s64 = ctx.r4.s64 + -32244;
	// stw r7,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r7.u32);
	// addi r3,r31,72
	ctx.r3.s64 = ctx.r31.s64 + 72;
	// stw r6,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r6.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x831676FC;
	sub_82BBD8A8(ctx, base);
	// li r10,1
	ctx.r10.s64 = 1;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,108(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 108, temp.u32);
	// addi r6,r31,132
	ctx.r6.s64 = ctx.r31.s64 + 132;
	// stfs f31,112(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 112, temp.u32);
	// stw r28,60(r31)
	PPC_STORE_U32(ctx.r31.u32 + 60, ctx.r28.u32);
	// lis r3,-32240
	ctx.r3.s64 = -2112880640;
	// stw r30,116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 116, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r10,104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 104, ctx.r10.u32);
	// addi r4,r3,-32260
	ctx.r4.s64 = ctx.r3.s64 + -32260;
	// stw r27,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r27.u32);
	// addi r3,r31,132
	ctx.r3.s64 = ctx.r31.s64 + 132;
	// stw r7,124(r31)
	PPC_STORE_U32(ctx.r31.u32 + 124, ctx.r7.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r6,128(r31)
	PPC_STORE_U32(ctx.r31.u32 + 128, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167748;
	sub_82BBD8A8(ctx, base);
	// li r10,2
	ctx.r10.s64 = 2;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,168(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 168, temp.u32);
	// addi r6,r31,192
	ctx.r6.s64 = ctx.r31.s64 + 192;
	// stfs f31,172(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 172, temp.u32);
	// stw r28,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r28.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r30,176(r31)
	PPC_STORE_U32(ctx.r31.u32 + 176, ctx.r30.u32);
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// stw r10,164(r31)
	PPC_STORE_U32(ctx.r31.u32 + 164, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,180(r31)
	PPC_STORE_U32(ctx.r31.u32 + 180, ctx.r27.u32);
	// addi r4,r11,-32276
	ctx.r4.s64 = ctx.r11.s64 + -32276;
	// stw r7,184(r31)
	PPC_STORE_U32(ctx.r31.u32 + 184, ctx.r7.u32);
	// addi r3,r31,192
	ctx.r3.s64 = ctx.r31.s64 + 192;
	// stw r6,188(r31)
	PPC_STORE_U32(ctx.r31.u32 + 188, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167794;
	sub_82BBD8A8(ctx, base);
	// li r10,3
	ctx.r10.s64 = 3;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stfs f31,228(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 228, temp.u32);
	// stw r10,224(r31)
	PPC_STORE_U32(ctx.r31.u32 + 224, ctx.r10.u32);
	// stfs f31,232(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 232, temp.u32);
	// stw r28,180(r31)
	PPC_STORE_U32(ctx.r31.u32 + 180, ctx.r28.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// li r11,32
	ctx.r11.s64 = 32;
	// addi r10,r31,252
	ctx.r10.s64 = ctx.r31.s64 + 252;
	// stw r30,236(r31)
	PPC_STORE_U32(ctx.r31.u32 + 236, ctx.r30.u32);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// stw r27,240(r31)
	PPC_STORE_U32(ctx.r31.u32 + 240, ctx.r27.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r11,244(r31)
	PPC_STORE_U32(ctx.r31.u32 + 244, ctx.r11.u32);
	// addi r4,r9,-32292
	ctx.r4.s64 = ctx.r9.s64 + -32292;
	// stw r10,248(r31)
	PPC_STORE_U32(ctx.r31.u32 + 248, ctx.r10.u32);
	// addi r3,r31,252
	ctx.r3.s64 = ctx.r31.s64 + 252;
	// bl 0x82bbd8a8
	ctx.lr = 0x831677E0;
	sub_82BBD8A8(ctx, base);
	// li r10,4
	ctx.r10.s64 = 4;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,288(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 288, temp.u32);
	// addi r6,r31,312
	ctx.r6.s64 = ctx.r31.s64 + 312;
	// stfs f31,292(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 292, temp.u32);
	// stw r28,240(r31)
	PPC_STORE_U32(ctx.r31.u32 + 240, ctx.r28.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// stw r30,296(r31)
	PPC_STORE_U32(ctx.r31.u32 + 296, ctx.r30.u32);
	// lis r8,-32240
	ctx.r8.s64 = -2112880640;
	// stw r10,284(r31)
	PPC_STORE_U32(ctx.r31.u32 + 284, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,300(r31)
	PPC_STORE_U32(ctx.r31.u32 + 300, ctx.r27.u32);
	// addi r4,r8,-32308
	ctx.r4.s64 = ctx.r8.s64 + -32308;
	// stw r7,304(r31)
	PPC_STORE_U32(ctx.r31.u32 + 304, ctx.r7.u32);
	// addi r3,r31,312
	ctx.r3.s64 = ctx.r31.s64 + 312;
	// stw r6,308(r31)
	PPC_STORE_U32(ctx.r31.u32 + 308, ctx.r6.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x8316782C;
	sub_82BBD8A8(ctx, base);
	// li r10,5
	ctx.r10.s64 = 5;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,348(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 348, temp.u32);
	// addi r6,r31,372
	ctx.r6.s64 = ctx.r31.s64 + 372;
	// stfs f31,352(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 352, temp.u32);
	// stw r28,300(r31)
	PPC_STORE_U32(ctx.r31.u32 + 300, ctx.r28.u32);
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// stw r30,356(r31)
	PPC_STORE_U32(ctx.r31.u32 + 356, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r10,344(r31)
	PPC_STORE_U32(ctx.r31.u32 + 344, ctx.r10.u32);
	// addi r4,r4,-32324
	ctx.r4.s64 = ctx.r4.s64 + -32324;
	// stw r27,360(r31)
	PPC_STORE_U32(ctx.r31.u32 + 360, ctx.r27.u32);
	// addi r3,r31,372
	ctx.r3.s64 = ctx.r31.s64 + 372;
	// stw r7,364(r31)
	PPC_STORE_U32(ctx.r31.u32 + 364, ctx.r7.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r6,368(r31)
	PPC_STORE_U32(ctx.r31.u32 + 368, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167878;
	sub_82BBD8A8(ctx, base);
	// li r10,6
	ctx.r10.s64 = 6;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,408(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 408, temp.u32);
	// addi r6,r31,432
	ctx.r6.s64 = ctx.r31.s64 + 432;
	// stfs f31,412(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 412, temp.u32);
	// stw r28,360(r31)
	PPC_STORE_U32(ctx.r31.u32 + 360, ctx.r28.u32);
	// lis r3,-32240
	ctx.r3.s64 = -2112880640;
	// stw r30,416(r31)
	PPC_STORE_U32(ctx.r31.u32 + 416, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r10,404(r31)
	PPC_STORE_U32(ctx.r31.u32 + 404, ctx.r10.u32);
	// addi r4,r3,-32340
	ctx.r4.s64 = ctx.r3.s64 + -32340;
	// stw r27,420(r31)
	PPC_STORE_U32(ctx.r31.u32 + 420, ctx.r27.u32);
	// addi r3,r31,432
	ctx.r3.s64 = ctx.r31.s64 + 432;
	// stw r7,424(r31)
	PPC_STORE_U32(ctx.r31.u32 + 424, ctx.r7.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r6,428(r31)
	PPC_STORE_U32(ctx.r31.u32 + 428, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x831678C4;
	sub_82BBD8A8(ctx, base);
	// li r10,7
	ctx.r10.s64 = 7;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,468(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 468, temp.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r10,464(r31)
	PPC_STORE_U32(ctx.r31.u32 + 464, ctx.r10.u32);
	// stfs f31,472(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 472, temp.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// stw r28,420(r31)
	PPC_STORE_U32(ctx.r31.u32 + 420, ctx.r28.u32);
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// addi r11,r31,492
	ctx.r11.s64 = ctx.r31.s64 + 492;
	// stw r30,476(r31)
	PPC_STORE_U32(ctx.r31.u32 + 476, ctx.r30.u32);
	// lis r10,-32240
	ctx.r10.s64 = -2112880640;
	// stw r27,480(r31)
	PPC_STORE_U32(ctx.r31.u32 + 480, ctx.r27.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r7,484(r31)
	PPC_STORE_U32(ctx.r31.u32 + 484, ctx.r7.u32);
	// stw r11,488(r31)
	PPC_STORE_U32(ctx.r31.u32 + 488, ctx.r11.u32);
	// addi r4,r10,-32364
	ctx.r4.s64 = ctx.r10.s64 + -32364;
	// addi r3,r31,492
	ctx.r3.s64 = ctx.r31.s64 + 492;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167910;
	sub_82BBD8A8(ctx, base);
	// li r11,8
	ctx.r11.s64 = 8;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,528(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 528, temp.u32);
	// addi r6,r31,552
	ctx.r6.s64 = ctx.r31.s64 + 552;
	// stfs f31,532(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 532, temp.u32);
	// stw r28,480(r31)
	PPC_STORE_U32(ctx.r31.u32 + 480, ctx.r28.u32);
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// stw r30,536(r31)
	PPC_STORE_U32(ctx.r31.u32 + 536, ctx.r30.u32);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// stw r11,524(r31)
	PPC_STORE_U32(ctx.r31.u32 + 524, ctx.r11.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,540(r31)
	PPC_STORE_U32(ctx.r31.u32 + 540, ctx.r27.u32);
	// addi r4,r9,-32388
	ctx.r4.s64 = ctx.r9.s64 + -32388;
	// stw r7,544(r31)
	PPC_STORE_U32(ctx.r31.u32 + 544, ctx.r7.u32);
	// addi r3,r31,552
	ctx.r3.s64 = ctx.r31.s64 + 552;
	// stw r6,548(r31)
	PPC_STORE_U32(ctx.r31.u32 + 548, ctx.r6.u32);
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x8316795C;
	sub_82BBD8A8(ctx, base);
	// li r10,9
	ctx.r10.s64 = 9;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,588(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 588, temp.u32);
	// addi r6,r31,612
	ctx.r6.s64 = ctx.r31.s64 + 612;
	// stfs f31,592(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 592, temp.u32);
	// stw r28,540(r31)
	PPC_STORE_U32(ctx.r31.u32 + 540, ctx.r28.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// stw r30,596(r31)
	PPC_STORE_U32(ctx.r31.u32 + 596, ctx.r30.u32);
	// lis r8,-32240
	ctx.r8.s64 = -2112880640;
	// stw r10,584(r31)
	PPC_STORE_U32(ctx.r31.u32 + 584, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,600(r31)
	PPC_STORE_U32(ctx.r31.u32 + 600, ctx.r27.u32);
	// addi r4,r8,-32412
	ctx.r4.s64 = ctx.r8.s64 + -32412;
	// stw r7,604(r31)
	PPC_STORE_U32(ctx.r31.u32 + 604, ctx.r7.u32);
	// addi r3,r31,612
	ctx.r3.s64 = ctx.r31.s64 + 612;
	// stw r6,608(r31)
	PPC_STORE_U32(ctx.r31.u32 + 608, ctx.r6.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x831679A8;
	sub_82BBD8A8(ctx, base);
	// li r10,10
	ctx.r10.s64 = 10;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,648(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 648, temp.u32);
	// addi r6,r31,672
	ctx.r6.s64 = ctx.r31.s64 + 672;
	// stfs f31,652(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 652, temp.u32);
	// stw r28,600(r31)
	PPC_STORE_U32(ctx.r31.u32 + 600, ctx.r28.u32);
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// stw r30,656(r31)
	PPC_STORE_U32(ctx.r31.u32 + 656, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r10,644(r31)
	PPC_STORE_U32(ctx.r31.u32 + 644, ctx.r10.u32);
	// addi r4,r4,-32436
	ctx.r4.s64 = ctx.r4.s64 + -32436;
	// stw r27,660(r31)
	PPC_STORE_U32(ctx.r31.u32 + 660, ctx.r27.u32);
	// addi r3,r31,672
	ctx.r3.s64 = ctx.r31.s64 + 672;
	// stw r7,664(r31)
	PPC_STORE_U32(ctx.r31.u32 + 664, ctx.r7.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r6,668(r31)
	PPC_STORE_U32(ctx.r31.u32 + 668, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x831679F4;
	sub_82BBD8A8(ctx, base);
	// li r10,11
	ctx.r10.s64 = 11;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,708(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 708, temp.u32);
	// addi r6,r31,732
	ctx.r6.s64 = ctx.r31.s64 + 732;
	// stfs f31,712(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 712, temp.u32);
	// stw r28,660(r31)
	PPC_STORE_U32(ctx.r31.u32 + 660, ctx.r28.u32);
	// lis r3,-32240
	ctx.r3.s64 = -2112880640;
	// stw r10,704(r31)
	PPC_STORE_U32(ctx.r31.u32 + 704, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r30,716(r31)
	PPC_STORE_U32(ctx.r31.u32 + 716, ctx.r30.u32);
	// addi r4,r3,-32460
	ctx.r4.s64 = ctx.r3.s64 + -32460;
	// stw r27,720(r31)
	PPC_STORE_U32(ctx.r31.u32 + 720, ctx.r27.u32);
	// addi r3,r31,732
	ctx.r3.s64 = ctx.r31.s64 + 732;
	// stw r7,724(r31)
	PPC_STORE_U32(ctx.r31.u32 + 724, ctx.r7.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r6,728(r31)
	PPC_STORE_U32(ctx.r31.u32 + 728, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167A40;
	sub_82BBD8A8(ctx, base);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// li r10,12
	ctx.r10.s64 = 12;
	// stfs f31,768(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 768, temp.u32);
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,772(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 772, temp.u32);
	// addi r6,r31,792
	ctx.r6.s64 = ctx.r31.s64 + 792;
	// stw r28,720(r31)
	PPC_STORE_U32(ctx.r31.u32 + 720, ctx.r28.u32);
	// stw r30,776(r31)
	PPC_STORE_U32(ctx.r31.u32 + 776, ctx.r30.u32);
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// stw r10,764(r31)
	PPC_STORE_U32(ctx.r31.u32 + 764, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,780(r31)
	PPC_STORE_U32(ctx.r31.u32 + 780, ctx.r27.u32);
	// addi r4,r11,-32484
	ctx.r4.s64 = ctx.r11.s64 + -32484;
	// stw r7,784(r31)
	PPC_STORE_U32(ctx.r31.u32 + 784, ctx.r7.u32);
	// addi r3,r31,792
	ctx.r3.s64 = ctx.r31.s64 + 792;
	// stw r6,788(r31)
	PPC_STORE_U32(ctx.r31.u32 + 788, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167A8C;
	sub_82BBD8A8(ctx, base);
	// li r10,13
	ctx.r10.s64 = 13;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,828(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 828, temp.u32);
	// addi r6,r31,852
	ctx.r6.s64 = ctx.r31.s64 + 852;
	// stw r10,824(r31)
	PPC_STORE_U32(ctx.r31.u32 + 824, ctx.r10.u32);
	// stfs f31,832(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 832, temp.u32);
	// stw r28,780(r31)
	PPC_STORE_U32(ctx.r31.u32 + 780, ctx.r28.u32);
	// stw r30,836(r31)
	PPC_STORE_U32(ctx.r31.u32 + 836, ctx.r30.u32);
	// lis r10,-32240
	ctx.r10.s64 = -2112880640;
	// stw r27,840(r31)
	PPC_STORE_U32(ctx.r31.u32 + 840, ctx.r27.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r7,844(r31)
	PPC_STORE_U32(ctx.r31.u32 + 844, ctx.r7.u32);
	// addi r4,r10,-32508
	ctx.r4.s64 = ctx.r10.s64 + -32508;
	// stw r6,848(r31)
	PPC_STORE_U32(ctx.r31.u32 + 848, ctx.r6.u32);
	// addi r3,r31,852
	ctx.r3.s64 = ctx.r31.s64 + 852;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167AD8;
	sub_82BBD8A8(ctx, base);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// li r10,14
	ctx.r10.s64 = 14;
	// stfs f31,888(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 888, temp.u32);
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,892(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 892, temp.u32);
	// addi r11,r31,912
	ctx.r11.s64 = ctx.r31.s64 + 912;
	// stw r28,840(r31)
	PPC_STORE_U32(ctx.r31.u32 + 840, ctx.r28.u32);
	// stw r30,896(r31)
	PPC_STORE_U32(ctx.r31.u32 + 896, ctx.r30.u32);
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// stw r10,884(r31)
	PPC_STORE_U32(ctx.r31.u32 + 884, ctx.r10.u32);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// stw r27,900(r31)
	PPC_STORE_U32(ctx.r31.u32 + 900, ctx.r27.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r7,904(r31)
	PPC_STORE_U32(ctx.r31.u32 + 904, ctx.r7.u32);
	// addi r4,r9,-32532
	ctx.r4.s64 = ctx.r9.s64 + -32532;
	// stw r11,908(r31)
	PPC_STORE_U32(ctx.r31.u32 + 908, ctx.r11.u32);
	// addi r3,r31,912
	ctx.r3.s64 = ctx.r31.s64 + 912;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167B24;
	sub_82BBD8A8(ctx, base);
	// li r10,15
	ctx.r10.s64 = 15;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,948(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 948, temp.u32);
	// addi r6,r31,972
	ctx.r6.s64 = ctx.r31.s64 + 972;
	// stfs f31,952(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 952, temp.u32);
	// stw r28,900(r31)
	PPC_STORE_U32(ctx.r31.u32 + 900, ctx.r28.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// stw r30,956(r31)
	PPC_STORE_U32(ctx.r31.u32 + 956, ctx.r30.u32);
	// lis r8,-32240
	ctx.r8.s64 = -2112880640;
	// stw r10,944(r31)
	PPC_STORE_U32(ctx.r31.u32 + 944, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,960(r31)
	PPC_STORE_U32(ctx.r31.u32 + 960, ctx.r27.u32);
	// addi r4,r8,-32556
	ctx.r4.s64 = ctx.r8.s64 + -32556;
	// stw r7,964(r31)
	PPC_STORE_U32(ctx.r31.u32 + 964, ctx.r7.u32);
	// addi r3,r31,972
	ctx.r3.s64 = ctx.r31.s64 + 972;
	// stw r6,968(r31)
	PPC_STORE_U32(ctx.r31.u32 + 968, ctx.r6.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167B70;
	sub_82BBD8A8(ctx, base);
	// stfs f31,1008(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1008, temp.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// li r10,16
	ctx.r10.s64 = 16;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// li r7,32
	ctx.r7.s64 = 32;
	// addi r6,r31,1032
	ctx.r6.s64 = ctx.r31.s64 + 1032;
	// stfs f31,1012(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1012, temp.u32);
	// stw r28,960(r31)
	PPC_STORE_U32(ctx.r31.u32 + 960, ctx.r28.u32);
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// stw r10,1004(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1004, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r30,1016(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1016, ctx.r30.u32);
	// addi r4,r4,-32580
	ctx.r4.s64 = ctx.r4.s64 + -32580;
	// stw r27,1020(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1020, ctx.r27.u32);
	// addi r3,r31,1032
	ctx.r3.s64 = ctx.r31.s64 + 1032;
	// stw r7,1024(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1024, ctx.r7.u32);
	// stw r6,1028(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1028, ctx.r6.u32);
	// bl 0x82bbd8a8
	ctx.lr = 0x83167BBC;
	sub_82BBD8A8(ctx, base);
	// li r10,17
	ctx.r10.s64 = 17;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1068(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1068, temp.u32);
	// addi r6,r31,1092
	ctx.r6.s64 = ctx.r31.s64 + 1092;
	// stfs f31,1072(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1072, temp.u32);
	// stw r28,1020(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1020, ctx.r28.u32);
	// lis r3,-32240
	ctx.r3.s64 = -2112880640;
	// stw r30,1076(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1076, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r10,1064(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1064, ctx.r10.u32);
	// addi r4,r3,-32604
	ctx.r4.s64 = ctx.r3.s64 + -32604;
	// stw r27,1080(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1080, ctx.r27.u32);
	// addi r3,r31,1092
	ctx.r3.s64 = ctx.r31.s64 + 1092;
	// stw r7,1084(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1084, ctx.r7.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r6,1088(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1088, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167C08;
	sub_82BBD8A8(ctx, base);
	// li r10,18
	ctx.r10.s64 = 18;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stfs f31,1128(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1128, temp.u32);
	// stw r10,1124(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1124, ctx.r10.u32);
	// li r11,32
	ctx.r11.s64 = 32;
	// addi r10,r31,1152
	ctx.r10.s64 = ctx.r31.s64 + 1152;
	// stfs f31,1132(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1132, temp.u32);
	// stw r28,1080(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1080, ctx.r28.u32);
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// stw r30,1136(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1136, ctx.r30.u32);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// stw r27,1140(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1140, ctx.r27.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r11,1144(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1144, ctx.r11.u32);
	// addi r4,r9,-32628
	ctx.r4.s64 = ctx.r9.s64 + -32628;
	// stw r10,1148(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1148, ctx.r10.u32);
	// addi r3,r31,1152
	ctx.r3.s64 = ctx.r31.s64 + 1152;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167C54;
	sub_82BBD8A8(ctx, base);
	// li r10,19
	ctx.r10.s64 = 19;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1188(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1188, temp.u32);
	// addi r6,r31,1212
	ctx.r6.s64 = ctx.r31.s64 + 1212;
	// stfs f31,1192(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1192, temp.u32);
	// stw r28,1140(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1140, ctx.r28.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// stw r30,1196(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1196, ctx.r30.u32);
	// lis r8,-32240
	ctx.r8.s64 = -2112880640;
	// stw r10,1184(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1184, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,1200(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1200, ctx.r27.u32);
	// addi r4,r8,-32652
	ctx.r4.s64 = ctx.r8.s64 + -32652;
	// stw r7,1204(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1204, ctx.r7.u32);
	// addi r3,r31,1212
	ctx.r3.s64 = ctx.r31.s64 + 1212;
	// stw r6,1208(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1208, ctx.r6.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167CA0;
	sub_82BBD8A8(ctx, base);
	// li r10,20
	ctx.r10.s64 = 20;
	// stfs f31,1248(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1248, temp.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stfs f31,1252(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1252, temp.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// stw r28,1200(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1200, ctx.r28.u32);
	// li r7,32
	ctx.r7.s64 = 32;
	// stw r10,1244(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1244, ctx.r10.u32);
	// addi r6,r31,1272
	ctx.r6.s64 = ctx.r31.s64 + 1272;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// stw r30,1256(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1256, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,1260(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1260, ctx.r27.u32);
	// addi r4,r4,-32676
	ctx.r4.s64 = ctx.r4.s64 + -32676;
	// stw r7,1264(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1264, ctx.r7.u32);
	// addi r3,r31,1272
	ctx.r3.s64 = ctx.r31.s64 + 1272;
	// stw r6,1268(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1268, ctx.r6.u32);
	// bl 0x82bbd8a8
	ctx.lr = 0x83167CEC;
	sub_82BBD8A8(ctx, base);
	// li r10,21
	ctx.r10.s64 = 21;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1308(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1308, temp.u32);
	// addi r6,r31,1332
	ctx.r6.s64 = ctx.r31.s64 + 1332;
	// stfs f31,1312(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1312, temp.u32);
	// stw r28,1260(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1260, ctx.r28.u32);
	// lis r3,-32240
	ctx.r3.s64 = -2112880640;
	// stw r30,1316(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1316, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r10,1304(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1304, ctx.r10.u32);
	// addi r4,r3,-32700
	ctx.r4.s64 = ctx.r3.s64 + -32700;
	// stw r27,1320(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1320, ctx.r27.u32);
	// addi r3,r31,1332
	ctx.r3.s64 = ctx.r31.s64 + 1332;
	// stw r7,1324(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1324, ctx.r7.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r6,1328(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1328, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167D38;
	sub_82BBD8A8(ctx, base);
	// li r10,22
	ctx.r10.s64 = 22;
	// mr r9,r27
	ctx.r9.u64 = ctx.r27.u64;
	// stfs f31,1368(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1368, temp.u32);
	// stw r10,1364(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1364, ctx.r10.u32);
	// li r10,32
	ctx.r10.s64 = 32;
	// addi r9,r31,1392
	ctx.r9.s64 = ctx.r31.s64 + 1392;
	// stfs f31,1372(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1372, temp.u32);
	// stw r28,1320(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1320, ctx.r28.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r27,1380(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1380, ctx.r27.u32);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r30,1376(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1376, ctx.r30.u32);
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// stw r10,1384(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1384, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r9,1388(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1388, ctx.r9.u32);
	// addi r4,r11,-32724
	ctx.r4.s64 = ctx.r11.s64 + -32724;
	// addi r3,r31,1392
	ctx.r3.s64 = ctx.r31.s64 + 1392;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167D84;
	sub_82BBD8A8(ctx, base);
	// li r10,23
	ctx.r10.s64 = 23;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1428(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1428, temp.u32);
	// addi r6,r31,1452
	ctx.r6.s64 = ctx.r31.s64 + 1452;
	// stw r10,1424(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1424, ctx.r10.u32);
	// stfs f31,1432(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1432, temp.u32);
	// stw r28,1380(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1380, ctx.r28.u32);
	// stw r30,1436(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1436, ctx.r30.u32);
	// lis r10,-32240
	ctx.r10.s64 = -2112880640;
	// stw r27,1440(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1440, ctx.r27.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r7,1444(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1444, ctx.r7.u32);
	// addi r4,r10,-32748
	ctx.r4.s64 = ctx.r10.s64 + -32748;
	// stw r6,1448(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1448, ctx.r6.u32);
	// addi r3,r31,1452
	ctx.r3.s64 = ctx.r31.s64 + 1452;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167DD0;
	sub_82BBD8A8(ctx, base);
	// li r10,24
	ctx.r10.s64 = 24;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1488(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1488, temp.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// stfs f31,1492(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1492, temp.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r28,1440(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1440, ctx.r28.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// stw r10,1484(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1484, ctx.r10.u32);
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// stw r30,1496(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1496, ctx.r30.u32);
	// addi r6,r31,1512
	ctx.r6.s64 = ctx.r31.s64 + 1512;
	// stw r27,1500(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1500, ctx.r27.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r7,1504(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1504, ctx.r7.u32);
	// addi r4,r4,32764
	ctx.r4.s64 = ctx.r4.s64 + 32764;
	// stw r6,1508(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1508, ctx.r6.u32);
	// addi r3,r31,1512
	ctx.r3.s64 = ctx.r31.s64 + 1512;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167E1C;
	sub_82BBD8A8(ctx, base);
	// li r11,25
	ctx.r11.s64 = 25;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1548(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1548, temp.u32);
	// addi r6,r31,1572
	ctx.r6.s64 = ctx.r31.s64 + 1572;
	// stfs f31,1552(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1552, temp.u32);
	// stw r28,1500(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1500, ctx.r28.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// stw r30,1556(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1556, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r11,1544(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1544, ctx.r11.u32);
	// addi r4,r3,32740
	ctx.r4.s64 = ctx.r3.s64 + 32740;
	// stw r27,1560(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1560, ctx.r27.u32);
	// addi r3,r31,1572
	ctx.r3.s64 = ctx.r31.s64 + 1572;
	// stw r7,1564(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1564, ctx.r7.u32);
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
	// stw r6,1568(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1568, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167E68;
	sub_82BBD8A8(ctx, base);
	// li r10,26
	ctx.r10.s64 = 26;
	// mr r9,r27
	ctx.r9.u64 = ctx.r27.u64;
	// stfs f31,1608(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1608, temp.u32);
	// stw r10,1604(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1604, ctx.r10.u32);
	// li r9,32
	ctx.r9.s64 = 32;
	// addi r10,r31,1632
	ctx.r10.s64 = ctx.r31.s64 + 1632;
	// stfs f31,1612(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1612, temp.u32);
	// stw r28,1560(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1560, ctx.r28.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r27,1620(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1620, ctx.r27.u32);
	// mr r11,r30
	ctx.r11.u64 = ctx.r30.u64;
	// stw r30,1616(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1616, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// stw r9,1624(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1624, ctx.r9.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r10,1628(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1628, ctx.r10.u32);
	// addi r4,r11,32716
	ctx.r4.s64 = ctx.r11.s64 + 32716;
	// addi r3,r31,1632
	ctx.r3.s64 = ctx.r31.s64 + 1632;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167EB4;
	sub_82BBD8A8(ctx, base);
	// li r10,27
	ctx.r10.s64 = 27;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1668(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1668, temp.u32);
	// addi r6,r31,1692
	ctx.r6.s64 = ctx.r31.s64 + 1692;
	// stw r10,1664(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1664, ctx.r10.u32);
	// stfs f31,1672(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1672, temp.u32);
	// stw r28,1620(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1620, ctx.r28.u32);
	// stw r30,1676(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1676, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// stw r27,1680(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1680, ctx.r27.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r7,1684(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1684, ctx.r7.u32);
	// addi r4,r10,32696
	ctx.r4.s64 = ctx.r10.s64 + 32696;
	// stw r6,1688(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1688, ctx.r6.u32);
	// addi r3,r31,1692
	ctx.r3.s64 = ctx.r31.s64 + 1692;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167F00;
	sub_82BBD8A8(ctx, base);
	// li r10,28
	ctx.r10.s64 = 28;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1728(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1728, temp.u32);
	// addi r6,r31,1752
	ctx.r6.s64 = ctx.r31.s64 + 1752;
	// stfs f31,1732(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1732, temp.u32);
	// stw r28,1680(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1680, ctx.r28.u32);
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// stw r10,1724(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1724, ctx.r10.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// stw r30,1736(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1736, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,1740(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1740, ctx.r27.u32);
	// addi r4,r9,32676
	ctx.r4.s64 = ctx.r9.s64 + 32676;
	// stw r7,1744(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1744, ctx.r7.u32);
	// addi r3,r31,1752
	ctx.r3.s64 = ctx.r31.s64 + 1752;
	// stw r6,1748(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1748, ctx.r6.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167F4C;
	sub_82BBD8A8(ctx, base);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// li r10,29
	ctx.r10.s64 = 29;
	// stfs f31,1788(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1788, temp.u32);
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1792(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1792, temp.u32);
	// addi r6,r31,1812
	ctx.r6.s64 = ctx.r31.s64 + 1812;
	// stw r28,1740(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1740, ctx.r28.u32);
	// stw r10,1784(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1784, ctx.r10.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// stw r30,1796(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1796, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,1800(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1800, ctx.r27.u32);
	// addi r4,r4,32656
	ctx.r4.s64 = ctx.r4.s64 + 32656;
	// stw r7,1804(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1804, ctx.r7.u32);
	// addi r3,r31,1812
	ctx.r3.s64 = ctx.r31.s64 + 1812;
	// stw r6,1808(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1808, ctx.r6.u32);
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167F98;
	sub_82BBD8A8(ctx, base);
	// li r10,30
	ctx.r10.s64 = 30;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stfs f31,1848(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1848, temp.u32);
	// stw r10,1844(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1844, ctx.r10.u32);
	// li r11,32
	ctx.r11.s64 = 32;
	// addi r10,r31,1872
	ctx.r10.s64 = ctx.r31.s64 + 1872;
	// stfs f31,1852(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1852, temp.u32);
	// stw r28,1800(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1800, ctx.r28.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// stw r30,1856(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1856, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,1860(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1860, ctx.r27.u32);
	// addi r4,r3,32636
	ctx.r4.s64 = ctx.r3.s64 + 32636;
	// stw r11,1864(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1864, ctx.r11.u32);
	// addi r3,r31,1872
	ctx.r3.s64 = ctx.r31.s64 + 1872;
	// stw r10,1868(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1868, ctx.r10.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83167FE4;
	sub_82BBD8A8(ctx, base);
	// li r10,31
	ctx.r10.s64 = 31;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1908(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1908, temp.u32);
	// addi r6,r31,1932
	ctx.r6.s64 = ctx.r31.s64 + 1932;
	// stfs f31,1912(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1912, temp.u32);
	// stw r28,1860(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1860, ctx.r28.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r30,1916(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1916, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// stw r10,1904(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1904, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,1920(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1920, ctx.r27.u32);
	// addi r4,r11,32620
	ctx.r4.s64 = ctx.r11.s64 + 32620;
	// stw r7,1924(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1924, ctx.r7.u32);
	// addi r3,r31,1932
	ctx.r3.s64 = ctx.r31.s64 + 1932;
	// stw r6,1928(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1928, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83168030;
	sub_82BBD8A8(ctx, base);
	// li r10,32
	ctx.r10.s64 = 32;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,1968(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1968, temp.u32);
	// addi r6,r31,1992
	ctx.r6.s64 = ctx.r31.s64 + 1992;
	// stw r10,1964(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1964, ctx.r10.u32);
	// stfs f31,1972(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1972, temp.u32);
	// stw r28,1920(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1920, ctx.r28.u32);
	// stw r30,1976(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1976, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// stw r27,1980(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1980, ctx.r27.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r7,1984(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1984, ctx.r7.u32);
	// addi r4,r10,32608
	ctx.r4.s64 = ctx.r10.s64 + 32608;
	// stw r6,1988(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1988, ctx.r6.u32);
	// addi r3,r31,1992
	ctx.r3.s64 = ctx.r31.s64 + 1992;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x8316807C;
	sub_82BBD8A8(ctx, base);
	// stfs f31,2028(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2028, temp.u32);
	// stfs f31,2032(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2032, temp.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// li r10,33
	ctx.r10.s64 = 33;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// li r7,32
	ctx.r7.s64 = 32;
	// addi r6,r31,2052
	ctx.r6.s64 = ctx.r31.s64 + 2052;
	// stw r28,1980(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1980, ctx.r28.u32);
	// stw r10,2024(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2024, ctx.r10.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// stw r30,2036(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2036, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,2040(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2040, ctx.r27.u32);
	// addi r4,r4,32592
	ctx.r4.s64 = ctx.r4.s64 + 32592;
	// stw r7,2044(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2044, ctx.r7.u32);
	// addi r3,r31,2052
	ctx.r3.s64 = ctx.r31.s64 + 2052;
	// stw r6,2048(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2048, ctx.r6.u32);
	// bl 0x82bbd8a8
	ctx.lr = 0x831680C8;
	sub_82BBD8A8(ctx, base);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// li r10,34
	ctx.r10.s64 = 34;
	// stfs f31,2088(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2088, temp.u32);
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,2092(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2092, temp.u32);
	// addi r11,r31,2112
	ctx.r11.s64 = ctx.r31.s64 + 2112;
	// stw r28,2040(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2040, ctx.r28.u32);
	// stw r30,2096(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2096, ctx.r30.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// stw r10,2084(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2084, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,2100(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2100, ctx.r27.u32);
	// addi r4,r3,32576
	ctx.r4.s64 = ctx.r3.s64 + 32576;
	// stw r7,2104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2104, ctx.r7.u32);
	// addi r3,r31,2112
	ctx.r3.s64 = ctx.r31.s64 + 2112;
	// stw r11,2108(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2108, ctx.r11.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83168114;
	sub_82BBD8A8(ctx, base);
	// li r10,35
	ctx.r10.s64 = 35;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,2148(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2148, temp.u32);
	// addi r6,r31,2172
	ctx.r6.s64 = ctx.r31.s64 + 2172;
	// stfs f31,2152(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2152, temp.u32);
	// stw r28,2100(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2100, ctx.r28.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r30,2156(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2156, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// stw r10,2144(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2144, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,2160(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2160, ctx.r27.u32);
	// addi r4,r11,32564
	ctx.r4.s64 = ctx.r11.s64 + 32564;
	// stw r7,2164(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2164, ctx.r7.u32);
	// addi r3,r31,2172
	ctx.r3.s64 = ctx.r31.s64 + 2172;
	// stw r6,2168(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2168, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83168160;
	sub_82BBD8A8(ctx, base);
	// li r10,36
	ctx.r10.s64 = 36;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,2208(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2208, temp.u32);
	// addi r6,r31,2232
	ctx.r6.s64 = ctx.r31.s64 + 2232;
	// stw r10,2204(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2204, ctx.r10.u32);
	// stfs f31,2212(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2212, temp.u32);
	// stw r28,2160(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2160, ctx.r28.u32);
	// stw r30,2216(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2216, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// stw r27,2220(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2220, ctx.r27.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r7,2224(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2224, ctx.r7.u32);
	// addi r4,r10,32544
	ctx.r4.s64 = ctx.r10.s64 + 32544;
	// stw r6,2228(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2228, ctx.r6.u32);
	// addi r3,r31,2232
	ctx.r3.s64 = ctx.r31.s64 + 2232;
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x831681AC;
	sub_82BBD8A8(ctx, base);
	// li r10,37
	ctx.r10.s64 = 37;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// stfs f31,2268(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2268, temp.u32);
	// stfs f31,2272(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2272, temp.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// stw r28,2220(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2220, ctx.r28.u32);
	// li r7,32
	ctx.r7.s64 = 32;
	// stw r10,2264(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2264, ctx.r10.u32);
	// addi r6,r31,2292
	ctx.r6.s64 = ctx.r31.s64 + 2292;
	// stw r30,2276(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2276, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// stw r27,2280(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2280, ctx.r27.u32);
	// addi r4,r9,32516
	ctx.r4.s64 = ctx.r9.s64 + 32516;
	// stw r7,2284(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2284, ctx.r7.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r6,2288(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2288, ctx.r6.u32);
	// addi r3,r31,2292
	ctx.r3.s64 = ctx.r31.s64 + 2292;
	// bl 0x82bbd8a8
	ctx.lr = 0x831681F8;
	sub_82BBD8A8(ctx, base);
	// li r10,38
	ctx.r10.s64 = 38;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,2328(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2328, temp.u32);
	// addi r6,r31,2352
	ctx.r6.s64 = ctx.r31.s64 + 2352;
	// stfs f31,2332(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2332, temp.u32);
	// stw r28,2280(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2280, ctx.r28.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// stw r10,2324(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2324, ctx.r10.u32);
	// lis r8,-32241
	ctx.r8.s64 = -2112946176;
	// stw r30,2336(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2336, ctx.r30.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r27,2340(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2340, ctx.r27.u32);
	// addi r4,r8,32488
	ctx.r4.s64 = ctx.r8.s64 + 32488;
	// stw r7,2344(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2344, ctx.r7.u32);
	// addi r3,r31,2352
	ctx.r3.s64 = ctx.r31.s64 + 2352;
	// stw r6,2348(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2348, ctx.r6.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83168244;
	sub_82BBD8A8(ctx, base);
	// li r10,39
	ctx.r10.s64 = 39;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,2388(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2388, temp.u32);
	// addi r6,r31,2412
	ctx.r6.s64 = ctx.r31.s64 + 2412;
	// stfs f31,2392(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2392, temp.u32);
	// stw r28,2340(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2340, ctx.r28.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// stw r10,2384(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2384, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r30,2396(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2396, ctx.r30.u32);
	// addi r4,r4,32460
	ctx.r4.s64 = ctx.r4.s64 + 32460;
	// stw r27,2400(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2400, ctx.r27.u32);
	// addi r3,r31,2412
	ctx.r3.s64 = ctx.r31.s64 + 2412;
	// stw r7,2404(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2404, ctx.r7.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r6,2408(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2408, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x83168290;
	sub_82BBD8A8(ctx, base);
	// li r10,40
	ctx.r10.s64 = 40;
	// li r7,32
	ctx.r7.s64 = 32;
	// stfs f31,2448(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2448, temp.u32);
	// addi r6,r31,2472
	ctx.r6.s64 = ctx.r31.s64 + 2472;
	// stfs f31,2452(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2452, temp.u32);
	// stw r28,2400(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2400, ctx.r28.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// stw r10,2444(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2444, ctx.r10.u32);
	// li r5,32
	ctx.r5.s64 = 32;
	// stw r30,2456(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2456, ctx.r30.u32);
	// addi r4,r3,32432
	ctx.r4.s64 = ctx.r3.s64 + 32432;
	// stw r27,2460(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2460, ctx.r27.u32);
	// addi r3,r31,2472
	ctx.r3.s64 = ctx.r31.s64 + 2472;
	// stw r7,2464(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2464, ctx.r7.u32);
	// mr r11,r28
	ctx.r11.u64 = ctx.r28.u64;
	// stw r6,2468(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2468, ctx.r6.u32);
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x831682DC;
	sub_82BBD8A8(ctx, base);
	// li r11,41
	ctx.r11.s64 = 41;
	// stfs f31,2508(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2508, temp.u32);
	// stw r28,2460(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2460, ctx.r28.u32);
	// stw r11,2504(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2504, ctx.r11.u32);
	// stfs f31,2512(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 2512, temp.u32);
	// stw r30,2516(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2516, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,32400
	ctx.r4.s64 = ctx.r11.s64 + 32400;
	// fmr f2,f31
	ctx.f2.f64 = ctx.f31.f64;
	// li r5,42
	ctx.r5.s64 = 42;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r3,r31,2520
	ctx.r3.s64 = ctx.r31.s64 + 2520;
	// mr r10,r28
	ctx.r10.u64 = ctx.r28.u64;
	// mr r9,r30
	ctx.r9.u64 = ctx.r30.u64;
	// bl 0x82c8ee18
	ctx.lr = 0x83168320;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r4,r10,32368
	ctx.r4.s64 = ctx.r10.s64 + 32368;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// li r5,43
	ctx.r5.s64 = 43;
	// addi r3,r31,2580
	ctx.r3.s64 = ctx.r31.s64 + 2580;
	// bl 0x82c8ee18
	ctx.lr = 0x83168344;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r9,32336
	ctx.r4.s64 = ctx.r9.s64 + 32336;
	// li r5,44
	ctx.r5.s64 = 44;
	// addi r3,r31,2640
	ctx.r3.s64 = ctx.r31.s64 + 2640;
	// bl 0x82c8ee18
	ctx.lr = 0x83168368;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r7,32304
	ctx.r4.s64 = ctx.r7.s64 + 32304;
	// li r5,45
	ctx.r5.s64 = 45;
	// addi r3,r31,2700
	ctx.r3.s64 = ctx.r31.s64 + 2700;
	// bl 0x82c8ee18
	ctx.lr = 0x8316838C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r6,-32241
	ctx.r6.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r6,32288
	ctx.r4.s64 = ctx.r6.s64 + 32288;
	// li r5,46
	ctx.r5.s64 = 46;
	// addi r3,r31,2760
	ctx.r3.s64 = ctx.r31.s64 + 2760;
	// bl 0x82c8ee18
	ctx.lr = 0x831683B0;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r5,-32241
	ctx.r5.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r5,32264
	ctx.r4.s64 = ctx.r5.s64 + 32264;
	// li r5,47
	ctx.r5.s64 = 47;
	// addi r3,r31,2820
	ctx.r3.s64 = ctx.r31.s64 + 2820;
	// bl 0x82c8ee18
	ctx.lr = 0x831683D4;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r4,32240
	ctx.r4.s64 = ctx.r4.s64 + 32240;
	// li r5,48
	ctx.r5.s64 = 48;
	// addi r3,r31,2880
	ctx.r3.s64 = ctx.r31.s64 + 2880;
	// bl 0x82c8ee18
	ctx.lr = 0x831683F8;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r3,32216
	ctx.r4.s64 = ctx.r3.s64 + 32216;
	// li r5,49
	ctx.r5.s64 = 49;
	// addi r3,r31,2940
	ctx.r3.s64 = ctx.r31.s64 + 2940;
	// bl 0x82c8ee18
	ctx.lr = 0x8316841C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r11,32192
	ctx.r4.s64 = ctx.r11.s64 + 32192;
	// li r5,50
	ctx.r5.s64 = 50;
	// addi r3,r31,3000
	ctx.r3.s64 = ctx.r31.s64 + 3000;
	// bl 0x82c8ee18
	ctx.lr = 0x83168440;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r10,32172
	ctx.r4.s64 = ctx.r10.s64 + 32172;
	// li r5,51
	ctx.r5.s64 = 51;
	// addi r3,r31,3060
	ctx.r3.s64 = ctx.r31.s64 + 3060;
	// bl 0x82c8ee18
	ctx.lr = 0x83168464;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r4,r9,32152
	ctx.r4.s64 = ctx.r9.s64 + 32152;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// li r5,52
	ctx.r5.s64 = 52;
	// addi r3,r31,3120
	ctx.r3.s64 = ctx.r31.s64 + 3120;
	// bl 0x82c8ee18
	ctx.lr = 0x83168488;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r7,32132
	ctx.r4.s64 = ctx.r7.s64 + 32132;
	// li r5,53
	ctx.r5.s64 = 53;
	// addi r3,r31,3180
	ctx.r3.s64 = ctx.r31.s64 + 3180;
	// bl 0x82c8ee18
	ctx.lr = 0x831684AC;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r6,-32241
	ctx.r6.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r6,32112
	ctx.r4.s64 = ctx.r6.s64 + 32112;
	// li r5,54
	ctx.r5.s64 = 54;
	// addi r3,r31,3240
	ctx.r3.s64 = ctx.r31.s64 + 3240;
	// bl 0x82c8ee18
	ctx.lr = 0x831684D0;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r5,-32241
	ctx.r5.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r5,32084
	ctx.r4.s64 = ctx.r5.s64 + 32084;
	// li r5,55
	ctx.r5.s64 = 55;
	// addi r3,r31,3300
	ctx.r3.s64 = ctx.r31.s64 + 3300;
	// bl 0x82c8ee18
	ctx.lr = 0x831684F4;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r4,32056
	ctx.r4.s64 = ctx.r4.s64 + 32056;
	// li r5,56
	ctx.r5.s64 = 56;
	// addi r3,r31,3360
	ctx.r3.s64 = ctx.r31.s64 + 3360;
	// bl 0x82c8ee18
	ctx.lr = 0x83168518;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r3,32028
	ctx.r4.s64 = ctx.r3.s64 + 32028;
	// li r5,57
	ctx.r5.s64 = 57;
	// addi r3,r31,3420
	ctx.r3.s64 = ctx.r31.s64 + 3420;
	// bl 0x82c8ee18
	ctx.lr = 0x8316853C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r11,32000
	ctx.r4.s64 = ctx.r11.s64 + 32000;
	// li r5,58
	ctx.r5.s64 = 58;
	// addi r3,r31,3480
	ctx.r3.s64 = ctx.r31.s64 + 3480;
	// bl 0x82c8ee18
	ctx.lr = 0x83168560;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r10,31964
	ctx.r4.s64 = ctx.r10.s64 + 31964;
	// li r5,59
	ctx.r5.s64 = 59;
	// addi r3,r31,3540
	ctx.r3.s64 = ctx.r31.s64 + 3540;
	// bl 0x82c8ee18
	ctx.lr = 0x83168584;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r9,31928
	ctx.r4.s64 = ctx.r9.s64 + 31928;
	// li r5,60
	ctx.r5.s64 = 60;
	// addi r3,r31,3600
	ctx.r3.s64 = ctx.r31.s64 + 3600;
	// bl 0x82c8ee18
	ctx.lr = 0x831685A8;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r4,r7,31892
	ctx.r4.s64 = ctx.r7.s64 + 31892;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// li r5,61
	ctx.r5.s64 = 61;
	// addi r3,r31,3660
	ctx.r3.s64 = ctx.r31.s64 + 3660;
	// bl 0x82c8ee18
	ctx.lr = 0x831685CC;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r6,-32241
	ctx.r6.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r6,31856
	ctx.r4.s64 = ctx.r6.s64 + 31856;
	// li r5,62
	ctx.r5.s64 = 62;
	// addi r3,r31,3720
	ctx.r3.s64 = ctx.r31.s64 + 3720;
	// bl 0x82c8ee18
	ctx.lr = 0x831685F0;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r5,-32241
	ctx.r5.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r5,31832
	ctx.r4.s64 = ctx.r5.s64 + 31832;
	// li r5,63
	ctx.r5.s64 = 63;
	// addi r3,r31,3780
	ctx.r3.s64 = ctx.r31.s64 + 3780;
	// bl 0x82c8ee18
	ctx.lr = 0x83168614;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r4,31808
	ctx.r4.s64 = ctx.r4.s64 + 31808;
	// li r5,64
	ctx.r5.s64 = 64;
	// addi r3,r31,3840
	ctx.r3.s64 = ctx.r31.s64 + 3840;
	// bl 0x82c8ee18
	ctx.lr = 0x83168638;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r3,31784
	ctx.r4.s64 = ctx.r3.s64 + 31784;
	// li r5,65
	ctx.r5.s64 = 65;
	// addi r3,r31,3900
	ctx.r3.s64 = ctx.r31.s64 + 3900;
	// bl 0x82c8ee18
	ctx.lr = 0x8316865C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r11,31760
	ctx.r4.s64 = ctx.r11.s64 + 31760;
	// li r5,66
	ctx.r5.s64 = 66;
	// addi r3,r31,3960
	ctx.r3.s64 = ctx.r31.s64 + 3960;
	// bl 0x82c8ee18
	ctx.lr = 0x83168680;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r10,31736
	ctx.r4.s64 = ctx.r10.s64 + 31736;
	// li r5,67
	ctx.r5.s64 = 67;
	// addi r3,r31,4020
	ctx.r3.s64 = ctx.r31.s64 + 4020;
	// bl 0x82c8ee18
	ctx.lr = 0x831686A4;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r9,31712
	ctx.r4.s64 = ctx.r9.s64 + 31712;
	// li r5,68
	ctx.r5.s64 = 68;
	// addi r3,r31,4080
	ctx.r3.s64 = ctx.r31.s64 + 4080;
	// bl 0x82c8ee18
	ctx.lr = 0x831686C8;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r7,31688
	ctx.r4.s64 = ctx.r7.s64 + 31688;
	// li r5,69
	ctx.r5.s64 = 69;
	// addi r3,r31,4140
	ctx.r3.s64 = ctx.r31.s64 + 4140;
	// bl 0x82c8ee18
	ctx.lr = 0x831686EC;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r6,-32241
	ctx.r6.s64 = -2112946176;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r4,r6,31664
	ctx.r4.s64 = ctx.r6.s64 + 31664;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// li r5,70
	ctx.r5.s64 = 70;
	// addi r3,r31,4200
	ctx.r3.s64 = ctx.r31.s64 + 4200;
	// bl 0x82c8ee18
	ctx.lr = 0x83168710;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r5,-32241
	ctx.r5.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r5,31640
	ctx.r4.s64 = ctx.r5.s64 + 31640;
	// li r5,71
	ctx.r5.s64 = 71;
	// addi r3,r31,4260
	ctx.r3.s64 = ctx.r31.s64 + 4260;
	// bl 0x82c8ee18
	ctx.lr = 0x83168734;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r4,31616
	ctx.r4.s64 = ctx.r4.s64 + 31616;
	// li r5,72
	ctx.r5.s64 = 72;
	// addi r3,r31,4320
	ctx.r3.s64 = ctx.r31.s64 + 4320;
	// bl 0x82c8ee18
	ctx.lr = 0x83168758;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r3,31592
	ctx.r4.s64 = ctx.r3.s64 + 31592;
	// li r5,73
	ctx.r5.s64 = 73;
	// addi r3,r31,4380
	ctx.r3.s64 = ctx.r31.s64 + 4380;
	// bl 0x82c8ee18
	ctx.lr = 0x8316877C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r11,31568
	ctx.r4.s64 = ctx.r11.s64 + 31568;
	// li r5,74
	ctx.r5.s64 = 74;
	// addi r3,r31,4440
	ctx.r3.s64 = ctx.r31.s64 + 4440;
	// bl 0x82c8ee18
	ctx.lr = 0x831687A0;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r10,31544
	ctx.r4.s64 = ctx.r10.s64 + 31544;
	// li r5,75
	ctx.r5.s64 = 75;
	// addi r3,r31,4500
	ctx.r3.s64 = ctx.r31.s64 + 4500;
	// bl 0x82c8ee18
	ctx.lr = 0x831687C4;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r9,31520
	ctx.r4.s64 = ctx.r9.s64 + 31520;
	// li r5,76
	ctx.r5.s64 = 76;
	// addi r3,r31,4560
	ctx.r3.s64 = ctx.r31.s64 + 4560;
	// bl 0x82c8ee18
	ctx.lr = 0x831687E8;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r7,31496
	ctx.r4.s64 = ctx.r7.s64 + 31496;
	// li r5,77
	ctx.r5.s64 = 77;
	// addi r3,r31,4620
	ctx.r3.s64 = ctx.r31.s64 + 4620;
	// bl 0x82c8ee18
	ctx.lr = 0x8316880C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r6,-32241
	ctx.r6.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r6,31472
	ctx.r4.s64 = ctx.r6.s64 + 31472;
	// li r5,78
	ctx.r5.s64 = 78;
	// addi r3,r31,4680
	ctx.r3.s64 = ctx.r31.s64 + 4680;
	// bl 0x82c8ee18
	ctx.lr = 0x83168830;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r3,-32256
	ctx.r3.s64 = -2113929216;
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,31452
	ctx.r4.s64 = ctx.r11.s64 + 31452;
	// li r5,79
	ctx.r5.s64 = 79;
	// lfs f30,15056(r3)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r3.u32 + 15056);
	ctx.f30.f64 = double(temp.f32);
	// addi r3,r31,4740
	ctx.r3.s64 = ctx.r31.s64 + 4740;
	// fmr f2,f30
	ctx.f2.f64 = ctx.f30.f64;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// bl 0x82c8ee18
	ctx.lr = 0x8316885C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// fmr f2,f30
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f30.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// li r5,80
	ctx.r5.s64 = 80;
	// addi r4,r10,31432
	ctx.r4.s64 = ctx.r10.s64 + 31432;
	// addi r3,r31,4800
	ctx.r3.s64 = ctx.r31.s64 + 4800;
	// bl 0x82c8ee18
	ctx.lr = 0x83168880;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// fmr f2,f30
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f30.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// addi r4,r9,31412
	ctx.r4.s64 = ctx.r9.s64 + 31412;
	// li r5,81
	ctx.r5.s64 = 81;
	// addi r3,r31,4860
	ctx.r3.s64 = ctx.r31.s64 + 4860;
	// bl 0x82c8ee18
	ctx.lr = 0x831688A4;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// fmr f2,f30
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f30.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f30
	ctx.f1.f64 = ctx.f30.f64;
	// addi r4,r7,31392
	ctx.r4.s64 = ctx.r7.s64 + 31392;
	// li r5,82
	ctx.r5.s64 = 82;
	// addi r3,r31,4920
	ctx.r3.s64 = ctx.r31.s64 + 4920;
	// bl 0x82c8ee18
	ctx.lr = 0x831688C8;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// lis r6,-32237
	ctx.r6.s64 = -2112684032;
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,31368
	ctx.r4.s64 = ctx.r11.s64 + 31368;
	// lfs f29,31388(r3)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r3.u32 + 31388);
	ctx.f29.f64 = double(temp.f32);
	// li r5,83
	ctx.r5.s64 = 83;
	// lfs f30,-19840(r6)
	temp.u32 = PPC_LOAD_U32(ctx.r6.u32 + -19840);
	ctx.f30.f64 = double(temp.f32);
	// addi r3,r31,4980
	ctx.r3.s64 = ctx.r31.s64 + 4980;
	// fmr f2,f30
	ctx.f2.f64 = ctx.f30.f64;
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// bl 0x82c8ee18
	ctx.lr = 0x831688FC;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// fmr f2,f30
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f30.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// addi r4,r10,31348
	ctx.r4.s64 = ctx.r10.s64 + 31348;
	// li r5,84
	ctx.r5.s64 = 84;
	// addi r3,r31,5040
	ctx.r3.s64 = ctx.r31.s64 + 5040;
	// bl 0x82c8ee18
	ctx.lr = 0x83168920;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// fmr f2,f30
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f30.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// addi r4,r9,31328
	ctx.r4.s64 = ctx.r9.s64 + 31328;
	// li r5,85
	ctx.r5.s64 = 85;
	// addi r3,r31,5100
	ctx.r3.s64 = ctx.r31.s64 + 5100;
	// bl 0x82c8ee18
	ctx.lr = 0x83168944;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// fmr f2,f30
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f30.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// addi r4,r7,31308
	ctx.r4.s64 = ctx.r7.s64 + 31308;
	// li r5,86
	ctx.r5.s64 = 86;
	// addi r3,r31,5160
	ctx.r3.s64 = ctx.r31.s64 + 5160;
	// bl 0x82c8ee18
	ctx.lr = 0x83168968;
	sub_82C8EE18(ctx, base);
	// lis r6,-32241
	ctx.r6.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r6,31296
	ctx.r4.s64 = ctx.r6.s64 + 31296;
	// li r5,87
	ctx.r5.s64 = 87;
	// addi r3,r31,5220
	ctx.r3.s64 = ctx.r31.s64 + 5220;
	// bl 0x82c8ee18
	ctx.lr = 0x8316898C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r5,-32256
	ctx.r5.s64 = -2113929216;
	// lis r3,-32256
	ctx.r3.s64 = -2113929216;
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,31284
	ctx.r4.s64 = ctx.r11.s64 + 31284;
	// lfs f2,21280(r5)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r5.u32 + 21280);
	ctx.f2.f64 = double(temp.f32);
	// li r5,88
	ctx.r5.s64 = 88;
	// lfs f1,9888(r3)
	temp.u32 = PPC_LOAD_U32(ctx.r3.u32 + 9888);
	ctx.f1.f64 = double(temp.f32);
	// addi r3,r31,5280
	ctx.r3.s64 = ctx.r31.s64 + 5280;
	// bl 0x82c8ee18
	ctx.lr = 0x831689B8;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r10,31268
	ctx.r4.s64 = ctx.r10.s64 + 31268;
	// li r5,89
	ctx.r5.s64 = 89;
	// addi r3,r31,5340
	ctx.r3.s64 = ctx.r31.s64 + 5340;
	// bl 0x82c8ee18
	ctx.lr = 0x831689DC;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r9,31252
	ctx.r4.s64 = ctx.r9.s64 + 31252;
	// li r5,90
	ctx.r5.s64 = 90;
	// addi r3,r31,5400
	ctx.r3.s64 = ctx.r31.s64 + 5400;
	// bl 0x82c8ee18
	ctx.lr = 0x83168A00;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r7,31236
	ctx.r4.s64 = ctx.r7.s64 + 31236;
	// li r5,91
	ctx.r5.s64 = 91;
	// addi r3,r31,5460
	ctx.r3.s64 = ctx.r31.s64 + 5460;
	// bl 0x82c8ee18
	ctx.lr = 0x83168A24;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r6,-32241
	ctx.r6.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r6,31220
	ctx.r4.s64 = ctx.r6.s64 + 31220;
	// li r5,92
	ctx.r5.s64 = 92;
	// addi r3,r31,5520
	ctx.r3.s64 = ctx.r31.s64 + 5520;
	// bl 0x82c8ee18
	ctx.lr = 0x83168A48;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r5,-32241
	ctx.r5.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r5,31196
	ctx.r4.s64 = ctx.r5.s64 + 31196;
	// li r5,93
	ctx.r5.s64 = 93;
	// addi r3,r31,5580
	ctx.r3.s64 = ctx.r31.s64 + 5580;
	// bl 0x82c8ee18
	ctx.lr = 0x83168A6C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r4,31172
	ctx.r4.s64 = ctx.r4.s64 + 31172;
	// li r5,94
	ctx.r5.s64 = 94;
	// addi r3,r31,5640
	ctx.r3.s64 = ctx.r31.s64 + 5640;
	// bl 0x82c8ee18
	ctx.lr = 0x83168A90;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r3,31148
	ctx.r4.s64 = ctx.r3.s64 + 31148;
	// li r5,95
	ctx.r5.s64 = 95;
	// addi r3,r31,5700
	ctx.r3.s64 = ctx.r31.s64 + 5700;
	// bl 0x82c8ee18
	ctx.lr = 0x83168AB4;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r11,31124
	ctx.r4.s64 = ctx.r11.s64 + 31124;
	// li r5,96
	ctx.r5.s64 = 96;
	// addi r3,r31,5760
	ctx.r3.s64 = ctx.r31.s64 + 5760;
	// bl 0x82c8ee18
	ctx.lr = 0x83168AD8;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r10,31100
	ctx.r4.s64 = ctx.r10.s64 + 31100;
	// li r5,97
	ctx.r5.s64 = 97;
	// addi r3,r31,5820
	ctx.r3.s64 = ctx.r31.s64 + 5820;
	// bl 0x82c8ee18
	ctx.lr = 0x83168AFC;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r9,31076
	ctx.r4.s64 = ctx.r9.s64 + 31076;
	// li r5,98
	ctx.r5.s64 = 98;
	// addi r3,r31,5880
	ctx.r3.s64 = ctx.r31.s64 + 5880;
	// bl 0x82c8ee18
	ctx.lr = 0x83168B20;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r7,31052
	ctx.r4.s64 = ctx.r7.s64 + 31052;
	// li r5,99
	ctx.r5.s64 = 99;
	// addi r3,r31,5940
	ctx.r3.s64 = ctx.r31.s64 + 5940;
	// bl 0x82c8ee18
	ctx.lr = 0x83168B44;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r6,-32241
	ctx.r6.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r6,31028
	ctx.r4.s64 = ctx.r6.s64 + 31028;
	// li r5,100
	ctx.r5.s64 = 100;
	// addi r3,r31,6000
	ctx.r3.s64 = ctx.r31.s64 + 6000;
	// bl 0x82c8ee18
	ctx.lr = 0x83168B68;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r5,-32241
	ctx.r5.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r5,31008
	ctx.r4.s64 = ctx.r5.s64 + 31008;
	// li r5,101
	ctx.r5.s64 = 101;
	// addi r3,r31,6060
	ctx.r3.s64 = ctx.r31.s64 + 6060;
	// bl 0x82c8ee18
	ctx.lr = 0x83168B8C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// li r5,102
	ctx.r5.s64 = 102;
	// addi r4,r4,30988
	ctx.r4.s64 = ctx.r4.s64 + 30988;
	// addi r3,r31,6120
	ctx.r3.s64 = ctx.r31.s64 + 6120;
	// bl 0x82c8ee18
	ctx.lr = 0x83168BB0;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r3,30968
	ctx.r4.s64 = ctx.r3.s64 + 30968;
	// li r5,103
	ctx.r5.s64 = 103;
	// addi r3,r31,6180
	ctx.r3.s64 = ctx.r31.s64 + 6180;
	// bl 0x82c8ee18
	ctx.lr = 0x83168BD4;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r11,30944
	ctx.r4.s64 = ctx.r11.s64 + 30944;
	// li r5,104
	ctx.r5.s64 = 104;
	// addi r3,r31,6240
	ctx.r3.s64 = ctx.r31.s64 + 6240;
	// bl 0x82c8ee18
	ctx.lr = 0x83168BF8;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r10,30920
	ctx.r4.s64 = ctx.r10.s64 + 30920;
	// li r5,105
	ctx.r5.s64 = 105;
	// addi r3,r31,6300
	ctx.r3.s64 = ctx.r31.s64 + 6300;
	// bl 0x82c8ee18
	ctx.lr = 0x83168C1C;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r9,-32241
	ctx.r9.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r9,30896
	ctx.r4.s64 = ctx.r9.s64 + 30896;
	// li r5,106
	ctx.r5.s64 = 106;
	// addi r3,r31,6360
	ctx.r3.s64 = ctx.r31.s64 + 6360;
	// bl 0x82c8ee18
	ctx.lr = 0x83168C40;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r7,30872
	ctx.r4.s64 = ctx.r7.s64 + 30872;
	// li r5,107
	ctx.r5.s64 = 107;
	// addi r3,r31,6420
	ctx.r3.s64 = ctx.r31.s64 + 6420;
	// bl 0x82c8ee18
	ctx.lr = 0x83168C64;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r6,-32241
	ctx.r6.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r6,30844
	ctx.r4.s64 = ctx.r6.s64 + 30844;
	// li r5,108
	ctx.r5.s64 = 108;
	// addi r3,r31,6480
	ctx.r3.s64 = ctx.r31.s64 + 6480;
	// bl 0x82c8ee18
	ctx.lr = 0x83168C88;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r5,-32241
	ctx.r5.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r5,30816
	ctx.r4.s64 = ctx.r5.s64 + 30816;
	// li r5,109
	ctx.r5.s64 = 109;
	// addi r3,r31,6540
	ctx.r3.s64 = ctx.r31.s64 + 6540;
	// bl 0x82c8ee18
	ctx.lr = 0x83168CAC;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32241
	ctx.r4.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r4,30788
	ctx.r4.s64 = ctx.r4.s64 + 30788;
	// li r5,100
	ctx.r5.s64 = 100;
	// addi r3,r31,6600
	ctx.r3.s64 = ctx.r31.s64 + 6600;
	// bl 0x82c8ee18
	ctx.lr = 0x83168CD0;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r3,-32241
	ctx.r3.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r3,30760
	ctx.r4.s64 = ctx.r3.s64 + 30760;
	// li r5,111
	ctx.r5.s64 = 111;
	// addi r3,r31,6660
	ctx.r3.s64 = ctx.r31.s64 + 6660;
	// bl 0x82c8ee18
	ctx.lr = 0x83168CF4;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r11,30744
	ctx.r4.s64 = ctx.r11.s64 + 30744;
	// li r5,112
	ctx.r5.s64 = 112;
	// addi r3,r31,6720
	ctx.r3.s64 = ctx.r31.s64 + 6720;
	// bl 0x82c8ee18
	ctx.lr = 0x83168D18;
	sub_82C8EE18(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r10,-32241
	ctx.r10.s64 = -2112946176;
	// fmr f2,f31
	ctx.fpscr.disableFlushMode();
	ctx.f2.f64 = ctx.f31.f64;
	// addi r8,r1,80
	ctx.r8.s64 = ctx.r1.s64 + 80;
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// addi r4,r10,30728
	ctx.r4.s64 = ctx.r10.s64 + 30728;
	// li r5,113
	ctx.r5.s64 = 113;
	// addi r3,r31,6780
	ctx.r3.s64 = ctx.r31.s64 + 6780;
	// bl 0x82c8ee18
	ctx.lr = 0x83168D3C;
	sub_82C8EE18(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25592
	ctx.r3.s64 = ctx.r9.s64 + -25592;
	// bl 0x82ae4088
	ctx.lr = 0x83168D48;
	sub_82AE4088(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// lfd f29,-72(r1)
	ctx.fpscr.disableFlushMode();
	ctx.f29.u64 = PPC_LOAD_U64(ctx.r1.u32 + -72);
	// lfd f30,-64(r1)
	ctx.f30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -64);
	// lfd f31,-56(r1)
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -56);
	// b 0x82ae3514
	__restgprlr_27(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83168D5C"))) PPC_WEAK_FUNC(sub_83168D5C);
PPC_FUNC_IMPL(__imp__sub_83168D5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83168D60"))) PPC_WEAK_FUNC(sub_83168D60);
PPC_FUNC_IMPL(__imp__sub_83168D60) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31941
	ctx.r11.s64 = -2093285376;
	// vspltisw128 v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r11,-15888
	ctx.r10.s64 = ctx.r11.s64 + -15888;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83168D74"))) PPC_WEAK_FUNC(sub_83168D74);
PPC_FUNC_IMPL(__imp__sub_83168D74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83168D78"))) PPC_WEAK_FUNC(sub_83168D78);
PPC_FUNC_IMPL(__imp__sub_83168D78) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,996
	ctx.r9.s64 = ctx.r11.s64 + 996;
	// addi r8,r10,-16528
	ctx.r8.s64 = ctx.r10.s64 + -16528;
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

__attribute__((alias("__imp__sub_83168D98"))) PPC_WEAK_FUNC(sub_83168D98);
PPC_FUNC_IMPL(__imp__sub_83168D98) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,-32212
	ctx.r9.s64 = ctx.r11.s64 + -32212;
	// addi r8,r10,-15808
	ctx.r8.s64 = ctx.r10.s64 + -15808;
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

__attribute__((alias("__imp__sub_83168DB8"))) PPC_WEAK_FUNC(sub_83168DB8);
PPC_FUNC_IMPL(__imp__sub_83168DB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31941
	ctx.r10.s64 = -2093285376;
	// addi r9,r11,2320
	ctx.r9.s64 = ctx.r11.s64 + 2320;
	// addi r8,r10,-15776
	ctx.r8.s64 = ctx.r10.s64 + -15776;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83168DD4"))) PPC_WEAK_FUNC(sub_83168DD4);
PPC_FUNC_IMPL(__imp__sub_83168DD4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83168DD8"))) PPC_WEAK_FUNC(sub_83168DD8);
PPC_FUNC_IMPL(__imp__sub_83168DD8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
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
	// addi r5,r11,-24912
	ctx.r5.s64 = ctx.r11.s64 + -24912;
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

__attribute__((alias("__imp__sub_83168E20"))) PPC_WEAK_FUNC(sub_83168E20);
PPC_FUNC_IMPL(__imp__sub_83168E20) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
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
	// addi r5,r11,-24976
	ctx.r5.s64 = ctx.r11.s64 + -24976;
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

__attribute__((alias("__imp__sub_83168E68"))) PPC_WEAK_FUNC(sub_83168E68);
PPC_FUNC_IMPL(__imp__sub_83168E68) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,-24896
	ctx.r8.s64 = ctx.r10.s64 + -24896;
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

__attribute__((alias("__imp__sub_83168E88"))) PPC_WEAK_FUNC(sub_83168E88);
PPC_FUNC_IMPL(__imp__sub_83168E88) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-24960
	ctx.r8.s64 = ctx.r10.s64 + -24960;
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

__attribute__((alias("__imp__sub_83168EA8"))) PPC_WEAK_FUNC(sub_83168EA8);
PPC_FUNC_IMPL(__imp__sub_83168EA8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,-25056
	ctx.r8.s64 = ctx.r10.s64 + -25056;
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

__attribute__((alias("__imp__sub_83168EC8"))) PPC_WEAK_FUNC(sub_83168EC8);
PPC_FUNC_IMPL(__imp__sub_83168EC8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,-24928
	ctx.r8.s64 = ctx.r10.s64 + -24928;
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

__attribute__((alias("__imp__sub_83168EE8"))) PPC_WEAK_FUNC(sub_83168EE8);
PPC_FUNC_IMPL(__imp__sub_83168EE8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,-25024
	ctx.r8.s64 = ctx.r10.s64 + -25024;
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

__attribute__((alias("__imp__sub_83168F08"))) PPC_WEAK_FUNC(sub_83168F08);
PPC_FUNC_IMPL(__imp__sub_83168F08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-25040
	ctx.r8.s64 = ctx.r10.s64 + -25040;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83168F24"))) PPC_WEAK_FUNC(sub_83168F24);
PPC_FUNC_IMPL(__imp__sub_83168F24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83168F28"))) PPC_WEAK_FUNC(sub_83168F28);
PPC_FUNC_IMPL(__imp__sub_83168F28) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-24944
	ctx.r8.s64 = ctx.r10.s64 + -24944;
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

__attribute__((alias("__imp__sub_83168F48"))) PPC_WEAK_FUNC(sub_83168F48);
PPC_FUNC_IMPL(__imp__sub_83168F48) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-25072
	ctx.r8.s64 = ctx.r10.s64 + -25072;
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

__attribute__((alias("__imp__sub_83168F68"))) PPC_WEAK_FUNC(sub_83168F68);
PPC_FUNC_IMPL(__imp__sub_83168F68) {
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
	// addi r3,r11,-25008
	ctx.r3.s64 = ctx.r11.s64 + -25008;
	// bl 0x82cf60b8
	ctx.lr = 0x83168F80;
	sub_82CF60B8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-25552
	ctx.r3.s64 = ctx.r10.s64 + -25552;
	// bl 0x82ae4088
	ctx.lr = 0x83168F8C;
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

__attribute__((alias("__imp__sub_83168F9C"))) PPC_WEAK_FUNC(sub_83168F9C);
PPC_FUNC_IMPL(__imp__sub_83168F9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83168FA0"))) PPC_WEAK_FUNC(sub_83168FA0);
PPC_FUNC_IMPL(__imp__sub_83168FA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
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
	// addi r5,r11,-7920
	ctx.r5.s64 = ctx.r11.s64 + -7920;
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

__attribute__((alias("__imp__sub_83168FE8"))) PPC_WEAK_FUNC(sub_83168FE8);
PPC_FUNC_IMPL(__imp__sub_83168FE8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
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
	// addi r5,r11,-7984
	ctx.r5.s64 = ctx.r11.s64 + -7984;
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

__attribute__((alias("__imp__sub_83169030"))) PPC_WEAK_FUNC(sub_83169030);
PPC_FUNC_IMPL(__imp__sub_83169030) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,-7904
	ctx.r8.s64 = ctx.r10.s64 + -7904;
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

__attribute__((alias("__imp__sub_83169050"))) PPC_WEAK_FUNC(sub_83169050);
PPC_FUNC_IMPL(__imp__sub_83169050) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-7968
	ctx.r8.s64 = ctx.r10.s64 + -7968;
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

__attribute__((alias("__imp__sub_83169070"))) PPC_WEAK_FUNC(sub_83169070);
PPC_FUNC_IMPL(__imp__sub_83169070) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,-8032
	ctx.r8.s64 = ctx.r10.s64 + -8032;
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

__attribute__((alias("__imp__sub_83169090"))) PPC_WEAK_FUNC(sub_83169090);
PPC_FUNC_IMPL(__imp__sub_83169090) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,-7936
	ctx.r8.s64 = ctx.r10.s64 + -7936;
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

__attribute__((alias("__imp__sub_831690B0"))) PPC_WEAK_FUNC(sub_831690B0);
PPC_FUNC_IMPL(__imp__sub_831690B0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,-8000
	ctx.r8.s64 = ctx.r10.s64 + -8000;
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

__attribute__((alias("__imp__sub_831690D0"))) PPC_WEAK_FUNC(sub_831690D0);
PPC_FUNC_IMPL(__imp__sub_831690D0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-8016
	ctx.r8.s64 = ctx.r10.s64 + -8016;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831690EC"))) PPC_WEAK_FUNC(sub_831690EC);
PPC_FUNC_IMPL(__imp__sub_831690EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831690F0"))) PPC_WEAK_FUNC(sub_831690F0);
PPC_FUNC_IMPL(__imp__sub_831690F0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-7952
	ctx.r8.s64 = ctx.r10.s64 + -7952;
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

__attribute__((alias("__imp__sub_83169110"))) PPC_WEAK_FUNC(sub_83169110);
PPC_FUNC_IMPL(__imp__sub_83169110) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-8048
	ctx.r8.s64 = ctx.r10.s64 + -8048;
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

__attribute__((alias("__imp__sub_83169130"))) PPC_WEAK_FUNC(sub_83169130);
PPC_FUNC_IMPL(__imp__sub_83169130) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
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
	// addi r5,r11,-7744
	ctx.r5.s64 = ctx.r11.s64 + -7744;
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

__attribute__((alias("__imp__sub_83169178"))) PPC_WEAK_FUNC(sub_83169178);
PPC_FUNC_IMPL(__imp__sub_83169178) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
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
	// addi r5,r11,-7760
	ctx.r5.s64 = ctx.r11.s64 + -7760;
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

__attribute__((alias("__imp__sub_831691C0"))) PPC_WEAK_FUNC(sub_831691C0);
PPC_FUNC_IMPL(__imp__sub_831691C0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,15408
	ctx.r4.s64 = ctx.r11.s64 + 15408;
	// addi r3,r10,-7840
	ctx.r3.s64 = ctx.r10.s64 + -7840;
	// bl 0x82d33638
	ctx.lr = 0x831691E0;
	sub_82D33638(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25536
	ctx.r3.s64 = ctx.r9.s64 + -25536;
	// bl 0x82ae4088
	ctx.lr = 0x831691EC;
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

__attribute__((alias("__imp__sub_831691FC"))) PPC_WEAK_FUNC(sub_831691FC);
PPC_FUNC_IMPL(__imp__sub_831691FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169200"))) PPC_WEAK_FUNC(sub_83169200);
PPC_FUNC_IMPL(__imp__sub_83169200) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// addi r8,r11,-2176
	ctx.r8.s64 = ctx.r11.s64 + -2176;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,3656
	ctx.r3.s64 = ctx.r6.s64 + 3656;
	// lwz r10,4(r8)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r8.u32 + 4);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// lwz r10,10056(r7)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r7.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r7)
	PPC_STORE_U32(ctx.r7.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1376, ctx.r11.u32);
	// bl 0x82d2b5c0
	ctx.lr = 0x8316924C;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-21528
	ctx.r3.s64 = ctx.r5.s64 + -21528;
	// bl 0x82ae4088
	ctx.lr = 0x83169258;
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

__attribute__((alias("__imp__sub_83169268"))) PPC_WEAK_FUNC(sub_83169268);
PPC_FUNC_IMPL(__imp__sub_83169268) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,3736
	ctx.r3.s64 = ctx.r11.s64 + 3736;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169280;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21512
	ctx.r3.s64 = ctx.r10.s64 + -21512;
	// bl 0x82ae4088
	ctx.lr = 0x8316928C;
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

__attribute__((alias("__imp__sub_8316929C"))) PPC_WEAK_FUNC(sub_8316929C);
PPC_FUNC_IMPL(__imp__sub_8316929C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831692A0"))) PPC_WEAK_FUNC(sub_831692A0);
PPC_FUNC_IMPL(__imp__sub_831692A0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,3816
	ctx.r3.s64 = ctx.r11.s64 + 3816;
	// bl 0x82d2b5c0
	ctx.lr = 0x831692B8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21496
	ctx.r3.s64 = ctx.r10.s64 + -21496;
	// bl 0x82ae4088
	ctx.lr = 0x831692C4;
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

__attribute__((alias("__imp__sub_831692D4"))) PPC_WEAK_FUNC(sub_831692D4);
PPC_FUNC_IMPL(__imp__sub_831692D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831692D8"))) PPC_WEAK_FUNC(sub_831692D8);
PPC_FUNC_IMPL(__imp__sub_831692D8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r11,-2160
	ctx.r7.s64 = ctx.r11.s64 + -2160;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,3896
	ctx.r4.s64 = ctx.r5.s64 + 3896;
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r10,4(r7)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r7.u32 + 4);
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r10,16(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 16);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r9,28(r9)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28);
	// stw r11,0(r9)
	PPC_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r7,40(r9)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r9.u32 + 40);
	// stw r11,0(r7)
	PPC_STORE_U32(ctx.r7.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r5,52(r9)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r9.u32 + 52);
	// stw r11,0(r5)
	PPC_STORE_U32(ctx.r5.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r10,64(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 64);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r9,76(r9)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r9.u32 + 76);
	// stw r11,0(r9)
	PPC_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r7,88(r9)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r9.u32 + 88);
	// stw r11,0(r7)
	PPC_STORE_U32(ctx.r7.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r5,100(r9)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r9.u32 + 100);
	// stw r11,0(r5)
	PPC_STORE_U32(ctx.r5.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// bl 0x82d2b5c0
	ctx.lr = 0x83169448;
	sub_82D2B5C0(ctx, base);
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r3,r4,-21480
	ctx.r3.s64 = ctx.r4.s64 + -21480;
	// bl 0x82ae4088
	ctx.lr = 0x83169454;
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

__attribute__((alias("__imp__sub_83169464"))) PPC_WEAK_FUNC(sub_83169464);
PPC_FUNC_IMPL(__imp__sub_83169464) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169468"))) PPC_WEAK_FUNC(sub_83169468);
PPC_FUNC_IMPL(__imp__sub_83169468) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,3976
	ctx.r3.s64 = ctx.r11.s64 + 3976;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169480;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21464
	ctx.r3.s64 = ctx.r10.s64 + -21464;
	// bl 0x82ae4088
	ctx.lr = 0x8316948C;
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

__attribute__((alias("__imp__sub_8316949C"))) PPC_WEAK_FUNC(sub_8316949C);
PPC_FUNC_IMPL(__imp__sub_8316949C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831694A0"))) PPC_WEAK_FUNC(sub_831694A0);
PPC_FUNC_IMPL(__imp__sub_831694A0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r11,-2052
	ctx.r7.s64 = ctx.r11.s64 + -2052;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,4056
	ctx.r4.s64 = ctx.r5.s64 + 4056;
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r10,4(r7)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r7.u32 + 4);
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r10,16(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 16);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r9,28(r9)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28);
	// stw r11,0(r9)
	PPC_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// bl 0x82d2b5c0
	ctx.lr = 0x83169538;
	sub_82D2B5C0(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-21448
	ctx.r3.s64 = ctx.r8.s64 + -21448;
	// bl 0x82ae4088
	ctx.lr = 0x83169544;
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

__attribute__((alias("__imp__sub_83169554"))) PPC_WEAK_FUNC(sub_83169554);
PPC_FUNC_IMPL(__imp__sub_83169554) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169558"))) PPC_WEAK_FUNC(sub_83169558);
PPC_FUNC_IMPL(__imp__sub_83169558) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r11,-1440
	ctx.r7.s64 = ctx.r11.s64 + -1440;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,4136
	ctx.r4.s64 = ctx.r5.s64 + 4136;
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r10,4(r7)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r7.u32 + 4);
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r10,16(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 16);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r9,28(r9)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28);
	// stw r11,0(r9)
	PPC_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r7,40(r9)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r9.u32 + 40);
	// stw r11,0(r7)
	PPC_STORE_U32(ctx.r7.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// bl 0x82d2b5c0
	ctx.lr = 0x83169614;
	sub_82D2B5C0(ctx, base);
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-21432
	ctx.r3.s64 = ctx.r6.s64 + -21432;
	// bl 0x82ae4088
	ctx.lr = 0x83169620;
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

__attribute__((alias("__imp__sub_83169630"))) PPC_WEAK_FUNC(sub_83169630);
PPC_FUNC_IMPL(__imp__sub_83169630) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,4216
	ctx.r3.s64 = ctx.r11.s64 + 4216;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169648;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21416
	ctx.r3.s64 = ctx.r10.s64 + -21416;
	// bl 0x82ae4088
	ctx.lr = 0x83169654;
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

__attribute__((alias("__imp__sub_83169664"))) PPC_WEAK_FUNC(sub_83169664);
PPC_FUNC_IMPL(__imp__sub_83169664) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169668"))) PPC_WEAK_FUNC(sub_83169668);
PPC_FUNC_IMPL(__imp__sub_83169668) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,4296
	ctx.r3.s64 = ctx.r11.s64 + 4296;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169680;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21400
	ctx.r3.s64 = ctx.r10.s64 + -21400;
	// bl 0x82ae4088
	ctx.lr = 0x8316968C;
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

__attribute__((alias("__imp__sub_8316969C"))) PPC_WEAK_FUNC(sub_8316969C);
PPC_FUNC_IMPL(__imp__sub_8316969C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831696A0"))) PPC_WEAK_FUNC(sub_831696A0);
PPC_FUNC_IMPL(__imp__sub_831696A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,12540(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12540, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831696B0"))) PPC_WEAK_FUNC(sub_831696B0);
PPC_FUNC_IMPL(__imp__sub_831696B0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,12468(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12468, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831696C0"))) PPC_WEAK_FUNC(sub_831696C0);
PPC_FUNC_IMPL(__imp__sub_831696C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r10,12876(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12876, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831696D0"))) PPC_WEAK_FUNC(sub_831696D0);
PPC_FUNC_IMPL(__imp__sub_831696D0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,4376
	ctx.r3.s64 = ctx.r11.s64 + 4376;
	// bl 0x82d2b5c0
	ctx.lr = 0x831696E8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21384
	ctx.r3.s64 = ctx.r10.s64 + -21384;
	// bl 0x82ae4088
	ctx.lr = 0x831696F4;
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

__attribute__((alias("__imp__sub_83169704"))) PPC_WEAK_FUNC(sub_83169704);
PPC_FUNC_IMPL(__imp__sub_83169704) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169708"))) PPC_WEAK_FUNC(sub_83169708);
PPC_FUNC_IMPL(__imp__sub_83169708) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// addi r8,r11,-1388
	ctx.r8.s64 = ctx.r11.s64 + -1388;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,4456
	ctx.r3.s64 = ctx.r6.s64 + 4456;
	// lwz r10,4(r8)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r8.u32 + 4);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// lwz r10,10056(r7)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r7.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r7)
	PPC_STORE_U32(ctx.r7.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1376, ctx.r11.u32);
	// bl 0x82d2b5c0
	ctx.lr = 0x83169754;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-21368
	ctx.r3.s64 = ctx.r5.s64 + -21368;
	// bl 0x82ae4088
	ctx.lr = 0x83169760;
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

__attribute__((alias("__imp__sub_83169770"))) PPC_WEAK_FUNC(sub_83169770);
PPC_FUNC_IMPL(__imp__sub_83169770) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-24808
	ctx.r3.s64 = ctx.r11.s64 + -24808;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316977C"))) PPC_WEAK_FUNC(sub_8316977C);
PPC_FUNC_IMPL(__imp__sub_8316977C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169780"))) PPC_WEAK_FUNC(sub_83169780);
PPC_FUNC_IMPL(__imp__sub_83169780) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,4544
	ctx.r3.s64 = ctx.r11.s64 + 4544;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169798;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21352
	ctx.r3.s64 = ctx.r10.s64 + -21352;
	// bl 0x82ae4088
	ctx.lr = 0x831697A4;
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

__attribute__((alias("__imp__sub_831697B4"))) PPC_WEAK_FUNC(sub_831697B4);
PPC_FUNC_IMPL(__imp__sub_831697B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831697B8"))) PPC_WEAK_FUNC(sub_831697B8);
PPC_FUNC_IMPL(__imp__sub_831697B8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,4624
	ctx.r3.s64 = ctx.r11.s64 + 4624;
	// bl 0x82d2b5c0
	ctx.lr = 0x831697D0;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-23000
	ctx.r3.s64 = ctx.r10.s64 + -23000;
	// bl 0x82ae4088
	ctx.lr = 0x831697DC;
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

__attribute__((alias("__imp__sub_831697EC"))) PPC_WEAK_FUNC(sub_831697EC);
PPC_FUNC_IMPL(__imp__sub_831697EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831697F0"))) PPC_WEAK_FUNC(sub_831697F0);
PPC_FUNC_IMPL(__imp__sub_831697F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25496
	ctx.r3.s64 = ctx.r11.s64 + -25496;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831697FC"))) PPC_WEAK_FUNC(sub_831697FC);
PPC_FUNC_IMPL(__imp__sub_831697FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169800"))) PPC_WEAK_FUNC(sub_83169800);
PPC_FUNC_IMPL(__imp__sub_83169800) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,4720
	ctx.r3.s64 = ctx.r11.s64 + 4720;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169818;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22984
	ctx.r3.s64 = ctx.r10.s64 + -22984;
	// bl 0x82ae4088
	ctx.lr = 0x83169824;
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

__attribute__((alias("__imp__sub_83169834"))) PPC_WEAK_FUNC(sub_83169834);
PPC_FUNC_IMPL(__imp__sub_83169834) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169838"))) PPC_WEAK_FUNC(sub_83169838);
PPC_FUNC_IMPL(__imp__sub_83169838) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,4800
	ctx.r3.s64 = ctx.r11.s64 + 4800;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169850;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22968
	ctx.r3.s64 = ctx.r10.s64 + -22968;
	// bl 0x82ae4088
	ctx.lr = 0x8316985C;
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

__attribute__((alias("__imp__sub_8316986C"))) PPC_WEAK_FUNC(sub_8316986C);
PPC_FUNC_IMPL(__imp__sub_8316986C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169870"))) PPC_WEAK_FUNC(sub_83169870);
PPC_FUNC_IMPL(__imp__sub_83169870) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,4880
	ctx.r3.s64 = ctx.r11.s64 + 4880;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169888;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22952
	ctx.r3.s64 = ctx.r10.s64 + -22952;
	// bl 0x82ae4088
	ctx.lr = 0x83169894;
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

__attribute__((alias("__imp__sub_831698A4"))) PPC_WEAK_FUNC(sub_831698A4);
PPC_FUNC_IMPL(__imp__sub_831698A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831698A8"))) PPC_WEAK_FUNC(sub_831698A8);
PPC_FUNC_IMPL(__imp__sub_831698A8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// addi r8,r11,-1372
	ctx.r8.s64 = ctx.r11.s64 + -1372;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,4960
	ctx.r3.s64 = ctx.r6.s64 + 4960;
	// lwz r10,4(r8)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r8.u32 + 4);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// lwz r10,10056(r7)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r7.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r7)
	PPC_STORE_U32(ctx.r7.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1376, ctx.r11.u32);
	// bl 0x82d2b5c0
	ctx.lr = 0x831698F4;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22936
	ctx.r3.s64 = ctx.r5.s64 + -22936;
	// bl 0x82ae4088
	ctx.lr = 0x83169900;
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

__attribute__((alias("__imp__sub_83169910"))) PPC_WEAK_FUNC(sub_83169910);
PPC_FUNC_IMPL(__imp__sub_83169910) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,5040
	ctx.r3.s64 = ctx.r11.s64 + 5040;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169928;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22920
	ctx.r3.s64 = ctx.r10.s64 + -22920;
	// bl 0x82ae4088
	ctx.lr = 0x83169934;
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

__attribute__((alias("__imp__sub_83169944"))) PPC_WEAK_FUNC(sub_83169944);
PPC_FUNC_IMPL(__imp__sub_83169944) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169948"))) PPC_WEAK_FUNC(sub_83169948);
PPC_FUNC_IMPL(__imp__sub_83169948) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// addi r8,r11,-1240
	ctx.r8.s64 = ctx.r11.s64 + -1240;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,5120
	ctx.r3.s64 = ctx.r6.s64 + 5120;
	// lwz r10,4(r8)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r8.u32 + 4);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// lwz r10,10056(r7)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r7.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r7)
	PPC_STORE_U32(ctx.r7.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1376, ctx.r11.u32);
	// bl 0x82d2b5c0
	ctx.lr = 0x83169994;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22904
	ctx.r3.s64 = ctx.r5.s64 + -22904;
	// bl 0x82ae4088
	ctx.lr = 0x831699A0;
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

__attribute__((alias("__imp__sub_831699B0"))) PPC_WEAK_FUNC(sub_831699B0);
PPC_FUNC_IMPL(__imp__sub_831699B0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r10,r8,5200
	ctx.r10.s64 = ctx.r8.s64 + 5200;
	// addi r3,r7,-24784
	ctx.r3.s64 = ctx.r7.s64 + -24784;
	// lwz r11,12136(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12136);
	// stw r10,12136(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12136, ctx.r10.u32);
	// stw r11,5200(r8)
	PPC_STORE_U32(ctx.r8.u32 + 5200, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831699D4"))) PPC_WEAK_FUNC(sub_831699D4);
PPC_FUNC_IMPL(__imp__sub_831699D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831699D8"))) PPC_WEAK_FUNC(sub_831699D8);
PPC_FUNC_IMPL(__imp__sub_831699D8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r10,r8,5212
	ctx.r10.s64 = ctx.r8.s64 + 5212;
	// addi r3,r7,-24768
	ctx.r3.s64 = ctx.r7.s64 + -24768;
	// lwz r11,12136(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12136);
	// stw r10,12136(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12136, ctx.r10.u32);
	// stw r11,5212(r8)
	PPC_STORE_U32(ctx.r8.u32 + 5212, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831699FC"))) PPC_WEAK_FUNC(sub_831699FC);
PPC_FUNC_IMPL(__imp__sub_831699FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169A00"))) PPC_WEAK_FUNC(sub_83169A00);
PPC_FUNC_IMPL(__imp__sub_83169A00) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r10,r8,5224
	ctx.r10.s64 = ctx.r8.s64 + 5224;
	// addi r3,r7,-24752
	ctx.r3.s64 = ctx.r7.s64 + -24752;
	// lwz r11,12136(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12136);
	// stw r10,12136(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12136, ctx.r10.u32);
	// stw r11,5224(r8)
	PPC_STORE_U32(ctx.r8.u32 + 5224, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169A24"))) PPC_WEAK_FUNC(sub_83169A24);
PPC_FUNC_IMPL(__imp__sub_83169A24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169A28"))) PPC_WEAK_FUNC(sub_83169A28);
PPC_FUNC_IMPL(__imp__sub_83169A28) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r11,-1228
	ctx.r7.s64 = ctx.r11.s64 + -1228;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,5240
	ctx.r4.s64 = ctx.r5.s64 + 5240;
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r10,4(r7)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r7.u32 + 4);
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r10,16(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 16);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// bl 0x82d2b5c0
	ctx.lr = 0x83169A9C;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-22888
	ctx.r3.s64 = ctx.r9.s64 + -22888;
	// bl 0x82ae4088
	ctx.lr = 0x83169AA8;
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

__attribute__((alias("__imp__sub_83169AB8"))) PPC_WEAK_FUNC(sub_83169AB8);
PPC_FUNC_IMPL(__imp__sub_83169AB8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// addi r8,r11,-1204
	ctx.r8.s64 = ctx.r11.s64 + -1204;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,5320
	ctx.r3.s64 = ctx.r6.s64 + 5320;
	// lwz r10,4(r8)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r8.u32 + 4);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// lwz r10,10056(r7)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r7.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r7)
	PPC_STORE_U32(ctx.r7.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1376, ctx.r11.u32);
	// bl 0x82d2b5c0
	ctx.lr = 0x83169B04;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22872
	ctx.r3.s64 = ctx.r5.s64 + -22872;
	// bl 0x82ae4088
	ctx.lr = 0x83169B10;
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

__attribute__((alias("__imp__sub_83169B20"))) PPC_WEAK_FUNC(sub_83169B20);
PPC_FUNC_IMPL(__imp__sub_83169B20) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r11,-1192
	ctx.r7.s64 = ctx.r11.s64 + -1192;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,5400
	ctx.r4.s64 = ctx.r5.s64 + 5400;
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r10,4(r7)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r7.u32 + 4);
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r10,16(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 16);
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r9,28(r9)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28);
	// stw r11,0(r9)
	PPC_STORE_U32(ctx.r9.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r7,40(r9)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r9.u32 + 40);
	// stw r11,0(r7)
	PPC_STORE_U32(ctx.r7.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r9,16(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// lwz r5,52(r9)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r9.u32 + 52);
	// stw r11,0(r5)
	PPC_STORE_U32(ctx.r5.u32 + 0, ctx.r11.u32);
	// lwz r11,-1376(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + -1376);
	// lwz r10,10056(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 10056);
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r10,10056(r6)
	PPC_STORE_U32(ctx.r6.u32 + 10056, ctx.r10.u32);
	// stw r11,-1376(r8)
	PPC_STORE_U32(ctx.r8.u32 + -1376, ctx.r11.u32);
	// bl 0x82d2b5c0
	ctx.lr = 0x83169C00;
	sub_82D2B5C0(ctx, base);
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r3,r4,-22856
	ctx.r3.s64 = ctx.r4.s64 + -22856;
	// bl 0x82ae4088
	ctx.lr = 0x83169C0C;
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

__attribute__((alias("__imp__sub_83169C1C"))) PPC_WEAK_FUNC(sub_83169C1C);
PPC_FUNC_IMPL(__imp__sub_83169C1C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169C20"))) PPC_WEAK_FUNC(sub_83169C20);
PPC_FUNC_IMPL(__imp__sub_83169C20) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r9,r11,12520
	ctx.r9.s64 = ctx.r11.s64 + 12520;
	// stw r10,4(r9)
	PPC_STORE_U32(ctx.r9.u32 + 4, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83169C34"))) PPC_WEAK_FUNC(sub_83169C34);
PPC_FUNC_IMPL(__imp__sub_83169C34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169C38"))) PPC_WEAK_FUNC(sub_83169C38);
PPC_FUNC_IMPL(__imp__sub_83169C38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r9,r11,13088
	ctx.r9.s64 = ctx.r11.s64 + 13088;
	// stw r10,4(r9)
	PPC_STORE_U32(ctx.r9.u32 + 4, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83169C4C"))) PPC_WEAK_FUNC(sub_83169C4C);
PPC_FUNC_IMPL(__imp__sub_83169C4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169C50"))) PPC_WEAK_FUNC(sub_83169C50);
PPC_FUNC_IMPL(__imp__sub_83169C50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r9,r11,12512
	ctx.r9.s64 = ctx.r11.s64 + 12512;
	// stw r10,4(r9)
	PPC_STORE_U32(ctx.r9.u32 + 4, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83169C64"))) PPC_WEAK_FUNC(sub_83169C64);
PPC_FUNC_IMPL(__imp__sub_83169C64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169C68"))) PPC_WEAK_FUNC(sub_83169C68);
PPC_FUNC_IMPL(__imp__sub_83169C68) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r9,r11,12792
	ctx.r9.s64 = ctx.r11.s64 + 12792;
	// stw r10,4(r9)
	PPC_STORE_U32(ctx.r9.u32 + 4, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83169C7C"))) PPC_WEAK_FUNC(sub_83169C7C);
PPC_FUNC_IMPL(__imp__sub_83169C7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169C80"))) PPC_WEAK_FUNC(sub_83169C80);
PPC_FUNC_IMPL(__imp__sub_83169C80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r10,0
	ctx.r10.s64 = 0;
	// addi r9,r11,12472
	ctx.r9.s64 = ctx.r11.s64 + 12472;
	// stw r10,4(r9)
	PPC_STORE_U32(ctx.r9.u32 + 4, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83169C94"))) PPC_WEAK_FUNC(sub_83169C94);
PPC_FUNC_IMPL(__imp__sub_83169C94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169C98"))) PPC_WEAK_FUNC(sub_83169C98);
PPC_FUNC_IMPL(__imp__sub_83169C98) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,5480
	ctx.r3.s64 = ctx.r11.s64 + 5480;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169CB0;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22840
	ctx.r3.s64 = ctx.r10.s64 + -22840;
	// bl 0x82ae4088
	ctx.lr = 0x83169CBC;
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

__attribute__((alias("__imp__sub_83169CCC"))) PPC_WEAK_FUNC(sub_83169CCC);
PPC_FUNC_IMPL(__imp__sub_83169CCC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169CD0"))) PPC_WEAK_FUNC(sub_83169CD0);
PPC_FUNC_IMPL(__imp__sub_83169CD0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,5560
	ctx.r3.s64 = ctx.r11.s64 + 5560;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169CE8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22824
	ctx.r3.s64 = ctx.r10.s64 + -22824;
	// bl 0x82ae4088
	ctx.lr = 0x83169CF4;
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

__attribute__((alias("__imp__sub_83169D04"))) PPC_WEAK_FUNC(sub_83169D04);
PPC_FUNC_IMPL(__imp__sub_83169D04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169D08"))) PPC_WEAK_FUNC(sub_83169D08);
PPC_FUNC_IMPL(__imp__sub_83169D08) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,5640
	ctx.r3.s64 = ctx.r11.s64 + 5640;
	// bl 0x82d2b5c0
	ctx.lr = 0x83169D20;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22808
	ctx.r3.s64 = ctx.r10.s64 + -22808;
	// bl 0x82ae4088
	ctx.lr = 0x83169D2C;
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

__attribute__((alias("__imp__sub_83169D3C"))) PPC_WEAK_FUNC(sub_83169D3C);
PPC_FUNC_IMPL(__imp__sub_83169D3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169D40"))) PPC_WEAK_FUNC(sub_83169D40);
PPC_FUNC_IMPL(__imp__sub_83169D40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25488
	ctx.r3.s64 = ctx.r11.s64 + -25488;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169D4C"))) PPC_WEAK_FUNC(sub_83169D4C);
PPC_FUNC_IMPL(__imp__sub_83169D4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169D50"))) PPC_WEAK_FUNC(sub_83169D50);
PPC_FUNC_IMPL(__imp__sub_83169D50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25480
	ctx.r3.s64 = ctx.r11.s64 + -25480;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169D5C"))) PPC_WEAK_FUNC(sub_83169D5C);
PPC_FUNC_IMPL(__imp__sub_83169D5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169D60"))) PPC_WEAK_FUNC(sub_83169D60);
PPC_FUNC_IMPL(__imp__sub_83169D60) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25472
	ctx.r3.s64 = ctx.r11.s64 + -25472;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169D6C"))) PPC_WEAK_FUNC(sub_83169D6C);
PPC_FUNC_IMPL(__imp__sub_83169D6C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

