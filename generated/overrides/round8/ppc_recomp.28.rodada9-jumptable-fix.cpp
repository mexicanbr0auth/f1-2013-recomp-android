#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_822DD808"))) PPC_WEAK_FUNC(sub_822DD808);
PPC_FUNC_IMPL(__imp__sub_822DD808) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,376(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 376);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DD810"))) PPC_WEAK_FUNC(sub_822DD810);
PPC_FUNC_IMPL(__imp__sub_822DD810) {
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
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x82293a88
	ctx.lr = 0x822DD830;
	sub_82293A88(ctx, base);
	// lwz r11,252(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 252);
	// addi r3,r31,252
	ctx.r3.s64 = ctx.r31.s64 + 252;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r10,4(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x822DD848;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// addi r5,r31,388
	ctx.r5.s64 = ctx.r31.s64 + 388;
	// addi r4,r9,29812
	ctx.r4.s64 = ctx.r9.s64 + 29812;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82d70da8
	ctx.lr = 0x822DD85C;
	sub_82D70DA8(ctx, base);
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

__attribute__((alias("__imp__sub_822DD874"))) PPC_WEAK_FUNC(sub_822DD874);
PPC_FUNC_IMPL(__imp__sub_822DD874) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DD878"))) PPC_WEAK_FUNC(sub_822DD878);
PPC_FUNC_IMPL(__imp__sub_822DD878) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// li r3,-1
	ctx.r3.s64 = -1;
	// lwz r11,12(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 12);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lwz r3,232(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 232);
	// cmpwi cr6,r3,3
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 3, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
	// lwz r3,236(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 236);
	// cmpwi cr6,r3,3
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 3, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DD8AC"))) PPC_WEAK_FUNC(sub_822DD8AC);
PPC_FUNC_IMPL(__imp__sub_822DD8AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DD8B0"))) PPC_WEAK_FUNC(sub_822DD8B0);
PPC_FUNC_IMPL(__imp__sub_822DD8B0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34cc
	ctx.lr = 0x822DD8B8;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31946
	ctx.r11.s64 = -2093613056;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// addi r31,r11,17424
	ctx.r31.s64 = ctx.r11.s64 + 17424;
	// lbz r11,2132(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 2132);
	// lwz r10,224(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 224);
	// subfic r9,r11,0
	ctx.xer.ca = ctx.r11.u32 <= 0;
	ctx.r9.s64 = 0 - ctx.r11.s64;
	// subfe r7,r8,r8
	temp.u8 = (~ctx.r8.u32 + ctx.r8.u32 < ~ctx.r8.u32) | (~ctx.r8.u32 + ctx.r8.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r7.u64 = ~ctx.r8.u64 + ctx.r8.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// and r11,r7,r10
	ctx.r11.u64 = ctx.r7.u64 & ctx.r10.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dd954
	if (ctx.cr6.eq) goto loc_822DD954;
	// lis r10,0
	ctx.r10.s64 = 0;
	// lwz r9,48(r11)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r11.u32 + 48);
	// ori r8,r10,50808
	ctx.r8.u64 = ctx.r10.u64 | 50808;
	// lwzx r30,r9,r8
	ctx.r30.u64 = PPC_LOAD_U32(ctx.r9.u32 + ctx.r8.u32);
	// cmplwi cr6,r30,0
	ctx.cr6.compare<uint32_t>(ctx.r30.u32, 0, ctx.xer);
	// beq cr6,0x822dd954
	if (ctx.cr6.eq) goto loc_822DD954;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r4,r11,29824
	ctx.r4.s64 = ctx.r11.s64 + 29824;
	// bl 0x8229bbb8
	ctx.lr = 0x822DD90C;
	sub_8229BBB8(ctx, base);
	// lis r10,-31953
	ctx.r10.s64 = -2094071808;
	// stw r3,16(r29)
	PPC_STORE_U32(ctx.r29.u32 + 16, ctx.r3.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// lwz r11,-2204(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + -2204);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dd93c
	if (ctx.cr6.eq) goto loc_822DD93C;
	// lwz r10,1268(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 1268);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x822dd93c
	if (ctx.cr6.eq) goto loc_822DD93C;
	// rotlwi r11,r10,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// lwz r5,12(r11)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r11.u32 + 12);
	// b 0x822dd940
	goto loc_822DD940;
loc_822DD93C:
	// li r5,0
	ctx.r5.s64 = 0;
loc_822DD940:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x8227b288
	ctx.lr = 0x822DD948;
	sub_8227B288(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,1
	ctx.r4.s64 = 1;
	// bl 0x827877f8
	ctx.lr = 0x822DD954;
	sub_827877F8(ctx, base);
loc_822DD954:
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DD95C"))) PPC_WEAK_FUNC(sub_822DD95C);
PPC_FUNC_IMPL(__imp__sub_822DD95C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DD960"))) PPC_WEAK_FUNC(sub_822DD960);
PPC_FUNC_IMPL(__imp__sub_822DD960) {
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
	// lis r11,-31946
	ctx.r11.s64 = -2093613056;
	// mr r9,r3
	ctx.r9.u64 = ctx.r3.u64;
	// addi r31,r11,17424
	ctx.r31.s64 = ctx.r11.s64 + 17424;
	// lbz r11,2132(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 2132);
	// lwz r10,224(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 224);
	// subfic r8,r11,0
	ctx.xer.ca = ctx.r11.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r11.s64;
	// subfe r6,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r6.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// and r11,r6,r10
	ctx.r11.u64 = ctx.r6.u64 & ctx.r10.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dd9c4
	if (ctx.cr6.eq) goto loc_822DD9C4;
	// lis r10,0
	ctx.r10.s64 = 0;
	// lwz r8,48(r11)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r11.u32 + 48);
	// ori r7,r10,50808
	ctx.r7.u64 = ctx.r10.u64 | 50808;
	// lwzx r3,r8,r7
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r8.u32 + ctx.r7.u32);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x822dd9c4
	if (ctx.cr6.eq) goto loc_822DD9C4;
	// lwz r4,16(r9)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r9.u32 + 16);
	// bl 0x8229bc90
	ctx.lr = 0x822DD9B8;
	sub_8229BC90(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// bl 0x827877f8
	ctx.lr = 0x822DD9C4;
	sub_827877F8(ctx, base);
loc_822DD9C4:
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

__attribute__((alias("__imp__sub_822DD9D8"))) PPC_WEAK_FUNC(sub_822DD9D8);
PPC_FUNC_IMPL(__imp__sub_822DD9D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// lbz r10,25(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 25);
	// lwz r11,21036(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 21036);
	// lwz r11,232(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 232);
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// beq cr6,0x822dda20
	if (ctx.cr6.eq) goto loc_822DDA20;
	// cmpwi cr6,r11,1
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 1, ctx.xer);
	// beq cr6,0x822dda20
	if (ctx.cr6.eq) goto loc_822DDA20;
	// cmpwi cr6,r11,8
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 8, ctx.xer);
	// beq cr6,0x822dda08
	if (ctx.cr6.eq) goto loc_822DDA08;
	// cmpwi cr6,r11,2
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 2, ctx.xer);
	// bne cr6,0x822dda14
	if (!ctx.cr6.eq) goto loc_822DDA14;
loc_822DDA08:
	// clrlwi r11,r10,24
	ctx.r11.u64 = ctx.r10.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x822dda20
	if (!ctx.cr6.eq) goto loc_822DDA20;
loc_822DDA14:
	// li r11,0
	ctx.r11.s64 = 0;
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// blr 
	return;
loc_822DDA20:
	// li r11,1
	ctx.r11.s64 = 1;
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DDA2C"))) PPC_WEAK_FUNC(sub_822DDA2C);
PPC_FUNC_IMPL(__imp__sub_822DDA2C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DDA30"))) PPC_WEAK_FUNC(sub_822DDA30);
PPC_FUNC_IMPL(__imp__sub_822DDA30) {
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
	// cmpwi cr6,r5,0
	ctx.cr6.compare<int32_t>(ctx.r5.s32, 0, ctx.xer);
	// bne cr6,0x822dda5c
	if (!ctx.cr6.eq) goto loc_822DDA5C;
	// bl 0x82decdd0
	ctx.lr = 0x822DDA50;
	sub_82DECDD0(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,29888
	ctx.r4.s64 = ctx.r11.s64 + 29888;
	// b 0x822ddac8
	goto loc_822DDAC8;
loc_822DDA5C:
	// cmpwi cr6,r5,1
	ctx.cr6.compare<int32_t>(ctx.r5.s32, 1, ctx.xer);
	// bne cr6,0x822dda74
	if (!ctx.cr6.eq) goto loc_822DDA74;
	// bl 0x82decdd0
	ctx.lr = 0x822DDA68;
	sub_82DECDD0(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,29876
	ctx.r4.s64 = ctx.r11.s64 + 29876;
	// b 0x822ddac8
	goto loc_822DDAC8;
loc_822DDA74:
	// cmpwi cr6,r5,2
	ctx.cr6.compare<int32_t>(ctx.r5.s32, 2, ctx.xer);
	// bne cr6,0x822dda8c
	if (!ctx.cr6.eq) goto loc_822DDA8C;
	// bl 0x82decdd0
	ctx.lr = 0x822DDA80;
	sub_82DECDD0(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,29864
	ctx.r4.s64 = ctx.r11.s64 + 29864;
	// b 0x822ddac8
	goto loc_822DDAC8;
loc_822DDA8C:
	// cmpwi cr6,r5,3
	ctx.cr6.compare<int32_t>(ctx.r5.s32, 3, ctx.xer);
	// bne cr6,0x822ddaa4
	if (!ctx.cr6.eq) goto loc_822DDAA4;
	// bl 0x82decdd0
	ctx.lr = 0x822DDA98;
	sub_82DECDD0(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,29852
	ctx.r4.s64 = ctx.r11.s64 + 29852;
	// b 0x822ddac8
	goto loc_822DDAC8;
loc_822DDAA4:
	// cmpwi cr6,r5,4
	ctx.cr6.compare<int32_t>(ctx.r5.s32, 4, ctx.xer);
	// bne cr6,0x822ddabc
	if (!ctx.cr6.eq) goto loc_822DDABC;
	// bl 0x82decdd0
	ctx.lr = 0x822DDAB0;
	sub_82DECDD0(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,29840
	ctx.r4.s64 = ctx.r11.s64 + 29840;
	// b 0x822ddac8
	goto loc_822DDAC8;
loc_822DDABC:
	// bl 0x82decdd0
	ctx.lr = 0x822DDAC0;
	sub_82DECDD0(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,26896
	ctx.r4.s64 = ctx.r11.s64 + 26896;
loc_822DDAC8:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8227abd8
	ctx.lr = 0x822DDAD0;
	sub_8227ABD8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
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

__attribute__((alias("__imp__sub_822DDAE8"))) PPC_WEAK_FUNC(sub_822DDAE8);
PPC_FUNC_IMPL(__imp__sub_822DDAE8) {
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
	// lis r11,-31951
	ctx.r11.s64 = -2093940736;
	// li r30,0
	ctx.r30.s64 = 0;
	// lwz r11,21028(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 21028);
	// lwz r10,11444(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 11444);
	// lwz r3,4264(r10)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4264);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x822ddb70
	if (ctx.cr6.eq) goto loc_822DDB70;
	// bl 0x82ddb4d8
	ctx.lr = 0x822DDB1C;
	sub_82DDB4D8(ctx, base);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x822ddb70
	if (ctx.cr6.eq) goto loc_822DDB70;
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,8(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 8);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x822DDB38;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// clrlwi r9,r3,24
	ctx.r9.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x822ddb64
	if (!ctx.cr6.eq) goto loc_822DDB64;
	// lwz r11,0(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r10,12(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 12);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x822DDB58;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// cmpwi cr6,r3,2
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 2, ctx.xer);
	// li r11,0
	ctx.r11.s64 = 0;
	// bne cr6,0x822ddb68
	if (!ctx.cr6.eq) goto loc_822DDB68;
loc_822DDB64:
	// li r11,1
	ctx.r11.s64 = 1;
loc_822DDB68:
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// b 0x822ddb74
	goto loc_822DDB74;
loc_822DDB70:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
loc_822DDB74:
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

__attribute__((alias("__imp__sub_822DDB8C"))) PPC_WEAK_FUNC(sub_822DDB8C);
PPC_FUNC_IMPL(__imp__sub_822DDB8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DDB90"))) PPC_WEAK_FUNC(sub_822DDB90);
PPC_FUNC_IMPL(__imp__sub_822DDB90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// mulli r10,r3,168
	ctx.r10.s64 = ctx.r3.s64 * 168;
	// addi r11,r11,-3216
	ctx.r11.s64 = ctx.r11.s64 + -3216;
	// add r3,r10,r11
	ctx.r3.u64 = ctx.r10.u64 + ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DDBA4"))) PPC_WEAK_FUNC(sub_822DDBA4);
PPC_FUNC_IMPL(__imp__sub_822DDBA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DDBA8"))) PPC_WEAK_FUNC(sub_822DDBA8);
PPC_FUNC_IMPL(__imp__sub_822DDBA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// rlwinm r10,r3,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r11,-25200
	ctx.r9.s64 = ctx.r11.s64 + -25200;
	// lwzx r3,r10,r9
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DDBBC"))) PPC_WEAK_FUNC(sub_822DDBBC);
PPC_FUNC_IMPL(__imp__sub_822DDBBC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DDBC0"))) PPC_WEAK_FUNC(sub_822DDBC0);
PPC_FUNC_IMPL(__imp__sub_822DDBC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// rlwinm r10,r3,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r11,-25188
	ctx.r9.s64 = ctx.r11.s64 + -25188;
	// lwzx r3,r10,r9
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DDBD4"))) PPC_WEAK_FUNC(sub_822DDBD4);
PPC_FUNC_IMPL(__imp__sub_822DDBD4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DDBD8"))) PPC_WEAK_FUNC(sub_822DDBD8);
PPC_FUNC_IMPL(__imp__sub_822DDBD8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// rlwinm r10,r3,2,0,29
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r3.u32 | (ctx.r3.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r9,r11,-25180
	ctx.r9.s64 = ctx.r11.s64 + -25180;
	// lwzx r3,r10,r9
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + ctx.r9.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DDBEC"))) PPC_WEAK_FUNC(sub_822DDBEC);
PPC_FUNC_IMPL(__imp__sub_822DDBEC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DDBF0"))) PPC_WEAK_FUNC(sub_822DDBF0);
PPC_FUNC_IMPL(__imp__sub_822DDBF0) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// stw r4,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r4.u32);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r10,r11,30332
	ctx.r10.s64 = ctx.r11.s64 + 30332;
	// stw r10,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r10.u32);
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// lwz r9,0(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r8,48(r9)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r9.u32 + 48);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x822DDC28;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// stw r3,8(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8, ctx.r3.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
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

__attribute__((alias("__imp__sub_822DDC44"))) PPC_WEAK_FUNC(sub_822DDC44);
PPC_FUNC_IMPL(__imp__sub_822DDC44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DDC48"))) PPC_WEAK_FUNC(sub_822DDC48);
PPC_FUNC_IMPL(__imp__sub_822DDC48) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// b 0x8290d458
	sub_8290D458(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DDC50"))) PPC_WEAK_FUNC(sub_822DDC50);
PPC_FUNC_IMPL(__imp__sub_822DDC50) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// b 0x8290d408
	sub_8290D408(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DDC58"))) PPC_WEAK_FUNC(sub_822DDC58);
PPC_FUNC_IMPL(__imp__sub_822DDC58) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// b 0x8290d430
	sub_8290D430(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DDC60"))) PPC_WEAK_FUNC(sub_822DDC60);
PPC_FUNC_IMPL(__imp__sub_822DDC60) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// stw r4,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r4.u32);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r10,r11,30352
	ctx.r10.s64 = ctx.r11.s64 + 30352;
	// stw r10,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r10.u32);
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// lwz r9,0(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 0);
	// lwz r8,48(r9)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r9.u32 + 48);
	// mtctr r8
	ctx.ctr.u64 = ctx.r8.u64;
	// bctrl 
	ctx.lr = 0x822DDC98;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r3,8(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8, ctx.r3.u32);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// stw r11,12(r31)
	PPC_STORE_U32(ctx.r31.u32 + 12, ctx.r11.u32);
	// stw r11,16(r31)
	PPC_STORE_U32(ctx.r31.u32 + 16, ctx.r11.u32);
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

__attribute__((alias("__imp__sub_822DDCC0"))) PPC_WEAK_FUNC(sub_822DDCC0);
PPC_FUNC_IMPL(__imp__sub_822DDCC0) {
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
	// lwz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// bl 0x8290d458
	ctx.lr = 0x822DDCDC;
	sub_8290D458(ctx, base);
	// lwz r11,12(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 12);
	// lwz r10,16(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 16);
	// cmplw cr6,r11,r10
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, ctx.r10.u32, ctx.xer);
	// beq cr6,0x822ddd24
	if (ctx.cr6.eq) goto loc_822DDD24;
	// cmplwi cr6,r11,2
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 2, ctx.xer);
	// bne cr6,0x822ddd08
	if (!ctx.cr6.eq) goto loc_822DDD08;
	// cmplwi cr6,r10,1
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 1, ctx.xer);
	// bne cr6,0x822ddd08
	if (!ctx.cr6.eq) goto loc_822DDD08;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f0,11748(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 11748);
	ctx.f0.f64 = double(temp.f32);
	// b 0x822ddd20
	goto loc_822DDD20;
loc_822DDD08:
	// cmplwi cr6,r11,1
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 1, ctx.xer);
	// bne cr6,0x822ddd24
	if (!ctx.cr6.eq) goto loc_822DDD24;
	// cmplwi cr6,r10,2
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 2, ctx.xer);
	// bne cr6,0x822ddd24
	if (!ctx.cr6.eq) goto loc_822DDD24;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f0,9844(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9844);
	ctx.f0.f64 = double(temp.f32);
loc_822DDD20:
	// fmuls f1,f1,f0
	ctx.fpscr.disableFlushMode();
	ctx.f1.f64 = double(float(ctx.f1.f64 * ctx.f0.f64));
loc_822DDD24:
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

__attribute__((alias("__imp__sub_822DDD38"))) PPC_WEAK_FUNC(sub_822DDD38);
PPC_FUNC_IMPL(__imp__sub_822DDD38) {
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
	// lwz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// bl 0x8290d408
	ctx.lr = 0x822DDD54;
	sub_8290D408(ctx, base);
	// lwz r11,16(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 16);
	// divwu r3,r3,r11
	ctx.r3.u32 = ctx.r3.u32 / ctx.r11.u32;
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

__attribute__((alias("__imp__sub_822DDD70"))) PPC_WEAK_FUNC(sub_822DDD70);
PPC_FUNC_IMPL(__imp__sub_822DDD70) {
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
	// lwz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// bl 0x8290d430
	ctx.lr = 0x822DDD8C;
	sub_8290D430(ctx, base);
	// lwz r11,12(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 12);
	// divwu r3,r3,r11
	ctx.r3.u32 = ctx.r3.u32 / ctx.r11.u32;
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

__attribute__((alias("__imp__sub_822DDDA8"))) PPC_WEAK_FUNC(sub_822DDDA8);
PPC_FUNC_IMPL(__imp__sub_822DDDA8) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,4(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4);
	// b 0x82a089b0
	sub_82A089B0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DDDB0"))) PPC_WEAK_FUNC(sub_822DDDB0);
PPC_FUNC_IMPL(__imp__sub_822DDDB0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae3498
	ctx.lr = 0x822DDDB8;
	__savegprlr_16(ctx, base);
	// stfd f29,-160(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -160, ctx.f29.u64);
	// stfd f30,-152(r1)
	PPC_STORE_U64(ctx.r1.u32 + -152, ctx.f30.u64);
	// stfd f31,-144(r1)
	PPC_STORE_U64(ctx.r1.u32 + -144, ctx.f31.u64);
	// stwu r1,-768(r1)
	ea = -768 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,1356(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1356);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// stw r4,796(r1)
	PPC_STORE_U32(ctx.r1.u32 + 796, ctx.r4.u32);
	// mr r28,r5
	ctx.r28.u64 = ctx.r5.u64;
	// mr r29,r7
	ctx.r29.u64 = ctx.r7.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822de3d4
	if (ctx.cr6.eq) goto loc_822DE3D4;
	// lbz r11,1264(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 1264);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822de3d4
	if (ctx.cr6.eq) goto loc_822DE3D4;
	// lwz r11,1352(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822de3d4
	if (ctx.cr6.eq) goto loc_822DE3D4;
	// lwz r11,1372(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1372);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822de3d4
	if (ctx.cr6.eq) goto loc_822DE3D4;
	// li r25,0
	ctx.r25.s64 = 0;
	// clrlwi r24,r6,24
	ctx.r24.u64 = ctx.r6.u32 & 0xFF;
	// stw r25,288(r1)
	PPC_STORE_U32(ctx.r1.u32 + 288, ctx.r25.u32);
	// mr r7,r25
	ctx.r7.u64 = ctx.r25.u64;
	// stw r25,296(r1)
	PPC_STORE_U32(ctx.r1.u32 + 296, ctx.r25.u32);
	// cmplwi cr6,r24,0
	ctx.cr6.compare<uint32_t>(ctx.r24.u32, 0, ctx.xer);
	// stw r25,300(r1)
	PPC_STORE_U32(ctx.r1.u32 + 300, ctx.r25.u32);
	// stw r24,320(r1)
	PPC_STORE_U32(ctx.r1.u32 + 320, ctx.r24.u32);
	// stw r25,292(r1)
	PPC_STORE_U32(ctx.r1.u32 + 292, ctx.r25.u32);
	// bne cr6,0x822dde58
	if (!ctx.cr6.eq) goto loc_822DDE58;
	// rotlwi r3,r11,0
	ctx.r3.u64 = __builtin_rotateleft32(ctx.r11.u32, 0);
	// addi r7,r1,292
	ctx.r7.s64 = ctx.r1.s64 + 292;
	// addi r6,r1,300
	ctx.r6.s64 = ctx.r1.s64 + 300;
	// addi r5,r1,296
	ctx.r5.s64 = ctx.r1.s64 + 296;
	// addi r4,r1,288
	ctx.r4.s64 = ctx.r1.s64 + 288;
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,180(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 180);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x822DDE54;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r7,292(r1)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r1.u32 + 292);
loc_822DDE58:
	// lwz r11,1276(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1276);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822de3ac
	if (ctx.cr6.eq) goto loc_822DE3AC;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// stw r25,308(r1)
	PPC_STORE_U32(ctx.r1.u32 + 308, ctx.r25.u32);
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// addi r26,r31,1268
	ctx.r26.s64 = ctx.r31.s64 + 1268;
	// addi r30,r31,616
	ctx.r30.s64 = ctx.r31.s64 + 616;
	// lfs f30,9844(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9844);
	ctx.f30.f64 = double(temp.f32);
	// stw r26,304(r1)
	PPC_STORE_U32(ctx.r1.u32 + 304, ctx.r26.u32);
	// lfs f31,9840(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 9840);
	ctx.f31.f64 = double(temp.f32);
	// li r27,16
	ctx.r27.s64 = 16;
	// lfs f29,9884(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 9884);
	ctx.f29.f64 = double(temp.f32);
	// cmpwi cr6,r25,2
	ctx.cr6.compare<int32_t>(ctx.r25.s32, 2, ctx.xer);
	// bge cr6,0x822de3ac
	if (!ctx.cr6.lt) goto loc_822DE3AC;
loc_822DDE98:
	// lwz r11,-24(r30)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r30.u32 + -24);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// ble cr6,0x822de390
	if (!ctx.cr6.gt) goto loc_822DE390;
	// lwz r11,0(r26)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r26.u32 + 0);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822de390
	if (ctx.cr6.eq) goto loc_822DE390;
	// lwz r11,12(r30)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r30.u32 + 12);
	// cmpwi cr6,r11,3
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 3, ctx.xer);
	// bge cr6,0x822de390
	if (!ctx.cr6.lt) goto loc_822DE390;
	// cmplwi cr6,r24,0
	ctx.cr6.compare<uint32_t>(ctx.r24.u32, 0, ctx.xer);
	// beq cr6,0x822ddf28
	if (ctx.cr6.eq) goto loc_822DDF28;
	// lwz r3,1372(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// li r6,0
	ctx.r6.s64 = 0;
	// lwz r11,1276(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1276);
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r10,0(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r4,12(r11)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r9,200(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 200);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x822DDEE8;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,1372(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// fmr f4,f29
	ctx.fpscr.disableFlushMode();
	ctx.f4.f64 = ctx.f29.f64;
	// fmr f3,f29
	ctx.f3.f64 = ctx.f29.f64;
	// fmr f2,f29
	ctx.f2.f64 = ctx.f29.f64;
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// lwz r8,0(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r7,188(r8)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r8.u32 + 188);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x822DDF0C;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,1372(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// li r4,3
	ctx.r4.s64 = 3;
	// lwz r6,0(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,64(r6)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r6.u32 + 64);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x822DDF24;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x822de194
	goto loc_822DE194;
loc_822DDF28:
	// addi r8,r1,352
	ctx.r8.s64 = ctx.r1.s64 + 352;
	// lwz r11,1352(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1352);
	// stfs f31,364(r1)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r1.u32 + 364, temp.u32);
	// addi r9,r1,384
	ctx.r9.s64 = ctx.r1.s64 + 384;
	// stfs f31,396(r1)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r1.u32 + 396, temp.u32);
	// li r10,48
	ctx.r10.s64 = 48;
	// lwz r3,300(r1)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r1.u32 + 300);
	// lvx128 v61,r0,r29
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r29.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// clrldi r4,r7,32
	ctx.r4.u64 = ctx.r7.u64 & 0xFFFFFFFF;
	// lvx128 v60,r29,r27
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r29.u32 + ctx.r27.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lfs f0,60(r11)
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 60);
	ctx.f0.f64 = double(temp.f32);
	// addi r5,r1,416
	ctx.r5.s64 = ctx.r1.s64 + 416;
	// fmuls f12,f0,f30
	ctx.f12.f64 = double(float(ctx.f0.f64 * ctx.f30.f64));
	// lfs f13,48(r11)
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 48);
	ctx.f13.f64 = double(temp.f32);
	// lfs f11,52(r11)
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 52);
	ctx.f11.f64 = double(temp.f32);
	// std r4,400(r1)
	PPC_STORE_U64(ctx.r1.u32 + 400, ctx.r4.u64);
	// lfs f10,56(r11)
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 56);
	ctx.f10.f64 = double(temp.f32);
	// std r3,408(r1)
	PPC_STORE_U64(ctx.r1.u32 + 408, ctx.r3.u64);
	// stfs f10,360(r1)
	temp.f32 = float(ctx.f10.f64);
	PPC_STORE_U32(ctx.r1.u32 + 360, temp.u32);
	// addi r3,r1,544
	ctx.r3.s64 = ctx.r1.s64 + 544;
	// lvx128 v59,r29,r10
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r29.u32 + ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r10,r1,448
	ctx.r10.s64 = ctx.r1.s64 + 448;
	// stfs f13,384(r1)
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r1.u32 + 384, temp.u32);
	// li r4,32
	ctx.r4.s64 = 32;
	// stfs f11,388(r1)
	temp.f32 = float(ctx.f11.f64);
	PPC_STORE_U32(ctx.r1.u32 + 388, temp.u32);
	// addi r6,r1,480
	ctx.r6.s64 = ctx.r1.s64 + 480;
	// stfs f10,392(r1)
	temp.f32 = float(ctx.f10.f64);
	PPC_STORE_U32(ctx.r1.u32 + 392, temp.u32);
	// addi r11,r1,576
	ctx.r11.s64 = ctx.r1.s64 + 576;
	// lfd f6,408(r1)
	ctx.f6.u64 = PPC_LOAD_U64(ctx.r1.u32 + 408);
	// lfd f5,400(r1)
	ctx.f5.u64 = PPC_LOAD_U64(ctx.r1.u32 + 400);
	// fadds f9,f12,f13
	ctx.f9.f64 = double(float(ctx.f12.f64 + ctx.f13.f64));
	// stfs f9,352(r1)
	temp.f32 = float(ctx.f9.f64);
	PPC_STORE_U32(ctx.r1.u32 + 352, temp.u32);
	// fadds f8,f12,f11
	ctx.f8.f64 = double(float(ctx.f12.f64 + ctx.f11.f64));
	// stfs f8,356(r1)
	temp.f32 = float(ctx.f8.f64);
	PPC_STORE_U32(ctx.r1.u32 + 356, temp.u32);
	// lvx128 v52,r29,r4
	simde_mm_store_si128((simde__m128i*)ctx.v52.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r29.u32 + ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stfs f31,348(r1)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r1.u32 + 348, temp.u32);
	// stfs f31,380(r1)
	temp.f32 = float(ctx.f31.f64);
	PPC_STORE_U32(ctx.r1.u32 + 380, temp.u32);
	// lvx128 v62,r0,r8
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r8,0
	ctx.r8.s64 = 0;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// vmsum4fp128 v56,v63,v61
	ctx.fpscr.enableFlushModeUnconditional();
	simde_mm_store_ps(ctx.v56.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v63.f32), simde_mm_load_ps(ctx.v61.f32), 0xFF));
	// vmsum4fp128 v54,v62,v59
	simde_mm_store_ps(ctx.v54.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v62.f32), simde_mm_load_ps(ctx.v59.f32), 0xFF));
	// stvx128 v56,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v56.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// vmsum4fp128 v55,v62,v61
	simde_mm_store_ps(ctx.v55.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v62.f32), simde_mm_load_ps(ctx.v61.f32), 0xFF));
	// lfs f4,448(r1)
	ctx.fpscr.disableFlushModeUnconditional();
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 448);
	ctx.f4.f64 = double(temp.f32);
	// vmsum4fp128 v58,v63,v59
	ctx.fpscr.enableFlushModeUnconditional();
	simde_mm_store_ps(ctx.v58.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v63.f32), simde_mm_load_ps(ctx.v59.f32), 0xFF));
	// fcfid f12,f5
	ctx.fpscr.disableFlushModeUnconditional();
	ctx.f12.f64 = double(ctx.f5.s64);
	// vmsum4fp128 v57,v63,v60
	ctx.fpscr.enableFlushModeUnconditional();
	simde_mm_store_ps(ctx.v57.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v63.f32), simde_mm_load_ps(ctx.v60.f32), 0xFF));
	// fcfid f10,f6
	ctx.fpscr.disableFlushModeUnconditional();
	ctx.f10.f64 = double(ctx.f6.s64);
	// vmsum4fp128 v51,v63,v52
	ctx.fpscr.enableFlushModeUnconditional();
	simde_mm_store_ps(ctx.v51.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v63.f32), simde_mm_load_ps(ctx.v52.f32), 0xFF));
	// addi r10,r1,464
	ctx.r10.s64 = ctx.r1.s64 + 464;
	// vmsum4fp128 v53,v62,v60
	simde_mm_store_ps(ctx.v53.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v62.f32), simde_mm_load_ps(ctx.v60.f32), 0xFF));
	// addi r9,r1,432
	ctx.r9.s64 = ctx.r1.s64 + 432;
	// vmsum4fp128 v50,v62,v52
	simde_mm_store_ps(ctx.v50.f32, simde_mm_dp_ps(simde_mm_load_ps(ctx.v62.f32), simde_mm_load_ps(ctx.v52.f32), 0xFF));
	// lvsl v0,r0,r8
	temp.u32 = ctx.r8.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v0.u8, simde_mm_load_si128((simde__m128i*)&VectorShiftTableL[(temp.u32 & 0xF) * 16]));
	// frsp f6,f12
	ctx.fpscr.disableFlushModeUnconditional();
	ctx.f6.f64 = double(float(ctx.f12.f64));
	// frsp f5,f10
	ctx.f5.f64 = double(float(ctx.f10.f64));
	// stvx128 v54,r0,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v54.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lfs f1,544(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 544);
	ctx.f1.f64 = double(temp.f32);
	// stvx128 v55,r0,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v55.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r5,r1,336
	ctx.r5.s64 = ctx.r1.s64 + 336;
	// lfs f2,416(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 416);
	ctx.f2.f64 = double(temp.f32);
	// stvx128 v58,r0,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r6,4
	ctx.r6.s64 = 4;
	// lfs f7,480(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 480);
	ctx.f7.f64 = double(temp.f32);
	// fdivs f13,f31,f7
	ctx.f13.f64 = double(float(ctx.f31.f64 / ctx.f7.f64));
	// fdivs f0,f31,f1
	ctx.f0.f64 = double(float(ctx.f31.f64 / ctx.f1.f64));
	// stvx128 v57,r0,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v57.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r11,r1,512
	ctx.r11.s64 = ctx.r1.s64 + 512;
	// lfs f3,576(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 576);
	ctx.f3.f64 = double(temp.f32);
	// fmuls f8,f4,f13
	ctx.f8.f64 = double(float(ctx.f4.f64 * ctx.f13.f64));
	// stfs f8,336(r1)
	temp.f32 = float(ctx.f8.f64);
	PPC_STORE_U32(ctx.r1.u32 + 336, temp.u32);
	// fmuls f7,f3,f13
	ctx.f7.f64 = double(float(ctx.f3.f64 * ctx.f13.f64));
	// stfs f7,340(r1)
	temp.f32 = float(ctx.f7.f64);
	PPC_STORE_U32(ctx.r1.u32 + 340, temp.u32);
	// stvx128 v51,r0,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v51.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// fmuls f9,f2,f0
	ctx.f9.f64 = double(float(ctx.f2.f64 * ctx.f0.f64));
	// lfs f11,512(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 512);
	ctx.f11.f64 = double(temp.f32);
	// stfs f9,368(r1)
	temp.f32 = float(ctx.f9.f64);
	PPC_STORE_U32(ctx.r1.u32 + 368, temp.u32);
	// lvsl v7,r0,r6
	temp.u32 = ctx.r6.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v7.u8, simde_mm_load_si128((simde__m128i*)&VectorShiftTableL[(temp.u32 & 0xF) * 16]));
	// stvx128 v50,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v50.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v53,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v53.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r4,r1,368
	ctx.r4.s64 = ctx.r1.s64 + 368;
	// lfs f4,432(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 432);
	ctx.f4.f64 = double(temp.f32);
	// fmuls f2,f11,f13
	ctx.f2.f64 = double(float(ctx.f11.f64 * ctx.f13.f64));
	// lfs f3,464(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 464);
	ctx.f3.f64 = double(temp.f32);
	// fmuls f1,f4,f0
	ctx.f1.f64 = double(float(ctx.f4.f64 * ctx.f0.f64));
	// stfs f2,344(r1)
	temp.f32 = float(ctx.f2.f64);
	PPC_STORE_U32(ctx.r1.u32 + 344, temp.u32);
	// lvx128 v63,r0,r5
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r5.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// fmuls f0,f3,f0
	ctx.f0.f64 = double(float(ctx.f3.f64 * ctx.f0.f64));
	// stfs f1,372(r1)
	temp.f32 = float(ctx.f1.f64);
	PPC_STORE_U32(ctx.r1.u32 + 372, temp.u32);
	// vperm128 v49,v63,v63,v7
	simde_mm_store_si128((simde__m128i*)ctx.v49.u8, simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)ctx.v7.u8)));
	// stfs f0,376(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 376, temp.u32);
	// vperm128 v48,v63,v63,v0
	simde_mm_store_si128((simde__m128i*)ctx.v48.u8, simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// lvx128 v63,r0,r4
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// vperm128 v47,v63,v63,v0
	simde_mm_store_si128((simde__m128i*)ctx.v47.u8, simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)ctx.v0.u8)));
	// vperm128 v46,v63,v63,v7
	simde_mm_store_si128((simde__m128i*)ctx.v46.u8, simde_mm_perm_epi8_(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)ctx.v7.u8)));
	// addi r3,r1,496
	ctx.r3.s64 = ctx.r1.s64 + 496;
	// addi r10,r1,560
	ctx.r10.s64 = ctx.r1.s64 + 560;
	// lwz r8,288(r1)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r1.u32 + 288);
	// addi r9,r1,592
	ctx.r9.s64 = ctx.r1.s64 + 592;
	// lwz r5,296(r1)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r1.u32 + 296);
	// addi r11,r1,528
	ctx.r11.s64 = ctx.r1.s64 + 528;
	// clrlwi r6,r28,24
	ctx.r6.u64 = ctx.r28.u32 & 0xFF;
	// stvx128 v49,r0,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v49.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v47,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v47.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// cmplwi cr6,r6,0
	ctx.cr6.compare<uint32_t>(ctx.r6.u32, 0, ctx.xer);
	// stvx128 v46,r0,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v46.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lfs f13,496(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 496);
	ctx.f13.f64 = double(temp.f32);
	// lfs f11,560(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 560);
	ctx.f11.f64 = double(temp.f32);
	// lfs f10,592(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 592);
	ctx.f10.f64 = double(temp.f32);
	// stvx128 v48,r0,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v48.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lfs f12,528(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 528);
	ctx.f12.f64 = double(temp.f32);
	// fadds f8,f12,f31
	ctx.f8.f64 = double(float(ctx.f12.f64 + ctx.f31.f64));
	// fadds f9,f10,f31
	ctx.f9.f64 = double(float(ctx.f10.f64 + ctx.f31.f64));
	// fadds f7,f13,f31
	ctx.f7.f64 = double(float(ctx.f13.f64 + ctx.f31.f64));
	// fadds f4,f11,f31
	ctx.f4.f64 = double(float(ctx.f11.f64 + ctx.f31.f64));
	// fmuls f2,f8,f30
	ctx.f2.f64 = double(float(ctx.f8.f64 * ctx.f30.f64));
	// fmuls f3,f9,f30
	ctx.f3.f64 = double(float(ctx.f9.f64 * ctx.f30.f64));
	// fmuls f1,f7,f30
	ctx.f1.f64 = double(float(ctx.f7.f64 * ctx.f30.f64));
	// fmuls f0,f4,f30
	ctx.f0.f64 = double(float(ctx.f4.f64 * ctx.f30.f64));
	// fsubs f13,f3,f1
	ctx.f13.f64 = double(float(ctx.f3.f64 - ctx.f1.f64));
	// fsubs f12,f0,f2
	ctx.f12.f64 = double(float(ctx.f0.f64 - ctx.f2.f64));
	// fsubs f11,f1,f13
	ctx.f11.f64 = double(float(ctx.f1.f64 - ctx.f13.f64));
	// fsubs f10,f2,f12
	ctx.f10.f64 = double(float(ctx.f2.f64 - ctx.f12.f64));
	// fadds f9,f2,f12
	ctx.f9.f64 = double(float(ctx.f2.f64 + ctx.f12.f64));
	// fadds f8,f1,f13
	ctx.f8.f64 = double(float(ctx.f1.f64 + ctx.f13.f64));
	// fmuls f7,f11,f6
	ctx.f7.f64 = double(float(ctx.f11.f64 * ctx.f6.f64));
	// fmuls f4,f10,f5
	ctx.f4.f64 = double(float(ctx.f10.f64 * ctx.f5.f64));
	// fsubs f3,f9,f10
	ctx.f3.f64 = double(float(ctx.f9.f64 - ctx.f10.f64));
	// fsubs f2,f8,f11
	ctx.f2.f64 = double(float(ctx.f8.f64 - ctx.f11.f64));
	// fctiwz f1,f7
	ctx.f1.s64 = (ctx.f7.f64 > double(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f7.f64));
	// stfd f1,328(r1)
	PPC_STORE_U64(ctx.r1.u32 + 328, ctx.f1.u64);
	// fctiwz f0,f4
	ctx.f0.s64 = (ctx.f4.f64 > double(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f4.f64));
	// stfd f0,312(r1)
	PPC_STORE_U64(ctx.r1.u32 + 312, ctx.f0.u64);
	// fmuls f13,f3,f5
	ctx.f13.f64 = double(float(ctx.f3.f64 * ctx.f5.f64));
	// lwz r11,316(r1)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r1.u32 + 316);
	// fmuls f12,f2,f6
	ctx.f12.f64 = double(float(ctx.f2.f64 * ctx.f6.f64));
	// add r4,r11,r8
	ctx.r4.u64 = ctx.r11.u64 + ctx.r8.u64;
	// lwz r11,332(r1)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r1.u32 + 332);
	// fctidz f11,f13
	ctx.f11.s64 = (ctx.f13.f64 > double(LLONG_MAX)) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f13.f64));
	// fctidz f10,f12
	ctx.f10.s64 = (ctx.f12.f64 > double(LLONG_MAX)) ? LLONG_MAX : simde_mm_cvttsd_si64(simde_mm_load_sd(&ctx.f12.f64));
	// stfd f11,328(r1)
	PPC_STORE_U64(ctx.r1.u32 + 328, ctx.f11.u64);
	// stfd f10,312(r1)
	PPC_STORE_U64(ctx.r1.u32 + 312, ctx.f10.u64);
	// add r5,r11,r5
	ctx.r5.u64 = ctx.r11.u64 + ctx.r5.u64;
	// lwz r6,332(r1)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r1.u32 + 332);
	// lwz r11,316(r1)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r1.u32 + 316);
	// beq cr6,0x822de17c
	if (ctx.cr6.eq) goto loc_822DE17C;
	// subf r10,r5,r7
	ctx.r10.s64 = ctx.r7.s64 - ctx.r5.s64;
	// subf r5,r11,r10
	ctx.r5.s64 = ctx.r10.s64 - ctx.r11.s64;
