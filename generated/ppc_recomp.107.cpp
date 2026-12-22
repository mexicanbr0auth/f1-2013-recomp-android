#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_825B53F0"))) PPC_WEAK_FUNC(sub_825B53F0);
PPC_FUNC_IMPL(__imp__sub_825B53F0) {
	PPC_FUNC_PROLOGUE();
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,8386(r3)
	PPC_STORE_U8(ctx.r3.u32 + 8386, ctx.r11.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B53FC"))) PPC_WEAK_FUNC(sub_825B53FC);
PPC_FUNC_IMPL(__imp__sub_825B53FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5400"))) PPC_WEAK_FUNC(sub_825B5400);
PPC_FUNC_IMPL(__imp__sub_825B5400) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34c8
	ctx.lr = 0x825B5408;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,4184(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4184);
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// addi r4,r11,6848
	ctx.r4.s64 = ctx.r11.s64 + 6848;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// lwz r10,0(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,0(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 0);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825B5434;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r8,0(r30)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r30.u32 + 0);
	// lis r7,-32249
	ctx.r7.s64 = -2113470464;
	// lis r6,0
	ctx.r6.s64 = 0;
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// addi r4,r7,-48
	ctx.r4.s64 = ctx.r7.s64 + -48;
	// li r7,1
	ctx.r7.s64 = 1;
	// lwz r11,4(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 4);
	// ori r6,r6,45440
	ctx.r6.u64 = ctx.r6.u64 | 45440;
	// li r5,2408
	ctx.r5.s64 = 2408;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x825B5464;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b54a0
	if (ctx.cr6.eq) goto loc_825B54A0;
	// li r8,0
	ctx.r8.s64 = 0;
	// lwz r10,11744(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11744);
	// addi r7,r31,11716
	ctx.r7.s64 = ctx.r31.s64 + 11716;
	// lwz r9,11724(r31)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11724);
	// mr r6,r29
	ctx.r6.u64 = ctx.r29.u64;
	// mr r5,r28
	ctx.r5.u64 = ctx.r28.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x82ad73d0
	ctx.lr = 0x825B548C;
	sub_82AD73D0(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// stw r3,8608(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8608, ctx.r3.u32);
	// li r3,1
	ctx.r3.s64 = 1;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82ae3518
	__restgprlr_28(ctx, base);
	return;
loc_825B54A0:
	// li r11,0
	ctx.r11.s64 = 0;
	// li r3,1
	ctx.r3.s64 = 1;
	// stw r11,8608(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8608, ctx.r11.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82ae3518
	__restgprlr_28(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B54B4"))) PPC_WEAK_FUNC(sub_825B54B4);
PPC_FUNC_IMPL(__imp__sub_825B54B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B54B8"))) PPC_WEAK_FUNC(sub_825B54B8);
PPC_FUNC_IMPL(__imp__sub_825B54B8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34a8
	ctx.lr = 0x825B54C0;
	__savegprlr_20(ctx, base);
	// stwu r1,-256(r1)
	ea = -256 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,4184(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4184);
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// addi r4,r11,24
	ctx.r4.s64 = ctx.r11.s64 + 24;
	// lwz r10,0(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,0(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 0);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825B54E4;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// lwz r8,4184(r31)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r31.u32 + 4184);
	// lwz r9,11528(r31)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11528);
	// li r7,1
	ctx.r7.s64 = 1;
	// addi r4,r10,-48
	ctx.r4.s64 = ctx.r10.s64 + -48;
	// lwz r11,8608(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8608);
	// lwz r30,8444(r31)
	ctx.r30.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8444);
	// li r6,140
	ctx.r6.s64 = 140;
	// lwz r10,8424(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8424);
	// li r5,3003
	ctx.r5.s64 = 3003;
	// lwz r29,8620(r31)
	ctx.r29.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8620);
	// lwz r28,11608(r31)
	ctx.r28.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11608);
	// lwz r27,8624(r31)
	ctx.r27.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8624);
	// lwz r26,8804(r31)
	ctx.r26.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8804);
	// lwz r25,8904(r31)
	ctx.r25.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8904);
	// lwz r24,8612(r31)
	ctx.r24.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8612);
	// lwz r23,11536(r31)
	ctx.r23.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11536);
	// lwz r22,8732(r31)
	ctx.r22.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8732);
	// lwz r21,8640(r31)
	ctx.r21.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8640);
	// lwz r20,11860(r31)
	ctx.r20.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11860);
	// stw r8,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r8.u32);
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// stw r11,88(r1)
	PPC_STORE_U32(ctx.r1.u32 + 88, ctx.r11.u32);
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// stw r30,96(r1)
	PPC_STORE_U32(ctx.r1.u32 + 96, ctx.r30.u32);
	// stw r10,100(r1)
	PPC_STORE_U32(ctx.r1.u32 + 100, ctx.r10.u32);
	// stw r29,104(r1)
	PPC_STORE_U32(ctx.r1.u32 + 104, ctx.r29.u32);
	// stw r28,108(r1)
	PPC_STORE_U32(ctx.r1.u32 + 108, ctx.r28.u32);
	// stw r27,112(r1)
	PPC_STORE_U32(ctx.r1.u32 + 112, ctx.r27.u32);
	// stw r26,116(r1)
	PPC_STORE_U32(ctx.r1.u32 + 116, ctx.r26.u32);
	// stw r25,120(r1)
	PPC_STORE_U32(ctx.r1.u32 + 120, ctx.r25.u32);
	// stw r24,124(r1)
	PPC_STORE_U32(ctx.r1.u32 + 124, ctx.r24.u32);
	// stw r23,128(r1)
	PPC_STORE_U32(ctx.r1.u32 + 128, ctx.r23.u32);
	// stw r22,132(r1)
	PPC_STORE_U32(ctx.r1.u32 + 132, ctx.r22.u32);
	// stw r21,136(r1)
	PPC_STORE_U32(ctx.r1.u32 + 136, ctx.r21.u32);
	// stw r20,140(r1)
	PPC_STORE_U32(ctx.r1.u32 + 140, ctx.r20.u32);
	// lwz r9,0(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,4(r9)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r9.u32 + 4);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825B5584;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b55b0
	if (ctx.cr6.eq) goto loc_825B55B0;
	// bl 0x8298d248
	ctx.lr = 0x825B5594;
	sub_8298D248(ctx, base);
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x824edda8
	ctx.lr = 0x825B55A4;
	sub_824EDDA8(ctx, base);
	// stw r3,11704(r31)
	PPC_STORE_U32(ctx.r31.u32 + 11704, ctx.r3.u32);
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// b 0x82ae34f8
	__restgprlr_20(ctx, base);
	return;
loc_825B55B0:
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,11704(r31)
	PPC_STORE_U32(ctx.r31.u32 + 11704, ctx.r11.u32);
	// addi r1,r1,256
	ctx.r1.s64 = ctx.r1.s64 + 256;
	// b 0x82ae34f8
	__restgprlr_20(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B55C0"))) PPC_WEAK_FUNC(sub_825B55C0);
PPC_FUNC_IMPL(__imp__sub_825B55C0) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,20(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 20);
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b5610
	if (ctx.cr6.eq) goto loc_825B5610;
	// bl 0x82d4b578
	ctx.lr = 0x825B55EC;
	sub_82D4B578(ctx, base);
	// addi r11,r3,-4
	ctx.r11.s64 = ctx.r3.s64 + -4;
	// lbz r10,4(r31)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r31.u32 + 4);
	// cntlzw r9,r11
	ctx.r9.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r11,r9,27,31,31
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 27) & 0x1;
	// cmplw cr6,r11,r10
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x825b5608
	if (ctx.cr6.eq) goto loc_825B5608;
	// stb r11,4(r31)
	PPC_STORE_U8(ctx.r31.u32 + 4, ctx.r11.u8);
loc_825B5608:
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x825b5630
	if (!ctx.cr6.eq) goto loc_825B5630;
loc_825B5610:
	// lfd f0,0(r30)
	ctx.fpscr.disableFlushMode();
	ctx.f0.u64 = PPC_LOAD_U64(ctx.r30.u32 + 0);
	// lwz r11,12(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 12);
	// frsp f13,f0
	ctx.f13.f64 = double(float(ctx.f0.f64));
	// lfs f12,24(r31)
	temp.u32 = PPC_LOAD_U32(ctx.r31.u32 + 24);
	ctx.f12.f64 = double(temp.f32);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,12(r31)
	PPC_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// fadds f11,f13,f12
	ctx.f11.f64 = double(float(ctx.f13.f64 + ctx.f12.f64));
	// stfs f11,24(r31)
	temp.f32 = float(ctx.f11.f64);
	PPC_STORE_U32(ctx.r31.u32 + 24, temp.u32);
loc_825B5630:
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

