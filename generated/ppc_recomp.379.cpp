#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_83155DB8"))) PPC_WEAK_FUNC(sub_83155DB8);
PPC_FUNC_IMPL(__imp__sub_83155DB8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,15104
	ctx.r8.s64 = ctx.r10.s64 + 15104;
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

__attribute__((alias("__imp__sub_83155DD8"))) PPC_WEAK_FUNC(sub_83155DD8);
PPC_FUNC_IMPL(__imp__sub_83155DD8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,15120
	ctx.r8.s64 = ctx.r10.s64 + 15120;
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

__attribute__((alias("__imp__sub_83155DF8"))) PPC_WEAK_FUNC(sub_83155DF8);
PPC_FUNC_IMPL(__imp__sub_83155DF8) {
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
	// addi r3,r11,17808
	ctx.r3.s64 = ctx.r11.s64 + 17808;
	// ori r4,r4,22136
	ctx.r4.u64 = ctx.r4.u64 | 22136;
	// bl 0x82bbccc0
	ctx.lr = 0x83155E18;
	sub_82BBCCC0(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29584
	ctx.r3.s64 = ctx.r10.s64 + 29584;
	// bl 0x82ae4088
	ctx.lr = 0x83155E24;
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

__attribute__((alias("__imp__sub_83155E34"))) PPC_WEAK_FUNC(sub_83155E34);
PPC_FUNC_IMPL(__imp__sub_83155E34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155E38"))) PPC_WEAK_FUNC(sub_83155E38);
PPC_FUNC_IMPL(__imp__sub_83155E38) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34b4
	ctx.lr = 0x83155E40;
	__savegprlr_23(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r30,-31948
	ctx.r30.s64 = -2093744128;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r31,r30,20352
	ctx.r31.s64 = ctx.r30.s64 + 20352;
	// addi r4,r11,-23096
	ctx.r4.s64 = ctx.r11.s64 + -23096;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824fa008
	ctx.lr = 0x83155E5C;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r31,152
	ctx.r3.s64 = ctx.r31.s64 + 152;
	// addi r11,r11,-26564
	ctx.r11.s64 = ctx.r11.s64 + -26564;
	// stw r11,20352(r30)
	PPC_STORE_U32(ctx.r30.u32 + 20352, ctx.r11.u32);
	// bl 0x82cf60b8
	ctx.lr = 0x83155E70;
	sub_82CF60B8(ctx, base);
	// lis r7,-32256
	ctx.r7.s64 = -2113929216;
	// lis r6,-32256
	ctx.r6.s64 = -2113929216;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r10,1
	ctx.r10.s64 = 1;
	// li r9,-1
	ctx.r9.s64 = -1;
	// stw r11,192(r31)
	PPC_STORE_U32(ctx.r31.u32 + 192, ctx.r11.u32);
	// lfs f0,9840(r7)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r7.u32 + 9840);
	ctx.f0.f64 = double(temp.f32);
	// li r8,0
	ctx.r8.s64 = 0;
	// lfs f13,9884(r6)
	temp.u32 = PPC_LOAD_U32(ctx.r6.u32 + 9884);
	ctx.f13.f64 = double(temp.f32);
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// stfs f0,1380(r31)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1380, temp.u32);
	// li r5,0
	ctx.r5.s64 = 0;
	// stfs f0,1384(r31)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1384, temp.u32);
	// li r4,0
	ctx.r4.s64 = 0;
	// stfs f13,1388(r31)
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1388, temp.u32);
	// li r30,0
	ctx.r30.s64 = 0;
	// stw r5,1404(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1404, ctx.r5.u32);
	// li r29,0
	ctx.r29.s64 = 0;
	// stfs f0,1392(r31)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1392, temp.u32);
	// li r28,0
	ctx.r28.s64 = 0;
	// stfs f13,1396(r31)
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1396, temp.u32);
	// li r27,0
	ctx.r27.s64 = 0;
	// stfs f13,1400(r31)
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r31.u32 + 1400, temp.u32);
	// li r26,0
	ctx.r26.s64 = 0;
	// stw r10,196(r31)
	PPC_STORE_U32(ctx.r31.u32 + 196, ctx.r10.u32);
	// li r25,0
	ctx.r25.s64 = 0;
	// stw r9,200(r31)
	PPC_STORE_U32(ctx.r31.u32 + 200, ctx.r9.u32);
	// li r24,0
	ctx.r24.s64 = 0;
	// stb r11,204(r31)
	PPC_STORE_U8(ctx.r31.u32 + 204, ctx.r11.u8);
	// li r23,0
	ctx.r23.s64 = 0;
	// stw r8,208(r31)
	PPC_STORE_U32(ctx.r31.u32 + 208, ctx.r8.u32);
	// stw r7,212(r31)
	PPC_STORE_U32(ctx.r31.u32 + 212, ctx.r7.u32);
	// lis r5,-31977
	ctx.r5.s64 = -2095644672;
	// stb r6,1376(r31)
	PPC_STORE_U8(ctx.r31.u32 + 1376, ctx.r6.u8);
	// stw r4,1408(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1408, ctx.r4.u32);
	// addi r3,r5,29600
	ctx.r3.s64 = ctx.r5.s64 + 29600;
	// stb r30,1412(r31)
	PPC_STORE_U8(ctx.r31.u32 + 1412, ctx.r30.u8);
	// stb r29,1420(r31)
	PPC_STORE_U8(ctx.r31.u32 + 1420, ctx.r29.u8);
	// stw r28,1348(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1348, ctx.r28.u32);
	// stw r27,1352(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1352, ctx.r27.u32);
	// stw r26,1356(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1356, ctx.r26.u32);
	// stw r25,1360(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1360, ctx.r25.u32);
	// stw r24,1364(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1364, ctx.r24.u32);
	// stw r23,1368(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1368, ctx.r23.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83155F28;
	sub_82AE4088(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82ae3504
	__restgprlr_23(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83155F30"))) PPC_WEAK_FUNC(sub_83155F30);
PPC_FUNC_IMPL(__imp__sub_83155F30) {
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
	// addi r3,r11,15232
	ctx.r3.s64 = ctx.r11.s64 + 15232;
	// ori r4,r4,22136
	ctx.r4.u64 = ctx.r4.u64 | 22136;
	// bl 0x82bbccc0
	ctx.lr = 0x83155F50;
	sub_82BBCCC0(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29592
	ctx.r3.s64 = ctx.r10.s64 + 29592;
	// bl 0x82ae4088
	ctx.lr = 0x83155F5C;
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

__attribute__((alias("__imp__sub_83155F6C"))) PPC_WEAK_FUNC(sub_83155F6C);
PPC_FUNC_IMPL(__imp__sub_83155F6C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83155F70"))) PPC_WEAK_FUNC(sub_83155F70);
PPC_FUNC_IMPL(__imp__sub_83155F70) {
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
	// addi r5,r11,22160
	ctx.r5.s64 = ctx.r11.s64 + 22160;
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

__attribute__((alias("__imp__sub_83155FB8"))) PPC_WEAK_FUNC(sub_83155FB8);
PPC_FUNC_IMPL(__imp__sub_83155FB8) {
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
	// addi r5,r11,22032
	ctx.r5.s64 = ctx.r11.s64 + 22032;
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

__attribute__((alias("__imp__sub_83156000"))) PPC_WEAK_FUNC(sub_83156000);
PPC_FUNC_IMPL(__imp__sub_83156000) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,22176
	ctx.r8.s64 = ctx.r10.s64 + 22176;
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

__attribute__((alias("__imp__sub_83156020"))) PPC_WEAK_FUNC(sub_83156020);
PPC_FUNC_IMPL(__imp__sub_83156020) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,22064
	ctx.r8.s64 = ctx.r10.s64 + 22064;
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

__attribute__((alias("__imp__sub_83156040"))) PPC_WEAK_FUNC(sub_83156040);
PPC_FUNC_IMPL(__imp__sub_83156040) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,21952
	ctx.r8.s64 = ctx.r10.s64 + 21952;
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

__attribute__((alias("__imp__sub_83156060"))) PPC_WEAK_FUNC(sub_83156060);
PPC_FUNC_IMPL(__imp__sub_83156060) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,22096
	ctx.r8.s64 = ctx.r10.s64 + 22096;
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

__attribute__((alias("__imp__sub_83156080"))) PPC_WEAK_FUNC(sub_83156080);
PPC_FUNC_IMPL(__imp__sub_83156080) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,22000
	ctx.r8.s64 = ctx.r10.s64 + 22000;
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

__attribute__((alias("__imp__sub_831560A0"))) PPC_WEAK_FUNC(sub_831560A0);
PPC_FUNC_IMPL(__imp__sub_831560A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,21968
	ctx.r8.s64 = ctx.r10.s64 + 21968;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831560BC"))) PPC_WEAK_FUNC(sub_831560BC);
PPC_FUNC_IMPL(__imp__sub_831560BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831560C0"))) PPC_WEAK_FUNC(sub_831560C0);
PPC_FUNC_IMPL(__imp__sub_831560C0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,22080
	ctx.r8.s64 = ctx.r10.s64 + 22080;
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

__attribute__((alias("__imp__sub_831560E0"))) PPC_WEAK_FUNC(sub_831560E0);
PPC_FUNC_IMPL(__imp__sub_831560E0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,21856
	ctx.r8.s64 = ctx.r10.s64 + 21856;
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

__attribute__((alias("__imp__sub_83156100"))) PPC_WEAK_FUNC(sub_83156100);
PPC_FUNC_IMPL(__imp__sub_83156100) {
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
	// addi r8,r9,22192
	ctx.r8.s64 = ctx.r9.s64 + 22192;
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

__attribute__((alias("__imp__sub_83156124"))) PPC_WEAK_FUNC(sub_83156124);
PPC_FUNC_IMPL(__imp__sub_83156124) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156128"))) PPC_WEAK_FUNC(sub_83156128);
PPC_FUNC_IMPL(__imp__sub_83156128) {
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
	// addi r8,r9,21936
	ctx.r8.s64 = ctx.r9.s64 + 21936;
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

__attribute__((alias("__imp__sub_8315614C"))) PPC_WEAK_FUNC(sub_8315614C);
PPC_FUNC_IMPL(__imp__sub_8315614C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156150"))) PPC_WEAK_FUNC(sub_83156150);
PPC_FUNC_IMPL(__imp__sub_83156150) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,21984
	ctx.r10.s64 = ctx.r11.s64 + 21984;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83156164"))) PPC_WEAK_FUNC(sub_83156164);
PPC_FUNC_IMPL(__imp__sub_83156164) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156168"))) PPC_WEAK_FUNC(sub_83156168);
PPC_FUNC_IMPL(__imp__sub_83156168) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31948
	ctx.r11.s64 = -2093744128;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,21888
	ctx.r10.s64 = ctx.r11.s64 + 21888;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315617C"))) PPC_WEAK_FUNC(sub_8315617C);
PPC_FUNC_IMPL(__imp__sub_8315617C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156180"))) PPC_WEAK_FUNC(sub_83156180);
PPC_FUNC_IMPL(__imp__sub_83156180) {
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
	// addi r8,r9,21872
	ctx.r8.s64 = ctx.r9.s64 + 21872;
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

__attribute__((alias("__imp__sub_831561A4"))) PPC_WEAK_FUNC(sub_831561A4);
PPC_FUNC_IMPL(__imp__sub_831561A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831561A8"))) PPC_WEAK_FUNC(sub_831561A8);
PPC_FUNC_IMPL(__imp__sub_831561A8) {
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
	// addi r8,r9,22016
	ctx.r8.s64 = ctx.r9.s64 + 22016;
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

__attribute__((alias("__imp__sub_831561CC"))) PPC_WEAK_FUNC(sub_831561CC);
PPC_FUNC_IMPL(__imp__sub_831561CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831561D0"))) PPC_WEAK_FUNC(sub_831561D0);
PPC_FUNC_IMPL(__imp__sub_831561D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,22112
	ctx.r8.s64 = ctx.r10.s64 + 22112;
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

__attribute__((alias("__imp__sub_831561F0"))) PPC_WEAK_FUNC(sub_831561F0);
PPC_FUNC_IMPL(__imp__sub_831561F0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,22048
	ctx.r8.s64 = ctx.r10.s64 + 22048;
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

__attribute__((alias("__imp__sub_83156210"))) PPC_WEAK_FUNC(sub_83156210);
PPC_FUNC_IMPL(__imp__sub_83156210) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,21904
	ctx.r8.s64 = ctx.r10.s64 + 21904;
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

__attribute__((alias("__imp__sub_83156230"))) PPC_WEAK_FUNC(sub_83156230);
PPC_FUNC_IMPL(__imp__sub_83156230) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31948
	ctx.r10.s64 = -2093744128;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,21920
	ctx.r8.s64 = ctx.r10.s64 + 21920;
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

__attribute__((alias("__imp__sub_83156250"))) PPC_WEAK_FUNC(sub_83156250);
PPC_FUNC_IMPL(__imp__sub_83156250) {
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
	// addi r3,r11,22128
	ctx.r3.s64 = ctx.r11.s64 + 22128;
	// bl 0x82cf60b8
	ctx.lr = 0x83156268;
	sub_82CF60B8(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29696
	ctx.r3.s64 = ctx.r10.s64 + 29696;
	// bl 0x82ae4088
	ctx.lr = 0x83156274;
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

__attribute__((alias("__imp__sub_83156284"))) PPC_WEAK_FUNC(sub_83156284);
PPC_FUNC_IMPL(__imp__sub_83156284) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156288"))) PPC_WEAK_FUNC(sub_83156288);
PPC_FUNC_IMPL(__imp__sub_83156288) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31946
	ctx.r11.s64 = -2093613056;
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
	// addi r5,r11,17264
	ctx.r5.s64 = ctx.r11.s64 + 17264;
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

__attribute__((alias("__imp__sub_831562D0"))) PPC_WEAK_FUNC(sub_831562D0);
PPC_FUNC_IMPL(__imp__sub_831562D0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31947
	ctx.r11.s64 = -2093678592;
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
	// addi r5,r11,-22464
	ctx.r5.s64 = ctx.r11.s64 + -22464;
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

__attribute__((alias("__imp__sub_83156318"))) PPC_WEAK_FUNC(sub_83156318);
PPC_FUNC_IMPL(__imp__sub_83156318) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,20448
	ctx.r8.s64 = ctx.r10.s64 + 20448;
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

__attribute__((alias("__imp__sub_83156338"))) PPC_WEAK_FUNC(sub_83156338);
PPC_FUNC_IMPL(__imp__sub_83156338) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-22432
	ctx.r8.s64 = ctx.r10.s64 + -22432;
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

__attribute__((alias("__imp__sub_83156358"))) PPC_WEAK_FUNC(sub_83156358);
PPC_FUNC_IMPL(__imp__sub_83156358) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,-25472
	ctx.r8.s64 = ctx.r10.s64 + -25472;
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

__attribute__((alias("__imp__sub_83156378"))) PPC_WEAK_FUNC(sub_83156378);
PPC_FUNC_IMPL(__imp__sub_83156378) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,-21872
	ctx.r8.s64 = ctx.r10.s64 + -21872;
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

__attribute__((alias("__imp__sub_83156398"))) PPC_WEAK_FUNC(sub_83156398);
PPC_FUNC_IMPL(__imp__sub_83156398) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,-23232
	ctx.r8.s64 = ctx.r10.s64 + -23232;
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

__attribute__((alias("__imp__sub_831563B8"))) PPC_WEAK_FUNC(sub_831563B8);
PPC_FUNC_IMPL(__imp__sub_831563B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-25456
	ctx.r8.s64 = ctx.r10.s64 + -25456;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831563D4"))) PPC_WEAK_FUNC(sub_831563D4);
PPC_FUNC_IMPL(__imp__sub_831563D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831563D8"))) PPC_WEAK_FUNC(sub_831563D8);
PPC_FUNC_IMPL(__imp__sub_831563D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-22048
	ctx.r8.s64 = ctx.r10.s64 + -22048;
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

__attribute__((alias("__imp__sub_831563F8"))) PPC_WEAK_FUNC(sub_831563F8);
PPC_FUNC_IMPL(__imp__sub_831563F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-25568
	ctx.r8.s64 = ctx.r10.s64 + -25568;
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

__attribute__((alias("__imp__sub_83156418"))) PPC_WEAK_FUNC(sub_83156418);
PPC_FUNC_IMPL(__imp__sub_83156418) {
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
	// addi r8,r9,-4288
	ctx.r8.s64 = ctx.r9.s64 + -4288;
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

__attribute__((alias("__imp__sub_8315643C"))) PPC_WEAK_FUNC(sub_8315643C);
PPC_FUNC_IMPL(__imp__sub_8315643C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156440"))) PPC_WEAK_FUNC(sub_83156440);
PPC_FUNC_IMPL(__imp__sub_83156440) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,1023
	ctx.r10.s64 = 1023;
	// lis r9,-31947
	ctx.r9.s64 = -2093678592;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-25488
	ctx.r8.s64 = ctx.r9.s64 + -25488;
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

__attribute__((alias("__imp__sub_83156464"))) PPC_WEAK_FUNC(sub_83156464);
PPC_FUNC_IMPL(__imp__sub_83156464) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156468"))) PPC_WEAK_FUNC(sub_83156468);
PPC_FUNC_IMPL(__imp__sub_83156468) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31947
	ctx.r11.s64 = -2093678592;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,-25440
	ctx.r10.s64 = ctx.r11.s64 + -25440;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315647C"))) PPC_WEAK_FUNC(sub_8315647C);
PPC_FUNC_IMPL(__imp__sub_8315647C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156480"))) PPC_WEAK_FUNC(sub_83156480);
PPC_FUNC_IMPL(__imp__sub_83156480) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31947
	ctx.r11.s64 = -2093678592;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,-25536
	ctx.r10.s64 = ctx.r11.s64 + -25536;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83156494"))) PPC_WEAK_FUNC(sub_83156494);
PPC_FUNC_IMPL(__imp__sub_83156494) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156498"))) PPC_WEAK_FUNC(sub_83156498);
PPC_FUNC_IMPL(__imp__sub_83156498) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,21
	ctx.r10.s64 = 21;
	// lis r9,-31947
	ctx.r9.s64 = -2093678592;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-25552
	ctx.r8.s64 = ctx.r9.s64 + -25552;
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

__attribute__((alias("__imp__sub_831564BC"))) PPC_WEAK_FUNC(sub_831564BC);
PPC_FUNC_IMPL(__imp__sub_831564BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831564C0"))) PPC_WEAK_FUNC(sub_831564C0);
PPC_FUNC_IMPL(__imp__sub_831564C0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,22
	ctx.r10.s64 = 22;
	// lis r9,-31947
	ctx.r9.s64 = -2093678592;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-22880
	ctx.r8.s64 = ctx.r9.s64 + -22880;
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

__attribute__((alias("__imp__sub_831564E4"))) PPC_WEAK_FUNC(sub_831564E4);
PPC_FUNC_IMPL(__imp__sub_831564E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831564E8"))) PPC_WEAK_FUNC(sub_831564E8);
PPC_FUNC_IMPL(__imp__sub_831564E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,-21856
	ctx.r8.s64 = ctx.r10.s64 + -21856;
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

__attribute__((alias("__imp__sub_83156508"))) PPC_WEAK_FUNC(sub_83156508);
PPC_FUNC_IMPL(__imp__sub_83156508) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,-22448
	ctx.r8.s64 = ctx.r10.s64 + -22448;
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

__attribute__((alias("__imp__sub_83156528"))) PPC_WEAK_FUNC(sub_83156528);
PPC_FUNC_IMPL(__imp__sub_83156528) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,-25520
	ctx.r8.s64 = ctx.r10.s64 + -25520;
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

__attribute__((alias("__imp__sub_83156548"))) PPC_WEAK_FUNC(sub_83156548);
PPC_FUNC_IMPL(__imp__sub_83156548) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,-25504
	ctx.r8.s64 = ctx.r10.s64 + -25504;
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

__attribute__((alias("__imp__sub_83156568"))) PPC_WEAK_FUNC(sub_83156568);
PPC_FUNC_IMPL(__imp__sub_83156568) {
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
	// lis r30,-31947
	ctx.r30.s64 = -2093678592;
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// addi r31,r30,-25832
	ctx.r31.s64 = ctx.r30.s64 + -25832;
	// addi r4,r11,30032
	ctx.r4.s64 = ctx.r11.s64 + 30032;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824fa008
	ctx.lr = 0x83156594;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r31,152
	ctx.r3.s64 = ctx.r31.s64 + 152;
	// addi r11,r11,-9768
	ctx.r11.s64 = ctx.r11.s64 + -9768;
	// stw r11,-25832(r30)
	PPC_STORE_U32(ctx.r30.u32 + -25832, ctx.r11.u32);
	// bl 0x82914f90
	ctx.lr = 0x831565A8;
	sub_82914F90(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r10,0
	ctx.r10.s64 = 0;
	// stb r11,180(r31)
	PPC_STORE_U8(ctx.r31.u32 + 180, ctx.r11.u8);
	// li r5,0
	ctx.r5.s64 = 0;
	// stb r10,181(r31)
	PPC_STORE_U8(ctx.r31.u32 + 181, ctx.r10.u8);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r31,184
	ctx.r3.s64 = ctx.r31.s64 + 184;
	// bl 0x82bbd0b0
	ctx.lr = 0x831565C8;
	sub_82BBD0B0(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r3,r31,196
	ctx.r3.s64 = ctx.r31.s64 + 196;
	// stw r11,192(r31)
	PPC_STORE_U32(ctx.r31.u32 + 192, ctx.r11.u32);
	// bl 0x82c61e88
	ctx.lr = 0x831565D8;
	sub_82C61E88(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// stb r11,260(r31)
	PPC_STORE_U8(ctx.r31.u32 + 260, ctx.r11.u8);
	// addi r3,r10,29984
	ctx.r3.s64 = ctx.r10.s64 + 29984;
	// bl 0x82ae4088
	ctx.lr = 0x831565EC;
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

__attribute__((alias("__imp__sub_83156604"))) PPC_WEAK_FUNC(sub_83156604);
PPC_FUNC_IMPL(__imp__sub_83156604) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156608"))) PPC_WEAK_FUNC(sub_83156608);
PPC_FUNC_IMPL(__imp__sub_83156608) {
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
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// addi r4,r11,11612
	ctx.r4.s64 = ctx.r11.s64 + 11612;
	// addi r3,r31,-24084
	ctx.r3.s64 = ctx.r31.s64 + -24084;
	// bl 0x824fa008
	ctx.lr = 0x8315662C;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r11,r11,-10492
	ctx.r11.s64 = ctx.r11.s64 + -10492;
	// addi r3,r10,30072
	ctx.r3.s64 = ctx.r10.s64 + 30072;
	// stw r11,-24084(r31)
	PPC_STORE_U32(ctx.r31.u32 + -24084, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83156644;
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

__attribute__((alias("__imp__sub_83156658"))) PPC_WEAK_FUNC(sub_83156658);
PPC_FUNC_IMPL(__imp__sub_83156658) {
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
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// addi r4,r11,11632
	ctx.r4.s64 = ctx.r11.s64 + 11632;
	// addi r3,r31,-24244
	ctx.r3.s64 = ctx.r31.s64 + -24244;
	// bl 0x824fa008
	ctx.lr = 0x8315667C;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r11,r11,-10592
	ctx.r11.s64 = ctx.r11.s64 + -10592;
	// addi r3,r10,30104
	ctx.r3.s64 = ctx.r10.s64 + 30104;
	// stw r11,-24244(r31)
	PPC_STORE_U32(ctx.r31.u32 + -24244, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83156694;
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

__attribute__((alias("__imp__sub_831566A8"))) PPC_WEAK_FUNC(sub_831566A8);
PPC_FUNC_IMPL(__imp__sub_831566A8) {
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
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// addi r4,r11,11652
	ctx.r4.s64 = ctx.r11.s64 + 11652;
	// addi r3,r31,-23216
	ctx.r3.s64 = ctx.r31.s64 + -23216;
	// bl 0x824fa008
	ctx.lr = 0x831566CC;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r11,r11,-10544
	ctx.r11.s64 = ctx.r11.s64 + -10544;
	// addi r3,r10,30136
	ctx.r3.s64 = ctx.r10.s64 + 30136;
	// stw r11,-23216(r31)
	PPC_STORE_U32(ctx.r31.u32 + -23216, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831566E4;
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

__attribute__((alias("__imp__sub_831566F8"))) PPC_WEAK_FUNC(sub_831566F8);
PPC_FUNC_IMPL(__imp__sub_831566F8) {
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
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r4,r11,11672
	ctx.r4.s64 = ctx.r11.s64 + 11672;
	// addi r3,r10,-25112
	ctx.r3.s64 = ctx.r10.s64 + -25112;
	// bl 0x827a0c88
	ctx.lr = 0x83156718;
	sub_827A0C88(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,31832
	ctx.r3.s64 = ctx.r9.s64 + 31832;
	// bl 0x82ae4088
	ctx.lr = 0x83156724;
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

__attribute__((alias("__imp__sub_83156734"))) PPC_WEAK_FUNC(sub_83156734);
PPC_FUNC_IMPL(__imp__sub_83156734) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156738"))) PPC_WEAK_FUNC(sub_83156738);
PPC_FUNC_IMPL(__imp__sub_83156738) {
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
	// lis r31,-31946
	ctx.r31.s64 = -2093613056;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,2664
	ctx.r30.s64 = ctx.r31.s64 + 2664;
	// addi r4,r11,11688
	ctx.r4.s64 = ctx.r11.s64 + 11688;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83156764;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,1
	ctx.r11.s64 = 1;
	// addi r10,r10,-9664
	ctx.r10.s64 = ctx.r10.s64 + -9664;
	// stb r11,165(r30)
	PPC_STORE_U8(ctx.r30.u32 + 165, ctx.r11.u8);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r10,2664(r31)
	PPC_STORE_U32(ctx.r31.u32 + 2664, ctx.r10.u32);
	// addi r3,r9,30168
	ctx.r3.s64 = ctx.r9.s64 + 30168;
	// bl 0x82ae4088
	ctx.lr = 0x83156784;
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

__attribute__((alias("__imp__sub_8315679C"))) PPC_WEAK_FUNC(sub_8315679C);
PPC_FUNC_IMPL(__imp__sub_8315679C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831567A0"))) PPC_WEAK_FUNC(sub_831567A0);
PPC_FUNC_IMPL(__imp__sub_831567A0) {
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
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,-24412
	ctx.r30.s64 = ctx.r31.s64 + -24412;
	// addi r4,r11,11700
	ctx.r4.s64 = ctx.r11.s64 + 11700;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x831567CC;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-10396
	ctx.r10.s64 = ctx.r10.s64 + -10396;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// stw r10,-24412(r31)
	PPC_STORE_U32(ctx.r31.u32 + -24412, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r9,156(r30)
	PPC_STORE_U32(ctx.r30.u32 + 156, ctx.r9.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r11,160(r30)
	PPC_STORE_U32(ctx.r30.u32 + 160, ctx.r11.u32);
	// stw r10,164(r30)
	PPC_STORE_U32(ctx.r30.u32 + 164, ctx.r10.u32);
	// addi r3,r9,30200
	ctx.r3.s64 = ctx.r9.s64 + 30200;
	// bl 0x82ae4088
	ctx.lr = 0x83156800;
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

__attribute__((alias("__imp__sub_83156818"))) PPC_WEAK_FUNC(sub_83156818);
PPC_FUNC_IMPL(__imp__sub_83156818) {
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
	// lis r30,-31946
	ctx.r30.s64 = -2093613056;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r31,r30,944
	ctx.r31.s64 = ctx.r30.s64 + 944;
	// addi r4,r11,11716
	ctx.r4.s64 = ctx.r11.s64 + 11716;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824fa008
	ctx.lr = 0x83156844;
	sub_824FA008(ctx, base);
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-10204
	ctx.r10.s64 = ctx.r10.s64 + -10204;
	// stw r11,152(r31)
	PPC_STORE_U32(ctx.r31.u32 + 152, ctx.r11.u32);
	// addi r3,r31,272
	ctx.r3.s64 = ctx.r31.s64 + 272;
	// lfs f0,9884(r9)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// stw r10,944(r30)
	PPC_STORE_U32(ctx.r30.u32 + 944, ctx.r10.u32);
	// stfs f0,196(r31)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r31.u32 + 196, temp.u32);
	// bl 0x825f1068
	ctx.lr = 0x8315686C;
	sub_825F1068(ctx, base);
	// lis r8,-31977
	ctx.r8.s64 = -2095644672;
	// addi r3,r8,30232
	ctx.r3.s64 = ctx.r8.s64 + 30232;
	// bl 0x82ae4088
	ctx.lr = 0x83156878;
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

__attribute__((alias("__imp__sub_83156890"))) PPC_WEAK_FUNC(sub_83156890);
PPC_FUNC_IMPL(__imp__sub_83156890) {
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
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r4,r11,11732
	ctx.r4.s64 = ctx.r11.s64 + 11732;
	// addi r3,r10,-22644
	ctx.r3.s64 = ctx.r10.s64 + -22644;
	// bl 0x82777510
	ctx.lr = 0x831568B0;
	sub_82777510(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,29712
	ctx.r3.s64 = ctx.r9.s64 + 29712;
	// bl 0x82ae4088
	ctx.lr = 0x831568BC;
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

__attribute__((alias("__imp__sub_831568CC"))) PPC_WEAK_FUNC(sub_831568CC);
PPC_FUNC_IMPL(__imp__sub_831568CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831568D0"))) PPC_WEAK_FUNC(sub_831568D0);
PPC_FUNC_IMPL(__imp__sub_831568D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// lis r11,-31946
	ctx.r11.s64 = -2093613056;
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// addi r31,r11,16876
	ctx.r31.s64 = ctx.r11.s64 + 16876;
	// addi r4,r10,-17256
	ctx.r4.s64 = ctx.r10.s64 + -17256;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824fa008
	ctx.lr = 0x831568F8;
	sub_824FA008(ctx, base);
	// lbz r8,80(r1)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r1.u32 + 80);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r10,r10,10648
	ctx.r10.s64 = ctx.r10.s64 + 10648;
	// stw r11,152(r31)
	PPC_STORE_U32(ctx.r31.u32 + 152, ctx.r11.u32);
	// stw r9,156(r31)
	PPC_STORE_U32(ctx.r31.u32 + 156, ctx.r9.u32);
	// li r3,16
	ctx.r3.s64 = 16;
	// stw r10,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
	// stb r8,160(r31)
	PPC_STORE_U8(ctx.r31.u32 + 160, ctx.r8.u8);
	// stw r11,168(r31)
	PPC_STORE_U32(ctx.r31.u32 + 168, ctx.r11.u32);
	// bl 0x82ae1a78
	ctx.lr = 0x83156928;
	sub_82AE1A78(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// li r10,0
	ctx.r10.s64 = 0;
	// beq cr6,0x831569ac
	if (ctx.cr6.eq) goto loc_831569AC;
	// stw r3,164(r31)
	PPC_STORE_U32(ctx.r31.u32 + 164, ctx.r3.u32);
	// lis r7,-32256
	ctx.r7.s64 = -2113929216;
	// stw r3,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r3.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// lwz r11,164(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 164);
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r11,4(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4, ctx.r11.u32);
	// addi r5,r1,84
	ctx.r5.s64 = ctx.r1.s64 + 84;
	// lfs f0,9840(r7)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r7.u32 + 9840);
	ctx.f0.f64 = double(temp.f32);
	// lwz r11,164(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 164);
	// stfs f0,200(r31)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r31.u32 + 200, temp.u32);
	// stw r10,176(r31)
	PPC_STORE_U32(ctx.r31.u32 + 176, ctx.r10.u32);
	// stw r9,180(r31)
	PPC_STORE_U32(ctx.r31.u32 + 180, ctx.r9.u32);
	// li r4,16
	ctx.r4.s64 = 16;
	// stw r8,184(r31)
	PPC_STORE_U32(ctx.r31.u32 + 184, ctx.r8.u32);
	// addi r3,r31,176
	ctx.r3.s64 = ctx.r31.s64 + 176;
	// stw r11,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// bl 0x822b8180
	ctx.lr = 0x8315697C;
	sub_822B8180(ctx, base);
	// li r11,7
	ctx.r11.s64 = 7;
	// li r10,8
	ctx.r10.s64 = 8;
	// stw r11,192(r31)
	PPC_STORE_U32(ctx.r31.u32 + 192, ctx.r11.u32);
	// lis r6,-31977
	ctx.r6.s64 = -2095644672;
	// stw r10,196(r31)
	PPC_STORE_U32(ctx.r31.u32 + 196, ctx.r10.u32);
	// addi r3,r6,32104
	ctx.r3.s64 = ctx.r6.s64 + 32104;
	// bl 0x82ae4088
	ctx.lr = 0x83156998;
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
loc_831569AC:
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// stw r10,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r10.u32);
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// addi r9,r11,6032
	ctx.r9.s64 = ctx.r11.s64 + 6032;
	// stw r9,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r9.u32);
	// bl 0x82253dc8
	ctx.lr = 0x831569C4;
	sub_82253DC8(ctx, base);
}

__attribute__((alias("__imp__sub_831569C4"))) PPC_WEAK_FUNC(sub_831569C4);
PPC_FUNC_IMPL(__imp__sub_831569C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831569C8"))) PPC_WEAK_FUNC(sub_831569C8);
PPC_FUNC_IMPL(__imp__sub_831569C8) {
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
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r31,-31946
	ctx.r31.s64 = -2093613056;
	// addi r4,r11,11748
	ctx.r4.s64 = ctx.r11.s64 + 11748;
	// addi r3,r31,1992
	ctx.r3.s64 = ctx.r31.s64 + 1992;
	// bl 0x824fa008
	ctx.lr = 0x831569EC;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r11,r11,-9712
	ctx.r11.s64 = ctx.r11.s64 + -9712;
	// addi r3,r10,30312
	ctx.r3.s64 = ctx.r10.s64 + 30312;
	// stw r11,1992(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1992, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83156A04;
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

__attribute__((alias("__imp__sub_83156A18"))) PPC_WEAK_FUNC(sub_83156A18);
PPC_FUNC_IMPL(__imp__sub_83156A18) {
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
	// lis r31,-31946
	ctx.r31.s64 = -2093613056;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,19936
	ctx.r30.s64 = ctx.r31.s64 + 19936;
	// addi r4,r11,11764
	ctx.r4.s64 = ctx.r11.s64 + 11764;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83156A44;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r6,-32255
	ctx.r6.s64 = -2113863680;
	// addi r11,r11,-9840
	ctx.r11.s64 = ctx.r11.s64 + -9840;
	// addi r4,r6,-20096
	ctx.r4.s64 = ctx.r6.s64 + -20096;
	// stw r11,19936(r31)
	PPC_STORE_U32(ctx.r31.u32 + 19936, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r5,-32255
	ctx.r5.s64 = -2113863680;
	// li r6,448
	ctx.r6.s64 = 448;
	// stw r11,156(r30)
	PPC_STORE_U32(ctx.r30.u32 + 156, ctx.r11.u32);
	// stw r11,168(r30)
	PPC_STORE_U32(ctx.r30.u32 + 168, ctx.r11.u32);
	// addi r3,r5,-20112
	ctx.r3.s64 = ctx.r5.s64 + -20112;
	// stb r11,192(r30)
	PPC_STORE_U8(ctx.r30.u32 + 192, ctx.r11.u8);
	// li r31,464
	ctx.r31.s64 = 464;
	// stw r11,204(r30)
	PPC_STORE_U32(ctx.r30.u32 + 204, ctx.r11.u32);
	// lis r5,-32247
	ctx.r5.s64 = -2113339392;
	// stw r11,216(r30)
	PPC_STORE_U32(ctx.r30.u32 + 216, ctx.r11.u32);
	// lvx128 v63,r0,r4
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,228(r30)
	PPC_STORE_U32(ctx.r30.u32 + 228, ctx.r11.u32);
	// stvx128 v63,r30,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r30.u32 + ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r11,248(r30)
	PPC_STORE_U32(ctx.r30.u32 + 248, ctx.r11.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r11,272(r30)
	PPC_STORE_U32(ctx.r30.u32 + 272, ctx.r11.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,280(r30)
	PPC_STORE_U32(ctx.r30.u32 + 280, ctx.r11.u32);
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r11,292(r30)
	PPC_STORE_U32(ctx.r30.u32 + 292, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// li r7,0
	ctx.r7.s64 = 0;
	// lvx128 v62,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stb r11,396(r30)
	PPC_STORE_U8(ctx.r30.u32 + 396, ctx.r11.u8);
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r5,r5,-13576
	ctx.r5.s64 = ctx.r5.s64 + -13576;
	// stw r10,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r10.u32);
	// li r6,0
	ctx.r6.s64 = 0;
	// stw r10,164(r30)
	PPC_STORE_U32(ctx.r30.u32 + 164, ctx.r10.u32);
	// stw r5,416(r30)
	PPC_STORE_U32(ctx.r30.u32 + 416, ctx.r5.u32);
	// stvx128 v62,r30,r31
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r30.u32 + ctx.r31.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r10,176(r30)
	PPC_STORE_U32(ctx.r30.u32 + 176, ctx.r10.u32);
	// lis r5,-31977
	ctx.r5.s64 = -2095644672;
	// stw r9,160(r30)
	PPC_STORE_U32(ctx.r30.u32 + 160, ctx.r9.u32);
	// stw r10,200(r30)
	PPC_STORE_U32(ctx.r30.u32 + 200, ctx.r10.u32);
	// addi r3,r5,30344
	ctx.r3.s64 = ctx.r5.s64 + 30344;
	// stw r9,172(r30)
	PPC_STORE_U32(ctx.r30.u32 + 172, ctx.r9.u32);
	// stw r10,212(r30)
	PPC_STORE_U32(ctx.r30.u32 + 212, ctx.r10.u32);
	// stw r9,196(r30)
	PPC_STORE_U32(ctx.r30.u32 + 196, ctx.r9.u32);
	// stw r10,224(r30)
	PPC_STORE_U32(ctx.r30.u32 + 224, ctx.r10.u32);
	// stw r9,208(r30)
	PPC_STORE_U32(ctx.r30.u32 + 208, ctx.r9.u32);
	// stw r10,236(r30)
	PPC_STORE_U32(ctx.r30.u32 + 236, ctx.r10.u32);
	// stw r9,220(r30)
	PPC_STORE_U32(ctx.r30.u32 + 220, ctx.r9.u32);
	// stw r10,256(r30)
	PPC_STORE_U32(ctx.r30.u32 + 256, ctx.r10.u32);
	// stw r9,232(r30)
	PPC_STORE_U32(ctx.r30.u32 + 232, ctx.r9.u32);
	// stw r8,240(r30)
	PPC_STORE_U32(ctx.r30.u32 + 240, ctx.r8.u32);
	// stw r7,244(r30)
	PPC_STORE_U32(ctx.r30.u32 + 244, ctx.r7.u32);
	// stw r10,276(r30)
	PPC_STORE_U32(ctx.r30.u32 + 276, ctx.r10.u32);
	// stw r9,252(r30)
	PPC_STORE_U32(ctx.r30.u32 + 252, ctx.r9.u32);
	// stw r8,260(r30)
	PPC_STORE_U32(ctx.r30.u32 + 260, ctx.r8.u32);
	// stw r7,264(r30)
	PPC_STORE_U32(ctx.r30.u32 + 264, ctx.r7.u32);
	// stw r6,268(r30)
	PPC_STORE_U32(ctx.r30.u32 + 268, ctx.r6.u32);
	// stw r10,284(r30)
	PPC_STORE_U32(ctx.r30.u32 + 284, ctx.r10.u32);
	// stw r9,288(r30)
	PPC_STORE_U32(ctx.r30.u32 + 288, ctx.r9.u32);
	// stw r10,312(r30)
	PPC_STORE_U32(ctx.r30.u32 + 312, ctx.r10.u32);
	// stw r9,316(r30)
	PPC_STORE_U32(ctx.r30.u32 + 316, ctx.r9.u32);
	// stw r10,400(r30)
	PPC_STORE_U32(ctx.r30.u32 + 400, ctx.r10.u32);
	// stw r9,404(r30)
	PPC_STORE_U32(ctx.r30.u32 + 404, ctx.r9.u32);
	// stw r11,420(r30)
	PPC_STORE_U32(ctx.r30.u32 + 420, ctx.r11.u32);
	// stw r10,424(r30)
	PPC_STORE_U32(ctx.r30.u32 + 424, ctx.r10.u32);
	// stw r9,428(r30)
	PPC_STORE_U32(ctx.r30.u32 + 428, ctx.r9.u32);
	// stw r11,432(r30)
	PPC_STORE_U32(ctx.r30.u32 + 432, ctx.r11.u32);
	// stb r10,496(r30)
	PPC_STORE_U8(ctx.r30.u32 + 496, ctx.r10.u8);
	// stb r9,497(r30)
	PPC_STORE_U8(ctx.r30.u32 + 497, ctx.r9.u8);
	// stb r11,498(r30)
	PPC_STORE_U8(ctx.r30.u32 + 498, ctx.r11.u8);
	// stb r10,499(r30)
	PPC_STORE_U8(ctx.r30.u32 + 499, ctx.r10.u8);
	// stw r9,320(r30)
	PPC_STORE_U32(ctx.r30.u32 + 320, ctx.r9.u32);
	// stw r11,296(r30)
	PPC_STORE_U32(ctx.r30.u32 + 296, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83156B70;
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

__attribute__((alias("__imp__sub_83156B88"))) PPC_WEAK_FUNC(sub_83156B88);
PPC_FUNC_IMPL(__imp__sub_83156B88) {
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
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// addi r4,r11,11788
	ctx.r4.s64 = ctx.r11.s64 + 11788;
	// addi r3,r31,-22032
	ctx.r3.s64 = ctx.r31.s64 + -22032;
	// bl 0x824fa008
	ctx.lr = 0x83156BAC;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r11,r11,-10444
	ctx.r11.s64 = ctx.r11.s64 + -10444;
	// addi r3,r10,30384
	ctx.r3.s64 = ctx.r10.s64 + 30384;
	// stw r11,-22032(r31)
	PPC_STORE_U32(ctx.r31.u32 + -22032, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83156BC4;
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

__attribute__((alias("__imp__sub_83156BD8"))) PPC_WEAK_FUNC(sub_83156BD8);
PPC_FUNC_IMPL(__imp__sub_83156BD8) {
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
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,-21536
	ctx.r30.s64 = ctx.r31.s64 + -21536;
	// addi r4,r11,11804
	ctx.r4.s64 = ctx.r11.s64 + 11804;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83156C04;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,1
	ctx.r10.s64 = 65536;
	// addi r11,r11,-9292
	ctx.r11.s64 = ctx.r11.s64 + -9292;
	// ori r9,r10,19300
	ctx.r9.u64 = ctx.r10.u64 | 19300;
	// stw r11,-21536(r31)
	PPC_STORE_U32(ctx.r31.u32 + -21536, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,1
	ctx.r8.s64 = 65536;
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// ori r7,r8,19296
	ctx.r7.u64 = ctx.r8.u64 | 19296;
	// stwx r11,r30,r9
	PPC_STORE_U32(ctx.r30.u32 + ctx.r9.u32, ctx.r11.u32);
	// addi r10,r10,-9376
	ctx.r10.s64 = ctx.r10.s64 + -9376;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r10,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r10.u32);
	// addis r10,r30,1
	ctx.r10.s64 = ctx.r30.s64 + 65536;
	// stbx r9,r30,r7
	PPC_STORE_U8(ctx.r30.u32 + ctx.r7.u32, ctx.r9.u8);
	// addi r3,r10,19304
	ctx.r3.s64 = ctx.r10.s64 + 19304;
	// lbz r11,156(r30)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r30.u32 + 156);
	// clrlwi r11,r11,25
	ctx.r11.u64 = ctx.r11.u32 & 0x7F;
	// ori r11,r11,64
	ctx.r11.u64 = ctx.r11.u64 | 64;
	// stb r11,156(r30)
	PPC_STORE_U8(ctx.r30.u32 + 156, ctx.r11.u8);
	// bl 0x82cf60b8
	ctx.lr = 0x83156C58;
	sub_82CF60B8(ctx, base);
	// lis r6,1
	ctx.r6.s64 = 65536;
	// lis r5,1
	ctx.r5.s64 = 65536;
	// ori r4,r6,19364
	ctx.r4.u64 = ctx.r6.u64 | 19364;
	// ori r3,r5,19372
	ctx.r3.u64 = ctx.r5.u64 | 19372;
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,1
	ctx.r8.s64 = 65536;
	// lis r9,1
	ctx.r9.s64 = 65536;
	// lis r7,1
	ctx.r7.s64 = 65536;
	// stwx r11,r30,r4
	PPC_STORE_U32(ctx.r30.u32 + ctx.r4.u32, ctx.r11.u32);
	// ori r5,r8,19424
	ctx.r5.u64 = ctx.r8.u64 | 19424;
	// li r10,0
	ctx.r10.s64 = 0;
	// ori r6,r9,19404
	ctx.r6.u64 = ctx.r9.u64 | 19404;
	// ori r4,r7,19444
	ctx.r4.u64 = ctx.r7.u64 | 19444;
	// stwx r10,r30,r3
	PPC_STORE_U32(ctx.r30.u32 + ctx.r3.u32, ctx.r10.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// lis r3,1
	ctx.r3.s64 = 65536;
	// stwx r11,r30,r5
	PPC_STORE_U32(ctx.r30.u32 + ctx.r5.u32, ctx.r11.u32);
	// lis r8,1
	ctx.r8.s64 = 65536;
	// lis r7,1
	ctx.r7.s64 = 65536;
	// stwx r9,r30,r6
	PPC_STORE_U32(ctx.r30.u32 + ctx.r6.u32, ctx.r9.u32);
	// lis r31,1
	ctx.r31.s64 = 65536;
	// stwx r10,r30,r4
	PPC_STORE_U32(ctx.r30.u32 + ctx.r4.u32, ctx.r10.u32);
	// ori r5,r3,19448
	ctx.r5.u64 = ctx.r3.u64 | 19448;
	// ori r4,r8,19456
	ctx.r4.u64 = ctx.r8.u64 | 19456;
	// ori r3,r7,19460
	ctx.r3.u64 = ctx.r7.u64 | 19460;
	// ori r6,r31,19368
	ctx.r6.u64 = ctx.r31.u64 | 19368;
	// lis r8,-31977
	ctx.r8.s64 = -2095644672;
	// stwx r9,r30,r5
	PPC_STORE_U32(ctx.r30.u32 + ctx.r5.u32, ctx.r9.u32);
	// stwx r11,r30,r4
	PPC_STORE_U32(ctx.r30.u32 + ctx.r4.u32, ctx.r11.u32);
	// stbx r10,r30,r3
	PPC_STORE_U8(ctx.r30.u32 + ctx.r3.u32, ctx.r10.u8);
	// addi r3,r8,30416
	ctx.r3.s64 = ctx.r8.s64 + 30416;
	// stwx r9,r30,r6
	PPC_STORE_U32(ctx.r30.u32 + ctx.r6.u32, ctx.r9.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83156CDC;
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

__attribute__((alias("__imp__sub_83156CF4"))) PPC_WEAK_FUNC(sub_83156CF4);
PPC_FUNC_IMPL(__imp__sub_83156CF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156CF8"))) PPC_WEAK_FUNC(sub_83156CF8);
PPC_FUNC_IMPL(__imp__sub_83156CF8) {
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
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r4,r11,30020
	ctx.r4.s64 = ctx.r11.s64 + 30020;
	// addi r3,r10,17424
	ctx.r3.s64 = ctx.r10.s64 + 17424;
	// bl 0x827991a8
	ctx.lr = 0x83156D18;
	sub_827991A8(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,31208
	ctx.r3.s64 = ctx.r9.s64 + 31208;
	// bl 0x82ae4088
	ctx.lr = 0x83156D24;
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

__attribute__((alias("__imp__sub_83156D34"))) PPC_WEAK_FUNC(sub_83156D34);
PPC_FUNC_IMPL(__imp__sub_83156D34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156D38"))) PPC_WEAK_FUNC(sub_83156D38);
PPC_FUNC_IMPL(__imp__sub_83156D38) {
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
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r4,r11,11820
	ctx.r4.s64 = ctx.r11.s64 + 11820;
	// addi r3,r10,-1696
	ctx.r3.s64 = ctx.r10.s64 + -1696;
	// bl 0x82a0a1e0
	ctx.lr = 0x83156D58;
	sub_82A0A1E0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,31224
	ctx.r3.s64 = ctx.r9.s64 + 31224;
	// bl 0x82ae4088
	ctx.lr = 0x83156D64;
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

__attribute__((alias("__imp__sub_83156D74"))) PPC_WEAK_FUNC(sub_83156D74);
PPC_FUNC_IMPL(__imp__sub_83156D74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156D78"))) PPC_WEAK_FUNC(sub_83156D78);
PPC_FUNC_IMPL(__imp__sub_83156D78) {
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
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,-4688
	ctx.r4.s64 = ctx.r11.s64 + -4688;
	// addi r3,r10,-1184
	ctx.r3.s64 = ctx.r10.s64 + -1184;
	// bl 0x8278e240
	ctx.lr = 0x83156D98;
	sub_8278E240(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,31256
	ctx.r3.s64 = ctx.r9.s64 + 31256;
	// bl 0x82ae4088
	ctx.lr = 0x83156DA4;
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

__attribute__((alias("__imp__sub_83156DB4"))) PPC_WEAK_FUNC(sub_83156DB4);
PPC_FUNC_IMPL(__imp__sub_83156DB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156DB8"))) PPC_WEAK_FUNC(sub_83156DB8);
PPC_FUNC_IMPL(__imp__sub_83156DB8) {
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
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,-25424
	ctx.r30.s64 = ctx.r31.s64 + -25424;
	// addi r4,r11,11840
	ctx.r4.s64 = ctx.r11.s64 + 11840;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83156DE4;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-10348
	ctx.r10.s64 = ctx.r10.s64 + -10348;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r10,-25424(r31)
	PPC_STORE_U32(ctx.r31.u32 + -25424, ctx.r10.u32);
	// addi r3,r9,30536
	ctx.r3.s64 = ctx.r9.s64 + 30536;
	// bl 0x82ae4088
	ctx.lr = 0x83156E04;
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

__attribute__((alias("__imp__sub_83156E1C"))) PPC_WEAK_FUNC(sub_83156E1C);
PPC_FUNC_IMPL(__imp__sub_83156E1C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156E20"))) PPC_WEAK_FUNC(sub_83156E20);
PPC_FUNC_IMPL(__imp__sub_83156E20) {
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
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// addi r4,r11,11852
	ctx.r4.s64 = ctx.r11.s64 + 11852;
	// addi r3,r31,-25268
	ctx.r3.s64 = ctx.r31.s64 + -25268;
	// bl 0x824fa008
	ctx.lr = 0x83156E44;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r11,r11,-10300
	ctx.r11.s64 = ctx.r11.s64 + -10300;
	// addi r3,r10,30568
	ctx.r3.s64 = ctx.r10.s64 + 30568;
	// stw r11,-25268(r31)
	PPC_STORE_U32(ctx.r31.u32 + -25268, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83156E5C;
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

__attribute__((alias("__imp__sub_83156E70"))) PPC_WEAK_FUNC(sub_83156E70);
PPC_FUNC_IMPL(__imp__sub_83156E70) {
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
	// lis r31,-31946
	ctx.r31.s64 = -2093613056;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,9184
	ctx.r30.s64 = ctx.r31.s64 + 9184;
	// addi r4,r11,11876
	ctx.r4.s64 = ctx.r11.s64 + 11876;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83156E9C;
	sub_824FA008(ctx, base);
	// lis r7,-32241
	ctx.r7.s64 = -2112946176;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r11,r11,-6912
	ctx.r11.s64 = ctx.r11.s64 + -6912;
	// addi r10,r10,-6920
	ctx.r10.s64 = ctx.r10.s64 + -6920;
	// stb r8,157(r30)
	PPC_STORE_U8(ctx.r30.u32 + 157, ctx.r8.u8);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r11,9184(r31)
	PPC_STORE_U32(ctx.r31.u32 + 9184, ctx.r11.u32);
	// addi r6,r7,14592
	ctx.r6.s64 = ctx.r7.s64 + 14592;
	// stw r10,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r10.u32);
	// li r5,192
	ctx.r5.s64 = 192;
	// stb r9,156(r30)
	PPC_STORE_U8(ctx.r30.u32 + 156, ctx.r9.u8);
	// stw r8,172(r30)
	PPC_STORE_U32(ctx.r30.u32 + 172, ctx.r8.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r8,1356(r30)
	PPC_STORE_U32(ctx.r30.u32 + 1356, ctx.r8.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,160(r30)
	PPC_STORE_U32(ctx.r30.u32 + 160, ctx.r11.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r10,164(r30)
	PPC_STORE_U32(ctx.r30.u32 + 164, ctx.r10.u32);
	// stvx128 v63,r30,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r30.u32 + ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stw r9,168(r30)
	PPC_STORE_U32(ctx.r30.u32 + 168, ctx.r9.u32);
	// lis r4,-31977
	ctx.r4.s64 = -2095644672;
	// stb r11,176(r30)
	PPC_STORE_U8(ctx.r30.u32 + 176, ctx.r11.u8);
	// stw r10,1332(r30)
	PPC_STORE_U32(ctx.r30.u32 + 1332, ctx.r10.u32);
	// addi r3,r4,31312
	ctx.r3.s64 = ctx.r4.s64 + 31312;
	// stw r9,1336(r30)
	PPC_STORE_U32(ctx.r30.u32 + 1336, ctx.r9.u32);
	// stw r11,1360(r30)
	PPC_STORE_U32(ctx.r30.u32 + 1360, ctx.r11.u32);
	// stw r10,1364(r30)
	PPC_STORE_U32(ctx.r30.u32 + 1364, ctx.r10.u32);
	// stw r9,1368(r30)
	PPC_STORE_U32(ctx.r30.u32 + 1368, ctx.r9.u32);
	// stb r8,1372(r30)
	PPC_STORE_U8(ctx.r30.u32 + 1372, ctx.r8.u8);
	// bl 0x82ae4088
	ctx.lr = 0x83156F24;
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

__attribute__((alias("__imp__sub_83156F3C"))) PPC_WEAK_FUNC(sub_83156F3C);
PPC_FUNC_IMPL(__imp__sub_83156F3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156F40"))) PPC_WEAK_FUNC(sub_83156F40);
PPC_FUNC_IMPL(__imp__sub_83156F40) {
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
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,-22416
	ctx.r30.s64 = ctx.r31.s64 + -22416;
	// addi r4,r11,11896
	ctx.r4.s64 = ctx.r11.s64 + 11896;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83156F6C;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-10152
	ctx.r10.s64 = ctx.r10.s64 + -10152;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r10,-22416(r31)
	PPC_STORE_U32(ctx.r31.u32 + -22416, ctx.r10.u32);
	// addi r3,r9,30600
	ctx.r3.s64 = ctx.r9.s64 + 30600;
	// bl 0x82ae4088
	ctx.lr = 0x83156F8C;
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

__attribute__((alias("__imp__sub_83156FA4"))) PPC_WEAK_FUNC(sub_83156FA4);
PPC_FUNC_IMPL(__imp__sub_83156FA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83156FA8"))) PPC_WEAK_FUNC(sub_83156FA8);
PPC_FUNC_IMPL(__imp__sub_83156FA8) {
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
	// lis r30,-31946
	ctx.r30.s64 = -2093613056;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r31,r30,6952
	ctx.r31.s64 = ctx.r30.s64 + 6952;
	// addi r4,r11,11916
	ctx.r4.s64 = ctx.r11.s64 + 11916;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824fa008
	ctx.lr = 0x83156FD4;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r31,160
	ctx.r3.s64 = ctx.r31.s64 + 160;
	// addi r11,r11,-10104
	ctx.r11.s64 = ctx.r11.s64 + -10104;
	// stw r11,6952(r30)
	PPC_STORE_U32(ctx.r30.u32 + 6952, ctx.r11.u32);
	// bl 0x82bbd060
	ctx.lr = 0x83156FE8;
	sub_82BBD060(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// stw r11,156(r31)
	PPC_STORE_U32(ctx.r31.u32 + 156, ctx.r11.u32);
	// addi r3,r10,30632
	ctx.r3.s64 = ctx.r10.s64 + 30632;
	// bl 0x82ae4088
	ctx.lr = 0x83156FFC;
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

__attribute__((alias("__imp__sub_83157014"))) PPC_WEAK_FUNC(sub_83157014);
PPC_FUNC_IMPL(__imp__sub_83157014) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157018"))) PPC_WEAK_FUNC(sub_83157018);
PPC_FUNC_IMPL(__imp__sub_83157018) {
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
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,-22864
	ctx.r30.s64 = ctx.r31.s64 + -22864;
	// addi r4,r11,11936
	ctx.r4.s64 = ctx.r11.s64 + 11936;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83157044;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-10252
	ctx.r10.s64 = ctx.r10.s64 + -10252;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,212(r30)
	PPC_STORE_U32(ctx.r30.u32 + 212, ctx.r11.u32);
	// stw r10,-22864(r31)
	PPC_STORE_U32(ctx.r31.u32 + -22864, ctx.r10.u32);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// stb r9,216(r30)
	PPC_STORE_U8(ctx.r30.u32 + 216, ctx.r9.u8);
	// addi r3,r10,30712
	ctx.r3.s64 = ctx.r10.s64 + 30712;
	// bl 0x82ae4088
	ctx.lr = 0x8315706C;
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

__attribute__((alias("__imp__sub_83157084"))) PPC_WEAK_FUNC(sub_83157084);
PPC_FUNC_IMPL(__imp__sub_83157084) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157088"))) PPC_WEAK_FUNC(sub_83157088);
PPC_FUNC_IMPL(__imp__sub_83157088) {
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
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r4,r11,11960
	ctx.r4.s64 = ctx.r11.s64 + 11960;
	// addi r3,r10,2832
	ctx.r3.s64 = ctx.r10.s64 + 2832;
	// bl 0x8278dec8
	ctx.lr = 0x831570A8;
	sub_8278DEC8(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,30744
	ctx.r3.s64 = ctx.r9.s64 + 30744;
	// bl 0x82ae4088
	ctx.lr = 0x831570B4;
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

__attribute__((alias("__imp__sub_831570C4"))) PPC_WEAK_FUNC(sub_831570C4);
PPC_FUNC_IMPL(__imp__sub_831570C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831570C8"))) PPC_WEAK_FUNC(sub_831570C8);
PPC_FUNC_IMPL(__imp__sub_831570C8) {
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
	// stfd f31,-32(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -32, ctx.f31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r30,-31946
	ctx.r30.s64 = -2093613056;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r31,r30,20464
	ctx.r31.s64 = ctx.r30.s64 + 20464;
	// addi r4,r11,-14408
	ctx.r4.s64 = ctx.r11.s64 + -14408;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824fa008
	ctx.lr = 0x831570F8;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// lis r5,-32256
	ctx.r5.s64 = -2113929216;
	// addi r10,r10,-9568
	ctx.r10.s64 = ctx.r10.s64 + -9568;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r10,20464(r30)
	PPC_STORE_U32(ctx.r30.u32 + 20464, ctx.r10.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r11,152(r31)
	PPC_STORE_U32(ctx.r31.u32 + 152, ctx.r11.u32);
	// li r7,0
	ctx.r7.s64 = 0;
	// lfs f31,9884(r5)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r5.u32 + 9884);
	ctx.f31.f64 = double(temp.f32);
	// li r6,0
	ctx.r6.s64 = 0;
	// stfs f31,180(r31)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 180, temp.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r9,156(r31)
	PPC_STORE_U32(ctx.r31.u32 + 156, ctx.r9.u32);
	// stw r11,160(r31)
	PPC_STORE_U32(ctx.r31.u32 + 160, ctx.r11.u32);
	// addi r3,r31,196
	ctx.r3.s64 = ctx.r31.s64 + 196;
	// stw r8,164(r31)
	PPC_STORE_U32(ctx.r31.u32 + 164, ctx.r8.u32);
	// stw r7,168(r31)
	PPC_STORE_U32(ctx.r31.u32 + 168, ctx.r7.u32);
	// stw r6,172(r31)
	PPC_STORE_U32(ctx.r31.u32 + 172, ctx.r6.u32);
	// stb r10,176(r31)
	PPC_STORE_U8(ctx.r31.u32 + 176, ctx.r10.u8);
	// stw r9,184(r31)
	PPC_STORE_U32(ctx.r31.u32 + 184, ctx.r9.u32);
	// stw r11,188(r31)
	PPC_STORE_U32(ctx.r31.u32 + 188, ctx.r11.u32);
	// stw r8,192(r31)
	PPC_STORE_U32(ctx.r31.u32 + 192, ctx.r8.u32);
	// bl 0x82cf60b8
	ctx.lr = 0x83157158;
	sub_82CF60B8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r10,0
	ctx.r10.s64 = 0;
	// stfs f31,236(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 236, temp.u32);
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r11,228(r31)
	PPC_STORE_U32(ctx.r31.u32 + 228, ctx.r11.u32);
	// stw r10,232(r31)
	PPC_STORE_U32(ctx.r31.u32 + 232, ctx.r10.u32);
	// lis r4,-31977
	ctx.r4.s64 = -2095644672;
	// stb r9,149(r31)
	PPC_STORE_U8(ctx.r31.u32 + 149, ctx.r9.u8);
	// addi r3,r4,30824
	ctx.r3.s64 = ctx.r4.s64 + 30824;
	// bl 0x82ae4088
	ctx.lr = 0x83157180;
	sub_82AE4088(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f31,-32(r1)
	ctx.fpscr.disableFlushMode();
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -32);
	// ld r30,-24(r1)
	ctx.r30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315719C"))) PPC_WEAK_FUNC(sub_8315719C);
PPC_FUNC_IMPL(__imp__sub_8315719C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831571A0"))) PPC_WEAK_FUNC(sub_831571A0);
PPC_FUNC_IMPL(__imp__sub_831571A0) {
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
	// lis r30,-31945
	ctx.r30.s64 = -2093547520;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r31,r30,-4648
	ctx.r31.s64 = ctx.r30.s64 + -4648;
	// addi r4,r11,11976
	ctx.r4.s64 = ctx.r11.s64 + 11976;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824fa008
	ctx.lr = 0x831571CC;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r31,172
	ctx.r3.s64 = ctx.r31.s64 + 172;
	// addi r11,r11,-9960
	ctx.r11.s64 = ctx.r11.s64 + -9960;
	// stw r11,-4648(r30)
	PPC_STORE_U32(ctx.r30.u32 + -4648, ctx.r11.u32);
	// bl 0x82cf60b8
	ctx.lr = 0x831571E0;
	sub_82CF60B8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// stw r11,356(r31)
	PPC_STORE_U32(ctx.r31.u32 + 356, ctx.r11.u32);
	// addi r3,r10,30904
	ctx.r3.s64 = ctx.r10.s64 + 30904;
	// bl 0x82ae4088
	ctx.lr = 0x831571F4;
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

__attribute__((alias("__imp__sub_8315720C"))) PPC_WEAK_FUNC(sub_8315720C);
PPC_FUNC_IMPL(__imp__sub_8315720C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157210"))) PPC_WEAK_FUNC(sub_83157210);
PPC_FUNC_IMPL(__imp__sub_83157210) {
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
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r31,-31946
	ctx.r31.s64 = -2093613056;
	// addi r4,r11,11996
	ctx.r4.s64 = ctx.r11.s64 + 11996;
	// addi r3,r31,1596
	ctx.r3.s64 = ctx.r31.s64 + 1596;
	// bl 0x824fa008
	ctx.lr = 0x83157234;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r11,r11,-9520
	ctx.r11.s64 = ctx.r11.s64 + -9520;
	// addi r3,r10,30984
	ctx.r3.s64 = ctx.r10.s64 + 30984;
	// stw r11,1596(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1596, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8315724C;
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

__attribute__((alias("__imp__sub_83157260"))) PPC_WEAK_FUNC(sub_83157260);
PPC_FUNC_IMPL(__imp__sub_83157260) {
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
	// lis r31,-31946
	ctx.r31.s64 = -2093613056;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,1440
	ctx.r30.s64 = ctx.r31.s64 + 1440;
	// addi r4,r11,12016
	ctx.r4.s64 = ctx.r11.s64 + 12016;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x8315728C;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-9472
	ctx.r10.s64 = ctx.r10.s64 + -9472;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r10,1440(r31)
	PPC_STORE_U32(ctx.r31.u32 + 1440, ctx.r10.u32);
	// addi r3,r9,31016
	ctx.r3.s64 = ctx.r9.s64 + 31016;
	// bl 0x82ae4088
	ctx.lr = 0x831572AC;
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

__attribute__((alias("__imp__sub_831572C4"))) PPC_WEAK_FUNC(sub_831572C4);
PPC_FUNC_IMPL(__imp__sub_831572C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831572C8"))) PPC_WEAK_FUNC(sub_831572C8);
PPC_FUNC_IMPL(__imp__sub_831572C8) {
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
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r4,r11,12040
	ctx.r4.s64 = ctx.r11.s64 + 12040;
	// addi r3,r10,17080
	ctx.r3.s64 = ctx.r10.s64 + 17080;
	// bl 0x82a08e38
	ctx.lr = 0x831572E8;
	sub_82A08E38(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,31352
	ctx.r3.s64 = ctx.r9.s64 + 31352;
	// bl 0x82ae4088
	ctx.lr = 0x831572F4;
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

__attribute__((alias("__imp__sub_83157304"))) PPC_WEAK_FUNC(sub_83157304);
PPC_FUNC_IMPL(__imp__sub_83157304) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157308"))) PPC_WEAK_FUNC(sub_83157308);
PPC_FUNC_IMPL(__imp__sub_83157308) {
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
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r4,r11,12064
	ctx.r4.s64 = ctx.r11.s64 + 12064;
	// addi r3,r10,-23388
	ctx.r3.s64 = ctx.r10.s64 + -23388;
	// bl 0x82ac14b0
	ctx.lr = 0x83157328;
	sub_82AC14B0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,31384
	ctx.r3.s64 = ctx.r9.s64 + 31384;
	// bl 0x82ae4088
	ctx.lr = 0x83157334;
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

__attribute__((alias("__imp__sub_83157344"))) PPC_WEAK_FUNC(sub_83157344);
PPC_FUNC_IMPL(__imp__sub_83157344) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157348"))) PPC_WEAK_FUNC(sub_83157348);
PPC_FUNC_IMPL(__imp__sub_83157348) {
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
	// lis r30,-31957
	ctx.r30.s64 = -2094333952;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r31,r30,-24132
	ctx.r31.s64 = ctx.r30.s64 + -24132;
	// addi r4,r11,12088
	ctx.r4.s64 = ctx.r11.s64 + 12088;
	// addi r3,r31,4
	ctx.r3.s64 = ctx.r31.s64 + 4;
	// bl 0x824fa008
	ctx.lr = 0x83157374;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// addi r11,r11,-9000
	ctx.r11.s64 = ctx.r11.s64 + -9000;
	// addi r10,r10,-9048
	ctx.r10.s64 = ctx.r10.s64 + -9048;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r11,-24132(r30)
	PPC_STORE_U32(ctx.r30.u32 + -24132, ctx.r11.u32);
	// stw r10,4(r31)
	PPC_STORE_U32(ctx.r31.u32 + 4, ctx.r10.u32);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// stb r9,156(r31)
	PPC_STORE_U8(ctx.r31.u32 + 156, ctx.r9.u8);
	// addi r3,r10,31416
	ctx.r3.s64 = ctx.r10.s64 + 31416;
	// bl 0x82ae4088
	ctx.lr = 0x831573A0;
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

__attribute__((alias("__imp__sub_831573B8"))) PPC_WEAK_FUNC(sub_831573B8);
PPC_FUNC_IMPL(__imp__sub_831573B8) {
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
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r31,-31946
	ctx.r31.s64 = -2093613056;
	// addi r4,r11,12112
	ctx.r4.s64 = ctx.r11.s64 + 12112;
	// addi r3,r31,6576
	ctx.r3.s64 = ctx.r31.s64 + 6576;
	// bl 0x824fa008
	ctx.lr = 0x831573DC;
	sub_824FA008(ctx, base);
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r11,r11,-9424
	ctx.r11.s64 = ctx.r11.s64 + -9424;
	// addi r3,r10,31048
	ctx.r3.s64 = ctx.r10.s64 + 31048;
	// stw r11,6576(r31)
	PPC_STORE_U32(ctx.r31.u32 + 6576, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831573F4;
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

__attribute__((alias("__imp__sub_83157408"))) PPC_WEAK_FUNC(sub_83157408);
PPC_FUNC_IMPL(__imp__sub_83157408) {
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
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r4,r11,12128
	ctx.r4.s64 = ctx.r11.s64 + 12128;
	// addi r3,r10,20704
	ctx.r3.s64 = ctx.r10.s64 + 20704;
	// bl 0x82a094a0
	ctx.lr = 0x83157428;
	sub_82A094A0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,31504
	ctx.r3.s64 = ctx.r9.s64 + 31504;
	// bl 0x82ae4088
	ctx.lr = 0x83157434;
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

__attribute__((alias("__imp__sub_83157444"))) PPC_WEAK_FUNC(sub_83157444);
PPC_FUNC_IMPL(__imp__sub_83157444) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157448"))) PPC_WEAK_FUNC(sub_83157448);
PPC_FUNC_IMPL(__imp__sub_83157448) {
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
	// lis r31,-31946
	ctx.r31.s64 = -2093613056;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,16720
	ctx.r30.s64 = ctx.r31.s64 + 16720;
	// addi r4,r11,12160
	ctx.r4.s64 = ctx.r11.s64 + 12160;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83157474;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-9240
	ctx.r10.s64 = ctx.r10.s64 + -9240;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r10,16720(r31)
	PPC_STORE_U32(ctx.r31.u32 + 16720, ctx.r10.u32);
	// addi r3,r9,31536
	ctx.r3.s64 = ctx.r9.s64 + 31536;
	// bl 0x82ae4088
	ctx.lr = 0x83157494;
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

__attribute__((alias("__imp__sub_831574AC"))) PPC_WEAK_FUNC(sub_831574AC);
PPC_FUNC_IMPL(__imp__sub_831574AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831574B0"))) PPC_WEAK_FUNC(sub_831574B0);
PPC_FUNC_IMPL(__imp__sub_831574B0) {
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
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r4,r11,12180
	ctx.r4.s64 = ctx.r11.s64 + 12180;
	// addi r3,r10,-4256
	ctx.r3.s64 = ctx.r10.s64 + -4256;
	// bl 0x82a0adc0
	ctx.lr = 0x831574D0;
	sub_82A0ADC0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,31568
	ctx.r3.s64 = ctx.r9.s64 + 31568;
	// bl 0x82ae4088
	ctx.lr = 0x831574DC;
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

__attribute__((alias("__imp__sub_831574EC"))) PPC_WEAK_FUNC(sub_831574EC);
PPC_FUNC_IMPL(__imp__sub_831574EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831574F0"))) PPC_WEAK_FUNC(sub_831574F0);
PPC_FUNC_IMPL(__imp__sub_831574F0) {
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
	// lis r31,-31946
	ctx.r31.s64 = -2093613056;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,6796
	ctx.r30.s64 = ctx.r31.s64 + 6796;
	// addi r4,r11,12200
	ctx.r4.s64 = ctx.r11.s64 + 12200;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x8315751C;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-9192
	ctx.r10.s64 = ctx.r10.s64 + -9192;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r10,6796(r31)
	PPC_STORE_U32(ctx.r31.u32 + 6796, ctx.r10.u32);
	// addi r3,r9,31080
	ctx.r3.s64 = ctx.r9.s64 + 31080;
	// bl 0x82ae4088
	ctx.lr = 0x8315753C;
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

__attribute__((alias("__imp__sub_83157554"))) PPC_WEAK_FUNC(sub_83157554);
PPC_FUNC_IMPL(__imp__sub_83157554) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157558"))) PPC_WEAK_FUNC(sub_83157558);
PPC_FUNC_IMPL(__imp__sub_83157558) {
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
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,-23048
	ctx.r30.s64 = ctx.r31.s64 + -23048;
	// addi r4,r11,12216
	ctx.r4.s64 = ctx.r11.s64 + 12216;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83157584;
	sub_824FA008(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r10,r10,-10056
	ctx.r10.s64 = ctx.r10.s64 + -10056;
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r9,156(r30)
	PPC_STORE_U32(ctx.r30.u32 + 156, ctx.r9.u32);
	// stw r10,-23048(r31)
	PPC_STORE_U32(ctx.r31.u32 + -23048, ctx.r10.u32);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// stb r11,160(r30)
	PPC_STORE_U8(ctx.r30.u32 + 160, ctx.r11.u8);
	// addi r3,r10,31112
	ctx.r3.s64 = ctx.r10.s64 + 31112;
	// bl 0x82ae4088
	ctx.lr = 0x831575B4;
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

__attribute__((alias("__imp__sub_831575CC"))) PPC_WEAK_FUNC(sub_831575CC);
PPC_FUNC_IMPL(__imp__sub_831575CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831575D0"))) PPC_WEAK_FUNC(sub_831575D0);
PPC_FUNC_IMPL(__imp__sub_831575D0) {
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
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,-22260
	ctx.r30.s64 = ctx.r31.s64 + -22260;
	// addi r4,r11,12236
	ctx.r4.s64 = ctx.r11.s64 + 12236;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x831575FC;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-10008
	ctx.r10.s64 = ctx.r10.s64 + -10008;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// stw r10,-22260(r31)
	PPC_STORE_U32(ctx.r31.u32 + -22260, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r9,156(r30)
	PPC_STORE_U32(ctx.r30.u32 + 156, ctx.r9.u32);
	// stw r10,168(r30)
	PPC_STORE_U32(ctx.r30.u32 + 168, ctx.r10.u32);
	// stw r10,180(r30)
	PPC_STORE_U32(ctx.r30.u32 + 180, ctx.r10.u32);
	// stw r10,192(r30)
	PPC_STORE_U32(ctx.r30.u32 + 192, ctx.r10.u32);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// stb r11,160(r30)
	PPC_STORE_U8(ctx.r30.u32 + 160, ctx.r11.u8);
	// stw r9,172(r30)
	PPC_STORE_U32(ctx.r30.u32 + 172, ctx.r9.u32);
	// addi r3,r10,31144
	ctx.r3.s64 = ctx.r10.s64 + 31144;
	// stw r11,176(r30)
	PPC_STORE_U32(ctx.r30.u32 + 176, ctx.r11.u32);
	// stw r9,184(r30)
	PPC_STORE_U32(ctx.r30.u32 + 184, ctx.r9.u32);
	// stw r11,188(r30)
	PPC_STORE_U32(ctx.r30.u32 + 188, ctx.r11.u32);
	// stw r9,196(r30)
	PPC_STORE_U32(ctx.r30.u32 + 196, ctx.r9.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8315764C;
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

__attribute__((alias("__imp__sub_83157664"))) PPC_WEAK_FUNC(sub_83157664);
PPC_FUNC_IMPL(__imp__sub_83157664) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157668"))) PPC_WEAK_FUNC(sub_83157668);
PPC_FUNC_IMPL(__imp__sub_83157668) {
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
	// lis r30,-31946
	ctx.r30.s64 = -2093613056;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r31,r30,10576
	ctx.r31.s64 = ctx.r30.s64 + 10576;
	// addi r4,r11,12252
	ctx.r4.s64 = ctx.r11.s64 + 12252;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x824fa008
	ctx.lr = 0x83157694;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-5352
	ctx.r10.s64 = ctx.r10.s64 + -5352;
	// stw r11,152(r31)
	PPC_STORE_U32(ctx.r31.u32 + 152, ctx.r11.u32);
	// addi r3,r31,156
	ctx.r3.s64 = ctx.r31.s64 + 156;
	// stw r10,10576(r30)
	PPC_STORE_U32(ctx.r30.u32 + 10576, ctx.r10.u32);
	// bl 0x82cf60b8
	ctx.lr = 0x831576B0;
	sub_82CF60B8(ctx, base);
	// addi r3,r31,192
	ctx.r3.s64 = ctx.r31.s64 + 192;
	// bl 0x8298aa50
	ctx.lr = 0x831576B8;
	sub_8298AA50(ctx, base);
	// addi r4,r31,192
	ctx.r4.s64 = ctx.r31.s64 + 192;
	// addi r3,r31,1200
	ctx.r3.s64 = ctx.r31.s64 + 1200;
	// bl 0x82989728
	ctx.lr = 0x831576C4;
	sub_82989728(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,6048(r31)
	PPC_STORE_U32(ctx.r31.u32 + 6048, ctx.r11.u32);
	// stb r10,6052(r31)
	PPC_STORE_U8(ctx.r31.u32 + 6052, ctx.r10.u8);
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// stb r9,6053(r31)
	PPC_STORE_U8(ctx.r31.u32 + 6053, ctx.r9.u8);
	// li r5,1
	ctx.r5.s64 = 1;
	// addi r4,r10,13145
	ctx.r4.s64 = ctx.r10.s64 + 13145;
	// addi r3,r31,6064
	ctx.r3.s64 = ctx.r31.s64 + 6064;
	// bl 0x82a15a28
	ctx.lr = 0x831576F0;
	sub_82A15A28(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,31616
	ctx.r3.s64 = ctx.r9.s64 + 31616;
	// bl 0x82ae4088
	ctx.lr = 0x831576FC;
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

__attribute__((alias("__imp__sub_83157714"))) PPC_WEAK_FUNC(sub_83157714);
PPC_FUNC_IMPL(__imp__sub_83157714) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157718"))) PPC_WEAK_FUNC(sub_83157718);
PPC_FUNC_IMPL(__imp__sub_83157718) {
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
	// lis r31,-31946
	ctx.r31.s64 = -2093613056;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,7120
	ctx.r30.s64 = ctx.r31.s64 + 7120;
	// addi r4,r11,12268
	ctx.r4.s64 = ctx.r11.s64 + 12268;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x83157744;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-9144
	ctx.r10.s64 = ctx.r10.s64 + -9144;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,2032(r30)
	PPC_STORE_U32(ctx.r30.u32 + 2032, ctx.r11.u32);
	// stw r10,7120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 7120, ctx.r10.u32);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// stw r9,2040(r30)
	PPC_STORE_U32(ctx.r30.u32 + 2040, ctx.r9.u32);
	// addi r3,r10,31176
	ctx.r3.s64 = ctx.r10.s64 + 31176;
	// bl 0x82ae4088
	ctx.lr = 0x8315776C;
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

__attribute__((alias("__imp__sub_83157784"))) PPC_WEAK_FUNC(sub_83157784);
PPC_FUNC_IMPL(__imp__sub_83157784) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157788"))) PPC_WEAK_FUNC(sub_83157788);
PPC_FUNC_IMPL(__imp__sub_83157788) {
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
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,-23916
	ctx.r30.s64 = ctx.r31.s64 + -23916;
	// addi r4,r11,12292
	ctx.r4.s64 = ctx.r11.s64 + 12292;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x831577B4;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-5244
	ctx.r10.s64 = ctx.r10.s64 + -5244;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// stw r10,-23916(r31)
	PPC_STORE_U32(ctx.r31.u32 + -23916, ctx.r10.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r9,156(r30)
	PPC_STORE_U32(ctx.r30.u32 + 156, ctx.r9.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r11,164(r30)
	PPC_STORE_U32(ctx.r30.u32 + 164, ctx.r11.u32);
	// stb r10,149(r30)
	PPC_STORE_U8(ctx.r30.u32 + 149, ctx.r10.u8);
	// addi r3,r9,31880
	ctx.r3.s64 = ctx.r9.s64 + 31880;
	// bl 0x82ae4088
	ctx.lr = 0x831577E8;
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

__attribute__((alias("__imp__sub_83157800"))) PPC_WEAK_FUNC(sub_83157800);
PPC_FUNC_IMPL(__imp__sub_83157800) {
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
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,-23560
	ctx.r30.s64 = ctx.r31.s64 + -23560;
	// addi r4,r11,12312
	ctx.r4.s64 = ctx.r11.s64 + 12312;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x8315782C;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,-5072
	ctx.r10.s64 = ctx.r10.s64 + -5072;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// stw r10,-23560(r31)
	PPC_STORE_U32(ctx.r31.u32 + -23560, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r9,156(r30)
	PPC_STORE_U32(ctx.r30.u32 + 156, ctx.r9.u32);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// stw r11,160(r30)
	PPC_STORE_U32(ctx.r30.u32 + 160, ctx.r11.u32);
	// stw r10,164(r30)
	PPC_STORE_U32(ctx.r30.u32 + 164, ctx.r10.u32);
	// addi r3,r9,31992
	ctx.r3.s64 = ctx.r9.s64 + 31992;
	// bl 0x82ae4088
	ctx.lr = 0x83157860;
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

__attribute__((alias("__imp__sub_83157878"))) PPC_WEAK_FUNC(sub_83157878);
PPC_FUNC_IMPL(__imp__sub_83157878) {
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
	// lis r31,-31947
	ctx.r31.s64 = -2093678592;
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r30,r31,-23748
	ctx.r30.s64 = ctx.r31.s64 + -23748;
	// addi r4,r11,12324
	ctx.r4.s64 = ctx.r11.s64 + 12324;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824fa008
	ctx.lr = 0x831578A4;
	sub_824FA008(ctx, base);
	// lis r10,-32247
	ctx.r10.s64 = -2113339392;
	// lis r5,-32256
	ctx.r5.s64 = -2113929216;
	// addi r10,r10,-5024
	ctx.r10.s64 = ctx.r10.s64 + -5024;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r10,-23748(r31)
	PPC_STORE_U32(ctx.r31.u32 + -23748, ctx.r10.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r11,152(r30)
	PPC_STORE_U32(ctx.r30.u32 + 152, ctx.r11.u32);
	// li r7,0
	ctx.r7.s64 = 0;
	// lfs f0,9840(r5)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r5.u32 + 9840);
	ctx.f0.f64 = double(temp.f32);
	// li r6,0
	ctx.r6.s64 = 0;
	// stfs f0,184(r30)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r30.u32 + 184, temp.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r9,156(r30)
	PPC_STORE_U32(ctx.r30.u32 + 156, ctx.r9.u32);
	// stw r11,160(r30)
	PPC_STORE_U32(ctx.r30.u32 + 160, ctx.r11.u32);
	// lis r4,-31977
	ctx.r4.s64 = -2095644672;
	// stw r8,164(r30)
	PPC_STORE_U32(ctx.r30.u32 + 164, ctx.r8.u32);
	// stw r7,168(r30)
	PPC_STORE_U32(ctx.r30.u32 + 168, ctx.r7.u32);
	// addi r3,r4,31736
	ctx.r3.s64 = ctx.r4.s64 + 31736;
	// stw r6,172(r30)
	PPC_STORE_U32(ctx.r30.u32 + 172, ctx.r6.u32);
	// stw r10,176(r30)
	PPC_STORE_U32(ctx.r30.u32 + 176, ctx.r10.u32);
	// stb r9,180(r30)
	PPC_STORE_U8(ctx.r30.u32 + 180, ctx.r9.u8);
	// bl 0x82ae4088
	ctx.lr = 0x83157900;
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

__attribute__((alias("__imp__sub_83157918"))) PPC_WEAK_FUNC(sub_83157918);
PPC_FUNC_IMPL(__imp__sub_83157918) {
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
	// li r5,1
	ctx.r5.s64 = 1;
	// addi r31,r11,-23924
	ctx.r31.s64 = ctx.r11.s64 + -23924;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r31,8
	ctx.r3.s64 = ctx.r31.s64 + 8;
	// bl 0x82bbd0b0
	ctx.lr = 0x83157940;
	sub_82BBD0B0(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// stw r11,16(r31)
	PPC_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
	// addi r3,r10,29728
	ctx.r3.s64 = ctx.r10.s64 + 29728;
	// bl 0x82ae4088
	ctx.lr = 0x83157954;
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

__attribute__((alias("__imp__sub_83157968"))) PPC_WEAK_FUNC(sub_83157968);
PPC_FUNC_IMPL(__imp__sub_83157968) {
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
	// lis r8,-31946
	ctx.r8.s64 = -2093613056;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32135
	ctx.r10.s64 = -2105999360;
	// addi r4,r9,-4796
	ctx.r4.s64 = ctx.r9.s64 + -4796;
	// addi r3,r8,1760
	ctx.r3.s64 = ctx.r8.s64 + 1760;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-5936
	ctx.r5.s64 = ctx.r10.s64 + -5936;
	// bl 0x82d336b8
	ctx.lr = 0x831579A4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,29792
	ctx.r3.s64 = ctx.r7.s64 + 29792;
	// bl 0x82ae4088
	ctx.lr = 0x831579B0;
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

__attribute__((alias("__imp__sub_831579C0"))) PPC_WEAK_FUNC(sub_831579C0);
PPC_FUNC_IMPL(__imp__sub_831579C0) {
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
	// lis r8,-31946
	ctx.r8.s64 = -2093613056;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32135
	ctx.r10.s64 = -2105999360;
	// addi r4,r9,12340
	ctx.r4.s64 = ctx.r9.s64 + 12340;
	// addi r3,r8,-1776
	ctx.r3.s64 = ctx.r8.s64 + -1776;
	// addi r6,r11,13136
	ctx.r6.s64 = ctx.r11.s64 + 13136;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-9248
	ctx.r5.s64 = ctx.r10.s64 + -9248;
	// bl 0x82d336b8
	ctx.lr = 0x831579FC;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,29808
	ctx.r3.s64 = ctx.r7.s64 + 29808;
	// bl 0x82ae4088
	ctx.lr = 0x83157A08;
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

__attribute__((alias("__imp__sub_83157A18"))) PPC_WEAK_FUNC(sub_83157A18);
PPC_FUNC_IMPL(__imp__sub_83157A18) {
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
	// lis r11,-31946
	ctx.r11.s64 = -2093613056;
	// addi r3,r11,912
	ctx.r3.s64 = ctx.r11.s64 + 912;
	// bl 0x82cf60b8
	ctx.lr = 0x83157A30;
	sub_82CF60B8(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29824
	ctx.r3.s64 = ctx.r10.s64 + 29824;
	// bl 0x82ae4088
	ctx.lr = 0x83157A3C;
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

__attribute__((alias("__imp__sub_83157A4C"))) PPC_WEAK_FUNC(sub_83157A4C);
PPC_FUNC_IMPL(__imp__sub_83157A4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157A50"))) PPC_WEAK_FUNC(sub_83157A50);
PPC_FUNC_IMPL(__imp__sub_83157A50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r9,r11,12368
	ctx.r9.s64 = ctx.r11.s64 + 12368;
	// addi r8,r10,6560
	ctx.r8.s64 = ctx.r10.s64 + 6560;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157A6C"))) PPC_WEAK_FUNC(sub_83157A6C);
PPC_FUNC_IMPL(__imp__sub_83157A6C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157A70"))) PPC_WEAK_FUNC(sub_83157A70);
PPC_FUNC_IMPL(__imp__sub_83157A70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r9,r11,12384
	ctx.r9.s64 = ctx.r11.s64 + 12384;
	// addi r8,r10,-21840
	ctx.r8.s64 = ctx.r10.s64 + -21840;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157A8C"))) PPC_WEAK_FUNC(sub_83157A8C);
PPC_FUNC_IMPL(__imp__sub_83157A8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157A90"))) PPC_WEAK_FUNC(sub_83157A90);
PPC_FUNC_IMPL(__imp__sub_83157A90) {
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
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r4,r11,12400
	ctx.r4.s64 = ctx.r11.s64 + 12400;
	// addi r3,r10,1848
	ctx.r3.s64 = ctx.r10.s64 + 1848;
	// bl 0x82c647d0
	ctx.lr = 0x83157AB0;
	sub_82C647D0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,29840
	ctx.r3.s64 = ctx.r9.s64 + 29840;
	// bl 0x82ae4088
	ctx.lr = 0x83157ABC;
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

__attribute__((alias("__imp__sub_83157ACC"))) PPC_WEAK_FUNC(sub_83157ACC);
PPC_FUNC_IMPL(__imp__sub_83157ACC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157AD0"))) PPC_WEAK_FUNC(sub_83157AD0);
PPC_FUNC_IMPL(__imp__sub_83157AD0) {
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
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r4,r11,12416
	ctx.r4.s64 = ctx.r11.s64 + 12416;
	// addi r3,r10,-2068
	ctx.r3.s64 = ctx.r10.s64 + -2068;
	// bl 0x82c647d0
	ctx.lr = 0x83157AF0;
	sub_82C647D0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,29856
	ctx.r3.s64 = ctx.r9.s64 + 29856;
	// bl 0x82ae4088
	ctx.lr = 0x83157AFC;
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

__attribute__((alias("__imp__sub_83157B0C"))) PPC_WEAK_FUNC(sub_83157B0C);
PPC_FUNC_IMPL(__imp__sub_83157B0C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157B10"))) PPC_WEAK_FUNC(sub_83157B10);
PPC_FUNC_IMPL(__imp__sub_83157B10) {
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
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r4,r11,12432
	ctx.r4.s64 = ctx.r11.s64 + 12432;
	// addi r3,r10,-1924
	ctx.r3.s64 = ctx.r10.s64 + -1924;
	// bl 0x82c647d0
	ctx.lr = 0x83157B30;
	sub_82C647D0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,29872
	ctx.r3.s64 = ctx.r9.s64 + 29872;
	// bl 0x82ae4088
	ctx.lr = 0x83157B3C;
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

__attribute__((alias("__imp__sub_83157B4C"))) PPC_WEAK_FUNC(sub_83157B4C);
PPC_FUNC_IMPL(__imp__sub_83157B4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157B50"))) PPC_WEAK_FUNC(sub_83157B50);
PPC_FUNC_IMPL(__imp__sub_83157B50) {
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
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r4,r11,-26924
	ctx.r4.s64 = ctx.r11.s64 + -26924;
	// addi r3,r10,-21680
	ctx.r3.s64 = ctx.r10.s64 + -21680;
	// bl 0x82c647d0
	ctx.lr = 0x83157B70;
	sub_82C647D0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,29888
	ctx.r3.s64 = ctx.r9.s64 + 29888;
	// bl 0x82ae4088
	ctx.lr = 0x83157B7C;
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

__attribute__((alias("__imp__sub_83157B8C"))) PPC_WEAK_FUNC(sub_83157B8C);
PPC_FUNC_IMPL(__imp__sub_83157B8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157B90"))) PPC_WEAK_FUNC(sub_83157B90);
PPC_FUNC_IMPL(__imp__sub_83157B90) {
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
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r4,r11,12448
	ctx.r4.s64 = ctx.r11.s64 + 12448;
	// addi r3,r10,6416
	ctx.r3.s64 = ctx.r10.s64 + 6416;
	// bl 0x82c647d0
	ctx.lr = 0x83157BB0;
	sub_82C647D0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,29904
	ctx.r3.s64 = ctx.r9.s64 + 29904;
	// bl 0x82ae4088
	ctx.lr = 0x83157BBC;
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

__attribute__((alias("__imp__sub_83157BCC"))) PPC_WEAK_FUNC(sub_83157BCC);
PPC_FUNC_IMPL(__imp__sub_83157BCC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157BD0"))) PPC_WEAK_FUNC(sub_83157BD0);
PPC_FUNC_IMPL(__imp__sub_83157BD0) {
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
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r4,r11,12468
	ctx.r4.s64 = ctx.r11.s64 + 12468;
	// addi r3,r10,17280
	ctx.r3.s64 = ctx.r10.s64 + 17280;
	// bl 0x82c647d0
	ctx.lr = 0x83157BF0;
	sub_82C647D0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,29920
	ctx.r3.s64 = ctx.r9.s64 + 29920;
	// bl 0x82ae4088
	ctx.lr = 0x83157BFC;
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

__attribute__((alias("__imp__sub_83157C0C"))) PPC_WEAK_FUNC(sub_83157C0C);
PPC_FUNC_IMPL(__imp__sub_83157C0C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157C10"))) PPC_WEAK_FUNC(sub_83157C10);
PPC_FUNC_IMPL(__imp__sub_83157C10) {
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
	// lis r10,-31947
	ctx.r10.s64 = -2093678592;
	// addi r4,r11,12488
	ctx.r4.s64 = ctx.r11.s64 + 12488;
	// addi r3,r10,-21824
	ctx.r3.s64 = ctx.r10.s64 + -21824;
	// bl 0x82c647d0
	ctx.lr = 0x83157C30;
	sub_82C647D0(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,29936
	ctx.r3.s64 = ctx.r9.s64 + 29936;
	// bl 0x82ae4088
	ctx.lr = 0x83157C3C;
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

__attribute__((alias("__imp__sub_83157C4C"))) PPC_WEAK_FUNC(sub_83157C4C);
PPC_FUNC_IMPL(__imp__sub_83157C4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157C50"))) PPC_WEAK_FUNC(sub_83157C50);
PPC_FUNC_IMPL(__imp__sub_83157C50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r9,r11,12512
	ctx.r9.s64 = ctx.r11.s64 + 12512;
	// addi r8,r10,10560
	ctx.r8.s64 = ctx.r10.s64 + 10560;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157C6C"))) PPC_WEAK_FUNC(sub_83157C6C);
PPC_FUNC_IMPL(__imp__sub_83157C6C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157C70"))) PPC_WEAK_FUNC(sub_83157C70);
PPC_FUNC_IMPL(__imp__sub_83157C70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,12528
	ctx.r9.s64 = ctx.r11.s64 + 12528;
	// addi r8,r10,-800
	ctx.r8.s64 = ctx.r10.s64 + -800;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157C8C"))) PPC_WEAK_FUNC(sub_83157C8C);
PPC_FUNC_IMPL(__imp__sub_83157C8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157C90"))) PPC_WEAK_FUNC(sub_83157C90);
PPC_FUNC_IMPL(__imp__sub_83157C90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r9,r11,12544
	ctx.r9.s64 = ctx.r11.s64 + 12544;
	// addi r8,r10,19920
	ctx.r8.s64 = ctx.r10.s64 + 19920;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157CAC"))) PPC_WEAK_FUNC(sub_83157CAC);
PPC_FUNC_IMPL(__imp__sub_83157CAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157CB0"))) PPC_WEAK_FUNC(sub_83157CB0);
PPC_FUNC_IMPL(__imp__sub_83157CB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31946
	ctx.r10.s64 = -2093613056;
	// addi r9,r11,12560
	ctx.r9.s64 = ctx.r11.s64 + 12560;
	// addi r8,r10,9168
	ctx.r8.s64 = ctx.r10.s64 + 9168;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157CCC"))) PPC_WEAK_FUNC(sub_83157CCC);
PPC_FUNC_IMPL(__imp__sub_83157CCC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157CD0"))) PPC_WEAK_FUNC(sub_83157CD0);
PPC_FUNC_IMPL(__imp__sub_83157CD0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,12576
	ctx.r9.s64 = ctx.r11.s64 + 12576;
	// addi r8,r10,-4272
	ctx.r8.s64 = ctx.r10.s64 + -4272;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157CEC"))) PPC_WEAK_FUNC(sub_83157CEC);
PPC_FUNC_IMPL(__imp__sub_83157CEC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157CF0"))) PPC_WEAK_FUNC(sub_83157CF0);
PPC_FUNC_IMPL(__imp__sub_83157CF0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31946
	ctx.r11.s64 = -2093613056;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// lis r9,-31946
	ctx.r9.s64 = -2093613056;
	// addi r8,r11,9168
	ctx.r8.s64 = ctx.r11.s64 + 9168;
	// addi r7,r10,-4272
	ctx.r7.s64 = ctx.r10.s64 + -4272;
	// addi r6,r9,16688
	ctx.r6.s64 = ctx.r9.s64 + 16688;
	// li r5,16
	ctx.r5.s64 = 16;
	// lvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v62,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v62,r6,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r6.u32 + ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157D20"))) PPC_WEAK_FUNC(sub_83157D20);
PPC_FUNC_IMPL(__imp__sub_83157D20) {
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
	// addi r3,r11,272
	ctx.r3.s64 = ctx.r11.s64 + 272;
	// bl 0x82d8c470
	ctx.lr = 0x83157D38;
	sub_82D8C470(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29968
	ctx.r3.s64 = ctx.r10.s64 + 29968;
	// bl 0x82ae4088
	ctx.lr = 0x83157D44;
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

__attribute__((alias("__imp__sub_83157D54"))) PPC_WEAK_FUNC(sub_83157D54);
PPC_FUNC_IMPL(__imp__sub_83157D54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157D58"))) PPC_WEAK_FUNC(sub_83157D58);
PPC_FUNC_IMPL(__imp__sub_83157D58) {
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
	// addi r3,r11,240
	ctx.r3.s64 = ctx.r11.s64 + 240;
	// bl 0x82d8c650
	ctx.lr = 0x83157D70;
	sub_82D8C650(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,29952
	ctx.r3.s64 = ctx.r10.s64 + 29952;
	// bl 0x82ae4088
	ctx.lr = 0x83157D7C;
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

__attribute__((alias("__imp__sub_83157D8C"))) PPC_WEAK_FUNC(sub_83157D8C);
PPC_FUNC_IMPL(__imp__sub_83157D8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157D90"))) PPC_WEAK_FUNC(sub_83157D90);
PPC_FUNC_IMPL(__imp__sub_83157D90) {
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
	// addi r5,r11,592
	ctx.r5.s64 = ctx.r11.s64 + 592;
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

__attribute__((alias("__imp__sub_83157DD8"))) PPC_WEAK_FUNC(sub_83157DD8);
PPC_FUNC_IMPL(__imp__sub_83157DD8) {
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
	// addi r5,r11,496
	ctx.r5.s64 = ctx.r11.s64 + 496;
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

__attribute__((alias("__imp__sub_83157E20"))) PPC_WEAK_FUNC(sub_83157E20);
PPC_FUNC_IMPL(__imp__sub_83157E20) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,608
	ctx.r8.s64 = ctx.r10.s64 + 608;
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

__attribute__((alias("__imp__sub_83157E40"))) PPC_WEAK_FUNC(sub_83157E40);
PPC_FUNC_IMPL(__imp__sub_83157E40) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,528
	ctx.r8.s64 = ctx.r10.s64 + 528;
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

__attribute__((alias("__imp__sub_83157E60"))) PPC_WEAK_FUNC(sub_83157E60);
PPC_FUNC_IMPL(__imp__sub_83157E60) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,416
	ctx.r8.s64 = ctx.r10.s64 + 416;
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

__attribute__((alias("__imp__sub_83157E80"))) PPC_WEAK_FUNC(sub_83157E80);
PPC_FUNC_IMPL(__imp__sub_83157E80) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,560
	ctx.r8.s64 = ctx.r10.s64 + 560;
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

__attribute__((alias("__imp__sub_83157EA0"))) PPC_WEAK_FUNC(sub_83157EA0);
PPC_FUNC_IMPL(__imp__sub_83157EA0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,464
	ctx.r8.s64 = ctx.r10.s64 + 464;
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

__attribute__((alias("__imp__sub_83157EC0"))) PPC_WEAK_FUNC(sub_83157EC0);
PPC_FUNC_IMPL(__imp__sub_83157EC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,432
	ctx.r8.s64 = ctx.r10.s64 + 432;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157EDC"))) PPC_WEAK_FUNC(sub_83157EDC);
PPC_FUNC_IMPL(__imp__sub_83157EDC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157EE0"))) PPC_WEAK_FUNC(sub_83157EE0);
PPC_FUNC_IMPL(__imp__sub_83157EE0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,544
	ctx.r8.s64 = ctx.r10.s64 + 544;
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

__attribute__((alias("__imp__sub_83157F00"))) PPC_WEAK_FUNC(sub_83157F00);
PPC_FUNC_IMPL(__imp__sub_83157F00) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,320
	ctx.r8.s64 = ctx.r10.s64 + 320;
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

__attribute__((alias("__imp__sub_83157F20"))) PPC_WEAK_FUNC(sub_83157F20);
PPC_FUNC_IMPL(__imp__sub_83157F20) {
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
	// addi r8,r9,640
	ctx.r8.s64 = ctx.r9.s64 + 640;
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

__attribute__((alias("__imp__sub_83157F44"))) PPC_WEAK_FUNC(sub_83157F44);
PPC_FUNC_IMPL(__imp__sub_83157F44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157F48"))) PPC_WEAK_FUNC(sub_83157F48);
PPC_FUNC_IMPL(__imp__sub_83157F48) {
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
	// addi r8,r9,400
	ctx.r8.s64 = ctx.r9.s64 + 400;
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

__attribute__((alias("__imp__sub_83157F6C"))) PPC_WEAK_FUNC(sub_83157F6C);
PPC_FUNC_IMPL(__imp__sub_83157F6C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157F70"))) PPC_WEAK_FUNC(sub_83157F70);
PPC_FUNC_IMPL(__imp__sub_83157F70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,448
	ctx.r10.s64 = ctx.r11.s64 + 448;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157F84"))) PPC_WEAK_FUNC(sub_83157F84);
PPC_FUNC_IMPL(__imp__sub_83157F84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157F88"))) PPC_WEAK_FUNC(sub_83157F88);
PPC_FUNC_IMPL(__imp__sub_83157F88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,352
	ctx.r10.s64 = ctx.r11.s64 + 352;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83157F9C"))) PPC_WEAK_FUNC(sub_83157F9C);
PPC_FUNC_IMPL(__imp__sub_83157F9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157FA0"))) PPC_WEAK_FUNC(sub_83157FA0);
PPC_FUNC_IMPL(__imp__sub_83157FA0) {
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
	// addi r8,r9,336
	ctx.r8.s64 = ctx.r9.s64 + 336;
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

__attribute__((alias("__imp__sub_83157FC4"))) PPC_WEAK_FUNC(sub_83157FC4);
PPC_FUNC_IMPL(__imp__sub_83157FC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157FC8"))) PPC_WEAK_FUNC(sub_83157FC8);
PPC_FUNC_IMPL(__imp__sub_83157FC8) {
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
	// addi r8,r9,480
	ctx.r8.s64 = ctx.r9.s64 + 480;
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

__attribute__((alias("__imp__sub_83157FEC"))) PPC_WEAK_FUNC(sub_83157FEC);
PPC_FUNC_IMPL(__imp__sub_83157FEC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83157FF0"))) PPC_WEAK_FUNC(sub_83157FF0);
PPC_FUNC_IMPL(__imp__sub_83157FF0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,576
	ctx.r8.s64 = ctx.r10.s64 + 576;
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

__attribute__((alias("__imp__sub_83158010"))) PPC_WEAK_FUNC(sub_83158010);
PPC_FUNC_IMPL(__imp__sub_83158010) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,512
	ctx.r8.s64 = ctx.r10.s64 + 512;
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

__attribute__((alias("__imp__sub_83158030"))) PPC_WEAK_FUNC(sub_83158030);
PPC_FUNC_IMPL(__imp__sub_83158030) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,368
	ctx.r8.s64 = ctx.r10.s64 + 368;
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

__attribute__((alias("__imp__sub_83158050"))) PPC_WEAK_FUNC(sub_83158050);
PPC_FUNC_IMPL(__imp__sub_83158050) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,384
	ctx.r8.s64 = ctx.r10.s64 + 384;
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

__attribute__((alias("__imp__sub_83158070"))) PPC_WEAK_FUNC(sub_83158070);
PPC_FUNC_IMPL(__imp__sub_83158070) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,32120
	ctx.r3.s64 = ctx.r11.s64 + 32120;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8315807C"))) PPC_WEAK_FUNC(sub_8315807C);
PPC_FUNC_IMPL(__imp__sub_8315807C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158080"))) PPC_WEAK_FUNC(sub_83158080);
PPC_FUNC_IMPL(__imp__sub_83158080) {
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
	// addi r5,r11,1024
	ctx.r5.s64 = ctx.r11.s64 + 1024;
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

__attribute__((alias("__imp__sub_831580C8"))) PPC_WEAK_FUNC(sub_831580C8);
PPC_FUNC_IMPL(__imp__sub_831580C8) {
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
	// addi r5,r11,880
	ctx.r5.s64 = ctx.r11.s64 + 880;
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

__attribute__((alias("__imp__sub_83158110"))) PPC_WEAK_FUNC(sub_83158110);
PPC_FUNC_IMPL(__imp__sub_83158110) {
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
	// lis r10,-32131
	ctx.r10.s64 = -2105737216;
	// addi r4,r9,19244
	ctx.r4.s64 = ctx.r9.s64 + 19244;
	// addi r3,r8,928
	ctx.r3.s64 = ctx.r8.s64 + 928;
	// addi r6,r11,13856
	ctx.r6.s64 = ctx.r11.s64 + 13856;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,18600
	ctx.r5.s64 = ctx.r10.s64 + 18600;
	// bl 0x82d336b8
	ctx.lr = 0x8315814C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,32128
	ctx.r3.s64 = ctx.r7.s64 + 32128;
	// bl 0x82ae4088
	ctx.lr = 0x83158158;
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

__attribute__((alias("__imp__sub_83158168"))) PPC_WEAK_FUNC(sub_83158168);
PPC_FUNC_IMPL(__imp__sub_83158168) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,1040
	ctx.r8.s64 = ctx.r10.s64 + 1040;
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

__attribute__((alias("__imp__sub_83158188"))) PPC_WEAK_FUNC(sub_83158188);
PPC_FUNC_IMPL(__imp__sub_83158188) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,896
	ctx.r8.s64 = ctx.r10.s64 + 896;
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

__attribute__((alias("__imp__sub_831581A8"))) PPC_WEAK_FUNC(sub_831581A8);
PPC_FUNC_IMPL(__imp__sub_831581A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,752
	ctx.r8.s64 = ctx.r10.s64 + 752;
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

__attribute__((alias("__imp__sub_831581C8"))) PPC_WEAK_FUNC(sub_831581C8);
PPC_FUNC_IMPL(__imp__sub_831581C8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,1008
	ctx.r8.s64 = ctx.r10.s64 + 1008;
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

__attribute__((alias("__imp__sub_831581E8"))) PPC_WEAK_FUNC(sub_831581E8);
PPC_FUNC_IMPL(__imp__sub_831581E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,864
	ctx.r8.s64 = ctx.r10.s64 + 864;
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

__attribute__((alias("__imp__sub_83158208"))) PPC_WEAK_FUNC(sub_83158208);
PPC_FUNC_IMPL(__imp__sub_83158208) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,768
	ctx.r8.s64 = ctx.r10.s64 + 768;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158224"))) PPC_WEAK_FUNC(sub_83158224);
PPC_FUNC_IMPL(__imp__sub_83158224) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158228"))) PPC_WEAK_FUNC(sub_83158228);
PPC_FUNC_IMPL(__imp__sub_83158228) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,912
	ctx.r8.s64 = ctx.r10.s64 + 912;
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

__attribute__((alias("__imp__sub_83158248"))) PPC_WEAK_FUNC(sub_83158248);
PPC_FUNC_IMPL(__imp__sub_83158248) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,736
	ctx.r8.s64 = ctx.r10.s64 + 736;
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

__attribute__((alias("__imp__sub_83158268"))) PPC_WEAK_FUNC(sub_83158268);
PPC_FUNC_IMPL(__imp__sub_83158268) {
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
	// addi r3,r11,1056
	ctx.r3.s64 = ctx.r11.s64 + 1056;
	// ori r4,r4,22136
	ctx.r4.u64 = ctx.r4.u64 | 22136;
	// bl 0x82bbccc0
	ctx.lr = 0x83158288;
	sub_82BBCCC0(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,32144
	ctx.r3.s64 = ctx.r10.s64 + 32144;
	// bl 0x82ae4088
	ctx.lr = 0x83158294;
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

__attribute__((alias("__imp__sub_831582A4"))) PPC_WEAK_FUNC(sub_831582A4);
PPC_FUNC_IMPL(__imp__sub_831582A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831582A8"))) PPC_WEAK_FUNC(sub_831582A8);
PPC_FUNC_IMPL(__imp__sub_831582A8) {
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
	// lis r11,-31944
	ctx.r11.s64 = -2093481984;
	// lis r10,-32131
	ctx.r10.s64 = -2105737216;
	// addi r4,r9,19268
	ctx.r4.s64 = ctx.r9.s64 + 19268;
	// addi r3,r8,784
	ctx.r3.s64 = ctx.r8.s64 + 784;
	// addi r6,r11,23008
	ctx.r6.s64 = ctx.r11.s64 + 23008;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,18312
	ctx.r5.s64 = ctx.r10.s64 + 18312;
	// bl 0x82d336b8
	ctx.lr = 0x831582E4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,32152
	ctx.r3.s64 = ctx.r7.s64 + 32152;
	// bl 0x82ae4088
	ctx.lr = 0x831582F0;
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

__attribute__((alias("__imp__sub_83158300"))) PPC_WEAK_FUNC(sub_83158300);
PPC_FUNC_IMPL(__imp__sub_83158300) {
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
	// addi r5,r11,8608
	ctx.r5.s64 = ctx.r11.s64 + 8608;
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

__attribute__((alias("__imp__sub_83158348"))) PPC_WEAK_FUNC(sub_83158348);
PPC_FUNC_IMPL(__imp__sub_83158348) {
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
	// addi r5,r11,5440
	ctx.r5.s64 = ctx.r11.s64 + 5440;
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

__attribute__((alias("__imp__sub_83158390"))) PPC_WEAK_FUNC(sub_83158390);
PPC_FUNC_IMPL(__imp__sub_83158390) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,8784
	ctx.r8.s64 = ctx.r10.s64 + 8784;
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

__attribute__((alias("__imp__sub_831583B0"))) PPC_WEAK_FUNC(sub_831583B0);
PPC_FUNC_IMPL(__imp__sub_831583B0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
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

__attribute__((alias("__imp__sub_831583D0"))) PPC_WEAK_FUNC(sub_831583D0);
PPC_FUNC_IMPL(__imp__sub_831583D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,3824
	ctx.r8.s64 = ctx.r10.s64 + 3824;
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

__attribute__((alias("__imp__sub_831583F0"))) PPC_WEAK_FUNC(sub_831583F0);
PPC_FUNC_IMPL(__imp__sub_831583F0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,8256
	ctx.r8.s64 = ctx.r10.s64 + 8256;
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

__attribute__((alias("__imp__sub_83158410"))) PPC_WEAK_FUNC(sub_83158410);
PPC_FUNC_IMPL(__imp__sub_83158410) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,4928
	ctx.r8.s64 = ctx.r10.s64 + 4928;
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

__attribute__((alias("__imp__sub_83158430"))) PPC_WEAK_FUNC(sub_83158430);
PPC_FUNC_IMPL(__imp__sub_83158430) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,3840
	ctx.r8.s64 = ctx.r10.s64 + 3840;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315844C"))) PPC_WEAK_FUNC(sub_8315844C);
PPC_FUNC_IMPL(__imp__sub_8315844C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158450"))) PPC_WEAK_FUNC(sub_83158450);
PPC_FUNC_IMPL(__imp__sub_83158450) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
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

__attribute__((alias("__imp__sub_83158470"))) PPC_WEAK_FUNC(sub_83158470);
PPC_FUNC_IMPL(__imp__sub_83158470) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,3648
	ctx.r8.s64 = ctx.r10.s64 + 3648;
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

__attribute__((alias("__imp__sub_83158490"))) PPC_WEAK_FUNC(sub_83158490);
PPC_FUNC_IMPL(__imp__sub_83158490) {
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
	// lis r5,-32126
	ctx.r5.s64 = -2105409536;
	// lis r4,-32246
	ctx.r4.s64 = -2113273856;
	// lis r3,-31945
	ctx.r3.s64 = -2093547520;
	// addi r7,r11,-22444
	ctx.r7.s64 = ctx.r11.s64 + -22444;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,-28924
	ctx.r4.s64 = ctx.r4.s64 + -28924;
	// addi r3,r3,8640
	ctx.r3.s64 = ctx.r3.s64 + 8640;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,-3776
	ctx.r5.s64 = ctx.r5.s64 + -3776;
	// bl 0x82d336b8
	ctx.lr = 0x831584D0;
	sub_82D336B8(ctx, base);
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,32168
	ctx.r3.s64 = ctx.r11.s64 + 32168;
	// bl 0x82ae4088
	ctx.lr = 0x831584DC;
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

__attribute__((alias("__imp__sub_831584EC"))) PPC_WEAK_FUNC(sub_831584EC);
PPC_FUNC_IMPL(__imp__sub_831584EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831584F0"))) PPC_WEAK_FUNC(sub_831584F0);
PPC_FUNC_IMPL(__imp__sub_831584F0) {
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
	// addi r4,r11,-28908
	ctx.r4.s64 = ctx.r11.s64 + -28908;
	// addi r3,r10,5296
	ctx.r3.s64 = ctx.r10.s64 + 5296;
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
	ctx.lr = 0x83158524;
	sub_82D336B8(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,32184
	ctx.r3.s64 = ctx.r9.s64 + 32184;
	// bl 0x82ae4088
	ctx.lr = 0x83158530;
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

__attribute__((alias("__imp__sub_83158540"))) PPC_WEAK_FUNC(sub_83158540);
PPC_FUNC_IMPL(__imp__sub_83158540) {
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
	// addi r4,r11,-28896
	ctx.r4.s64 = ctx.r11.s64 + -28896;
	// addi r3,r10,3712
	ctx.r3.s64 = ctx.r10.s64 + 3712;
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
	ctx.lr = 0x83158574;
	sub_82D336B8(ctx, base);
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,32200
	ctx.r3.s64 = ctx.r9.s64 + 32200;
	// bl 0x82ae4088
	ctx.lr = 0x83158580;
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

__attribute__((alias("__imp__sub_83158590"))) PPC_WEAK_FUNC(sub_83158590);
PPC_FUNC_IMPL(__imp__sub_83158590) {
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
	// addi r8,r9,8832
	ctx.r8.s64 = ctx.r9.s64 + 8832;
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

__attribute__((alias("__imp__sub_831585B4"))) PPC_WEAK_FUNC(sub_831585B4);
PPC_FUNC_IMPL(__imp__sub_831585B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831585B8"))) PPC_WEAK_FUNC(sub_831585B8);
PPC_FUNC_IMPL(__imp__sub_831585B8) {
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
	// addi r8,r9,3808
	ctx.r8.s64 = ctx.r9.s64 + 3808;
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

__attribute__((alias("__imp__sub_831585DC"))) PPC_WEAK_FUNC(sub_831585DC);
PPC_FUNC_IMPL(__imp__sub_831585DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831585E0"))) PPC_WEAK_FUNC(sub_831585E0);
PPC_FUNC_IMPL(__imp__sub_831585E0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,3856
	ctx.r10.s64 = ctx.r11.s64 + 3856;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831585F4"))) PPC_WEAK_FUNC(sub_831585F4);
PPC_FUNC_IMPL(__imp__sub_831585F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831585F8"))) PPC_WEAK_FUNC(sub_831585F8);
PPC_FUNC_IMPL(__imp__sub_831585F8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31945
	ctx.r11.s64 = -2093547520;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,3680
	ctx.r10.s64 = ctx.r11.s64 + 3680;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8315860C"))) PPC_WEAK_FUNC(sub_8315860C);
PPC_FUNC_IMPL(__imp__sub_8315860C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158610"))) PPC_WEAK_FUNC(sub_83158610);
PPC_FUNC_IMPL(__imp__sub_83158610) {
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
	// addi r8,r9,3664
	ctx.r8.s64 = ctx.r9.s64 + 3664;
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

__attribute__((alias("__imp__sub_83158634"))) PPC_WEAK_FUNC(sub_83158634);
PPC_FUNC_IMPL(__imp__sub_83158634) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158638"))) PPC_WEAK_FUNC(sub_83158638);
PPC_FUNC_IMPL(__imp__sub_83158638) {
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
	// addi r8,r9,5376
	ctx.r8.s64 = ctx.r9.s64 + 5376;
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

__attribute__((alias("__imp__sub_8315865C"))) PPC_WEAK_FUNC(sub_8315865C);
PPC_FUNC_IMPL(__imp__sub_8315865C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83158660"))) PPC_WEAK_FUNC(sub_83158660);
PPC_FUNC_IMPL(__imp__sub_83158660) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,8272
	ctx.r8.s64 = ctx.r10.s64 + 8272;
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

__attribute__((alias("__imp__sub_83158680"))) PPC_WEAK_FUNC(sub_83158680);
PPC_FUNC_IMPL(__imp__sub_83158680) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,8064
	ctx.r8.s64 = ctx.r10.s64 + 8064;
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

__attribute__((alias("__imp__sub_831586A0"))) PPC_WEAK_FUNC(sub_831586A0);
PPC_FUNC_IMPL(__imp__sub_831586A0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,3696
	ctx.r8.s64 = ctx.r10.s64 + 3696;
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

__attribute__((alias("__imp__sub_831586C0"))) PPC_WEAK_FUNC(sub_831586C0);
PPC_FUNC_IMPL(__imp__sub_831586C0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,3792
	ctx.r8.s64 = ctx.r10.s64 + 3792;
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

__attribute__((alias("__imp__sub_831586E0"))) PPC_WEAK_FUNC(sub_831586E0);
PPC_FUNC_IMPL(__imp__sub_831586E0) {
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
	// lis r10,-32127
	ctx.r10.s64 = -2105475072;
	// addi r4,r9,-28884
	ctx.r4.s64 = ctx.r9.s64 + -28884;
	// addi r3,r8,4944
	ctx.r3.s64 = ctx.r8.s64 + 4944;
	// addi r6,r11,13776
	ctx.r6.s64 = ctx.r11.s64 + 13776;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-27568
	ctx.r5.s64 = ctx.r10.s64 + -27568;
	// bl 0x82d336b8
	ctx.lr = 0x8315871C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,32216
	ctx.r3.s64 = ctx.r7.s64 + 32216;
	// bl 0x82ae4088
	ctx.lr = 0x83158728;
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

__attribute__((alias("__imp__sub_83158738"))) PPC_WEAK_FUNC(sub_83158738);
PPC_FUNC_IMPL(__imp__sub_83158738) {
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
	// lis r10,-32128
	ctx.r10.s64 = -2105540608;
	// addi r4,r9,-28868
	ctx.r4.s64 = ctx.r9.s64 + -28868;
	// addi r3,r8,3888
	ctx.r3.s64 = ctx.r8.s64 + 3888;
	// addi r6,r11,13856
	ctx.r6.s64 = ctx.r11.s64 + 13856;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-18720
	ctx.r5.s64 = ctx.r10.s64 + -18720;
	// bl 0x82d336b8
	ctx.lr = 0x83158774;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,32232
	ctx.r3.s64 = ctx.r7.s64 + 32232;
	// bl 0x82ae4088
	ctx.lr = 0x83158780;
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

__attribute__((alias("__imp__sub_83158790"))) PPC_WEAK_FUNC(sub_83158790);
PPC_FUNC_IMPL(__imp__sub_83158790) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31945
	ctx.r10.s64 = -2093547520;
	// addi r9,r11,-28848
	ctx.r9.s64 = ctx.r11.s64 + -28848;
	// addi r8,r10,4528
	ctx.r8.s64 = ctx.r10.s64 + 4528;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831587AC"))) PPC_WEAK_FUNC(sub_831587AC);
PPC_FUNC_IMPL(__imp__sub_831587AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831587B0"))) PPC_WEAK_FUNC(sub_831587B0);
PPC_FUNC_IMPL(__imp__sub_831587B0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31977
	ctx.r11.s64 = -2095644672;
	// addi r3,r11,32248
	ctx.r3.s64 = ctx.r11.s64 + 32248;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831587BC"))) PPC_WEAK_FUNC(sub_831587BC);
PPC_FUNC_IMPL(__imp__sub_831587BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831587C0"))) PPC_WEAK_FUNC(sub_831587C0);
PPC_FUNC_IMPL(__imp__sub_831587C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-32246
	ctx.r10.s64 = -2113273856;
	// lis r9,-32246
	ctx.r9.s64 = -2113273856;
	// lis r8,-32246
	ctx.r8.s64 = -2113273856;
	// lis r7,-31945
	ctx.r7.s64 = -2093547520;
	// addi r6,r11,-28784
	ctx.r6.s64 = ctx.r11.s64 + -28784;
	// addi r5,r10,-28800
	ctx.r5.s64 = ctx.r10.s64 + -28800;
	// addi r4,r9,-28816
	ctx.r4.s64 = ctx.r9.s64 + -28816;
	// addi r3,r8,-28832
	ctx.r3.s64 = ctx.r8.s64 + -28832;
	// addi r11,r7,8384
	ctx.r11.s64 = ctx.r7.s64 + 8384;
	// li r10,16
	ctx.r10.s64 = 16;
	// lvx128 v63,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r9,32
	ctx.r9.s64 = 32;
	// lvx128 v62,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r8,48
	ctx.r8.s64 = 48;
	// lvx128 v61,r0,r4
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v60,r0,r3
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v62,r11,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32 + ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v61,r11,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32 + ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v60,r11,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83158818"))) PPC_WEAK_FUNC(sub_83158818);
PPC_FUNC_IMPL(__imp__sub_83158818) {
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
	// lis r10,-32128
	ctx.r10.s64 = -2105540608;
	// addi r4,r9,29180
	ctx.r4.s64 = ctx.r9.s64 + 29180;
	// addi r3,r8,3968
	ctx.r3.s64 = ctx.r8.s64 + 3968;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-4136
	ctx.r5.s64 = ctx.r10.s64 + -4136;
	// bl 0x82d336b8
	ctx.lr = 0x83158854;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,32256
	ctx.r3.s64 = ctx.r7.s64 + 32256;
	// bl 0x82ae4088
	ctx.lr = 0x83158860;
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

__attribute__((alias("__imp__sub_83158870"))) PPC_WEAK_FUNC(sub_83158870);
PPC_FUNC_IMPL(__imp__sub_83158870) {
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
	// addi r4,r9,-28768
	ctx.r4.s64 = ctx.r9.s64 + -28768;
	// addi r3,r8,8112
	ctx.r3.s64 = ctx.r8.s64 + 8112;
	// addi r6,r11,13776
	ctx.r6.s64 = ctx.r11.s64 + 13776;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,4608
	ctx.r5.s64 = ctx.r10.s64 + 4608;
	// bl 0x82d336b8
	ctx.lr = 0x831588AC;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,32272
	ctx.r3.s64 = ctx.r7.s64 + 32272;
	// bl 0x82ae4088
	ctx.lr = 0x831588B8;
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