loc_822DE17C:
	// lwz r3,1372(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// mr r7,r11
	ctx.r7.u64 = ctx.r11.u64;
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,176(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 176);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x822DE194;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_822DE194:
	// lwz r6,1320(r31)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1320);
	// mr r4,r25
	ctx.r4.u64 = ctx.r25.u64;
	// lwz r22,1304(r31)
	ctx.r22.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1304);
	// addi r26,r30,-40
	ctx.r26.s64 = ctx.r30.s64 + -40;
	// lwz r11,1328(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1328);
	// addi r9,r30,-175
	ctx.r9.s64 = ctx.r30.s64 + -175;
	// lwz r10,1324(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1324);
	// addi r8,r30,-200
	ctx.r8.s64 = ctx.r30.s64 + -200;
	// lwz r5,1316(r31)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1316);
	// addi r7,r30,-600
	ctx.r7.s64 = ctx.r30.s64 + -600;
	// lwz r6,12(r6)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r6.u32 + 12);
	// lfs f1,-12(r30)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r30.u32 + -12);
	ctx.f1.f64 = double(temp.f32);
	// lwz r22,12(r22)
	ctx.r22.u64 = PPC_LOAD_U32(ctx.r22.u32 + 12);
	// lwz r25,1344(r31)
	ctx.r25.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1344);
	// lwz r24,1340(r31)
	ctx.r24.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1340);
	// lwz r23,1336(r31)
	ctx.r23.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1336);
	// stw r6,260(r1)
	PPC_STORE_U32(ctx.r1.u32 + 260, ctx.r6.u32);
	// lwz r6,1284(r31)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1284);
	// lwz r21,1300(r31)
	ctx.r21.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1300);
	// lwz r20,1296(r31)
	ctx.r20.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1296);
	// lwz r19,1288(r31)
	ctx.r19.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1288);
	// stw r22,148(r1)
	PPC_STORE_U32(ctx.r1.u32 + 148, ctx.r22.u32);
	// lwz r11,12(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r10,12(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// lwz r5,12(r5)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r5.u32 + 12);
	// lwz r25,12(r25)
	ctx.r25.u64 = PPC_LOAD_U32(ctx.r25.u32 + 12);
	// lwz r24,12(r24)
	ctx.r24.u64 = PPC_LOAD_U32(ctx.r24.u32 + 12);
	// lwz r23,12(r23)
	ctx.r23.u64 = PPC_LOAD_U32(ctx.r23.u32 + 12);
	// lwz r21,12(r21)
	ctx.r21.u64 = PPC_LOAD_U32(ctx.r21.u32 + 12);
	// lwz r20,12(r20)
	ctx.r20.u64 = PPC_LOAD_U32(ctx.r20.u32 + 12);
	// lwz r19,12(r19)
	ctx.r19.u64 = PPC_LOAD_U32(ctx.r19.u32 + 12);
	// lwz r22,12(r6)
	ctx.r22.u64 = PPC_LOAD_U32(ctx.r6.u32 + 12);
	// stw r11,276(r1)
	PPC_STORE_U32(ctx.r1.u32 + 276, ctx.r11.u32);
	// stw r10,268(r1)
	PPC_STORE_U32(ctx.r1.u32 + 268, ctx.r10.u32);
	// stw r5,252(r1)
	PPC_STORE_U32(ctx.r1.u32 + 252, ctx.r5.u32);
	// stw r25,188(r1)
	PPC_STORE_U32(ctx.r1.u32 + 188, ctx.r25.u32);
	// stw r24,180(r1)
	PPC_STORE_U32(ctx.r1.u32 + 180, ctx.r24.u32);
	// stw r23,172(r1)
	PPC_STORE_U32(ctx.r1.u32 + 172, ctx.r23.u32);
	// stw r21,140(r1)
	PPC_STORE_U32(ctx.r1.u32 + 140, ctx.r21.u32);
	// stw r20,132(r1)
	PPC_STORE_U32(ctx.r1.u32 + 132, ctx.r20.u32);
	// stw r19,124(r1)
	PPC_STORE_U32(ctx.r1.u32 + 124, ctx.r19.u32);
	// stw r22,116(r1)
	PPC_STORE_U32(ctx.r1.u32 + 116, ctx.r22.u32);
	// lwz r3,1312(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1312);
	// lwz r10,1332(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1332);
	// lwz r5,1280(r31)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1280);
	// lwz r11,1308(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1308);
	// lwz r18,4(r30)
	ctx.r18.u64 = PPC_LOAD_U32(ctx.r30.u32 + 4);
	// lwz r3,12(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 12);
	// lwz r23,12(r10)
	ctx.r23.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// lwz r21,12(r5)
	ctx.r21.u64 = PPC_LOAD_U32(ctx.r5.u32 + 12);
	// lwz r17,0(r30)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r30.u32 + 0);
	// lwz r16,-4(r30)
	ctx.r16.u64 = PPC_LOAD_U32(ctx.r30.u32 + -4);
	// lwz r25,-8(r30)
	ctx.r25.u64 = PPC_LOAD_U32(ctx.r30.u32 + -8);
	// lwz r11,12(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 12);
	// lwz r24,-16(r30)
	ctx.r24.u64 = PPC_LOAD_U32(ctx.r30.u32 + -16);
	// lwz r20,1372(r31)
	ctx.r20.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// lwz r19,-20(r30)
	ctx.r19.u64 = PPC_LOAD_U32(ctx.r30.u32 + -20);
	// stw r3,244(r1)
	PPC_STORE_U32(ctx.r1.u32 + 244, ctx.r3.u32);
	// lwz r5,796(r1)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r1.u32 + 796);
	// lwz r10,-24(r30)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r30.u32 + -24);
	// lwz r6,1356(r31)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1356);
	// lwz r3,1352(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1352);
	// stb r28,287(r1)
	PPC_STORE_U8(ctx.r1.u32 + 287, ctx.r28.u8);
	// stw r18,236(r1)
	PPC_STORE_U32(ctx.r1.u32 + 236, ctx.r18.u32);
	// stw r17,228(r1)
	PPC_STORE_U32(ctx.r1.u32 + 228, ctx.r17.u32);
	// stw r16,220(r1)
	PPC_STORE_U32(ctx.r1.u32 + 220, ctx.r16.u32);
	// stw r11,156(r1)
	PPC_STORE_U32(ctx.r1.u32 + 156, ctx.r11.u32);
	// stw r25,212(r1)
	PPC_STORE_U32(ctx.r1.u32 + 212, ctx.r25.u32);
	// stw r24,196(r1)
	PPC_STORE_U32(ctx.r1.u32 + 196, ctx.r24.u32);
	// stw r23,164(r1)
	PPC_STORE_U32(ctx.r1.u32 + 164, ctx.r23.u32);
	// stw r21,108(r1)
	PPC_STORE_U32(ctx.r1.u32 + 108, ctx.r21.u32);
	// stw r20,100(r1)
	PPC_STORE_U32(ctx.r1.u32 + 100, ctx.r20.u32);
	// stw r26,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r26.u32);
	// stw r19,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r19.u32);
	// bl 0x82667c98
	ctx.lr = 0x822DE2C0;
	sub_82667C98(ctx, base);
	// lwz r24,320(r1)
	ctx.r24.u64 = PPC_LOAD_U32(ctx.r1.u32 + 320);
	// cmplwi cr6,r24,0
	ctx.cr6.compare<uint32_t>(ctx.r24.u32, 0, ctx.xer);
	// beq cr6,0x822de378
	if (ctx.cr6.eq) goto loc_822DE378;
	// lwz r3,1372(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,68(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 68);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x822DE2E0;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,1372(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// li r6,0
	ctx.r6.s64 = 0;
	// lwz r26,304(r1)
	ctx.r26.u64 = PPC_LOAD_U32(ctx.r1.u32 + 304);
	// li r5,0
	ctx.r5.s64 = 0;
	// lwz r8,0(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r9,0(r26)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r26.u32 + 0);
	// lwz r7,200(r8)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r8.u32 + 200);
	// lwz r4,12(r9)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12);
	// mtctr r7
	ctx.ctr.u64 = ctx.r7.u64;
	// bctrl 
	ctx.lr = 0x822DE308;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,1372(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// fmr f4,f29
	ctx.fpscr.disableFlushMode();
	ctx.f4.f64 = ctx.f29.f64;
	// fmr f3,f29
	ctx.f3.f64 = ctx.f29.f64;
	// fmr f2,f29
	ctx.f2.f64 = ctx.f29.f64;
	// fmr f1,f29
	ctx.f1.f64 = ctx.f29.f64;
	// lwz r6,0(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,188(r6)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r6.u32 + 188);
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// bctrl 
	ctx.lr = 0x822DE32C;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r3,1372(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// li r4,3
	ctx.r4.s64 = 3;
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,64(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 64);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x822DE344;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lwz r9,1292(r31)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1292);
	// lwz r8,1276(r31)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1276);
	// lwz r4,1372(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// lwz r3,1352(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1352);
	// lwz r6,12(r9)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12);
	// lwz r5,12(r8)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r8.u32 + 12);
	// bl 0x82640f20
	ctx.lr = 0x822DE360;
	sub_82640F20(ctx, base);
	// lwz r3,1372(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// lwz r7,0(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,68(r7)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r7.u32 + 68);
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// bctrl 
	ctx.lr = 0x822DE374;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// b 0x822de37c
	goto loc_822DE37C;
loc_822DE378:
	// lwz r26,304(r1)
	ctx.r26.u64 = PPC_LOAD_U32(ctx.r1.u32 + 304);
loc_822DE37C:
	// lwz r11,12(r30)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r30.u32 + 12);
	// lwz r7,292(r1)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r1.u32 + 292);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// lwz r25,308(r1)
	ctx.r25.u64 = PPC_LOAD_U32(ctx.r1.u32 + 308);
	// stw r11,12(r30)
	PPC_STORE_U32(ctx.r30.u32 + 12, ctx.r11.u32);
loc_822DE390:
	// addi r25,r25,1
	ctx.r25.s64 = ctx.r25.s64 + 1;
	// addi r26,r26,4
	ctx.r26.s64 = ctx.r26.s64 + 4;
	// stw r25,308(r1)
	PPC_STORE_U32(ctx.r1.u32 + 308, ctx.r25.u32);
	// addi r30,r30,624
	ctx.r30.s64 = ctx.r30.s64 + 624;
	// stw r26,304(r1)
	PPC_STORE_U32(ctx.r1.u32 + 304, ctx.r26.u32);
	// cmpwi cr6,r25,2
	ctx.cr6.compare<int32_t>(ctx.r25.s32, 2, ctx.xer);
	// blt cr6,0x822dde98
	if (ctx.cr6.lt) goto loc_822DDE98;
loc_822DE3AC:
	// cmplwi cr6,r24,0
	ctx.cr6.compare<uint32_t>(ctx.r24.u32, 0, ctx.xer);
	// bne cr6,0x822de3d4
	if (!ctx.cr6.eq) goto loc_822DE3D4;
	// lwz r3,1372(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1372);
	// lwz r6,300(r1)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r1.u32 + 300);
	// lwz r5,296(r1)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r1.u32 + 296);
	// lwz r4,288(r1)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r1.u32 + 288);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,176(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 176);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// bctrl 
	ctx.lr = 0x822DE3D4;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
loc_822DE3D4:
	// addi r1,r1,768
	ctx.r1.s64 = ctx.r1.s64 + 768;
	// lfd f29,-160(r1)
	ctx.fpscr.disableFlushMode();
	ctx.f29.u64 = PPC_LOAD_U64(ctx.r1.u32 + -160);
	// lfd f30,-152(r1)
	ctx.f30.u64 = PPC_LOAD_U64(ctx.r1.u32 + -152);
	// lfd f31,-144(r1)
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -144);
	// b 0x82ae34e8
	__restgprlr_16(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DE3E8"))) PPC_WEAK_FUNC(sub_822DE3E8);
PPC_FUNC_IMPL(__imp__sub_822DE3E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r11,92(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 92);
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// bne cr6,0x822de480
	if (!ctx.cr6.eq) goto loc_822DE480;
	// lwz r10,4(r4)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// lwz r11,1352(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// stw r10,1356(r3)
	PPC_STORE_U32(ctx.r3.u32 + 1356, ctx.r10.u32);
	// beq cr6,0x822de480
	if (ctx.cr6.eq) goto loc_822DE480;
	// ld r10,36(r4)
	ctx.r10.u64 = PPC_LOAD_U64(ctx.r4.u32 + 36);
	// std r10,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r10.u64);
	// lfs f13,84(r1)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 84);
	ctx.f13.f64 = double(temp.f32);
	// lfs f0,80(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f0.f64 = double(temp.f32);
	// stfs f0,188(r11)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r11.u32 + 188, temp.u32);
	// stfs f13,192(r11)
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r11.u32 + 192, temp.u32);
	// ld r9,44(r4)
	ctx.r9.u64 = PPC_LOAD_U64(ctx.r4.u32 + 44);
	// std r9,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r9.u64);
	// lwz r8,1352(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// lfs f12,80(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f12.f64 = double(temp.f32);
	// stfs f12,196(r8)
	temp.f32 = float(ctx.f12.f64);
	PPC_STORE_U32(ctx.r8.u32 + 196, temp.u32);
	// lfs f11,84(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 84);
	ctx.f11.f64 = double(temp.f32);
	// stfs f11,200(r8)
	temp.f32 = float(ctx.f11.f64);
	PPC_STORE_U32(ctx.r8.u32 + 200, temp.u32);
	// ld r7,52(r4)
	ctx.r7.u64 = PPC_LOAD_U64(ctx.r4.u32 + 52);
	// std r7,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r7.u64);
	// lwz r6,1352(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// lfs f10,80(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f10.f64 = double(temp.f32);
	// stfs f10,204(r6)
	temp.f32 = float(ctx.f10.f64);
	PPC_STORE_U32(ctx.r6.u32 + 204, temp.u32);
	// lfs f9,84(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 84);
	ctx.f9.f64 = double(temp.f32);
	// stfs f9,208(r6)
	temp.f32 = float(ctx.f9.f64);
	PPC_STORE_U32(ctx.r6.u32 + 208, temp.u32);
	// lwz r5,1352(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// ld r11,60(r4)
	ctx.r11.u64 = PPC_LOAD_U64(ctx.r4.u32 + 60);
	// std r11,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.r11.u64);
	// lfs f8,80(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 80);
	ctx.f8.f64 = double(temp.f32);
	// lfs f7,84(r1)
	temp.u32 = PPC_LOAD_U32(ctx.r1.u32 + 84);
	ctx.f7.f64 = double(temp.f32);
	// stfs f8,212(r5)
	temp.f32 = float(ctx.f8.f64);
	PPC_STORE_U32(ctx.r5.u32 + 212, temp.u32);
	// stfs f7,216(r5)
	temp.f32 = float(ctx.f7.f64);
	PPC_STORE_U32(ctx.r5.u32 + 216, temp.u32);
loc_822DE480:
	// lwz r11,1352(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822de534
	if (ctx.cr6.eq) goto loc_822DE534;
	// lwz r10,92(r4)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r4.u32 + 92);
	// lbz r9,68(r4)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r4.u32 + 68);
	// addi r8,r10,79
	ctx.r8.s64 = ctx.r10.s64 + 79;
	// lwz r7,72(r4)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r4.u32 + 72);
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// rlwinm r5,r8,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// stb r9,312(r6)
	PPC_STORE_U8(ctx.r6.u32 + 312, ctx.r9.u8);
	// stwx r7,r5,r11
	PPC_STORE_U32(ctx.r5.u32 + ctx.r11.u32, ctx.r7.u32);
	// lwz r9,80(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 80);
	// lwz r11,92(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 92);
	// addi r8,r11,82
	ctx.r8.s64 = ctx.r11.s64 + 82;
	// lbz r6,76(r4)
	ctx.r6.u64 = PPC_LOAD_U8(ctx.r4.u32 + 76);
	// rlwinm r5,r8,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r10,1352(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stb r6,324(r7)
	PPC_STORE_U8(ctx.r7.u32 + 324, ctx.r6.u8);
	// stwx r9,r5,r10
	PPC_STORE_U32(ctx.r5.u32 + ctx.r10.u32, ctx.r9.u32);
	// lwz r10,1352(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// lwz r11,92(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 92);
	// addi r7,r11,85
	ctx.r7.s64 = ctx.r11.s64 + 85;
	// add r6,r11,r10
	ctx.r6.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lbz r9,84(r4)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r4.u32 + 84);
	// rlwinm r5,r7,2,0,29
	ctx.r5.u64 = __builtin_rotateleft64(ctx.r7.u32 | (ctx.r7.u64 << 32), 2) & 0xFFFFFFFC;
	// lwz r8,88(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 88);
	// stb r9,336(r6)
	PPC_STORE_U8(ctx.r6.u32 + 336, ctx.r9.u8);
	// stwx r8,r5,r10
	PPC_STORE_U32(ctx.r5.u32 + ctx.r10.u32, ctx.r8.u32);
	// lbz r9,29(r4)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r4.u32 + 29);
	// lwz r10,1352(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// lwz r11,92(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 92);
	// add r8,r10,r11
	ctx.r8.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stb r9,270(r8)
	PPC_STORE_U8(ctx.r8.u32 + 270, ctx.r9.u8);
	// lbz r7,28(r4)
	ctx.r7.u64 = PPC_LOAD_U8(ctx.r4.u32 + 28);
	// lwz r10,1352(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// lwz r11,92(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 92);
	// add r6,r10,r11
	ctx.r6.u64 = ctx.r10.u64 + ctx.r11.u64;
	// stb r7,260(r6)
	PPC_STORE_U8(ctx.r6.u32 + 260, ctx.r7.u8);
	// lbz r5,30(r4)
	ctx.r5.u64 = PPC_LOAD_U8(ctx.r4.u32 + 30);
	// cmplwi cr6,r5,0
	ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
	// beq cr6,0x822de534
	if (ctx.cr6.eq) goto loc_822DE534;
	// lbz r4,31(r4)
	ctx.r4.u64 = PPC_LOAD_U8(ctx.r4.u32 + 31);
	// lwz r3,1352(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 1352);
	// bl 0x82640e38
	ctx.lr = 0x822DE534;
	sub_82640E38(ctx, base);