__attribute__((alias("__imp__sub_825B5648"))) PPC_WEAK_FUNC(sub_825B5648);
PPC_FUNC_IMPL(__imp__sub_825B5648) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34cc
	ctx.lr = 0x825B5650;
	__savegprlr_29(ctx, base);
	// stfd f31,-40(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -40, ctx.f31.u64);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// addi r30,r3,4192
	ctx.r30.s64 = ctx.r3.s64 + 4192;
	// fmr f31,f1
	ctx.f31.f64 = ctx.f1.f64;
	// addi r29,r3,32
	ctx.r29.s64 = ctx.r3.s64 + 32;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x829c05b0
	ctx.lr = 0x825B5674;
	sub_829C05B0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// lwz r4,11608(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11608);
	// bl 0x829c05b0
	ctx.lr = 0x825B5680;
	sub_829C05B0(ctx, base);
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11608(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11608);
	// addi r6,r11,76
	ctx.r6.s64 = ctx.r11.s64 + 76;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r7,1
	ctx.r7.s64 = 1;
	// li r5,30
	ctx.r5.s64 = 30;
	// bl 0x829b2dd0
	ctx.lr = 0x825B56A0;
	sub_829B2DD0(ctx, base);
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// li r7,1
	ctx.r7.s64 = 1;
	// lis r8,-32249
	ctx.r8.s64 = -2113470464;
	// stb r7,87(r1)
	PPC_STORE_U8(ctx.r1.u32 + 87, ctx.r7.u8);
	// li r10,1
	ctx.r10.s64 = 1;
	// addi r8,r8,56
	ctx.r8.s64 = ctx.r8.s64 + 56;
	// lfs f0,9840(r9)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 9840);
	ctx.f0.f64 = double(temp.f32);
	// li r9,2
	ctx.r9.s64 = 2;
	// li r7,100
	ctx.r7.s64 = 100;
	// fdivs f1,f0,f31
	ctx.f1.f64 = double(float(ctx.f0.f64 / ctx.f31.f64));
	// li r5,13
	ctx.r5.s64 = 13;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x829b2d10
	ctx.lr = 0x825B56D8;
	sub_829B2D10(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lfd f31,-40(r1)
	ctx.fpscr.disableFlushMode();
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -40);
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B56E4"))) PPC_WEAK_FUNC(sub_825B56E4);
PPC_FUNC_IMPL(__imp__sub_825B56E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B56E8"))) PPC_WEAK_FUNC(sub_825B56E8);
PPC_FUNC_IMPL(__imp__sub_825B56E8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34c8
	ctx.lr = 0x825B56F0;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r4,11936(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 11936);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r4,0
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x825b570c
	if (ctx.cr6.eq) goto loc_825B570C;
	// addi r3,r3,32
	ctx.r3.s64 = ctx.r3.s64 + 32;
	// bl 0x829c05b0
	ctx.lr = 0x825B570C;
	sub_829C05B0(ctx, base);
loc_825B570C:
	// addi r30,r31,32
	ctx.r30.s64 = ctx.r31.s64 + 32;
	// addi r28,r31,11712
	ctx.r28.s64 = ctx.r31.s64 + 11712;
	// li r29,2
	ctx.r29.s64 = 2;
loc_825B5718:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwzu r4,4(r28)
	ea = 4 + ctx.r28.u32;
	ctx.r4.u64 = PPC_LOAD_U32(ea);
	ctx.r28.u32 = ea;
	// bl 0x829c05b0
	ctx.lr = 0x825B5724;
	sub_829C05B0(ctx, base);
	// addic. r29,r29,-1
	ctx.xer.ca = ctx.r29.u32 > 0;
	ctx.r29.s64 = ctx.r29.s64 + -1;
	ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
	// bne 0x825b5718
	if (!ctx.cr0.eq) goto loc_825B5718;
	// lwz r4,11724(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11724);
	// cmplwi cr6,r4,0
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x825b5740
	if (ctx.cr6.eq) goto loc_825B5740;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829c05b0
	ctx.lr = 0x825B5740;
	sub_829C05B0(ctx, base);
loc_825B5740:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8616(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8616);
	// bl 0x829c05b0
	ctx.lr = 0x825B574C;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11448(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11448);
	// bl 0x829c05b0
	ctx.lr = 0x825B5758;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8416(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8416);
	// bl 0x829c05b0
	ctx.lr = 0x825B5764;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11444(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11444);
	// bl 0x829c05b0
	ctx.lr = 0x825B5770;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8748(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8748);
	// bl 0x829c05b0
	ctx.lr = 0x825B577C;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11628(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11628);
	// bl 0x829c05b0
	ctx.lr = 0x825B5788;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8644(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8644);
	// bl 0x829c05b0
	ctx.lr = 0x825B5794;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8648(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8648);
	// bl 0x829c05b0
	ctx.lr = 0x825B57A0;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11440(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11440);
	// bl 0x829c05b0
	ctx.lr = 0x825B57AC;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8912(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8912);
	// bl 0x829c05b0
	ctx.lr = 0x825B57B8;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8612(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8612);
	// bl 0x829c05b0
	ctx.lr = 0x825B57C4;
	sub_829C05B0(ctx, base);
	// addi r4,r31,11460
	ctx.r4.s64 = ctx.r31.s64 + 11460;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829c05b0
	ctx.lr = 0x825B57D0;
	sub_829C05B0(ctx, base);
	// addi r4,r31,11472
	ctx.r4.s64 = ctx.r31.s64 + 11472;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829c05b0
	ctx.lr = 0x825B57DC;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11524(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11524);
	// bl 0x829c05b0
	ctx.lr = 0x825B57E8;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11528(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11528);
	// bl 0x829c05b0
	ctx.lr = 0x825B57F4;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8928(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8928);
	// bl 0x829c05b0
	ctx.lr = 0x825B5800;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8728(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8728);
	// bl 0x829c05b0
	ctx.lr = 0x825B580C;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8628(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8628);
	// bl 0x829c05b0
	ctx.lr = 0x825B5818;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8636(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8636);
	// bl 0x829c05b0
	ctx.lr = 0x825B5824;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11944(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11944);
	// bl 0x829c05b0
	ctx.lr = 0x825B5830;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8732(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8732);
	// bl 0x829c05b0
	ctx.lr = 0x825B583C;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8736(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8736);
	// bl 0x829c05b0
	ctx.lr = 0x825B5848;
	sub_829C05B0(ctx, base);
	// addi r28,r31,8892
	ctx.r28.s64 = ctx.r31.s64 + 8892;
	// li r29,2
	ctx.r29.s64 = 2;
loc_825B5850:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwzu r4,4(r28)
	ea = 4 + ctx.r28.u32;
	ctx.r4.u64 = PPC_LOAD_U32(ea);
	ctx.r28.u32 = ea;
	// bl 0x829c05b0
	ctx.lr = 0x825B585C;
	sub_829C05B0(ctx, base);
	// addic. r29,r29,-1
	ctx.xer.ca = ctx.r29.u32 > 0;
	ctx.r29.s64 = ctx.r29.s64 + -1;
	ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
	// bne 0x825b5850
	if (!ctx.cr0.eq) goto loc_825B5850;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8624(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8624);
	// bl 0x829c05b0
	ctx.lr = 0x825B5870;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8608(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8608);
	// bl 0x829c05b0
	ctx.lr = 0x825B587C;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11536(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11536);
	// bl 0x829c05b0
	ctx.lr = 0x825B5888;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11540(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11540);
	// bl 0x829c05b0
	ctx.lr = 0x825B5894;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8784(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8784);
	// bl 0x829c05b0
	ctx.lr = 0x825B58A0;
	sub_829C05B0(ctx, base);
	// lwz r11,8772(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8772);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// addi r4,r11,4
	ctx.r4.s64 = ctx.r11.s64 + 4;
	// bne cr6,0x825b58b4
	if (!ctx.cr6.eq) goto loc_825B58B4;
	// li r4,0
	ctx.r4.s64 = 0;
loc_825B58B4:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829c05b0
	ctx.lr = 0x825B58BC;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11840(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11840);
	// bl 0x829c05b0
	ctx.lr = 0x825B58C8;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8716(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8716);
	// bl 0x829c05b0
	ctx.lr = 0x825B58D4;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8708(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8708);
	// bl 0x829c05b0
	ctx.lr = 0x825B58E0;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8712(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8712);
	// bl 0x829c05b0
	ctx.lr = 0x825B58EC;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8704(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8704);
	// bl 0x829c05b0
	ctx.lr = 0x825B58F8;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8688(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8688);
	// bl 0x829c05b0
	ctx.lr = 0x825B5904;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8692(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8692);
	// bl 0x829c05b0
	ctx.lr = 0x825B5910;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8684(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8684);
	// bl 0x829c05b0
	ctx.lr = 0x825B591C;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8676(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8676);
	// bl 0x829c05b0
	ctx.lr = 0x825B5928;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8720(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8720);
	// bl 0x829c05b0
	ctx.lr = 0x825B5934;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8724(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8724);
	// bl 0x829c05b0
	ctx.lr = 0x825B5940;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8672(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8672);
	// bl 0x829c05b0
	ctx.lr = 0x825B594C;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11608(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11608);
	// bl 0x829c05b0
	ctx.lr = 0x825B5958;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8916(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8916);
	// bl 0x829c05b0
	ctx.lr = 0x825B5964;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8620(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8620);
	// bl 0x829c05b0
	ctx.lr = 0x825B5970;
	sub_829C05B0(ctx, base);
	// addi r29,r31,4192
	ctx.r29.s64 = ctx.r31.s64 + 4192;
	// lwz r4,8904(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8904);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x829c05b0
	ctx.lr = 0x825B5980;
	sub_829C05B0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r4,r31,8428
	ctx.r4.s64 = ctx.r31.s64 + 8428;
	// bl 0x829c05b0
	ctx.lr = 0x825B598C;
	sub_829C05B0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r4,r31,8436
	ctx.r4.s64 = ctx.r31.s64 + 8436;
	// bl 0x829c05b0
	ctx.lr = 0x825B5998;
	sub_829C05B0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r4,r31,8472
	ctx.r4.s64 = ctx.r31.s64 + 8472;
	// bl 0x829c05b0
	ctx.lr = 0x825B59A4;
	sub_829C05B0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r4,r31,8480
	ctx.r4.s64 = ctx.r31.s64 + 8480;
	// bl 0x829c05b0
	ctx.lr = 0x825B59B0;
	sub_829C05B0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r4,r31,8488
	ctx.r4.s64 = ctx.r31.s64 + 8488;
	// bl 0x829c05b0
	ctx.lr = 0x825B59BC;
	sub_829C05B0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r4,r31,8496
	ctx.r4.s64 = ctx.r31.s64 + 8496;
	// bl 0x829c05b0
	ctx.lr = 0x825B59C8;
	sub_829C05B0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r4,r31,8504
	ctx.r4.s64 = ctx.r31.s64 + 8504;
	// bl 0x829c05b0
	ctx.lr = 0x825B59D4;
	sub_829C05B0(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// addi r4,r31,8512
	ctx.r4.s64 = ctx.r31.s64 + 8512;
	// bl 0x829c05b0
	ctx.lr = 0x825B59E0;
	sub_829C05B0(ctx, base);
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x829c05b0
	ctx.lr = 0x825B59EC;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,8760(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8760);
	// bl 0x829c05b0
	ctx.lr = 0x825B59F8;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11976(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11976);
	// bl 0x829c05b0
	ctx.lr = 0x825B5A04;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11984(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11984);
	// bl 0x829c05b0
	ctx.lr = 0x825B5A10;
	sub_829C05B0(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lwz r4,11988(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11988);
	// bl 0x829c05b0
	ctx.lr = 0x825B5A1C;
	sub_829C05B0(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82ae3518
	__restgprlr_28(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B5A24"))) PPC_WEAK_FUNC(sub_825B5A24);
PPC_FUNC_IMPL(__imp__sub_825B5A24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5A28"))) PPC_WEAK_FUNC(sub_825B5A28);
PPC_FUNC_IMPL(__imp__sub_825B5A28) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,8608(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8608);
	// stw r4,11744(r3)
	PPC_STORE_U32(ctx.r3.u32 + 11744, ctx.r4.u32);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lis r10,0
	ctx.r10.s64 = 0;
	// stw r4,4860(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4860, ctx.r4.u32);
	// ori r9,r10,45388
	ctx.r9.u64 = ctx.r10.u64 | 45388;
	// stwx r4,r11,r9
	PPC_STORE_U32(ctx.r11.u32 + ctx.r9.u32, ctx.r4.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5A4C"))) PPC_WEAK_FUNC(sub_825B5A4C);
PPC_FUNC_IMPL(__imp__sub_825B5A4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5A50"))) PPC_WEAK_FUNC(sub_825B5A50);
PPC_FUNC_IMPL(__imp__sub_825B5A50) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,8804(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8804);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r11,20672(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 20672);
	// cmpwi cr6,r11,2
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 2, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// cmpwi cr6,r11,7
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 7, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r4,2
	ctx.r4.s64 = 2;
	// b 0x82a4e598
	sub_82A4E598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B5A80"))) PPC_WEAK_FUNC(sub_825B5A80);
PPC_FUNC_IMPL(__imp__sub_825B5A80) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5A84"))) PPC_WEAK_FUNC(sub_825B5A84);
PPC_FUNC_IMPL(__imp__sub_825B5A84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5A88"))) PPC_WEAK_FUNC(sub_825B5A88);
PPC_FUNC_IMPL(__imp__sub_825B5A88) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,11444(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 11444);
	// bl 0x826d5688
	ctx.lr = 0x825B5AA4;
	sub_826D5688(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b5acc
	if (ctx.cr6.eq) goto loc_825B5ACC;
	// lwz r11,11444(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11444);
	// lwz r11,8812(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 8812);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b5acc
	if (ctx.cr6.eq) goto loc_825B5ACC;
	// addi r3,r11,108
	ctx.r3.s64 = ctx.r11.s64 + 108;
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x825b5ad0
	if (!ctx.cr6.eq) goto loc_825B5AD0;
loc_825B5ACC:
	// lwz r3,11872(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11872);
loc_825B5AD0:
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

__attribute__((alias("__imp__sub_825B5AE4"))) PPC_WEAK_FUNC(sub_825B5AE4);
PPC_FUNC_IMPL(__imp__sub_825B5AE4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5AE8"))) PPC_WEAK_FUNC(sub_825B5AE8);
PPC_FUNC_IMPL(__imp__sub_825B5AE8) {
	PPC_FUNC_PROLOGUE();
	// stb r4,8384(r3)
	PPC_STORE_U8(ctx.r3.u32 + 8384, ctx.r4.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5AF0"))) PPC_WEAK_FUNC(sub_825B5AF0);
PPC_FUNC_IMPL(__imp__sub_825B5AF0) {
	PPC_FUNC_PROLOGUE();
	// lbz r3,8384(r3)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r3.u32 + 8384);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5AF8"))) PPC_WEAK_FUNC(sub_825B5AF8);
PPC_FUNC_IMPL(__imp__sub_825B5AF8) {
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
	// lwz r3,24(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 24);
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// addi r5,r11,88
	ctx.r5.s64 = ctx.r11.s64 + 88;
	// addi r4,r10,12976
	ctx.r4.s64 = ctx.r10.s64 + 12976;
	// lwz r9,0(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,12(r9)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825B5B30;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,8(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8);
	// lwz r7,0(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,20(r7)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r7.u32 + 20);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825B5B44;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// li r3,0
	ctx.r3.s64 = 0;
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

__attribute__((alias("__imp__sub_825B5B5C"))) PPC_WEAK_FUNC(sub_825B5B5C);
PPC_FUNC_IMPL(__imp__sub_825B5B5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5B60"))) PPC_WEAK_FUNC(sub_825B5B60);
PPC_FUNC_IMPL(__imp__sub_825B5B60) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,24(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 24);
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// addi r5,r11,120
	ctx.r5.s64 = ctx.r11.s64 + 120;
	// addi r4,r10,12976
	ctx.r4.s64 = ctx.r10.s64 + 12976;
	// lwz r9,0(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,12(r9)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825B5B98;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// li r4,16
	ctx.r4.s64 = 16;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82990b98
	ctx.lr = 0x825B5BA4;
	sub_82990B98(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r3,r31,32
	ctx.r3.s64 = ctx.r31.s64 + 32;
	// lwz r5,56(r31)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r31.u32 + 56);
	// stb r11,11468(r31)
	PPC_STORE_U8(ctx.r31.u32 + 11468, ctx.r11.u8);
	// stb r11,11480(r31)
	PPC_STORE_U8(ctx.r31.u32 + 11480, ctx.r11.u8);
	// lwz r4,52(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 52);
	// bl 0x829ba450
	ctx.lr = 0x825B5BC0;
	sub_829BA450(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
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

__attribute__((alias("__imp__sub_825B5BD8"))) PPC_WEAK_FUNC(sub_825B5BD8);
PPC_FUNC_IMPL(__imp__sub_825B5BD8) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,24(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 24);
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// addi r5,r11,160
	ctx.r5.s64 = ctx.r11.s64 + 160;
	// addi r4,r10,12976
	ctx.r4.s64 = ctx.r10.s64 + 12976;
	// lwz r9,0(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,12(r9)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825B5C10;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82990b98
	ctx.lr = 0x825B5C1C;
	sub_82990B98(ctx, base);
	// addi r3,r31,32
	ctx.r3.s64 = ctx.r31.s64 + 32;
	// lwz r5,56(r31)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r31.u32 + 56);
	// lwz r4,52(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 52);
	// bl 0x829ba450
	ctx.lr = 0x825B5C2C;
	sub_829BA450(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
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

__attribute__((alias("__imp__sub_825B5C44"))) PPC_WEAK_FUNC(sub_825B5C44);
PPC_FUNC_IMPL(__imp__sub_825B5C44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5C48"))) PPC_WEAK_FUNC(sub_825B5C48);
PPC_FUNC_IMPL(__imp__sub_825B5C48) {
	PPC_FUNC_PROLOGUE();
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r10,1
	ctx.r10.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// stb r10,11853(r11)
	PPC_STORE_U8(ctx.r11.u32 + 11853, ctx.r10.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5C5C"))) PPC_WEAK_FUNC(sub_825B5C5C);
PPC_FUNC_IMPL(__imp__sub_825B5C5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5C60"))) PPC_WEAK_FUNC(sub_825B5C60);
PPC_FUNC_IMPL(__imp__sub_825B5C60) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,8648(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8648);
	// li r10,1
	ctx.r10.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// stb r10,142(r11)
	PPC_STORE_U8(ctx.r11.u32 + 142, ctx.r10.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5C74"))) PPC_WEAK_FUNC(sub_825B5C74);
PPC_FUNC_IMPL(__imp__sub_825B5C74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5C78"))) PPC_WEAK_FUNC(sub_825B5C78);
PPC_FUNC_IMPL(__imp__sub_825B5C78) {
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
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,29240(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 29240);
	// bl 0x82ddbcf8
	ctx.lr = 0x825B5C98;
	sub_82DDBCF8(ctx, base);
	// lwz r3,8676(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8676);
	// lwz r10,0(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,20(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 20);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825B5CAC;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// li r3,0
	ctx.r3.s64 = 0;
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

__attribute__((alias("__imp__sub_825B5CC4"))) PPC_WEAK_FUNC(sub_825B5CC4);
PPC_FUNC_IMPL(__imp__sub_825B5CC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5CC8"))) PPC_WEAK_FUNC(sub_825B5CC8);
PPC_FUNC_IMPL(__imp__sub_825B5CC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// addi r3,r11,216
	ctx.r3.s64 = ctx.r11.s64 + 216;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5CD4"))) PPC_WEAK_FUNC(sub_825B5CD4);
PPC_FUNC_IMPL(__imp__sub_825B5CD4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5CD8"))) PPC_WEAK_FUNC(sub_825B5CD8);
PPC_FUNC_IMPL(__imp__sub_825B5CD8) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,8(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 8);
	// lwz r10,8824(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8824);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// stw r11,8812(r3)
	PPC_STORE_U32(ctx.r3.u32 + 8812, ctx.r11.u32);
	// beq cr6,0x825b5cf0
	if (ctx.cr6.eq) goto loc_825B5CF0;
	// stw r11,12(r10)
	PPC_STORE_U32(ctx.r10.u32 + 12, ctx.r11.u32);
loc_825B5CF0:
	// lwz r10,8820(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8820);
	// li r3,0
	ctx.r3.s64 = 0;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// stw r11,8(r10)
	PPC_STORE_U32(ctx.r10.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5D08"))) PPC_WEAK_FUNC(sub_825B5D08);
PPC_FUNC_IMPL(__imp__sub_825B5D08) {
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
	// lbz r10,8(r4)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r4.u32 + 8);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lwz r4,8912(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8912);
	// addi r3,r3,32
	ctx.r3.s64 = ctx.r3.s64 + 32;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b5d58
	if (ctx.cr6.eq) goto loc_825B5D58;
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r6,r10,244
	ctx.r6.s64 = ctx.r10.s64 + 244;
	// li r7,78
	ctx.r7.s64 = 78;
	// li r5,26
	ctx.r5.s64 = 26;
	// bl 0x829b2dd0
	ctx.lr = 0x825B5D44;
	sub_829B2DD0(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_825B5D58:
	// bl 0x829c05b0
	ctx.lr = 0x825B5D5C;
	sub_829C05B0(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5D70"))) PPC_WEAK_FUNC(sub_825B5D70);
PPC_FUNC_IMPL(__imp__sub_825B5D70) {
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
	// li r4,1
	ctx.r4.s64 = 1;
	// lwz r3,8912(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8912);
	// bl 0x82646da0
	ctx.lr = 0x825B5D88;
	sub_82646DA0(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5D9C"))) PPC_WEAK_FUNC(sub_825B5D9C);
PPC_FUNC_IMPL(__imp__sub_825B5D9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5DA0"))) PPC_WEAK_FUNC(sub_825B5DA0);
PPC_FUNC_IMPL(__imp__sub_825B5DA0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lfs f0,8(r4)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 8);
	ctx.f0.f64 = double(temp.f32);
	// li r3,0
	ctx.r3.s64 = 0;
	// stfd f0,8392(r11)
	PPC_STORE_U64(ctx.r11.u32 + 8392, ctx.f0.u64);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5DB4"))) PPC_WEAK_FUNC(sub_825B5DB4);
PPC_FUNC_IMPL(__imp__sub_825B5DB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5DB8"))) PPC_WEAK_FUNC(sub_825B5DB8);
PPC_FUNC_IMPL(__imp__sub_825B5DB8) {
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
	// lwz r11,8608(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8608);
	// li r4,1
	ctx.r4.s64 = 1;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,4860(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 4860);
	// bl 0x829066a8
	ctx.lr = 0x825B5DDC;
	sub_829066A8(ctx, base);
	// li r4,64
	ctx.r4.s64 = 64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82990b98
	ctx.lr = 0x825B5DE8;
	sub_82990B98(ctx, base);
	// li r10,1
	ctx.r10.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// stb r10,8385(r31)
	PPC_STORE_U8(ctx.r31.u32 + 8385, ctx.r10.u8);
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

__attribute__((alias("__imp__sub_825B5E08"))) PPC_WEAK_FUNC(sub_825B5E08);
PPC_FUNC_IMPL(__imp__sub_825B5E08) {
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
	// lbz r11,8385(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 8385);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b5e4c
	if (ctx.cr6.eq) goto loc_825B5E4C;
	// lwz r11,8608(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8608);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r3,4860(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 4860);
	// bl 0x829066a8
	ctx.lr = 0x825B5E38;
	sub_829066A8(ctx, base);
	// li r4,2
	ctx.r4.s64 = 2;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82990b98
	ctx.lr = 0x825B5E44;
	sub_82990B98(ctx, base);
	// li r10,0
	ctx.r10.s64 = 0;
	// stb r10,8385(r31)
	PPC_STORE_U8(ctx.r31.u32 + 8385, ctx.r10.u8);
loc_825B5E4C:
	// li r3,0
	ctx.r3.s64 = 0;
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

__attribute__((alias("__imp__sub_825B5E64"))) PPC_WEAK_FUNC(sub_825B5E64);
PPC_FUNC_IMPL(__imp__sub_825B5E64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5E68"))) PPC_WEAK_FUNC(sub_825B5E68);
PPC_FUNC_IMPL(__imp__sub_825B5E68) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,8(r4)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r4.u32 + 8);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// cmpwi cr6,r10,10
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 10, ctx.xer);
	// li r10,0
	ctx.r10.s64 = 0;
	// stb r10,11468(r11)
	PPC_STORE_U8(ctx.r11.u32 + 11468, ctx.r10.u8);
	// stb r10,11480(r11)
	PPC_STORE_U8(ctx.r11.u32 + 11480, ctx.r10.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5E88"))) PPC_WEAK_FUNC(sub_825B5E88);
PPC_FUNC_IMPL(__imp__sub_825B5E88) {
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
	// lwz r11,8608(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8608);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b5ef4
	if (ctx.cr6.eq) goto loc_825B5EF4;
	// lwz r11,11860(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 11860);
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x825b5ef4
	if (ctx.cr6.eq) goto loc_825B5EF4;
	// lwz r11,11856(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 11856);
	// lbz r10,32(r11)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r11.u32 + 32);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b5ef4
	if (ctx.cr6.eq) goto loc_825B5EF4;
	// lwz r11,12(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 12);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b5ef4
	if (ctx.cr6.eq) goto loc_825B5EF4;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82af8960
	ctx.lr = 0x825B5ED8;
	sub_82AF8960(ctx, base);
	// ld r11,80(r1)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r1.u32 + 80);
	// lwz r5,11444(r31)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11444);
	// rotlwi r10,r11,0
	ctx.r10.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// lwz r4,11860(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 11860);
	// lwz r3,8608(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8608);
	// mulli r6,r10,10000
	ctx.r6.s64 = ctx.r10.s64 * 10000;
	// bl 0x824e52c0
	ctx.lr = 0x825B5EF4;
	sub_824E52C0(ctx, base);
loc_825B5EF4:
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

__attribute__((alias("__imp__sub_825B5F08"))) PPC_WEAK_FUNC(sub_825B5F08);
PPC_FUNC_IMPL(__imp__sub_825B5F08) {
	PPC_FUNC_PROLOGUE();
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// lwz r3,8608(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8608);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r4,11860(r11)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r11.u32 + 11860);
	// cmpwi cr6,r4,0
	ctx.cr6.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r10,11856(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 11856);
	// lbz r9,32(r10)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r10.u32 + 32);
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r10,12(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r5,11444(r11)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r11.u32 + 11444);
	// b 0x824e50f0
	sub_824E50F0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B5F48"))) PPC_WEAK_FUNC(sub_825B5F48);
PPC_FUNC_IMPL(__imp__sub_825B5F48) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5F4C"))) PPC_WEAK_FUNC(sub_825B5F4C);
PPC_FUNC_IMPL(__imp__sub_825B5F4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5F50"))) PPC_WEAK_FUNC(sub_825B5F50);
PPC_FUNC_IMPL(__imp__sub_825B5F50) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,8(r4)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r4.u32 + 8);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r9,1
	ctx.r9.s64 = 1;
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r11,0(r10)
	PPC_STORE_U32(ctx.r10.u32 + 0, ctx.r11.u32);
	// lwz r8,12(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 12);
	// stb r9,0(r8)
	PPC_STORE_U8(ctx.r8.u32 + 0, ctx.r9.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5F70"))) PPC_WEAK_FUNC(sub_825B5F70);
PPC_FUNC_IMPL(__imp__sub_825B5F70) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,2548(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 2548);
	// b 0x82bdd918
	sub_82BDD918(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B5F78"))) PPC_WEAK_FUNC(sub_825B5F78);
PPC_FUNC_IMPL(__imp__sub_825B5F78) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// stb r4,3636(r3)
	PPC_STORE_U8(ctx.r3.u32 + 3636, ctx.r4.u8);
	// stfs f1,3640(r3)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f1.f64);
	PPC_STORE_U32(ctx.r3.u32 + 3640, temp.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B5F84"))) PPC_WEAK_FUNC(sub_825B5F84);
PPC_FUNC_IMPL(__imp__sub_825B5F84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B5F88"))) PPC_WEAK_FUNC(sub_825B5F88);
PPC_FUNC_IMPL(__imp__sub_825B5F88) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34bc
	ctx.lr = 0x825B5F90;
	__savegprlr_25(ctx, base);
	// stfd f31,-72(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -72, ctx.f31.u64);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,8(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 8);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// mr r25,r5
	ctx.r25.u64 = ctx.r5.u64;
	// addi r26,r4,16
	ctx.r26.s64 = ctx.r4.s64 + 16;
	// lwz r28,72(r11)
	ctx.r28.u64 = PPC_LOAD_U32(ctx.r11.u32 + 72);
	// cmplwi cr6,r28,0
	ctx.cr6.compare<uint32_t>(ctx.r28.u32, 0, ctx.xer);
	// beq cr6,0x825b6074
	if (ctx.cr6.eq) goto loc_825B6074;
	// lwz r11,7308(r28)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r28.u32 + 7308);
	// li r30,0
	ctx.r30.s64 = 0;
	// mr r29,r30
	ctx.r29.u64 = ctx.r30.u64;
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x825b600c
	if (!ctx.cr6.gt) goto loc_825B600C;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// addi r31,r26,508
	ctx.r31.s64 = ctx.r26.s64 + 508;
	// lfs f31,9884(r11)
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9884);
	ctx.f31.f64 = double(temp.f32);
loc_825B5FD4:
	// lwz r4,0(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r4,0
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x825b5ff8
	if (ctx.cr6.eq) goto loc_825B5FF8;
	// mr r5,r25
	ctx.r5.u64 = ctx.r25.u64;
	// lwz r3,888(r27)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r27.u32 + 888);
	// bl 0x829c1148
	ctx.lr = 0x825B5FEC;
	sub_829C1148(ctx, base);
	// stfs f31,8(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// stw r30,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r30.u32);
	// stw r30,4(r31)
	PPC_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
loc_825B5FF8:
	// lwz r11,7308(r28)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r28.u32 + 7308);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r31,r31,528
	ctx.r31.s64 = ctx.r31.s64 + 528;
	// cmpw cr6,r29,r11
	ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x825b5fd4
	if (ctx.cr6.lt) goto loc_825B5FD4;
loc_825B600C:
	// lwz r4,2112(r26)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r26.u32 + 2112);
	// cmplwi cr6,r4,0
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x825b6028
	if (ctx.cr6.eq) goto loc_825B6028;
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r3,888(r27)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r27.u32 + 888);
	// bl 0x829c1148
	ctx.lr = 0x825B6024;
	sub_829C1148(ctx, base);
	// stw r30,2112(r26)
	PPC_STORE_U32(ctx.r26.u32 + 2112, ctx.r30.u32);
loc_825B6028:
	// lwz r4,2116(r26)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r26.u32 + 2116);
	// cmplwi cr6,r4,0
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x825b6044
	if (ctx.cr6.eq) goto loc_825B6044;
	// mr r5,r25
	ctx.r5.u64 = ctx.r25.u64;
	// lwz r3,888(r27)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r27.u32 + 888);
	// bl 0x829c1148
	ctx.lr = 0x825B6040;
	sub_829C1148(ctx, base);
	// stw r30,2116(r26)
	PPC_STORE_U32(ctx.r26.u32 + 2116, ctx.r30.u32);
loc_825B6044:
	// addi r31,r26,2128
	ctx.r31.s64 = ctx.r26.s64 + 2128;
	// li r29,2
	ctx.r29.s64 = 2;
loc_825B604C:
	// lwz r4,0(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r4,0
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x825b6068
	if (ctx.cr6.eq) goto loc_825B6068;
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r3,888(r27)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r27.u32 + 888);
	// bl 0x829c1148
	ctx.lr = 0x825B6064;
	sub_829C1148(ctx, base);
	// stw r30,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r30.u32);
loc_825B6068:
	// addic. r29,r29,-1
	ctx.xer.ca = ctx.r29.u32 > 0;
	ctx.r29.s64 = ctx.r29.s64 + -1;
	ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// bne 0x825b604c
	if (!ctx.cr0.eq) goto loc_825B604C;
loc_825B6074:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// lfd f31,-72(r1)
	ctx.fpscr.disableFlushMode();
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -72);
	// b 0x82ae350c
	__restgprlr_25(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B6080"))) PPC_WEAK_FUNC(sub_825B6080);
PPC_FUNC_IMPL(__imp__sub_825B6080) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,868(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 868);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
	// lis r11,-31947
	ctx.r11.s64 = -2093678592;
	// addi r10,r11,-22864
	ctx.r10.s64 = ctx.r11.s64 + -22864;
	// lwz r11,156(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 156);
	// stw r11,868(r3)
	PPC_STORE_U32(ctx.r3.u32 + 868, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B60A0"))) PPC_WEAK_FUNC(sub_825B60A0);
PPC_FUNC_IMPL(__imp__sub_825B60A0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34c8
	ctx.lr = 0x825B60A8;
	__savegprlr_28(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// addi r31,r4,2128
	ctx.r31.s64 = ctx.r4.s64 + 2128;
	// li r30,2
	ctx.r30.s64 = 2;
	// li r28,0
	ctx.r28.s64 = 0;
loc_825B60BC:
	// lwz r4,0(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r4,0
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x825b60d8
	if (ctx.cr6.eq) goto loc_825B60D8;
	// li r5,1
	ctx.r5.s64 = 1;
	// lwz r3,888(r29)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r29.u32 + 888);
	// bl 0x829c1148
	ctx.lr = 0x825B60D4;
	sub_829C1148(ctx, base);
	// stw r28,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r28.u32);
loc_825B60D8:
	// addic. r30,r30,-1
	ctx.xer.ca = ctx.r30.u32 > 0;
	ctx.r30.s64 = ctx.r30.s64 + -1;
	ctx.cr0.compare<int32_t>(ctx.r30.s32, 0, ctx.xer);
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// bne 0x825b60bc
	if (!ctx.cr0.eq) goto loc_825B60BC;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82ae3518
	__restgprlr_28(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B60EC"))) PPC_WEAK_FUNC(sub_825B60EC);
PPC_FUNC_IMPL(__imp__sub_825B60EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B60F0"))) PPC_WEAK_FUNC(sub_825B60F0);
PPC_FUNC_IMPL(__imp__sub_825B60F0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34c4
	ctx.lr = 0x825B60F8;
	__savegprlr_27(ctx, base);
	// stfd f31,-56(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -56, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,888(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 888);
	// mr r28,r3
	ctx.r28.u64 = ctx.r3.u64;
	// mr r27,r4
	ctx.r27.u64 = ctx.r4.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6178
	if (ctx.cr6.eq) goto loc_825B6178;
	// lbz r11,880(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 880);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6178
	if (ctx.cr6.eq) goto loc_825B6178;
	// lwz r11,7308(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 7308);
	// li r29,0
	ctx.r29.s64 = 0;
	// mr r30,r29
	ctx.r30.u64 = ctx.r29.u64;
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x825b6178
	if (!ctx.cr6.gt) goto loc_825B6178;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// addi r31,r5,508
	ctx.r31.s64 = ctx.r5.s64 + 508;
	// lfs f31,9884(r11)
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9884);
	ctx.f31.f64 = double(temp.f32);
loc_825B6140:
	// lwz r4,0(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r4,0
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x825b6164
	if (ctx.cr6.eq) goto loc_825B6164;
	// li r5,1
	ctx.r5.s64 = 1;
	// lwz r3,888(r28)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r28.u32 + 888);
	// bl 0x829c1148
	ctx.lr = 0x825B6158;
	sub_829C1148(ctx, base);
	// stfs f31,8(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// stw r29,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r29.u32);
	// stw r29,4(r31)
	PPC_STORE_U32(ctx.r31.u32 + 4, ctx.r29.u32);
loc_825B6164:
	// lwz r11,7308(r27)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r27.u32 + 7308);
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r31,r31,528
	ctx.r31.s64 = ctx.r31.s64 + 528;
	// cmpw cr6,r30,r11
	ctx.cr6.compare<int32_t>(ctx.r30.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x825b6140
	if (ctx.cr6.lt) goto loc_825B6140;
loc_825B6178:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f31,-56(r1)
	ctx.fpscr.disableFlushMode();
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -56);
	// b 0x82ae3514
	__restgprlr_27(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B6184"))) PPC_WEAK_FUNC(sub_825B6184);
PPC_FUNC_IMPL(__imp__sub_825B6184) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6188"))) PPC_WEAK_FUNC(sub_825B6188);
PPC_FUNC_IMPL(__imp__sub_825B6188) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// cmplwi cr6,r5,23
	ctx.cr6.compare<uint32_t>(ctx.r5.u32, 23, ctx.xer);
	// bge cr6,0x825b6248
	if (!ctx.cr6.lt) goto loc_825B6248;
	// lis r9,-31951
	ctx.r9.s64 = -2093940736;
	// lwz r8,888(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 888);
	// addi r7,r5,29
	ctx.r7.s64 = ctx.r5.s64 + 29;
	// lis r6,-31958
	ctx.r6.s64 = -2094399488;
	// li r11,1
	ctx.r11.s64 = 1;
	// rlwinm r10,r7,7,0,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 7) & 0xFFFFFF80;
	// lfs f0,21032(r9)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 21032);
	ctx.f0.f64 = double(temp.f32);
	// cmplwi cr6,r8,0
	ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
	// fadds f0,f0,f1
	ctx.f0.f64 = double(float(ctx.f0.f64 + ctx.f1.f64));
	// stfs f0,21032(r9)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r9.u32 + 21032, temp.u32);
	// add r31,r10,r3
	ctx.r31.u64 = ctx.r10.u64 + ctx.r3.u64;
	// stb r11,-11140(r6)
	PPC_STORE_U8(ctx.r6.u32 + -11140, ctx.r11.u8);
	// beq cr6,0x825b6248
	if (ctx.cr6.eq) goto loc_825B6248;
	// lbz r11,880(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 880);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6248
	if (ctx.cr6.eq) goto loc_825B6248;
	// lbz r11,0(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 0);
	// rlwinm r10,r11,0,0,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFF80;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b6248
	if (ctx.cr6.eq) goto loc_825B6248;
	// lfs f0,36(r31)
	temp.u32 = PPC_LOAD_U32(ctx.r31.u32 + 36);
	ctx.f0.f64 = double(temp.f32);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// fsubs f0,f0,f1
	ctx.f0.f64 = double(float(ctx.f0.f64 - ctx.f1.f64));
	// stfs f0,36(r31)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r31.u32 + 36, temp.u32);
	// lfs f13,9884(r11)
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9884);
	ctx.f13.f64 = double(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.compare(ctx.f0.f64, ctx.f13.f64);
	// blt cr6,0x825b621c
	if (ctx.cr6.lt) goto loc_825B621C;
	// lis r11,-32237
	ctx.r11.s64 = -2112684032;
	// lfs f13,-19812(r11)
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + -19812);
	ctx.f13.f64 = double(temp.f32);
	// fcmpu cr6,f0,f13
	ctx.cr6.compare(ctx.f0.f64, ctx.f13.f64);
	// ble cr6,0x825b6248
	if (!ctx.cr6.gt) goto loc_825B6248;
loc_825B621C:
	// lwz r4,40(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 40);
	// cmplwi cr6,r4,0
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x825b623c
	if (ctx.cr6.eq) goto loc_825B623C;
	// li r5,1
	ctx.r5.s64 = 1;
	// lwz r3,888(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 888);
	// bl 0x829c1148
	ctx.lr = 0x825B6234;
	sub_829C1148(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,40(r31)
	PPC_STORE_U32(ctx.r31.u32 + 40, ctx.r11.u32);
loc_825B623C:
	// lbz r11,0(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 0);
	// clrlwi r10,r11,25
	ctx.r10.u64 = ctx.r11.u32 & 0x7F;
	// stb r10,0(r31)
	PPC_STORE_U8(ctx.r31.u32 + 0, ctx.r10.u8);
loc_825B6248:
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

__attribute__((alias("__imp__sub_825B625C"))) PPC_WEAK_FUNC(sub_825B625C);
PPC_FUNC_IMPL(__imp__sub_825B625C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6260"))) PPC_WEAK_FUNC(sub_825B6260);
PPC_FUNC_IMPL(__imp__sub_825B6260) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// addi r3,r11,292
	ctx.r3.s64 = ctx.r11.s64 + 292;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B626C"))) PPC_WEAK_FUNC(sub_825B626C);
PPC_FUNC_IMPL(__imp__sub_825B626C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6270"))) PPC_WEAK_FUNC(sub_825B6270);
PPC_FUNC_IMPL(__imp__sub_825B6270) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// addi r3,r11,340
	ctx.r3.s64 = ctx.r11.s64 + 340;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B627C"))) PPC_WEAK_FUNC(sub_825B627C);
PPC_FUNC_IMPL(__imp__sub_825B627C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6280"))) PPC_WEAK_FUNC(sub_825B6280);
PPC_FUNC_IMPL(__imp__sub_825B6280) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34c0
	ctx.lr = 0x825B6288;
	__savegprlr_26(ctx, base);
	// stfd f31,-64(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -64, ctx.f31.u64);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,888(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 888);
	// mr r27,r3
	ctx.r27.u64 = ctx.r3.u64;
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6394
	if (ctx.cr6.eq) goto loc_825B6394;
	// lbz r11,880(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 880);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6394
	if (ctx.cr6.eq) goto loc_825B6394;
	// lwz r26,72(r4)
	ctx.r26.u64 = PPC_LOAD_U32(ctx.r4.u32 + 72);
	// li r30,0
	ctx.r30.s64 = 0;
	// mr r29,r30
	ctx.r29.u64 = ctx.r30.u64;
	// lwz r11,7308(r26)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r26.u32 + 7308);
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x825b6314
	if (!ctx.cr6.gt) goto loc_825B6314;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// addi r31,r5,508
	ctx.r31.s64 = ctx.r5.s64 + 508;
	// lfs f31,9884(r11)
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9884);
	ctx.f31.f64 = double(temp.f32);
loc_825B62D4:
	// lwz r11,0(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6300
	if (ctx.cr6.eq) goto loc_825B6300;
	// stw r30,1716(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1716, ctx.r30.u32);
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r4,0(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r3,888(r27)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r27.u32 + 888);
	// bl 0x829c1148
	ctx.lr = 0x825B62F4;
	sub_829C1148(ctx, base);
	// stfs f31,8(r31)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r31.u32 + 8, temp.u32);
	// stw r30,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r30.u32);
	// stw r30,4(r31)
	PPC_STORE_U32(ctx.r31.u32 + 4, ctx.r30.u32);
loc_825B6300:
	// lwz r11,7308(r26)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r26.u32 + 7308);
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
	// addi r31,r31,528
	ctx.r31.s64 = ctx.r31.s64 + 528;
	// cmpw cr6,r29,r11
	ctx.cr6.compare<int32_t>(ctx.r29.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x825b62d4
	if (ctx.cr6.lt) goto loc_825B62D4;
loc_825B6314:
	// lwz r11,2112(r28)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r28.u32 + 2112);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6338
	if (ctx.cr6.eq) goto loc_825B6338;
	// stw r30,1716(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1716, ctx.r30.u32);
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r3,888(r27)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r27.u32 + 888);
	// lwz r4,2112(r28)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r28.u32 + 2112);
	// bl 0x829c1148
	ctx.lr = 0x825B6334;
	sub_829C1148(ctx, base);
	// stw r30,2112(r28)
	PPC_STORE_U32(ctx.r28.u32 + 2112, ctx.r30.u32);
loc_825B6338:
	// lwz r11,2116(r28)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r28.u32 + 2116);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b635c
	if (ctx.cr6.eq) goto loc_825B635C;
	// stw r30,1716(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1716, ctx.r30.u32);
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r4,2116(r28)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r28.u32 + 2116);
	// lwz r3,888(r27)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r27.u32 + 888);
	// bl 0x829c1148
	ctx.lr = 0x825B6358;
	sub_829C1148(ctx, base);
	// stw r30,2116(r28)
	PPC_STORE_U32(ctx.r28.u32 + 2116, ctx.r30.u32);
loc_825B635C:
	// addi r31,r28,2128
	ctx.r31.s64 = ctx.r28.s64 + 2128;
	// li r29,2
	ctx.r29.s64 = 2;
loc_825B6364:
	// lwz r11,0(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6388
	if (ctx.cr6.eq) goto loc_825B6388;
	// stw r30,1716(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1716, ctx.r30.u32);
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r4,0(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// lwz r3,888(r27)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r27.u32 + 888);
	// bl 0x829c1148
	ctx.lr = 0x825B6384;
	sub_829C1148(ctx, base);
	// stw r30,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r30.u32);
loc_825B6388:
	// addic. r29,r29,-1
	ctx.xer.ca = ctx.r29.u32 > 0;
	ctx.r29.s64 = ctx.r29.s64 + -1;
	ctx.cr0.compare<int32_t>(ctx.r29.s32, 0, ctx.xer);
	// addi r31,r31,4
	ctx.r31.s64 = ctx.r31.s64 + 4;
	// bne 0x825b6364
	if (!ctx.cr0.eq) goto loc_825B6364;
loc_825B6394:
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// lfd f31,-64(r1)
	ctx.fpscr.disableFlushMode();
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -64);
	// b 0x82ae3510
	__restgprlr_26(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B63A0"))) PPC_WEAK_FUNC(sub_825B63A0);
PPC_FUNC_IMPL(__imp__sub_825B63A0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34b8
	ctx.lr = 0x825B63A8;
	__savegprlr_24(ctx, base);
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r31,0
	ctx.r31.s64 = 0;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// stw r31,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r31.u32);
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// mr r4,r7
	ctx.r4.u64 = ctx.r7.u64;
	// mr r25,r3
	ctx.r25.u64 = ctx.r3.u64;
	// mr r26,r6
	ctx.r26.u64 = ctx.r6.u64;
	// mr r24,r8
	ctx.r24.u64 = ctx.r8.u64;
	// mr r28,r9
	ctx.r28.u64 = ctx.r9.u64;
	// mr r27,r10
	ctx.r27.u64 = ctx.r10.u64;
	// bl 0x82d70c20
	ctx.lr = 0x825B63DC;
	sub_82D70C20(ctx, base);
	// rlwinm r11,r29,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 1) & 0xFFFFFFFE;
	// lwz r9,80(r1)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	// mr r5,r24
	ctx.r5.u64 = ctx.r24.u64;
	// add r11,r29,r11
	ctx.r11.u64 = ctx.r29.u64 + ctx.r11.u64;
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// add r29,r11,r26
	ctx.r29.u64 = ctx.r11.u64 + ctx.r26.u64;
	// rlwinm r10,r29,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 2) & 0xFFFFFFFC;
	// stwx r9,r10,r30
	PPC_STORE_U32(ctx.r10.u32 + ctx.r30.u32, ctx.r9.u32);
	// bl 0x82d7b160
	ctx.lr = 0x825B6408;
	sub_82D7B160(ctx, base);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x82d661d0
	ctx.lr = 0x825B6410;
	sub_82D661D0(ctx, base);
	// clrlwi r8,r3,24
	ctx.r8.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x825b648c
	if (ctx.cr6.eq) goto loc_825B648C;
	// rlwinm r11,r29,1,0,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r29.u32 | (ctx.r29.u64 << 32), 1) & 0xFFFFFFFE;
	// add r11,r29,r11
	ctx.r11.u64 = ctx.r29.u64 + ctx.r11.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r26,r11,42
	ctx.r26.s64 = ctx.r11.s64 + 42;
loc_825B642C:
	// addi r11,r29,3
	ctx.r11.s64 = ctx.r29.s64 + 3;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r10,r11,r31
	ctx.r10.u64 = ctx.r11.u64 + ctx.r31.u64;
	// rlwinm r11,r10,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// add r5,r11,r30
	ctx.r5.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x82d70d48
	ctx.lr = 0x825B6454;
	sub_82D70D48(ctx, base);
	// add r9,r26,r31
	ctx.r9.u64 = ctx.r26.u64 + ctx.r31.u64;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// rlwinm r11,r9,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// add r5,r11,r30
	ctx.r5.u64 = ctx.r11.u64 + ctx.r30.u64;
	// bl 0x82d70d48
	ctx.lr = 0x825B646C;
	sub_82D70D48(ctx, base);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// addi r31,r31,1
	ctx.r31.s64 = ctx.r31.s64 + 1;
	// bl 0x82d76058
	ctx.lr = 0x825B6478;
	sub_82D76058(ctx, base);
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x82d661d0
	ctx.lr = 0x825B6480;
	sub_82D661D0(ctx, base);
	// clrlwi r8,r3,24
	ctx.r8.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
	// bne cr6,0x825b642c
	if (!ctx.cr6.eq) goto loc_825B642C;
loc_825B648C:
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// bl 0x82412048
	ctx.lr = 0x825B6494;
	sub_82412048(ctx, base);
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
	// b 0x82ae3508
	__restgprlr_24(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B649C"))) PPC_WEAK_FUNC(sub_825B649C);
PPC_FUNC_IMPL(__imp__sub_825B649C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B64A0"))) PPC_WEAK_FUNC(sub_825B64A0);
PPC_FUNC_IMPL(__imp__sub_825B64A0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34b4
	ctx.lr = 0x825B64A8;
	__savegprlr_23(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// mr r24,r4
	ctx.r24.u64 = ctx.r4.u64;
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// mr r26,r6
	ctx.r26.u64 = ctx.r6.u64;
	// li r23,0
	ctx.r23.s64 = 0;
	// li r30,0
	ctx.r30.s64 = 0;
	// li r29,0
	ctx.r29.s64 = 0;
	// mr r3,r5
	ctx.r3.u64 = ctx.r5.u64;
	// cmplwi cr6,r5,0
	ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x825b64dc
	if (!ctx.cr6.eq) goto loc_825B64DC;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82ae3504
	__restgprlr_23(ctx, base);
	return;
loc_825B64DC:
	// cmplwi cr6,r26,0
	ctx.cr6.compare<uint32_t>(ctx.r26.u32, 0, ctx.xer);
	// beq cr6,0x825b6544
	if (ctx.cr6.eq) goto loc_825B6544;
	// mr r28,r31
	ctx.r28.u64 = ctx.r31.u64;
	// addi r27,r11,-4
	ctx.r27.s64 = ctx.r11.s64 + -4;
	// subfic r25,r31,1
	ctx.xer.ca = ctx.r31.u32 <= 1;
	ctx.r25.s64 = 1 - ctx.r31.s64;
loc_825B64F0:
	// lbz r11,0(r28)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r28.u32 + 0);
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x825b6544
	if (ctx.cr6.eq) goto loc_825B6544;
	// cmplw cr6,r29,r24
	ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r24.u32, ctx.xer);
	// bge cr6,0x825b6548
	if (!ctx.cr6.lt) goto loc_825B6548;
	// cmpwi cr6,r11,32
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 32, ctx.xer);
	// beq cr6,0x825b651c
	if (ctx.cr6.eq) goto loc_825B651C;
	// add r11,r25,r28
	ctx.r11.u64 = ctx.r25.u64 + ctx.r28.u64;
	// cmplw cr6,r11,r26
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r26.u32, ctx.xer);
	// bne cr6,0x825b6534
	if (!ctx.cr6.eq) goto loc_825B6534;
loc_825B651C:
	// bl 0x82ae5b30
	ctx.lr = 0x825B6520;
	sub_82AE5B30(ctx, base);
	// add r11,r30,r31
	ctx.r11.u64 = ctx.r30.u64 + ctx.r31.u64;
	// frsp f0,f1
	ctx.fpscr.disableFlushMode();
	ctx.f0.f64 = double(float(ctx.f1.f64));
	// stfsu f0,4(r27)
	temp.f32 = float(ctx.f0.f64);
	ea = 4 + ctx.r27.u32;
	PPC_STORE_U32(ea, temp.u32);
	ctx.r27.u32 = ea;
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// addi r29,r29,1
	ctx.r29.s64 = ctx.r29.s64 + 1;
loc_825B6534:
	// addi r30,r30,1
	ctx.r30.s64 = ctx.r30.s64 + 1;
	// addi r28,r28,1
	ctx.r28.s64 = ctx.r28.s64 + 1;
	// cmplw cr6,r30,r26
	ctx.cr6.compare<uint32_t>(ctx.r30.u32, ctx.r26.u32, ctx.xer);
	// blt cr6,0x825b64f0
	if (ctx.cr6.lt) goto loc_825B64F0;
loc_825B6544:
	// cmplw cr6,r29,r24
	ctx.cr6.compare<uint32_t>(ctx.r29.u32, ctx.r24.u32, ctx.xer);
loc_825B6548:
	// bne cr6,0x825b6550
	if (!ctx.cr6.eq) goto loc_825B6550;
	// li r23,1
	ctx.r23.s64 = 1;
loc_825B6550:
	// mr r3,r23
	ctx.r3.u64 = ctx.r23.u64;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82ae3504
	__restgprlr_23(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B655C"))) PPC_WEAK_FUNC(sub_825B655C);
PPC_FUNC_IMPL(__imp__sub_825B655C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6560"))) PPC_WEAK_FUNC(sub_825B6560);
PPC_FUNC_IMPL(__imp__sub_825B6560) {
	PPC_FUNC_PROLOGUE();
	// clrlwi r11,r4,24
	ctx.r11.u64 = ctx.r4.u32 & 0xFF;
	// stb r4,1598(r3)
	PPC_STORE_U8(ctx.r3.u32 + 1598, ctx.r4.u8);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
	// stb r11,1595(r3)
	PPC_STORE_U8(ctx.r3.u32 + 1595, ctx.r11.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6578"))) PPC_WEAK_FUNC(sub_825B6578);
PPC_FUNC_IMPL(__imp__sub_825B6578) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-32249
	ctx.r9.s64 = -2113470464;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// li r11,0
	ctx.r11.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// stb r11,1560(r3)
	PPC_STORE_U8(ctx.r3.u32 + 1560, ctx.r11.u8);
	// li r3,0
	ctx.r3.s64 = 0;
	// lfd f0,-328(r9)
	ctx.fpscr.disableFlushMode();
	ctx.f0.u64 = PPC_LOAD_U64(ctx.r9.u32 + -328);
	// stfd f0,1568(r10)
	PPC_STORE_U64(ctx.r10.u32 + 1568, ctx.f0.u64);
	// stb r11,1561(r10)
	PPC_STORE_U8(ctx.r10.u32 + 1561, ctx.r11.u8);
	// stb r11,1562(r10)
	PPC_STORE_U8(ctx.r10.u32 + 1562, ctx.r11.u8);
	// stb r11,1595(r10)
	PPC_STORE_U8(ctx.r10.u32 + 1595, ctx.r11.u8);
	// stb r11,1596(r10)
	PPC_STORE_U8(ctx.r10.u32 + 1596, ctx.r11.u8);
	// stb r11,1597(r10)
	PPC_STORE_U8(ctx.r10.u32 + 1597, ctx.r11.u8);
	// stw r11,132(r10)
	PPC_STORE_U32(ctx.r10.u32 + 132, ctx.r11.u32);
	// stw r11,136(r10)
	PPC_STORE_U32(ctx.r10.u32 + 136, ctx.r11.u32);
	// stw r11,140(r10)
	PPC_STORE_U32(ctx.r10.u32 + 140, ctx.r11.u32);
	// stw r11,144(r10)
	PPC_STORE_U32(ctx.r10.u32 + 144, ctx.r11.u32);
	// stw r11,148(r10)
	PPC_STORE_U32(ctx.r10.u32 + 148, ctx.r11.u32);
	// stw r11,152(r10)
	PPC_STORE_U32(ctx.r10.u32 + 152, ctx.r11.u32);
	// stb r8,156(r10)
	PPC_STORE_U8(ctx.r10.u32 + 156, ctx.r8.u8);
	// stb r11,157(r10)
	PPC_STORE_U8(ctx.r10.u32 + 157, ctx.r11.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B65D0"))) PPC_WEAK_FUNC(sub_825B65D0);
PPC_FUNC_IMPL(__imp__sub_825B65D0) {
	PPC_FUNC_PROLOGUE();
	// li r11,0
	ctx.r11.s64 = 0;
	// stb r11,1595(r3)
	PPC_STORE_U8(ctx.r3.u32 + 1595, ctx.r11.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B65DC"))) PPC_WEAK_FUNC(sub_825B65DC);
PPC_FUNC_IMPL(__imp__sub_825B65DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B65E0"))) PPC_WEAK_FUNC(sub_825B65E0);
PPC_FUNC_IMPL(__imp__sub_825B65E0) {
	PPC_FUNC_PROLOGUE();
	// lbz r11,1576(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 1576);
	// cntlzw r10,r11
	ctx.r10.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r10,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B65F0"))) PPC_WEAK_FUNC(sub_825B65F0);
PPC_FUNC_IMPL(__imp__sub_825B65F0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34b8
	ctx.lr = 0x825B65F8;
	__savegprlr_24(ctx, base);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,0(r6)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r6.u32 + 0);
	// mr r25,r9
	ctx.r25.u64 = ctx.r9.u64;
	// lis r10,-32252
	ctx.r10.s64 = -2113667072;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// mr r3,r6
	ctx.r3.u64 = ctx.r6.u64;
	// lwz r9,0(r11)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// addi r4,r10,6848
	ctx.r4.s64 = ctx.r10.s64 + 6848;
	// mr r29,r5
	ctx.r29.u64 = ctx.r5.u64;
	// mr r28,r6
	ctx.r28.u64 = ctx.r6.u64;
	// mr r27,r7
	ctx.r27.u64 = ctx.r7.u64;
	// mr r26,r8
	ctx.r26.u64 = ctx.r8.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825B6634;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r8,0(r28)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r28.u32 + 0);
	// lis r7,-32250
	ctx.r7.s64 = -2113536000;
	// mr r24,r3
	ctx.r24.u64 = ctx.r3.u64;
	// addi r4,r7,-20680
	ctx.r4.s64 = ctx.r7.s64 + -20680;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// lwz r6,0(r8)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r8.u32 + 0);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x825B6654;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r6,r3
	ctx.r6.u64 = ctx.r3.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r7,r24
	ctx.r7.u64 = ctx.r24.u64;
	// mr r8,r27
	ctx.r8.u64 = ctx.r27.u64;
	// mr r9,r25
	ctx.r9.u64 = ctx.r25.u64;
	// bl 0x82ad60b8
	ctx.lr = 0x825B6674;
	sub_82AD60B8(ctx, base);
	// lis r5,-32256
	ctx.r5.s64 = -2113929216;
	// lbz r9,18212(r31)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r31.u32 + 18212);
	// lis r4,-32249
	ctx.r4.s64 = -2113470464;
	// lbz r8,18224(r31)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r31.u32 + 18224);
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r3,r4,376
	ctx.r3.s64 = ctx.r4.s64 + 376;
	// stw r28,18112(r31)
	PPC_STORE_U32(ctx.r31.u32 + 18112, ctx.r28.u32);
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r26,18116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 18116, ctx.r26.u32);
	// clrlwi r7,r9,25
	ctx.r7.u64 = ctx.r9.u32 & 0x7F;
	// lfs f0,9884(r5)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r5.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// clrlwi r6,r8,25
	ctx.r6.u64 = ctx.r8.u32 & 0x7F;
	// stw r3,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r3.u32);
	// stfs f0,18228(r31)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r31.u32 + 18228, temp.u32);
	// stw r11,18184(r31)
	PPC_STORE_U32(ctx.r31.u32 + 18184, ctx.r11.u32);
	// stw r10,18208(r31)
	PPC_STORE_U32(ctx.r31.u32 + 18208, ctx.r10.u32);
	// addi r3,r31,18120
	ctx.r3.s64 = ctx.r31.s64 + 18120;
	// stw r11,18216(r31)
	PPC_STORE_U32(ctx.r31.u32 + 18216, ctx.r11.u32);
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// stw r11,18220(r31)
	PPC_STORE_U32(ctx.r31.u32 + 18220, ctx.r11.u32);
	// li r4,64
	ctx.r4.s64 = 64;
	// stb r11,18225(r31)
	PPC_STORE_U8(ctx.r31.u32 + 18225, ctx.r11.u8);
	// stw r11,18232(r31)
	PPC_STORE_U32(ctx.r31.u32 + 18232, ctx.r11.u32);
	// stb r7,18212(r31)
	PPC_STORE_U8(ctx.r31.u32 + 18212, ctx.r7.u8);
	// stb r6,18224(r31)
	PPC_STORE_U8(ctx.r31.u32 + 18224, ctx.r6.u8);
	// bl 0x82bbd6f8
	ctx.lr = 0x825B66DC;
	sub_82BBD6F8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// b 0x82ae3508
	__restgprlr_24(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B66E8"))) PPC_WEAK_FUNC(sub_825B66E8);
PPC_FUNC_IMPL(__imp__sub_825B66E8) {
	PPC_FUNC_PROLOGUE();
	// stw r4,18028(r3)
	PPC_STORE_U32(ctx.r3.u32 + 18028, ctx.r4.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B66F0"))) PPC_WEAK_FUNC(sub_825B66F0);
PPC_FUNC_IMPL(__imp__sub_825B66F0) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,18028(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18028);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B66F8"))) PPC_WEAK_FUNC(sub_825B66F8);
PPC_FUNC_IMPL(__imp__sub_825B66F8) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,18220(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18220);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6700"))) PPC_WEAK_FUNC(sub_825B6700);
PPC_FUNC_IMPL(__imp__sub_825B6700) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x825b6714
	if (!ctx.cr6.eq) goto loc_825B6714;
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_825B6714:
	// ld r11,64(r11)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// rldicl r10,r11,11,53
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u64, 11) & 0x7FF;
	// clrlwi r3,r10,31
	ctx.r3.u64 = ctx.r10.u32 & 0x1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6724"))) PPC_WEAK_FUNC(sub_825B6724);
PPC_FUNC_IMPL(__imp__sub_825B6724) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6728"))) PPC_WEAK_FUNC(sub_825B6728);
PPC_FUNC_IMPL(__imp__sub_825B6728) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6744
	if (ctx.cr6.eq) goto loc_825B6744;
	// ld r11,64(r11)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// rldicl r10,r11,39,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u64, 39) & 0x7FFFFFFFFF;
	// clrlwi r3,r10,31
	ctx.r3.u64 = ctx.r10.u32 & 0x1;
	// blr 
	return;
loc_825B6744:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B674C"))) PPC_WEAK_FUNC(sub_825B674C);
PPC_FUNC_IMPL(__imp__sub_825B674C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6750"))) PPC_WEAK_FUNC(sub_825B6750);
PPC_FUNC_IMPL(__imp__sub_825B6750) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lis r12,-513
	ctx.r12.s64 = -33619968;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// clrldi r9,r4,56
	ctx.r9.u64 = ctx.r4.u64 & 0xFF;
	// ori r12,r12,65535
	ctx.r12.u64 = ctx.r12.u64 | 65535;
	// clrlwi r8,r4,24
	ctx.r8.u64 = ctx.r4.u32 & 0xFF;
	// and r7,r10,r12
	ctx.r7.u64 = ctx.r10.u64 & ctx.r12.u64;
	// cmplwi cr6,r8,0
	ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
	// rldimi r7,r9,25,38
	ctx.r7.u64 = (__builtin_rotateleft64(ctx.r9.u64, 25) & 0x2000000) | (ctx.r7.u64 & 0xFFFFFFFFFDFFFFFF);
	// std r7,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r7.u64);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r10,18184(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// lwz r11,0(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 0);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// stw r9,4(r10)
	PPC_STORE_U32(ctx.r10.u32 + 4, ctx.r9.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6798"))) PPC_WEAK_FUNC(sub_825B6798);
PPC_FUNC_IMPL(__imp__sub_825B6798) {
	PPC_FUNC_PROLOGUE();
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,18184(r3)
	PPC_STORE_U32(ctx.r3.u32 + 18184, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B67A4"))) PPC_WEAK_FUNC(sub_825B67A4);
PPC_FUNC_IMPL(__imp__sub_825B67A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B67A8"))) PPC_WEAK_FUNC(sub_825B67A8);
PPC_FUNC_IMPL(__imp__sub_825B67A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// li r12,-32
	ctx.r12.s64 = -32;
	// stvx128 v127,r1,r12
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r1.u32 + ctx.r12.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r11,0
	ctx.r11.s64 = 0;
	// vor128 v127,v1,v1
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_load_si128((simde__m128i*)ctx.v1.u8));
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// lvsl v0,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_load_si128((simde__m128i*)&VectorShiftTableL[(temp.u32 & 0xF) * 16]));
	// vperm128 v63,v127,v127,v0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lfs f1,80(r1)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f1.f64 = double(temp.f32);
	// bl 0x82ae3e00
	ctx.lr = 0x825B67DC;
	sub_82AE3E00(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x825b6854
	if (!ctx.cr6.eq) goto loc_825B6854;
	// li r11,4
	ctx.r11.s64 = 4;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// lvsl v0,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_load_si128((simde__m128i*)&VectorShiftTableL[(temp.u32 & 0xF) * 16]));
	// vperm128 v62,v127,v127,v0
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// stvx128 v62,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lfs f1,80(r1)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f1.f64 = double(temp.f32);
	// bl 0x82ae3e00
	ctx.lr = 0x825B6800;
	sub_82AE3E00(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x825b6854
	if (!ctx.cr6.eq) goto loc_825B6854;
	// li r11,8
	ctx.r11.s64 = 8;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// lvsl v0,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_load_si128((simde__m128i*)&VectorShiftTableL[(temp.u32 & 0xF) * 16]));
	// vperm128 v61,v127,v127,v0
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// stvx128 v61,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lfs f1,80(r1)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f1.f64 = double(temp.f32);
	// bl 0x82ae3e00
	ctx.lr = 0x825B6824;
	sub_82AE3E00(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x825b6854
	if (!ctx.cr6.eq) goto loc_825B6854;
	// li r11,12
	ctx.r11.s64 = 12;
	// addi r10,r1,80
	ctx.r10.s64 = ctx.r1.s64 + 80;
	// lvsl v0,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_load_si128((simde__m128i*)&VectorShiftTableL[(temp.u32 & 0xF) * 16]));
	// vperm128 v60,v127,v127,v0
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)ctx.v127.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// stvx128 v60,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lfs f1,80(r1)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f1.f64 = double(temp.f32);
	// bl 0x82ae3e00
	ctx.lr = 0x825B6848;
	sub_82AE3E00(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// li r11,0
	ctx.r11.s64 = 0;
	// beq cr6,0x825b6858
	if (ctx.cr6.eq) goto loc_825B6858;
loc_825B6854:
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B6858:
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// li r0,-32
	ctx.r0.s64 = -32;
	// lvx128 v127,r1,r0
	simde_mm_store_si128((simde__m128i*)ctx.v127.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r1.u32 + ctx.r0.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6874"))) PPC_WEAK_FUNC(sub_825B6874);
PPC_FUNC_IMPL(__imp__sub_825B6874) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6878"))) PPC_WEAK_FUNC(sub_825B6878);
PPC_FUNC_IMPL(__imp__sub_825B6878) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// rotlwi r11,r11,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// lis r12,-513
	ctx.r12.s64 = -33619968;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// ori r12,r12,65535
	ctx.r12.u64 = ctx.r12.u64 | 65535;
	// li r9,0
	ctx.r9.s64 = 0;
	// ld r8,64(r11)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// and r7,r8,r12
	ctx.r7.u64 = ctx.r8.u64 & ctx.r12.u64;
	// lfs f0,9884(r10)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// li r12,1
	ctx.r12.s64 = 1;
	// std r7,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r7.u64);
	// lwz r6,18184(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,47,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 47) & 0xFFFFFFFFFFFFFFFF;
	// ld r5,64(r6)
	ctx.r5.u64 = PPC_LOAD_U64(ctx.r6.u32 + 64);
	// or r4,r5,r12
	ctx.r4.u64 = ctx.r5.u64 | ctx.r12.u64;
	// std r4,64(r6)
	PPC_STORE_U64(ctx.r6.u32 + 64, ctx.r4.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,61,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 61) & 0xFFFFFFFFFFFFFFFF;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// clrldi r8,r10,1
	ctx.r8.u64 = ctx.r10.u64 & 0x7FFFFFFFFFFFFFFF;
	// std r8,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r8.u64);
	// lwz r7,18184(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// ld r6,64(r7)
	ctx.r6.u64 = PPC_LOAD_U64(ctx.r7.u32 + 64);
	// and r5,r6,r12
	ctx.r5.u64 = ctx.r6.u64 & ctx.r12.u64;
	// std r5,64(r7)
	PPC_STORE_U64(ctx.r7.u32 + 64, ctx.r5.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r4,18184(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,56,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 56) & 0xFFFFFFFFFFFFFFFF;
	// ld r11,64(r4)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r4.u32 + 64);
	// and r10,r11,r12
	ctx.r10.u64 = ctx.r11.u64 & ctx.r12.u64;
	// std r10,64(r4)
	PPC_STORE_U64(ctx.r4.u32 + 64, ctx.r10.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r8,18184(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,40,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 40) & 0xFFFFFFFFFFFFFFFF;
	// ld r7,64(r8)
	ctx.r7.u64 = PPC_LOAD_U64(ctx.r8.u32 + 64);
	// and r6,r7,r12
	ctx.r6.u64 = ctx.r7.u64 & ctx.r12.u64;
	// std r6,64(r8)
	PPC_STORE_U64(ctx.r8.u32 + 64, ctx.r6.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r5,18184(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,41,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 41) & 0xFFFFFFFFFFFFFFFF;
	// ld r4,64(r5)
	ctx.r4.u64 = PPC_LOAD_U64(ctx.r5.u32 + 64);
	// and r11,r4,r12
	ctx.r11.u64 = ctx.r4.u64 & ctx.r12.u64;
	// std r11,64(r5)
	PPC_STORE_U64(ctx.r5.u32 + 64, ctx.r11.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r10,18184(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,59,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 59) & 0xFFFFFFFFFFFFFFFF;
	// ld r8,64(r10)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r10.u32 + 64);
	// and r7,r8,r12
	ctx.r7.u64 = ctx.r8.u64 & ctx.r12.u64;
	// std r7,64(r10)
	PPC_STORE_U64(ctx.r10.u32 + 64, ctx.r7.u64);
	// lis r12,-16385
	ctx.r12.s64 = -1073807360;
	// lwz r6,18184(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// ori r12,r12,65535
	ctx.r12.u64 = ctx.r12.u64 | 65535;
	// ld r5,64(r6)
	ctx.r5.u64 = PPC_LOAD_U64(ctx.r6.u32 + 64);
	// and r4,r5,r12
	ctx.r4.u64 = ctx.r5.u64 & ctx.r12.u64;
	// std r4,64(r6)
	PPC_STORE_U64(ctx.r6.u32 + 64, ctx.r4.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,60,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 60) & 0xFFFFFFFFFFFFFFFF;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// and r8,r10,r12
	ctx.r8.u64 = ctx.r10.u64 & ctx.r12.u64;
	// std r8,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r8.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r7,18184(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,49,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 49) & 0xFFFFFFFFFFFFFFFF;
	// ld r6,64(r7)
	ctx.r6.u64 = PPC_LOAD_U64(ctx.r7.u32 + 64);
	// and r5,r6,r12
	ctx.r5.u64 = ctx.r6.u64 & ctx.r12.u64;
	// std r5,64(r7)
	PPC_STORE_U64(ctx.r7.u32 + 64, ctx.r5.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r4,18184(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,48,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 48) & 0xFFFFFFFFFFFFFFFF;
	// ld r11,64(r4)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r4.u32 + 64);
	// and r10,r11,r12
	ctx.r10.u64 = ctx.r11.u64 & ctx.r12.u64;
	// std r10,64(r4)
	PPC_STORE_U64(ctx.r4.u32 + 64, ctx.r10.u64);
	// lwz r8,18184(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// stfs f0,28(r8)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r8.u32 + 28, temp.u32);
	// lwz r7,18184(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// stb r9,60(r7)
	PPC_STORE_U8(ctx.r7.u32 + 60, ctx.r9.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B69BC"))) PPC_WEAK_FUNC(sub_825B69BC);
PPC_FUNC_IMPL(__imp__sub_825B69BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B69C0"))) PPC_WEAK_FUNC(sub_825B69C0);
PPC_FUNC_IMPL(__imp__sub_825B69C0) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// rotlwi r11,r11,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// li r12,-2
	ctx.r12.s64 = -2;
	// rldicr r12,r12,47,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 47) & 0xFFFFFFFFFFFFFFFF;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// and r9,r10,r12
	ctx.r9.u64 = ctx.r10.u64 & ctx.r12.u64;
	// li r12,1
	ctx.r12.s64 = 1;
	// std r9,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r9.u64);
	// lwz r8,18184(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,63,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 63) & 0xFFFFFFFFFFFFFFFF;
	// ld r7,64(r8)
	ctx.r7.u64 = PPC_LOAD_U64(ctx.r8.u32 + 64);
	// or r6,r7,r12
	ctx.r6.u64 = ctx.r7.u64 | ctx.r12.u64;
	// std r6,64(r8)
	PPC_STORE_U64(ctx.r8.u32 + 64, ctx.r6.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r5,18184(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,61,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 61) & 0xFFFFFFFFFFFFFFFF;
	// ld r4,64(r5)
	ctx.r4.u64 = PPC_LOAD_U64(ctx.r5.u32 + 64);
	// and r11,r4,r12
	ctx.r11.u64 = ctx.r4.u64 & ctx.r12.u64;
	// std r11,64(r5)
	PPC_STORE_U64(ctx.r5.u32 + 64, ctx.r11.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r10,18184(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,56,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 56) & 0xFFFFFFFFFFFFFFFF;
	// ld r9,64(r10)
	ctx.r9.u64 = PPC_LOAD_U64(ctx.r10.u32 + 64);
	// and r8,r9,r12
	ctx.r8.u64 = ctx.r9.u64 & ctx.r12.u64;
	// std r8,64(r10)
	PPC_STORE_U64(ctx.r10.u32 + 64, ctx.r8.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r7,18184(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,40,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 40) & 0xFFFFFFFFFFFFFFFF;
	// ld r6,64(r7)
	ctx.r6.u64 = PPC_LOAD_U64(ctx.r7.u32 + 64);
	// and r5,r6,r12
	ctx.r5.u64 = ctx.r6.u64 & ctx.r12.u64;
	// std r5,64(r7)
	PPC_STORE_U64(ctx.r7.u32 + 64, ctx.r5.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r4,18184(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,41,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 41) & 0xFFFFFFFFFFFFFFFF;
	// ld r11,64(r4)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r4.u32 + 64);
	// and r10,r11,r12
	ctx.r10.u64 = ctx.r11.u64 & ctx.r12.u64;
	// std r10,64(r4)
	PPC_STORE_U64(ctx.r4.u32 + 64, ctx.r10.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r9,18184(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,60,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 60) & 0xFFFFFFFFFFFFFFFF;
	// ld r8,64(r9)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r9.u32 + 64);
	// and r7,r8,r12
	ctx.r7.u64 = ctx.r8.u64 & ctx.r12.u64;
	// std r7,64(r9)
	PPC_STORE_U64(ctx.r9.u32 + 64, ctx.r7.u64);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6A78"))) PPC_WEAK_FUNC(sub_825B6A78);
PPC_FUNC_IMPL(__imp__sub_825B6A78) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6b30
	if (ctx.cr6.eq) goto loc_825B6B30;
	// rotlwi r11,r11,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// li r12,-2
	ctx.r12.s64 = -2;
	// li r10,-1
	ctx.r10.s64 = -1;
	// rldicr r12,r12,47,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 47) & 0xFFFFFFFFFFFFFFFF;
	// ld r9,64(r11)
	ctx.r9.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// and r8,r9,r12
	ctx.r8.u64 = ctx.r9.u64 & ctx.r12.u64;
	// li r12,-2
	ctx.r12.s64 = -2;
	// std r8,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r8.u64);
	// lwz r7,18184(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,61,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 61) & 0xFFFFFFFFFFFFFFFF;
	// ld r6,64(r7)
	ctx.r6.u64 = PPC_LOAD_U64(ctx.r7.u32 + 64);
	// clrldi r5,r6,1
	ctx.r5.u64 = ctx.r6.u64 & 0x7FFFFFFFFFFFFFFF;
	// std r5,64(r7)
	PPC_STORE_U64(ctx.r7.u32 + 64, ctx.r5.u64);
	// lwz r4,18184(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// ld r11,64(r4)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r4.u32 + 64);
	// and r9,r11,r12
	ctx.r9.u64 = ctx.r11.u64 & ctx.r12.u64;
	// std r9,64(r4)
	PPC_STORE_U64(ctx.r4.u32 + 64, ctx.r9.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r8,18184(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,56,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 56) & 0xFFFFFFFFFFFFFFFF;
	// ld r7,64(r8)
	ctx.r7.u64 = PPC_LOAD_U64(ctx.r8.u32 + 64);
	// and r6,r7,r12
	ctx.r6.u64 = ctx.r7.u64 & ctx.r12.u64;
	// std r6,64(r8)
	PPC_STORE_U64(ctx.r8.u32 + 64, ctx.r6.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r5,18184(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,40,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 40) & 0xFFFFFFFFFFFFFFFF;
	// ld r4,64(r5)
	ctx.r4.u64 = PPC_LOAD_U64(ctx.r5.u32 + 64);
	// and r11,r4,r12
	ctx.r11.u64 = ctx.r4.u64 & ctx.r12.u64;
	// std r11,64(r5)
	PPC_STORE_U64(ctx.r5.u32 + 64, ctx.r11.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r9,18184(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,41,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 41) & 0xFFFFFFFFFFFFFFFF;
	// ld r8,64(r9)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r9.u32 + 64);
	// and r7,r8,r12
	ctx.r7.u64 = ctx.r8.u64 & ctx.r12.u64;
	// std r7,64(r9)
	PPC_STORE_U64(ctx.r9.u32 + 64, ctx.r7.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r6,18184(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,60,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 60) & 0xFFFFFFFFFFFFFFFF;
	// ld r5,64(r6)
	ctx.r5.u64 = PPC_LOAD_U64(ctx.r6.u32 + 64);
	// and r4,r5,r12
	ctx.r4.u64 = ctx.r5.u64 & ctx.r12.u64;
	// std r4,64(r6)
	PPC_STORE_U64(ctx.r6.u32 + 64, ctx.r4.u64);
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// stw r10,4(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4, ctx.r10.u32);
loc_825B6B30:
	// lwz r11,17740(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 17740);
	// li r10,7
	ctx.r10.s64 = 7;
	// stw r10,4872(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4872, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6B40"))) PPC_WEAK_FUNC(sub_825B6B40);
PPC_FUNC_IMPL(__imp__sub_825B6B40) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6c34
	if (ctx.cr6.eq) goto loc_825B6C34;
	// rotlwi r11,r11,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// li r12,-2
	ctx.r12.s64 = -2;
	// rldicr r12,r12,47,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 47) & 0xFFFFFFFFFFFFFFFF;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// and r9,r10,r12
	ctx.r9.u64 = ctx.r10.u64 & ctx.r12.u64;
	// li r12,-2
	ctx.r12.s64 = -2;
	// std r9,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r9.u64);
	// lwz r8,18184(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,61,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 61) & 0xFFFFFFFFFFFFFFFF;
	// ld r7,64(r8)
	ctx.r7.u64 = PPC_LOAD_U64(ctx.r8.u32 + 64);
	// clrldi r6,r7,1
	ctx.r6.u64 = ctx.r7.u64 & 0x7FFFFFFFFFFFFFFF;
	// std r6,64(r8)
	PPC_STORE_U64(ctx.r8.u32 + 64, ctx.r6.u64);
	// lwz r5,18184(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// ld r4,64(r5)
	ctx.r4.u64 = PPC_LOAD_U64(ctx.r5.u32 + 64);
	// and r11,r4,r12
	ctx.r11.u64 = ctx.r4.u64 & ctx.r12.u64;
	// std r11,64(r5)
	PPC_STORE_U64(ctx.r5.u32 + 64, ctx.r11.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r10,18184(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,56,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 56) & 0xFFFFFFFFFFFFFFFF;
	// ld r9,64(r10)
	ctx.r9.u64 = PPC_LOAD_U64(ctx.r10.u32 + 64);
	// and r8,r9,r12
	ctx.r8.u64 = ctx.r9.u64 & ctx.r12.u64;
	// std r8,64(r10)
	PPC_STORE_U64(ctx.r10.u32 + 64, ctx.r8.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r7,18184(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,40,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 40) & 0xFFFFFFFFFFFFFFFF;
	// ld r6,64(r7)
	ctx.r6.u64 = PPC_LOAD_U64(ctx.r7.u32 + 64);
	// and r5,r6,r12
	ctx.r5.u64 = ctx.r6.u64 & ctx.r12.u64;
	// std r5,64(r7)
	PPC_STORE_U64(ctx.r7.u32 + 64, ctx.r5.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r4,18184(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,41,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 41) & 0xFFFFFFFFFFFFFFFF;
	// ld r11,64(r4)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r4.u32 + 64);
	// and r10,r11,r12
	ctx.r10.u64 = ctx.r11.u64 & ctx.r12.u64;
	// std r10,64(r4)
	PPC_STORE_U64(ctx.r4.u32 + 64, ctx.r10.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r9,18184(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,59,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 59) & 0xFFFFFFFFFFFFFFFF;
	// ld r8,64(r9)
	ctx.r8.u64 = PPC_LOAD_U64(ctx.r9.u32 + 64);
	// and r7,r8,r12
	ctx.r7.u64 = ctx.r8.u64 & ctx.r12.u64;
	// std r7,64(r9)
	PPC_STORE_U64(ctx.r9.u32 + 64, ctx.r7.u64);
	// lis r12,-16385
	ctx.r12.s64 = -1073807360;
	// lwz r6,18184(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// ori r12,r12,65535
	ctx.r12.u64 = ctx.r12.u64 | 65535;
	// ld r5,64(r6)
	ctx.r5.u64 = PPC_LOAD_U64(ctx.r6.u32 + 64);
	// and r4,r5,r12
	ctx.r4.u64 = ctx.r5.u64 & ctx.r12.u64;
	// std r4,64(r6)
	PPC_STORE_U64(ctx.r6.u32 + 64, ctx.r4.u64);
	// li r12,1
	ctx.r12.s64 = 1;
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,54,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 54) & 0xFFFFFFFFFFFFFFFF;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// or r9,r10,r12
	ctx.r9.u64 = ctx.r10.u64 | ctx.r12.u64;
	// std r9,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r9.u64);
	// li r12,-2
	ctx.r12.s64 = -2;
	// lwz r8,18184(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// rldicr r12,r12,60,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 60) & 0xFFFFFFFFFFFFFFFF;
	// ld r7,64(r8)
	ctx.r7.u64 = PPC_LOAD_U64(ctx.r8.u32 + 64);
	// and r6,r7,r12
	ctx.r6.u64 = ctx.r7.u64 & ctx.r12.u64;
	// std r6,64(r8)
	PPC_STORE_U64(ctx.r8.u32 + 64, ctx.r6.u64);
loc_825B6C34:
	// lwz r11,17740(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 17740);
	// li r10,7
	ctx.r10.s64 = 7;
	// stw r10,4872(r11)
	PPC_STORE_U32(ctx.r11.u32 + 4872, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6C44"))) PPC_WEAK_FUNC(sub_825B6C44);
PPC_FUNC_IMPL(__imp__sub_825B6C44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6C48"))) PPC_WEAK_FUNC(sub_825B6C48);
PPC_FUNC_IMPL(__imp__sub_825B6C48) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r12,-2
	ctx.r12.s64 = -2;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// clrldi r9,r4,56
	ctx.r9.u64 = ctx.r4.u64 & 0xFF;
	// rldicr r12,r12,40,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 40) & 0xFFFFFFFFFFFFFFFF;
	// and r8,r10,r12
	ctx.r8.u64 = ctx.r10.u64 & ctx.r12.u64;
	// rldimi r8,r9,40,23
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u64, 40) & 0x10000000000) | (ctx.r8.u64 & 0xFFFFFEFFFFFFFFFF);
	// std r8,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r8.u64);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6C74"))) PPC_WEAK_FUNC(sub_825B6C74);
PPC_FUNC_IMPL(__imp__sub_825B6C74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6C78"))) PPC_WEAK_FUNC(sub_825B6C78);
PPC_FUNC_IMPL(__imp__sub_825B6C78) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r12,-2
	ctx.r12.s64 = -2;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// clrldi r9,r4,56
	ctx.r9.u64 = ctx.r4.u64 & 0xFF;
	// rldicr r12,r12,41,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 41) & 0xFFFFFFFFFFFFFFFF;
	// and r8,r10,r12
	ctx.r8.u64 = ctx.r10.u64 & ctx.r12.u64;
	// rldimi r8,r9,41,22
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u64, 41) & 0x20000000000) | (ctx.r8.u64 & 0xFFFFFDFFFFFFFFFF);
	// std r8,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r8.u64);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6CA4"))) PPC_WEAK_FUNC(sub_825B6CA4);
PPC_FUNC_IMPL(__imp__sub_825B6CA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6CA8"))) PPC_WEAK_FUNC(sub_825B6CA8);
PPC_FUNC_IMPL(__imp__sub_825B6CA8) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r12,-2
	ctx.r12.s64 = -2;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// clrldi r9,r4,56
	ctx.r9.u64 = ctx.r4.u64 & 0xFF;
	// rldicr r12,r12,60,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 60) & 0xFFFFFFFFFFFFFFFF;
	// and r8,r10,r12
	ctx.r8.u64 = ctx.r10.u64 & ctx.r12.u64;
	// rldimi r8,r9,60,3
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u64, 60) & 0x1000000000000000) | (ctx.r8.u64 & 0xEFFFFFFFFFFFFFFF);
	// std r8,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r8.u64);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6CD4"))) PPC_WEAK_FUNC(sub_825B6CD4);
PPC_FUNC_IMPL(__imp__sub_825B6CD4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6CD8"))) PPC_WEAK_FUNC(sub_825B6CD8);
PPC_FUNC_IMPL(__imp__sub_825B6CD8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,72(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 72);
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// mr r6,r4
	ctx.r6.u64 = ctx.r4.u64;
	// addic r10,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r10.s64 = ctx.r11.s64 + -1;
	// li r3,0
	ctx.r3.s64 = 0;
	// subfe r8,r10,r11
	temp.u8 = (~ctx.r10.u32 + ctx.r11.u32 < ~ctx.r10.u32) | (~ctx.r10.u32 + ctx.r11.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r8.u64 = ~ctx.r10.u64 + ctx.r11.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// clrlwi r7,r8,31
	ctx.r7.u64 = ctx.r8.u32 & 0x1;
	// cmpwi cr6,r7,0
	ctx.cr6.compare<int32_t>(ctx.r7.s32, 0, ctx.xer);
	// beq cr6,0x825b6e74
	if (ctx.cr6.eq) goto loc_825B6E74;
	// lwz r11,4488(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 4488);
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// lis r7,-32249
	ctx.r7.s64 = -2113470464;
	// lwz r5,18208(r9)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r9.u32 + 18208);
	// addi r4,r10,496
	ctx.r4.s64 = ctx.r10.s64 + 496;
	// lis r8,-32249
	ctx.r8.s64 = -2113470464;
	// lis r3,-32249
	ctx.r3.s64 = -2113470464;
	// lwz r11,12(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 12);
	// li r10,16
	ctx.r10.s64 = 16;
	// addi r8,r8,464
	ctx.r8.s64 = ctx.r8.s64 + 464;
	// addi r11,r11,364
	ctx.r11.s64 = ctx.r11.s64 + 364;
	// lvx128 v63,r0,r4
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r31,r7,480
	ctx.r31.s64 = ctx.r7.s64 + 480;
	// addi r9,r11,16
	ctx.r9.s64 = ctx.r11.s64 + 16;
	// vspltw128 v62,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v62.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// addi r4,r3,448
	ctx.r4.s64 = ctx.r3.s64 + 448;
	// vspltw128 v60,v63,1
	simde_mm_store_si128((simde__m128i*)ctx.v60.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xAA));
	// lvx128 v61,r0,r8
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r7,r11,32
	ctx.r7.s64 = ctx.r11.s64 + 32;
	// lvrx128 v58,r10,r11
	temp.u32 = ctx.r10.u32 + ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v58.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// addi r8,r11,48
	ctx.r8.s64 = ctx.r11.s64 + 48;
	// lvlx128 v59,r0,r11
	temp.u32 = ctx.r11.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v57,v61,1
	simde_mm_store_si128((simde__m128i*)ctx.v57.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v61.u32), 0xAA));
	// lvrx128 v54,r10,r9
	temp.u32 = ctx.r10.u32 + ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v54.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// vor128 v55,v59,v58
	simde_mm_store_si128((simde__m128i*)ctx.v55.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)ctx.v58.u8)));
	// lvlx128 v56,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v56.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v53,v61,0
	simde_mm_store_si128((simde__m128i*)ctx.v53.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v61.u32), 0xFF));
	// lvx128 v52,r0,r31
	simde_mm_store_si128((simde__m128i*)ctx.v52.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r31.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// vor128 v51,v56,v54
	simde_mm_store_si128((simde__m128i*)ctx.v51.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v56.u8), simde_mm_load_si128((simde__m128i*)ctx.v54.u8)));
	// lvx128 v50,r0,r4
	simde_mm_store_si128((simde__m128i*)ctx.v50.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// vspltw128 v4,v63,2
	simde_mm_store_si128((simde__m128i*)ctx.v4.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0x55));
	// vspltw128 v49,v52,1
	simde_mm_store_si128((simde__m128i*)ctx.v49.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v52.u32), 0xAA));
	// vmulfp128 v5,v55,v62
	ctx.fpscr.enableFlushMode();
	simde_mm_store_ps(ctx.v5.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v55.f32), simde_mm_load_ps(ctx.v62.f32)));
	// vspltw128 v48,v52,0
	simde_mm_store_si128((simde__m128i*)ctx.v48.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v52.u32), 0xFF));
	// vmulfp128 v30,v55,v53
	simde_mm_store_ps(ctx.v30.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v55.f32), simde_mm_load_ps(ctx.v53.f32)));
	// vspltw128 v47,v50,1
	simde_mm_store_si128((simde__m128i*)ctx.v47.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v50.u32), 0xAA));
	// vmulfp128 v3,v51,v60
	simde_mm_store_ps(ctx.v3.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v51.f32), simde_mm_load_ps(ctx.v60.f32)));
	// vspltw128 v46,v50,0
	simde_mm_store_si128((simde__m128i*)ctx.v46.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v50.u32), 0xFF));
	// vmulfp128 v1,v51,v57
	simde_mm_store_ps(ctx.v1.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v51.f32), simde_mm_load_ps(ctx.v57.f32)));
	// vmulfp128 v28,v51,v49
	simde_mm_store_ps(ctx.v28.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v51.f32), simde_mm_load_ps(ctx.v49.f32)));
	// lvrx128 v44,r10,r7
	temp.u32 = ctx.r10.u32 + ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v44.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// vmulfp128 v7,v55,v48
	simde_mm_store_ps(ctx.v7.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v55.f32), simde_mm_load_ps(ctx.v48.f32)));
	// lvlx128 v45,r0,r7
	temp.u32 = ctx.r7.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v45.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vmulfp128 v9,v51,v47
	simde_mm_store_ps(ctx.v9.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v51.f32), simde_mm_load_ps(ctx.v47.f32)));
	// lvrx128 v42,r10,r8
	temp.u32 = ctx.r10.u32 + ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v42.u8, temp.u32 & 0xF ? simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskR[(temp.u32 & 0xF) * 16])) : simde_mm_setzero_si128());
	// vmulfp128 v11,v55,v46
	simde_mm_store_ps(ctx.v11.f32, simde_mm_mul_ps(simde_mm_load_ps(ctx.v55.f32), simde_mm_load_ps(ctx.v46.f32)));
	// lvlx128 v43,r0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v43.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vor128 v0,v45,v44
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v45.u8), simde_mm_load_si128((simde__m128i*)ctx.v44.u8)));
	// vspltw128 v2,v63,3
	simde_mm_store_si128((simde__m128i*)ctx.v2.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0x0));
	// vor128 v13,v43,v42
	simde_mm_store_si128((simde__m128i*)ctx.v13.u8, simde_mm_or_si128(simde_mm_load_si128((simde__m128i*)ctx.v43.u8), simde_mm_load_si128((simde__m128i*)ctx.v42.u8)));
	// vspltw128 v31,v61,3
	simde_mm_store_si128((simde__m128i*)ctx.v31.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v61.u32), 0x0));
	// vspltw128 v29,v61,2
	simde_mm_store_si128((simde__m128i*)ctx.v29.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v61.u32), 0x55));
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// vspltw128 v6,v52,3
	simde_mm_store_si128((simde__m128i*)ctx.v6.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v52.u32), 0x0));
	// addi r11,r1,96
	ctx.r11.s64 = ctx.r1.s64 + 96;
	// vspltw128 v8,v52,2
	simde_mm_store_si128((simde__m128i*)ctx.v8.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v52.u32), 0x55));
	// vmaddfp v5,v0,v4,v5
	simde_mm_store_ps(ctx.v5.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v4.f32)), simde_mm_load_ps(ctx.v5.f32)));
	// vspltw128 v10,v50,3
	simde_mm_store_si128((simde__m128i*)ctx.v10.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v50.u32), 0x0));
	// addi r10,r1,112
	ctx.r10.s64 = ctx.r1.s64 + 112;
	// vspltw128 v12,v50,2
	simde_mm_store_si128((simde__m128i*)ctx.v12.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v50.u32), 0x55));
	// vmaddfp v4,v13,v2,v3
	simde_mm_store_ps(ctx.v4.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v2.f32)), simde_mm_load_ps(ctx.v3.f32)));
	// vmaddfp v3,v13,v31,v1
	simde_mm_store_ps(ctx.v3.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v31.f32)), simde_mm_load_ps(ctx.v1.f32)));
	// addi r9,r1,128
	ctx.r9.s64 = ctx.r1.s64 + 128;
	// vmaddfp v2,v0,v29,v30
	simde_mm_store_ps(ctx.v2.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v29.f32)), simde_mm_load_ps(ctx.v30.f32)));
	// cmpwi cr6,r5,0
	ctx.cr6.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
	// vmaddfp v6,v13,v6,v28
	simde_mm_store_ps(ctx.v6.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v6.f32)), simde_mm_load_ps(ctx.v28.f32)));
	// vmaddfp v8,v0,v8,v7
	simde_mm_store_ps(ctx.v8.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v8.f32)), simde_mm_load_ps(ctx.v7.f32)));
	// vmaddfp v13,v13,v10,v9
	simde_mm_store_ps(ctx.v13.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v13.f32), simde_mm_load_ps(ctx.v10.f32)), simde_mm_load_ps(ctx.v9.f32)));
	// vmaddfp v0,v0,v12,v11
	simde_mm_store_ps(ctx.v0.f32, simde_mm_add_ps(simde_mm_mul_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v12.f32)), simde_mm_load_ps(ctx.v11.f32)));
	// vaddfp128 v41,v5,v4
	simde_mm_store_ps(ctx.v41.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v5.f32), simde_mm_load_ps(ctx.v4.f32)));
	// vaddfp128 v40,v2,v3
	simde_mm_store_ps(ctx.v40.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v2.f32), simde_mm_load_ps(ctx.v3.f32)));
	// vaddfp128 v39,v8,v6
	simde_mm_store_ps(ctx.v39.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v8.f32), simde_mm_load_ps(ctx.v6.f32)));
	// vaddfp128 v38,v0,v13
	simde_mm_store_ps(ctx.v38.f32, simde_mm_add_ps(simde_mm_load_ps(ctx.v0.f32), simde_mm_load_ps(ctx.v13.f32)));
	// stvx128 v41,r0,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v41.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v40,r0,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v40.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v39,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v39.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v38,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v38.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blt cr6,0x825b6e68
	if (ctx.cr6.lt) goto loc_825B6E68;
	// lis r11,-31946
	ctx.r11.s64 = -2093613056;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r11,7120
	ctx.r3.s64 = ctx.r11.s64 + 7120;
	// bl 0x82796a88
	ctx.lr = 0x825B6E54;
	sub_82796A88(ctx, base);
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
loc_825B6E68:
	// addi r11,r6,0
	ctx.r11.s64 = ctx.r6.s64 + 0;
	// cntlzw r10,r11
	ctx.r10.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r10,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
loc_825B6E74:
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6E88"))) PPC_WEAK_FUNC(sub_825B6E88);
PPC_FUNC_IMPL(__imp__sub_825B6E88) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r12,-2
	ctx.r12.s64 = -2;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// clrldi r9,r4,56
	ctx.r9.u64 = ctx.r4.u64 & 0xFF;
	// rldicr r12,r12,53,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 53) & 0xFFFFFFFFFFFFFFFF;
	// and r8,r10,r12
	ctx.r8.u64 = ctx.r10.u64 & ctx.r12.u64;
	// rldimi r8,r9,53,10
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u64, 53) & 0x20000000000000) | (ctx.r8.u64 & 0xFFDFFFFFFFFFFFFF);
	// std r8,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r8.u64);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6EB4"))) PPC_WEAK_FUNC(sub_825B6EB4);
PPC_FUNC_IMPL(__imp__sub_825B6EB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6EB8"))) PPC_WEAK_FUNC(sub_825B6EB8);
PPC_FUNC_IMPL(__imp__sub_825B6EB8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6ecc
	if (ctx.cr6.eq) goto loc_825B6ECC;
	// lfs f1,8(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 8);
	ctx.f1.f64 = double(temp.f32);
	// blr 
	return;
loc_825B6ECC:
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f1,9884(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9884);
	ctx.f1.f64 = double(temp.f32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6ED8"))) PPC_WEAK_FUNC(sub_825B6ED8);
PPC_FUNC_IMPL(__imp__sub_825B6ED8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// stfs f1,28(r11)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f1.f64);
	PPC_STORE_U32(ctx.r11.u32 + 28, temp.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6EEC"))) PPC_WEAK_FUNC(sub_825B6EEC);
PPC_FUNC_IMPL(__imp__sub_825B6EEC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6EF0"))) PPC_WEAK_FUNC(sub_825B6EF0);
PPC_FUNC_IMPL(__imp__sub_825B6EF0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6f04
	if (ctx.cr6.eq) goto loc_825B6F04;
	// lfs f1,28(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 28);
	ctx.f1.f64 = double(temp.f32);
	// blr 
	return;
loc_825B6F04:
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f1,9884(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9884);
	ctx.f1.f64 = double(temp.f32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6F10"))) PPC_WEAK_FUNC(sub_825B6F10);
PPC_FUNC_IMPL(__imp__sub_825B6F10) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r12,-2
	ctx.r12.s64 = -2;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// clrldi r9,r4,56
	ctx.r9.u64 = ctx.r4.u64 & 0xFF;
	// rldicr r12,r12,49,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 49) & 0xFFFFFFFFFFFFFFFF;
	// and r8,r10,r12
	ctx.r8.u64 = ctx.r10.u64 & ctx.r12.u64;
	// rldimi r8,r9,49,14
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u64, 49) & 0x2000000000000) | (ctx.r8.u64 & 0xFFFDFFFFFFFFFFFF);
	// std r8,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r8.u64);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6F3C"))) PPC_WEAK_FUNC(sub_825B6F3C);
PPC_FUNC_IMPL(__imp__sub_825B6F3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6F40"))) PPC_WEAK_FUNC(sub_825B6F40);
PPC_FUNC_IMPL(__imp__sub_825B6F40) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6f5c
	if (ctx.cr6.eq) goto loc_825B6F5C;
	// ld r11,64(r11)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// rldicl r10,r11,15,49
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u64, 15) & 0x7FFF;
	// clrlwi r3,r10,31
	ctx.r3.u64 = ctx.r10.u32 & 0x1;
	// blr 
	return;
loc_825B6F5C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6F64"))) PPC_WEAK_FUNC(sub_825B6F64);
PPC_FUNC_IMPL(__imp__sub_825B6F64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6F68"))) PPC_WEAK_FUNC(sub_825B6F68);
PPC_FUNC_IMPL(__imp__sub_825B6F68) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r12,-2
	ctx.r12.s64 = -2;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// clrldi r9,r4,56
	ctx.r9.u64 = ctx.r4.u64 & 0xFF;
	// rldicr r12,r12,48,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 48) & 0xFFFFFFFFFFFFFFFF;
	// and r8,r10,r12
	ctx.r8.u64 = ctx.r10.u64 & ctx.r12.u64;
	// rldimi r8,r9,48,15
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u64, 48) & 0x1000000000000) | (ctx.r8.u64 & 0xFFFEFFFFFFFFFFFF);
	// std r8,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r8.u64);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6F94"))) PPC_WEAK_FUNC(sub_825B6F94);
PPC_FUNC_IMPL(__imp__sub_825B6F94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6F98"))) PPC_WEAK_FUNC(sub_825B6F98);
PPC_FUNC_IMPL(__imp__sub_825B6F98) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6fb0
	if (ctx.cr6.eq) goto loc_825B6FB0;
	// lhz r11,64(r11)
	ctx.r11.u64 = PPC_LOAD_U16(ctx.r11.u32 + 64);
	// clrlwi r3,r11,31
	ctx.r3.u64 = ctx.r11.u32 & 0x1;
	// blr 
	return;
loc_825B6FB0:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6FB8"))) PPC_WEAK_FUNC(sub_825B6FB8);
PPC_FUNC_IMPL(__imp__sub_825B6FB8) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b6fcc
	if (ctx.cr6.eq) goto loc_825B6FCC;
	// lwz r3,0(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// blr 
	return;
loc_825B6FCC:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B6FD4"))) PPC_WEAK_FUNC(sub_825B6FD4);
PPC_FUNC_IMPL(__imp__sub_825B6FD4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B6FD8"))) PPC_WEAK_FUNC(sub_825B6FD8);
PPC_FUNC_IMPL(__imp__sub_825B6FD8) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r12,-2
	ctx.r12.s64 = -2;
	// ld r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// clrldi r9,r4,56
	ctx.r9.u64 = ctx.r4.u64 & 0xFF;
	// rldicr r12,r12,46,63
	ctx.r12.u64 = __builtin_rotateleft64(ctx.r12.u64, 46) & 0xFFFFFFFFFFFFFFFF;
	// and r8,r10,r12
	ctx.r8.u64 = ctx.r10.u64 & ctx.r12.u64;
	// rldimi r8,r9,46,17
	ctx.r8.u64 = (__builtin_rotateleft64(ctx.r9.u64, 46) & 0x400000000000) | (ctx.r8.u64 & 0xFFFFBFFFFFFFFFFF);
	// std r8,64(r11)
	PPC_STORE_U64(ctx.r11.u32 + 64, ctx.r8.u64);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7004"))) PPC_WEAK_FUNC(sub_825B7004);
PPC_FUNC_IMPL(__imp__sub_825B7004) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7008"))) PPC_WEAK_FUNC(sub_825B7008);
PPC_FUNC_IMPL(__imp__sub_825B7008) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// lbz r10,21026(r11)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r11.u32 + 21026);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b7020
	if (ctx.cr6.eq) goto loc_825B7020;
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
loc_825B7020:
	// lwz r11,18184(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 18184);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b703c
	if (ctx.cr6.eq) goto loc_825B703C;
	// ld r11,64(r11)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r11.u32 + 64);
	// rldicl r10,r11,18,46
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u64, 18) & 0x3FFFF;
	// clrlwi r3,r10,31
	ctx.r3.u64 = ctx.r10.u32 & 0x1;
	// blr 
	return;
loc_825B703C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7044"))) PPC_WEAK_FUNC(sub_825B7044);
PPC_FUNC_IMPL(__imp__sub_825B7044) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7048"))) PPC_WEAK_FUNC(sub_825B7048);
PPC_FUNC_IMPL(__imp__sub_825B7048) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lfs f13,18228(r3)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r3.u32 + 18228);
	ctx.f13.f64 = double(temp.f32);
	// addi r10,r11,-29536
	ctx.r10.s64 = ctx.r11.s64 + -29536;
	// li r11,1
	ctx.r11.s64 = 1;
	// lfs f0,48(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 48);
	ctx.f0.f64 = double(temp.f32);
	// fcmpu cr6,f13,f0
	ctx.cr6.compare(ctx.f13.f64, ctx.f0.f64);
	// bge cr6,0x825b7068
	if (!ctx.cr6.lt) goto loc_825B7068;
	// li r11,0
	ctx.r11.s64 = 0;
loc_825B7068:
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7070"))) PPC_WEAK_FUNC(sub_825B7070);
PPC_FUNC_IMPL(__imp__sub_825B7070) {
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
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// stw r4,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r4.u32);
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// addi r9,r11,592
	ctx.r9.s64 = ctx.r11.s64 + 592;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// stw r9,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r9.u32);
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// mr r4,r6
	ctx.r4.u64 = ctx.r6.u64;
	// addi r5,r10,580
	ctx.r5.s64 = ctx.r10.s64 + 580;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82d7e3c0
	ctx.lr = 0x825B70B0;
	sub_82D7E3C0(ctx, base);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82d661d0
	ctx.lr = 0x825B70B8;
	sub_82D661D0(ctx, base);
	// clrlwi r8,r3,24
	ctx.r8.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r8,0
	ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x825b7110
	if (ctx.cr6.eq) goto loc_825B7110;
	// lwz r3,4(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 4);
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// li r7,1
	ctx.r7.s64 = 1;
	// addi r4,r11,512
	ctx.r4.s64 = ctx.r11.s64 + 512;
	// li r6,32
	ctx.r6.s64 = 32;
	// li r5,23
	ctx.r5.s64 = 23;
	// lwz r10,0(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825B70EC;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b7108
	if (ctx.cr6.eq) goto loc_825B7108;
	// addi r6,r1,80
	ctx.r6.s64 = ctx.r1.s64 + 80;
	// lwz r4,4(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 4);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// bl 0x829dba80
	ctx.lr = 0x825B7104;
	sub_829DBA80(ctx, base);
	// b 0x825b710c
	goto loc_825B710C;
loc_825B7108:
	// li r3,0
	ctx.r3.s64 = 0;
loc_825B710C:
	// stw r3,8(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8, ctx.r3.u32);
loc_825B7110:
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82412048
	ctx.lr = 0x825B7118;
	sub_82412048(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,160
	ctx.r1.s64 = ctx.r1.s64 + 160;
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

__attribute__((alias("__imp__sub_825B7134"))) PPC_WEAK_FUNC(sub_825B7134);
PPC_FUNC_IMPL(__imp__sub_825B7134) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7138"))) PPC_WEAK_FUNC(sub_825B7138);
PPC_FUNC_IMPL(__imp__sub_825B7138) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// b 0x829bd298
	sub_829BD298(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7148"))) PPC_WEAK_FUNC(sub_825B7148);
PPC_FUNC_IMPL(__imp__sub_825B7148) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B714C"))) PPC_WEAK_FUNC(sub_825B714C);
PPC_FUNC_IMPL(__imp__sub_825B714C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7150"))) PPC_WEAK_FUNC(sub_825B7150);
PPC_FUNC_IMPL(__imp__sub_825B7150) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,8(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// li r3,0
	ctx.r3.s64 = 0;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// b 0x829bd120
	sub_829BD120(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7168"))) PPC_WEAK_FUNC(sub_825B7168);
PPC_FUNC_IMPL(__imp__sub_825B7168) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B716C"))) PPC_WEAK_FUNC(sub_825B716C);
PPC_FUNC_IMPL(__imp__sub_825B716C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7170"))) PPC_WEAK_FUNC(sub_825B7170);
PPC_FUNC_IMPL(__imp__sub_825B7170) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// addi r9,r11,2344
	ctx.r9.s64 = ctx.r11.s64 + 2344;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// stw r9,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r9.u32);
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// addi r4,r10,624
	ctx.r4.s64 = ctx.r10.s64 + 624;
	// li r5,64
	ctx.r5.s64 = 64;
	// bl 0x82bbd8a8
	ctx.lr = 0x825B71AC;
	sub_82BBD8A8(ctx, base);
	// lis r8,-32249
	ctx.r8.s64 = -2113470464;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r30,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r30.u32);
	// addi r7,r8,596
	ctx.r7.s64 = ctx.r8.s64 + 596;
	// stb r11,72(r31)
	PPC_STORE_U8(ctx.r31.u32 + 72, ctx.r11.u8);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r7,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r7.u32);
	// stb r11,73(r31)
	PPC_STORE_U8(ctx.r31.u32 + 73, ctx.r11.u8);
	// stb r11,74(r31)
	PPC_STORE_U8(ctx.r31.u32 + 74, ctx.r11.u8);
	// stw r11,76(r31)
	PPC_STORE_U32(ctx.r31.u32 + 76, ctx.r11.u32);
	// stb r11,80(r31)
	PPC_STORE_U8(ctx.r31.u32 + 80, ctx.r11.u8);
	// stb r11,88(r31)
	PPC_STORE_U8(ctx.r31.u32 + 88, ctx.r11.u8);
	// stb r11,89(r31)
	PPC_STORE_U8(ctx.r31.u32 + 89, ctx.r11.u8);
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

__attribute__((alias("__imp__sub_825B71F8"))) PPC_WEAK_FUNC(sub_825B71F8);
PPC_FUNC_IMPL(__imp__sub_825B71F8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34c0
	ctx.lr = 0x825B7200;
	__savegprlr_26(ctx, base);
	// stwu r1,-336(r1)
	ea = -336 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r30,0
	ctx.r30.s64 = 0;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// stb r30,72(r3)
	PPC_STORE_U8(ctx.r3.u32 + 72, ctx.r30.u8);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r5,r11,-17500
	ctx.r5.s64 = ctx.r11.s64 + -17500;
	// addi r3,r1,224
	ctx.r3.s64 = ctx.r1.s64 + 224;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// bl 0x82d7b160
	ctx.lr = 0x825B7224;
	sub_82D7B160(ctx, base);
	// addi r3,r1,224
	ctx.r3.s64 = ctx.r1.s64 + 224;
	// bl 0x82d661d0
	ctx.lr = 0x825B722C;
	sub_82D661D0(ctx, base);
	// clrlwi r9,r3,24
	ctx.r9.u64 = ctx.r3.u32 & 0xFF;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// li r27,1
	ctx.r27.s64 = 1;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// addi r28,r11,13784
	ctx.r28.s64 = ctx.r11.s64 + 13784;
	// addi r26,r10,12580
	ctx.r26.s64 = ctx.r10.s64 + 12580;
	// beq cr6,0x825b72a0
	if (ctx.cr6.eq) goto loc_825B72A0;
	// stb r27,72(r31)
	PPC_STORE_U8(ctx.r31.u32 + 72, ctx.r27.u8);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// stb r30,73(r31)
	PPC_STORE_U8(ctx.r31.u32 + 73, ctx.r30.u8);
	// addi r3,r1,224
	ctx.r3.s64 = ctx.r1.s64 + 224;
	// bl 0x82d70ad8
	ctx.lr = 0x825B7260;
	sub_82D70AD8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b72a0
	if (ctx.cr6.eq) goto loc_825B72A0;
	// mr r10,r26
	ctx.r10.u64 = ctx.r26.u64;
loc_825B7270:
	// lbz r9,0(r11)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r11.u32 + 0);
	// lbz r8,0(r10)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r10.u32 + 0);
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// subf r9,r8,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r8.s64;
	// beq cr6,0x825b7294
	if (ctx.cr6.eq) goto loc_825B7294;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x825b7270
	if (ctx.cr6.eq) goto loc_825B7270;
loc_825B7294:
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x825b72a0
	if (!ctx.cr6.eq) goto loc_825B72A0;
	// stb r27,73(r31)
	PPC_STORE_U8(ctx.r31.u32 + 73, ctx.r27.u8);
loc_825B72A0:
	// stb r30,74(r31)
	PPC_STORE_U8(ctx.r31.u32 + 74, ctx.r30.u8);
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// addi r5,r11,668
	ctx.r5.s64 = ctx.r11.s64 + 668;
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// bl 0x82d7b160
	ctx.lr = 0x825B72B8;
	sub_82D7B160(ctx, base);
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// bl 0x82d661d0
	ctx.lr = 0x825B72C0;
	sub_82D661D0(ctx, base);
	// clrlwi r10,r3,24
	ctx.r10.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b7364
	if (ctx.cr6.eq) goto loc_825B7364;
	// stb r27,74(r31)
	PPC_STORE_U8(ctx.r31.u32 + 74, ctx.r27.u8);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// stw r30,76(r31)
	PPC_STORE_U32(ctx.r31.u32 + 76, ctx.r30.u32);
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// bl 0x82d70ad8
	ctx.lr = 0x825B72E0;
	sub_82D70AD8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b7364
	if (ctx.cr6.eq) goto loc_825B7364;
	// mr r9,r26
	ctx.r9.u64 = ctx.r26.u64;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
loc_825B72F4:
	// lbz r8,0(r10)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r10.u32 + 0);
	// lbz r7,0(r9)
	ctx.r7.u64 = PPC_LOAD_U8(ctx.r9.u32 + 0);
	// cmpwi cr6,r8,0
	ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
	// subf r8,r7,r8
	ctx.r8.s64 = ctx.r8.s64 - ctx.r7.s64;
	// beq cr6,0x825b7318
	if (ctx.cr6.eq) goto loc_825B7318;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// cmpwi cr6,r8,0
	ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
	// beq cr6,0x825b72f4
	if (ctx.cr6.eq) goto loc_825B72F4;
loc_825B7318:
	// cmpwi cr6,r8,0
	ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
	// bne cr6,0x825b732c
	if (!ctx.cr6.eq) goto loc_825B732C;
	// li r11,2
	ctx.r11.s64 = 2;
	// stw r11,76(r31)
	PPC_STORE_U32(ctx.r31.u32 + 76, ctx.r11.u32);
	// b 0x825b7364
	goto loc_825B7364;
loc_825B732C:
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// addi r10,r10,652
	ctx.r10.s64 = ctx.r10.s64 + 652;
loc_825B7334:
	// lbz r9,0(r11)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r11.u32 + 0);
	// lbz r8,0(r10)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r10.u32 + 0);
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// subf r9,r8,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r8.s64;
	// beq cr6,0x825b7358
	if (ctx.cr6.eq) goto loc_825B7358;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x825b7334
	if (ctx.cr6.eq) goto loc_825B7334;
loc_825B7358:
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x825b7364
	if (!ctx.cr6.eq) goto loc_825B7364;
	// stw r27,76(r31)
	PPC_STORE_U32(ctx.r31.u32 + 76, ctx.r27.u32);
loc_825B7364:
	// stb r30,80(r31)
	PPC_STORE_U8(ctx.r31.u32 + 80, ctx.r30.u8);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// addi r5,r11,-17476
	ctx.r5.s64 = ctx.r11.s64 + -17476;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82d7b160
	ctx.lr = 0x825B737C;
	sub_82D7B160(ctx, base);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82d661d0
	ctx.lr = 0x825B7384;
	sub_82D661D0(ctx, base);
	// clrlwi r10,r3,24
	ctx.r10.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b742c
	if (ctx.cr6.eq) goto loc_825B742C;
	// stb r27,80(r31)
	PPC_STORE_U8(ctx.r31.u32 + 80, ctx.r27.u8);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// stw r27,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r27.u32);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,13180
	ctx.r4.s64 = ctx.r11.s64 + 13180;
	// bl 0x82d70ad8
	ctx.lr = 0x825B73A8;
	sub_82D70AD8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b742c
	if (ctx.cr6.eq) goto loc_825B742C;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
	// addi r9,r9,15196
	ctx.r9.s64 = ctx.r9.s64 + 15196;
loc_825B73C0:
	// lbz r8,0(r10)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r10.u32 + 0);
	// lbz r7,0(r9)
	ctx.r7.u64 = PPC_LOAD_U8(ctx.r9.u32 + 0);
	// cmpwi cr6,r8,0
	ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
	// subf r8,r7,r8
	ctx.r8.s64 = ctx.r8.s64 - ctx.r7.s64;
	// beq cr6,0x825b73e4
	if (ctx.cr6.eq) goto loc_825B73E4;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
	// cmpwi cr6,r8,0
	ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
	// beq cr6,0x825b73c0
	if (ctx.cr6.eq) goto loc_825B73C0;
loc_825B73E4:
	// cmpwi cr6,r8,0
	ctx.cr6.compare<int32_t>(ctx.r8.s32, 0, ctx.xer);
	// bne cr6,0x825b73f4
	if (!ctx.cr6.eq) goto loc_825B73F4;
	// stw r30,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r30.u32);
	// b 0x825b742c
	goto loc_825B742C;
loc_825B73F4:
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r10,r10,13160
	ctx.r10.s64 = ctx.r10.s64 + 13160;
loc_825B73FC:
	// lbz r9,0(r11)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r11.u32 + 0);
	// lbz r8,0(r10)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r10.u32 + 0);
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// subf r9,r8,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r8.s64;
	// beq cr6,0x825b7420
	if (ctx.cr6.eq) goto loc_825B7420;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x825b73fc
	if (ctx.cr6.eq) goto loc_825B73FC;
loc_825B7420:
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x825b742c
	if (!ctx.cr6.eq) goto loc_825B742C;
	// stw r27,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r27.u32);
loc_825B742C:
	// stb r30,88(r31)
	PPC_STORE_U8(ctx.r31.u32 + 88, ctx.r30.u8);
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// mr r4,r29
	ctx.r4.u64 = ctx.r29.u64;
	// addi r5,r11,636
	ctx.r5.s64 = ctx.r11.s64 + 636;
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// bl 0x82d7b160
	ctx.lr = 0x825B7444;
	sub_82D7B160(ctx, base);
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// bl 0x82d661d0
	ctx.lr = 0x825B744C;
	sub_82D661D0(ctx, base);
	// clrlwi r10,r3,24
	ctx.r10.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b74ac
	if (ctx.cr6.eq) goto loc_825B74AC;
	// stb r27,88(r31)
	PPC_STORE_U8(ctx.r31.u32 + 88, ctx.r27.u8);
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// stb r30,89(r31)
	PPC_STORE_U8(ctx.r31.u32 + 89, ctx.r30.u8);
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// bl 0x82d70ad8
	ctx.lr = 0x825B746C;
	sub_82D70AD8(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b74ac
	if (ctx.cr6.eq) goto loc_825B74AC;
	// mr r10,r26
	ctx.r10.u64 = ctx.r26.u64;
loc_825B747C:
	// lbz r9,0(r11)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r11.u32 + 0);
	// lbz r8,0(r10)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r10.u32 + 0);
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// subf r9,r8,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r8.s64;
	// beq cr6,0x825b74a0
	if (ctx.cr6.eq) goto loc_825B74A0;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x825b747c
	if (ctx.cr6.eq) goto loc_825B747C;
loc_825B74A0:
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x825b74ac
	if (!ctx.cr6.eq) goto loc_825B74AC;
	// stb r27,89(r31)
	PPC_STORE_U8(ctx.r31.u32 + 89, ctx.r27.u8);
loc_825B74AC:
	// addi r3,r1,176
	ctx.r3.s64 = ctx.r1.s64 + 176;
	// bl 0x82412048
	ctx.lr = 0x825B74B4;
	sub_82412048(ctx, base);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82412048
	ctx.lr = 0x825B74BC;
	sub_82412048(ctx, base);
	// addi r3,r1,128
	ctx.r3.s64 = ctx.r1.s64 + 128;
	// bl 0x82412048
	ctx.lr = 0x825B74C4;
	sub_82412048(ctx, base);
	// addi r3,r1,224
	ctx.r3.s64 = ctx.r1.s64 + 224;
	// bl 0x82412048
	ctx.lr = 0x825B74CC;
	sub_82412048(ctx, base);
	// addi r1,r1,336
	ctx.r1.s64 = ctx.r1.s64 + 336;
	// b 0x82ae3510
	__restgprlr_26(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B74D4"))) PPC_WEAK_FUNC(sub_825B74D4);
PPC_FUNC_IMPL(__imp__sub_825B74D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B74D8"))) PPC_WEAK_FUNC(sub_825B74D8);
PPC_FUNC_IMPL(__imp__sub_825B74D8) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// addi r10,r11,2344
	ctx.r10.s64 = ctx.r11.s64 + 2344;
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// stw r10,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r10.u32);
	// addi r4,r4,4
	ctx.r4.s64 = ctx.r4.s64 + 4;
	// li r5,64
	ctx.r5.s64 = 64;
	// bl 0x82ae4660
	ctx.lr = 0x825B7510;
	sub_82AE4660(ctx, base);
	// lis r9,-32249
	ctx.r9.s64 = -2113470464;
	// addi r8,r9,596
	ctx.r8.s64 = ctx.r9.s64 + 596;
	// stw r8,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r8.u32);
	// lwz r7,68(r30)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r30.u32 + 68);
	// stw r7,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r7.u32);
	// lbz r6,72(r30)
	ctx.r6.u64 = PPC_LOAD_U8(ctx.r30.u32 + 72);
	// stb r6,72(r31)
	PPC_STORE_U8(ctx.r31.u32 + 72, ctx.r6.u8);
	// lbz r5,73(r30)
	ctx.r5.u64 = PPC_LOAD_U8(ctx.r30.u32 + 73);
	// stb r5,73(r31)
	PPC_STORE_U8(ctx.r31.u32 + 73, ctx.r5.u8);
	// lbz r4,74(r30)
	ctx.r4.u64 = PPC_LOAD_U8(ctx.r30.u32 + 74);
	// stb r4,74(r31)
	PPC_STORE_U8(ctx.r31.u32 + 74, ctx.r4.u8);
	// lwz r3,76(r30)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r30.u32 + 76);
	// stw r3,76(r31)
	PPC_STORE_U32(ctx.r31.u32 + 76, ctx.r3.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lbz r11,80(r30)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r30.u32 + 80);
	// stb r11,80(r31)
	PPC_STORE_U8(ctx.r31.u32 + 80, ctx.r11.u8);
	// lwz r10,84(r30)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r30.u32 + 84);
	// stw r10,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r10.u32);
	// lbz r9,88(r30)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r30.u32 + 88);
	// stb r9,88(r31)
	PPC_STORE_U8(ctx.r31.u32 + 88, ctx.r9.u8);
	// lbz r8,89(r30)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r30.u32 + 89);
	// stb r8,89(r31)
	PPC_STORE_U8(ctx.r31.u32 + 89, ctx.r8.u8);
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

__attribute__((alias("__imp__sub_825B7580"))) PPC_WEAK_FUNC(sub_825B7580);
PPC_FUNC_IMPL(__imp__sub_825B7580) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// addi r9,r11,2344
	ctx.r9.s64 = ctx.r11.s64 + 2344;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// stw r9,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r9.u32);
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// addi r4,r10,704
	ctx.r4.s64 = ctx.r10.s64 + 704;
	// li r5,64
	ctx.r5.s64 = 64;
	// bl 0x82bbd8a8
	ctx.lr = 0x825B75BC;
	sub_82BBD8A8(ctx, base);
	// lis r8,-32249
	ctx.r8.s64 = -2113470464;
	// stw r30,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r30.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r7,r8,676
	ctx.r7.s64 = ctx.r8.s64 + 676;
	// stw r7,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r7.u32);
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

__attribute__((alias("__imp__sub_825B75E8"))) PPC_WEAK_FUNC(sub_825B75E8);
PPC_FUNC_IMPL(__imp__sub_825B75E8) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// addi r9,r11,2344
	ctx.r9.s64 = ctx.r11.s64 + 2344;
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// stw r9,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r9.u32);
	// addi r4,r10,748
	ctx.r4.s64 = ctx.r10.s64 + 748;
	// li r5,64
	ctx.r5.s64 = 64;
	// bl 0x82bbd8a8
	ctx.lr = 0x825B761C;
	sub_82BBD8A8(ctx, base);
	// lis r8,-32249
	ctx.r8.s64 = -2113470464;
	// lis r7,-31951
	ctx.r7.s64 = -2093940736;
	// addi r6,r8,720
	ctx.r6.s64 = ctx.r8.s64 + 720;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r6,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r6.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stb r11,21024(r7)
	PPC_STORE_U8(ctx.r7.u32 + 21024, ctx.r11.u8);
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

__attribute__((alias("__imp__sub_825B764C"))) PPC_WEAK_FUNC(sub_825B764C);
PPC_FUNC_IMPL(__imp__sub_825B764C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7650"))) PPC_WEAK_FUNC(sub_825B7650);
PPC_FUNC_IMPL(__imp__sub_825B7650) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// li r3,0
	ctx.r3.s64 = 0;
	// lbz r10,21024(r11)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r11.u32 + 21024);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B766C"))) PPC_WEAK_FUNC(sub_825B766C);
PPC_FUNC_IMPL(__imp__sub_825B766C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7670"))) PPC_WEAK_FUNC(sub_825B7670);
PPC_FUNC_IMPL(__imp__sub_825B7670) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31951
	ctx.r10.s64 = -2093940736;
	// li r11,0
	ctx.r11.s64 = 0;
	// stb r11,21024(r10)
	PPC_STORE_U8(ctx.r10.u32 + 21024, ctx.r11.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7680"))) PPC_WEAK_FUNC(sub_825B7680);
PPC_FUNC_IMPL(__imp__sub_825B7680) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// addi r9,r11,2344
	ctx.r9.s64 = ctx.r11.s64 + 2344;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// stw r9,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r9.u32);
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// addi r4,r10,764
	ctx.r4.s64 = ctx.r10.s64 + 764;
	// li r5,64
	ctx.r5.s64 = 64;
	// bl 0x82bbd8a8
	ctx.lr = 0x825B76BC;
	sub_82BBD8A8(ctx, base);
	// lis r8,-32249
	ctx.r8.s64 = -2113470464;
	// stw r30,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r30.u32);
	// addi r3,r31,72
	ctx.r3.s64 = ctx.r31.s64 + 72;
	// addi r7,r8,-376
	ctx.r7.s64 = ctx.r8.s64 + -376;
	// stw r7,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r7.u32);
	// bl 0x82bbe9b8
	ctx.lr = 0x825B76D4;
	sub_82BBE9B8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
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

__attribute__((alias("__imp__sub_825B76F0"))) PPC_WEAK_FUNC(sub_825B76F0);
PPC_FUNC_IMPL(__imp__sub_825B76F0) {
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
	// lwz r10,0(r4)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r4.u32 + 0);
	// mr r11,r4
	ctx.r11.u64 = ctx.r4.u64;
	// lis r9,-32249
	ctx.r9.s64 = -2113470464;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r7,1
	ctx.r7.s64 = 1;
	// addi r4,r9,784
	ctx.r4.s64 = ctx.r9.s64 + 784;
	// lwz r8,4(r10)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// li r6,104
	ctx.r6.s64 = 104;
	// li r5,148
	ctx.r5.s64 = 148;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825B7730;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b7754
	if (ctx.cr6.eq) goto loc_825B7754;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// bl 0x825b51a8
	ctx.lr = 0x825B7740;
	sub_825B51A8(ctx, base);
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
loc_825B7754:
	// li r3,0
	ctx.r3.s64 = 0;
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

__attribute__((alias("__imp__sub_825B776C"))) PPC_WEAK_FUNC(sub_825B776C);
PPC_FUNC_IMPL(__imp__sub_825B776C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7770"))) PPC_WEAK_FUNC(sub_825B7770);
PPC_FUNC_IMPL(__imp__sub_825B7770) {
	PPC_FUNC_PROLOGUE();
	// addi r11,r3,1
	ctx.r11.s64 = ctx.r3.s64 + 1;
	// cmplwi cr6,r11,12
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 12, ctx.xer);
	// bgt cr6,0x825b77d0
	if (ctx.cr6.gt) {
		sub_825B77D0(ctx, base);
		return;
	}
	// lis r12,-32165
	ctx.r12.s64 = -2107965440;
	// rlwinm r0,r11,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r12,r12,30612
	ctx.r12.s64 = ctx.r12.s64 + 30612;
	// lwzx r0,r12,r0
	ctx.r0.u64 = PPC_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

__attribute__((alias("__imp__sub_825B7794"))) PPC_WEAK_FUNC(sub_825B7794);
PPC_FUNC_IMPL(__imp__sub_825B7794) {
	PPC_FUNC_PROLOGUE();
	// lwz r18,30672(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30672);
	// lwz r18,30664(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30664);
	// lwz r18,30664(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30664);
	// lwz r18,30664(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30664);
	// lwz r18,30672(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30672);
	// lwz r18,30664(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30664);
	// lwz r18,30672(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30672);
	// lwz r18,30672(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30672);
	// lwz r18,30672(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30672);
	// lwz r18,30664(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30664);
	// lwz r18,30664(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30664);
	// lwz r18,30672(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30672);
	// lwz r18,30672(r27)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r27.u32 + 30672);
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B77D0"))) PPC_WEAK_FUNC(sub_825B77D0);
PPC_FUNC_IMPL(__imp__sub_825B77D0) {
	PPC_FUNC_PROLOGUE();
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B77D8"))) PPC_WEAK_FUNC(sub_825B77D8);
PPC_FUNC_IMPL(__imp__sub_825B77D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// addi r3,r11,884
	ctx.r3.s64 = ctx.r11.s64 + 884;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B77E4"))) PPC_WEAK_FUNC(sub_825B77E4);
PPC_FUNC_IMPL(__imp__sub_825B77E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B77E8"))) PPC_WEAK_FUNC(sub_825B77E8);
PPC_FUNC_IMPL(__imp__sub_825B77E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// lwz r11,21028(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 21028);
	// lwz r10,11864(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 11864);
	// lwz r9,16(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 16);
	// addic r8,r9,-1
	ctx.xer.ca = ctx.r9.u32 > 0;
	ctx.r8.s64 = ctx.r9.s64 + -1;
	// subfe r3,r8,r9
	temp.u8 = (~ctx.r8.u32 + ctx.r9.u32 < ~ctx.r8.u32) | (~ctx.r8.u32 + ctx.r9.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r3.u64 = ~ctx.r8.u64 + ctx.r9.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7804"))) PPC_WEAK_FUNC(sub_825B7804);
PPC_FUNC_IMPL(__imp__sub_825B7804) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7808"))) PPC_WEAK_FUNC(sub_825B7808);
PPC_FUNC_IMPL(__imp__sub_825B7808) {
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
	// lwz r11,240(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 240);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// stw r4,240(r3)
	PPC_STORE_U32(ctx.r3.u32 + 240, ctx.r4.u32);
	// stw r11,244(r3)
	PPC_STORE_U32(ctx.r3.u32 + 244, ctx.r11.u32);
	// rotlwi r11,r11,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// cmpwi cr6,r11,-1
	ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
	// beq cr6,0x825b7848
	if (ctx.cr6.eq) goto loc_825B7848;
	// addi r11,r11,46
	ctx.r11.s64 = ctx.r11.s64 + 46;
	// li r4,0
	ctx.r4.s64 = 0;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r10,r3
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + ctx.r3.u32);
	// bl 0x825651d0
	ctx.lr = 0x825B7848;
	sub_825651D0(ctx, base);
loc_825B7848:
	// lwz r11,240(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 240);
	// cmpwi cr6,r11,-1
	ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
	// beq cr6,0x825b7880
	if (ctx.cr6.eq) goto loc_825B7880;
	// addi r11,r11,46
	ctx.r11.s64 = ctx.r11.s64 + 46;
	// li r4,0
	ctx.r4.s64 = 0;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r10,r31
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + ctx.r31.u32);
	// bl 0x82565320
	ctx.lr = 0x825B7868;
	sub_82565320(ctx, base);
	// lwz r11,240(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 240);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r9,r11,46
	ctx.r9.s64 = ctx.r11.s64 + 46;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r8,r31
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r8.u32 + ctx.r31.u32);
	// bl 0x8254be78
	ctx.lr = 0x825B7880;
	sub_8254BE78(ctx, base);
loc_825B7880:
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

__attribute__((alias("__imp__sub_825B7894"))) PPC_WEAK_FUNC(sub_825B7894);
PPC_FUNC_IMPL(__imp__sub_825B7894) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7898"))) PPC_WEAK_FUNC(sub_825B7898);
PPC_FUNC_IMPL(__imp__sub_825B7898) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,184(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 184);
	// bl 0x8253b578
	ctx.lr = 0x825B78B4;
	sub_8253B578(ctx, base);
	// lwz r3,188(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 188);
	// bl 0x8253b578
	ctx.lr = 0x825B78BC;
	sub_8253B578(ctx, base);
	// lwz r3,216(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 216);
	// bl 0x8253b578
	ctx.lr = 0x825B78C4;
	sub_8253B578(ctx, base);
	// lwz r3,224(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 224);
	// bl 0x8253b578
	ctx.lr = 0x825B78CC;
	sub_8253B578(ctx, base);
	// lwz r3,220(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 220);
	// bl 0x8253b578
	ctx.lr = 0x825B78D4;
	sub_8253B578(ctx, base);
	// lwz r3,204(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 204);
	// bl 0x8253b578
	ctx.lr = 0x825B78DC;
	sub_8253B578(ctx, base);
	// lwz r3,208(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 208);
	// bl 0x8253b578
	ctx.lr = 0x825B78E4;
	sub_8253B578(ctx, base);
	// lwz r3,228(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 228);
	// bl 0x8253b578
	ctx.lr = 0x825B78EC;
	sub_8253B578(ctx, base);
	// lwz r3,192(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 192);
	// bl 0x8253b578
	ctx.lr = 0x825B78F4;
	sub_8253B578(ctx, base);
	// lwz r3,196(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 196);
	// bl 0x8253b578
	ctx.lr = 0x825B78FC;
	sub_8253B578(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r3,184(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 184);
	// bl 0x8254be78
	ctx.lr = 0x825B7908;
	sub_8254BE78(ctx, base);
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r3,188(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 188);
	// bl 0x8254be78
	ctx.lr = 0x825B7914;
	sub_8254BE78(ctx, base);
	// lis r11,-32253
	ctx.r11.s64 = -2113732608;
	// li r5,1
	ctx.r5.s64 = 1;
	// lwz r3,204(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 204);
	// addi r4,r11,276
	ctx.r4.s64 = ctx.r11.s64 + 276;
	// bl 0x8253b940
	ctx.lr = 0x825B7928;
	sub_8253B940(ctx, base);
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

__attribute__((alias("__imp__sub_825B793C"))) PPC_WEAK_FUNC(sub_825B793C);
PPC_FUNC_IMPL(__imp__sub_825B793C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7940"))) PPC_WEAK_FUNC(sub_825B7940);
PPC_FUNC_IMPL(__imp__sub_825B7940) {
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
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r11,25028
	ctx.r4.s64 = ctx.r11.s64 + 25028;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x8253b940
	ctx.lr = 0x825B7964;
	sub_8253B940(ctx, base);
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r10,26944
	ctx.r4.s64 = ctx.r10.s64 + 26944;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x8253b940
	ctx.lr = 0x825B7978;
	sub_8253B940(ctx, base);
	// lis r9,-32253
	ctx.r9.s64 = -2113732608;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r9,10228
	ctx.r4.s64 = ctx.r9.s64 + 10228;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x8253b940
	ctx.lr = 0x825B798C;
	sub_8253B940(ctx, base);
	// lis r8,-32254
	ctx.r8.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r8,-27736
	ctx.r4.s64 = ctx.r8.s64 + -27736;
	// li r5,-1
	ctx.r5.s64 = -1;
	// bl 0x8253b940
	ctx.lr = 0x825B79A0;
	sub_8253B940(ctx, base);
	// lis r7,-32250
	ctx.r7.s64 = -2113536000;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r7,24996
	ctx.r4.s64 = ctx.r7.s64 + 24996;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x8253b940
	ctx.lr = 0x825B79B4;
	sub_8253B940(ctx, base);
	// lis r6,-32252
	ctx.r6.s64 = -2113667072;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r6,-27188
	ctx.r4.s64 = ctx.r6.s64 + -27188;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x8253b940
	ctx.lr = 0x825B79C8;
	sub_8253B940(ctx, base);
	// lis r5,-32253
	ctx.r5.s64 = -2113732608;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r5,276
	ctx.r4.s64 = ctx.r5.s64 + 276;
	// li r5,1
	ctx.r5.s64 = 1;
	// bl 0x8253b940
	ctx.lr = 0x825B79DC;
	sub_8253B940(ctx, base);
	// li r4,5
	ctx.r4.s64 = 5;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8253b9b8
	ctx.lr = 0x825B79E8;
	sub_8253B9B8(ctx, base);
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

__attribute__((alias("__imp__sub_825B79FC"))) PPC_WEAK_FUNC(sub_825B79FC);
PPC_FUNC_IMPL(__imp__sub_825B79FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7A00"))) PPC_WEAK_FUNC(sub_825B7A00);
PPC_FUNC_IMPL(__imp__sub_825B7A00) {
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
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r4,r11,26944
	ctx.r4.s64 = ctx.r11.s64 + 26944;
	// bl 0x8253b978
	ctx.lr = 0x825B7A20;
	sub_8253B978(ctx, base);
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r10,25028
	ctx.r4.s64 = ctx.r10.s64 + 25028;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x8253b940
	ctx.lr = 0x825B7A34;
	sub_8253B940(ctx, base);
	// lis r9,-32253
	ctx.r9.s64 = -2113732608;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r9,10228
	ctx.r4.s64 = ctx.r9.s64 + 10228;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x8253b940
	ctx.lr = 0x825B7A48;
	sub_8253B940(ctx, base);
	// lis r8,-32250
	ctx.r8.s64 = -2113536000;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r8,24996
	ctx.r4.s64 = ctx.r8.s64 + 24996;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x8253b940
	ctx.lr = 0x825B7A5C;
	sub_8253B940(ctx, base);
	// lis r7,-32253
	ctx.r7.s64 = -2113732608;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r7,276
	ctx.r4.s64 = ctx.r7.s64 + 276;
	// li r5,1
	ctx.r5.s64 = 1;
	// bl 0x8253b940
	ctx.lr = 0x825B7A70;
	sub_8253B940(ctx, base);
	// lis r6,-32254
	ctx.r6.s64 = -2113798144;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r6,-27736
	ctx.r4.s64 = ctx.r6.s64 + -27736;
	// li r5,4
	ctx.r5.s64 = 4;
	// bl 0x8253b940
	ctx.lr = 0x825B7A84;
	sub_8253B940(ctx, base);
	// li r4,5
	ctx.r4.s64 = 5;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8253b9b8
	ctx.lr = 0x825B7A90;
	sub_8253B9B8(ctx, base);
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

__attribute__((alias("__imp__sub_825B7AA4"))) PPC_WEAK_FUNC(sub_825B7AA4);
PPC_FUNC_IMPL(__imp__sub_825B7AA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7AA8"))) PPC_WEAK_FUNC(sub_825B7AA8);
PPC_FUNC_IMPL(__imp__sub_825B7AA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r6,r11,-1552
	ctx.r6.s64 = ctx.r11.s64 + -1552;
	// mr r8,r6
	ctx.r8.u64 = ctx.r6.u64;
loc_825B7AB8:
	// lwz r10,0(r8)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r8.u32 + 0);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
loc_825B7AC0:
	// lbz r9,0(r11)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r11.u32 + 0);
	// lbz r5,0(r10)
	ctx.r5.u64 = PPC_LOAD_U8(ctx.r10.u32 + 0);
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// subf r9,r5,r9
	ctx.r9.s64 = ctx.r9.s64 - ctx.r5.s64;
	// beq cr6,0x825b7ae4
	if (ctx.cr6.eq) goto loc_825B7AE4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x825b7ac0
	if (ctx.cr6.eq) goto loc_825B7AC0;
loc_825B7AE4:
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// beq cr6,0x825b7b08
	if (ctx.cr6.eq) goto loc_825B7B08;
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// addi r11,r6,48
	ctx.r11.s64 = ctx.r6.s64 + 48;
	// addi r7,r7,1
	ctx.r7.s64 = ctx.r7.s64 + 1;
	// cmpw cr6,r8,r11
	ctx.cr6.compare<int32_t>(ctx.r8.s32, ctx.r11.s32, ctx.xer);
	// blt cr6,0x825b7ab8
	if (ctx.cr6.lt) goto loc_825B7AB8;
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
loc_825B7B08:
	// mr r3,r7
	ctx.r3.u64 = ctx.r7.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7B10"))) PPC_WEAK_FUNC(sub_825B7B10);
PPC_FUNC_IMPL(__imp__sub_825B7B10) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34cc
	ctx.lr = 0x825B7B18;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,204(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 204);
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x82565440
	ctx.lr = 0x825B7B2C;
	sub_82565440(ctx, base);
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// lwz r3,208(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 208);
	// bl 0x82565440
	ctx.lr = 0x825B7B38;
	sub_82565440(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// clrlwi r10,r29,24
	ctx.r10.u64 = ctx.r29.u32 & 0xFF;
	// lwz r3,228(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 228);
	// or r29,r11,r10
	ctx.r29.u64 = ctx.r11.u64 | ctx.r10.u64;
	// bl 0x82565440
	ctx.lr = 0x825B7B4C;
	sub_82565440(ctx, base);
	// clrlwi r9,r3,24
	ctx.r9.u64 = ctx.r3.u32 & 0xFF;
	// lwz r3,216(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 216);
	// clrlwi r8,r29,24
	ctx.r8.u64 = ctx.r29.u32 & 0xFF;
	// or r29,r9,r8
	ctx.r29.u64 = ctx.r9.u64 | ctx.r8.u64;
	// bl 0x82565440
	ctx.lr = 0x825B7B60;
	sub_82565440(ctx, base);
	// clrlwi r7,r3,24
	ctx.r7.u64 = ctx.r3.u32 & 0xFF;
	// lwz r3,224(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 224);
	// clrlwi r6,r29,24
	ctx.r6.u64 = ctx.r29.u32 & 0xFF;
	// or r29,r7,r6
	ctx.r29.u64 = ctx.r7.u64 | ctx.r6.u64;
	// bl 0x82565440
	ctx.lr = 0x825B7B74;
	sub_82565440(ctx, base);
	// clrlwi r5,r3,24
	ctx.r5.u64 = ctx.r3.u32 & 0xFF;
	// lwz r3,220(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 220);
	// clrlwi r4,r29,24
	ctx.r4.u64 = ctx.r29.u32 & 0xFF;
	// or r29,r5,r4
	ctx.r29.u64 = ctx.r5.u64 | ctx.r4.u64;
	// bl 0x82565440
	ctx.lr = 0x825B7B88;
	sub_82565440(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// lwz r3,184(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 184);
	// clrlwi r10,r29,24
	ctx.r10.u64 = ctx.r29.u32 & 0xFF;
	// or r29,r11,r10
	ctx.r29.u64 = ctx.r11.u64 | ctx.r10.u64;
	// bl 0x82565440
	ctx.lr = 0x825B7B9C;
	sub_82565440(ctx, base);
	// clrlwi r9,r3,24
	ctx.r9.u64 = ctx.r3.u32 & 0xFF;
	// lwz r3,188(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 188);
	// clrlwi r8,r29,24
	ctx.r8.u64 = ctx.r29.u32 & 0xFF;
	// or r29,r9,r8
	ctx.r29.u64 = ctx.r9.u64 | ctx.r8.u64;
	// bl 0x82565440
	ctx.lr = 0x825B7BB0;
	sub_82565440(ctx, base);
	// clrlwi r7,r3,24
	ctx.r7.u64 = ctx.r3.u32 & 0xFF;
	// lwz r3,192(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 192);
	// clrlwi r6,r29,24
	ctx.r6.u64 = ctx.r29.u32 & 0xFF;
	// or r29,r7,r6
	ctx.r29.u64 = ctx.r7.u64 | ctx.r6.u64;
	// bl 0x82565440
	ctx.lr = 0x825B7BC4;
	sub_82565440(ctx, base);
	// clrlwi r5,r3,24
	ctx.r5.u64 = ctx.r3.u32 & 0xFF;
	// lwz r3,196(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 196);
	// clrlwi r4,r29,24
	ctx.r4.u64 = ctx.r29.u32 & 0xFF;
	// or r29,r5,r4
	ctx.r29.u64 = ctx.r5.u64 | ctx.r4.u64;
	// bl 0x82565440
	ctx.lr = 0x825B7BD8;
	sub_82565440(ctx, base);
	// lwz r11,232(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 232);
	// clrlwi r3,r3,24
	ctx.r3.u64 = ctx.r3.u32 & 0xFF;
	// clrlwi r10,r29,24
	ctx.r10.u64 = ctx.r29.u32 & 0xFF;
	// addi r9,r11,46
	ctx.r9.s64 = ctx.r11.s64 + 46;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// rlwinm r8,r9,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 2) & 0xFFFFFFFC;
	// or r29,r3,r10
	ctx.r29.u64 = ctx.r3.u64 | ctx.r10.u64;
	// lwzx r3,r8,r31
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r8.u32 + ctx.r31.u32);
	// bl 0x82565320
	ctx.lr = 0x825B7BFC;
	sub_82565320(ctx, base);
	// lwz r11,232(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 232);
	// clrlwi r7,r3,24
	ctx.r7.u64 = ctx.r3.u32 & 0xFF;
	// clrlwi r6,r29,24
	ctx.r6.u64 = ctx.r29.u32 & 0xFF;
	// addi r5,r11,46
	ctx.r5.s64 = ctx.r11.s64 + 46;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// rlwinm r3,r5,2,0,29
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r5.u32 | (ctx.r5.u64 << 32), 2) & 0xFFFFFFFC;
	// or r30,r7,r6
	ctx.r30.u64 = ctx.r7.u64 | ctx.r6.u64;
	// lwzx r3,r3,r31
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + ctx.r31.u32);
	// bl 0x8253ba88
	ctx.lr = 0x825B7C20;
	sub_8253BA88(ctx, base);
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7C2C"))) PPC_WEAK_FUNC(sub_825B7C2C);
PPC_FUNC_IMPL(__imp__sub_825B7C2C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7C30"))) PPC_WEAK_FUNC(sub_825B7C30);
PPC_FUNC_IMPL(__imp__sub_825B7C30) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,216(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 216);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r4,0
	ctx.r4.s64 = 0;
	// b 0x825651d0
	sub_825651D0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7C44"))) PPC_WEAK_FUNC(sub_825B7C44);
PPC_FUNC_IMPL(__imp__sub_825B7C44) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7C48"))) PPC_WEAK_FUNC(sub_825B7C48);
PPC_FUNC_IMPL(__imp__sub_825B7C48) {
	PPC_FUNC_PROLOGUE();
	// addi r3,r3,280
	ctx.r3.s64 = ctx.r3.s64 + 280;
	// b 0x82234230
	sub_82234230(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7C50"))) PPC_WEAK_FUNC(sub_825B7C50);
PPC_FUNC_IMPL(__imp__sub_825B7C50) {
	PPC_FUNC_PROLOGUE();
	// addi r3,r3,280
	ctx.r3.s64 = ctx.r3.s64 + 280;
	// b 0x82236ab8
	sub_82236AB8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7C58"))) PPC_WEAK_FUNC(sub_825B7C58);
PPC_FUNC_IMPL(__imp__sub_825B7C58) {
	PPC_FUNC_PROLOGUE();
	// addi r3,r3,280
	ctx.r3.s64 = ctx.r3.s64 + 280;
	// b 0x82233160
	sub_82233160(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7C60"))) PPC_WEAK_FUNC(sub_825B7C60);
PPC_FUNC_IMPL(__imp__sub_825B7C60) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,280(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 280);
	// addi r3,r3,280
	ctx.r3.s64 = ctx.r3.s64 + 280;
	// lwz r10,88(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 88);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctr 
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

__attribute__((alias("__imp__sub_825B7C74"))) PPC_WEAK_FUNC(sub_825B7C74);
PPC_FUNC_IMPL(__imp__sub_825B7C74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7C78"))) PPC_WEAK_FUNC(sub_825B7C78);
PPC_FUNC_IMPL(__imp__sub_825B7C78) {
	PPC_FUNC_PROLOGUE();
	// addi r3,r3,280
	ctx.r3.s64 = ctx.r3.s64 + 280;
	// b 0x82233070
	sub_82233070(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7C80"))) PPC_WEAK_FUNC(sub_825B7C80);
PPC_FUNC_IMPL(__imp__sub_825B7C80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// lwz r11,21036(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 21036);
	// addi r3,r11,280
	ctx.r3.s64 = ctx.r11.s64 + 280;
	// b 0x82234230
	sub_82234230(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7C94"))) PPC_WEAK_FUNC(sub_825B7C94);
PPC_FUNC_IMPL(__imp__sub_825B7C94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7C98"))) PPC_WEAK_FUNC(sub_825B7C98);
PPC_FUNC_IMPL(__imp__sub_825B7C98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// lwz r11,21036(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 21036);
	// addi r3,r11,280
	ctx.r3.s64 = ctx.r11.s64 + 280;
	// b 0x82233070
	sub_82233070(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7CB0"))) PPC_WEAK_FUNC(sub_825B7CB0);
PPC_FUNC_IMPL(__imp__sub_825B7CB0) {
	PPC_FUNC_PROLOGUE();
	// lwz r6,72(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 72);
	// li r7,0
	ctx.r7.s64 = 0;
	// cmpwi cr6,r6,0
	ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
	// ble cr6,0x825b7d0c
	if (!ctx.cr6.gt) goto loc_825B7D0C;
	// lis r11,26214
	ctx.r11.s64 = 1717960704;
	// addi r9,r3,4
	ctx.r9.s64 = ctx.r3.s64 + 4;
	// ori r8,r11,26215
	ctx.r8.u64 = ctx.r11.u64 | 26215;
loc_825B7CCC:
	// lwz r5,0(r9)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r9.u32 + 0);
	// mulhw r3,r5,r8
	ctx.r3.s64 = (int64_t(ctx.r5.s32) * int64_t(ctx.r8.s32)) >> 32;
	// srawi r11,r3,2
	ctx.xer.ca = (ctx.r3.s32 < 0) & ((ctx.r3.u32 & 0x3) != 0);
	ctx.r11.s64 = ctx.r3.s32 >> 2;
	// rlwinm r10,r11,1,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0x1;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r10,r11,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// subf r3,r10,r5
	ctx.r3.s64 = ctx.r5.s64 - ctx.r10.s64;
	// subf r11,r3,r5
	ctx.r11.s64 = ctx.r5.s64 - ctx.r3.s64;
	// cmpw cr6,r11,r4
	ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r4.s32, ctx.xer);
	// beq cr6,0x825b7d14
	if (ctx.cr6.eq) goto loc_825B7D14;
	// addi r7,r7,1
	ctx.r7.s64 = ctx.r7.s64 + 1;
	// addi r9,r9,12
	ctx.r9.s64 = ctx.r9.s64 + 12;
	// cmpw cr6,r7,r6
	ctx.cr6.compare<int32_t>(ctx.r7.s32, ctx.r6.s32, ctx.xer);
	// blt cr6,0x825b7ccc
	if (ctx.cr6.lt) goto loc_825B7CCC;
loc_825B7D0C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_825B7D14:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7D1C"))) PPC_WEAK_FUNC(sub_825B7D1C);
PPC_FUNC_IMPL(__imp__sub_825B7D1C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7D20"))) PPC_WEAK_FUNC(sub_825B7D20);
PPC_FUNC_IMPL(__imp__sub_825B7D20) {
	PPC_FUNC_PROLOGUE();
	// lwz r9,72(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 72);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// ble cr6,0x825b7d50
	if (!ctx.cr6.gt) goto loc_825B7D50;
	// mr r10,r3
	ctx.r10.u64 = ctx.r3.u64;
loc_825B7D34:
	// lwz r8,0(r10)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r10.u32 + 0);
	// cmpw cr6,r8,r4
	ctx.cr6.compare<int32_t>(ctx.r8.s32, ctx.r4.s32, ctx.xer);
	// beq cr6,0x825b7d7c
	if (ctx.cr6.eq) goto loc_825B7D7C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,12
	ctx.r10.s64 = ctx.r10.s64 + 12;
	// cmpw cr6,r11,r9
	ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x825b7d34
	if (ctx.cr6.lt) goto loc_825B7D34;
loc_825B7D50:
	// li r11,-1
	ctx.r11.s64 = -1;
	// li r10,0
	ctx.r10.s64 = 0;
loc_825B7D58:
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b7d84
	if (ctx.cr6.eq) goto loc_825B7D84;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r10,r11,r3
	ctx.r10.u64 = ctx.r11.u64 + ctx.r3.u64;
	// lwz r3,4(r10)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// blr 
	return;
loc_825B7D7C:
	// li r10,1
	ctx.r10.s64 = 1;
	// b 0x825b7d58
	goto loc_825B7D58;
loc_825B7D84:
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7D8C"))) PPC_WEAK_FUNC(sub_825B7D8C);
PPC_FUNC_IMPL(__imp__sub_825B7D8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7D90"))) PPC_WEAK_FUNC(sub_825B7D90);
PPC_FUNC_IMPL(__imp__sub_825B7D90) {
	PPC_FUNC_PROLOGUE();
	// lwz r9,72(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 72);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// ble cr6,0x825b7dc0
	if (!ctx.cr6.gt) goto loc_825B7DC0;
	// addi r10,r3,4
	ctx.r10.s64 = ctx.r3.s64 + 4;
loc_825B7DA4:
	// lwz r8,0(r10)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r10.u32 + 0);
	// cmpw cr6,r8,r4
	ctx.cr6.compare<int32_t>(ctx.r8.s32, ctx.r4.s32, ctx.xer);
	// beq cr6,0x825b7dec
	if (ctx.cr6.eq) goto loc_825B7DEC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,12
	ctx.r10.s64 = ctx.r10.s64 + 12;
	// cmpw cr6,r11,r9
	ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x825b7da4
	if (ctx.cr6.lt) goto loc_825B7DA4;
loc_825B7DC0:
	// li r11,-1
	ctx.r11.s64 = -1;
	// li r10,0
	ctx.r10.s64 = 0;
loc_825B7DC8:
	// clrlwi r10,r10,24
	ctx.r10.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b7df4
	if (ctx.cr6.eq) goto loc_825B7DF4;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// rlwinm r11,r11,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// add r10,r11,r3
	ctx.r10.u64 = ctx.r11.u64 + ctx.r3.u64;
	// lwz r3,8(r10)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + 8);
	// blr 
	return;
loc_825B7DEC:
	// li r10,1
	ctx.r10.s64 = 1;
	// b 0x825b7dc8
	goto loc_825B7DC8;
loc_825B7DF4:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7DFC"))) PPC_WEAK_FUNC(sub_825B7DFC);
PPC_FUNC_IMPL(__imp__sub_825B7DFC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7E00"))) PPC_WEAK_FUNC(sub_825B7E00);
PPC_FUNC_IMPL(__imp__sub_825B7E00) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// addi r10,r11,21344
	ctx.r10.s64 = ctx.r11.s64 + 21344;
	// lwz r3,72(r10)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + 72);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7E10"))) PPC_WEAK_FUNC(sub_825B7E10);
PPC_FUNC_IMPL(__imp__sub_825B7E10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// addi r11,r11,21344
	ctx.r11.s64 = ctx.r11.s64 + 21344;
	// lwz r10,72(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 72);
	// cmpw cr6,r3,r10
	ctx.cr6.compare<int32_t>(ctx.r3.s32, ctx.r10.s32, ctx.xer);
	// bge cr6,0x825b7e3c
	if (!ctx.cr6.lt) goto loc_825B7E3C;
	// rlwinm r10,r3,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// add r10,r3,r10
	ctx.r10.u64 = ctx.r3.u64 + ctx.r10.u64;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r9,r11
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	// blr 
	return;
loc_825B7E3C:
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7E44"))) PPC_WEAK_FUNC(sub_825B7E44);
PPC_FUNC_IMPL(__imp__sub_825B7E44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7E48"))) PPC_WEAK_FUNC(sub_825B7E48);
PPC_FUNC_IMPL(__imp__sub_825B7E48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// addi r11,r11,21344
	ctx.r11.s64 = ctx.r11.s64 + 21344;
	// lwz r10,72(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 72);
	// cmpw cr6,r3,r10
	ctx.cr6.compare<int32_t>(ctx.r3.s32, ctx.r10.s32, ctx.xer);
	// bge cr6,0x825b7e74
	if (!ctx.cr6.lt) goto loc_825B7E74;
	// rlwinm r10,r3,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r11,r11,8
	ctx.r11.s64 = ctx.r11.s64 + 8;
	// add r10,r3,r10
	ctx.r10.u64 = ctx.r3.u64 + ctx.r10.u64;
	// rlwinm r9,r10,2,0,29
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// lwzx r3,r9,r11
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r9.u32 + ctx.r11.u32);
	// blr 
	return;
loc_825B7E74:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7E7C"))) PPC_WEAK_FUNC(sub_825B7E7C);
PPC_FUNC_IMPL(__imp__sub_825B7E7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B7E80"))) PPC_WEAK_FUNC(sub_825B7E80);
PPC_FUNC_IMPL(__imp__sub_825B7E80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r3,r11,21344
	ctx.r3.s64 = ctx.r11.s64 + 21344;
	// b 0x825b7d90
	sub_825B7D90(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7E90"))) PPC_WEAK_FUNC(sub_825B7E90);
PPC_FUNC_IMPL(__imp__sub_825B7E90) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31951
	ctx.r10.s64 = -2093940736;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r10,21344
	ctx.r10.s64 = ctx.r10.s64 + 21344;
	// lwz r9,72(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 72);
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// ble cr6,0x825b7ec8
	if (!ctx.cr6.gt) goto loc_825B7EC8;
	// addi r10,r10,4
	ctx.r10.s64 = ctx.r10.s64 + 4;
loc_825B7EAC:
	// lwz r8,0(r10)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r10.u32 + 0);
	// cmpw cr6,r8,r3
	ctx.cr6.compare<int32_t>(ctx.r8.s32, ctx.r3.s32, ctx.xer);
	// beq cr6,0x825b7ed0
	if (ctx.cr6.eq) goto loc_825B7ED0;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// addi r10,r10,12
	ctx.r10.s64 = ctx.r10.s64 + 12;
	// cmpw cr6,r11,r9
	ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
	// blt cr6,0x825b7eac
	if (ctx.cr6.lt) goto loc_825B7EAC;
loc_825B7EC8:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_825B7ED0:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B7ED8"))) PPC_WEAK_FUNC(sub_825B7ED8);
PPC_FUNC_IMPL(__imp__sub_825B7ED8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r3,r11,21344
	ctx.r3.s64 = ctx.r11.s64 + 21344;
	// b 0x825b7cb0
	sub_825B7CB0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B7EE8"))) PPC_WEAK_FUNC(sub_825B7EE8);
PPC_FUNC_IMPL(__imp__sub_825B7EE8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34cc
	ctx.lr = 0x825B7EF0;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// stw r5,4(r4)
	PPC_STORE_U32(ctx.r4.u32 + 4, ctx.r5.u32);
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// cmpwi cr6,r6,0
	ctx.cr6.compare<int32_t>(ctx.r6.s32, 0, ctx.xer);
	// bne cr6,0x825b7f90
	if (!ctx.cr6.eq) goto loc_825B7F90;
	// lwz r3,16(r5)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r5.u32 + 16);
	// lwz r29,0(r4)
	ctx.r29.u64 = PPC_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,32(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 32);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825B7F20;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r9,48(r29)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r29.u32 + 48);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825B7F34;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,16(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 16);
	// lwz r8,0(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,72(r8)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r8.u32 + 72);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x825B7F48;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,64(r30)
	PPC_STORE_U32(ctx.r30.u32 + 64, ctx.r3.u32);
	// lwz r3,16(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 16);
	// lwz r6,0(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,76(r6)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r6.u32 + 76);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x825B7F60;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,68(r30)
	PPC_STORE_U32(ctx.r30.u32 + 68, ctx.r3.u32);
	// lwz r3,16(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 16);
	// lwz r4,0(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,68(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 68);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x825B7F78;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,80(r30)
	PPC_STORE_U32(ctx.r30.u32 + 80, ctx.r3.u32);
	// lwz r10,16(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 16);
	// stw r30,16(r31)
	PPC_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// stw r10,24(r31)
	PPC_STORE_U32(ctx.r31.u32 + 24, ctx.r10.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
loc_825B7F90:
	// cmpwi cr6,r6,1
	ctx.cr6.compare<int32_t>(ctx.r6.s32, 1, ctx.xer);
	// bne cr6,0x825b8018
	if (!ctx.cr6.eq) goto loc_825B8018;
	// lwz r3,20(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r29,0(r30)
	ctx.r29.u64 = PPC_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,32(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 32);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825B7FB0;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r9,48(r29)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r29.u32 + 48);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x825B7FC4;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,20(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r8,0(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,72(r8)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r8.u32 + 72);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x825B7FD8;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,64(r30)
	PPC_STORE_U32(ctx.r30.u32 + 64, ctx.r3.u32);
	// lwz r3,20(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r6,0(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,76(r6)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r6.u32 + 76);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x825B7FF0;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,68(r30)
	PPC_STORE_U32(ctx.r30.u32 + 68, ctx.r3.u32);
	// lwz r3,20(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r4,0(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r11,68(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 68);
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// bctrl 
	ctx.lr = 0x825B8008;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,80(r30)
	PPC_STORE_U32(ctx.r30.u32 + 80, ctx.r3.u32);
	// lwz r10,20(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 20);
	// stw r30,20(r31)
	PPC_STORE_U32(ctx.r31.u32 + 20, ctx.r30.u32);
	// stw r10,24(r31)
	PPC_STORE_U32(ctx.r31.u32 + 24, ctx.r10.u32);
loc_825B8018:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B8020"))) PPC_WEAK_FUNC(sub_825B8020);
PPC_FUNC_IMPL(__imp__sub_825B8020) {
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
	// lwz r3,16(r4)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// lwz r30,24(r4)
	ctx.r30.u64 = PPC_LOAD_U32(ctx.r4.u32 + 24);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,92(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 92);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825B8050;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// clrlwi r9,r3,24
	ctx.r9.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x825b8064
	if (ctx.cr6.eq) goto loc_825B8064;
	// stw r30,16(r31)
	PPC_STORE_U32(ctx.r31.u32 + 16, ctx.r30.u32);
	// b 0x825b8088
	goto loc_825B8088;
loc_825B8064:
	// lwz r3,20(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 20);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,92(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 92);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825B8078;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// clrlwi r9,r3,24
	ctx.r9.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x825b8088
	if (ctx.cr6.eq) goto loc_825B8088;
	// stw r30,20(r31)
	PPC_STORE_U32(ctx.r31.u32 + 20, ctx.r30.u32);
loc_825B8088:
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r11,24(r31)
	PPC_STORE_U32(ctx.r31.u32 + 24, ctx.r11.u32);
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

__attribute__((alias("__imp__sub_825B80A8"))) PPC_WEAK_FUNC(sub_825B80A8);
PPC_FUNC_IMPL(__imp__sub_825B80A8) {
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
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// bl 0x829137c0
	ctx.lr = 0x825B80C8;
	sub_829137C0(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,196(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 196);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// lwz r30,72(r31)
	ctx.r30.u64 = PPC_LOAD_U32(ctx.r31.u32 + 72);
	// bctrl 
	ctx.lr = 0x825B80E0;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// bl 0x82926990
	ctx.lr = 0x825B80F0;
	sub_82926990(ctx, base);
	// li r9,-1
	ctx.r9.s64 = -1;
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// stw r9,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r9.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r8,7008
	ctx.r4.s64 = ctx.r8.s64 + 7008;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// bl 0x82949c40
	ctx.lr = 0x825B810C;
	sub_82949C40(ctx, base);
	// lwz r3,80(r1)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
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

__attribute__((alias("__imp__sub_825B8128"))) PPC_WEAK_FUNC(sub_825B8128);
PPC_FUNC_IMPL(__imp__sub_825B8128) {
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
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// bl 0x829137c0
	ctx.lr = 0x825B8148;
	sub_829137C0(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,188(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 188);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// lwz r30,72(r31)
	ctx.r30.u64 = PPC_LOAD_U32(ctx.r31.u32 + 72);
	// bctrl 
	ctx.lr = 0x825B8160;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// bl 0x82926990
	ctx.lr = 0x825B8170;
	sub_82926990(ctx, base);
	// li r9,-1
	ctx.r9.s64 = -1;
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// stw r9,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r9.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r8,7008
	ctx.r4.s64 = ctx.r8.s64 + 7008;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// bl 0x82949c40
	ctx.lr = 0x825B818C;
	sub_82949C40(ctx, base);
	// lwz r3,80(r1)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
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

__attribute__((alias("__imp__sub_825B81A8"))) PPC_WEAK_FUNC(sub_825B81A8);
PPC_FUNC_IMPL(__imp__sub_825B81A8) {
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
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// bl 0x829137c0
	ctx.lr = 0x825B81C8;
	sub_829137C0(ctx, base);
	// lwz r11,0(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,180(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 180);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// lwz r30,72(r31)
	ctx.r30.u64 = PPC_LOAD_U32(ctx.r31.u32 + 72);
	// bctrl 
	ctx.lr = 0x825B81E0;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// bl 0x82926990
	ctx.lr = 0x825B81F0;
	sub_82926990(ctx, base);
	// li r9,-1
	ctx.r9.s64 = -1;
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// stw r9,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r9.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r8,7008
	ctx.r4.s64 = ctx.r8.s64 + 7008;
	// addi r3,r1,88
	ctx.r3.s64 = ctx.r1.s64 + 88;
	// bl 0x82949c40
	ctx.lr = 0x825B820C;
	sub_82949C40(ctx, base);
	// lwz r3,80(r1)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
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

__attribute__((alias("__imp__sub_825B8228"))) PPC_WEAK_FUNC(sub_825B8228);
PPC_FUNC_IMPL(__imp__sub_825B8228) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// bl 0x82926358
	ctx.lr = 0x825B8240;
	sub_82926358(ctx, base);
	// lwz r3,120(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 120);
	// bl 0x8254bfb8
	ctx.lr = 0x825B8248;
	sub_8254BFB8(ctx, base);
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

__attribute__((alias("__imp__sub_825B825C"))) PPC_WEAK_FUNC(sub_825B825C);
PPC_FUNC_IMPL(__imp__sub_825B825C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8260"))) PPC_WEAK_FUNC(sub_825B8260);
PPC_FUNC_IMPL(__imp__sub_825B8260) {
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
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// lwz r11,21028(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 21028);
	// addi r3,r11,11592
	ctx.r3.s64 = ctx.r11.s64 + 11592;
	// bl 0x824baab0
	ctx.lr = 0x825B8288;
	sub_824BAAB0(ctx, base);
	// li r10,1
	ctx.r10.s64 = 1;
	// lwz r3,132(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 132);
	// stb r10,68(r31)
	PPC_STORE_U8(ctx.r31.u32 + 68, ctx.r10.u8);
	// lwz r9,0(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r8,84(r9)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r9.u32 + 84);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x825B82A4;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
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

__attribute__((alias("__imp__sub_825B82B8"))) PPC_WEAK_FUNC(sub_825B82B8);
PPC_FUNC_IMPL(__imp__sub_825B82B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lwz r11,0(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 0);
	// stw r11,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// lwz r10,4(r4)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// stw r10,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r10.u32);
	// lwz r9,8(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 8);
	// stw r9,8(r3)
	PPC_STORE_U32(ctx.r3.u32 + 8, ctx.r9.u32);
	// lwz r8,12(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 12);
	// stw r8,12(r3)
	PPC_STORE_U32(ctx.r3.u32 + 12, ctx.r8.u32);
	// lwz r7,16(r4)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r4.u32 + 16);
	// stw r7,16(r3)
	PPC_STORE_U32(ctx.r3.u32 + 16, ctx.r7.u32);
	// lwz r6,20(r4)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r4.u32 + 20);
	// stw r6,20(r3)
	PPC_STORE_U32(ctx.r3.u32 + 20, ctx.r6.u32);
	// lwz r5,24(r4)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r4.u32 + 24);
	// stw r5,24(r3)
	PPC_STORE_U32(ctx.r3.u32 + 24, ctx.r5.u32);
	// lwz r11,28(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 28);
	// stw r11,28(r3)
	PPC_STORE_U32(ctx.r3.u32 + 28, ctx.r11.u32);
	// ld r10,32(r4)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r4.u32 + 32);
	// std r10,32(r3)
	PPC_STORE_U64(ctx.r3.u32 + 32, ctx.r10.u64);
	// ld r9,40(r4)
	ctx.r9.u64 = PPC_LOAD_U64(ctx.r4.u32 + 40);
	// std r9,40(r3)
	PPC_STORE_U64(ctx.r3.u32 + 40, ctx.r9.u64);
	// lwz r8,48(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 48);
	// stw r8,48(r3)
	PPC_STORE_U32(ctx.r3.u32 + 48, ctx.r8.u32);
	// lbz r7,52(r4)
	ctx.r7.u64 = PPC_LOAD_U8(ctx.r4.u32 + 52);
	// stb r7,52(r3)
	PPC_STORE_U8(ctx.r3.u32 + 52, ctx.r7.u8);
	// lwz r6,56(r4)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r4.u32 + 56);
	// stw r6,56(r3)
	PPC_STORE_U32(ctx.r3.u32 + 56, ctx.r6.u32);
	// lfs f0,60(r4)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 60);
	ctx.f0.f64 = double(temp.f32);
	// stfs f0,60(r3)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r3.u32 + 60, temp.u32);
	// lwz r5,64(r4)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r4.u32 + 64);
	// stw r5,64(r3)
	PPC_STORE_U32(ctx.r3.u32 + 64, ctx.r5.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8334"))) PPC_WEAK_FUNC(sub_825B8334);
PPC_FUNC_IMPL(__imp__sub_825B8334) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8338"))) PPC_WEAK_FUNC(sub_825B8338);
PPC_FUNC_IMPL(__imp__sub_825B8338) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,984(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 984);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,88(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 88);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctr 
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

__attribute__((alias("__imp__sub_825B834C"))) PPC_WEAK_FUNC(sub_825B834C);
PPC_FUNC_IMPL(__imp__sub_825B834C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8350"))) PPC_WEAK_FUNC(sub_825B8350);
PPC_FUNC_IMPL(__imp__sub_825B8350) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lwz r11,984(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 984);
	// addic r10,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r10.s64 = ctx.r11.s64 + -1;
	// subfe r3,r10,r11
	temp.u8 = (~ctx.r10.u32 + ctx.r11.u32 < ~ctx.r10.u32) | (~ctx.r10.u32 + ctx.r11.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r3.u64 = ~ctx.r10.u64 + ctx.r11.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8360"))) PPC_WEAK_FUNC(sub_825B8360);
PPC_FUNC_IMPL(__imp__sub_825B8360) {
	PPC_FUNC_PROLOGUE();
	// lbz r10,192(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 192);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b8374
	if (ctx.cr6.eq) goto loc_825B8374;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B8374:
	// lbz r10,248(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 248);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b8384
	if (ctx.cr6.eq) goto loc_825B8384;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8384:
	// lbz r10,304(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 304);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b8394
	if (ctx.cr6.eq) goto loc_825B8394;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8394:
	// lbz r10,368(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 368);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b83a4
	if (ctx.cr6.eq) goto loc_825B83A4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B83A4:
	// lbz r10,424(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 424);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b83b4
	if (ctx.cr6.eq) goto loc_825B83B4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B83B4:
	// lbz r10,480(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 480);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b83c4
	if (ctx.cr6.eq) goto loc_825B83C4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B83C4:
	// lbz r10,536(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 536);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b83d4
	if (ctx.cr6.eq) goto loc_825B83D4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B83D4:
	// lbz r10,592(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 592);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B83EC"))) PPC_WEAK_FUNC(sub_825B83EC);
PPC_FUNC_IMPL(__imp__sub_825B83EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B83F0"))) PPC_WEAK_FUNC(sub_825B83F0);
PPC_FUNC_IMPL(__imp__sub_825B83F0) {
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
	// lbz r11,648(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 648);
	// li r9,0
	ctx.r9.s64 = 0;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b8410
	if (ctx.cr6.eq) goto loc_825B8410;
	// li r9,1
	ctx.r9.s64 = 1;
loc_825B8410:
	// lbz r11,704(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 704);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b8420
	if (ctx.cr6.eq) goto loc_825B8420;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
loc_825B8420:
	// lbz r11,760(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 760);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b8430
	if (ctx.cr6.eq) goto loc_825B8430;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
loc_825B8430:
	// lbz r11,816(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 816);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b8440
	if (ctx.cr6.eq) goto loc_825B8440;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
loc_825B8440:
	// lbz r11,872(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 872);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b8450
	if (ctx.cr6.eq) goto loc_825B8450;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
loc_825B8450:
	// lbz r11,928(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 928);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b8460
	if (ctx.cr6.eq) goto loc_825B8460;
	// addi r9,r9,1
	ctx.r9.s64 = ctx.r9.s64 + 1;
loc_825B8460:
	// bl 0x825b8360
	ctx.lr = 0x825B8464;
	sub_825B8360(ctx, base);
	// add r3,r3,r9
	ctx.r3.u64 = ctx.r3.u64 + ctx.r9.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8478"))) PPC_WEAK_FUNC(sub_825B8478);
PPC_FUNC_IMPL(__imp__sub_825B8478) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,544(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 544);
	// lwz r11,600(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 600);
	// lwz r9,488(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 488);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,432(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 432);
	// lwz r7,376(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 376);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lwz r8,312(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 312);
	// lwz r9,256(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 256);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,200(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 200);
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B84B8"))) PPC_WEAK_FUNC(sub_825B84B8);
PPC_FUNC_IMPL(__imp__sub_825B84B8) {
	PPC_FUNC_PROLOGUE();
	// lwz r9,880(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 880);
	// lwz r11,936(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 936);
	// lwz r10,824(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 824);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lwz r8,768(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 768);
	// lwz r9,712(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 712);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,656(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 656);
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B84E8"))) PPC_WEAK_FUNC(sub_825B84E8);
PPC_FUNC_IMPL(__imp__sub_825B84E8) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,540(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 540);
	// lwz r11,596(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 596);
	// lwz r9,484(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 484);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,428(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 428);
	// lwz r7,372(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 372);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lwz r8,308(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 308);
	// lwz r9,252(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 252);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,196(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 196);
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8528"))) PPC_WEAK_FUNC(sub_825B8528);
PPC_FUNC_IMPL(__imp__sub_825B8528) {
	PPC_FUNC_PROLOGUE();
	// lwz r9,876(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 876);
	// lwz r11,932(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 932);
	// lwz r10,820(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 820);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lwz r8,764(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 764);
	// lwz r9,708(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 708);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,652(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 652);
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8558"))) PPC_WEAK_FUNC(sub_825B8558);
PPC_FUNC_IMPL(__imp__sub_825B8558) {
	PPC_FUNC_PROLOGUE();
	// lwz r9,880(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 880);
	// lwz r11,936(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 936);
	// lwz r10,824(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 824);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lwz r7,768(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 768);
	// lwz r8,712(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 712);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r9,656(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 656);
	// lwz r10,600(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 600);
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// lwz r4,544(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 544);
	// lwz r5,488(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 488);
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// lwz r6,432(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 432);
	// lwz r7,376(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 376);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lwz r8,312(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 312);
	// lwz r9,256(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 256);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,200(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 200);
	// add r11,r11,r4
	ctx.r11.u64 = ctx.r11.u64 + ctx.r4.u64;
	// add r11,r11,r5
	ctx.r11.u64 = ctx.r11.u64 + ctx.r5.u64;
	// add r11,r11,r6
	ctx.r11.u64 = ctx.r11.u64 + ctx.r6.u64;
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B85C8"))) PPC_WEAK_FUNC(sub_825B85C8);
PPC_FUNC_IMPL(__imp__sub_825B85C8) {
	PPC_FUNC_PROLOGUE();
	// lwz r9,876(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 876);
	// lwz r11,932(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 932);
	// lwz r10,820(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 820);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lwz r7,764(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 764);
	// lwz r8,708(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 708);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r9,652(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 652);
	// lwz r10,596(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 596);
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// lwz r4,540(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 540);
	// lwz r5,484(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 484);
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// lwz r6,428(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 428);
	// lwz r7,372(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 372);
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lwz r8,308(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 308);
	// lwz r9,252(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 252);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,196(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 196);
	// add r11,r11,r4
	ctx.r11.u64 = ctx.r11.u64 + ctx.r4.u64;
	// add r11,r11,r5
	ctx.r11.u64 = ctx.r11.u64 + ctx.r5.u64;
	// add r11,r11,r6
	ctx.r11.u64 = ctx.r11.u64 + ctx.r6.u64;
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8638"))) PPC_WEAK_FUNC(sub_825B8638);
PPC_FUNC_IMPL(__imp__sub_825B8638) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,204(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 204);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b864c
	if (!ctx.cr6.eq) goto loc_825B864C;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B864C:
	// lwz r10,316(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 316);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b865c
	if (!ctx.cr6.eq) goto loc_825B865C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B865C:
	// lwz r10,380(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 380);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b866c
	if (!ctx.cr6.eq) goto loc_825B866C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B866C:
	// lwz r10,492(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 492);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b867c
	if (!ctx.cr6.eq) goto loc_825B867C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B867C:
	// lwz r10,548(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 548);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8694"))) PPC_WEAK_FUNC(sub_825B8694);
PPC_FUNC_IMPL(__imp__sub_825B8694) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8698"))) PPC_WEAK_FUNC(sub_825B8698);
PPC_FUNC_IMPL(__imp__sub_825B8698) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,204(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 204);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b86ac
	if (!ctx.cr6.eq) goto loc_825B86AC;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B86AC:
	// lwz r10,316(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 316);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b86bc
	if (!ctx.cr6.eq) goto loc_825B86BC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B86BC:
	// lwz r10,380(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 380);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b86cc
	if (!ctx.cr6.eq) goto loc_825B86CC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B86CC:
	// lwz r10,492(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 492);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b86dc
	if (!ctx.cr6.eq) goto loc_825B86DC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B86DC:
	// lwz r10,548(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 548);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B86F4"))) PPC_WEAK_FUNC(sub_825B86F4);
PPC_FUNC_IMPL(__imp__sub_825B86F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B86F8"))) PPC_WEAK_FUNC(sub_825B86F8);
PPC_FUNC_IMPL(__imp__sub_825B86F8) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,204(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 204);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b870c
	if (!ctx.cr6.eq) goto loc_825B870C;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B870C:
	// lwz r10,316(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 316);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b871c
	if (!ctx.cr6.eq) goto loc_825B871C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B871C:
	// lwz r10,380(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 380);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b872c
	if (!ctx.cr6.eq) goto loc_825B872C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B872C:
	// lwz r10,492(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 492);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b873c
	if (!ctx.cr6.eq) goto loc_825B873C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B873C:
	// lwz r10,548(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 548);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8754"))) PPC_WEAK_FUNC(sub_825B8754);
PPC_FUNC_IMPL(__imp__sub_825B8754) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8758"))) PPC_WEAK_FUNC(sub_825B8758);
PPC_FUNC_IMPL(__imp__sub_825B8758) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,660(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 660);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b876c
	if (!ctx.cr6.eq) goto loc_825B876C;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B876C:
	// lwz r10,716(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 716);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b877c
	if (!ctx.cr6.eq) goto loc_825B877C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B877C:
	// lwz r10,772(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 772);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b878c
	if (!ctx.cr6.eq) goto loc_825B878C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B878C:
	// lwz r10,828(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 828);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b879c
	if (!ctx.cr6.eq) goto loc_825B879C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B879C:
	// lwz r10,884(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 884);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b87ac
	if (!ctx.cr6.eq) goto loc_825B87AC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B87AC:
	// lwz r10,940(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 940);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B87C4"))) PPC_WEAK_FUNC(sub_825B87C4);
PPC_FUNC_IMPL(__imp__sub_825B87C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B87C8"))) PPC_WEAK_FUNC(sub_825B87C8);
PPC_FUNC_IMPL(__imp__sub_825B87C8) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,660(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 660);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b87dc
	if (!ctx.cr6.eq) goto loc_825B87DC;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B87DC:
	// lwz r10,716(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 716);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b87ec
	if (!ctx.cr6.eq) goto loc_825B87EC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B87EC:
	// lwz r10,772(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 772);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b87fc
	if (!ctx.cr6.eq) goto loc_825B87FC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B87FC:
	// lwz r10,828(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 828);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b880c
	if (!ctx.cr6.eq) goto loc_825B880C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B880C:
	// lwz r10,884(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 884);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b881c
	if (!ctx.cr6.eq) goto loc_825B881C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B881C:
	// lwz r10,940(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 940);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8834"))) PPC_WEAK_FUNC(sub_825B8834);
PPC_FUNC_IMPL(__imp__sub_825B8834) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8838"))) PPC_WEAK_FUNC(sub_825B8838);
PPC_FUNC_IMPL(__imp__sub_825B8838) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,660(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 660);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b884c
	if (!ctx.cr6.eq) goto loc_825B884C;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B884C:
	// lwz r10,716(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 716);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b885c
	if (!ctx.cr6.eq) goto loc_825B885C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B885C:
	// lwz r10,772(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 772);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b886c
	if (!ctx.cr6.eq) goto loc_825B886C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B886C:
	// lwz r10,828(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 828);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b887c
	if (!ctx.cr6.eq) goto loc_825B887C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B887C:
	// lwz r10,884(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 884);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b888c
	if (!ctx.cr6.eq) goto loc_825B888C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B888C:
	// lwz r10,940(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 940);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B88A4"))) PPC_WEAK_FUNC(sub_825B88A4);
PPC_FUNC_IMPL(__imp__sub_825B88A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B88A8"))) PPC_WEAK_FUNC(sub_825B88A8);
PPC_FUNC_IMPL(__imp__sub_825B88A8) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,204(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 204);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// blt cr6,0x825b88bc
	if (ctx.cr6.lt) goto loc_825B88BC;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B88BC:
	// lwz r10,316(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 316);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// blt cr6,0x825b88cc
	if (ctx.cr6.lt) goto loc_825B88CC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B88CC:
	// lwz r10,380(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 380);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// blt cr6,0x825b88dc
	if (ctx.cr6.lt) goto loc_825B88DC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B88DC:
	// lwz r10,492(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 492);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// blt cr6,0x825b88ec
	if (ctx.cr6.lt) goto loc_825B88EC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B88EC:
	// lwz r10,548(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 548);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// blt cr6,0x825b88fc
	if (ctx.cr6.lt) goto loc_825B88FC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B88FC:
	// lwz r10,660(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 660);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// blt cr6,0x825b890c
	if (ctx.cr6.lt) goto loc_825B890C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B890C:
	// lwz r10,716(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 716);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// blt cr6,0x825b891c
	if (ctx.cr6.lt) goto loc_825B891C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B891C:
	// lwz r10,772(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 772);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// blt cr6,0x825b892c
	if (ctx.cr6.lt) goto loc_825B892C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B892C:
	// lwz r10,828(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 828);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// blt cr6,0x825b893c
	if (ctx.cr6.lt) goto loc_825B893C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B893C:
	// lwz r10,884(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 884);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// blt cr6,0x825b894c
	if (ctx.cr6.lt) goto loc_825B894C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B894C:
	// lwz r10,940(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 940);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bgelr cr6
	if (!ctx.cr6.lt) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8964"))) PPC_WEAK_FUNC(sub_825B8964);
PPC_FUNC_IMPL(__imp__sub_825B8964) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8968"))) PPC_WEAK_FUNC(sub_825B8968);
PPC_FUNC_IMPL(__imp__sub_825B8968) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,204(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 204);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// blt cr6,0x825b897c
	if (ctx.cr6.lt) goto loc_825B897C;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B897C:
	// lwz r10,316(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 316);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// blt cr6,0x825b898c
	if (ctx.cr6.lt) goto loc_825B898C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B898C:
	// lwz r10,380(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 380);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// blt cr6,0x825b899c
	if (ctx.cr6.lt) goto loc_825B899C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B899C:
	// lwz r10,492(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 492);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// blt cr6,0x825b89ac
	if (ctx.cr6.lt) goto loc_825B89AC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B89AC:
	// lwz r10,548(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 548);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// blt cr6,0x825b89bc
	if (ctx.cr6.lt) goto loc_825B89BC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B89BC:
	// lwz r10,660(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 660);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// blt cr6,0x825b89cc
	if (ctx.cr6.lt) goto loc_825B89CC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B89CC:
	// lwz r10,716(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 716);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// blt cr6,0x825b89dc
	if (ctx.cr6.lt) goto loc_825B89DC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B89DC:
	// lwz r10,772(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 772);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// blt cr6,0x825b89ec
	if (ctx.cr6.lt) goto loc_825B89EC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B89EC:
	// lwz r10,828(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 828);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// blt cr6,0x825b89fc
	if (ctx.cr6.lt) goto loc_825B89FC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B89FC:
	// lwz r10,884(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 884);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// blt cr6,0x825b8a0c
	if (ctx.cr6.lt) goto loc_825B8A0C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8A0C:
	// lwz r10,940(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 940);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bgelr cr6
	if (!ctx.cr6.lt) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8A24"))) PPC_WEAK_FUNC(sub_825B8A24);
PPC_FUNC_IMPL(__imp__sub_825B8A24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8A28"))) PPC_WEAK_FUNC(sub_825B8A28);
PPC_FUNC_IMPL(__imp__sub_825B8A28) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,204(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 204);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b8a3c
	if (!ctx.cr6.eq) goto loc_825B8A3C;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B8A3C:
	// lwz r10,316(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 316);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b8a4c
	if (!ctx.cr6.eq) goto loc_825B8A4C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8A4C:
	// lwz r10,380(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 380);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b8a5c
	if (!ctx.cr6.eq) goto loc_825B8A5C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8A5C:
	// lwz r10,492(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 492);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b8a6c
	if (!ctx.cr6.eq) goto loc_825B8A6C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8A6C:
	// lwz r10,548(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 548);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b8a7c
	if (!ctx.cr6.eq) goto loc_825B8A7C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8A7C:
	// lwz r10,660(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 660);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b8a8c
	if (!ctx.cr6.eq) goto loc_825B8A8C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8A8C:
	// lwz r10,716(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 716);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b8a9c
	if (!ctx.cr6.eq) goto loc_825B8A9C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8A9C:
	// lwz r10,772(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 772);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b8aac
	if (!ctx.cr6.eq) goto loc_825B8AAC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8AAC:
	// lwz r10,828(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 828);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b8abc
	if (!ctx.cr6.eq) goto loc_825B8ABC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8ABC:
	// lwz r10,884(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 884);
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// bne cr6,0x825b8acc
	if (!ctx.cr6.eq) goto loc_825B8ACC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8ACC:
	// lwz r10,940(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 940);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,3
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 3, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8AE4"))) PPC_WEAK_FUNC(sub_825B8AE4);
PPC_FUNC_IMPL(__imp__sub_825B8AE4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8AE8"))) PPC_WEAK_FUNC(sub_825B8AE8);
PPC_FUNC_IMPL(__imp__sub_825B8AE8) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,204(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 204);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b8afc
	if (!ctx.cr6.eq) goto loc_825B8AFC;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B8AFC:
	// lwz r10,316(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 316);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b8b0c
	if (!ctx.cr6.eq) goto loc_825B8B0C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8B0C:
	// lwz r10,380(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 380);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b8b1c
	if (!ctx.cr6.eq) goto loc_825B8B1C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8B1C:
	// lwz r10,492(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 492);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b8b2c
	if (!ctx.cr6.eq) goto loc_825B8B2C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8B2C:
	// lwz r10,548(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 548);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b8b3c
	if (!ctx.cr6.eq) goto loc_825B8B3C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8B3C:
	// lwz r10,660(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 660);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b8b4c
	if (!ctx.cr6.eq) goto loc_825B8B4C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8B4C:
	// lwz r10,716(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 716);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b8b5c
	if (!ctx.cr6.eq) goto loc_825B8B5C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8B5C:
	// lwz r10,772(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 772);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b8b6c
	if (!ctx.cr6.eq) goto loc_825B8B6C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8B6C:
	// lwz r10,828(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 828);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b8b7c
	if (!ctx.cr6.eq) goto loc_825B8B7C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8B7C:
	// lwz r10,884(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 884);
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// bne cr6,0x825b8b8c
	if (!ctx.cr6.eq) goto loc_825B8B8C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8B8C:
	// lwz r10,940(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 940);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,2
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 2, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8BA4"))) PPC_WEAK_FUNC(sub_825B8BA4);
PPC_FUNC_IMPL(__imp__sub_825B8BA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8BA8"))) PPC_WEAK_FUNC(sub_825B8BA8);
PPC_FUNC_IMPL(__imp__sub_825B8BA8) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,204(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 204);
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b8bbc
	if (!ctx.cr6.eq) goto loc_825B8BBC;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B8BBC:
	// lwz r10,316(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 316);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b8bcc
	if (!ctx.cr6.eq) goto loc_825B8BCC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8BCC:
	// lwz r10,380(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 380);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b8bdc
	if (!ctx.cr6.eq) goto loc_825B8BDC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8BDC:
	// lwz r10,492(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 492);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b8bec
	if (!ctx.cr6.eq) goto loc_825B8BEC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8BEC:
	// lwz r10,548(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 548);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b8bfc
	if (!ctx.cr6.eq) goto loc_825B8BFC;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8BFC:
	// lwz r10,660(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 660);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b8c0c
	if (!ctx.cr6.eq) goto loc_825B8C0C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8C0C:
	// lwz r10,716(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 716);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b8c1c
	if (!ctx.cr6.eq) goto loc_825B8C1C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8C1C:
	// lwz r10,772(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 772);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b8c2c
	if (!ctx.cr6.eq) goto loc_825B8C2C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8C2C:
	// lwz r10,828(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 828);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b8c3c
	if (!ctx.cr6.eq) goto loc_825B8C3C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8C3C:
	// lwz r10,884(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 884);
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// bne cr6,0x825b8c4c
	if (!ctx.cr6.eq) goto loc_825B8C4C;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8C4C:
	// lwz r10,940(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 940);
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmpwi cr6,r10,1
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 1, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8C64"))) PPC_WEAK_FUNC(sub_825B8C64);
PPC_FUNC_IMPL(__imp__sub_825B8C64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8C68"))) PPC_WEAK_FUNC(sub_825B8C68);
PPC_FUNC_IMPL(__imp__sub_825B8C68) {
	PPC_FUNC_PROLOGUE();
	// std r30,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r30.u64);
	// std r31,-8(r1)
	PPC_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// lwz r11,1492(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1492);
	// cmpwi cr6,r11,19
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 19, ctx.xer);
	// bge cr6,0x825b8cf0
	if (!ctx.cr6.lt) goto loc_825B8CF0;
	// rlwinm r10,r11,1,0,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 1) & 0xFFFFFFFE;
	// addi r31,r11,1
	ctx.r31.s64 = ctx.r11.s64 + 1;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// li r30,2
	ctx.r30.s64 = 2;
	// stw r31,1492(r3)
	PPC_STORE_U32(ctx.r3.u32 + 1492, ctx.r31.u32);
	// rlwinm r11,r11,3,0,28
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 3) & 0xFFFFFFF8;
	// extsb r9,r9
	ctx.r9.s64 = ctx.r9.s8;
	// add r11,r11,r3
	ctx.r11.u64 = ctx.r11.u64 + ctx.r3.u64;
	// li r31,1
	ctx.r31.s64 = 1;
	// cmpwi cr6,r9,89
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 89, ctx.xer);
	// addi r10,r11,1012
	ctx.r10.s64 = ctx.r11.s64 + 1012;
	// stw r4,1012(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1012, ctx.r4.u32);
	// stw r5,1016(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1016, ctx.r5.u32);
	// stw r6,1020(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1020, ctx.r6.u32);
	// stw r7,1024(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1024, ctx.r7.u32);
	// stw r8,1028(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1028, ctx.r8.u32);
	// stw r30,1032(r11)
	PPC_STORE_U32(ctx.r11.u32 + 1032, ctx.r30.u32);
	// bne cr6,0x825b8cc8
	if (!ctx.cr6.eq) goto loc_825B8CC8;
	// stw r31,20(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20, ctx.r31.u32);
loc_825B8CC8:
	// cmpwi cr6,r9,121
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 121, ctx.xer);
	// bne cr6,0x825b8cd4
	if (!ctx.cr6.eq) goto loc_825B8CD4;
	// stw r31,20(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20, ctx.r31.u32);
loc_825B8CD4:
	// li r11,0
	ctx.r11.s64 = 0;
	// cmpwi cr6,r9,78
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 78, ctx.xer);
	// bne cr6,0x825b8ce4
	if (!ctx.cr6.eq) goto loc_825B8CE4;
	// stw r11,20(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20, ctx.r11.u32);
loc_825B8CE4:
	// cmpwi cr6,r9,110
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 110, ctx.xer);
	// bne cr6,0x825b8cf0
	if (!ctx.cr6.eq) goto loc_825B8CF0;
	// stw r11,20(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20, ctx.r11.u32);
loc_825B8CF0:
	// ld r30,-16(r1)
	ctx.r30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// ld r31,-8(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8CFC"))) PPC_WEAK_FUNC(sub_825B8CFC);
PPC_FUNC_IMPL(__imp__sub_825B8CFC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8D00"))) PPC_WEAK_FUNC(sub_825B8D00);
PPC_FUNC_IMPL(__imp__sub_825B8D00) {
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
	// lwz r10,936(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 936);
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// lwz r11,880(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 880);
	// li r30,0
	ctx.r30.s64 = 0;
	// lwz r8,824(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 824);
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r6,768(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 768);
	// lwz r7,712(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 712);
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// lwz r8,656(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 656);
	// lwz r10,600(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 600);
	// add r11,r11,r6
	ctx.r11.u64 = ctx.r11.u64 + ctx.r6.u64;
	// lwz r31,544(r3)
	ctx.r31.u64 = PPC_LOAD_U32(ctx.r3.u32 + 544);
	// lwz r4,488(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 488);
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// lwz r5,432(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 432);
	// lwz r6,376(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 376);
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// lwz r7,312(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 312);
	// lwz r8,256(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 256);
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,200(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 200);
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// add r11,r11,r4
	ctx.r11.u64 = ctx.r11.u64 + ctx.r4.u64;
	// add r11,r11,r5
	ctx.r11.u64 = ctx.r11.u64 + ctx.r5.u64;
	// add r11,r11,r6
	ctx.r11.u64 = ctx.r11.u64 + ctx.r6.u64;
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// add r11,r11,r8
	ctx.r11.u64 = ctx.r11.u64 + ctx.r8.u64;
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// bl 0x825b8ba8
	ctx.lr = 0x825B8D8C;
	sub_825B8BA8(ctx, base);
	// mr r7,r3
	ctx.r7.u64 = ctx.r3.u64;
	// mr r3,r9
	ctx.r3.u64 = ctx.r9.u64;
	// bl 0x825b8ae8
	ctx.lr = 0x825B8D98;
	sub_825B8AE8(ctx, base);
	// mr r8,r3
	ctx.r8.u64 = ctx.r3.u64;
	// mr r3,r9
	ctx.r3.u64 = ctx.r9.u64;
	// bl 0x825b8a28
	ctx.lr = 0x825B8DA4;
	sub_825B8A28(ctx, base);
	// lwz r11,1492(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 1492);
	// lbz r5,978(r9)
	ctx.r5.u64 = PPC_LOAD_U8(ctx.r9.u32 + 978);
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x825b8e40
	if (!ctx.cr6.gt) goto loc_825B8E40;
	// addi r10,r9,1024
	ctx.r10.s64 = ctx.r9.s64 + 1024;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// li r4,1
	ctx.r4.s64 = 1;
loc_825B8DC0:
	// lwz r11,-12(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -12);
	// cmpw cr6,r11,r6
	ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r6.s32, ctx.xer);
	// bgt cr6,0x825b8e38
	if (ctx.cr6.gt) goto loc_825B8E38;
	// lwz r11,8(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 8);
	// cmpwi cr6,r11,1
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
	// bne cr6,0x825b8de4
	if (!ctx.cr6.eq) goto loc_825B8DE4;
	// clrlwi r9,r5,24
	ctx.r9.u64 = ctx.r5.u32 & 0xFF;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x825b8e38
	if (ctx.cr6.eq) goto loc_825B8E38;
loc_825B8DE4:
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x825b8df8
	if (!ctx.cr6.eq) goto loc_825B8DF8;
	// clrlwi r11,r5,24
	ctx.r11.u64 = ctx.r5.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x825b8e38
	if (!ctx.cr6.eq) goto loc_825B8E38;
loc_825B8DF8:
	// lwz r11,0(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 0);
	// cmpw cr6,r11,r3
	ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r3.s32, ctx.xer);
	// bgt cr6,0x825b8e38
	if (ctx.cr6.gt) goto loc_825B8E38;
	// subf r9,r11,r3
	ctx.r9.s64 = ctx.r3.s64 - ctx.r11.s64;
	// lwz r11,-4(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -4);
	// add r9,r9,r8
	ctx.r9.u64 = ctx.r9.u64 + ctx.r8.u64;
	// cmpw cr6,r11,r9
	ctx.cr6.compare<int32_t>(ctx.r11.s32, ctx.r9.s32, ctx.xer);
	// bgt cr6,0x825b8e38
	if (ctx.cr6.gt) goto loc_825B8E38;
	// subf r11,r11,r9
	ctx.r11.s64 = ctx.r9.s64 - ctx.r11.s64;
	// lwz r9,-8(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + -8);
	// add r11,r11,r7
	ctx.r11.u64 = ctx.r11.u64 + ctx.r7.u64;
	// cmpw cr6,r9,r11
	ctx.cr6.compare<int32_t>(ctx.r9.s32, ctx.r11.s32, ctx.xer);
	// bgt cr6,0x825b8e38
	if (ctx.cr6.gt) goto loc_825B8E38;
	// lwz r11,4(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// slw r9,r4,r11
	ctx.r9.u64 = ctx.r11.u8 & 0x20 ? 0 : (ctx.r4.u32 << (ctx.r11.u8 & 0x3F));
	// or r30,r9,r30
	ctx.r30.u64 = ctx.r9.u64 | ctx.r30.u64;
loc_825B8E38:
	// addi r10,r10,24
	ctx.r10.s64 = ctx.r10.s64 + 24;
	// bdnz 0x825b8dc0
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_825B8DC0;
loc_825B8E40:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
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

__attribute__((alias("__imp__sub_825B8E5C"))) PPC_WEAK_FUNC(sub_825B8E5C);
PPC_FUNC_IMPL(__imp__sub_825B8E5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B8E60"))) PPC_WEAK_FUNC(sub_825B8E60);
PPC_FUNC_IMPL(__imp__sub_825B8E60) {
	PPC_FUNC_PROLOGUE();
	// std r30,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r30.u64);
	// std r31,-8(r1)
	PPC_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// lwz r31,1492(r3)
	ctx.r31.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1492);
	// li r10,0
	ctx.r10.s64 = 0;
	// lbz r30,978(r3)
	ctx.r30.u64 = PPC_LOAD_U8(ctx.r3.u32 + 978);
	// cmpwi cr6,r31,0
	ctx.cr6.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
	// ble cr6,0x825b8f14
	if (!ctx.cr6.gt) goto loc_825B8F14;
	// addi r11,r3,1032
	ctx.r11.s64 = ctx.r3.s64 + 1032;
loc_825B8E80:
	// lwz r9,-4(r11)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r11.u32 + -4);
	// cmpw cr6,r9,r4
	ctx.cr6.compare<int32_t>(ctx.r9.s32, ctx.r4.s32, ctx.xer);
	// bne cr6,0x825b8eb8
	if (!ctx.cr6.eq) goto loc_825B8EB8;
	// lwz r9,0(r11)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// cmpwi cr6,r9,1
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 1, ctx.xer);
	// bne cr6,0x825b8ea4
	if (!ctx.cr6.eq) goto loc_825B8EA4;
	// clrlwi r3,r30,24
	ctx.r3.u64 = ctx.r30.u32 & 0xFF;
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b8eb8
	if (ctx.cr6.eq) goto loc_825B8EB8;
loc_825B8EA4:
	// cmpwi cr6,r9,0
	ctx.cr6.compare<int32_t>(ctx.r9.s32, 0, ctx.xer);
	// bne cr6,0x825b8ed4
	if (!ctx.cr6.eq) goto loc_825B8ED4;
	// clrlwi r9,r30,24
	ctx.r9.u64 = ctx.r30.u32 & 0xFF;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x825b8ed4
	if (ctx.cr6.eq) goto loc_825B8ED4;
loc_825B8EB8:
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// addi r11,r11,24
	ctx.r11.s64 = ctx.r11.s64 + 24;
	// cmpw cr6,r10,r31
	ctx.cr6.compare<int32_t>(ctx.r10.s32, ctx.r31.s32, ctx.xer);
	// blt cr6,0x825b8e80
	if (ctx.cr6.lt) goto loc_825B8E80;
	// ld r30,-16(r1)
	ctx.r30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// ld r31,-8(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
loc_825B8ED4:
	// cmplwi cr6,r5,0
	ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x825b8ee4
	if (ctx.cr6.eq) goto loc_825B8EE4;
	// lwz r10,-20(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + -20);
	// stw r10,0(r5)
	PPC_STORE_U32(ctx.r5.u32 + 0, ctx.r10.u32);
loc_825B8EE4:
	// cmplwi cr6,r6,0
	ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
	// beq cr6,0x825b8ef4
	if (ctx.cr6.eq) goto loc_825B8EF4;
	// lwz r10,-16(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + -16);
	// stw r10,0(r6)
	PPC_STORE_U32(ctx.r6.u32 + 0, ctx.r10.u32);
loc_825B8EF4:
	// cmplwi cr6,r7,0
	ctx.cr6.compare<uint32_t>(ctx.r7.u32, 0, ctx.xer);
	// beq cr6,0x825b8f04
	if (ctx.cr6.eq) goto loc_825B8F04;
	// lwz r10,-12(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + -12);
	// stw r10,0(r7)
	PPC_STORE_U32(ctx.r7.u32 + 0, ctx.r10.u32);
loc_825B8F04:
	// cmplwi cr6,r8,0
	ctx.cr6.compare<uint32_t>(ctx.r8.u32, 0, ctx.xer);
	// beq cr6,0x825b8f14
	if (ctx.cr6.eq) goto loc_825B8F14;
	// lwz r11,-8(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -8);
	// stw r11,0(r8)
	PPC_STORE_U32(ctx.r8.u32 + 0, ctx.r11.u32);
loc_825B8F14:
	// ld r30,-16(r1)
	ctx.r30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// ld r31,-8(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B8F20"))) PPC_WEAK_FUNC(sub_825B8F20);
PPC_FUNC_IMPL(__imp__sub_825B8F20) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// bl 0x825b8d00
	ctx.lr = 0x825B8F38;
	sub_825B8D00(ctx, base);
	// li r11,1
	ctx.r11.s64 = 1;
	// slw r10,r11,r31
	ctx.r10.u64 = ctx.r31.u8 & 0x20 ? 0 : (ctx.r11.u32 << (ctx.r31.u8 & 0x3F));
	// and r9,r3,r10
	ctx.r9.u64 = ctx.r3.u64 & ctx.r10.u64;
	// addic r8,r9,-1
	ctx.xer.ca = ctx.r9.u32 > 0;
	ctx.r8.s64 = ctx.r9.s64 + -1;
	// subfe r3,r8,r9
	temp.u8 = (~ctx.r8.u32 + ctx.r9.u32 < ~ctx.r8.u32) | (~ctx.r8.u32 + ctx.r9.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r3.u64 = ~ctx.r8.u64 + ctx.r9.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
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

__attribute__((alias("__imp__sub_825B8F60"))) PPC_WEAK_FUNC(sub_825B8F60);
PPC_FUNC_IMPL(__imp__sub_825B8F60) {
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
	// bl 0x825b8d00
	ctx.lr = 0x825B8F70;
	sub_825B8D00(ctx, base);
	// clrlwi r10,r3,31
	ctx.r10.u64 = ctx.r3.u32 & 0x1;
	// li r11,0
	ctx.r11.s64 = 0;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b8f84
	if (ctx.cr6.eq) goto loc_825B8F84;
	// li r11,1
	ctx.r11.s64 = 1;
loc_825B8F84:
	// rlwinm r10,r3,0,30,30
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x2;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b8f94
	if (ctx.cr6.eq) goto loc_825B8F94;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8F94:
	// rlwinm r10,r3,0,29,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x4;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b8fa4
	if (ctx.cr6.eq) goto loc_825B8FA4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8FA4:
	// rlwinm r10,r3,0,28,28
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x8;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b8fb4
	if (ctx.cr6.eq) goto loc_825B8FB4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8FB4:
	// rlwinm r10,r3,0,27,27
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x10;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b8fc4
	if (ctx.cr6.eq) goto loc_825B8FC4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8FC4:
	// rlwinm r10,r3,0,26,26
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x20;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b8fd4
	if (ctx.cr6.eq) goto loc_825B8FD4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8FD4:
	// rlwinm r10,r3,0,25,25
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x40;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x825b8fe4
	if (ctx.cr6.eq) goto loc_825B8FE4;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
loc_825B8FE4:
	// rlwinm r10,r3,0,24,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 0) & 0x80;
	// addi r3,r11,1
	ctx.r3.s64 = ctx.r11.s64 + 1;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x825b8ff8
	if (!ctx.cr6.eq) goto loc_825B8FF8;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
loc_825B8FF8:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B9008"))) PPC_WEAK_FUNC(sub_825B9008);
PPC_FUNC_IMPL(__imp__sub_825B9008) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,4(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,72(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 72);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825B9030;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r9,20(r31)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r31.u32 + 20);
	// srawi r8,r3,31
	ctx.xer.ca = (ctx.r3.s32 < 0) & ((ctx.r3.u32 & 0x7FFFFFFF) != 0);
	ctx.r8.s64 = ctx.r3.s32 >> 31;
	// subfc r6,r9,r3
	ctx.xer.ca = ctx.r3.u32 >= ctx.r9.u32;
	ctx.r6.s64 = ctx.r3.s64 - ctx.r9.s64;
	// rlwinm r7,r9,1,31,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 1) & 0x1;
	// adde r11,r7,r8
	temp.u8 = (ctx.r7.u32 + ctx.r8.u32 < ctx.r7.u32) | (ctx.r7.u32 + ctx.r8.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r11.u64 = ctx.r7.u64 + ctx.r8.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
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

__attribute__((alias("__imp__sub_825B905C"))) PPC_WEAK_FUNC(sub_825B905C);
PPC_FUNC_IMPL(__imp__sub_825B905C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B9060"))) PPC_WEAK_FUNC(sub_825B9060);
PPC_FUNC_IMPL(__imp__sub_825B9060) {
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
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,8(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825B907C;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B9090"))) PPC_WEAK_FUNC(sub_825B9090);
PPC_FUNC_IMPL(__imp__sub_825B9090) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,1580(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1580);
	// b 0x82234f18
	sub_82234F18(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_825B9098"))) PPC_WEAK_FUNC(sub_825B9098);
PPC_FUNC_IMPL(__imp__sub_825B9098) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,180(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 180);
	// lbz r11,367(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 367);
	// lbz r10,444(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 444);
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// stb r10,400(r11)
	PPC_STORE_U8(ctx.r11.u32 + 400, ctx.r10.u8);
	// lbz r9,444(r3)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r3.u32 + 444);
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x825b90dc
	if (ctx.cr6.eq) goto loc_825B90DC;
	// bl 0x827c8d88
	ctx.lr = 0x825B90D0;
	sub_827C8D88(ctx, base);
	// lbz r11,367(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 367);
	// add r11,r11,r31
	ctx.r11.u64 = ctx.r11.u64 + ctx.r31.u64;
	// stb r3,419(r11)
	PPC_STORE_U8(ctx.r11.u32 + 419, ctx.r3.u8);
loc_825B90DC:
	// lbz r11,367(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 367);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stb r11,367(r31)
	PPC_STORE_U8(ctx.r31.u32 + 367, ctx.r11.u8);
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

__attribute__((alias("__imp__sub_825B90FC"))) PPC_WEAK_FUNC(sub_825B90FC);
PPC_FUNC_IMPL(__imp__sub_825B90FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B9100"))) PPC_WEAK_FUNC(sub_825B9100);
PPC_FUNC_IMPL(__imp__sub_825B9100) {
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
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// lwz r10,1572(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1572);
	// cntlzw r9,r10
	ctx.r9.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// rlwinm r31,r9,27,31,31
	ctx.r31.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 27) & 0x1;
	// lwz r11,21028(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 21028);
	// lwz r3,11628(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 11628);
	// bl 0x826350d0
	ctx.lr = 0x825B912C;
	sub_826350D0(ctx, base);
	// mr r5,r31
	ctx.r5.u64 = ctx.r31.u64;
	// li r4,19
	ctx.r4.s64 = 19;
	// bl 0x824e97f0
	ctx.lr = 0x825B9138;
	sub_824E97F0(ctx, base);
	// fctidz f0,f1
	ctx.fpscr.disableFlushMode();
	ctx.f0.s64 = (ctx.f1.f64 > double(LLONG_MAX)) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f1.f64));
	// stfd f0,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.f0.u64);
	// lwz r3,84(r1)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r1.u32 + 84);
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

__attribute__((alias("__imp__sub_825B9158"))) PPC_WEAK_FUNC(sub_825B9158);
PPC_FUNC_IMPL(__imp__sub_825B9158) {
	PPC_FUNC_PROLOGUE();
	// lbz r3,367(r3)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r3.u32 + 367);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B9160"))) PPC_WEAK_FUNC(sub_825B9160);
PPC_FUNC_IMPL(__imp__sub_825B9160) {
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
	// li r11,-1
	ctx.r11.s64 = -1;
	// lwz r6,4(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4);
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// lwz r5,0(r4)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r4.u32 + 0);
	// stw r11,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r11.u32);
	// addi r4,r1,84
	ctx.r4.s64 = ctx.r1.s64 + 84;
	// stw r11,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r11.u32);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// bl 0x829413f0
	ctx.lr = 0x825B919C;
	sub_829413F0(ctx, base);
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// lwz r6,4(r31)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r31.u32 + 4);
	// lwz r5,0(r30)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r3,0(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// bl 0x829413f0
	ctx.lr = 0x825B91B0;
	sub_829413F0(ctx, base);
	// lwz r11,80(r1)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	// lwz r10,84(r1)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r1.u32 + 84);
	// subfc r9,r11,r10
	ctx.xer.ca = ctx.r10.u32 >= ctx.r11.u32;
	ctx.r9.s64 = ctx.r10.s64 - ctx.r11.s64;
	// eqv r8,r11,r10
	ctx.r8.u64 = ~(ctx.r11.u64 ^ ctx.r10.u64);
	// rlwinm r7,r8,1,31,31
	ctx.r7.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 1) & 0x1;
	// addze r6,r7
	temp.s64 = ctx.r7.s64 + ctx.xer.ca;
	ctx.xer.ca = temp.u32 < ctx.r7.u32;
	ctx.r6.s64 = temp.s64;
	// clrlwi r3,r6,31
	ctx.r3.u64 = ctx.r6.u32 & 0x1;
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

__attribute__((alias("__imp__sub_825B91E4"))) PPC_WEAK_FUNC(sub_825B91E4);
PPC_FUNC_IMPL(__imp__sub_825B91E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B91E8"))) PPC_WEAK_FUNC(sub_825B91E8);
PPC_FUNC_IMPL(__imp__sub_825B91E8) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,136(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 136);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b9208
	if (ctx.cr6.eq) goto loc_825B9208;
	// rotlwi r3,r11,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,48(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 48);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctr 
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
loc_825B9208:
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B9210"))) PPC_WEAK_FUNC(sub_825B9210);
PPC_FUNC_IMPL(__imp__sub_825B9210) {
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
	// lwz r4,80(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,1588(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B9230;
	sub_82233540(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x825b924c
	if (!ctx.cr6.eq) goto loc_825B924C;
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
loc_825B924C:
	// lwz r4,80(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 80);
	// lwz r3,1588(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B9258;
	sub_82233540(ctx, base);
	// lbz r3,11(r3)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r3.u32 + 11);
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

__attribute__((alias("__imp__sub_825B9270"))) PPC_WEAK_FUNC(sub_825B9270);
PPC_FUNC_IMPL(__imp__sub_825B9270) {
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
	// lwz r11,84(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 84);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b92d8
	if (ctx.cr6.eq) goto loc_825B92D8;
	// lwz r31,16(r11)
	ctx.r31.u64 = PPC_LOAD_U32(ctx.r11.u32 + 16);
	// lwz r10,80(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// cmplw cr6,r10,r31
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r31.u32, ctx.xer);
	// bne cr6,0x825b92a8
	if (!ctx.cr6.eq) goto loc_825B92A8;
	// lwz r31,20(r11)
	ctx.r31.u64 = PPC_LOAD_U32(ctx.r11.u32 + 20);
loc_825B92A8:
	// cmplwi cr6,r31,0
	ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x825b92d8
	if (ctx.cr6.eq) goto loc_825B92D8;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r3,1588(r30)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r30.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B92BC;
	sub_82233540(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b92d8
	if (ctx.cr6.eq) goto loc_825B92D8;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// lwz r3,1588(r30)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r30.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B92D0;
	sub_82233540(ctx, base);
	// lbz r3,11(r3)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r3.u32 + 11);
	// b 0x825b92dc
	goto loc_825B92DC;
loc_825B92D8:
	// li r3,0
	ctx.r3.s64 = 0;
loc_825B92DC:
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

__attribute__((alias("__imp__sub_825B92F4"))) PPC_WEAK_FUNC(sub_825B92F4);
PPC_FUNC_IMPL(__imp__sub_825B92F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B92F8"))) PPC_WEAK_FUNC(sub_825B92F8);
PPC_FUNC_IMPL(__imp__sub_825B92F8) {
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
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r10,156(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 156);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x825B9320;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b9354
	if (ctx.cr6.eq) goto loc_825B9354;
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// lwz r3,1588(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B9338;
	sub_82233540(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b9354
	if (ctx.cr6.eq) goto loc_825B9354;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r3,1588(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B934C;
	sub_82233540(ctx, base);
	// lbz r3,11(r3)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r3.u32 + 11);
	// b 0x825b9358
	goto loc_825B9358;
loc_825B9354:
	// li r3,0
	ctx.r3.s64 = 0;
loc_825B9358:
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

__attribute__((alias("__imp__sub_825B9370"))) PPC_WEAK_FUNC(sub_825B9370);
PPC_FUNC_IMPL(__imp__sub_825B9370) {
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
	// lwz r4,80(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,1588(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B9390;
	sub_82233540(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x825b93ac
	if (!ctx.cr6.eq) goto loc_825B93AC;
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
loc_825B93AC:
	// lwz r4,80(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 80);
	// lwz r3,1588(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B93B8;
	sub_82233540(ctx, base);
	// lwz r11,16(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// add r11,r11,r3
	ctx.r11.u64 = ctx.r11.u64 + ctx.r3.u64;
	// lbz r3,8(r11)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r11.u32 + 8);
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

__attribute__((alias("__imp__sub_825B93D8"))) PPC_WEAK_FUNC(sub_825B93D8);
PPC_FUNC_IMPL(__imp__sub_825B93D8) {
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
	// lwz r4,80(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,1588(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B93F8;
	sub_82233540(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x825b9414
	if (!ctx.cr6.eq) goto loc_825B9414;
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
loc_825B9414:
	// lwz r4,80(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 80);
	// lwz r3,1588(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B9420;
	sub_82233540(ctx, base);
	// li r4,1
	ctx.r4.s64 = 1;
	// bl 0x822335b0
	ctx.lr = 0x825B9428;
	sub_822335B0(ctx, base);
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

__attribute__((alias("__imp__sub_825B943C"))) PPC_WEAK_FUNC(sub_825B943C);
PPC_FUNC_IMPL(__imp__sub_825B943C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B9440"))) PPC_WEAK_FUNC(sub_825B9440);
PPC_FUNC_IMPL(__imp__sub_825B9440) {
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
	// lwz r4,80(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,1588(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B9460;
	sub_82233540(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// bne cr6,0x825b947c
	if (!ctx.cr6.eq) goto loc_825B947C;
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
loc_825B947C:
	// lwz r4,80(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 80);
	// lwz r3,1588(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B9488;
	sub_82233540(ctx, base);
	// li r4,2
	ctx.r4.s64 = 2;
	// bl 0x822335b0
	ctx.lr = 0x825B9490;
	sub_822335B0(ctx, base);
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

__attribute__((alias("__imp__sub_825B94A4"))) PPC_WEAK_FUNC(sub_825B94A4);
PPC_FUNC_IMPL(__imp__sub_825B94A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_825B94A8"))) PPC_WEAK_FUNC(sub_825B94A8);
PPC_FUNC_IMPL(__imp__sub_825B94A8) {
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
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// lwz r4,80(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,1588(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B94D0;
	sub_82233540(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b9538
	if (ctx.cr6.eq) goto loc_825B9538;
	// lwz r11,0(r30)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r30.u32 + 0);
	// cmplwi cr6,r11,5
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 5, ctx.xer);
	// bgt cr6,0x825b9528
	if (ctx.cr6.gt) goto loc_825B9528;
	// mtctr r11
	ctx.ctr.u64 = ctx.r11.u64;
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// bdzf 4*cr6+eq,0x825b9500
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_825B9500;
	// bdzf 4*cr6+eq,0x825b9500
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_825B9500;
	// bdzf 4*cr6+eq,0x825b9514
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_825B9514;
	// bdzf 4*cr6+eq,0x825b9514
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_825B9514;
	// bne cr6,0x825b9514
	if (!ctx.cr6.eq) goto loc_825B9514;
loc_825B9500:
	// lwz r4,80(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 80);
	// lwz r3,1588(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B950C;
	sub_82233540(ctx, base);
	// lbz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r3.u32 + 8);
	// b 0x825b9538
	goto loc_825B9538;
loc_825B9514:
	// lwz r4,80(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 80);
	// lwz r3,1588(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B9520;
	sub_82233540(ctx, base);
	// lbz r3,9(r3)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r3.u32 + 9);
	// b 0x825b9538
	goto loc_825B9538;
loc_825B9528:
	// lwz r4,80(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 80);
	// lwz r3,1588(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B9534;
	sub_82233540(ctx, base);
	// lbz r3,10(r3)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r3.u32 + 10);
loc_825B9538:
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

__attribute__((alias("__imp__sub_825B9550"))) PPC_WEAK_FUNC(sub_825B9550);
PPC_FUNC_IMPL(__imp__sub_825B9550) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,1572(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1572);
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x825b9568
	if (!ctx.cr6.eq) goto loc_825B9568;
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r11,152(r3)
	PPC_STORE_U32(ctx.r3.u32 + 152, ctx.r11.u32);
	// blr 
	return;
loc_825B9568:
	// stw r4,152(r3)
	PPC_STORE_U32(ctx.r3.u32 + 152, ctx.r4.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_825B9570"))) PPC_WEAK_FUNC(sub_825B9570);
PPC_FUNC_IMPL(__imp__sub_825B9570) {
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
	// lwz r4,80(r3)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lwz r3,1588(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B9590;
	sub_82233540(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x825b95ac
	if (ctx.cr6.eq) goto loc_825B95AC;
	// lwz r4,80(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 80);
	// lwz r3,1588(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1588);
	// bl 0x82233540
	ctx.lr = 0x825B95A4;
	sub_82233540(ctx, base);
	// li r4,2
	ctx.r4.s64 = 2;
	// bl 0x822335b0
	ctx.lr = 0x825B95AC;
	sub_822335B0(ctx, base);
loc_825B95AC:
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x825b95d0
	if (ctx.cr6.eq) goto loc_825B95D0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x825b93d8
	ctx.lr = 0x825B95C0;
	sub_825B93D8(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bne cr6,0x825b95d4
	if (!ctx.cr6.eq) goto loc_825B95D4;
loc_825B95D0:
	// li r11,0
	ctx.r11.s64 = 0;
loc_825B95D4:
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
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

