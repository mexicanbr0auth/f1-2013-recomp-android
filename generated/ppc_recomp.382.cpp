#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_8315CD68"))) PPC_WEAK_FUNC(sub_8315CD68);
PPC_FUNC_IMPL(__imp__sub_8315CD68) {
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
	// lis r9,-32245
	ctx.r9.s64 = -2113208320;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32113
	ctx.r10.s64 = -2104557568;
	// addi r4,r9,-9544
	ctx.r4.s64 = ctx.r9.s64 + -9544;
	// addi r3,r8,26672
	ctx.r3.s64 = ctx.r8.s64 + 26672;
	// addi r6,r11,12400
	ctx.r6.s64 = ctx.r11.s64 + 12400;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-8616
	ctx.r5.s64 = ctx.r10.s64 + -8616;
	// bl 0x82d336b8
	ctx.lr = 0x8315CDA4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-31560
	ctx.r3.s64 = ctx.r7.s64 + -31560;
	// bl 0x82ae4088
	ctx.lr = 0x8315CDB0;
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

__attribute__((alias("__imp__sub_8315CDC0"))) PPC_WEAK_FUNC(sub_8315CDC0);
PPC_FUNC_IMPL(__imp__sub_8315CDC0) {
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
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32113
	ctx.r5.s64 = -2104557568;
	// lis r4,-32245
	ctx.r4.s64 = -2113208320;
	// lis r3,-31945
	ctx.r3.s64 = -2093547520;
	// addi r7,r11,-15668
	ctx.r7.s64 = ctx.r11.s64 + -15668;
	// addi r6,r10,12400
	ctx.r6.s64 = ctx.r10.s64 + 12400;
	// addi r4,r4,-9524
	ctx.r4.s64 = ctx.r4.s64 + -9524;
	// addi r3,r3,26816
	ctx.r3.s64 = ctx.r3.s64 + 26816;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,-9632
	ctx.r5.s64 = ctx.r5.s64 + -9632;
	// bl 0x82d336b8
	ctx.lr = 0x8315CE00;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-31544
	ctx.r3.s64 = ctx.r11.s64 + -31544;
	// bl 0x82ae4088
	ctx.lr = 0x8315CE0C;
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

__attribute__((alias("__imp__sub_8315CE1C"))) PPC_WEAK_FUNC(sub_8315CE1C);
PPC_FUNC_IMPL(__imp__sub_8315CE1C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315CE20"))) PPC_WEAK_FUNC(sub_8315CE20);
PPC_FUNC_IMPL(__imp__sub_8315CE20) {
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
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// lis r5,-32112
	ctx.r5.s64 = -2104492032;
	// lis r4,-32245
	ctx.r4.s64 = -2113208320;
	// lis r3,-31945
	ctx.r3.s64 = -2093547520;
	// addi r7,r11,-14464
	ctx.r7.s64 = ctx.r11.s64 + -14464;
	// addi r6,r10,25968
	ctx.r6.s64 = ctx.r10.s64 + 25968;
	// addi r4,r4,-9496
	ctx.r4.s64 = ctx.r4.s64 + -9496;
	// addi r3,r3,24720
	ctx.r3.s64 = ctx.r3.s64 + 24720;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,-18752
	ctx.r5.s64 = ctx.r5.s64 + -18752;
	// bl 0x82d336b8
	ctx.lr = 0x8315CE60;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-31528
	ctx.r3.s64 = ctx.r11.s64 + -31528;
	// bl 0x82ae4088
	ctx.lr = 0x8315CE6C;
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

__attribute__((alias("__imp__sub_8315CE7C"))) PPC_WEAK_FUNC(sub_8315CE7C);
PPC_FUNC_IMPL(__imp__sub_8315CE7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315CE80"))) PPC_WEAK_FUNC(sub_8315CE80);
PPC_FUNC_IMPL(__imp__sub_8315CE80) {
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
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// lis r5,-32112
	ctx.r5.s64 = -2104492032;
	// lis r4,-32245
	ctx.r4.s64 = -2113208320;
	// lis r3,-31945
	ctx.r3.s64 = -2093547520;
	// addi r7,r11,-14344
	ctx.r7.s64 = ctx.r11.s64 + -14344;
	// addi r6,r10,25968
	ctx.r6.s64 = ctx.r10.s64 + 25968;
	// addi r4,r4,-9476
	ctx.r4.s64 = ctx.r4.s64 + -9476;
	// addi r3,r3,27024
	ctx.r3.s64 = ctx.r3.s64 + 27024;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,-17696
	ctx.r5.s64 = ctx.r5.s64 + -17696;
	// bl 0x82d336b8
	ctx.lr = 0x8315CEC0;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-31512
	ctx.r3.s64 = ctx.r11.s64 + -31512;
	// bl 0x82ae4088
	ctx.lr = 0x8315CECC;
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

__attribute__((alias("__imp__sub_8315CEDC"))) PPC_WEAK_FUNC(sub_8315CEDC);
PPC_FUNC_IMPL(__imp__sub_8315CEDC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315CEE0"))) PPC_WEAK_FUNC(sub_8315CEE0);
PPC_FUNC_IMPL(__imp__sub_8315CEE0) {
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
	// lis r9,-32245
	ctx.r9.s64 = -2113208320;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32113
	ctx.r10.s64 = -2104557568;
	// addi r4,r9,-9456
	ctx.r4.s64 = ctx.r9.s64 + -9456;
	// addi r3,r8,25040
	ctx.r3.s64 = ctx.r8.s64 + 25040;
	// addi r6,r11,12400
	ctx.r6.s64 = ctx.r11.s64 + 12400;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-10256
	ctx.r5.s64 = ctx.r10.s64 + -10256;
	// bl 0x82d336b8
	ctx.lr = 0x8315CF1C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-31496
	ctx.r3.s64 = ctx.r7.s64 + -31496;
	// bl 0x82ae4088
	ctx.lr = 0x8315CF28;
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

__attribute__((alias("__imp__sub_8315CF38"))) PPC_WEAK_FUNC(sub_8315CF38);
PPC_FUNC_IMPL(__imp__sub_8315CF38) {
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
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r5,-32113
	ctx.r5.s64 = -2104557568;
	// lis r4,-32245
	ctx.r4.s64 = -2113208320;
	// lis r3,-31945
	ctx.r3.s64 = -2093547520;
	// addi r7,r11,-14332
	ctx.r7.s64 = ctx.r11.s64 + -14332;
	// addi r6,r10,12400
	ctx.r6.s64 = ctx.r10.s64 + 12400;
	// addi r4,r4,-9436
	ctx.r4.s64 = ctx.r4.s64 + -9436;
	// addi r3,r3,25712
	ctx.r3.s64 = ctx.r3.s64 + 25712;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,-10424
	ctx.r5.s64 = ctx.r5.s64 + -10424;
	// bl 0x82d336b8
	ctx.lr = 0x8315CF78;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-31480
	ctx.r3.s64 = ctx.r11.s64 + -31480;
	// bl 0x82ae4088
	ctx.lr = 0x8315CF84;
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

__attribute__((alias("__imp__sub_8315CF94"))) PPC_WEAK_FUNC(sub_8315CF94);
PPC_FUNC_IMPL(__imp__sub_8315CF94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315CF98"))) PPC_WEAK_FUNC(sub_8315CF98);
PPC_FUNC_IMPL(__imp__sub_8315CF98) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stfd f30,-24(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -24, ctx.f30.u64);
	// stfd f31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfd f31,10720(r11)
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r11.u32 + 10720);
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82ae33a8
	ctx.lr = 0x8315CFBC;
	sub_82AE33A8(ctx, base);
	// frsp f30,f1
	ctx.fpscr.disableFlushMode();
	ctx.f30.f64 = double(float(ctx.f1.f64));
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82ae32c8
	ctx.lr = 0x8315CFC8;
	sub_82AE32C8(ctx, base);
	// frsp f12,f1
	ctx.fpscr.disableFlushMode();
	ctx.f12.f64 = double(float(ctx.f1.f64));
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// addi r6,r8,26800
	ctx.r6.s64 = ctx.r8.s64 + 26800;
	// lfs f13,-30048(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + -30048);
	ctx.f13.f64 = double(temp.f32);
	// lfs f0,9884(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// fmuls f11,f30,f13
	ctx.f11.f64 = double(float(ctx.f30.f64 * ctx.f13.f64));
	// stfs f0,84(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f11,88(r1)
	temp.f32 = float(ctx.f11.f64);
	PPC_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f0,92(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// fmuls f10,f12,f13
	ctx.f10.f64 = double(float(ctx.f12.f64 * ctx.f13.f64));
	// stfs f10,80(r1)
	temp.f32 = float(ctx.f10.f64);
	PPC_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f30,-24(r1)
	ctx.f30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -24);
	// lfd f31,-16(r1)
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D020"))) PPC_WEAK_FUNC(sub_8315D020);
PPC_FUNC_IMPL(__imp__sub_8315D020) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stfd f30,-24(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -24, ctx.f30.u64);
	// stfd f31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lfd f31,-9408(r11)
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r11.u32 + -9408);
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82ae33a8
	ctx.lr = 0x8315D044;
	sub_82AE33A8(ctx, base);
	// frsp f30,f1
	ctx.fpscr.disableFlushMode();
	ctx.f30.f64 = double(float(ctx.f1.f64));
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82ae32c8
	ctx.lr = 0x8315D050;
	sub_82AE32C8(ctx, base);
	// frsp f12,f1
	ctx.fpscr.disableFlushMode();
	ctx.f12.f64 = double(float(ctx.f1.f64));
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// addi r6,r8,26896
	ctx.r6.s64 = ctx.r8.s64 + 26896;
	// lfs f13,-30048(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + -30048);
	ctx.f13.f64 = double(temp.f32);
	// lfs f0,9884(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// fmuls f11,f30,f13
	ctx.f11.f64 = double(float(ctx.f30.f64 * ctx.f13.f64));
	// stfs f0,84(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f11,88(r1)
	temp.f32 = float(ctx.f11.f64);
	PPC_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f0,92(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// fmuls f10,f12,f13
	ctx.f10.f64 = double(float(ctx.f12.f64 * ctx.f13.f64));
	// stfs f10,80(r1)
	temp.f32 = float(ctx.f10.f64);
	PPC_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f30,-24(r1)
	ctx.f30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -24);
	// lfd f31,-16(r1)
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D0A8"))) PPC_WEAK_FUNC(sub_8315D0A8);
PPC_FUNC_IMPL(__imp__sub_8315D0A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stfd f30,-24(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -24, ctx.f30.u64);
	// stfd f31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lfd f31,-9400(r11)
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r11.u32 + -9400);
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82ae33a8
	ctx.lr = 0x8315D0CC;
	sub_82AE33A8(ctx, base);
	// frsp f30,f1
	ctx.fpscr.disableFlushMode();
	ctx.f30.f64 = double(float(ctx.f1.f64));
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82ae32c8
	ctx.lr = 0x8315D0D8;
	sub_82AE32C8(ctx, base);
	// frsp f12,f1
	ctx.fpscr.disableFlushMode();
	ctx.f12.f64 = double(float(ctx.f1.f64));
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// addi r6,r8,27104
	ctx.r6.s64 = ctx.r8.s64 + 27104;
	// lfs f13,-30048(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + -30048);
	ctx.f13.f64 = double(temp.f32);
	// lfs f0,9884(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// fmuls f11,f30,f13
	ctx.f11.f64 = double(float(ctx.f30.f64 * ctx.f13.f64));
	// stfs f0,84(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 84, temp.u32);
	// stfs f11,88(r1)
	temp.f32 = float(ctx.f11.f64);
	PPC_STORE_U32(ctx.r1.u32 + 88, temp.u32);
	// stfs f0,92(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 92, temp.u32);
	// fmuls f10,f12,f13
	ctx.f10.f64 = double(float(ctx.f12.f64 * ctx.f13.f64));
	// stfs f10,80(r1)
	temp.f32 = float(ctx.f10.f64);
	PPC_STORE_U32(ctx.r1.u32 + 80, temp.u32);
	// lvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f30,-24(r1)
	ctx.f30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -24);
	// lfd f31,-16(r1)
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D130"))) PPC_WEAK_FUNC(sub_8315D130);
PPC_FUNC_IMPL(__imp__sub_8315D130) {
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
	// addi r5,r11,28064
	ctx.r5.s64 = ctx.r11.s64 + 28064;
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

__attribute__((alias("__imp__sub_8315D178"))) PPC_WEAK_FUNC(sub_8315D178);
PPC_FUNC_IMPL(__imp__sub_8315D178) {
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
	// addi r5,r11,28000
	ctx.r5.s64 = ctx.r11.s64 + 28000;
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

__attribute__((alias("__imp__sub_8315D1C0"))) PPC_WEAK_FUNC(sub_8315D1C0);
PPC_FUNC_IMPL(__imp__sub_8315D1C0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,28080
	ctx.r8.s64 = ctx.r10.s64 + 28080;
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

__attribute__((alias("__imp__sub_8315D1E0"))) PPC_WEAK_FUNC(sub_8315D1E0);
PPC_FUNC_IMPL(__imp__sub_8315D1E0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,28016
	ctx.r8.s64 = ctx.r10.s64 + 28016;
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

__attribute__((alias("__imp__sub_8315D200"))) PPC_WEAK_FUNC(sub_8315D200);
PPC_FUNC_IMPL(__imp__sub_8315D200) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,27952
	ctx.r8.s64 = ctx.r10.s64 + 27952;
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

__attribute__((alias("__imp__sub_8315D220"))) PPC_WEAK_FUNC(sub_8315D220);
PPC_FUNC_IMPL(__imp__sub_8315D220) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,28048
	ctx.r8.s64 = ctx.r10.s64 + 28048;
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

__attribute__((alias("__imp__sub_8315D240"))) PPC_WEAK_FUNC(sub_8315D240);
PPC_FUNC_IMPL(__imp__sub_8315D240) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,27984
	ctx.r8.s64 = ctx.r10.s64 + 27984;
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

__attribute__((alias("__imp__sub_8315D260"))) PPC_WEAK_FUNC(sub_8315D260);
PPC_FUNC_IMPL(__imp__sub_8315D260) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,27968
	ctx.r8.s64 = ctx.r10.s64 + 27968;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D27C"))) PPC_WEAK_FUNC(sub_8315D27C);
PPC_FUNC_IMPL(__imp__sub_8315D27C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D280"))) PPC_WEAK_FUNC(sub_8315D280);
PPC_FUNC_IMPL(__imp__sub_8315D280) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,28032
	ctx.r8.s64 = ctx.r10.s64 + 28032;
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

__attribute__((alias("__imp__sub_8315D2A0"))) PPC_WEAK_FUNC(sub_8315D2A0);
PPC_FUNC_IMPL(__imp__sub_8315D2A0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,27936
	ctx.r8.s64 = ctx.r10.s64 + 27936;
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

__attribute__((alias("__imp__sub_8315D2C0"))) PPC_WEAK_FUNC(sub_8315D2C0);
PPC_FUNC_IMPL(__imp__sub_8315D2C0) {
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
	// addi r5,r11,28240
	ctx.r5.s64 = ctx.r11.s64 + 28240;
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

__attribute__((alias("__imp__sub_8315D308"))) PPC_WEAK_FUNC(sub_8315D308);
PPC_FUNC_IMPL(__imp__sub_8315D308) {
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
	// addi r5,r11,28176
	ctx.r5.s64 = ctx.r11.s64 + 28176;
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

__attribute__((alias("__imp__sub_8315D350"))) PPC_WEAK_FUNC(sub_8315D350);
PPC_FUNC_IMPL(__imp__sub_8315D350) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,28256
	ctx.r8.s64 = ctx.r10.s64 + 28256;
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

__attribute__((alias("__imp__sub_8315D370"))) PPC_WEAK_FUNC(sub_8315D370);
PPC_FUNC_IMPL(__imp__sub_8315D370) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,28192
	ctx.r8.s64 = ctx.r10.s64 + 28192;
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

__attribute__((alias("__imp__sub_8315D390"))) PPC_WEAK_FUNC(sub_8315D390);
PPC_FUNC_IMPL(__imp__sub_8315D390) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,28128
	ctx.r8.s64 = ctx.r10.s64 + 28128;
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

__attribute__((alias("__imp__sub_8315D3B0"))) PPC_WEAK_FUNC(sub_8315D3B0);
PPC_FUNC_IMPL(__imp__sub_8315D3B0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,28224
	ctx.r8.s64 = ctx.r10.s64 + 28224;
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

__attribute__((alias("__imp__sub_8315D3D0"))) PPC_WEAK_FUNC(sub_8315D3D0);
PPC_FUNC_IMPL(__imp__sub_8315D3D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,28160
	ctx.r8.s64 = ctx.r10.s64 + 28160;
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

__attribute__((alias("__imp__sub_8315D3F0"))) PPC_WEAK_FUNC(sub_8315D3F0);
PPC_FUNC_IMPL(__imp__sub_8315D3F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,28144
	ctx.r8.s64 = ctx.r10.s64 + 28144;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D40C"))) PPC_WEAK_FUNC(sub_8315D40C);
PPC_FUNC_IMPL(__imp__sub_8315D40C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D410"))) PPC_WEAK_FUNC(sub_8315D410);
PPC_FUNC_IMPL(__imp__sub_8315D410) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,28208
	ctx.r8.s64 = ctx.r10.s64 + 28208;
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

__attribute__((alias("__imp__sub_8315D430"))) PPC_WEAK_FUNC(sub_8315D430);
PPC_FUNC_IMPL(__imp__sub_8315D430) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,28112
	ctx.r8.s64 = ctx.r10.s64 + 28112;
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

__attribute__((alias("__imp__sub_8315D450"))) PPC_WEAK_FUNC(sub_8315D450);
PPC_FUNC_IMPL(__imp__sub_8315D450) {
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
	// addi r5,r11,28448
	ctx.r5.s64 = ctx.r11.s64 + 28448;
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

__attribute__((alias("__imp__sub_8315D498"))) PPC_WEAK_FUNC(sub_8315D498);
PPC_FUNC_IMPL(__imp__sub_8315D498) {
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
	// addi r5,r11,28368
	ctx.r5.s64 = ctx.r11.s64 + 28368;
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

__attribute__((alias("__imp__sub_8315D4E0"))) PPC_WEAK_FUNC(sub_8315D4E0);
PPC_FUNC_IMPL(__imp__sub_8315D4E0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,28464
	ctx.r8.s64 = ctx.r10.s64 + 28464;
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

__attribute__((alias("__imp__sub_8315D500"))) PPC_WEAK_FUNC(sub_8315D500);
PPC_FUNC_IMPL(__imp__sub_8315D500) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,28384
	ctx.r8.s64 = ctx.r10.s64 + 28384;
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

__attribute__((alias("__imp__sub_8315D520"))) PPC_WEAK_FUNC(sub_8315D520);
PPC_FUNC_IMPL(__imp__sub_8315D520) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,28320
	ctx.r8.s64 = ctx.r10.s64 + 28320;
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

__attribute__((alias("__imp__sub_8315D540"))) PPC_WEAK_FUNC(sub_8315D540);
PPC_FUNC_IMPL(__imp__sub_8315D540) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,28432
	ctx.r8.s64 = ctx.r10.s64 + 28432;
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

__attribute__((alias("__imp__sub_8315D560"))) PPC_WEAK_FUNC(sub_8315D560);
PPC_FUNC_IMPL(__imp__sub_8315D560) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,28352
	ctx.r8.s64 = ctx.r10.s64 + 28352;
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

__attribute__((alias("__imp__sub_8315D580"))) PPC_WEAK_FUNC(sub_8315D580);
PPC_FUNC_IMPL(__imp__sub_8315D580) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,28336
	ctx.r8.s64 = ctx.r10.s64 + 28336;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D59C"))) PPC_WEAK_FUNC(sub_8315D59C);
PPC_FUNC_IMPL(__imp__sub_8315D59C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D5A0"))) PPC_WEAK_FUNC(sub_8315D5A0);
PPC_FUNC_IMPL(__imp__sub_8315D5A0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,28416
	ctx.r8.s64 = ctx.r10.s64 + 28416;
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

__attribute__((alias("__imp__sub_8315D5C0"))) PPC_WEAK_FUNC(sub_8315D5C0);
PPC_FUNC_IMPL(__imp__sub_8315D5C0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,28304
	ctx.r8.s64 = ctx.r10.s64 + 28304;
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

__attribute__((alias("__imp__sub_8315D5E0"))) PPC_WEAK_FUNC(sub_8315D5E0);
PPC_FUNC_IMPL(__imp__sub_8315D5E0) {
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
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// addi r31,r11,-5840
	ctx.r31.s64 = ctx.r11.s64 + -5840;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// bl 0x822cac08
	ctx.lr = 0x8315D600;
	sub_822CAC08(ctx, base);
	// lis r10,-32111
	ctx.r10.s64 = -2104426496;
	// stw r31,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r31.u32);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r9,r10,-24144
	ctx.r9.s64 = ctx.r10.s64 + -24144;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// bl 0x822ca060
	ctx.lr = 0x8315D618;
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

__attribute__((alias("__imp__sub_8315D634"))) PPC_WEAK_FUNC(sub_8315D634);
PPC_FUNC_IMPL(__imp__sub_8315D634) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D638"))) PPC_WEAK_FUNC(sub_8315D638);
PPC_FUNC_IMPL(__imp__sub_8315D638) {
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
	// addi r5,r11,29024
	ctx.r5.s64 = ctx.r11.s64 + 29024;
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

__attribute__((alias("__imp__sub_8315D680"))) PPC_WEAK_FUNC(sub_8315D680);
PPC_FUNC_IMPL(__imp__sub_8315D680) {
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
	// addi r5,r11,28832
	ctx.r5.s64 = ctx.r11.s64 + 28832;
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

__attribute__((alias("__imp__sub_8315D6C8"))) PPC_WEAK_FUNC(sub_8315D6C8);
PPC_FUNC_IMPL(__imp__sub_8315D6C8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,29056
	ctx.r8.s64 = ctx.r10.s64 + 29056;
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

__attribute__((alias("__imp__sub_8315D6E8"))) PPC_WEAK_FUNC(sub_8315D6E8);
PPC_FUNC_IMPL(__imp__sub_8315D6E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,28864
	ctx.r8.s64 = ctx.r10.s64 + 28864;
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

__attribute__((alias("__imp__sub_8315D708"))) PPC_WEAK_FUNC(sub_8315D708);
PPC_FUNC_IMPL(__imp__sub_8315D708) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,28688
	ctx.r8.s64 = ctx.r10.s64 + 28688;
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

__attribute__((alias("__imp__sub_8315D728"))) PPC_WEAK_FUNC(sub_8315D728);
PPC_FUNC_IMPL(__imp__sub_8315D728) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,28976
	ctx.r8.s64 = ctx.r10.s64 + 28976;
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

__attribute__((alias("__imp__sub_8315D748"))) PPC_WEAK_FUNC(sub_8315D748);
PPC_FUNC_IMPL(__imp__sub_8315D748) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,28784
	ctx.r8.s64 = ctx.r10.s64 + 28784;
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

__attribute__((alias("__imp__sub_8315D768"))) PPC_WEAK_FUNC(sub_8315D768);
PPC_FUNC_IMPL(__imp__sub_8315D768) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,28704
	ctx.r8.s64 = ctx.r10.s64 + 28704;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D784"))) PPC_WEAK_FUNC(sub_8315D784);
PPC_FUNC_IMPL(__imp__sub_8315D784) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D788"))) PPC_WEAK_FUNC(sub_8315D788);
PPC_FUNC_IMPL(__imp__sub_8315D788) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,28944
	ctx.r8.s64 = ctx.r10.s64 + 28944;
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

__attribute__((alias("__imp__sub_8315D7A8"))) PPC_WEAK_FUNC(sub_8315D7A8);
PPC_FUNC_IMPL(__imp__sub_8315D7A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,28576
	ctx.r8.s64 = ctx.r10.s64 + 28576;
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

__attribute__((alias("__imp__sub_8315D7C8"))) PPC_WEAK_FUNC(sub_8315D7C8);
PPC_FUNC_IMPL(__imp__sub_8315D7C8) {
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
	// addi r8,r9,29072
	ctx.r8.s64 = ctx.r9.s64 + 29072;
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

__attribute__((alias("__imp__sub_8315D7EC"))) PPC_WEAK_FUNC(sub_8315D7EC);
PPC_FUNC_IMPL(__imp__sub_8315D7EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D7F0"))) PPC_WEAK_FUNC(sub_8315D7F0);
PPC_FUNC_IMPL(__imp__sub_8315D7F0) {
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
	// addi r8,r9,28672
	ctx.r8.s64 = ctx.r9.s64 + 28672;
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

__attribute__((alias("__imp__sub_8315D814"))) PPC_WEAK_FUNC(sub_8315D814);
PPC_FUNC_IMPL(__imp__sub_8315D814) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D818"))) PPC_WEAK_FUNC(sub_8315D818);
PPC_FUNC_IMPL(__imp__sub_8315D818) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,28720
	ctx.r10.s64 = ctx.r11.s64 + 28720;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D82C"))) PPC_WEAK_FUNC(sub_8315D82C);
PPC_FUNC_IMPL(__imp__sub_8315D82C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D830"))) PPC_WEAK_FUNC(sub_8315D830);
PPC_FUNC_IMPL(__imp__sub_8315D830) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,28608
	ctx.r10.s64 = ctx.r11.s64 + 28608;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D844"))) PPC_WEAK_FUNC(sub_8315D844);
PPC_FUNC_IMPL(__imp__sub_8315D844) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D848"))) PPC_WEAK_FUNC(sub_8315D848);
PPC_FUNC_IMPL(__imp__sub_8315D848) {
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
	// addi r8,r9,28592
	ctx.r8.s64 = ctx.r9.s64 + 28592;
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

__attribute__((alias("__imp__sub_8315D86C"))) PPC_WEAK_FUNC(sub_8315D86C);
PPC_FUNC_IMPL(__imp__sub_8315D86C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D870"))) PPC_WEAK_FUNC(sub_8315D870);
PPC_FUNC_IMPL(__imp__sub_8315D870) {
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
	// addi r8,r9,28800
	ctx.r8.s64 = ctx.r9.s64 + 28800;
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

__attribute__((alias("__imp__sub_8315D894"))) PPC_WEAK_FUNC(sub_8315D894);
PPC_FUNC_IMPL(__imp__sub_8315D894) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D898"))) PPC_WEAK_FUNC(sub_8315D898);
PPC_FUNC_IMPL(__imp__sub_8315D898) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,29008
	ctx.r8.s64 = ctx.r10.s64 + 29008;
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

__attribute__((alias("__imp__sub_8315D8B8"))) PPC_WEAK_FUNC(sub_8315D8B8);
PPC_FUNC_IMPL(__imp__sub_8315D8B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,28848
	ctx.r8.s64 = ctx.r10.s64 + 28848;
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

__attribute__((alias("__imp__sub_8315D8D8"))) PPC_WEAK_FUNC(sub_8315D8D8);
PPC_FUNC_IMPL(__imp__sub_8315D8D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,28624
	ctx.r8.s64 = ctx.r10.s64 + 28624;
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

__attribute__((alias("__imp__sub_8315D8F8"))) PPC_WEAK_FUNC(sub_8315D8F8);
PPC_FUNC_IMPL(__imp__sub_8315D8F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,28640
	ctx.r8.s64 = ctx.r10.s64 + 28640;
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

__attribute__((alias("__imp__sub_8315D918"))) PPC_WEAK_FUNC(sub_8315D918);
PPC_FUNC_IMPL(__imp__sub_8315D918) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,8384
	ctx.r9.s64 = ctx.r11.s64 + 8384;
	// addi r8,r10,28656
	ctx.r8.s64 = ctx.r10.s64 + 28656;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D934"))) PPC_WEAK_FUNC(sub_8315D934);
PPC_FUNC_IMPL(__imp__sub_8315D934) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D938"))) PPC_WEAK_FUNC(sub_8315D938);
PPC_FUNC_IMPL(__imp__sub_8315D938) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,15072
	ctx.r9.s64 = ctx.r11.s64 + 15072;
	// addi r8,r10,29104
	ctx.r8.s64 = ctx.r10.s64 + 29104;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D954"))) PPC_WEAK_FUNC(sub_8315D954);
PPC_FUNC_IMPL(__imp__sub_8315D954) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D958"))) PPC_WEAK_FUNC(sub_8315D958);
PPC_FUNC_IMPL(__imp__sub_8315D958) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-1712
	ctx.r9.s64 = ctx.r11.s64 + -1712;
	// addi r8,r10,29040
	ctx.r8.s64 = ctx.r10.s64 + 29040;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D974"))) PPC_WEAK_FUNC(sub_8315D974);
PPC_FUNC_IMPL(__imp__sub_8315D974) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D978"))) PPC_WEAK_FUNC(sub_8315D978);
PPC_FUNC_IMPL(__imp__sub_8315D978) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,-12312
	ctx.r6.s64 = ctx.r8.s64 + -12312;
	// addi r3,r7,-31296
	ctx.r3.s64 = ctx.r7.s64 + -31296;
	// lwz r11,28548(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28548);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,28548(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28548, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315D9A0"))) PPC_WEAK_FUNC(sub_8315D9A0);
PPC_FUNC_IMPL(__imp__sub_8315D9A0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,-11760
	ctx.r6.s64 = ctx.r8.s64 + -11760;
	// addi r3,r7,-31272
	ctx.r3.s64 = ctx.r7.s64 + -31272;
	// lwz r11,28548(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28548);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,28548(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28548, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315D9C8"))) PPC_WEAK_FUNC(sub_8315D9C8);
PPC_FUNC_IMPL(__imp__sub_8315D9C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-1712
	ctx.r9.s64 = ctx.r11.s64 + -1712;
	// addi r8,r10,28960
	ctx.r8.s64 = ctx.r10.s64 + 28960;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315D9E4"))) PPC_WEAK_FUNC(sub_8315D9E4);
PPC_FUNC_IMPL(__imp__sub_8315D9E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315D9E8"))) PPC_WEAK_FUNC(sub_8315D9E8);
PPC_FUNC_IMPL(__imp__sub_8315D9E8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,-11740
	ctx.r6.s64 = ctx.r8.s64 + -11740;
	// addi r3,r7,-31248
	ctx.r3.s64 = ctx.r7.s64 + -31248;
	// lwz r11,28548(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28548);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,28548(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28548, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315DA10"))) PPC_WEAK_FUNC(sub_8315DA10);
PPC_FUNC_IMPL(__imp__sub_8315DA10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,14592
	ctx.r9.s64 = ctx.r11.s64 + 14592;
	// addi r8,r10,28816
	ctx.r8.s64 = ctx.r10.s64 + 28816;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DA2C"))) PPC_WEAK_FUNC(sub_8315DA2C);
PPC_FUNC_IMPL(__imp__sub_8315DA2C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DA30"))) PPC_WEAK_FUNC(sub_8315DA30);
PPC_FUNC_IMPL(__imp__sub_8315DA30) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-1712
	ctx.r9.s64 = ctx.r11.s64 + -1712;
	// addi r8,r10,28992
	ctx.r8.s64 = ctx.r10.s64 + 28992;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DA4C"))) PPC_WEAK_FUNC(sub_8315DA4C);
PPC_FUNC_IMPL(__imp__sub_8315DA4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DA50"))) PPC_WEAK_FUNC(sub_8315DA50);
PPC_FUNC_IMPL(__imp__sub_8315DA50) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,-11728
	ctx.r6.s64 = ctx.r8.s64 + -11728;
	// addi r3,r7,-31224
	ctx.r3.s64 = ctx.r7.s64 + -31224;
	// lwz r11,28548(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28548);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,28548(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28548, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315DA78"))) PPC_WEAK_FUNC(sub_8315DA78);
PPC_FUNC_IMPL(__imp__sub_8315DA78) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,-11716
	ctx.r6.s64 = ctx.r8.s64 + -11716;
	// addi r3,r7,-31200
	ctx.r3.s64 = ctx.r7.s64 + -31200;
	// lwz r11,28548(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28548);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,28548(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28548, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315DAA0"))) PPC_WEAK_FUNC(sub_8315DAA0);
PPC_FUNC_IMPL(__imp__sub_8315DAA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-1712
	ctx.r9.s64 = ctx.r11.s64 + -1712;
	// addi r8,r10,28752
	ctx.r8.s64 = ctx.r10.s64 + 28752;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DABC"))) PPC_WEAK_FUNC(sub_8315DABC);
PPC_FUNC_IMPL(__imp__sub_8315DABC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DAC0"))) PPC_WEAK_FUNC(sub_8315DAC0);
PPC_FUNC_IMPL(__imp__sub_8315DAC0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,-11696
	ctx.r6.s64 = ctx.r8.s64 + -11696;
	// addi r3,r7,-31176
	ctx.r3.s64 = ctx.r7.s64 + -31176;
	// lwz r11,28548(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28548);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,28548(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28548, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315DAE8"))) PPC_WEAK_FUNC(sub_8315DAE8);
PPC_FUNC_IMPL(__imp__sub_8315DAE8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,-11684
	ctx.r6.s64 = ctx.r8.s64 + -11684;
	// addi r3,r7,-31152
	ctx.r3.s64 = ctx.r7.s64 + -31152;
	// lwz r11,28548(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28548);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,28548(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28548, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315DB10"))) PPC_WEAK_FUNC(sub_8315DB10);
PPC_FUNC_IMPL(__imp__sub_8315DB10) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,-11672
	ctx.r6.s64 = ctx.r8.s64 + -11672;
	// addi r3,r7,-31128
	ctx.r3.s64 = ctx.r7.s64 + -31128;
	// lwz r11,28548(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28548);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,28548(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28548, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315DB38"))) PPC_WEAK_FUNC(sub_8315DB38);
PPC_FUNC_IMPL(__imp__sub_8315DB38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-1712
	ctx.r9.s64 = ctx.r11.s64 + -1712;
	// addi r8,r10,28736
	ctx.r8.s64 = ctx.r10.s64 + 28736;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DB54"))) PPC_WEAK_FUNC(sub_8315DB54);
PPC_FUNC_IMPL(__imp__sub_8315DB54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DB58"))) PPC_WEAK_FUNC(sub_8315DB58);
PPC_FUNC_IMPL(__imp__sub_8315DB58) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,-11660
	ctx.r6.s64 = ctx.r8.s64 + -11660;
	// addi r3,r7,-31104
	ctx.r3.s64 = ctx.r7.s64 + -31104;
	// lwz r11,28548(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28548);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,28548(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28548, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315DB80"))) PPC_WEAK_FUNC(sub_8315DB80);
PPC_FUNC_IMPL(__imp__sub_8315DB80) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31957
	ctx.r8.s64 = -2094333952;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,-11648
	ctx.r6.s64 = ctx.r8.s64 + -11648;
	// addi r3,r7,-31080
	ctx.r3.s64 = ctx.r7.s64 + -31080;
	// lwz r11,28548(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28548);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,28548(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28548, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315DBA8"))) PPC_WEAK_FUNC(sub_8315DBA8);
PPC_FUNC_IMPL(__imp__sub_8315DBA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-1712
	ctx.r9.s64 = ctx.r11.s64 + -1712;
	// addi r8,r10,28768
	ctx.r8.s64 = ctx.r10.s64 + 28768;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DBC4"))) PPC_WEAK_FUNC(sub_8315DBC4);
PPC_FUNC_IMPL(__imp__sub_8315DBC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DBC8"))) PPC_WEAK_FUNC(sub_8315DBC8);
PPC_FUNC_IMPL(__imp__sub_8315DBC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r10,-32245
	ctx.r10.s64 = -2113208320;
	// lis r9,-32245
	ctx.r9.s64 = -2113208320;
	// lis r8,-32245
	ctx.r8.s64 = -2113208320;
	// lis r7,-31945
	ctx.r7.s64 = -2093547520;
	// addi r6,r11,9360
	ctx.r6.s64 = ctx.r11.s64 + 9360;
	// addi r5,r10,9344
	ctx.r5.s64 = ctx.r10.s64 + 9344;
	// addi r4,r9,9328
	ctx.r4.s64 = ctx.r9.s64 + 9328;
	// addi r3,r8,9312
	ctx.r3.s64 = ctx.r8.s64 + 9312;
	// addi r11,r7,28880
	ctx.r11.s64 = ctx.r7.s64 + 28880;
	// li r10,48
	ctx.r10.s64 = 48;
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r9,32
	ctx.r9.s64 = 32;
	// lvx128 v62,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r8,16
	ctx.r8.s64 = 16;
	// lvx128 v61,r0,r4
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v60,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v60,r0,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r11,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32 + ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v62,r11,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32 + ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v61,r11,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DC20"))) PPC_WEAK_FUNC(sub_8315DC20);
PPC_FUNC_IMPL(__imp__sub_8315DC20) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lwz r11,28560(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28560);
	// addi r10,r11,1
	ctx.r10.s64 = ctx.r11.s64 + 1;
	// stw r10,28560(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28560, ctx.r10.u32);
	// stw r11,29468(r8)
	PPC_STORE_U32(ctx.r8.u32 + 29468, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DC3C"))) PPC_WEAK_FUNC(sub_8315DC3C);
PPC_FUNC_IMPL(__imp__sub_8315DC3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DC40"))) PPC_WEAK_FUNC(sub_8315DC40);
PPC_FUNC_IMPL(__imp__sub_8315DC40) {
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
	// addi r3,r11,29444
	ctx.r3.s64 = ctx.r11.s64 + 29444;
	// bl 0x82da4228
	ctx.lr = 0x8315DC58;
	sub_82DA4228(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-31312
	ctx.r3.s64 = ctx.r10.s64 + -31312;
	// bl 0x82ae4088
	ctx.lr = 0x8315DC64;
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

__attribute__((alias("__imp__sub_8315DC74"))) PPC_WEAK_FUNC(sub_8315DC74);
PPC_FUNC_IMPL(__imp__sub_8315DC74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DC78"))) PPC_WEAK_FUNC(sub_8315DC78);
PPC_FUNC_IMPL(__imp__sub_8315DC78) {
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
	// addi r3,r11,29248
	ctx.r3.s64 = ctx.r11.s64 + 29248;
	// bl 0x82da4198
	ctx.lr = 0x8315DC90;
	sub_82DA4198(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-31328
	ctx.r3.s64 = ctx.r10.s64 + -31328;
	// bl 0x82ae4088
	ctx.lr = 0x8315DC9C;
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

__attribute__((alias("__imp__sub_8315DCAC"))) PPC_WEAK_FUNC(sub_8315DCAC);
PPC_FUNC_IMPL(__imp__sub_8315DCAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DCB0"))) PPC_WEAK_FUNC(sub_8315DCB0);
PPC_FUNC_IMPL(__imp__sub_8315DCB0) {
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
	// addi r3,r11,29272
	ctx.r3.s64 = ctx.r11.s64 + 29272;
	// bl 0x82da40f0
	ctx.lr = 0x8315DCC8;
	sub_82DA40F0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-31344
	ctx.r3.s64 = ctx.r10.s64 + -31344;
	// bl 0x82ae4088
	ctx.lr = 0x8315DCD4;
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

__attribute__((alias("__imp__sub_8315DCE4"))) PPC_WEAK_FUNC(sub_8315DCE4);
PPC_FUNC_IMPL(__imp__sub_8315DCE4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DCE8"))) PPC_WEAK_FUNC(sub_8315DCE8);
PPC_FUNC_IMPL(__imp__sub_8315DCE8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lwz r11,28560(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28560);
	// addi r10,r11,1
	ctx.r10.s64 = ctx.r11.s64 + 1;
	// stw r10,28560(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28560, ctx.r10.u32);
	// stw r11,29464(r8)
	PPC_STORE_U32(ctx.r8.u32 + 29464, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DD04"))) PPC_WEAK_FUNC(sub_8315DD04);
PPC_FUNC_IMPL(__imp__sub_8315DD04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DD08"))) PPC_WEAK_FUNC(sub_8315DD08);
PPC_FUNC_IMPL(__imp__sub_8315DD08) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lwz r11,28560(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28560);
	// addi r10,r11,1
	ctx.r10.s64 = ctx.r11.s64 + 1;
	// stw r10,28560(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28560, ctx.r10.u32);
	// stw r11,29268(r8)
	PPC_STORE_U32(ctx.r8.u32 + 29268, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DD24"))) PPC_WEAK_FUNC(sub_8315DD24);
PPC_FUNC_IMPL(__imp__sub_8315DD24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DD28"))) PPC_WEAK_FUNC(sub_8315DD28);
PPC_FUNC_IMPL(__imp__sub_8315DD28) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lwz r11,28560(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28560);
	// addi r10,r11,1
	ctx.r10.s64 = ctx.r11.s64 + 1;
	// stw r10,28560(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28560, ctx.r10.u32);
	// stw r11,29244(r8)
	PPC_STORE_U32(ctx.r8.u32 + 29244, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DD44"))) PPC_WEAK_FUNC(sub_8315DD44);
PPC_FUNC_IMPL(__imp__sub_8315DD44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DD48"))) PPC_WEAK_FUNC(sub_8315DD48);
PPC_FUNC_IMPL(__imp__sub_8315DD48) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lwz r11,28560(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28560);
	// addi r10,r11,1
	ctx.r10.s64 = ctx.r11.s64 + 1;
	// stw r10,28560(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28560, ctx.r10.u32);
	// stw r11,29440(r8)
	PPC_STORE_U32(ctx.r8.u32 + 29440, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DD64"))) PPC_WEAK_FUNC(sub_8315DD64);
PPC_FUNC_IMPL(__imp__sub_8315DD64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DD68"))) PPC_WEAK_FUNC(sub_8315DD68);
PPC_FUNC_IMPL(__imp__sub_8315DD68) {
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
	// addi r3,r11,29296
	ctx.r3.s64 = ctx.r11.s64 + 29296;
	// bl 0x82d6dd70
	ctx.lr = 0x8315DD80;
	sub_82D6DD70(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-31360
	ctx.r3.s64 = ctx.r10.s64 + -31360;
	// bl 0x82ae4088
	ctx.lr = 0x8315DD8C;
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

__attribute__((alias("__imp__sub_8315DD9C"))) PPC_WEAK_FUNC(sub_8315DD9C);
PPC_FUNC_IMPL(__imp__sub_8315DD9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DDA0"))) PPC_WEAK_FUNC(sub_8315DDA0);
PPC_FUNC_IMPL(__imp__sub_8315DDA0) {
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
	// addi r5,r11,31760
	ctx.r5.s64 = ctx.r11.s64 + 31760;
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

__attribute__((alias("__imp__sub_8315DDE8"))) PPC_WEAK_FUNC(sub_8315DDE8);
PPC_FUNC_IMPL(__imp__sub_8315DDE8) {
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
	// addi r5,r11,31664
	ctx.r5.s64 = ctx.r11.s64 + 31664;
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

__attribute__((alias("__imp__sub_8315DE30"))) PPC_WEAK_FUNC(sub_8315DE30);
PPC_FUNC_IMPL(__imp__sub_8315DE30) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,31776
	ctx.r8.s64 = ctx.r10.s64 + 31776;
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

__attribute__((alias("__imp__sub_8315DE50"))) PPC_WEAK_FUNC(sub_8315DE50);
PPC_FUNC_IMPL(__imp__sub_8315DE50) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,31696
	ctx.r8.s64 = ctx.r10.s64 + 31696;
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

__attribute__((alias("__imp__sub_8315DE70"))) PPC_WEAK_FUNC(sub_8315DE70);
PPC_FUNC_IMPL(__imp__sub_8315DE70) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,31584
	ctx.r8.s64 = ctx.r10.s64 + 31584;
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

__attribute__((alias("__imp__sub_8315DE90"))) PPC_WEAK_FUNC(sub_8315DE90);
PPC_FUNC_IMPL(__imp__sub_8315DE90) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,31728
	ctx.r8.s64 = ctx.r10.s64 + 31728;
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

__attribute__((alias("__imp__sub_8315DEB0"))) PPC_WEAK_FUNC(sub_8315DEB0);
PPC_FUNC_IMPL(__imp__sub_8315DEB0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,31632
	ctx.r8.s64 = ctx.r10.s64 + 31632;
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

__attribute__((alias("__imp__sub_8315DED0"))) PPC_WEAK_FUNC(sub_8315DED0);
PPC_FUNC_IMPL(__imp__sub_8315DED0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,31600
	ctx.r8.s64 = ctx.r10.s64 + 31600;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DEEC"))) PPC_WEAK_FUNC(sub_8315DEEC);
PPC_FUNC_IMPL(__imp__sub_8315DEEC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DEF0"))) PPC_WEAK_FUNC(sub_8315DEF0);
PPC_FUNC_IMPL(__imp__sub_8315DEF0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,31712
	ctx.r8.s64 = ctx.r10.s64 + 31712;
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

__attribute__((alias("__imp__sub_8315DF10"))) PPC_WEAK_FUNC(sub_8315DF10);
PPC_FUNC_IMPL(__imp__sub_8315DF10) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,31488
	ctx.r8.s64 = ctx.r10.s64 + 31488;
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

__attribute__((alias("__imp__sub_8315DF30"))) PPC_WEAK_FUNC(sub_8315DF30);
PPC_FUNC_IMPL(__imp__sub_8315DF30) {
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
	// addi r8,r9,31952
	ctx.r8.s64 = ctx.r9.s64 + 31952;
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

__attribute__((alias("__imp__sub_8315DF54"))) PPC_WEAK_FUNC(sub_8315DF54);
PPC_FUNC_IMPL(__imp__sub_8315DF54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DF58"))) PPC_WEAK_FUNC(sub_8315DF58);
PPC_FUNC_IMPL(__imp__sub_8315DF58) {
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
	// addi r8,r9,31568
	ctx.r8.s64 = ctx.r9.s64 + 31568;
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

__attribute__((alias("__imp__sub_8315DF7C"))) PPC_WEAK_FUNC(sub_8315DF7C);
PPC_FUNC_IMPL(__imp__sub_8315DF7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DF80"))) PPC_WEAK_FUNC(sub_8315DF80);
PPC_FUNC_IMPL(__imp__sub_8315DF80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,31616
	ctx.r10.s64 = ctx.r11.s64 + 31616;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DF94"))) PPC_WEAK_FUNC(sub_8315DF94);
PPC_FUNC_IMPL(__imp__sub_8315DF94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DF98"))) PPC_WEAK_FUNC(sub_8315DF98);
PPC_FUNC_IMPL(__imp__sub_8315DF98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,31520
	ctx.r10.s64 = ctx.r11.s64 + 31520;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315DFAC"))) PPC_WEAK_FUNC(sub_8315DFAC);
PPC_FUNC_IMPL(__imp__sub_8315DFAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DFB0"))) PPC_WEAK_FUNC(sub_8315DFB0);
PPC_FUNC_IMPL(__imp__sub_8315DFB0) {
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
	// addi r8,r9,31504
	ctx.r8.s64 = ctx.r9.s64 + 31504;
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

__attribute__((alias("__imp__sub_8315DFD4"))) PPC_WEAK_FUNC(sub_8315DFD4);
PPC_FUNC_IMPL(__imp__sub_8315DFD4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315DFD8"))) PPC_WEAK_FUNC(sub_8315DFD8);
PPC_FUNC_IMPL(__imp__sub_8315DFD8) {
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
	// addi r8,r9,31648
	ctx.r8.s64 = ctx.r9.s64 + 31648;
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

__attribute__((alias("__imp__sub_8315DFFC"))) PPC_WEAK_FUNC(sub_8315DFFC);
PPC_FUNC_IMPL(__imp__sub_8315DFFC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E000"))) PPC_WEAK_FUNC(sub_8315E000);
PPC_FUNC_IMPL(__imp__sub_8315E000) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,31744
	ctx.r8.s64 = ctx.r10.s64 + 31744;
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

__attribute__((alias("__imp__sub_8315E020"))) PPC_WEAK_FUNC(sub_8315E020);
PPC_FUNC_IMPL(__imp__sub_8315E020) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,31680
	ctx.r8.s64 = ctx.r10.s64 + 31680;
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

__attribute__((alias("__imp__sub_8315E040"))) PPC_WEAK_FUNC(sub_8315E040);
PPC_FUNC_IMPL(__imp__sub_8315E040) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,31536
	ctx.r8.s64 = ctx.r10.s64 + 31536;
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

__attribute__((alias("__imp__sub_8315E060"))) PPC_WEAK_FUNC(sub_8315E060);
PPC_FUNC_IMPL(__imp__sub_8315E060) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,31552
	ctx.r8.s64 = ctx.r10.s64 + 31552;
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

__attribute__((alias("__imp__sub_8315E080"))) PPC_WEAK_FUNC(sub_8315E080);
PPC_FUNC_IMPL(__imp__sub_8315E080) {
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
	// lis r9,-32245
	ctx.r9.s64 = -2113208320;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32106
	ctx.r10.s64 = -2104098816;
	// addi r4,r9,12780
	ctx.r4.s64 = ctx.r9.s64 + 12780;
	// addi r3,r8,31872
	ctx.r3.s64 = ctx.r8.s64 + 31872;
	// addi r6,r11,13776
	ctx.r6.s64 = ctx.r11.s64 + 13776;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-2688
	ctx.r5.s64 = ctx.r10.s64 + -2688;
	// bl 0x82d336b8
	ctx.lr = 0x8315E0BC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-31040
	ctx.r3.s64 = ctx.r7.s64 + -31040;
	// bl 0x82ae4088
	ctx.lr = 0x8315E0C8;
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

__attribute__((alias("__imp__sub_8315E0D8"))) PPC_WEAK_FUNC(sub_8315E0D8);
PPC_FUNC_IMPL(__imp__sub_8315E0D8) {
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
	// lis r9,-32245
	ctx.r9.s64 = -2113208320;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32106
	ctx.r10.s64 = -2104098816;
	// addi r4,r9,16160
	ctx.r4.s64 = ctx.r9.s64 + 16160;
	// addi r3,r8,31792
	ctx.r3.s64 = ctx.r8.s64 + 31792;
	// addi r6,r11,12240
	ctx.r6.s64 = ctx.r11.s64 + 12240;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-3000
	ctx.r5.s64 = ctx.r10.s64 + -3000;
	// bl 0x82d336b8
	ctx.lr = 0x8315E114;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-31024
	ctx.r3.s64 = ctx.r7.s64 + -31024;
	// bl 0x82ae4088
	ctx.lr = 0x8315E120;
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

__attribute__((alias("__imp__sub_8315E130"))) PPC_WEAK_FUNC(sub_8315E130);
PPC_FUNC_IMPL(__imp__sub_8315E130) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31944
	ctx.r11.s64 = -2093481984;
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
	// addi r5,r11,-32384
	ctx.r5.s64 = ctx.r11.s64 + -32384;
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

__attribute__((alias("__imp__sub_8315E178"))) PPC_WEAK_FUNC(sub_8315E178);
PPC_FUNC_IMPL(__imp__sub_8315E178) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31944
	ctx.r11.s64 = -2093481984;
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
	// addi r5,r11,-32576
	ctx.r5.s64 = ctx.r11.s64 + -32576;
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

__attribute__((alias("__imp__sub_8315E1C0"))) PPC_WEAK_FUNC(sub_8315E1C0);
PPC_FUNC_IMPL(__imp__sub_8315E1C0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,-32368
	ctx.r8.s64 = ctx.r10.s64 + -32368;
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

__attribute__((alias("__imp__sub_8315E1E0"))) PPC_WEAK_FUNC(sub_8315E1E0);
PPC_FUNC_IMPL(__imp__sub_8315E1E0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-32464
	ctx.r8.s64 = ctx.r10.s64 + -32464;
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

__attribute__((alias("__imp__sub_8315E200"))) PPC_WEAK_FUNC(sub_8315E200);
PPC_FUNC_IMPL(__imp__sub_8315E200) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,32512
	ctx.r8.s64 = ctx.r10.s64 + 32512;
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

__attribute__((alias("__imp__sub_8315E220"))) PPC_WEAK_FUNC(sub_8315E220);
PPC_FUNC_IMPL(__imp__sub_8315E220) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,-32432
	ctx.r8.s64 = ctx.r10.s64 + -32432;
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

__attribute__((alias("__imp__sub_8315E240"))) PPC_WEAK_FUNC(sub_8315E240);
PPC_FUNC_IMPL(__imp__sub_8315E240) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,32704
	ctx.r8.s64 = ctx.r10.s64 + 32704;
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

__attribute__((alias("__imp__sub_8315E260"))) PPC_WEAK_FUNC(sub_8315E260);
PPC_FUNC_IMPL(__imp__sub_8315E260) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,32528
	ctx.r8.s64 = ctx.r10.s64 + 32528;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E27C"))) PPC_WEAK_FUNC(sub_8315E27C);
PPC_FUNC_IMPL(__imp__sub_8315E27C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E280"))) PPC_WEAK_FUNC(sub_8315E280);
PPC_FUNC_IMPL(__imp__sub_8315E280) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-32448
	ctx.r8.s64 = ctx.r10.s64 + -32448;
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

__attribute__((alias("__imp__sub_8315E2A0"))) PPC_WEAK_FUNC(sub_8315E2A0);
PPC_FUNC_IMPL(__imp__sub_8315E2A0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,32416
	ctx.r8.s64 = ctx.r10.s64 + 32416;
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

__attribute__((alias("__imp__sub_8315E2C0"))) PPC_WEAK_FUNC(sub_8315E2C0);
PPC_FUNC_IMPL(__imp__sub_8315E2C0) {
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
	// lis r11,-31944
	ctx.r11.s64 = -2093481984;
	// lis r4,4660
	ctx.r4.s64 = 305397760;
	// addi r3,r11,-32352
	ctx.r3.s64 = ctx.r11.s64 + -32352;
	// ori r4,r4,22136
	ctx.r4.u64 = ctx.r4.u64 | 22136;
	// bl 0x82bbccc0
	ctx.lr = 0x8315E2E0;
	sub_82BBCCC0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-31008
	ctx.r3.s64 = ctx.r10.s64 + -31008;
	// bl 0x82ae4088
	ctx.lr = 0x8315E2EC;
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

__attribute__((alias("__imp__sub_8315E2FC"))) PPC_WEAK_FUNC(sub_8315E2FC);
PPC_FUNC_IMPL(__imp__sub_8315E2FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E300"))) PPC_WEAK_FUNC(sub_8315E300);
PPC_FUNC_IMPL(__imp__sub_8315E300) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// lis r9,-32245
	ctx.r9.s64 = -2113208320;
	// lis r8,-32245
	ctx.r8.s64 = -2113208320;
	// lis r7,-32249
	ctx.r7.s64 = -2113470464;
	// lis r6,-32245
	ctx.r6.s64 = -2113208320;
	// lis r5,-32245
	ctx.r5.s64 = -2113208320;
	// addi r11,r11,-16320
	ctx.r11.s64 = ctx.r11.s64 + -16320;
	// addi r10,r10,12528
	ctx.r10.s64 = ctx.r10.s64 + 12528;
	// addi r9,r9,18496
	ctx.r9.s64 = ctx.r9.s64 + 18496;
	// addi r8,r8,18480
	ctx.r8.s64 = ctx.r8.s64 + 18480;
	// addi r7,r7,12560
	ctx.r7.s64 = ctx.r7.s64 + 12560;
	// addi r6,r6,18464
	ctx.r6.s64 = ctx.r6.s64 + 18464;
	// lvx128 v63,r0,r11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r5,r5,18448
	ctx.r5.s64 = ctx.r5.s64 + 18448;
	// lvx128 v62,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r4,-32245
	ctx.r4.s64 = -2113208320;
	// lvx128 v61,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r3,-31945
	ctx.r3.s64 = -2093547520;
	// lvx128 v60,r0,r8
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v59,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r4,r4,17904
	ctx.r4.s64 = ctx.r4.s64 + 17904;
	// lvx128 v58,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v58.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r3,r3,32720
	ctx.r3.s64 = ctx.r3.s64 + 32720;
	// lvx128 v57,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v57.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r11,16
	ctx.r11.s64 = 16;
	// li r10,32
	ctx.r10.s64 = 32;
	// li r9,48
	ctx.r9.s64 = 48;
	// li r8,64
	ctx.r8.s64 = 64;
	// lvx128 v56,r0,r4
	simde_mm_store_si128((simde__m128i*)ctx.v56.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r7,80
	ctx.r7.s64 = 80;
	// stvx128 v63,r0,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r6,96
	ctx.r6.s64 = 96;
	// stvx128 v62,r3,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r5,112
	ctx.r5.s64 = 112;
	// stvx128 v61,r3,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v60,r3,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v59,r3,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v58,r3,r7
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r7.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v57,r3,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v57.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v56,r3,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v56.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E3A8"))) PPC_WEAK_FUNC(sub_8315E3A8);
PPC_FUNC_IMPL(__imp__sub_8315E3A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r10,-32245
	ctx.r10.s64 = -2113208320;
	// addi r5,r11,14592
	ctx.r5.s64 = ctx.r11.s64 + 14592;
	// lis r9,-32245
	ctx.r9.s64 = -2113208320;
	// lis r8,-32245
	ctx.r8.s64 = -2113208320;
	// lis r7,-32245
	ctx.r7.s64 = -2113208320;
	// lis r6,-31944
	ctx.r6.s64 = -2093481984;
	// addi r4,r10,18496
	ctx.r4.s64 = ctx.r10.s64 + 18496;
	// lvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r3,r9,18480
	ctx.r3.s64 = ctx.r9.s64 + 18480;
	// addi r9,r6,-32560
	ctx.r9.s64 = ctx.r6.s64 + -32560;
	// addi r11,r8,18448
	ctx.r11.s64 = ctx.r8.s64 + 18448;
	// addi r10,r7,17904
	ctx.r10.s64 = ctx.r7.s64 + 17904;
	// li r8,16
	ctx.r8.s64 = 16;
	// lvx128 v62,r0,r4
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r7,32
	ctx.r7.s64 = 32;
	// lvx128 v61,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r6,48
	ctx.r6.s64 = 48;
	// stvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r5,64
	ctx.r5.s64 = 64;
	// lvx128 v60,r0,r11
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v59,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v62,r9,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v61,r9,r7
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32 + ctx.r7.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v60,r9,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32 + ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v59,r9,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32 + ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E414"))) PPC_WEAK_FUNC(sub_8315E414);
PPC_FUNC_IMPL(__imp__sub_8315E414) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E418"))) PPC_WEAK_FUNC(sub_8315E418);
PPC_FUNC_IMPL(__imp__sub_8315E418) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// lfs f0,-9292(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + -9292);
	ctx.f0.f64 = double(temp.f32);
	// stfs f0,-32688(r10)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r10.u32 + -32688, temp.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E42C"))) PPC_WEAK_FUNC(sub_8315E42C);
PPC_FUNC_IMPL(__imp__sub_8315E42C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E430"))) PPC_WEAK_FUNC(sub_8315E430);
PPC_FUNC_IMPL(__imp__sub_8315E430) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// lfs f0,-9292(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + -9292);
	ctx.f0.f64 = double(temp.f32);
	// stfs f0,-32684(r10)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r10.u32 + -32684, temp.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E444"))) PPC_WEAK_FUNC(sub_8315E444);
PPC_FUNC_IMPL(__imp__sub_8315E444) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E448"))) PPC_WEAK_FUNC(sub_8315E448);
PPC_FUNC_IMPL(__imp__sub_8315E448) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// lis r9,-31944
	ctx.r9.s64 = -2093481984;
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// lis r7,-31945
	ctx.r7.s64 = -2093547520;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// lfs f0,-9292(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + -9292);
	ctx.f0.f64 = double(temp.f32);
	// addi r5,r7,32624
	ctx.r5.s64 = ctx.r7.s64 + 32624;
	// lfs f13,-32688(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + -32688);
	ctx.f13.f64 = double(temp.f32);
	// lfs f12,-32684(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + -32684);
	ctx.f12.f64 = double(temp.f32);
	// fneg f11,f0
	ctx.f11.u64 = ctx.f0.u64 ^ 0x8000000000000000;
	// lfs f0,9840(r8)
	temp.u32 = PPC_LOAD_U32(ctx.r8.u32 + 9840);
	ctx.f0.f64 = double(temp.f32);
	// fneg f10,f13
	ctx.f10.u64 = ctx.f13.u64 ^ 0x8000000000000000;
	// fneg f9,f12
	ctx.f9.u64 = ctx.f12.u64 ^ 0x8000000000000000;
	// stfs f11,-16(r1)
	temp.f32 = float(ctx.f11.f64);
	PPC_STORE_U32(ctx.r1.u32 + -16, temp.u32);
	// stfs f10,-12(r1)
	temp.f32 = float(ctx.f10.f64);
	PPC_STORE_U32(ctx.r1.u32 + -12, temp.u32);
	// stfs f9,-8(r1)
	temp.f32 = float(ctx.f9.f64);
	PPC_STORE_U32(ctx.r1.u32 + -8, temp.u32);
	// stfs f0,-4(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -4, temp.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E49C"))) PPC_WEAK_FUNC(sub_8315E49C);
PPC_FUNC_IMPL(__imp__sub_8315E49C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E4A0"))) PPC_WEAK_FUNC(sub_8315E4A0);
PPC_FUNC_IMPL(__imp__sub_8315E4A0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// lis r9,-31944
	ctx.r9.s64 = -2093481984;
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// lis r7,-31944
	ctx.r7.s64 = -2093481984;
	// addi r6,r1,-16
	ctx.r6.s64 = ctx.r1.s64 + -16;
	// lfs f0,-9292(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + -9292);
	ctx.f0.f64 = double(temp.f32);
	// addi r5,r7,-29840
	ctx.r5.s64 = ctx.r7.s64 + -29840;
	// lfs f13,-32688(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + -32688);
	ctx.f13.f64 = double(temp.f32);
	// lfs f12,-32684(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + -32684);
	ctx.f12.f64 = double(temp.f32);
	// lfs f11,9840(r8)
	temp.u32 = PPC_LOAD_U32(ctx.r8.u32 + 9840);
	ctx.f11.f64 = double(temp.f32);
	// stfs f0,-16(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -16, temp.u32);
	// stfs f13,-12(r1)
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r1.u32 + -12, temp.u32);
	// stfs f12,-8(r1)
	temp.f32 = float(ctx.f12.f64);
	PPC_STORE_U32(ctx.r1.u32 + -8, temp.u32);
	// stfs f11,-4(r1)
	temp.f32 = float(ctx.f11.f64);
	PPC_STORE_U32(ctx.r1.u32 + -4, temp.u32);
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E4E8"))) PPC_WEAK_FUNC(sub_8315E4E8);
PPC_FUNC_IMPL(__imp__sub_8315E4E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-31957
	ctx.r10.s64 = -2094333952;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// addi r7,r1,-16
	ctx.r7.s64 = ctx.r1.s64 + -16;
	// lfs f0,-9276(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + -9276);
	ctx.f0.f64 = double(temp.f32);
	// addi r6,r8,32688
	ctx.r6.s64 = ctx.r8.s64 + 32688;
	// lfs f13,-9280(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + -9280);
	ctx.f13.f64 = double(temp.f32);
	// fneg f12,f0
	ctx.f12.u64 = ctx.f0.u64 ^ 0x8000000000000000;
	// lfs f0,9840(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 9840);
	ctx.f0.f64 = double(temp.f32);
	// fneg f11,f13
	ctx.f11.u64 = ctx.f13.u64 ^ 0x8000000000000000;
	// stfs f11,-12(r1)
	temp.f32 = float(ctx.f11.f64);
	PPC_STORE_U32(ctx.r1.u32 + -12, temp.u32);
	// stfs f0,-4(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -4, temp.u32);
	// stfs f12,-16(r1)
	temp.f32 = float(ctx.f12.f64);
	PPC_STORE_U32(ctx.r1.u32 + -16, temp.u32);
	// stfs f12,-8(r1)
	temp.f32 = float(ctx.f12.f64);
	PPC_STORE_U32(ctx.r1.u32 + -8, temp.u32);
	// lvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E530"))) PPC_WEAK_FUNC(sub_8315E530);
PPC_FUNC_IMPL(__imp__sub_8315E530) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31957
	ctx.r11.s64 = -2094333952;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// lis r8,-31945
	ctx.r8.s64 = -2093547520;
	// addi r7,r1,-16
	ctx.r7.s64 = ctx.r1.s64 + -16;
	// addi r6,r8,32640
	ctx.r6.s64 = ctx.r8.s64 + 32640;
	// lfs f0,-9276(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + -9276);
	ctx.f0.f64 = double(temp.f32);
	// lfs f13,9884(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 9884);
	ctx.f13.f64 = double(temp.f32);
	// lfs f12,9840(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 9840);
	ctx.f12.f64 = double(temp.f32);
	// stfs f0,-16(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -16, temp.u32);
	// stfs f13,-12(r1)
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r1.u32 + -12, temp.u32);
	// stfs f0,-8(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -8, temp.u32);
	// stfs f12,-4(r1)
	temp.f32 = float(ctx.f12.f64);
	PPC_STORE_U32(ctx.r1.u32 + -4, temp.u32);
	// lvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E570"))) PPC_WEAK_FUNC(sub_8315E570);
PPC_FUNC_IMPL(__imp__sub_8315E570) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lis r10,-32242
	ctx.r10.s64 = -2113011712;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// lis r7,-31945
	ctx.r7.s64 = -2093547520;
	// addi r6,r11,-1936
	ctx.r6.s64 = ctx.r11.s64 + -1936;
	// addi r5,r10,-1712
	ctx.r5.s64 = ctx.r10.s64 + -1712;
	// addi r4,r9,15040
	ctx.r4.s64 = ctx.r9.s64 + 15040;
	// addi r3,r8,15088
	ctx.r3.s64 = ctx.r8.s64 + 15088;
	// addi r11,r7,32560
	ctx.r11.s64 = ctx.r7.s64 + 32560;
	// li r10,48
	ctx.r10.s64 = 48;
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r9,32
	ctx.r9.s64 = 32;
	// lvx128 v62,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r8,16
	ctx.r8.s64 = 16;
	// lvx128 v61,r0,r4
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v60,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v60,r0,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r11,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32 + ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v62,r11,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32 + ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v61,r11,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E5C8"))) PPC_WEAK_FUNC(sub_8315E5C8);
PPC_FUNC_IMPL(__imp__sub_8315E5C8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,32656
	ctx.r8.s64 = ctx.r10.s64 + 32656;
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

__attribute__((alias("__imp__sub_8315E5E8"))) PPC_WEAK_FUNC(sub_8315E5E8);
PPC_FUNC_IMPL(__imp__sub_8315E5E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31944
	ctx.r11.s64 = -2093481984;
	// vspltisw128 v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0x0)));
	// addi r10,r11,-32400
	ctx.r10.s64 = ctx.r11.s64 + -32400;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E5FC"))) PPC_WEAK_FUNC(sub_8315E5FC);
PPC_FUNC_IMPL(__imp__sub_8315E5FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E600"))) PPC_WEAK_FUNC(sub_8315E600);
PPC_FUNC_IMPL(__imp__sub_8315E600) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,2047
	ctx.r10.s64 = 2047;
	// lis r9,-31944
	ctx.r9.s64 = -2093481984;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-29824
	ctx.r8.s64 = ctx.r9.s64 + -29824;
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

__attribute__((alias("__imp__sub_8315E624"))) PPC_WEAK_FUNC(sub_8315E624);
PPC_FUNC_IMPL(__imp__sub_8315E624) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E628"))) PPC_WEAK_FUNC(sub_8315E628);
PPC_FUNC_IMPL(__imp__sub_8315E628) {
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
	// addi r8,r9,32496
	ctx.r8.s64 = ctx.r9.s64 + 32496;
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

__attribute__((alias("__imp__sub_8315E64C"))) PPC_WEAK_FUNC(sub_8315E64C);
PPC_FUNC_IMPL(__imp__sub_8315E64C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E650"))) PPC_WEAK_FUNC(sub_8315E650);
PPC_FUNC_IMPL(__imp__sub_8315E650) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,32544
	ctx.r10.s64 = ctx.r11.s64 + 32544;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E664"))) PPC_WEAK_FUNC(sub_8315E664);
PPC_FUNC_IMPL(__imp__sub_8315E664) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E668"))) PPC_WEAK_FUNC(sub_8315E668);
PPC_FUNC_IMPL(__imp__sub_8315E668) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,32448
	ctx.r10.s64 = ctx.r11.s64 + 32448;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E67C"))) PPC_WEAK_FUNC(sub_8315E67C);
PPC_FUNC_IMPL(__imp__sub_8315E67C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E680"))) PPC_WEAK_FUNC(sub_8315E680);
PPC_FUNC_IMPL(__imp__sub_8315E680) {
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
	// addi r8,r9,32432
	ctx.r8.s64 = ctx.r9.s64 + 32432;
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

__attribute__((alias("__imp__sub_8315E6A4"))) PPC_WEAK_FUNC(sub_8315E6A4);
PPC_FUNC_IMPL(__imp__sub_8315E6A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E6A8"))) PPC_WEAK_FUNC(sub_8315E6A8);
PPC_FUNC_IMPL(__imp__sub_8315E6A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,22
	ctx.r10.s64 = 22;
	// lis r9,-31944
	ctx.r9.s64 = -2093481984;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-32672
	ctx.r8.s64 = ctx.r9.s64 + -32672;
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

__attribute__((alias("__imp__sub_8315E6CC"))) PPC_WEAK_FUNC(sub_8315E6CC);
PPC_FUNC_IMPL(__imp__sub_8315E6CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E6D0"))) PPC_WEAK_FUNC(sub_8315E6D0);
PPC_FUNC_IMPL(__imp__sub_8315E6D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,-32416
	ctx.r8.s64 = ctx.r10.s64 + -32416;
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

__attribute__((alias("__imp__sub_8315E6F0"))) PPC_WEAK_FUNC(sub_8315E6F0);
PPC_FUNC_IMPL(__imp__sub_8315E6F0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,-32480
	ctx.r8.s64 = ctx.r10.s64 + -32480;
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

__attribute__((alias("__imp__sub_8315E710"))) PPC_WEAK_FUNC(sub_8315E710);
PPC_FUNC_IMPL(__imp__sub_8315E710) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,32464
	ctx.r8.s64 = ctx.r10.s64 + 32464;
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

__attribute__((alias("__imp__sub_8315E730"))) PPC_WEAK_FUNC(sub_8315E730);
PPC_FUNC_IMPL(__imp__sub_8315E730) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,32480
	ctx.r8.s64 = ctx.r10.s64 + 32480;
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

__attribute__((alias("__imp__sub_8315E750"))) PPC_WEAK_FUNC(sub_8315E750);
PPC_FUNC_IMPL(__imp__sub_8315E750) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,23888
	ctx.r9.s64 = ctx.r11.s64 + 23888;
	// addi r8,r10,32672
	ctx.r8.s64 = ctx.r10.s64 + 32672;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E76C"))) PPC_WEAK_FUNC(sub_8315E76C);
PPC_FUNC_IMPL(__imp__sub_8315E76C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E770"))) PPC_WEAK_FUNC(sub_8315E770);
PPC_FUNC_IMPL(__imp__sub_8315E770) {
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
	// lis r9,-32245
	ctx.r9.s64 = -2113208320;
	// lis r8,-31944
	ctx.r8.s64 = -2093481984;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32103
	ctx.r10.s64 = -2103902208;
	// addi r4,r9,18512
	ctx.r4.s64 = ctx.r9.s64 + 18512;
	// addi r3,r8,-32656
	ctx.r3.s64 = ctx.r8.s64 + -32656;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-28096
	ctx.r5.s64 = ctx.r10.s64 + -28096;
	// bl 0x82d336b8
	ctx.lr = 0x8315E7AC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-31000
	ctx.r3.s64 = ctx.r7.s64 + -31000;
	// bl 0x82ae4088
	ctx.lr = 0x8315E7B8;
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

__attribute__((alias("__imp__sub_8315E7C8"))) PPC_WEAK_FUNC(sub_8315E7C8);
PPC_FUNC_IMPL(__imp__sub_8315E7C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31944
	ctx.r11.s64 = -2093481984;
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
	// addi r5,r11,-29648
	ctx.r5.s64 = ctx.r11.s64 + -29648;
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

__attribute__((alias("__imp__sub_8315E810"))) PPC_WEAK_FUNC(sub_8315E810);
PPC_FUNC_IMPL(__imp__sub_8315E810) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31944
	ctx.r11.s64 = -2093481984;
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
	// addi r5,r11,-29712
	ctx.r5.s64 = ctx.r11.s64 + -29712;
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

__attribute__((alias("__imp__sub_8315E858"))) PPC_WEAK_FUNC(sub_8315E858);
PPC_FUNC_IMPL(__imp__sub_8315E858) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,-29632
	ctx.r8.s64 = ctx.r10.s64 + -29632;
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

__attribute__((alias("__imp__sub_8315E878"))) PPC_WEAK_FUNC(sub_8315E878);
PPC_FUNC_IMPL(__imp__sub_8315E878) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-29696
	ctx.r8.s64 = ctx.r10.s64 + -29696;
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

__attribute__((alias("__imp__sub_8315E898"))) PPC_WEAK_FUNC(sub_8315E898);
PPC_FUNC_IMPL(__imp__sub_8315E898) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,-29760
	ctx.r8.s64 = ctx.r10.s64 + -29760;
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

__attribute__((alias("__imp__sub_8315E8B8"))) PPC_WEAK_FUNC(sub_8315E8B8);
PPC_FUNC_IMPL(__imp__sub_8315E8B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,-29664
	ctx.r8.s64 = ctx.r10.s64 + -29664;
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

__attribute__((alias("__imp__sub_8315E8D8"))) PPC_WEAK_FUNC(sub_8315E8D8);
PPC_FUNC_IMPL(__imp__sub_8315E8D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,-29728
	ctx.r8.s64 = ctx.r10.s64 + -29728;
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

__attribute__((alias("__imp__sub_8315E8F8"))) PPC_WEAK_FUNC(sub_8315E8F8);
PPC_FUNC_IMPL(__imp__sub_8315E8F8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-29744
	ctx.r8.s64 = ctx.r10.s64 + -29744;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315E914"))) PPC_WEAK_FUNC(sub_8315E914);
PPC_FUNC_IMPL(__imp__sub_8315E914) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315E918"))) PPC_WEAK_FUNC(sub_8315E918);
PPC_FUNC_IMPL(__imp__sub_8315E918) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-29680
	ctx.r8.s64 = ctx.r10.s64 + -29680;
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

__attribute__((alias("__imp__sub_8315E938"))) PPC_WEAK_FUNC(sub_8315E938);
PPC_FUNC_IMPL(__imp__sub_8315E938) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-29776
	ctx.r8.s64 = ctx.r10.s64 + -29776;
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

__attribute__((alias("__imp__sub_8315E958"))) PPC_WEAK_FUNC(sub_8315E958);
PPC_FUNC_IMPL(__imp__sub_8315E958) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31944
	ctx.r11.s64 = -2093481984;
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
	// addi r5,r11,17424
	ctx.r5.s64 = ctx.r11.s64 + 17424;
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

__attribute__((alias("__imp__sub_8315E9A0"))) PPC_WEAK_FUNC(sub_8315E9A0);
PPC_FUNC_IMPL(__imp__sub_8315E9A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31944
	ctx.r11.s64 = -2093481984;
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
	// addi r5,r11,17152
	ctx.r5.s64 = ctx.r11.s64 + 17152;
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

__attribute__((alias("__imp__sub_8315E9E8"))) PPC_WEAK_FUNC(sub_8315E9E8);
PPC_FUNC_IMPL(__imp__sub_8315E9E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,17456
	ctx.r8.s64 = ctx.r10.s64 + 17456;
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

__attribute__((alias("__imp__sub_8315EA08"))) PPC_WEAK_FUNC(sub_8315EA08);
PPC_FUNC_IMPL(__imp__sub_8315EA08) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,17216
	ctx.r8.s64 = ctx.r10.s64 + 17216;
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

__attribute__((alias("__imp__sub_8315EA28"))) PPC_WEAK_FUNC(sub_8315EA28);
PPC_FUNC_IMPL(__imp__sub_8315EA28) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,16144
	ctx.r8.s64 = ctx.r10.s64 + 16144;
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

__attribute__((alias("__imp__sub_8315EA48"))) PPC_WEAK_FUNC(sub_8315EA48);
PPC_FUNC_IMPL(__imp__sub_8315EA48) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,17328
	ctx.r8.s64 = ctx.r10.s64 + 17328;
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

__attribute__((alias("__imp__sub_8315EA68"))) PPC_WEAK_FUNC(sub_8315EA68);
PPC_FUNC_IMPL(__imp__sub_8315EA68) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,16512
	ctx.r8.s64 = ctx.r10.s64 + 16512;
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

__attribute__((alias("__imp__sub_8315EA88"))) PPC_WEAK_FUNC(sub_8315EA88);
PPC_FUNC_IMPL(__imp__sub_8315EA88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,16320
	ctx.r8.s64 = ctx.r10.s64 + 16320;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315EAA4"))) PPC_WEAK_FUNC(sub_8315EAA4);
PPC_FUNC_IMPL(__imp__sub_8315EAA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315EAA8"))) PPC_WEAK_FUNC(sub_8315EAA8);
PPC_FUNC_IMPL(__imp__sub_8315EAA8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,17232
	ctx.r8.s64 = ctx.r10.s64 + 17232;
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

__attribute__((alias("__imp__sub_8315EAC8"))) PPC_WEAK_FUNC(sub_8315EAC8);
PPC_FUNC_IMPL(__imp__sub_8315EAC8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31944
	ctx.r10.s64 = -2093481984;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,12560
	ctx.r8.s64 = ctx.r10.s64 + 12560;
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

__attribute__((alias("__imp__sub_8315EAE8"))) PPC_WEAK_FUNC(sub_8315EAE8);
PPC_FUNC_IMPL(__imp__sub_8315EAE8) {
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
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-31957
	ctx.r10.s64 = -2094333952;
	// addi r4,r11,13044
	ctx.r4.s64 = ctx.r11.s64 + 13044;
	// addi r3,r10,-8108
	ctx.r3.s64 = ctx.r10.s64 + -8108;
	// bl 0x829bf058
	ctx.lr = 0x8315EB08;
	sub_829BF058(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-30984
	ctx.r3.s64 = ctx.r9.s64 + -30984;
	// bl 0x82ae4088
	ctx.lr = 0x8315EB14;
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

__attribute__((alias("__imp__sub_8315EB24"))) PPC_WEAK_FUNC(sub_8315EB24);
PPC_FUNC_IMPL(__imp__sub_8315EB24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315EB28"))) PPC_WEAK_FUNC(sub_8315EB28);
PPC_FUNC_IMPL(__imp__sub_8315EB28) {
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
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lis r10,-31957
	ctx.r10.s64 = -2094333952;
	// addi r4,r11,-19796
	ctx.r4.s64 = ctx.r11.s64 + -19796;
	// addi r3,r10,-8104
	ctx.r3.s64 = ctx.r10.s64 + -8104;
	// bl 0x829bf058
	ctx.lr = 0x8315EB48;
	sub_829BF058(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-30960
	ctx.r3.s64 = ctx.r9.s64 + -30960;
	// bl 0x82ae4088
	ctx.lr = 0x8315EB54;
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

__attribute__((alias("__imp__sub_8315EB64"))) PPC_WEAK_FUNC(sub_8315EB64);
PPC_FUNC_IMPL(__imp__sub_8315EB64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315EB68"))) PPC_WEAK_FUNC(sub_8315EB68);
PPC_FUNC_IMPL(__imp__sub_8315EB68) {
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
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-31957
	ctx.r10.s64 = -2094333952;
	// addi r4,r11,27532
	ctx.r4.s64 = ctx.r11.s64 + 27532;
	// addi r3,r10,-8100
	ctx.r3.s64 = ctx.r10.s64 + -8100;
	// bl 0x829bf058
	ctx.lr = 0x8315EB88;
	sub_829BF058(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-30936
	ctx.r3.s64 = ctx.r9.s64 + -30936;
	// bl 0x82ae4088
	ctx.lr = 0x8315EB94;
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

__attribute__((alias("__imp__sub_8315EBA4"))) PPC_WEAK_FUNC(sub_8315EBA4);
PPC_FUNC_IMPL(__imp__sub_8315EBA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315EBA8"))) PPC_WEAK_FUNC(sub_8315EBA8);
PPC_FUNC_IMPL(__imp__sub_8315EBA8) {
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
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-31957
	ctx.r10.s64 = -2094333952;
	// addi r4,r11,27524
	ctx.r4.s64 = ctx.r11.s64 + 27524;
	// addi r3,r10,-8096
	ctx.r3.s64 = ctx.r10.s64 + -8096;
	// bl 0x829bf058
	ctx.lr = 0x8315EBC8;
	sub_829BF058(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-30912
	ctx.r3.s64 = ctx.r9.s64 + -30912;
	// bl 0x82ae4088
	ctx.lr = 0x8315EBD4;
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

__attribute__((alias("__imp__sub_8315EBE4"))) PPC_WEAK_FUNC(sub_8315EBE4);
PPC_FUNC_IMPL(__imp__sub_8315EBE4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315EBE8"))) PPC_WEAK_FUNC(sub_8315EBE8);
PPC_FUNC_IMPL(__imp__sub_8315EBE8) {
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
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-31957
	ctx.r10.s64 = -2094333952;
	// addi r4,r11,11032
	ctx.r4.s64 = ctx.r11.s64 + 11032;
	// addi r3,r10,-8092
	ctx.r3.s64 = ctx.r10.s64 + -8092;
	// bl 0x829bf058
	ctx.lr = 0x8315EC08;
	sub_829BF058(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-30888
	ctx.r3.s64 = ctx.r9.s64 + -30888;
	// bl 0x82ae4088
	ctx.lr = 0x8315EC14;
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

__attribute__((alias("__imp__sub_8315EC24"))) PPC_WEAK_FUNC(sub_8315EC24);
PPC_FUNC_IMPL(__imp__sub_8315EC24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315EC28"))) PPC_WEAK_FUNC(sub_8315EC28);
PPC_FUNC_IMPL(__imp__sub_8315EC28) {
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
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r10,-31957
	ctx.r10.s64 = -2094333952;
	// addi r4,r11,19720
	ctx.r4.s64 = ctx.r11.s64 + 19720;
	// addi r3,r10,-8088
	ctx.r3.s64 = ctx.r10.s64 + -8088;
	// bl 0x829bf058
	ctx.lr = 0x8315EC48;
	sub_829BF058(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-30864
	ctx.r3.s64 = ctx.r9.s64 + -30864;
	// bl 0x82ae4088
	ctx.lr = 0x8315EC54;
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

__attribute__((alias("__imp__sub_8315EC64"))) PPC_WEAK_FUNC(sub_8315EC64);
PPC_FUNC_IMPL(__imp__sub_8315EC64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315EC68"))) PPC_WEAK_FUNC(sub_8315EC68);
PPC_FUNC_IMPL(__imp__sub_8315EC68) {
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
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r10,-31957
	ctx.r10.s64 = -2094333952;
	// addi r4,r11,19712
	ctx.r4.s64 = ctx.r11.s64 + 19712;
	// addi r3,r10,-8084
	ctx.r3.s64 = ctx.r10.s64 + -8084;
	// bl 0x829bf058
	ctx.lr = 0x8315EC88;
	sub_829BF058(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-30840
	ctx.r3.s64 = ctx.r9.s64 + -30840;
	// bl 0x82ae4088
	ctx.lr = 0x8315EC94;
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

__attribute__((alias("__imp__sub_8315ECA4"))) PPC_WEAK_FUNC(sub_8315ECA4);
PPC_FUNC_IMPL(__imp__sub_8315ECA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315ECA8"))) PPC_WEAK_FUNC(sub_8315ECA8);
PPC_FUNC_IMPL(__imp__sub_8315ECA8) {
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
	// lis r11,-31944
	ctx.r11.s64 = -2093481984;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r3,r11,13264
	ctx.r3.s64 = ctx.r11.s64 + 13264;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x82bbd0b0
	ctx.lr = 0x8315ECC8;
	sub_82BBD0B0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-30816
	ctx.r3.s64 = ctx.r10.s64 + -30816;
	// bl 0x82ae4088
	ctx.lr = 0x8315ECD4;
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

__attribute__((alias("__imp__sub_8315ECE4"))) PPC_WEAK_FUNC(sub_8315ECE4);
PPC_FUNC_IMPL(__imp__sub_8315ECE4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315ECE8"))) PPC_WEAK_FUNC(sub_8315ECE8);
PPC_FUNC_IMPL(__imp__sub_8315ECE8) {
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
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r31,-31944
	ctx.r31.s64 = -2093481984;
	// addi r4,r11,19696
	ctx.r4.s64 = ctx.r11.s64 + 19696;
	// addi r3,r31,17264
	ctx.r3.s64 = ctx.r31.s64 + 17264;
	// li r5,1
	ctx.r5.s64 = 1;
	// bl 0x82bff418
	ctx.lr = 0x8315ED10;
	sub_82BFF418(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r11,r11,29276
	ctx.r11.s64 = ctx.r11.s64 + 29276;
	// addi r3,r10,-30360
	ctx.r3.s64 = ctx.r10.s64 + -30360;
	// stw r11,17264(r31)
	PPC_STORE_U32(ctx.r31.u32 + 17264, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8315ED28;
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

__attribute__((alias("__imp__sub_8315ED3C"))) PPC_WEAK_FUNC(sub_8315ED3C);
PPC_FUNC_IMPL(__imp__sub_8315ED3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315ED40"))) PPC_WEAK_FUNC(sub_8315ED40);
PPC_FUNC_IMPL(__imp__sub_8315ED40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-30632
	ctx.r3.s64 = ctx.r11.s64 + -30632;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315ED4C"))) PPC_WEAK_FUNC(sub_8315ED4C);
PPC_FUNC_IMPL(__imp__sub_8315ED4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315ED50"))) PPC_WEAK_FUNC(sub_8315ED50);
PPC_FUNC_IMPL(__imp__sub_8315ED50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-30608
	ctx.r3.s64 = ctx.r11.s64 + -30608;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315ED5C"))) PPC_WEAK_FUNC(sub_8315ED5C);
PPC_FUNC_IMPL(__imp__sub_8315ED5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315ED60"))) PPC_WEAK_FUNC(sub_8315ED60);
PPC_FUNC_IMPL(__imp__sub_8315ED60) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-30584
	ctx.r3.s64 = ctx.r11.s64 + -30584;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315ED6C"))) PPC_WEAK_FUNC(sub_8315ED6C);
PPC_FUNC_IMPL(__imp__sub_8315ED6C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315ED70"))) PPC_WEAK_FUNC(sub_8315ED70);
PPC_FUNC_IMPL(__imp__sub_8315ED70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-30560
	ctx.r3.s64 = ctx.r11.s64 + -30560;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315ED7C"))) PPC_WEAK_FUNC(sub_8315ED7C);
PPC_FUNC_IMPL(__imp__sub_8315ED7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315ED80"))) PPC_WEAK_FUNC(sub_8315ED80);
PPC_FUNC_IMPL(__imp__sub_8315ED80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-30536
	ctx.r3.s64 = ctx.r11.s64 + -30536;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315ED8C"))) PPC_WEAK_FUNC(sub_8315ED8C);
PPC_FUNC_IMPL(__imp__sub_8315ED8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315ED90"))) PPC_WEAK_FUNC(sub_8315ED90);
PPC_FUNC_IMPL(__imp__sub_8315ED90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-30512
	ctx.r3.s64 = ctx.r11.s64 + -30512;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315ED9C"))) PPC_WEAK_FUNC(sub_8315ED9C);
PPC_FUNC_IMPL(__imp__sub_8315ED9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315EDA0"))) PPC_WEAK_FUNC(sub_8315EDA0);
PPC_FUNC_IMPL(__imp__sub_8315EDA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-30488
	ctx.r3.s64 = ctx.r11.s64 + -30488;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315EDAC"))) PPC_WEAK_FUNC(sub_8315EDAC);
PPC_FUNC_IMPL(__imp__sub_8315EDAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315EDB0"))) PPC_WEAK_FUNC(sub_8315EDB0);
PPC_FUNC_IMPL(__imp__sub_8315EDB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-30464
	ctx.r3.s64 = ctx.r11.s64 + -30464;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315EDBC"))) PPC_WEAK_FUNC(sub_8315EDBC);
PPC_FUNC_IMPL(__imp__sub_8315EDBC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8315EDC0"))) PPC_WEAK_FUNC(sub_8315EDC0);
PPC_FUNC_IMPL(__imp__sub_8315EDC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-30440
	ctx.r3.s64 = ctx.r11.s64 + -30440;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