loc_822DE534:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DE544"))) PPC_WEAK_FUNC(sub_822DE544);
PPC_FUNC_IMPL(__imp__sub_822DE544) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DE548"))) PPC_WEAK_FUNC(sub_822DE548);
PPC_FUNC_IMPL(__imp__sub_822DE548) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34a8
	ctx.lr = 0x822DE550;
	__savegprlr_20(ctx, base);
	// lwz r11,4(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// li r10,5
	ctx.r10.s64 = 5;
	// lwz r8,540(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 540);
	// li r23,16
	ctx.r23.s64 = 16;
	// mulli r9,r11,624
	ctx.r9.s64 = ctx.r11.s64 * 624;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// add r5,r9,r3
	ctx.r5.u64 = ctx.r9.u64 + ctx.r3.u64;
	// li r24,576
	ctx.r24.s64 = 576;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r7,r4,400
	ctx.r7.s64 = ctx.r4.s64 + 400;
	// addi r6,r4,423
	ctx.r6.s64 = ctx.r4.s64 + 423;
	// stw r8,592(r5)
	PPC_STORE_U32(ctx.r5.u32 + 592, ctx.r8.u32);
	// addi r5,r4,401
	ctx.r5.s64 = ctx.r4.s64 + 401;
	// lwz r9,544(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 544);
	// addi r31,r4,424
	ctx.r31.s64 = ctx.r4.s64 + 424;
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r10,r8,624
	ctx.r10.s64 = ctx.r8.s64 * 624;
	// add r10,r10,r3
	ctx.r10.u64 = ctx.r10.u64 + ctx.r3.u64;
	// addi r30,r4,402
	ctx.r30.s64 = ctx.r4.s64 + 402;
	// addi r29,r4,425
	ctx.r29.s64 = ctx.r4.s64 + 425;
	// addi r28,r4,403
	ctx.r28.s64 = ctx.r4.s64 + 403;
	// addi r27,r4,426
	ctx.r27.s64 = ctx.r4.s64 + 426;
	// stw r9,596(r10)
	PPC_STORE_U32(ctx.r10.u32 + 596, ctx.r9.u32);
	// lvx128 v63,r4,r23
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r23.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lwz r9,4(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r9,624
	ctx.r8.s64 = ctx.r9.s64 * 624;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// addi r26,r4,404
	ctx.r26.s64 = ctx.r4.s64 + 404;
	// addi r25,r4,427
	ctx.r25.s64 = ctx.r4.s64 + 427;
	// addi r9,r4,444
	ctx.r9.s64 = ctx.r4.s64 + 444;
	// addi r10,r4,48
	ctx.r10.s64 = ctx.r4.s64 + 48;
	// stvx128 v63,r8,r24
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32 + ctx.r24.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lwz r22,8(r4)
	ctx.r22.u64 = PPC_LOAD_U32(ctx.r4.u32 + 8);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// li r24,-16
	ctx.r24.s64 = -16;
	// li r21,32
	ctx.r21.s64 = 32;
	// stw r22,600(r8)
	PPC_STORE_U32(ctx.r8.u32 + 600, ctx.r22.u32);
	// lfs f0,12(r4)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 12);
	ctx.f0.f64 = double(temp.f32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// li r22,48
	ctx.r22.s64 = 48;
	// stfs f0,604(r8)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r8.u32 + 604, temp.u32);
loc_822DE604:
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// lvx128 v62,r10,r24
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32 + ctx.r24.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// mulli r8,r8,39
	ctx.r8.s64 = ctx.r8.s64 * 39;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// addi r8,r8,1
	ctx.r8.s64 = ctx.r8.s64 + 1;
	// rlwinm r8,r8,4,0,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// stvx128 v62,r8,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32 + ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lbzx r20,r7,r11
	ctx.r20.u64 = PPC_LOAD_U8(ctx.r7.u32 + ctx.r11.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// stb r20,416(r8)
	PPC_STORE_U8(ctx.r8.u32 + 416, ctx.r20.u8);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// lbzx r20,r6,r11
	ctx.r20.u64 = PPC_LOAD_U8(ctx.r6.u32 + ctx.r11.u32);
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// stb r20,441(r8)
	PPC_STORE_U8(ctx.r8.u32 + 441, ctx.r20.u8);
	// lfs f0,4(r9)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 4);
	ctx.f0.f64 = double(temp.f32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,156
	ctx.r8.s64 = ctx.r8.s64 * 156;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// addi r8,r8,117
	ctx.r8.s64 = ctx.r8.s64 + 117;
	// rlwinm r8,r8,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// stfsx f0,r8,r3
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r8.u32 + ctx.r3.u32, temp.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// lvx128 v61,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// mulli r8,r8,39
	ctx.r8.s64 = ctx.r8.s64 * 39;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// addi r8,r8,2
	ctx.r8.s64 = ctx.r8.s64 + 2;
	// rlwinm r8,r8,4,0,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// stvx128 v61,r8,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32 + ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lbzx r20,r5,r11
	ctx.r20.u64 = PPC_LOAD_U8(ctx.r5.u32 + ctx.r11.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// stb r20,417(r8)
	PPC_STORE_U8(ctx.r8.u32 + 417, ctx.r20.u8);
	// lbzx r20,r31,r11
	ctx.r20.u64 = PPC_LOAD_U8(ctx.r31.u32 + ctx.r11.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// stb r20,442(r8)
	PPC_STORE_U8(ctx.r8.u32 + 442, ctx.r20.u8);
	// lfs f13,8(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 8);
	ctx.f13.f64 = double(temp.f32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,156
	ctx.r8.s64 = ctx.r8.s64 * 156;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// addi r8,r8,118
	ctx.r8.s64 = ctx.r8.s64 + 118;
	// rlwinm r8,r8,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// stfsx f13,r8,r3
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r8.u32 + ctx.r3.u32, temp.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// lvx128 v60,r10,r23
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32 + ctx.r23.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// mulli r8,r8,39
	ctx.r8.s64 = ctx.r8.s64 * 39;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// addi r8,r8,3
	ctx.r8.s64 = ctx.r8.s64 + 3;
	// rlwinm r8,r8,4,0,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// stvx128 v60,r8,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32 + ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lbzx r20,r30,r11
	ctx.r20.u64 = PPC_LOAD_U8(ctx.r30.u32 + ctx.r11.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// stb r20,418(r8)
	PPC_STORE_U8(ctx.r8.u32 + 418, ctx.r20.u8);
	// lbzx r20,r29,r11
	ctx.r20.u64 = PPC_LOAD_U8(ctx.r29.u32 + ctx.r11.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// stb r20,443(r8)
	PPC_STORE_U8(ctx.r8.u32 + 443, ctx.r20.u8);
	// lfs f12,12(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 12);
	ctx.f12.f64 = double(temp.f32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,156
	ctx.r8.s64 = ctx.r8.s64 * 156;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// addi r8,r8,119
	ctx.r8.s64 = ctx.r8.s64 + 119;
	// rlwinm r8,r8,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// stfsx f12,r8,r3
	temp.f32 = float(ctx.f12.f64);
	PPC_STORE_U32(ctx.r8.u32 + ctx.r3.u32, temp.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,39
	ctx.r8.s64 = ctx.r8.s64 * 39;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// addi r8,r8,4
	ctx.r8.s64 = ctx.r8.s64 + 4;
	// lvx128 v59,r10,r21
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32 + ctx.r21.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// rlwinm r8,r8,4,0,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// stvx128 v59,r8,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32 + ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lbzx r20,r28,r11
	ctx.r20.u64 = PPC_LOAD_U8(ctx.r28.u32 + ctx.r11.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// stb r20,419(r8)
	PPC_STORE_U8(ctx.r8.u32 + 419, ctx.r20.u8);
	// lbzx r20,r27,r11
	ctx.r20.u64 = PPC_LOAD_U8(ctx.r27.u32 + ctx.r11.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// stb r20,444(r8)
	PPC_STORE_U8(ctx.r8.u32 + 444, ctx.r20.u8);
	// lfs f11,16(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 16);
	ctx.f11.f64 = double(temp.f32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,156
	ctx.r8.s64 = ctx.r8.s64 * 156;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// addi r8,r8,120
	ctx.r8.s64 = ctx.r8.s64 + 120;
	// rlwinm r8,r8,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// stfsx f11,r8,r3
	temp.f32 = float(ctx.f11.f64);
	PPC_STORE_U32(ctx.r8.u32 + ctx.r3.u32, temp.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,39
	ctx.r8.s64 = ctx.r8.s64 * 39;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// lvx128 v58,r10,r22
	simde_mm_store_si128((simde__m128i*)ctx.v58.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32 + ctx.r22.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r10,r10,80
	ctx.r10.s64 = ctx.r10.s64 + 80;
	// addi r8,r8,5
	ctx.r8.s64 = ctx.r8.s64 + 5;
	// rlwinm r8,r8,4,0,27
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 4) & 0xFFFFFFF0;
	// stvx128 v58,r8,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32 + ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lbzx r20,r26,r11
	ctx.r20.u64 = PPC_LOAD_U8(ctx.r26.u32 + ctx.r11.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// stb r20,420(r8)
	PPC_STORE_U8(ctx.r8.u32 + 420, ctx.r20.u8);
	// lbzx r20,r25,r11
	ctx.r20.u64 = PPC_LOAD_U8(ctx.r25.u32 + ctx.r11.u32);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,624
	ctx.r8.s64 = ctx.r8.s64 * 624;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// add r8,r8,r3
	ctx.r8.u64 = ctx.r8.u64 + ctx.r3.u64;
	// stb r20,445(r8)
	PPC_STORE_U8(ctx.r8.u32 + 445, ctx.r20.u8);
	// lfsu f0,20(r9)
	ea = 20 + ctx.r9.u32;
	temp.u32 = PPC_LOAD_U32(ea);
	ctx.f0.f64 = double(temp.f32);
	ctx.r9.u32 = ea;
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r8,r8,156
	ctx.r8.s64 = ctx.r8.s64 * 156;
	// add r8,r8,r11
	ctx.r8.u64 = ctx.r8.u64 + ctx.r11.u64;
	// addi r11,r11,5
	ctx.r11.s64 = ctx.r11.s64 + 5;
	// addi r8,r8,121
	ctx.r8.s64 = ctx.r8.s64 + 121;
	// rlwinm r8,r8,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 2) & 0xFFFFFFFC;
	// stfsx f0,r8,r3
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r8.u32 + ctx.r3.u32, temp.u32);
	// bdnz 0x822de604
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_822DE604;
	// lwz r11,4(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// li r10,0
	ctx.r10.s64 = 0;
	// lwz r9,548(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 548);
	// mulli r11,r11,624
	ctx.r11.s64 = ctx.r11.s64 * 624;
	// add r8,r11,r3
	ctx.r8.u64 = ctx.r11.u64 + ctx.r3.u64;
	// stw r9,608(r8)
	PPC_STORE_U32(ctx.r8.u32 + 608, ctx.r9.u32);
	// lwz r7,4(r4)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// lwz r6,552(r4)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r4.u32 + 552);
	// mulli r11,r7,624
	ctx.r11.s64 = ctx.r7.s64 * 624;
	// add r5,r11,r3
	ctx.r5.u64 = ctx.r11.u64 + ctx.r3.u64;
	// stw r6,612(r5)
	PPC_STORE_U32(ctx.r5.u32 + 612, ctx.r6.u32);
	// lwz r9,556(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 556);
	// lwz r8,4(r4)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r11,r8,624
	ctx.r11.s64 = ctx.r8.s64 * 624;
	// add r7,r11,r3
	ctx.r7.u64 = ctx.r11.u64 + ctx.r3.u64;
	// stw r9,616(r7)
	PPC_STORE_U32(ctx.r7.u32 + 616, ctx.r9.u32);
	// lwz r5,560(r4)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r4.u32 + 560);
	// lwz r6,4(r4)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r11,r6,624
	ctx.r11.s64 = ctx.r6.s64 * 624;
	// add r11,r11,r3
	ctx.r11.u64 = ctx.r11.u64 + ctx.r3.u64;
	// stw r5,620(r11)
	PPC_STORE_U32(ctx.r11.u32 + 620, ctx.r5.u32);
	// lfs f0,564(r4)
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 564);
	ctx.f0.f64 = double(temp.f32);
	// lwz r11,4(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// mulli r8,r9,624
	ctx.r8.s64 = ctx.r9.s64 * 624;
	// stfsx f0,r8,r3
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r8.u32 + ctx.r3.u32, temp.u32);
	// lwz r7,4(r4)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// mulli r11,r7,624
	ctx.r11.s64 = ctx.r7.s64 * 624;
	// add r6,r11,r3
	ctx.r6.u64 = ctx.r11.u64 + ctx.r3.u64;
	// stw r10,628(r6)
	PPC_STORE_U32(ctx.r6.u32 + 628, ctx.r10.u32);
	// b 0x82ae34f8
	__restgprlr_20(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DE894"))) PPC_WEAK_FUNC(sub_822DE894);
PPC_FUNC_IMPL(__imp__sub_822DE894) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DE898"))) PPC_WEAK_FUNC(sub_822DE898);
PPC_FUNC_IMPL(__imp__sub_822DE898) {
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
	// lis r11,-31946
	ctx.r11.s64 = -2093613056;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r10,r11,17424
	ctx.r10.s64 = ctx.r11.s64 + 17424;
	// lbz r9,2132(r10)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r10.u32 + 2132);
	// lwz r10,224(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 224);
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// subfe r6,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r6.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// and r11,r6,r10
	ctx.r11.u64 = ctx.r6.u64 & ctx.r10.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822de938
	if (ctx.cr6.eq) goto loc_822DE938;
	// lis r10,0
	ctx.r10.s64 = 0;
	// lwz r9,48(r11)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r11.u32 + 48);
	// ori r8,r10,50808
	ctx.r8.u64 = ctx.r10.u64 | 50808;
	// lwzx r31,r9,r8
	ctx.r31.u64 = PPC_LOAD_U32(ctx.r9.u32 + ctx.r8.u32);
	// cmplwi cr6,r31,0
	ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x822de938
	if (ctx.cr6.eq) goto loc_822DE938;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8229bbb8
	ctx.lr = 0x822DE8F4;
	sub_8229BBB8(ctx, base);
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// stw r3,1348(r30)
	PPC_STORE_U32(ctx.r30.u32 + 1348, ctx.r3.u32);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// lwz r11,-2204(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -2204);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822de924
	if (ctx.cr6.eq) goto loc_822DE924;
	// lwz r10,1268(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 1268);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x822de924
	if (ctx.cr6.eq) goto loc_822DE924;
	// rotlwi r11,r10,0
	ctx.r11.u64 = __builtin_rotateleft32(ctx.r10.u32, 0);
	// lwz r5,12(r11)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r11.u32 + 12);
	// b 0x822de928
	goto loc_822DE928;
loc_822DE924:
	// li r5,0
	ctx.r5.s64 = 0;
loc_822DE928:
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8227b288
	ctx.lr = 0x822DE930;
	sub_8227B288(ctx, base);
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,1380(r30)
	PPC_STORE_U8(ctx.r30.u32 + 1380, ctx.r11.u8);
loc_822DE938:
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

__attribute__((alias("__imp__sub_822DE950"))) PPC_WEAK_FUNC(sub_822DE950);
PPC_FUNC_IMPL(__imp__sub_822DE950) {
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
	// lis r11,-31946
	ctx.r11.s64 = -2093613056;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r10,r11,17424
	ctx.r10.s64 = ctx.r11.s64 + 17424;
	// lbz r9,2132(r10)
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r10.u32 + 2132);
	// lwz r10,224(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 224);
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// subfe r6,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r6.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// and r11,r6,r10
	ctx.r11.u64 = ctx.r6.u64 & ctx.r10.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822de9b0
	if (ctx.cr6.eq) goto loc_822DE9B0;
	// lis r10,0
	ctx.r10.s64 = 0;
	// lwz r9,48(r11)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r11.u32 + 48);
	// ori r8,r10,50808
	ctx.r8.u64 = ctx.r10.u64 | 50808;
	// lwzx r3,r9,r8
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r9.u32 + ctx.r8.u32);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x822de9b0
	if (ctx.cr6.eq) goto loc_822DE9B0;
	// lwz r4,1348(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 1348);
	// bl 0x8229bc90
	ctx.lr = 0x822DE9A8;
	sub_8229BC90(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// stb r11,1380(r31)
	PPC_STORE_U8(ctx.r31.u32 + 1380, ctx.r11.u8);
loc_822DE9B0:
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

__attribute__((alias("__imp__sub_822DE9C4"))) PPC_WEAK_FUNC(sub_822DE9C4);
PPC_FUNC_IMPL(__imp__sub_822DE9C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DE9C8"))) PPC_WEAK_FUNC(sub_822DE9C8);
PPC_FUNC_IMPL(__imp__sub_822DE9C8) {
	PPC_FUNC_PROLOGUE();
	// lbz r10,41(r3)
	ctx.r10.u64 = PPC_LOAD_U8(ctx.r3.u32 + 41);
	// addi r11,r4,-1
	ctx.r11.s64 = ctx.r4.s64 + -1;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x822de9ec
	if (ctx.cr6.eq) goto loc_822DE9EC;
	// lwz r10,16(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// mulli r11,r4,104
	ctx.r11.s64 = ctx.r4.s64 * 104;
	// add r11,r11,r10
	ctx.r11.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r11,-100(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -100);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
loc_822DE9EC:
	// lwz r10,16(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// mulli r11,r11,104
	ctx.r11.s64 = ctx.r11.s64 * 104;
	// add r3,r11,r10
	ctx.r3.u64 = ctx.r11.u64 + ctx.r10.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DE9FC"))) PPC_WEAK_FUNC(sub_822DE9FC);
PPC_FUNC_IMPL(__imp__sub_822DE9FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DEA00"))) PPC_WEAK_FUNC(sub_822DEA00);
PPC_FUNC_IMPL(__imp__sub_822DEA00) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,16(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// mulli r10,r4,104
	ctx.r10.s64 = ctx.r4.s64 * 104;
	// add r11,r10,r11
	ctx.r11.u64 = ctx.r10.u64 + ctx.r11.u64;
	// lwz r3,-100(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + -100);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DEA14"))) PPC_WEAK_FUNC(sub_822DEA14);
PPC_FUNC_IMPL(__imp__sub_822DEA14) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DEA18"))) PPC_WEAK_FUNC(sub_822DEA18);
PPC_FUNC_IMPL(__imp__sub_822DEA18) {
	PPC_FUNC_PROLOGUE();
	// clrlwi r11,r6,24
	ctx.r11.u64 = ctx.r6.u32 & 0xFF;
	// mr r7,r4
	ctx.r7.u64 = ctx.r4.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x822dea60
	if (!ctx.cr6.eq) goto loc_822DEA60;
	// lbz r11,24(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 24);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dea40
	if (ctx.cr6.eq) goto loc_822DEA40;
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lwz r6,-26300(r11)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r11.u32 + -26300);
	// b 0x822dea48
	goto loc_822DEA48;
loc_822DEA40:
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lwz r6,-26296(r11)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r11.u32 + -26296);
loc_822DEA48:
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// mr r3,r5
	ctx.r3.u64 = ctx.r5.u64;
	// addi r4,r10,30372
	ctx.r4.s64 = ctx.r10.s64 + 30372;
	// lwz r5,-26308(r11)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r11.u32 + -26308);
	// b 0x8226a698
	sub_8226A698(ctx, base);
	return;
loc_822DEA60:
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// mr r3,r5
	ctx.r3.u64 = ctx.r5.u64;
	// mr r6,r7
	ctx.r6.u64 = ctx.r7.u64;
	// addi r4,r10,-3824
	ctx.r4.s64 = ctx.r10.s64 + -3824;
	// lwz r5,-26304(r11)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r11.u32 + -26304);
	// b 0x8226a698
	sub_8226A698(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DEA7C"))) PPC_WEAK_FUNC(sub_822DEA7C);
PPC_FUNC_IMPL(__imp__sub_822DEA7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DEA80"))) PPC_WEAK_FUNC(sub_822DEA80);
PPC_FUNC_IMPL(__imp__sub_822DEA80) {
	PPC_FUNC_PROLOGUE();
	// lbz r11,24(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 24);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dea98
	if (ctx.cr6.eq) goto loc_822DEA98;
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lwz r3,-26300(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + -26300);
	// blr 
	return;
loc_822DEA98:
	// lis r11,-31963
	ctx.r11.s64 = -2094727168;
	// lwz r3,-26296(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + -26296);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DEAA4"))) PPC_WEAK_FUNC(sub_822DEAA4);
PPC_FUNC_IMPL(__imp__sub_822DEAA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DEAA8"))) PPC_WEAK_FUNC(sub_822DEAA8);
PPC_FUNC_IMPL(__imp__sub_822DEAA8) {
	PPC_FUNC_PROLOGUE();
	// stw r4,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r4.u32);
	// stw r5,8(r3)
	PPC_STORE_U32(ctx.r3.u32 + 8, ctx.r5.u32);
	// stb r6,12(r3)
	PPC_STORE_U8(ctx.r3.u32 + 12, ctx.r6.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DEAB8"))) PPC_WEAK_FUNC(sub_822DEAB8);
PPC_FUNC_IMPL(__imp__sub_822DEAB8) {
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
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// bl 0x82decdd0
	ctx.lr = 0x822DEAD8;
	sub_82DECDD0(ctx, base);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r4,r11,12560
	ctx.r4.s64 = ctx.r11.s64 + 12560;
	// addi r5,r31,12
	ctx.r5.s64 = ctx.r31.s64 + 12;
	// bl 0x8228aae0
	ctx.lr = 0x822DEAEC;
	sub_8228AAE0(ctx, base);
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

__attribute__((alias("__imp__sub_822DEB08"))) PPC_WEAK_FUNC(sub_822DEB08);
PPC_FUNC_IMPL(__imp__sub_822DEB08) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34cc
	ctx.lr = 0x822DEB10;
	__savegprlr_29(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// bl 0x82decdd0
	ctx.lr = 0x822DEB24;
	sub_82DECDD0(ctx, base);
	// lwz r11,4(r29)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r29.u32 + 4);
	// cmpwi cr6,r11,-1
	ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
	// bne cr6,0x822deb6c
	if (!ctx.cr6.eq) goto loc_822DEB6C;
	// lwz r11,0(r30)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r30.u32 + 0);
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r4,r10,30468
	ctx.r4.s64 = ctx.r10.s64 + 30468;
	// lwz r9,4(r11)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r11.u32 + 4);
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
	// bctrl 
	ctx.lr = 0x822DEB4C;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// mr r5,r3
	ctx.r5.u64 = ctx.r3.u64;
	// addi r4,r8,12560
	ctx.r4.s64 = ctx.r8.s64 + 12560;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8228aae0
	ctx.lr = 0x822DEB60;
	sub_8228AAE0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
loc_822DEB6C:
	// li r8,32
	ctx.r8.s64 = 32;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// mr r6,r30
	ctx.r6.u64 = ctx.r30.u64;
	// li r5,0
	ctx.r5.s64 = 0;
	// addi r4,r11,1
	ctx.r4.s64 = ctx.r11.s64 + 1;
	// li r3,1
	ctx.r3.s64 = 1;
	// bl 0x8227d370
	ctx.lr = 0x822DEB88;
	sub_8227D370(ctx, base);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,12560
	ctx.r4.s64 = ctx.r11.s64 + 12560;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x8228aae0
	ctx.lr = 0x822DEB9C;
	sub_8228AAE0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DEBA8"))) PPC_WEAK_FUNC(sub_822DEBA8);
PPC_FUNC_IMPL(__imp__sub_822DEBA8) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,0(r4)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r4.u32 + 0);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r11,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// lwz r9,4(r4)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r4.u32 + 4);
	// stw r9,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r9.u32);
	// stb r10,8(r3)
	PPC_STORE_U8(ctx.r3.u32 + 8, ctx.r10.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DEBC4"))) PPC_WEAK_FUNC(sub_822DEBC4);
PPC_FUNC_IMPL(__imp__sub_822DEBC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DEBC8"))) PPC_WEAK_FUNC(sub_822DEBC8);
PPC_FUNC_IMPL(__imp__sub_822DEBC8) {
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
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// bl 0x82decdd0
	ctx.lr = 0x822DEBEC;
	sub_82DECDD0(ctx, base);
	// lwz r10,28(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 28);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,26368
	ctx.r4.s64 = ctx.r11.s64 + 26368;
	// lwz r3,16(r10)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + 16);
	// bl 0x829af548
	ctx.lr = 0x822DEC00;
	sub_829AF548(ctx, base);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x822decb8
	if (ctx.cr6.eq) goto loc_822DECB8;
	// lis r9,-32242
	ctx.r9.s64 = -2113011712;
	// lwz r11,8(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// lfs f12,4(r31)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r31.u32 + 4);
	ctx.f12.f64 = double(temp.f32);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// lfs f13,20748(r9)
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 20748);
	ctx.f13.f64 = double(temp.f32);
	// bne cr6,0x822dec50
	if (!ctx.cr6.eq) goto loc_822DEC50;
	// lwz r11,28(r31)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r31.u32 + 28);
	// lis r10,-32242
	ctx.r10.s64 = -2113011712;
	// lis r8,-32255
	ctx.r8.s64 = -2113863680;
	// addi r4,r8,26848
	ctx.r4.s64 = ctx.r8.s64 + 26848;
	// lwz r3,4(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 4);
	// lfs f0,20720(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 20720);
	ctx.f0.f64 = double(temp.f32);
	// fmuls f0,f0,f13
	ctx.f0.f64 = double(float(ctx.f0.f64 * ctx.f13.f64));
	// lwz r7,0(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r6,4(r7)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r7.u32 + 4);
	// fmuls f31,f0,f12
	ctx.f31.f64 = double(float(ctx.f0.f64 * ctx.f12.f64));
	// mtctr r6
	ctx.ctr.u64 = ctx.r6.u64;
	// b 0x822dec88
	goto loc_822DEC88;
loc_822DEC50:
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lwz r10,28(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 28);
	// lis r8,-32242
	ctx.r8.s64 = -2113011712;
	// lis r7,-32255
	ctx.r7.s64 = -2113863680;
	// addi r4,r7,26856
	ctx.r4.s64 = ctx.r7.s64 + 26856;
	// lfs f0,20720(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 20720);
	ctx.f0.f64 = double(temp.f32);
	// lwz r3,4(r10)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// fmuls f13,f0,f13
	ctx.f13.f64 = double(float(ctx.f0.f64 * ctx.f13.f64));
	// lfs f0,19564(r8)
	temp.u32 = PPC_LOAD_U32(ctx.r8.u32 + 19564);
	ctx.f0.f64 = double(temp.f32);
	// lwz r6,0(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r5,4(r6)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r6.u32 + 4);
	// fmuls f12,f13,f12
	ctx.f12.f64 = double(float(ctx.f13.f64 * ctx.f12.f64));
	// mtctr r5
	ctx.ctr.u64 = ctx.r5.u64;
	// fdivs f31,f12,f0
	ctx.f31.f64 = double(float(ctx.f12.f64 / ctx.f0.f64));
loc_822DEC88:
	// bctrl 
	ctx.lr = 0x822DEC8C;
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// mr r6,r3
	ctx.r6.u64 = ctx.r3.u64;
	// addi r4,r10,30476
	ctx.r4.s64 = ctx.r10.s64 + 30476;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// lfs f0,9844(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9844);
	ctx.f0.f64 = double(temp.f32);
	// fadds f0,f31,f0
	ctx.f0.f64 = double(float(ctx.f31.f64 + ctx.f0.f64));
	// fctiwz f13,f0
	ctx.f13.s64 = (ctx.f0.f64 > double(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// stfd f13,80(r1)
	PPC_STORE_U64(ctx.r1.u32 + 80, ctx.f13.u64);
	// lwz r5,84(r1)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r1.u32 + 84);
	// bl 0x8228aae0
	ctx.lr = 0x822DECB8;
	sub_8228AAE0(ctx, base);
loc_822DECB8:
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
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

__attribute__((alias("__imp__sub_822DECD8"))) PPC_WEAK_FUNC(sub_822DECD8);
PPC_FUNC_IMPL(__imp__sub_822DECD8) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,12(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 12);
	// stw r4,12(r3)
	PPC_STORE_U32(ctx.r3.u32 + 12, ctx.r4.u32);
	// stw r11,16(r3)
	PPC_STORE_U32(ctx.r3.u32 + 16, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DECE8"))) PPC_WEAK_FUNC(sub_822DECE8);
PPC_FUNC_IMPL(__imp__sub_822DECE8) {
	PPC_FUNC_PROLOGUE();
	// li r11,0
	ctx.r11.s64 = 0;
	// stb r11,21(r3)
	PPC_STORE_U8(ctx.r3.u32 + 21, ctx.r11.u8);
	// stb r11,20(r3)
	PPC_STORE_U8(ctx.r3.u32 + 20, ctx.r11.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DECF8"))) PPC_WEAK_FUNC(sub_822DECF8);
PPC_FUNC_IMPL(__imp__sub_822DECF8) {
	PPC_FUNC_PROLOGUE();
	// li r11,1
	ctx.r11.s64 = 1;
	// stb r11,20(r3)
	PPC_STORE_U8(ctx.r3.u32 + 20, ctx.r11.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DED04"))) PPC_WEAK_FUNC(sub_822DED04);
PPC_FUNC_IMPL(__imp__sub_822DED04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DED08"))) PPC_WEAK_FUNC(sub_822DED08);
PPC_FUNC_IMPL(__imp__sub_822DED08) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34a0
	ctx.lr = 0x822DED10;
	__savegprlr_18(ctx, base);
	// stwu r1,-208(r1)
	ea = -208 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// addis r30,r3,1
	ctx.r30.s64 = ctx.r3.s64 + 65536;
	// lis r8,0
	ctx.r8.s64 = 0;
	// lis r6,0
	ctx.r6.s64 = 0;
	// lis r5,0
	ctx.r5.s64 = 0;
	// lis r4,0
	ctx.r4.s64 = 0;
	// lis r11,0
	ctx.r11.s64 = 0;
	// lis r29,0
	ctx.r29.s64 = 0;
	// lis r28,0
	ctx.r28.s64 = 0;
	// lis r27,0
	ctx.r27.s64 = 0;
	// lis r26,0
	ctx.r26.s64 = 0;
	// lis r25,0
	ctx.r25.s64 = 0;
	// lis r24,0
	ctx.r24.s64 = 0;
	// lis r23,0
	ctx.r23.s64 = 0;
	// lis r22,0
	ctx.r22.s64 = 0;
	// lis r21,0
	ctx.r21.s64 = 0;
	// lis r20,0
	ctx.r20.s64 = 0;
	// lis r19,0
	ctx.r19.s64 = 0;
	// lis r18,0
	ctx.r18.s64 = 0;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// ori r8,r8,51904
	ctx.r8.u64 = ctx.r8.u64 | 51904;
	// ori r6,r6,51856
	ctx.r6.u64 = ctx.r6.u64 | 51856;
	// ori r5,r5,51808
	ctx.r5.u64 = ctx.r5.u64 | 51808;
	// ori r4,r4,51760
	ctx.r4.u64 = ctx.r4.u64 | 51760;
	// ori r11,r11,51712
	ctx.r11.u64 = ctx.r11.u64 | 51712;
	// addi r30,r30,-14720
	ctx.r30.s64 = ctx.r30.s64 + -14720;
	// lis r7,-32255
	ctx.r7.s64 = -2113863680;
	// ori r29,r29,51664
	ctx.r29.u64 = ctx.r29.u64 | 51664;
	// ori r28,r28,51616
	ctx.r28.u64 = ctx.r28.u64 | 51616;
	// ori r27,r27,51568
	ctx.r27.u64 = ctx.r27.u64 | 51568;
	// ori r26,r26,51520
	ctx.r26.u64 = ctx.r26.u64 | 51520;
	// ori r25,r25,51472
	ctx.r25.u64 = ctx.r25.u64 | 51472;
	// ori r24,r24,51424
	ctx.r24.u64 = ctx.r24.u64 | 51424;
	// ori r23,r23,51376
	ctx.r23.u64 = ctx.r23.u64 | 51376;
	// ori r22,r22,51328
	ctx.r22.u64 = ctx.r22.u64 | 51328;
	// ori r21,r21,51280
	ctx.r21.u64 = ctx.r21.u64 | 51280;
	// ori r20,r20,51232
	ctx.r20.u64 = ctx.r20.u64 | 51232;
	// ori r19,r19,51184
	ctx.r19.u64 = ctx.r19.u64 | 51184;
	// ori r18,r18,51136
	ctx.r18.u64 = ctx.r18.u64 | 51136;
	// addi r3,r10,30496
	ctx.r3.s64 = ctx.r10.s64 + 30496;
	// addi r7,r7,-21676
	ctx.r7.s64 = ctx.r7.s64 + -21676;
	// addi r10,r9,30484
	ctx.r10.s64 = ctx.r9.s64 + 30484;
	// stw r3,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r3.u32);
	// stwx r7,r31,r8
	PPC_STORE_U32(ctx.r31.u32 + ctx.r8.u32, ctx.r7.u32);
	// addis r3,r31,1
	ctx.r3.s64 = ctx.r31.s64 + 65536;
	// stwx r7,r31,r6
	PPC_STORE_U32(ctx.r31.u32 + ctx.r6.u32, ctx.r7.u32);
	// stwx r7,r31,r5
	PPC_STORE_U32(ctx.r31.u32 + ctx.r5.u32, ctx.r7.u32);
	// addi r3,r3,-14572
	ctx.r3.s64 = ctx.r3.s64 + -14572;
	// stwx r7,r31,r4
	PPC_STORE_U32(ctx.r31.u32 + ctx.r4.u32, ctx.r7.u32);
	// stwx r7,r31,r11
	PPC_STORE_U32(ctx.r31.u32 + ctx.r11.u32, ctx.r7.u32);
	// stwx r7,r31,r29
	PPC_STORE_U32(ctx.r31.u32 + ctx.r29.u32, ctx.r7.u32);
	// stwx r7,r31,r28
	PPC_STORE_U32(ctx.r31.u32 + ctx.r28.u32, ctx.r7.u32);
	// stwx r7,r31,r27
	PPC_STORE_U32(ctx.r31.u32 + ctx.r27.u32, ctx.r7.u32);
	// stwx r7,r31,r26
	PPC_STORE_U32(ctx.r31.u32 + ctx.r26.u32, ctx.r7.u32);
	// stwx r7,r31,r25
	PPC_STORE_U32(ctx.r31.u32 + ctx.r25.u32, ctx.r7.u32);
	// stwx r7,r31,r24
	PPC_STORE_U32(ctx.r31.u32 + ctx.r24.u32, ctx.r7.u32);
	// stwx r7,r31,r23
	PPC_STORE_U32(ctx.r31.u32 + ctx.r23.u32, ctx.r7.u32);
	// stwx r7,r31,r22
	PPC_STORE_U32(ctx.r31.u32 + ctx.r22.u32, ctx.r7.u32);
	// stwx r7,r31,r21
	PPC_STORE_U32(ctx.r31.u32 + ctx.r21.u32, ctx.r7.u32);
	// stwx r7,r31,r20
	PPC_STORE_U32(ctx.r31.u32 + ctx.r20.u32, ctx.r7.u32);
	// stwx r7,r31,r19
	PPC_STORE_U32(ctx.r31.u32 + ctx.r19.u32, ctx.r7.u32);
	// stwx r7,r31,r18
	PPC_STORE_U32(ctx.r31.u32 + ctx.r18.u32, ctx.r7.u32);
	// stw r10,0(r30)
	PPC_STORE_U32(ctx.r30.u32 + 0, ctx.r10.u32);
	// bl 0x8226d6e0
	ctx.lr = 0x822DEE18;
	sub_8226D6E0(ctx, base);
	// addis r3,r31,1
	ctx.r3.s64 = ctx.r31.s64 + 65536;
	// addi r3,r3,-14704
	ctx.r3.s64 = ctx.r3.s64 + -14704;
	// bl 0x8226d6e0
	ctx.lr = 0x822DEE24;
	sub_8226D6E0(ctx, base);
	// lis r7,-32256
	ctx.r7.s64 = -2113929216;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r6,r7,9988
	ctx.r6.s64 = ctx.r7.s64 + 9988;
	// stw r6,0(r30)
	PPC_STORE_U32(ctx.r30.u32 + 0, ctx.r6.u32);
	// bl 0x822c86b0
	ctx.lr = 0x822DEE38;
	sub_822C86B0(ctx, base);
	// addi r1,r1,208
	ctx.r1.s64 = ctx.r1.s64 + 208;
	// b 0x82ae34f0
	__restgprlr_18(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DEE40"))) PPC_WEAK_FUNC(sub_822DEE40);
PPC_FUNC_IMPL(__imp__sub_822DEE40) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34cc
	ctx.lr = 0x822DEE48;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// mr r29,r3
	ctx.r29.u64 = ctx.r3.u64;
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// mr r31,r4
	ctx.r31.u64 = ctx.r4.u64;
	// lwz r4,19908(r11)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r11.u32 + 19908);
	// bl 0x8298d390
	ctx.lr = 0x822DEE64;
	sub_8298D390(ctx, base);
	// clrlwi r10,r3,24
	ctx.r10.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x822def20
	if (ctx.cr6.eq) goto loc_822DEF20;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lwz r30,24(r31)
	ctx.r30.u64 = PPC_LOAD_U32(ctx.r31.u32 + 24);
	// lwz r3,8(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8);
	// addi r4,r11,30584
	ctx.r4.s64 = ctx.r11.s64 + 30584;
	// bl 0x82ae3540
	ctx.lr = 0x822DEE84;
	sub_82AE3540(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x822def20
	if (ctx.cr6.eq) goto loc_822DEF20;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lwz r3,8(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8);
	// addi r4,r11,30568
	ctx.r4.s64 = ctx.r11.s64 + 30568;
	// bl 0x82ae3540
	ctx.lr = 0x822DEE9C;
	sub_82AE3540(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// beq cr6,0x822def20
	if (ctx.cr6.eq) goto loc_822DEF20;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lwz r3,8(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8);
	// addi r4,r11,30540
	ctx.r4.s64 = ctx.r11.s64 + 30540;
	// bl 0x82ae3540
	ctx.lr = 0x822DEEB4;
	sub_82AE3540(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x822deee8
	if (!ctx.cr6.eq) goto loc_822DEEE8;
	// addis r31,r29,-1
	ctx.r31.s64 = ctx.r29.s64 + -65536;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r31,r31,14720
	ctx.r31.s64 = ctx.r31.s64 + 14720;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x822cdf60
	ctx.lr = 0x822DEED0;
	sub_822CDF60(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x822cb178
	ctx.lr = 0x822DEEDC;
	sub_822CB178(ctx, base);
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
loc_822DEEE8:
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lwz r3,8(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8);
	// addi r4,r11,30516
	ctx.r4.s64 = ctx.r11.s64 + 30516;
	// bl 0x82ae3540
	ctx.lr = 0x822DEEF8;
	sub_82AE3540(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x822def20
	if (!ctx.cr6.eq) goto loc_822DEF20;
	// addis r31,r29,-1
	ctx.r31.s64 = ctx.r29.s64 + -65536;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r31,r31,14720
	ctx.r31.s64 = ctx.r31.s64 + 14720;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x822ce0b0
	ctx.lr = 0x822DEF14;
	sub_822CE0B0(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x822cb510
	ctx.lr = 0x822DEF20;
	sub_822CB510(ctx, base);
loc_822DEF20:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DEF2C"))) PPC_WEAK_FUNC(sub_822DEF2C);
PPC_FUNC_IMPL(__imp__sub_822DEF2C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DEF30"))) PPC_WEAK_FUNC(sub_822DEF30);
PPC_FUNC_IMPL(__imp__sub_822DEF30) {
	PPC_FUNC_PROLOGUE();
	// li r5,1400
	ctx.r5.s64 = 1400;
	// li r4,3300
	ctx.r4.s64 = 3300;
	// b 0x822a9e00
	sub_822A9E00(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DEF3C"))) PPC_WEAK_FUNC(sub_822DEF3C);
PPC_FUNC_IMPL(__imp__sub_822DEF3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DEF40"))) PPC_WEAK_FUNC(sub_822DEF40);
PPC_FUNC_IMPL(__imp__sub_822DEF40) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34c4
	ctx.lr = 0x822DEF48;
	__savegprlr_27(ctx, base);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// addis r28,r3,1
	ctx.r28.s64 = ctx.r3.s64 + 65536;
	// lwz r29,428(r3)
	ctx.r29.u64 = PPC_LOAD_U32(ctx.r3.u32 + 428);
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// lwz r6,8(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// addi r28,r28,-14704
	ctx.r28.s64 = ctx.r28.s64 + -14704;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r3,r28
	ctx.r3.u64 = ctx.r28.u64;
	// addi r7,r10,-22184
	ctx.r7.s64 = ctx.r10.s64 + -22184;
	// li r9,1
	ctx.r9.s64 = 1;
	// li r8,5
	ctx.r8.s64 = 5;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x8226d718
	ctx.lr = 0x822DEF80;
	sub_8226D718(ctx, base);
	// addis r27,r31,1
	ctx.r27.s64 = ctx.r31.s64 + 65536;
	// lis r8,-32255
	ctx.r8.s64 = -2113863680;
	// lwz r6,8(r31)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r31.u32 + 8);
	// addi r27,r27,-14572
	ctx.r27.s64 = ctx.r27.s64 + -14572;
	// addi r7,r8,-22144
	ctx.r7.s64 = ctx.r8.s64 + -22144;
	// mr r3,r27
	ctx.r3.u64 = ctx.r27.u64;
	// li r9,5000
	ctx.r9.s64 = 5000;
	// li r8,6
	ctx.r8.s64 = 6;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x8226d718
	ctx.lr = 0x822DEFAC;
	sub_8226D718(ctx, base);
	// li r5,0
	ctx.r5.s64 = 0;
	// mr r4,r28
	ctx.r4.u64 = ctx.r28.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82258ea8
	ctx.lr = 0x822DEFBC;
	sub_82258EA8(ctx, base);
	// li r5,1
	ctx.r5.s64 = 1;
	// mr r4,r27
	ctx.r4.u64 = ctx.r27.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82258ea8
	ctx.lr = 0x822DEFCC;
	sub_82258EA8(ctx, base);
	// addis r30,r31,1
	ctx.r30.s64 = ctx.r31.s64 + 65536;
	// lis r6,-32255
	ctx.r6.s64 = -2113863680;
	// addi r30,r30,-14728
	ctx.r30.s64 = ctx.r30.s64 + -14728;
	// addi r4,r6,30620
	ctx.r4.s64 = ctx.r6.s64 + 30620;
	// lwz r3,0(r30)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r30.u32 + 0);
	// bl 0x8229bbb8
	ctx.lr = 0x822DEFE4;
	sub_8229BBB8(ctx, base);
	// lis r5,0
	ctx.r5.s64 = 0;
	// lwz r11,0(r30)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r30.u32 + 0);
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// ori r5,r5,51096
	ctx.r5.u64 = ctx.r5.u64 | 51096;
	// addi r4,r10,30608
	ctx.r4.s64 = ctx.r10.s64 + 30608;
	// stwx r3,r31,r5
	PPC_STORE_U32(ctx.r31.u32 + ctx.r5.u32, ctx.r3.u32);
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// bl 0x8229bbb8
	ctx.lr = 0x822DF004;
	sub_8229BBB8(ctx, base);
	// lis r9,0
	ctx.r9.s64 = 0;
	// lwz r8,0(r30)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r30.u32 + 0);
	// lis r7,-32255
	ctx.r7.s64 = -2113863680;
	// ori r9,r9,51100
	ctx.r9.u64 = ctx.r9.u64 | 51100;
	// addi r4,r7,30596
	ctx.r4.s64 = ctx.r7.s64 + 30596;
	// stwx r3,r31,r9
	PPC_STORE_U32(ctx.r31.u32 + ctx.r9.u32, ctx.r3.u32);
	// mr r3,r8
	ctx.r3.u64 = ctx.r8.u64;
	// bl 0x8229bbb8
	ctx.lr = 0x822DF024;
	sub_8229BBB8(ctx, base);
	// lis r6,0
	ctx.r6.s64 = 0;
	// ori r6,r6,51104
	ctx.r6.u64 = ctx.r6.u64 | 51104;
	// stwx r3,r31,r6
	PPC_STORE_U32(ctx.r31.u32 + ctx.r6.u32, ctx.r3.u32);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// b 0x82ae3514
	__restgprlr_27(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF038"))) PPC_WEAK_FUNC(sub_822DF038);
PPC_FUNC_IMPL(__imp__sub_822DF038) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// std r31,-8(r1)
	PPC_STORE_U64(ctx.r1.u32 + -8, ctx.r31.u64);
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// lis r6,-32255
	ctx.r6.s64 = -2113863680;
	// addi r4,r10,-20064
	ctx.r4.s64 = ctx.r10.s64 + -20064;
	// lis r11,-32241
	ctx.r11.s64 = -2112946176;
	// lis r9,0
	ctx.r9.s64 = 0;
	// addi r6,r6,-16320
	ctx.r6.s64 = ctx.r6.s64 + -16320;
	// lis r8,0
	ctx.r8.s64 = 0;
	// addi r7,r11,14592
	ctx.r7.s64 = ctx.r11.s64 + 14592;
	// lvx128 v60,r0,r4
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r5,0
	ctx.r5.s64 = 0;
	// vor128 v59,v60,v60
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_load_si128((simde__m128i*)ctx.v60.u8));
	// ori r11,r9,51152
	ctx.r11.u64 = ctx.r9.u64 | 51152;
	// vor128 v58,v60,v60
	simde_mm_store_si128((simde__m128i*)ctx.v58.u8, simde_mm_load_si128((simde__m128i*)ctx.v60.u8));
	// lis r10,0
	ctx.r10.s64 = 0;
	// lvx128 v56,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v56.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// ori r8,r8,51200
	ctx.r8.u64 = ctx.r8.u64 | 51200;
	// vor128 v52,v60,v60
	simde_mm_store_si128((simde__m128i*)ctx.v52.u8, simde_mm_load_si128((simde__m128i*)ctx.v60.u8));
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// ori r5,r5,51248
	ctx.r5.u64 = ctx.r5.u64 | 51248;
	// vor128 v62,v63,v63
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_load_si128((simde__m128i*)ctx.v63.u8));
	// lis r31,0
	ctx.r31.s64 = 0;
	// stvx128 v63,r3,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// ori r10,r10,51296
	ctx.r10.u64 = ctx.r10.u64 | 51296;
	// vor128 v61,v63,v63
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_load_si128((simde__m128i*)ctx.v63.u8));
	// addi r9,r9,30656
	ctx.r9.s64 = ctx.r9.s64 + 30656;
	// stvx128 v60,r3,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v60.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// ori r6,r31,51344
	ctx.r6.u64 = ctx.r31.u64 | 51344;
	// vor128 v57,v63,v63
	simde_mm_store_si128((simde__m128i*)ctx.v57.u8, simde_mm_load_si128((simde__m128i*)ctx.v63.u8));
	// lis r11,0
	ctx.r11.s64 = 0;
	// stvx128 v59,r3,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v59.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r8,0
	ctx.r8.s64 = 0;
	// vor128 v55,v63,v63
	simde_mm_store_si128((simde__m128i*)ctx.v55.u8, simde_mm_load_si128((simde__m128i*)ctx.v63.u8));
	// stvx128 v56,r3,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v56.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r5,0
	ctx.r5.s64 = 0;
	// lvx128 v53,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v53.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// ori r11,r11,51392
	ctx.r11.u64 = ctx.r11.u64 | 51392;
	// lis r10,0
	ctx.r10.s64 = 0;
	// stvx128 v58,r3,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v58.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// ori r9,r8,51440
	ctx.r9.u64 = ctx.r8.u64 | 51440;
	// vor128 v54,v63,v63
	simde_mm_store_si128((simde__m128i*)ctx.v54.u8, simde_mm_load_si128((simde__m128i*)ctx.v63.u8));
	// ori r6,r5,51488
	ctx.r6.u64 = ctx.r5.u64 | 51488;
	// ori r4,r10,51536
	ctx.r4.u64 = ctx.r10.u64 | 51536;
	// lis r7,-32242
	ctx.r7.s64 = -2113011712;
	// stvx128 v53,r3,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v53.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r8,0
	ctx.r8.s64 = 0;
	// addi r10,r7,-1936
	ctx.r10.s64 = ctx.r7.s64 + -1936;
	// stvx128 v62,r3,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r5,0
	ctx.r5.s64 = 0;
	// stvx128 v61,r3,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r11,0
	ctx.r11.s64 = 0;
	// stvx128 v57,r3,r4
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r4.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v57.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// ori r8,r8,51584
	ctx.r8.u64 = ctx.r8.u64 | 51584;
	// ori r6,r5,51632
	ctx.r6.u64 = ctx.r5.u64 | 51632;
	// ori r4,r11,51680
	ctx.r4.u64 = ctx.r11.u64 | 51680;
	// lvx128 v51,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v51.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// lis r7,0
	ctx.r7.s64 = 0;
	// lis r5,0
	ctx.r5.s64 = 0;
	// stvx128 v55,r3,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v55.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r10,r9,30640
	ctx.r10.s64 = ctx.r9.s64 + 30640;
	// stvx128 v51,r3,r6
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r6.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v51.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r11,0
	ctx.r11.s64 = 0;
	// stvx128 v54,r3,r4
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r4.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v54.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// ori r9,r7,51728
	ctx.r9.u64 = ctx.r7.u64 | 51728;
	// ori r8,r5,51776
	ctx.r8.u64 = ctx.r5.u64 | 51776;
	// lis r7,-32255
	ctx.r7.s64 = -2113863680;
	// ori r6,r11,51824
	ctx.r6.u64 = ctx.r11.u64 | 51824;
	// lvx128 v50,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v50.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r5,-32256
	ctx.r5.s64 = -2113929216;
	// lis r4,-32256
	ctx.r4.s64 = -2113929216;
	// stvx128 v52,r3,r9
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r9.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v52.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r11,0
	ctx.r11.s64 = 0;
	// stvx128 v50,r3,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v50.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r10,0
	ctx.r10.s64 = 0;
	// lfs f0,30628(r7)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r7.u32 + 30628);
	ctx.f0.f64 = double(temp.f32);
	// stfsx f0,r3,r6
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r3.u32 + ctx.r6.u32, temp.u32);
	// ori r9,r11,51872
	ctx.r9.u64 = ctx.r11.u64 | 51872;
	// lfs f13,9844(r5)
	temp.u32 = PPC_LOAD_U32(ctx.r5.u32 + 9844);
	ctx.f13.f64 = double(temp.f32);
	// ori r8,r10,51920
	ctx.r8.u64 = ctx.r10.u64 | 51920;
	// lfs f0,9884(r4)
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// stfsx f13,r3,r9
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r3.u32 + ctx.r9.u32, temp.u32);
	// stfsx f0,r3,r8
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r3.u32 + ctx.r8.u32, temp.u32);
	// ld r31,-8(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF190"))) PPC_WEAK_FUNC(sub_822DF190);
PPC_FUNC_IMPL(__imp__sub_822DF190) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// std r31,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r31.u64);
	// stfd f31,-24(r1)
	ctx.fpscr.disableFlushMode();
	PPC_STORE_U64(ctx.r1.u32 + -24, ctx.f31.u64);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,0
	ctx.r11.s64 = 0;
	// fmr f31,f1
	ctx.f31.f64 = ctx.f1.f64;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// ori r10,r11,51968
	ctx.r10.u64 = ctx.r11.u64 | 51968;
	// lis r11,0
	ctx.r11.s64 = 0;
	// lbzx r9,r3,r10
	ctx.r9.u64 = PPC_LOAD_U8(ctx.r3.u32 + ctx.r10.u32);
	// lis r10,0
	ctx.r10.s64 = 0;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// ori r8,r10,51632
	ctx.r8.u64 = ctx.r10.u64 | 51632;
	// beq cr6,0x822df1dc
	if (ctx.cr6.eq) goto loc_822DF1DC;
	// ori r9,r11,51936
	ctx.r9.u64 = ctx.r11.u64 | 51936;
	// lvx128 v63,r3,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r3,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r3.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// b 0x822df1e8
	goto loc_822DF1E8;
loc_822DF1DC:
	// ori r9,r11,51952
	ctx.r9.u64 = ctx.r11.u64 | 51952;
	// lvx128 v62,r31,r9
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r31.u32 + ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v62,r31,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r31.u32 + ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
loc_822DF1E8:
	// addis r3,r31,1
	ctx.r3.s64 = ctx.r31.s64 + 65536;
	// addi r3,r3,-14704
	ctx.r3.s64 = ctx.r3.s64 + -14704;
	// bl 0x8225dfa0
	ctx.lr = 0x822DF1F4;
	sub_8225DFA0(ctx, base);
	// addis r3,r31,1
	ctx.r3.s64 = ctx.r31.s64 + 65536;
	// addi r3,r3,-14572
	ctx.r3.s64 = ctx.r3.s64 + -14572;
	// bl 0x8225dfa0
	ctx.lr = 0x822DF200;
	sub_8225DFA0(ctx, base);
	// addis r11,r31,1
	ctx.r11.s64 = ctx.r31.s64 + 65536;
	// addi r11,r11,-13616
	ctx.r11.s64 = ctx.r11.s64 + -13616;
	// lfs f0,0(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	ctx.f0.f64 = double(temp.f32);
	// fadds f13,f31,f0
	ctx.f13.f64 = double(float(ctx.f31.f64 + ctx.f0.f64));
	// stfs f13,0(r11)
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r11.u32 + 0, temp.u32);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// lfd f31,-24(r1)
	ctx.f31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -24);
	// ld r31,-16(r1)
	ctx.r31.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF22C"))) PPC_WEAK_FUNC(sub_822DF22C);
PPC_FUNC_IMPL(__imp__sub_822DF22C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF230"))) PPC_WEAK_FUNC(sub_822DF230);
PPC_FUNC_IMPL(__imp__sub_822DF230) {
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
	// lbz r11,72(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 72);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// lis r10,-32255
	ctx.r10.s64 = -2113863680;
	// stfs f1,68(r3)
	ctx.fpscr.disableFlushMode();
	temp.f32 = float(ctx.f1.f64);
	PPC_STORE_U32(ctx.r3.u32 + 68, temp.u32);
	// clrlwi r8,r11,30
	ctx.r8.u64 = ctx.r11.u32 & 0x3;
	// addi r9,r10,30672
	ctx.r9.s64 = ctx.r10.s64 + 30672;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// stw r9,0(r31)
	PPC_STORE_U32(ctx.r31.u32 + 0, ctx.r9.u32);
	// addi r3,r3,4
	ctx.r3.s64 = ctx.r3.s64 + 4;
	// stb r8,72(r31)
	PPC_STORE_U8(ctx.r31.u32 + 72, ctx.r8.u8);
	// li r5,32
	ctx.r5.s64 = 32;
	// bl 0x82bbd8a8
	ctx.lr = 0x822DF274;
	sub_82BBD8A8(ctx, base);
	// addi r3,r31,36
	ctx.r3.s64 = ctx.r31.s64 + 36;
	// li r5,32
	ctx.r5.s64 = 32;
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// bl 0x82bbd8a8
	ctx.lr = 0x822DF284;
	sub_82BBD8A8(ctx, base);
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

__attribute__((alias("__imp__sub_822DF2A0"))) PPC_WEAK_FUNC(sub_822DF2A0);
PPC_FUNC_IMPL(__imp__sub_822DF2A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// addi r3,r11,-1752
	ctx.r3.s64 = ctx.r11.s64 + -1752;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF2AC"))) PPC_WEAK_FUNC(sub_822DF2AC);
PPC_FUNC_IMPL(__imp__sub_822DF2AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF2B0"))) PPC_WEAK_FUNC(sub_822DF2B0);
PPC_FUNC_IMPL(__imp__sub_822DF2B0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r3,r11,30704
	ctx.r3.s64 = ctx.r11.s64 + 30704;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF2BC"))) PPC_WEAK_FUNC(sub_822DF2BC);
PPC_FUNC_IMPL(__imp__sub_822DF2BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF2C0"))) PPC_WEAK_FUNC(sub_822DF2C0);
PPC_FUNC_IMPL(__imp__sub_822DF2C0) {
	PPC_FUNC_PROLOGUE();
	// lis r3,29545
	ctx.r3.s64 = 1936261120;
	// ori r3,r3,12344
	ctx.r3.u64 = ctx.r3.u64 | 12344;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF2CC"))) PPC_WEAK_FUNC(sub_822DF2CC);
PPC_FUNC_IMPL(__imp__sub_822DF2CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF2D0"))) PPC_WEAK_FUNC(sub_822DF2D0);
PPC_FUNC_IMPL(__imp__sub_822DF2D0) {
	PPC_FUNC_PROLOGUE();
	// lis r3,30057
	ctx.r3.s64 = 1969815552;
	// ori r3,r3,12344
	ctx.r3.u64 = ctx.r3.u64 | 12344;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF2DC"))) PPC_WEAK_FUNC(sub_822DF2DC);
PPC_FUNC_IMPL(__imp__sub_822DF2DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF2E0"))) PPC_WEAK_FUNC(sub_822DF2E0);
PPC_FUNC_IMPL(__imp__sub_822DF2E0) {
	PPC_FUNC_PROLOGUE();
	// lis r3,29545
	ctx.r3.s64 = 1936261120;
	// ori r3,r3,12598
	ctx.r3.u64 = ctx.r3.u64 | 12598;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF2EC"))) PPC_WEAK_FUNC(sub_822DF2EC);
PPC_FUNC_IMPL(__imp__sub_822DF2EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF2F0"))) PPC_WEAK_FUNC(sub_822DF2F0);
PPC_FUNC_IMPL(__imp__sub_822DF2F0) {
	PPC_FUNC_PROLOGUE();
	// lis r3,30057
	ctx.r3.s64 = 1969815552;
	// ori r3,r3,12598
	ctx.r3.u64 = ctx.r3.u64 | 12598;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF2FC"))) PPC_WEAK_FUNC(sub_822DF2FC);
PPC_FUNC_IMPL(__imp__sub_822DF2FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF300"))) PPC_WEAK_FUNC(sub_822DF300);
PPC_FUNC_IMPL(__imp__sub_822DF300) {
	PPC_FUNC_PROLOGUE();
	// lis r3,29545
	ctx.r3.s64 = 1936261120;
	// ori r3,r3,13106
	ctx.r3.u64 = ctx.r3.u64 | 13106;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF30C"))) PPC_WEAK_FUNC(sub_822DF30C);
PPC_FUNC_IMPL(__imp__sub_822DF30C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF310"))) PPC_WEAK_FUNC(sub_822DF310);
PPC_FUNC_IMPL(__imp__sub_822DF310) {
	PPC_FUNC_PROLOGUE();
	// lis r3,30057
	ctx.r3.s64 = 1969815552;
	// ori r3,r3,13106
	ctx.r3.u64 = ctx.r3.u64 | 13106;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF31C"))) PPC_WEAK_FUNC(sub_822DF31C);
PPC_FUNC_IMPL(__imp__sub_822DF31C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF320"))) PPC_WEAK_FUNC(sub_822DF320);
PPC_FUNC_IMPL(__imp__sub_822DF320) {
	PPC_FUNC_PROLOGUE();
	// lis r3,29545
	ctx.r3.s64 = 1936261120;
	// ori r3,r3,13876
	ctx.r3.u64 = ctx.r3.u64 | 13876;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF32C"))) PPC_WEAK_FUNC(sub_822DF32C);
PPC_FUNC_IMPL(__imp__sub_822DF32C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF330"))) PPC_WEAK_FUNC(sub_822DF330);
PPC_FUNC_IMPL(__imp__sub_822DF330) {
	PPC_FUNC_PROLOGUE();
	// lis r3,30057
	ctx.r3.s64 = 1969815552;
	// ori r3,r3,13876
	ctx.r3.u64 = ctx.r3.u64 | 13876;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF33C"))) PPC_WEAK_FUNC(sub_822DF33C);
PPC_FUNC_IMPL(__imp__sub_822DF33C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF340"))) PPC_WEAK_FUNC(sub_822DF340);
PPC_FUNC_IMPL(__imp__sub_822DF340) {
	PPC_FUNC_PROLOGUE();
	// lis r3,25199
	ctx.r3.s64 = 1651441664;
	// ori r3,r3,28524
	ctx.r3.u64 = ctx.r3.u64 | 28524;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF34C"))) PPC_WEAK_FUNC(sub_822DF34C);
PPC_FUNC_IMPL(__imp__sub_822DF34C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF350"))) PPC_WEAK_FUNC(sub_822DF350);
PPC_FUNC_IMPL(__imp__sub_822DF350) {
	PPC_FUNC_PROLOGUE();
	// lis r3,26224
	ctx.r3.s64 = 1718616064;
	// ori r3,r3,13106
	ctx.r3.u64 = ctx.r3.u64 | 13106;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF35C"))) PPC_WEAK_FUNC(sub_822DF35C);
PPC_FUNC_IMPL(__imp__sub_822DF35C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF360"))) PPC_WEAK_FUNC(sub_822DF360);
PPC_FUNC_IMPL(__imp__sub_822DF360) {
	PPC_FUNC_PROLOGUE();
	// lis r3,26224
	ctx.r3.s64 = 1718616064;
	// ori r3,r3,13876
	ctx.r3.u64 = ctx.r3.u64 | 13876;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF36C"))) PPC_WEAK_FUNC(sub_822DF36C);
PPC_FUNC_IMPL(__imp__sub_822DF36C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF370"))) PPC_WEAK_FUNC(sub_822DF370);
PPC_FUNC_IMPL(__imp__sub_822DF370) {
	PPC_FUNC_PROLOGUE();
	// lis r3,30309
	ctx.r3.s64 = 1986330624;
	// ori r3,r3,25395
	ctx.r3.u64 = ctx.r3.u64 | 25395;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF37C"))) PPC_WEAK_FUNC(sub_822DF37C);
PPC_FUNC_IMPL(__imp__sub_822DF37C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF380"))) PPC_WEAK_FUNC(sub_822DF380);
PPC_FUNC_IMPL(__imp__sub_822DF380) {
	PPC_FUNC_PROLOGUE();
	// lis r3,30309
	ctx.r3.s64 = 1986330624;
	// ori r3,r3,25396
	ctx.r3.u64 = ctx.r3.u64 | 25396;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF38C"))) PPC_WEAK_FUNC(sub_822DF38C);
PPC_FUNC_IMPL(__imp__sub_822DF38C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF390"))) PPC_WEAK_FUNC(sub_822DF390);
PPC_FUNC_IMPL(__imp__sub_822DF390) {
	PPC_FUNC_PROLOGUE();
	// lis r3,28001
	ctx.r3.s64 = 1835073536;
	// ori r3,r3,29748
	ctx.r3.u64 = ctx.r3.u64 | 29748;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF39C"))) PPC_WEAK_FUNC(sub_822DF39C);
PPC_FUNC_IMPL(__imp__sub_822DF39C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF3A0"))) PPC_WEAK_FUNC(sub_822DF3A0);
PPC_FUNC_IMPL(__imp__sub_822DF3A0) {
	PPC_FUNC_PROLOGUE();
	// lis r3,29045
	ctx.r3.s64 = 1903493120;
	// ori r3,r3,24948
	ctx.r3.u64 = ctx.r3.u64 | 24948;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF3AC"))) PPC_WEAK_FUNC(sub_822DF3AC);
PPC_FUNC_IMPL(__imp__sub_822DF3AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF3B0"))) PPC_WEAK_FUNC(sub_822DF3B0);
PPC_FUNC_IMPL(__imp__sub_822DF3B0) {
	PPC_FUNC_PROLOGUE();
	// lis r3,29544
	ctx.r3.s64 = 1936195584;
	// ori r3,r3,28269
	ctx.r3.u64 = ctx.r3.u64 | 28269;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF3BC"))) PPC_WEAK_FUNC(sub_822DF3BC);
PPC_FUNC_IMPL(__imp__sub_822DF3BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF3C0"))) PPC_WEAK_FUNC(sub_822DF3C0);
PPC_FUNC_IMPL(__imp__sub_822DF3C0) {
	PPC_FUNC_PROLOGUE();
	// lis r3,29555
	ctx.r3.s64 = 1936916480;
	// ori r3,r3,29810
	ctx.r3.u64 = ctx.r3.u64 | 29810;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF3CC"))) PPC_WEAK_FUNC(sub_822DF3CC);
PPC_FUNC_IMPL(__imp__sub_822DF3CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF3D0"))) PPC_WEAK_FUNC(sub_822DF3D0);
PPC_FUNC_IMPL(__imp__sub_822DF3D0) {
	PPC_FUNC_PROLOGUE();
	// lis r3,25715
	ctx.r3.s64 = 1685258240;
	// ori r3,r3,29810
	ctx.r3.u64 = ctx.r3.u64 | 29810;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF3DC"))) PPC_WEAK_FUNC(sub_822DF3DC);
PPC_FUNC_IMPL(__imp__sub_822DF3DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF3E0"))) PPC_WEAK_FUNC(sub_822DF3E0);
PPC_FUNC_IMPL(__imp__sub_822DF3E0) {
	PPC_FUNC_PROLOGUE();
	// lis r3,30308
	ctx.r3.s64 = 1986265088;
	// ori r3,r3,26979
	ctx.r3.u64 = ctx.r3.u64 | 26979;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF3EC"))) PPC_WEAK_FUNC(sub_822DF3EC);
PPC_FUNC_IMPL(__imp__sub_822DF3EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF3F0"))) PPC_WEAK_FUNC(sub_822DF3F0);
PPC_FUNC_IMPL(__imp__sub_822DF3F0) {
	PPC_FUNC_PROLOGUE();
	// lis r3,30326
	ctx.r3.s64 = 1987444736;
	// ori r3,r3,29810
	ctx.r3.u64 = ctx.r3.u64 | 29810;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF3FC"))) PPC_WEAK_FUNC(sub_822DF3FC);
PPC_FUNC_IMPL(__imp__sub_822DF3FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF400"))) PPC_WEAK_FUNC(sub_822DF400);
PPC_FUNC_IMPL(__imp__sub_822DF400) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// clrlwi r10,r4,31
	ctx.r10.u64 = ctx.r4.u32 & 0x1;
	// addi r9,r11,31296
	ctx.r9.s64 = ctx.r11.s64 + 31296;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// stw r9,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r9.u32);
	// beq cr6,0x822df434
	if (ctx.cr6.eq) goto loc_822DF434;
	// bl 0x82bbc2e8
	ctx.lr = 0x822DF430;
	sub_82BBC2E8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_822DF434:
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

__attribute__((alias("__imp__sub_822DF448"))) PPC_WEAK_FUNC(sub_822DF448);
PPC_FUNC_IMPL(__imp__sub_822DF448) {
	PPC_FUNC_PROLOGUE();
	// lis r3,25196
	ctx.r3.s64 = 1651245056;
	// ori r3,r3,28514
	ctx.r3.u64 = ctx.r3.u64 | 28514;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF454"))) PPC_WEAK_FUNC(sub_822DF454);
PPC_FUNC_IMPL(__imp__sub_822DF454) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF458"))) PPC_WEAK_FUNC(sub_822DF458);
PPC_FUNC_IMPL(__imp__sub_822DF458) {
	PPC_FUNC_PROLOGUE();
	// lis r3,29813
	ctx.r3.s64 = 1953824768;
	// ori r3,r3,29795
	ctx.r3.u64 = ctx.r3.u64 | 29795;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF464"))) PPC_WEAK_FUNC(sub_822DF464);
PPC_FUNC_IMPL(__imp__sub_822DF464) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF468"))) PPC_WEAK_FUNC(sub_822DF468);
PPC_FUNC_IMPL(__imp__sub_822DF468) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r3,r11,31428
	ctx.r3.s64 = ctx.r11.s64 + 31428;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF474"))) PPC_WEAK_FUNC(sub_822DF474);
PPC_FUNC_IMPL(__imp__sub_822DF474) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF478"))) PPC_WEAK_FUNC(sub_822DF478);
PPC_FUNC_IMPL(__imp__sub_822DF478) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r3,r11,31448
	ctx.r3.s64 = ctx.r11.s64 + 31448;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF484"))) PPC_WEAK_FUNC(sub_822DF484);
PPC_FUNC_IMPL(__imp__sub_822DF484) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF488"))) PPC_WEAK_FUNC(sub_822DF488);
PPC_FUNC_IMPL(__imp__sub_822DF488) {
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
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x82decdd0
	ctx.lr = 0x822DF4AC;
	sub_82DECDD0(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x8227abd8
	ctx.lr = 0x822DF4B8;
	sub_8227ABD8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x8228ada0
	ctx.lr = 0x822DF4C4;
	sub_8228ADA0(ctx, base);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82272138
	ctx.lr = 0x822DF4CC;
	sub_82272138(ctx, base);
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

__attribute__((alias("__imp__sub_822DF4E8"))) PPC_WEAK_FUNC(sub_822DF4E8);
PPC_FUNC_IMPL(__imp__sub_822DF4E8) {
	PPC_FUNC_PROLOGUE();
	// lbz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 0);
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// cmpwi cr6,r11,48
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 48, ctx.xer);
	// beq cr6,0x822df534
	if (ctx.cr6.eq) goto loc_822DF534;
	// cmpwi cr6,r11,102
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 102, ctx.xer);
	// beq cr6,0x822df534
	if (ctx.cr6.eq) goto loc_822DF534;
	// cmpwi cr6,r11,70
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 70, ctx.xer);
	// beq cr6,0x822df534
	if (ctx.cr6.eq) goto loc_822DF534;
	// cmpwi cr6,r11,100
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 100, ctx.xer);
	// beq cr6,0x822df534
	if (ctx.cr6.eq) goto loc_822DF534;
	// cmpwi cr6,r11,68
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 68, ctx.xer);
	// beq cr6,0x822df534
	if (ctx.cr6.eq) goto loc_822DF534;
	// lbz r11,1(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 1);
	// extsb r11,r11
	ctx.r11.s64 = ctx.r11.s8;
	// cmpwi cr6,r11,102
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 102, ctx.xer);
	// beq cr6,0x822df534
	if (ctx.cr6.eq) goto loc_822DF534;
	// cmpwi cr6,r11,70
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 70, ctx.xer);
	// li r3,1
	ctx.r3.s64 = 1;
	// bnelr cr6
	if (!ctx.cr6.eq) return;
loc_822DF534:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF53C"))) PPC_WEAK_FUNC(sub_822DF53C);
PPC_FUNC_IMPL(__imp__sub_822DF53C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF540"))) PPC_WEAK_FUNC(sub_822DF540);
PPC_FUNC_IMPL(__imp__sub_822DF540) {
	PPC_FUNC_PROLOGUE();
	// mr r3,r5
	ctx.r3.u64 = ctx.r5.u64;
	// cmplwi cr6,r4,11
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 11, ctx.xer);
	// bgt cr6,0x822df618
	if (ctx.cr6.gt) {
		sub_822DF618(ctx, base);
		return;
	}
	// lis r12,-32210
	ctx.r12.s64 = -2110914560;
	// rlwinm r0,r4,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r12,r12,-2716
	ctx.r12.s64 = ctx.r12.s64 + -2716;
	// lwzx r0,r12,r0
	ctx.r0.u64 = PPC_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

__attribute__((alias("__imp__sub_822DF564"))) PPC_WEAK_FUNC(sub_822DF564);
PPC_FUNC_IMPL(__imp__sub_822DF564) {
	PPC_FUNC_PROLOGUE();
	// lwz r17,-2668(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2668);
	// lwz r17,-2656(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2656);
	// lwz r17,-2536(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2536);
	// lwz r17,-2644(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2644);
	// lwz r17,-2632(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2632);
	// lwz r17,-2620(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2620);
	// lwz r17,-2608(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2608);
	// lwz r17,-2596(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2596);
	// lwz r17,-2584(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2584);
	// lwz r17,-2572(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2572);
	// lwz r17,-2560(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2560);
	// lwz r17,-2548(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2548);
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// addi r4,r11,13140
	ctx.r4.s64 = ctx.r11.s64 + 13140;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF5A0"))) PPC_WEAK_FUNC(sub_822DF5A0);
PPC_FUNC_IMPL(__imp__sub_822DF5A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31572
	ctx.r4.s64 = ctx.r11.s64 + 31572;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF5AC"))) PPC_WEAK_FUNC(sub_822DF5AC);
PPC_FUNC_IMPL(__imp__sub_822DF5AC) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31564
	ctx.r4.s64 = ctx.r11.s64 + 31564;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF5B8"))) PPC_WEAK_FUNC(sub_822DF5B8);
PPC_FUNC_IMPL(__imp__sub_822DF5B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31556
	ctx.r4.s64 = ctx.r11.s64 + 31556;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF5C4"))) PPC_WEAK_FUNC(sub_822DF5C4);
PPC_FUNC_IMPL(__imp__sub_822DF5C4) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31548
	ctx.r4.s64 = ctx.r11.s64 + 31548;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF5D0"))) PPC_WEAK_FUNC(sub_822DF5D0);
PPC_FUNC_IMPL(__imp__sub_822DF5D0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31540
	ctx.r4.s64 = ctx.r11.s64 + 31540;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF5DC"))) PPC_WEAK_FUNC(sub_822DF5DC);
PPC_FUNC_IMPL(__imp__sub_822DF5DC) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31532
	ctx.r4.s64 = ctx.r11.s64 + 31532;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF5E8"))) PPC_WEAK_FUNC(sub_822DF5E8);
PPC_FUNC_IMPL(__imp__sub_822DF5E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31520
	ctx.r4.s64 = ctx.r11.s64 + 31520;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF5F4"))) PPC_WEAK_FUNC(sub_822DF5F4);
PPC_FUNC_IMPL(__imp__sub_822DF5F4) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31512
	ctx.r4.s64 = ctx.r11.s64 + 31512;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF600"))) PPC_WEAK_FUNC(sub_822DF600);
PPC_FUNC_IMPL(__imp__sub_822DF600) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31504
	ctx.r4.s64 = ctx.r11.s64 + 31504;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF60C"))) PPC_WEAK_FUNC(sub_822DF60C);
PPC_FUNC_IMPL(__imp__sub_822DF60C) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31496
	ctx.r4.s64 = ctx.r11.s64 + 31496;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF618"))) PPC_WEAK_FUNC(sub_822DF618);
PPC_FUNC_IMPL(__imp__sub_822DF618) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,26896
	ctx.r4.s64 = ctx.r11.s64 + 26896;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF624"))) PPC_WEAK_FUNC(sub_822DF624);
PPC_FUNC_IMPL(__imp__sub_822DF624) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF628"))) PPC_WEAK_FUNC(sub_822DF628);
PPC_FUNC_IMPL(__imp__sub_822DF628) {
	PPC_FUNC_PROLOGUE();
	// mr r3,r5
	ctx.r3.u64 = ctx.r5.u64;
	// cmplwi cr6,r4,26
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 26, ctx.xer);
	// bgt cr6,0x822df7f0
	if (ctx.cr6.gt) {
		sub_822DF7F0(ctx, base);
		return;
	}
	// lis r12,-32210
	ctx.r12.s64 = -2110914560;
	// rlwinm r0,r4,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r4.u32 | (ctx.r4.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r12,r12,-2484
	ctx.r12.s64 = ctx.r12.s64 + -2484;
	// lwzx r0,r12,r0
	ctx.r0.u64 = PPC_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32);
	return;
}

__attribute__((alias("__imp__sub_822DF64C"))) PPC_WEAK_FUNC(sub_822DF64C);
PPC_FUNC_IMPL(__imp__sub_822DF64C) {
	PPC_FUNC_PROLOGUE();
	// lwz r17,-2376(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2376);
	// lwz r17,-2364(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2364);
	// lwz r17,-2352(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2352);
	// lwz r17,-2340(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2340);
	// lwz r17,-2328(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2328);
	// lwz r17,-2316(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2316);
	// lwz r17,-2304(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2304);
	// lwz r17,-2292(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2292);
	// lwz r17,-2280(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2280);
	// lwz r17,-2268(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2268);
	// lwz r17,-2256(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2256);
	// lwz r17,-2244(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2244);
	// lwz r17,-2232(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2232);
	// lwz r17,-2220(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2220);
	// lwz r17,-2208(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2208);
	// lwz r17,-2196(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2196);
	// lwz r17,-2184(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2184);
	// lwz r17,-2172(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2172);
	// lwz r17,-2160(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2160);
	// lwz r17,-2148(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2148);
	// lwz r17,-2136(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2136);
	// lwz r17,-2124(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2124);
	// lwz r17,-2064(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2064);
	// lwz r17,-2112(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2112);
	// lwz r17,-2100(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2100);
	// lwz r17,-2088(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2088);
	// lwz r17,-2076(r13)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r13.u32 + -2076);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32324
	ctx.r4.s64 = ctx.r11.s64 + 32324;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF6C4"))) PPC_WEAK_FUNC(sub_822DF6C4);
PPC_FUNC_IMPL(__imp__sub_822DF6C4) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32316
	ctx.r4.s64 = ctx.r11.s64 + 32316;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF6D0"))) PPC_WEAK_FUNC(sub_822DF6D0);
PPC_FUNC_IMPL(__imp__sub_822DF6D0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31496
	ctx.r4.s64 = ctx.r11.s64 + 31496;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF6DC"))) PPC_WEAK_FUNC(sub_822DF6DC);
PPC_FUNC_IMPL(__imp__sub_822DF6DC) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32300
	ctx.r4.s64 = ctx.r11.s64 + 32300;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF6E8"))) PPC_WEAK_FUNC(sub_822DF6E8);
PPC_FUNC_IMPL(__imp__sub_822DF6E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32272
	ctx.r4.s64 = ctx.r11.s64 + 32272;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF6F4"))) PPC_WEAK_FUNC(sub_822DF6F4);
PPC_FUNC_IMPL(__imp__sub_822DF6F4) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32236
	ctx.r4.s64 = ctx.r11.s64 + 32236;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF700"))) PPC_WEAK_FUNC(sub_822DF700);
PPC_FUNC_IMPL(__imp__sub_822DF700) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32196
	ctx.r4.s64 = ctx.r11.s64 + 32196;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF70C"))) PPC_WEAK_FUNC(sub_822DF70C);
PPC_FUNC_IMPL(__imp__sub_822DF70C) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32156
	ctx.r4.s64 = ctx.r11.s64 + 32156;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF718"))) PPC_WEAK_FUNC(sub_822DF718);
PPC_FUNC_IMPL(__imp__sub_822DF718) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32124
	ctx.r4.s64 = ctx.r11.s64 + 32124;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF724"))) PPC_WEAK_FUNC(sub_822DF724);
PPC_FUNC_IMPL(__imp__sub_822DF724) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32088
	ctx.r4.s64 = ctx.r11.s64 + 32088;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF730"))) PPC_WEAK_FUNC(sub_822DF730);
PPC_FUNC_IMPL(__imp__sub_822DF730) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32060
	ctx.r4.s64 = ctx.r11.s64 + 32060;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF73C"))) PPC_WEAK_FUNC(sub_822DF73C);
PPC_FUNC_IMPL(__imp__sub_822DF73C) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32024
	ctx.r4.s64 = ctx.r11.s64 + 32024;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF748"))) PPC_WEAK_FUNC(sub_822DF748);
PPC_FUNC_IMPL(__imp__sub_822DF748) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31984
	ctx.r4.s64 = ctx.r11.s64 + 31984;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF754"))) PPC_WEAK_FUNC(sub_822DF754);
PPC_FUNC_IMPL(__imp__sub_822DF754) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31944
	ctx.r4.s64 = ctx.r11.s64 + 31944;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF760"))) PPC_WEAK_FUNC(sub_822DF760);
PPC_FUNC_IMPL(__imp__sub_822DF760) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31912
	ctx.r4.s64 = ctx.r11.s64 + 31912;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF76C"))) PPC_WEAK_FUNC(sub_822DF76C);
PPC_FUNC_IMPL(__imp__sub_822DF76C) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31876
	ctx.r4.s64 = ctx.r11.s64 + 31876;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF778"))) PPC_WEAK_FUNC(sub_822DF778);
PPC_FUNC_IMPL(__imp__sub_822DF778) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31852
	ctx.r4.s64 = ctx.r11.s64 + 31852;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF784"))) PPC_WEAK_FUNC(sub_822DF784);
PPC_FUNC_IMPL(__imp__sub_822DF784) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31820
	ctx.r4.s64 = ctx.r11.s64 + 31820;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF790"))) PPC_WEAK_FUNC(sub_822DF790);
PPC_FUNC_IMPL(__imp__sub_822DF790) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31780
	ctx.r4.s64 = ctx.r11.s64 + 31780;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF79C"))) PPC_WEAK_FUNC(sub_822DF79C);
PPC_FUNC_IMPL(__imp__sub_822DF79C) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31744
	ctx.r4.s64 = ctx.r11.s64 + 31744;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF7A8"))) PPC_WEAK_FUNC(sub_822DF7A8);
PPC_FUNC_IMPL(__imp__sub_822DF7A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31716
	ctx.r4.s64 = ctx.r11.s64 + 31716;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF7B4"))) PPC_WEAK_FUNC(sub_822DF7B4);
PPC_FUNC_IMPL(__imp__sub_822DF7B4) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31680
	ctx.r4.s64 = ctx.r11.s64 + 31680;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF7C0"))) PPC_WEAK_FUNC(sub_822DF7C0);
PPC_FUNC_IMPL(__imp__sub_822DF7C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31656
	ctx.r4.s64 = ctx.r11.s64 + 31656;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF7CC"))) PPC_WEAK_FUNC(sub_822DF7CC);
PPC_FUNC_IMPL(__imp__sub_822DF7CC) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31628
	ctx.r4.s64 = ctx.r11.s64 + 31628;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF7D8"))) PPC_WEAK_FUNC(sub_822DF7D8);
PPC_FUNC_IMPL(__imp__sub_822DF7D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31600
	ctx.r4.s64 = ctx.r11.s64 + 31600;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF7E4"))) PPC_WEAK_FUNC(sub_822DF7E4);
PPC_FUNC_IMPL(__imp__sub_822DF7E4) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,31580
	ctx.r4.s64 = ctx.r11.s64 + 31580;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF7F0"))) PPC_WEAK_FUNC(sub_822DF7F0);
PPC_FUNC_IMPL(__imp__sub_822DF7F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,26896
	ctx.r4.s64 = ctx.r11.s64 + 26896;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DF7FC"))) PPC_WEAK_FUNC(sub_822DF7FC);
PPC_FUNC_IMPL(__imp__sub_822DF7FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF800"))) PPC_WEAK_FUNC(sub_822DF800);
PPC_FUNC_IMPL(__imp__sub_822DF800) {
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
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r30,r5
	ctx.r30.u64 = ctx.r5.u64;
	// bl 0x82decdd0
	ctx.lr = 0x822DF824;
	sub_82DECDD0(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lbz r8,3(r30)
	ctx.r8.u64 = PPC_LOAD_U8(ctx.r30.u32 + 3);
	// addi r4,r11,32328
	ctx.r4.s64 = ctx.r11.s64 + 32328;
	// lbz r7,2(r30)
	ctx.r7.u64 = PPC_LOAD_U8(ctx.r30.u32 + 2);
	// lbz r6,1(r30)
	ctx.r6.u64 = PPC_LOAD_U8(ctx.r30.u32 + 1);
	// lbz r5,0(r30)
	ctx.r5.u64 = PPC_LOAD_U8(ctx.r30.u32 + 0);
	// bl 0x8228aae0
	ctx.lr = 0x822DF844;
	sub_8228AAE0(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// bl 0x8228ada0
	ctx.lr = 0x822DF850;
	sub_8228ADA0(ctx, base);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82272138
	ctx.lr = 0x822DF858;
	sub_82272138(ctx, base);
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

__attribute__((alias("__imp__sub_822DF874"))) PPC_WEAK_FUNC(sub_822DF874);
PPC_FUNC_IMPL(__imp__sub_822DF874) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF878"))) PPC_WEAK_FUNC(sub_822DF878);
PPC_FUNC_IMPL(__imp__sub_822DF878) {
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
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x82b8ae78
	ctx.lr = 0x822DF89C;
	sub_82B8AE78(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x822df8ac
	if (!ctx.cr6.eq) goto loc_822DF8AC;
loc_822DF8A4:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x822df8f0
	goto loc_822DF8F0;
loc_822DF8AC:
	// lwz r11,96(r1)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r1.u32 + 96);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822df8a4
	if (ctx.cr6.eq) goto loc_822DF8A4;
	// li r5,1000
	ctx.r5.s64 = 1000;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x82dd7150
	ctx.lr = 0x822DF8C8;
	sub_82DD7150(ctx, base);
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x822df800
	ctx.lr = 0x822DF8D8;
	sub_822DF800(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82262370
	ctx.lr = 0x822DF8E4;
	sub_82262370(ctx, base);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82272138
	ctx.lr = 0x822DF8EC;
	sub_82272138(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
loc_822DF8F0:
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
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

__attribute__((alias("__imp__sub_822DF908"))) PPC_WEAK_FUNC(sub_822DF908);
PPC_FUNC_IMPL(__imp__sub_822DF908) {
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
	// stwu r1,-224(r1)
	ea = -224 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x82b8ae88
	ctx.lr = 0x822DF92C;
	sub_82B8AE88(ctx, base);
	// cmpwi cr6,r3,0
	ctx.cr6.compare<int32_t>(ctx.r3.s32, 0, ctx.xer);
	// bne cr6,0x822df93c
	if (!ctx.cr6.eq) goto loc_822DF93C;
loc_822DF934:
	// li r3,0
	ctx.r3.s64 = 0;
	// b 0x822df980
	goto loc_822DF980;
loc_822DF93C:
	// lwz r11,96(r1)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r1.u32 + 96);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822df934
	if (ctx.cr6.eq) goto loc_822DF934;
	// li r5,1000
	ctx.r5.s64 = 1000;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// addi r3,r1,144
	ctx.r3.s64 = ctx.r1.s64 + 144;
	// bl 0x82dd7150
	ctx.lr = 0x822DF958;
	sub_82DD7150(ctx, base);
	// addi r5,r1,144
	ctx.r5.s64 = ctx.r1.s64 + 144;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x822df800
	ctx.lr = 0x822DF968;
	sub_822DF800(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82262370
	ctx.lr = 0x822DF974;
	sub_82262370(ctx, base);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82272138
	ctx.lr = 0x822DF97C;
	sub_82272138(ctx, base);
	// li r3,1
	ctx.r3.s64 = 1;
loc_822DF980:
	// addi r1,r1,224
	ctx.r1.s64 = ctx.r1.s64 + 224;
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

__attribute__((alias("__imp__sub_822DF998"))) PPC_WEAK_FUNC(sub_822DF998);
PPC_FUNC_IMPL(__imp__sub_822DF998) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lwz r11,-2200(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -2200);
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

__attribute__((alias("__imp__sub_822DF9AC"))) PPC_WEAK_FUNC(sub_822DF9AC);
PPC_FUNC_IMPL(__imp__sub_822DF9AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DF9B0"))) PPC_WEAK_FUNC(sub_822DF9B0);
PPC_FUNC_IMPL(__imp__sub_822DF9B0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lwz r11,-2200(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -2200);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822df9d0
	if (ctx.cr6.eq) goto loc_822DF9D0;
	// lwz r11,56(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 56);
	// addic r10,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r10.s64 = ctx.r11.s64 + -1;
	// subfe r3,r10,r11
	temp.u8 = (~ctx.r10.u32 + ctx.r11.u32 < ~ctx.r10.u32) | (~ctx.r10.u32 + ctx.r11.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r3.u64 = ~ctx.r10.u64 + ctx.r11.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// blr 
	return;
loc_822DF9D0:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DF9D8"))) PPC_WEAK_FUNC(sub_822DF9D8);
PPC_FUNC_IMPL(__imp__sub_822DF9D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lwz r11,-2200(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -2200);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfa0c
	if (ctx.cr6.eq) goto loc_822DFA0C;
	// lwz r11,56(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 56);
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// blt cr6,0x822dfa00
	if (ctx.cr6.lt) goto loc_822DFA00;
	// cmpwi cr6,r11,9
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 9, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// blt cr6,0x822dfa04
	if (ctx.cr6.lt) goto loc_822DFA04;
loc_822DFA00:
	// li r11,0
	ctx.r11.s64 = 0;
loc_822DFA04:
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// blr 
	return;
loc_822DFA0C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFA14"))) PPC_WEAK_FUNC(sub_822DFA14);
PPC_FUNC_IMPL(__imp__sub_822DFA14) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFA18"))) PPC_WEAK_FUNC(sub_822DFA18);
PPC_FUNC_IMPL(__imp__sub_822DFA18) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lwz r11,-2200(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -2200);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfa3c
	if (ctx.cr6.eq) goto loc_822DFA3C;
	// lwz r11,56(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 56);
	// addi r11,r11,-9
	ctx.r11.s64 = ctx.r11.s64 + -9;
	// cntlzw r10,r11
	ctx.r10.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r10,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// blr 
	return;
loc_822DFA3C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFA44"))) PPC_WEAK_FUNC(sub_822DFA44);
PPC_FUNC_IMPL(__imp__sub_822DFA44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFA48"))) PPC_WEAK_FUNC(sub_822DFA48);
PPC_FUNC_IMPL(__imp__sub_822DFA48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lwz r11,-2200(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -2200);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfa6c
	if (ctx.cr6.eq) goto loc_822DFA6C;
	// lwz r11,56(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 56);
	// addi r11,r11,-10
	ctx.r11.s64 = ctx.r11.s64 + -10;
	// cntlzw r10,r11
	ctx.r10.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r10,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// blr 
	return;
loc_822DFA6C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFA74"))) PPC_WEAK_FUNC(sub_822DFA74);
PPC_FUNC_IMPL(__imp__sub_822DFA74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFA78"))) PPC_WEAK_FUNC(sub_822DFA78);
PPC_FUNC_IMPL(__imp__sub_822DFA78) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// lwz r11,-2200(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + -2200);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfa9c
	if (ctx.cr6.eq) goto loc_822DFA9C;
	// lwz r11,56(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 56);
	// addi r11,r11,-11
	ctx.r11.s64 = ctx.r11.s64 + -11;
	// cntlzw r10,r11
	ctx.r10.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r10,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// blr 
	return;
loc_822DFA9C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFAA4"))) PPC_WEAK_FUNC(sub_822DFAA4);
PPC_FUNC_IMPL(__imp__sub_822DFAA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFAA8"))) PPC_WEAK_FUNC(sub_822DFAA8);
PPC_FUNC_IMPL(__imp__sub_822DFAA8) {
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
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x822d06c0
	ctx.lr = 0x822DFACC;
	sub_822D06C0(ctx, base);
	// li r7,0
	ctx.r7.s64 = 0;
	// li r6,0
	ctx.r6.s64 = 0;
	// lwz r4,4(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 4);
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x822dc3a8
	ctx.lr = 0x822DFAE4;
	sub_822DC3A8(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfafc
	if (ctx.cr6.eq) goto loc_822DFAFC;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x822db728
	ctx.lr = 0x822DFAF8;
	sub_822DB728(ctx, base);
	// b 0x822dfb00
	goto loc_822DFB00;
loc_822DFAFC:
	// li r3,0
	ctx.r3.s64 = 0;
loc_822DFB00:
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

__attribute__((alias("__imp__sub_822DFB18"))) PPC_WEAK_FUNC(sub_822DFB18);
PPC_FUNC_IMPL(__imp__sub_822DFB18) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34cc
	ctx.lr = 0x822DFB20;
	__savegprlr_29(ctx, base);
	// stwu r1,-144(r1)
	ea = -144 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r29,r4
	ctx.r29.u64 = ctx.r4.u64;
	// mr r31,r5
	ctx.r31.u64 = ctx.r5.u64;
	// bl 0x822d06c0
	ctx.lr = 0x822DFB38;
	sub_822D06C0(ctx, base);
	// li r7,0
	ctx.r7.s64 = 0;
	// lwz r4,4(r30)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r30.u32 + 4);
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r5,r29
	ctx.r5.u64 = ctx.r29.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x822dc3a8
	ctx.lr = 0x822DFB50;
	sub_822DC3A8(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfb70
	if (ctx.cr6.eq) goto loc_822DFB70;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x822dc428
	ctx.lr = 0x822DFB68;
	sub_822DC428(ctx, base);
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
loc_822DFB70:
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r1,r1,144
	ctx.r1.s64 = ctx.r1.s64 + 144;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DFB7C"))) PPC_WEAK_FUNC(sub_822DFB7C);
PPC_FUNC_IMPL(__imp__sub_822DFB7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFB80"))) PPC_WEAK_FUNC(sub_822DFB80);
PPC_FUNC_IMPL(__imp__sub_822DFB80) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addic r11,r4,-1
	ctx.xer.ca = ctx.r4.u32 > 0;
	ctx.r11.s64 = ctx.r4.s64 + -1;
	// stw r5,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r5.u32);
	// stw r4,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r4.u32);
	// subfe r3,r11,r4
	temp.u8 = (~ctx.r11.u32 + ctx.r4.u32 < ~ctx.r11.u32) | (~ctx.r11.u32 + ctx.r4.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r3.u64 = ~ctx.r11.u64 + ctx.r4.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFB94"))) PPC_WEAK_FUNC(sub_822DFB94);
PPC_FUNC_IMPL(__imp__sub_822DFB94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFB98"))) PPC_WEAK_FUNC(sub_822DFB98);
PPC_FUNC_IMPL(__imp__sub_822DFB98) {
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
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x822d06c0
	ctx.lr = 0x822DFBBC;
	sub_822D06C0(ctx, base);
	// li r7,0
	ctx.r7.s64 = 0;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// lwz r6,4(r31)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r31.u32 + 4);
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// lwz r4,0(r31)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r31.u32 + 0);
	// bl 0x822d0c18
	ctx.lr = 0x822DFBD4;
	sub_822D0C18(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfbec
	if (ctx.cr6.eq) goto loc_822DFBEC;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x822d06e8
	ctx.lr = 0x822DFBE8;
	sub_822D06E8(ctx, base);
	// b 0x822dfbf0
	goto loc_822DFBF0;
loc_822DFBEC:
	// li r3,0
	ctx.r3.s64 = 0;
loc_822DFBF0:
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

__attribute__((alias("__imp__sub_822DFC08"))) PPC_WEAK_FUNC(sub_822DFC08);
PPC_FUNC_IMPL(__imp__sub_822DFC08) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-32245
	ctx.r10.s64 = -2113208320;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r9,r10,30324
	ctx.r9.s64 = ctx.r10.s64 + 30324;
	// stw r11,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
	// stw r9,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r9.u32);
	// stw r11,8(r3)
	PPC_STORE_U32(ctx.r3.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFC24"))) PPC_WEAK_FUNC(sub_822DFC24);
PPC_FUNC_IMPL(__imp__sub_822DFC24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFC28"))) PPC_WEAK_FUNC(sub_822DFC28);
PPC_FUNC_IMPL(__imp__sub_822DFC28) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,8(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// li r3,0
	ctx.r3.s64 = 0;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// lbz r3,128(r11)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r11.u32 + 128);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFC40"))) PPC_WEAK_FUNC(sub_822DFC40);
PPC_FUNC_IMPL(__imp__sub_822DFC40) {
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
	// lwz r4,8(r4)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r4.u32 + 8);
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r4,0
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 0, ctx.xer);
	// beq cr6,0x822dfc7c
	if (ctx.cr6.eq) goto loc_822DFC7C;
	// bl 0x8273e010
	ctx.lr = 0x822DFC64;
	sub_8273E010(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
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
loc_822DFC7C:
	// lis r11,-31955
	ctx.r11.s64 = -2094202880;
	// lbz r11,-31484(r11)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r11.u32 + -31484);
	// stb r11,0(r31)
	PPC_STORE_U8(ctx.r31.u32 + 0, ctx.r11.u8);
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

__attribute__((alias("__imp__sub_822DFC9C"))) PPC_WEAK_FUNC(sub_822DFC9C);
PPC_FUNC_IMPL(__imp__sub_822DFC9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFCA0"))) PPC_WEAK_FUNC(sub_822DFCA0);
PPC_FUNC_IMPL(__imp__sub_822DFCA0) {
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
	// lwz r11,8(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfd08
	if (ctx.cr6.eq) goto loc_822DFD08;
	// lwz r3,120(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 120);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x822dfd08
	if (ctx.cr6.eq) goto loc_822DFD08;
	// lwz r31,20(r3)
	ctx.r31.u64 = PPC_LOAD_U32(ctx.r3.u32 + 20);
	// cmplwi cr6,r31,0
	ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x822dfd08
	if (ctx.cr6.eq) goto loc_822DFD08;
	// lbz r11,140(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 140);
	// rlwinm r10,r11,0,0,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFF80;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x822dfd08
	if (!ctx.cr6.eq) goto loc_822DFD08;
	// bl 0x82944b80
	ctx.lr = 0x822DFCF0;
	sub_82944B80(ctx, base);
	// lbz r11,1220(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 1220);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfd08
	if (ctx.cr6.eq) goto loc_822DFD08;
	// lwz r11,8(r30)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r30.u32 + 8);
	// lwz r10,160(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 160);
	// stw r10,164(r11)
	PPC_STORE_U32(ctx.r11.u32 + 164, ctx.r10.u32);
loc_822DFD08:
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

__attribute__((alias("__imp__sub_822DFD20"))) PPC_WEAK_FUNC(sub_822DFD20);
PPC_FUNC_IMPL(__imp__sub_822DFD20) {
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
	// lwz r11,8(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfd88
	if (ctx.cr6.eq) goto loc_822DFD88;
	// lwz r3,120(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 120);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x822dfd88
	if (ctx.cr6.eq) goto loc_822DFD88;
	// lwz r31,20(r3)
	ctx.r31.u64 = PPC_LOAD_U32(ctx.r3.u32 + 20);
	// cmplwi cr6,r31,0
	ctx.cr6.compare<uint32_t>(ctx.r31.u32, 0, ctx.xer);
	// beq cr6,0x822dfd88
	if (ctx.cr6.eq) goto loc_822DFD88;
	// lbz r11,140(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 140);
	// rlwinm r10,r11,0,0,24
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 0) & 0xFFFFFF80;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x822dfd88
	if (!ctx.cr6.eq) goto loc_822DFD88;
	// bl 0x82944d60
	ctx.lr = 0x822DFD70;
	sub_82944D60(ctx, base);
	// lbz r11,1220(r31)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r31.u32 + 1220);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfd88
	if (ctx.cr6.eq) goto loc_822DFD88;
	// lwz r11,8(r30)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r30.u32 + 8);
	// lwz r10,160(r31)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r31.u32 + 160);
	// stw r10,164(r11)
	PPC_STORE_U32(ctx.r11.u32 + 164, ctx.r10.u32);
loc_822DFD88:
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

__attribute__((alias("__imp__sub_822DFDA0"))) PPC_WEAK_FUNC(sub_822DFDA0);
PPC_FUNC_IMPL(__imp__sub_822DFDA0) {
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
	// lwz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beq cr6,0x822dfdfc
	if (ctx.cr6.eq) goto loc_822DFDFC;
	// lbz r11,146(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 146);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfde4
	if (ctx.cr6.eq) goto loc_822DFDE4;
	// lbz r11,129(r3)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r3.u32 + 129);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfde4
	if (ctx.cr6.eq) goto loc_822DFDE4;
	// bl 0x825d2218
	ctx.lr = 0x822DFDD4;
	sub_825D2218(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// bne cr6,0x822dfde8
	if (!ctx.cr6.eq) goto loc_822DFDE8;
loc_822DFDE4:
	// li r11,0
	ctx.r11.s64 = 0;
loc_822DFDE8:
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_822DFDFC:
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

__attribute__((alias("__imp__sub_822DFE10"))) PPC_WEAK_FUNC(sub_822DFE10);
PPC_FUNC_IMPL(__imp__sub_822DFE10) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// b 0x8272d270
	sub_8272D270(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DFE20"))) PPC_WEAK_FUNC(sub_822DFE20);
PPC_FUNC_IMPL(__imp__sub_822DFE20) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFE24"))) PPC_WEAK_FUNC(sub_822DFE24);
PPC_FUNC_IMPL(__imp__sub_822DFE24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFE28"))) PPC_WEAK_FUNC(sub_822DFE28);
PPC_FUNC_IMPL(__imp__sub_822DFE28) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,8(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// b 0x8274e430
	sub_8274E430(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DFE38"))) PPC_WEAK_FUNC(sub_822DFE38);
PPC_FUNC_IMPL(__imp__sub_822DFE38) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFE3C"))) PPC_WEAK_FUNC(sub_822DFE3C);
PPC_FUNC_IMPL(__imp__sub_822DFE3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFE40"))) PPC_WEAK_FUNC(sub_822DFE40);
PPC_FUNC_IMPL(__imp__sub_822DFE40) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,8(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dfe54
	if (ctx.cr6.eq) goto loc_822DFE54;
	// lbz r3,146(r11)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r11.u32 + 146);
	// blr 
	return;
loc_822DFE54:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFE5C"))) PPC_WEAK_FUNC(sub_822DFE5C);
PPC_FUNC_IMPL(__imp__sub_822DFE5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFE60"))) PPC_WEAK_FUNC(sub_822DFE60);
PPC_FUNC_IMPL(__imp__sub_822DFE60) {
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
	// bl 0x822b5720
	ctx.lr = 0x822DFE78;
	sub_822B5720(ctx, base);
	// lwz r3,3152(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 3152);
	// bl 0x82378f48
	ctx.lr = 0x822DFE80;
	sub_82378F48(ctx, base);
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

__attribute__((alias("__imp__sub_822DFE94"))) PPC_WEAK_FUNC(sub_822DFE94);
PPC_FUNC_IMPL(__imp__sub_822DFE94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFE98"))) PPC_WEAK_FUNC(sub_822DFE98);
PPC_FUNC_IMPL(__imp__sub_822DFE98) {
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
	// mr r30,r4
	ctx.r30.u64 = ctx.r4.u64;
	// bl 0x8225a3b8
	ctx.lr = 0x822DFEB8;
	sub_8225A3B8(ctx, base);
	// mr r4,r30
	ctx.r4.u64 = ctx.r30.u64;
	// lwz r3,3152(r31)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r31.u32 + 3152);
	// bl 0x82259760
	ctx.lr = 0x822DFEC4;
	sub_82259760(ctx, base);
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

__attribute__((alias("__imp__sub_822DFEDC"))) PPC_WEAK_FUNC(sub_822DFEDC);
PPC_FUNC_IMPL(__imp__sub_822DFEDC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFEE0"))) PPC_WEAK_FUNC(sub_822DFEE0);
PPC_FUNC_IMPL(__imp__sub_822DFEE0) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,3152(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 3152);
	// cmplwi cr6,r3,0
	ctx.cr6.compare<uint32_t>(ctx.r3.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// b 0x8233d280
	sub_8233D280(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822DFEF0"))) PPC_WEAK_FUNC(sub_822DFEF0);
PPC_FUNC_IMPL(__imp__sub_822DFEF0) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFEF4"))) PPC_WEAK_FUNC(sub_822DFEF4);
PPC_FUNC_IMPL(__imp__sub_822DFEF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFEF8"))) PPC_WEAK_FUNC(sub_822DFEF8);
PPC_FUNC_IMPL(__imp__sub_822DFEF8) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,3152(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 3152);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822dff0c
	if (ctx.cr6.eq) goto loc_822DFF0C;
	// lbz r3,34(r11)
	ctx.r3.u64 = PPC_LOAD_U8(ctx.r11.u32 + 34);
	// blr 
	return;
loc_822DFF0C:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFF14"))) PPC_WEAK_FUNC(sub_822DFF14);
PPC_FUNC_IMPL(__imp__sub_822DFF14) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822DFF18"))) PPC_WEAK_FUNC(sub_822DFF18);
PPC_FUNC_IMPL(__imp__sub_822DFF18) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,3152(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 3152);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beqlr cr6
	if (ctx.cr6.eq) return;
	// li r10,0
	ctx.r10.s64 = 0;
	// stb r10,34(r11)
	PPC_STORE_U8(ctx.r11.u32 + 34, ctx.r10.u8);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822DFF30"))) PPC_WEAK_FUNC(sub_822DFF30);
PPC_FUNC_IMPL(__imp__sub_822DFF30) {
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
	// stwu r1,-160(r1)
	ea = -160 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r30,r3
	ctx.r30.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,32356
	ctx.r4.s64 = ctx.r11.s64 + 32356;
	// bl 0x82259768
	ctx.lr = 0x822DFF58;
	sub_82259768(ctx, base);
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// li r7,2
	ctx.r7.s64 = 2;
	// addi r8,r9,-15088
	ctx.r8.s64 = ctx.r9.s64 + -15088;
	// li r31,0
	ctx.r31.s64 = 0;
	// stw r7,128(r1)
	PPC_STORE_U32(ctx.r1.u32 + 128, ctx.r7.u32);
	// lfs f0,9884(r10)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// stw r8,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r8.u32);
	// stfs f0,120(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stb r31,124(r1)
	PPC_STORE_U8(ctx.r1.u32 + 124, ctx.r31.u8);
	// lis r5,-32255
	ctx.r5.s64 = -2113863680;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r5,r5,32340
	ctx.r5.s64 = ctx.r5.s64 + 32340;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82283bd0
	ctx.lr = 0x822DFF98;
	sub_82283BD0(ctx, base);
	// li r4,-1
	ctx.r4.s64 = -1;
	// stb r31,3052(r30)
	PPC_STORE_U8(ctx.r30.u32 + 3052, ctx.r31.u8);
	// stb r31,3060(r30)
	PPC_STORE_U8(ctx.r30.u32 + 3060, ctx.r31.u8);
	// stw r4,3056(r30)
	PPC_STORE_U32(ctx.r30.u32 + 3056, ctx.r4.u32);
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

__attribute__((alias("__imp__sub_822DFFC0"))) PPC_WEAK_FUNC(sub_822DFFC0);
PPC_FUNC_IMPL(__imp__sub_822DFFC0) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82259de0
	ctx.lr = 0x822DFFE0;
	sub_82259DE0(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r5,r11,32400
	ctx.r5.s64 = ctx.r11.s64 + 32400;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82283bd0
	ctx.lr = 0x822DFFF8;
	sub_82283BD0(ctx, base);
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

__attribute__((alias("__imp__sub_822E000C"))) PPC_WEAK_FUNC(sub_822E000C);
PPC_FUNC_IMPL(__imp__sub_822E000C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822E0010"))) PPC_WEAK_FUNC(sub_822E0010);
PPC_FUNC_IMPL(__imp__sub_822E0010) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82259de0
	ctx.lr = 0x822E0030;
	sub_82259DE0(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r5,r11,32412
	ctx.r5.s64 = ctx.r11.s64 + 32412;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82283bd0
	ctx.lr = 0x822E0048;
	sub_82283BD0(ctx, base);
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

__attribute__((alias("__imp__sub_822E005C"))) PPC_WEAK_FUNC(sub_822E005C);
PPC_FUNC_IMPL(__imp__sub_822E005C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822E0060"))) PPC_WEAK_FUNC(sub_822E0060);
PPC_FUNC_IMPL(__imp__sub_822E0060) {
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
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// bl 0x82259de0
	ctx.lr = 0x822E0080;
	sub_82259DE0(ctx, base);
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r5,r11,32368
	ctx.r5.s64 = ctx.r11.s64 + 32368;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82283bd0
	ctx.lr = 0x822E0098;
	sub_82283BD0(ctx, base);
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

__attribute__((alias("__imp__sub_822E00AC"))) PPC_WEAK_FUNC(sub_822E00AC);
PPC_FUNC_IMPL(__imp__sub_822E00AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822E00B0"))) PPC_WEAK_FUNC(sub_822E00B0);
PPC_FUNC_IMPL(__imp__sub_822E00B0) {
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
	// stwu r1,-240(r1)
	ea = -240 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// clrlwi r11,r4,24
	ctx.r11.u64 = ctx.r4.u32 & 0xFF;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// beq cr6,0x822e014c
	if (ctx.cr6.eq) goto loc_822E014C;
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r3,r1,96
	ctx.r3.s64 = ctx.r1.s64 + 96;
	// addi r4,r11,12936
	ctx.r4.s64 = ctx.r11.s64 + 12936;
	// bl 0x82259768
	ctx.lr = 0x822E00E4;
	sub_82259768(ctx, base);
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r7,r9,-15088
	ctx.r7.s64 = ctx.r9.s64 + -15088;
	// li r6,2
	ctx.r6.s64 = 2;
	// stb r8,140(r1)
	PPC_STORE_U8(ctx.r1.u32 + 140, ctx.r8.u8);
	// lfs f0,9884(r10)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// stw r7,96(r1)
	PPC_STORE_U32(ctx.r1.u32 + 96, ctx.r7.u32);
	// stw r6,144(r1)
	PPC_STORE_U32(ctx.r1.u32 + 144, ctx.r6.u32);
	// stfs f0,136(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 136, temp.u32);
	// lis r5,-32255
	ctx.r5.s64 = -2113863680;
	// li r6,0
	ctx.r6.s64 = 0;
	// addi r30,r5,32512
	ctx.r30.s64 = ctx.r5.s64 + 32512;
	// addi r4,r1,96
	ctx.r4.s64 = ctx.r1.s64 + 96;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82283bd0
	ctx.lr = 0x822E0128;
	sub_82283BD0(ctx, base);
	// lis r3,-32256
	ctx.r3.s64 = -2113929216;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r11,r3,20952
	ctx.r11.s64 = ctx.r3.s64 + 20952;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// stw r11,96(r1)
	PPC_STORE_U32(ctx.r1.u32 + 96, ctx.r11.u32);
	// bl 0x82259de0
	ctx.lr = 0x822E0140;
	sub_82259DE0(ctx, base);
	// mr r4,r3
	ctx.r4.u64 = ctx.r3.u64;
	// mr r5,r30
	ctx.r5.u64 = ctx.r30.u64;
	// b 0x822e0190
	goto loc_822E0190;
loc_822E014C:
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r3,r1,160
	ctx.r3.s64 = ctx.r1.s64 + 160;
	// addi r4,r11,-4080
	ctx.r4.s64 = ctx.r11.s64 + -4080;
	// bl 0x82259768
	ctx.lr = 0x822E015C;
	sub_82259768(ctx, base);
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r7,r9,-15088
	ctx.r7.s64 = ctx.r9.s64 + -15088;
	// li r6,2
	ctx.r6.s64 = 2;
	// stb r8,204(r1)
	PPC_STORE_U8(ctx.r1.u32 + 204, ctx.r8.u8);
	// lis r5,-32255
	ctx.r5.s64 = -2113863680;
	// lfs f0,9884(r10)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// stfs f0,200(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 200, temp.u32);
	// stw r7,160(r1)
	PPC_STORE_U32(ctx.r1.u32 + 160, ctx.r7.u32);
	// stw r6,208(r1)
	PPC_STORE_U32(ctx.r1.u32 + 208, ctx.r6.u32);
	// addi r5,r5,32512
	ctx.r5.s64 = ctx.r5.s64 + 32512;
	// addi r4,r1,160
	ctx.r4.s64 = ctx.r1.s64 + 160;
loc_822E0190:
	// li r6,0
	ctx.r6.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82283bd0
	ctx.lr = 0x822E019C;
	sub_82283BD0(ctx, base);
	// addi r1,r1,240
	ctx.r1.s64 = ctx.r1.s64 + 240;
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

__attribute__((alias("__imp__sub_822E01B4"))) PPC_WEAK_FUNC(sub_822E01B4);
PPC_FUNC_IMPL(__imp__sub_822E01B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822E01B8"))) PPC_WEAK_FUNC(sub_822E01B8);
PPC_FUNC_IMPL(__imp__sub_822E01B8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lwz r10,3140(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 3140);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r3,16
	ctx.r3.s64 = 16;
	// cmpwi cr6,r10,0
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
	// lwz r10,3144(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 3144);
	// cmpwi cr6,r10,0
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
	// bnelr cr6
	if (!ctx.cr6.eq) return;
	// clrlwi r10,r4,24
	ctx.r10.u64 = ctx.r4.u32 & 0xFF;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// cntlzw r8,r10
	ctx.r8.u64 = ctx.r10.u32 == 0 ? 32 : __builtin_clz(ctx.r10.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// rlwinm r10,r8,27,31,31
	ctx.r10.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 27) & 0x1;
	// addi r7,r10,1
	ctx.r7.s64 = ctx.r10.s64 + 1;
	// lfs f0,9884(r9)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r9.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// stfs f0,3148(r11)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r11.u32 + 3148, temp.u32);
	// stw r7,3140(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3140, ctx.r7.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E0200"))) PPC_WEAK_FUNC(sub_822E0200);
PPC_FUNC_IMPL(__imp__sub_822E0200) {
	PPC_FUNC_PROLOGUE();
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r10,0
	ctx.r10.s64 = 0;
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r10,3140(r11)
	PPC_STORE_U32(ctx.r11.u32 + 3140, ctx.r10.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E0214"))) PPC_WEAK_FUNC(sub_822E0214);
PPC_FUNC_IMPL(__imp__sub_822E0214) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822E0218"))) PPC_WEAK_FUNC(sub_822E0218);
PPC_FUNC_IMPL(__imp__sub_822E0218) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r3,r11,13120
	ctx.r3.s64 = ctx.r11.s64 + 13120;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E0224"))) PPC_WEAK_FUNC(sub_822E0224);
PPC_FUNC_IMPL(__imp__sub_822E0224) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822E0228"))) PPC_WEAK_FUNC(sub_822E0228);
PPC_FUNC_IMPL(__imp__sub_822E0228) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// addi r3,r1,80
	ctx.r3.s64 = ctx.r1.s64 + 80;
	// addi r4,r11,32544
	ctx.r4.s64 = ctx.r11.s64 + 32544;
	// bl 0x82259768
	ctx.lr = 0x822E024C;
	sub_82259768(ctx, base);
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r7,r9,-15088
	ctx.r7.s64 = ctx.r9.s64 + -15088;
	// li r6,2
	ctx.r6.s64 = 2;
	// stb r8,124(r1)
	PPC_STORE_U8(ctx.r1.u32 + 124, ctx.r8.u8);
	// lfs f0,9840(r10)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 9840);
	ctx.f0.f64 = double(temp.f32);
	// stw r7,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r7.u32);
	// stfs f0,120(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + 120, temp.u32);
	// stw r6,128(r1)
	PPC_STORE_U32(ctx.r1.u32 + 128, ctx.r6.u32);
	// lis r5,-31963
	ctx.r5.s64 = -2094727168;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// lwz r5,-26256(r5)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r5.u32 + -26256);
	// bl 0x8227ecc0
	ctx.lr = 0x822E0288;
	sub_8227ECC0(ctx, base);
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

__attribute__((alias("__imp__sub_822E029C"))) PPC_WEAK_FUNC(sub_822E029C);
PPC_FUNC_IMPL(__imp__sub_822E029C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822E02A0"))) PPC_WEAK_FUNC(sub_822E02A0);
PPC_FUNC_IMPL(__imp__sub_822E02A0) {
	PPC_FUNC_PROLOGUE();
	// addi r10,r4,-1
	ctx.r10.s64 = ctx.r4.s64 + -1;
	// li r11,0
	ctx.r11.s64 = 0;
	// cmplwi cr6,r10,6
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 6, ctx.xer);
	// bgt cr6,0x822e0340
	if (ctx.cr6.gt) goto loc_822E0340;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// cmpwi cr6,r10,0
	ctx.cr6.compare<int32_t>(ctx.r10.s32, 0, ctx.xer);
	// bdzf 4*cr6+eq,0x822e02e4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E02E4;
	// bdzf 4*cr6+eq,0x822e02f8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E02F8;
	// bdzf 4*cr6+eq,0x822e030c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E030C;
	// bdzf 4*cr6+eq,0x822e0320
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E0320;
	// bdzf 4*cr6+eq,0x822e0334
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E0334;
	// bne cr6,0x822e02f8
	if (!ctx.cr6.eq) goto loc_822E02F8;
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,44(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,11752(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 11752);
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
loc_822E02E4:
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,44(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,11760(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 11760);
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
loc_822E02F8:
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,44(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,11764(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 11764);
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
loc_822E030C:
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,44(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,11756(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 11756);
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
loc_822E0320:
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,44(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,11768(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 11768);
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
loc_822E0334:
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r10,44(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 44);
	// lwz r11,11772(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 11772);
loc_822E0340:
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E0348"))) PPC_WEAK_FUNC(sub_822E0348);
PPC_FUNC_IMPL(__imp__sub_822E0348) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lwz r10,0(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// li r11,0
	ctx.r11.s64 = 0;
	// lwz r3,12(r10)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// lwz r10,232(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 232);
	// addi r10,r10,-1
	ctx.r10.s64 = ctx.r10.s64 + -1;
	// cmplwi cr6,r10,10
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 10, ctx.xer);
	// bgt cr6,0x822e042c
	if (ctx.cr6.gt) goto loc_822E042C;
	// lis r12,-32210
	ctx.r12.s64 = -2110914560;
	// rlwinm r0,r10,2,0,29
	ctx.r0.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 2) & 0xFFFFFFFC;
	// addi r12,r12,904
	ctx.r12.s64 = ctx.r12.s64 + 904;
	// lwzx r0,r12,r0
	ctx.r0.u64 = PPC_LOAD_U32(ctx.r12.u32 + ctx.r0.u32);
	// mtctr r0
	ctx.ctr.u64 = ctx.r0.u64;
	// bctr 
	switch (ctx.ctr.u32) { // rodada9: lwzx table=0x822e0388 guard=10
	case 0x822E03B4: goto loc_822E03B4;
	case 0x822E03CC: goto loc_822E03CC;
	case 0x822E03E4: goto loc_822E03E4;
	case 0x822E03FC: goto loc_822E03FC;
	case 0x822E0428: goto loc_822E0428;
	case 0x822E042C: goto loc_822E042C;
	default: PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32); break;
	}
	return;
	// lwz r17,1064(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 1064);
	// lwz r17,1020(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 1020);
	// lwz r17,1068(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 1068);
	// lwz r17,1068(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 1068);
	// lwz r17,948(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 948);
	// lwz r17,972(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 972);
	// lwz r17,1068(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 1068);
	// lwz r17,1068(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 1068);
	// lwz r17,1068(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 1068);
	// lwz r17,1068(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 1068);
	// lwz r17,996(r14)
	ctx.r17.u64 = PPC_LOAD_U32(ctx.r14.u32 + 996);
loc_822E03B4: // rodada9 case
	// li r11,1
	ctx.r11.s64 = 1;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_822E03CC: // rodada9 case
	// li r11,2
	ctx.r11.s64 = 2;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_822E03E4: // rodada9 case
	// li r11,6
	ctx.r11.s64 = 6;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_822E03FC: // rodada9 case
	// bl 0x825b77e8
	ctx.lr = 0x822E0400;
	sub_825B77E8(ctx, base);
	// clrlwi r11,r3,24
	ctx.r11.u64 = ctx.r3.u32 & 0xFF;
	// subfic r10,r11,0
	ctx.xer.ca = ctx.r11.u32 <= 0;
	ctx.r10.s64 = 0 - ctx.r11.s64;
	// subfe r9,r10,r10
	temp.u8 = (~ctx.r10.u32 + ctx.r10.u32 < ~ctx.r10.u32) | (~ctx.r10.u32 + ctx.r10.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r9.u64 = ~ctx.r10.u64 + ctx.r10.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// rlwinm r11,r9,0,30,30
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0x2;
	// addi r11,r11,4
	ctx.r11.s64 = ctx.r11.s64 + 4;
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
loc_822E0428: // rodada9 case
	// li r11,5
	ctx.r11.s64 = 5;
loc_822E042C:
	// mr r3,r11
	ctx.r3.u64 = ctx.r11.u64;
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E0440"))) PPC_WEAK_FUNC(sub_822E0440);
PPC_FUNC_IMPL(__imp__sub_822E0440) {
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
	// lwz r3,40(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 40);
	// bl 0x82647160
	ctx.lr = 0x822E0458;
	sub_82647160(ctx, base);
	// mr r11,r3
	ctx.r11.u64 = ctx.r3.u64;
	// li r3,0
	ctx.r3.s64 = 0;
	// cmpwi cr6,r11,-1
	ctx.cr6.compare<int32_t>(ctx.r11.s32, -1, ctx.xer);
	// beq cr6,0x822e0470
	if (ctx.cr6.eq) goto loc_822E0470;
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// ble cr6,0x822e0474
	if (!ctx.cr6.gt) goto loc_822E0474;
loc_822E0470:
	// li r3,1
	ctx.r3.s64 = 1;
loc_822E0474:
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E0484"))) PPC_WEAK_FUNC(sub_822E0484);
PPC_FUNC_IMPL(__imp__sub_822E0484) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822E0488"))) PPC_WEAK_FUNC(sub_822E0488);
PPC_FUNC_IMPL(__imp__sub_822E0488) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// lwz r3,40(r11)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r11.u32 + 40);
	// b 0x826471a8
	sub_826471A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E0494"))) PPC_WEAK_FUNC(sub_822E0494);
PPC_FUNC_IMPL(__imp__sub_822E0494) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822E0498"))) PPC_WEAK_FUNC(sub_822E0498);
PPC_FUNC_IMPL(__imp__sub_822E0498) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,588(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 588);
	// cmpwi cr6,r11,0
	ctx.cr6.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// blelr cr6
	if (!ctx.cr6.gt) return;
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,588(r3)
	PPC_STORE_U32(ctx.r3.u32 + 588, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E04B0"))) PPC_WEAK_FUNC(sub_822E04B0);
PPC_FUNC_IMPL(__imp__sub_822E04B0) {
	PPC_FUNC_PROLOGUE();
	// cmplwi cr6,r4,5
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 5, ctx.xer);
	// bgtlr cr6
	if (ctx.cr6.gt) return;
	// mtctr r4
	ctx.ctr.u64 = ctx.r4.u64;
	// cmpwi cr6,r4,0
	ctx.cr6.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
	// bdzf 4*cr6+eq,0x822e04e4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E04E4;
	// bdzf 4*cr6+eq,0x822e04f4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E04F4;
	// bdzf 4*cr6+eq,0x822e0504
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E0504;
	// bdzf 4*cr6+eq,0x822e0544
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E0544;
	// bne cr6,0x822e0514
	if (!ctx.cr6.eq) goto loc_822E0514;
	// lwz r11,4(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
	// blr 
	return;
loc_822E04E4:
	// lwz r11,8(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,8(r3)
	PPC_STORE_U32(ctx.r3.u32 + 8, ctx.r11.u32);
	// blr 
	return;
loc_822E04F4:
	// lwz r11,12(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 12);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,12(r3)
	PPC_STORE_U32(ctx.r3.u32 + 12, ctx.r11.u32);
	// blr 
	return;
loc_822E0504:
	// lwz r11,16(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// stw r11,16(r3)
	PPC_STORE_U32(ctx.r3.u32 + 16, ctx.r11.u32);
	// blr 
	return;
loc_822E0514:
	// lwz r11,4(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4);
	// lwz r9,8(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// addi r8,r11,1
	ctx.r8.s64 = ctx.r11.s64 + 1;
	// lwz r10,12(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 12);
	// lwz r11,16(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// addi r7,r9,1
	ctx.r7.s64 = ctx.r9.s64 + 1;
	// addi r6,r10,1
	ctx.r6.s64 = ctx.r10.s64 + 1;
	// stw r8,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r8.u32);
	// addi r5,r11,1
	ctx.r5.s64 = ctx.r11.s64 + 1;
	// stw r7,8(r3)
	PPC_STORE_U32(ctx.r3.u32 + 8, ctx.r7.u32);
	// stw r6,12(r3)
	PPC_STORE_U32(ctx.r3.u32 + 12, ctx.r6.u32);
	// stw r5,16(r3)
	PPC_STORE_U32(ctx.r3.u32 + 16, ctx.r5.u32);
loc_822E0544:
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E0548"))) PPC_WEAK_FUNC(sub_822E0548);
PPC_FUNC_IMPL(__imp__sub_822E0548) {
	PPC_FUNC_PROLOGUE();
	// cmplwi cr6,r4,5
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 5, ctx.xer);
	// bgtlr cr6
	if (ctx.cr6.gt) return;
	// mtctr r4
	ctx.ctr.u64 = ctx.r4.u64;
	// cmpwi cr6,r4,0
	ctx.cr6.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
	// bdzf 4*cr6+eq,0x822e057c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E057C;
	// bdzf 4*cr6+eq,0x822e058c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E058C;
	// bdzf 4*cr6+eq,0x822e059c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E059C;
	// bdzf 4*cr6+eq,0x822e05dc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E05DC;
	// bne cr6,0x822e05ac
	if (!ctx.cr6.eq) goto loc_822E05AC;
	// lwz r11,4(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
	// blr 
	return;
loc_822E057C:
	// lwz r11,8(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,8(r3)
	PPC_STORE_U32(ctx.r3.u32 + 8, ctx.r11.u32);
	// blr 
	return;
loc_822E058C:
	// lwz r11,12(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 12);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,12(r3)
	PPC_STORE_U32(ctx.r3.u32 + 12, ctx.r11.u32);
	// blr 
	return;
loc_822E059C:
	// lwz r11,16(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// addi r11,r11,-1
	ctx.r11.s64 = ctx.r11.s64 + -1;
	// stw r11,16(r3)
	PPC_STORE_U32(ctx.r3.u32 + 16, ctx.r11.u32);
	// blr 
	return;
loc_822E05AC:
	// lwz r11,4(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4);
	// lwz r9,8(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// addi r8,r11,-1
	ctx.r8.s64 = ctx.r11.s64 + -1;
	// lwz r10,12(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 12);
	// lwz r11,16(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// addi r7,r9,-1
	ctx.r7.s64 = ctx.r9.s64 + -1;
	// addi r6,r10,-1
	ctx.r6.s64 = ctx.r10.s64 + -1;
	// stw r8,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r8.u32);
	// addi r5,r11,-1
	ctx.r5.s64 = ctx.r11.s64 + -1;
	// stw r7,8(r3)
	PPC_STORE_U32(ctx.r3.u32 + 8, ctx.r7.u32);
	// stw r6,12(r3)
	PPC_STORE_U32(ctx.r3.u32 + 12, ctx.r6.u32);
	// stw r5,16(r3)
	PPC_STORE_U32(ctx.r3.u32 + 16, ctx.r5.u32);
loc_822E05DC:
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E05E0"))) PPC_WEAK_FUNC(sub_822E05E0);
PPC_FUNC_IMPL(__imp__sub_822E05E0) {
	PPC_FUNC_PROLOGUE();
	// cmplwi cr6,r4,5
	ctx.cr6.compare<uint32_t>(ctx.r4.u32, 5, ctx.xer);
	// bgt cr6,0x822e0668
	if (ctx.cr6.gt) goto loc_822E0668;
	// mtctr r4
	ctx.ctr.u64 = ctx.r4.u64;
	// cmpwi cr6,r4,0
	ctx.cr6.compare<int32_t>(ctx.r4.s32, 0, ctx.xer);
	// bdzf 4*cr6+eq,0x822e0614
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E0614;
	// bdzf 4*cr6+eq,0x822e0624
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E0624;
	// bdzf 4*cr6+eq,0x822e0624
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E0624;
	// bdzf 4*cr6+eq,0x822e0624
	--ctx.ctr.u64;
	if (ctx.ctr.u32 == 0 && !ctx.cr6.eq) goto loc_822E0624;
	// bne cr6,0x822e0634
	if (!ctx.cr6.eq) goto loc_822E0634;
	// lwz r11,4(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4);
	// cntlzw r10,r11
	ctx.r10.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r10,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// blr 
	return;
loc_822E0614:
	// lwz r11,8(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// cntlzw r10,r11
	ctx.r10.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r10,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// blr 
	return;
loc_822E0624:
	// lwz r11,12(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 12);
	// cntlzw r10,r11
	ctx.r10.u64 = ctx.r11.u32 == 0 ? 32 : __builtin_clz(ctx.r11.u32);
	// rlwinm r3,r10,27,31,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 27) & 0x1;
	// blr 
	return;
loc_822E0634:
	// lwz r11,4(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 4);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x822e065c
	if (!ctx.cr6.eq) goto loc_822E065C;
	// lwz r11,8(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 8);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x822e065c
	if (!ctx.cr6.eq) goto loc_822E065C;
	// lwz r11,12(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 12);
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// li r11,1
	ctx.r11.s64 = 1;
	// beq cr6,0x822e0660
	if (ctx.cr6.eq) goto loc_822E0660;
loc_822E065C:
	// li r11,0
	ctx.r11.s64 = 0;
loc_822E0660:
	// clrlwi r3,r11,24
	ctx.r3.u64 = ctx.r11.u32 & 0xFF;
	// blr 
	return;
loc_822E0668:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E0670"))) PPC_WEAK_FUNC(sub_822E0670);
PPC_FUNC_IMPL(__imp__sub_822E0670) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824d4018
	sub_824D4018(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E0678"))) PPC_WEAK_FUNC(sub_822E0678);
PPC_FUNC_IMPL(__imp__sub_822E0678) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824d4070
	sub_824D4070(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E0680"))) PPC_WEAK_FUNC(sub_822E0680);
PPC_FUNC_IMPL(__imp__sub_822E0680) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824d40f0
	sub_824D40F0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E0688"))) PPC_WEAK_FUNC(sub_822E0688);
PPC_FUNC_IMPL(__imp__sub_822E0688) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824d4148
	sub_824D4148(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E0690"))) PPC_WEAK_FUNC(sub_822E0690);
PPC_FUNC_IMPL(__imp__sub_822E0690) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824d4290
	sub_824D4290(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E0698"))) PPC_WEAK_FUNC(sub_822E0698);
PPC_FUNC_IMPL(__imp__sub_822E0698) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824d41c0
	sub_824D41C0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E06A0"))) PPC_WEAK_FUNC(sub_822E06A0);
PPC_FUNC_IMPL(__imp__sub_822E06A0) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824d4220
	sub_824D4220(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E06A8"))) PPC_WEAK_FUNC(sub_822E06A8);
PPC_FUNC_IMPL(__imp__sub_822E06A8) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824ba9f8
	sub_824BA9F8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E06B0"))) PPC_WEAK_FUNC(sub_822E06B0);
PPC_FUNC_IMPL(__imp__sub_822E06B0) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824baa00
	sub_824BAA00(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E06B8"))) PPC_WEAK_FUNC(sub_822E06B8);
PPC_FUNC_IMPL(__imp__sub_822E06B8) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824baa18
	sub_824BAA18(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E06C0"))) PPC_WEAK_FUNC(sub_822E06C0);
PPC_FUNC_IMPL(__imp__sub_822E06C0) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824baa20
	sub_824BAA20(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E06C8"))) PPC_WEAK_FUNC(sub_822E06C8);
PPC_FUNC_IMPL(__imp__sub_822E06C8) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824baa38
	sub_824BAA38(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E06D0"))) PPC_WEAK_FUNC(sub_822E06D0);
PPC_FUNC_IMPL(__imp__sub_822E06D0) {
	PPC_FUNC_PROLOGUE();
	// lwz r3,0(r3)
	ctx.r3.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// b 0x824e0160
	sub_824E0160(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_822E06D8"))) PPC_WEAK_FUNC(sub_822E06D8);
PPC_FUNC_IMPL(__imp__sub_822E06D8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// stw r4,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r4.u32);
	// lis r9,-32255
	ctx.r9.s64 = -2113863680;
	// stw r5,8(r3)
	PPC_STORE_U32(ctx.r3.u32 + 8, ctx.r5.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r6,12(r3)
	PPC_STORE_U32(ctx.r3.u32 + 12, ctx.r6.u32);
	// addi r8,r9,32564
	ctx.r8.s64 = ctx.r9.s64 + 32564;
	// li r7,-1
	ctx.r7.s64 = -1;
	// stb r11,16(r3)
	PPC_STORE_U8(ctx.r3.u32 + 16, ctx.r11.u8);
	// lfs f0,9884(r10)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// stw r8,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r8.u32);
	// stfs f0,20(r3)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r3.u32 + 20, temp.u32);
	// stb r11,24(r3)
	PPC_STORE_U8(ctx.r3.u32 + 24, ctx.r11.u8);
	// stw r11,28(r3)
	PPC_STORE_U32(ctx.r3.u32 + 28, ctx.r11.u32);
	// stw r7,32(r3)
	PPC_STORE_U32(ctx.r3.u32 + 32, ctx.r7.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E0718"))) PPC_WEAK_FUNC(sub_822E0718);
PPC_FUNC_IMPL(__imp__sub_822E0718) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31953
	ctx.r11.s64 = -2094071808;
	// addi r3,r11,-1468
	ctx.r3.s64 = ctx.r11.s64 + -1468;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_822E0724"))) PPC_WEAK_FUNC(sub_822E0724);
PPC_FUNC_IMPL(__imp__sub_822E0724) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_822E0728"))) PPC_WEAK_FUNC(sub_822E0728);
PPC_FUNC_IMPL(__imp__sub_822E0728) {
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
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// clrlwi r10,r4,31
	ctx.r10.u64 = ctx.r4.u32 & 0x1;
	// addi r9,r11,32564
	ctx.r9.s64 = ctx.r11.s64 + 32564;
	// mr r31,r3
	ctx.r31.u64 = ctx.r3.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// stw r9,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r9.u32);
	// beq cr6,0x822e075c
	if (ctx.cr6.eq) goto loc_822E075C;
	// bl 0x82bbc2e8
	ctx.lr = 0x822E0758;
	sub_82BBC2E8(ctx, base);
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
loc_822E075C:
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

