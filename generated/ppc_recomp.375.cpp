#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_83146204"))) PPC_WEAK_FUNC(sub_83146204);
PPC_FUNC_IMPL(__imp__sub_83146204) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146208"))) PPC_WEAK_FUNC(sub_83146208);
PPC_FUNC_IMPL(__imp__sub_83146208) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19540
	ctx.r5.s64 = ctx.r10.s64 + -19540;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146234;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-9696
	ctx.r3.s64 = ctx.r8.s64 + -9696;
	// bl 0x82bf1ee0
	ctx.lr = 0x8314624C;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146260"))) PPC_WEAK_FUNC(sub_83146260);
PPC_FUNC_IMPL(__imp__sub_83146260) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-28928
	ctx.r9.s64 = ctx.r11.s64 + -28928;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-28928
	ctx.r31.s64 = ctx.r11.s64 + -28928;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x8314629C;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19540
	ctx.r4.s64 = ctx.r4.s64 + -19540;
	// bl 0x828588f8
	ctx.lr = 0x831462B4;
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

__attribute__((alias("__imp__sub_831462CC"))) PPC_WEAK_FUNC(sub_831462CC);
PPC_FUNC_IMPL(__imp__sub_831462CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831462D0"))) PPC_WEAK_FUNC(sub_831462D0);
PPC_FUNC_IMPL(__imp__sub_831462D0) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19524
	ctx.r5.s64 = ctx.r10.s64 + -19524;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x831462FC;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-10224
	ctx.r3.s64 = ctx.r8.s64 + -10224;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146314;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146328"))) PPC_WEAK_FUNC(sub_83146328);
PPC_FUNC_IMPL(__imp__sub_83146328) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-28776
	ctx.r9.s64 = ctx.r11.s64 + -28776;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-28776
	ctx.r31.s64 = ctx.r11.s64 + -28776;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146364;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19524
	ctx.r4.s64 = ctx.r4.s64 + -19524;
	// bl 0x828588f8
	ctx.lr = 0x8314637C;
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

__attribute__((alias("__imp__sub_83146394"))) PPC_WEAK_FUNC(sub_83146394);
PPC_FUNC_IMPL(__imp__sub_83146394) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146398"))) PPC_WEAK_FUNC(sub_83146398);
PPC_FUNC_IMPL(__imp__sub_83146398) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19512
	ctx.r5.s64 = ctx.r10.s64 + -19512;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x831463C4;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-8768
	ctx.r3.s64 = ctx.r8.s64 + -8768;
	// bl 0x82bf1ee0
	ctx.lr = 0x831463DC;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_831463F0"))) PPC_WEAK_FUNC(sub_831463F0);
PPC_FUNC_IMPL(__imp__sub_831463F0) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-28632
	ctx.r9.s64 = ctx.r11.s64 + -28632;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-28632
	ctx.r31.s64 = ctx.r11.s64 + -28632;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x8314642C;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19512
	ctx.r4.s64 = ctx.r4.s64 + -19512;
	// bl 0x828588f8
	ctx.lr = 0x83146444;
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

__attribute__((alias("__imp__sub_8314645C"))) PPC_WEAK_FUNC(sub_8314645C);
PPC_FUNC_IMPL(__imp__sub_8314645C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146460"))) PPC_WEAK_FUNC(sub_83146460);
PPC_FUNC_IMPL(__imp__sub_83146460) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19496
	ctx.r5.s64 = ctx.r10.s64 + -19496;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x8314648C;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-9728
	ctx.r3.s64 = ctx.r8.s64 + -9728;
	// bl 0x82bf1ee0
	ctx.lr = 0x831464A4;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_831464B8"))) PPC_WEAK_FUNC(sub_831464B8);
PPC_FUNC_IMPL(__imp__sub_831464B8) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-28480
	ctx.r9.s64 = ctx.r11.s64 + -28480;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-28480
	ctx.r31.s64 = ctx.r11.s64 + -28480;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x831464F4;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19496
	ctx.r4.s64 = ctx.r4.s64 + -19496;
	// bl 0x828588f8
	ctx.lr = 0x8314650C;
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

__attribute__((alias("__imp__sub_83146524"))) PPC_WEAK_FUNC(sub_83146524);
PPC_FUNC_IMPL(__imp__sub_83146524) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146528"))) PPC_WEAK_FUNC(sub_83146528);
PPC_FUNC_IMPL(__imp__sub_83146528) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19484
	ctx.r5.s64 = ctx.r10.s64 + -19484;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146554;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-9296
	ctx.r3.s64 = ctx.r8.s64 + -9296;
	// bl 0x82bf1ee0
	ctx.lr = 0x8314656C;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146580"))) PPC_WEAK_FUNC(sub_83146580);
PPC_FUNC_IMPL(__imp__sub_83146580) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-28024
	ctx.r9.s64 = ctx.r11.s64 + -28024;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-28024
	ctx.r31.s64 = ctx.r11.s64 + -28024;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x831465BC;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19484
	ctx.r4.s64 = ctx.r4.s64 + -19484;
	// bl 0x828588f8
	ctx.lr = 0x831465D4;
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

__attribute__((alias("__imp__sub_831465EC"))) PPC_WEAK_FUNC(sub_831465EC);
PPC_FUNC_IMPL(__imp__sub_831465EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831465F0"))) PPC_WEAK_FUNC(sub_831465F0);
PPC_FUNC_IMPL(__imp__sub_831465F0) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19468
	ctx.r5.s64 = ctx.r10.s64 + -19468;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x8314661C;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-9192
	ctx.r3.s64 = ctx.r8.s64 + -9192;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146634;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146648"))) PPC_WEAK_FUNC(sub_83146648);
PPC_FUNC_IMPL(__imp__sub_83146648) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-27664
	ctx.r9.s64 = ctx.r11.s64 + -27664;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-27664
	ctx.r31.s64 = ctx.r11.s64 + -27664;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146684;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19468
	ctx.r4.s64 = ctx.r4.s64 + -19468;
	// bl 0x828588f8
	ctx.lr = 0x8314669C;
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

__attribute__((alias("__imp__sub_831466B4"))) PPC_WEAK_FUNC(sub_831466B4);
PPC_FUNC_IMPL(__imp__sub_831466B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831466B8"))) PPC_WEAK_FUNC(sub_831466B8);
PPC_FUNC_IMPL(__imp__sub_831466B8) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,28408
	ctx.r5.s64 = ctx.r10.s64 + 28408;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x831466E4;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-9032
	ctx.r3.s64 = ctx.r8.s64 + -9032;
	// bl 0x82bf1ee0
	ctx.lr = 0x831466FC;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146710"))) PPC_WEAK_FUNC(sub_83146710);
PPC_FUNC_IMPL(__imp__sub_83146710) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-27512
	ctx.r9.s64 = ctx.r11.s64 + -27512;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-27512
	ctx.r31.s64 = ctx.r11.s64 + -27512;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x8314674C;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32256
	ctx.r4.s64 = -2113929216;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,28408
	ctx.r4.s64 = ctx.r4.s64 + 28408;
	// bl 0x828588f8
	ctx.lr = 0x83146764;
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

__attribute__((alias("__imp__sub_8314677C"))) PPC_WEAK_FUNC(sub_8314677C);
PPC_FUNC_IMPL(__imp__sub_8314677C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146780"))) PPC_WEAK_FUNC(sub_83146780);
PPC_FUNC_IMPL(__imp__sub_83146780) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19452
	ctx.r5.s64 = ctx.r10.s64 + -19452;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x831467AC;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-8544
	ctx.r3.s64 = ctx.r8.s64 + -8544;
	// bl 0x82bf1ee0
	ctx.lr = 0x831467C4;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_831467D8"))) PPC_WEAK_FUNC(sub_831467D8);
PPC_FUNC_IMPL(__imp__sub_831467D8) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-27232
	ctx.r9.s64 = ctx.r11.s64 + -27232;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-27232
	ctx.r31.s64 = ctx.r11.s64 + -27232;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146814;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19452
	ctx.r4.s64 = ctx.r4.s64 + -19452;
	// bl 0x828588f8
	ctx.lr = 0x8314682C;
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

__attribute__((alias("__imp__sub_83146844"))) PPC_WEAK_FUNC(sub_83146844);
PPC_FUNC_IMPL(__imp__sub_83146844) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146848"))) PPC_WEAK_FUNC(sub_83146848);
PPC_FUNC_IMPL(__imp__sub_83146848) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19436
	ctx.r5.s64 = ctx.r10.s64 + -19436;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146874;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-8512
	ctx.r3.s64 = ctx.r8.s64 + -8512;
	// bl 0x82bf1ee0
	ctx.lr = 0x8314688C;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_831468A0"))) PPC_WEAK_FUNC(sub_831468A0);
PPC_FUNC_IMPL(__imp__sub_831468A0) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-26840
	ctx.r9.s64 = ctx.r11.s64 + -26840;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-26840
	ctx.r31.s64 = ctx.r11.s64 + -26840;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x831468DC;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19436
	ctx.r4.s64 = ctx.r4.s64 + -19436;
	// bl 0x828588f8
	ctx.lr = 0x831468F4;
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

__attribute__((alias("__imp__sub_8314690C"))) PPC_WEAK_FUNC(sub_8314690C);
PPC_FUNC_IMPL(__imp__sub_8314690C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146910"))) PPC_WEAK_FUNC(sub_83146910);
PPC_FUNC_IMPL(__imp__sub_83146910) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19420
	ctx.r5.s64 = ctx.r10.s64 + -19420;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x8314693C;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-8248
	ctx.r3.s64 = ctx.r8.s64 + -8248;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146954;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146968"))) PPC_WEAK_FUNC(sub_83146968);
PPC_FUNC_IMPL(__imp__sub_83146968) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-26688
	ctx.r9.s64 = ctx.r11.s64 + -26688;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-26688
	ctx.r31.s64 = ctx.r11.s64 + -26688;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x831469A4;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19420
	ctx.r4.s64 = ctx.r4.s64 + -19420;
	// bl 0x828588f8
	ctx.lr = 0x831469BC;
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

__attribute__((alias("__imp__sub_831469D4"))) PPC_WEAK_FUNC(sub_831469D4);
PPC_FUNC_IMPL(__imp__sub_831469D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831469D8"))) PPC_WEAK_FUNC(sub_831469D8);
PPC_FUNC_IMPL(__imp__sub_831469D8) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19400
	ctx.r5.s64 = ctx.r10.s64 + -19400;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146A04;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-9096
	ctx.r3.s64 = ctx.r8.s64 + -9096;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146A1C;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146A30"))) PPC_WEAK_FUNC(sub_83146A30);
PPC_FUNC_IMPL(__imp__sub_83146A30) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-26536
	ctx.r9.s64 = ctx.r11.s64 + -26536;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-26536
	ctx.r31.s64 = ctx.r11.s64 + -26536;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146A6C;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19400
	ctx.r4.s64 = ctx.r4.s64 + -19400;
	// bl 0x828588f8
	ctx.lr = 0x83146A84;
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

__attribute__((alias("__imp__sub_83146A9C"))) PPC_WEAK_FUNC(sub_83146A9C);
PPC_FUNC_IMPL(__imp__sub_83146A9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146AA0"))) PPC_WEAK_FUNC(sub_83146AA0);
PPC_FUNC_IMPL(__imp__sub_83146AA0) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19384
	ctx.r5.s64 = ctx.r10.s64 + -19384;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146ACC;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-8288
	ctx.r3.s64 = ctx.r8.s64 + -8288;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146AE4;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146AF8"))) PPC_WEAK_FUNC(sub_83146AF8);
PPC_FUNC_IMPL(__imp__sub_83146AF8) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-26384
	ctx.r9.s64 = ctx.r11.s64 + -26384;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-26384
	ctx.r31.s64 = ctx.r11.s64 + -26384;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146B34;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19384
	ctx.r4.s64 = ctx.r4.s64 + -19384;
	// bl 0x828588f8
	ctx.lr = 0x83146B4C;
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

__attribute__((alias("__imp__sub_83146B64"))) PPC_WEAK_FUNC(sub_83146B64);
PPC_FUNC_IMPL(__imp__sub_83146B64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146B68"))) PPC_WEAK_FUNC(sub_83146B68);
PPC_FUNC_IMPL(__imp__sub_83146B68) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19372
	ctx.r5.s64 = ctx.r10.s64 + -19372;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146B94;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-9528
	ctx.r3.s64 = ctx.r8.s64 + -9528;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146BAC;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146BC0"))) PPC_WEAK_FUNC(sub_83146BC0);
PPC_FUNC_IMPL(__imp__sub_83146BC0) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-26232
	ctx.r9.s64 = ctx.r11.s64 + -26232;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-26232
	ctx.r31.s64 = ctx.r11.s64 + -26232;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146BFC;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19372
	ctx.r4.s64 = ctx.r4.s64 + -19372;
	// bl 0x828588f8
	ctx.lr = 0x83146C14;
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

__attribute__((alias("__imp__sub_83146C2C"))) PPC_WEAK_FUNC(sub_83146C2C);
PPC_FUNC_IMPL(__imp__sub_83146C2C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146C30"))) PPC_WEAK_FUNC(sub_83146C30);
PPC_FUNC_IMPL(__imp__sub_83146C30) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19360
	ctx.r5.s64 = ctx.r10.s64 + -19360;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146C5C;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-9224
	ctx.r3.s64 = ctx.r8.s64 + -9224;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146C74;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146C88"))) PPC_WEAK_FUNC(sub_83146C88);
PPC_FUNC_IMPL(__imp__sub_83146C88) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-26080
	ctx.r9.s64 = ctx.r11.s64 + -26080;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-26080
	ctx.r31.s64 = ctx.r11.s64 + -26080;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146CC4;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19360
	ctx.r4.s64 = ctx.r4.s64 + -19360;
	// bl 0x828588f8
	ctx.lr = 0x83146CDC;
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

__attribute__((alias("__imp__sub_83146CF4"))) PPC_WEAK_FUNC(sub_83146CF4);
PPC_FUNC_IMPL(__imp__sub_83146CF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146CF8"))) PPC_WEAK_FUNC(sub_83146CF8);
PPC_FUNC_IMPL(__imp__sub_83146CF8) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19340
	ctx.r5.s64 = ctx.r10.s64 + -19340;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146D24;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-10288
	ctx.r3.s64 = ctx.r8.s64 + -10288;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146D3C;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146D50"))) PPC_WEAK_FUNC(sub_83146D50);
PPC_FUNC_IMPL(__imp__sub_83146D50) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-25928
	ctx.r9.s64 = ctx.r11.s64 + -25928;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-25928
	ctx.r31.s64 = ctx.r11.s64 + -25928;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146D8C;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19340
	ctx.r4.s64 = ctx.r4.s64 + -19340;
	// bl 0x828588f8
	ctx.lr = 0x83146DA4;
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

__attribute__((alias("__imp__sub_83146DBC"))) PPC_WEAK_FUNC(sub_83146DBC);
PPC_FUNC_IMPL(__imp__sub_83146DBC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146DC0"))) PPC_WEAK_FUNC(sub_83146DC0);
PPC_FUNC_IMPL(__imp__sub_83146DC0) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19328
	ctx.r5.s64 = ctx.r10.s64 + -19328;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146DEC;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-9960
	ctx.r3.s64 = ctx.r8.s64 + -9960;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146E04;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146E18"))) PPC_WEAK_FUNC(sub_83146E18);
PPC_FUNC_IMPL(__imp__sub_83146E18) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-25776
	ctx.r9.s64 = ctx.r11.s64 + -25776;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-25776
	ctx.r31.s64 = ctx.r11.s64 + -25776;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146E54;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19328
	ctx.r4.s64 = ctx.r4.s64 + -19328;
	// bl 0x828588f8
	ctx.lr = 0x83146E6C;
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

__attribute__((alias("__imp__sub_83146E84"))) PPC_WEAK_FUNC(sub_83146E84);
PPC_FUNC_IMPL(__imp__sub_83146E84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146E88"))) PPC_WEAK_FUNC(sub_83146E88);
PPC_FUNC_IMPL(__imp__sub_83146E88) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19320
	ctx.r5.s64 = ctx.r10.s64 + -19320;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146EB4;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-10320
	ctx.r3.s64 = ctx.r8.s64 + -10320;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146ECC;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146EE0"))) PPC_WEAK_FUNC(sub_83146EE0);
PPC_FUNC_IMPL(__imp__sub_83146EE0) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-25624
	ctx.r9.s64 = ctx.r11.s64 + -25624;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-25624
	ctx.r31.s64 = ctx.r11.s64 + -25624;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146F1C;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19320
	ctx.r4.s64 = ctx.r4.s64 + -19320;
	// bl 0x828588f8
	ctx.lr = 0x83146F34;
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

__attribute__((alias("__imp__sub_83146F4C"))) PPC_WEAK_FUNC(sub_83146F4C);
PPC_FUNC_IMPL(__imp__sub_83146F4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83146F50"))) PPC_WEAK_FUNC(sub_83146F50);
PPC_FUNC_IMPL(__imp__sub_83146F50) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19308
	ctx.r5.s64 = ctx.r10.s64 + -19308;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83146F7C;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-8184
	ctx.r3.s64 = ctx.r8.s64 + -8184;
	// bl 0x82bf1ee0
	ctx.lr = 0x83146F94;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83146FA8"))) PPC_WEAK_FUNC(sub_83146FA8);
PPC_FUNC_IMPL(__imp__sub_83146FA8) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-25472
	ctx.r9.s64 = ctx.r11.s64 + -25472;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-25472
	ctx.r31.s64 = ctx.r11.s64 + -25472;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83146FE4;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19308
	ctx.r4.s64 = ctx.r4.s64 + -19308;
	// bl 0x828588f8
	ctx.lr = 0x83146FFC;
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

__attribute__((alias("__imp__sub_83147014"))) PPC_WEAK_FUNC(sub_83147014);
PPC_FUNC_IMPL(__imp__sub_83147014) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147018"))) PPC_WEAK_FUNC(sub_83147018);
PPC_FUNC_IMPL(__imp__sub_83147018) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19296
	ctx.r5.s64 = ctx.r10.s64 + -19296;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83147044;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-8448
	ctx.r3.s64 = ctx.r8.s64 + -8448;
	// bl 0x82bf1ee0
	ctx.lr = 0x8314705C;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83147070"))) PPC_WEAK_FUNC(sub_83147070);
PPC_FUNC_IMPL(__imp__sub_83147070) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-25320
	ctx.r9.s64 = ctx.r11.s64 + -25320;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-25320
	ctx.r31.s64 = ctx.r11.s64 + -25320;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x831470AC;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19296
	ctx.r4.s64 = ctx.r4.s64 + -19296;
	// bl 0x828588f8
	ctx.lr = 0x831470C4;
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

__attribute__((alias("__imp__sub_831470DC"))) PPC_WEAK_FUNC(sub_831470DC);
PPC_FUNC_IMPL(__imp__sub_831470DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831470E0"))) PPC_WEAK_FUNC(sub_831470E0);
PPC_FUNC_IMPL(__imp__sub_831470E0) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19288
	ctx.r5.s64 = ctx.r10.s64 + -19288;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x8314710C;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-10256
	ctx.r3.s64 = ctx.r8.s64 + -10256;
	// bl 0x82bf1ee0
	ctx.lr = 0x83147124;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83147138"))) PPC_WEAK_FUNC(sub_83147138);
PPC_FUNC_IMPL(__imp__sub_83147138) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-25168
	ctx.r9.s64 = ctx.r11.s64 + -25168;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-25168
	ctx.r31.s64 = ctx.r11.s64 + -25168;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83147174;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19288
	ctx.r4.s64 = ctx.r4.s64 + -19288;
	// bl 0x828588f8
	ctx.lr = 0x8314718C;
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

__attribute__((alias("__imp__sub_831471A4"))) PPC_WEAK_FUNC(sub_831471A4);
PPC_FUNC_IMPL(__imp__sub_831471A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831471A8"))) PPC_WEAK_FUNC(sub_831471A8);
PPC_FUNC_IMPL(__imp__sub_831471A8) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19272
	ctx.r5.s64 = ctx.r10.s64 + -19272;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x831471D4;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-8480
	ctx.r3.s64 = ctx.r8.s64 + -8480;
	// bl 0x82bf1ee0
	ctx.lr = 0x831471EC;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83147200"))) PPC_WEAK_FUNC(sub_83147200);
PPC_FUNC_IMPL(__imp__sub_83147200) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-25016
	ctx.r9.s64 = ctx.r11.s64 + -25016;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-25016
	ctx.r31.s64 = ctx.r11.s64 + -25016;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x8314723C;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19272
	ctx.r4.s64 = ctx.r4.s64 + -19272;
	// bl 0x828588f8
	ctx.lr = 0x83147254;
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

__attribute__((alias("__imp__sub_8314726C"))) PPC_WEAK_FUNC(sub_8314726C);
PPC_FUNC_IMPL(__imp__sub_8314726C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147270"))) PPC_WEAK_FUNC(sub_83147270);
PPC_FUNC_IMPL(__imp__sub_83147270) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19252
	ctx.r5.s64 = ctx.r10.s64 + -19252;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x8314729C;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-10384
	ctx.r3.s64 = ctx.r8.s64 + -10384;
	// bl 0x82bf1ee0
	ctx.lr = 0x831472B4;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_831472C8"))) PPC_WEAK_FUNC(sub_831472C8);
PPC_FUNC_IMPL(__imp__sub_831472C8) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-24864
	ctx.r9.s64 = ctx.r11.s64 + -24864;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-24864
	ctx.r31.s64 = ctx.r11.s64 + -24864;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83147304;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19252
	ctx.r4.s64 = ctx.r4.s64 + -19252;
	// bl 0x828588f8
	ctx.lr = 0x8314731C;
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

__attribute__((alias("__imp__sub_83147334"))) PPC_WEAK_FUNC(sub_83147334);
PPC_FUNC_IMPL(__imp__sub_83147334) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147338"))) PPC_WEAK_FUNC(sub_83147338);
PPC_FUNC_IMPL(__imp__sub_83147338) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19236
	ctx.r5.s64 = ctx.r10.s64 + -19236;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x83147364;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-9264
	ctx.r3.s64 = ctx.r8.s64 + -9264;
	// bl 0x82bf1ee0
	ctx.lr = 0x8314737C;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83147390"))) PPC_WEAK_FUNC(sub_83147390);
PPC_FUNC_IMPL(__imp__sub_83147390) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-24624
	ctx.r9.s64 = ctx.r11.s64 + -24624;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-24624
	ctx.r31.s64 = ctx.r11.s64 + -24624;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x831473CC;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19236
	ctx.r4.s64 = ctx.r4.s64 + -19236;
	// bl 0x828588f8
	ctx.lr = 0x831473E4;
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

__attribute__((alias("__imp__sub_831473FC"))) PPC_WEAK_FUNC(sub_831473FC);
PPC_FUNC_IMPL(__imp__sub_831473FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147400"))) PPC_WEAK_FUNC(sub_83147400);
PPC_FUNC_IMPL(__imp__sub_83147400) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// addi r31,r11,-8072
	ctx.r31.s64 = ctx.r11.s64 + -8072;
	// addi r5,r10,-19216
	ctx.r5.s64 = ctx.r10.s64 + -19216;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// li r4,16
	ctx.r4.s64 = 16;
	// bl 0x82bbd6f8
	ctx.lr = 0x8314742C;
	sub_82BBD6F8(ctx, base);
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// addi r5,r9,-9888
	ctx.r5.s64 = ctx.r9.s64 + -9888;
	// mr r4,r31
	ctx.r4.u64 = ctx.r31.u64;
	// addi r3,r8,-10120
	ctx.r3.s64 = ctx.r8.s64 + -10120;
	// bl 0x82bf1ee0
	ctx.lr = 0x83147444;
	sub_82BF1EE0(ctx, base);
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

__attribute__((alias("__imp__sub_83147458"))) PPC_WEAK_FUNC(sub_83147458);
PPC_FUNC_IMPL(__imp__sub_83147458) {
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
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// lis r10,-32124
	ctx.r10.s64 = -2105278464;
	// addi r9,r11,-24472
	ctx.r9.s64 = ctx.r11.s64 + -24472;
	// lis r11,-32178
	ctx.r11.s64 = -2108817408;
	// subfic r8,r9,0
	ctx.xer.ca = ctx.r9.u32 <= 0;
	ctx.r8.s64 = 0 - ctx.r9.s64;
	// addi r6,r10,-24320
	ctx.r6.s64 = ctx.r10.s64 + -24320;
	// subfe r5,r7,r7
	temp.u8 = (~ctx.r7.u32 + ctx.r7.u32 < ~ctx.r7.u32) | (~ctx.r7.u32 + ctx.r7.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r5.u64 = ~ctx.r7.u64 + ctx.r7.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	// addi r31,r11,-24472
	ctx.r31.s64 = ctx.r11.s64 + -24472;
	// and r30,r5,r6
	ctx.r30.u64 = ctx.r5.u64 & ctx.r6.u64;
	// bl 0x824e5ea8
	ctx.lr = 0x83147494;
	sub_824E5EA8(ctx, base);
	// stw r30,80(r1)
	PPC_STORE_U32(ctx.r1.u32 + 80, ctx.r30.u32);
	// lis r4,-32250
	ctx.r4.s64 = -2113536000;
	// stw r31,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r31.u32);
	// addi r5,r1,80
	ctx.r5.s64 = ctx.r1.s64 + 80;
	// addi r4,r4,-19216
	ctx.r4.s64 = ctx.r4.s64 + -19216;
	// bl 0x828588f8
	ctx.lr = 0x831474AC;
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

__attribute__((alias("__imp__sub_831474C4"))) PPC_WEAK_FUNC(sub_831474C4);
PPC_FUNC_IMPL(__imp__sub_831474C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831474C8"))) PPC_WEAK_FUNC(sub_831474C8);
PPC_FUNC_IMPL(__imp__sub_831474C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32250
	ctx.r10.s64 = -2113536000;
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// addi r5,r11,-10304
	ctx.r5.s64 = ctx.r11.s64 + -10304;
	// addi r4,r10,-19200
	ctx.r4.s64 = ctx.r10.s64 + -19200;
	// addi r3,r9,-9888
	ctx.r3.s64 = ctx.r9.s64 + -9888;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831474E4"))) PPC_WEAK_FUNC(sub_831474E4);
PPC_FUNC_IMPL(__imp__sub_831474E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831474E8"))) PPC_WEAK_FUNC(sub_831474E8);
PPC_FUNC_IMPL(__imp__sub_831474E8) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-6996
	ctx.r3.s64 = ctx.r11.s64 + -6996;
	// bl 0x82bd90c0
	ctx.lr = 0x83147500;
	sub_82BD90C0(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,21864
	ctx.r3.s64 = ctx.r10.s64 + 21864;
	// bl 0x82ae4088
	ctx.lr = 0x8314750C;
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

__attribute__((alias("__imp__sub_8314751C"))) PPC_WEAK_FUNC(sub_8314751C);
PPC_FUNC_IMPL(__imp__sub_8314751C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147520"))) PPC_WEAK_FUNC(sub_83147520);
PPC_FUNC_IMPL(__imp__sub_83147520) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-6652
	ctx.r3.s64 = ctx.r11.s64 + -6652;
	// b 0x82412048
	sub_82412048(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8314752C"))) PPC_WEAK_FUNC(sub_8314752C);
PPC_FUNC_IMPL(__imp__sub_8314752C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147530"))) PPC_WEAK_FUNC(sub_83147530);
PPC_FUNC_IMPL(__imp__sub_83147530) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31945
	ctx.r9.s64 = -2093547520;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// lwz r11,28560(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 28560);
	// addi r10,r11,1
	ctx.r10.s64 = ctx.r11.s64 + 1;
	// stw r10,28560(r9)
	PPC_STORE_U32(ctx.r9.u32 + 28560, ctx.r10.u32);
	// stw r11,-7000(r8)
	PPC_STORE_U32(ctx.r8.u32 + -7000, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314754C"))) PPC_WEAK_FUNC(sub_8314754C);
PPC_FUNC_IMPL(__imp__sub_8314754C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147550"))) PPC_WEAK_FUNC(sub_83147550);
PPC_FUNC_IMPL(__imp__sub_83147550) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-7032
	ctx.r3.s64 = ctx.r11.s64 + -7032;
	// bl 0x82cf60b8
	ctx.lr = 0x83147568;
	sub_82CF60B8(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,21848
	ctx.r3.s64 = ctx.r10.s64 + 21848;
	// bl 0x82ae4088
	ctx.lr = 0x83147574;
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

__attribute__((alias("__imp__sub_83147584"))) PPC_WEAK_FUNC(sub_83147584);
PPC_FUNC_IMPL(__imp__sub_83147584) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147588"))) PPC_WEAK_FUNC(sub_83147588);
PPC_FUNC_IMPL(__imp__sub_83147588) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-7080
	ctx.r3.s64 = ctx.r11.s64 + -7080;
	// bl 0x82ceb0c8
	ctx.lr = 0x831475A0;
	sub_82CEB0C8(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,21832
	ctx.r3.s64 = ctx.r10.s64 + 21832;
	// bl 0x82ae4088
	ctx.lr = 0x831475AC;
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

__attribute__((alias("__imp__sub_831475BC"))) PPC_WEAK_FUNC(sub_831475BC);
PPC_FUNC_IMPL(__imp__sub_831475BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831475C0"))) PPC_WEAK_FUNC(sub_831475C0);
PPC_FUNC_IMPL(__imp__sub_831475C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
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
	// addi r5,r11,3552
	ctx.r5.s64 = ctx.r11.s64 + 3552;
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

__attribute__((alias("__imp__sub_83147608"))) PPC_WEAK_FUNC(sub_83147608);
PPC_FUNC_IMPL(__imp__sub_83147608) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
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
	// addi r5,r11,-4368
	ctx.r5.s64 = ctx.r11.s64 + -4368;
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

__attribute__((alias("__imp__sub_83147650"))) PPC_WEAK_FUNC(sub_83147650);
PPC_FUNC_IMPL(__imp__sub_83147650) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,3856
	ctx.r8.s64 = ctx.r10.s64 + 3856;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83147670"))) PPC_WEAK_FUNC(sub_83147670);
PPC_FUNC_IMPL(__imp__sub_83147670) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-4336
	ctx.r8.s64 = ctx.r10.s64 + -4336;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83147690"))) PPC_WEAK_FUNC(sub_83147690);
PPC_FUNC_IMPL(__imp__sub_83147690) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,-4528
	ctx.r8.s64 = ctx.r10.s64 + -4528;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831476B0"))) PPC_WEAK_FUNC(sub_831476B0);
PPC_FUNC_IMPL(__imp__sub_831476B0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,-4224
	ctx.r8.s64 = ctx.r10.s64 + -4224;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831476D0"))) PPC_WEAK_FUNC(sub_831476D0);
PPC_FUNC_IMPL(__imp__sub_831476D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,-4400
	ctx.r8.s64 = ctx.r10.s64 + -4400;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831476F0"))) PPC_WEAK_FUNC(sub_831476F0);
PPC_FUNC_IMPL(__imp__sub_831476F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-4432
	ctx.r8.s64 = ctx.r10.s64 + -4432;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8314770C"))) PPC_WEAK_FUNC(sub_8314770C);
PPC_FUNC_IMPL(__imp__sub_8314770C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147710"))) PPC_WEAK_FUNC(sub_83147710);
PPC_FUNC_IMPL(__imp__sub_83147710) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-4320
	ctx.r8.s64 = ctx.r10.s64 + -4320;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83147730"))) PPC_WEAK_FUNC(sub_83147730);
PPC_FUNC_IMPL(__imp__sub_83147730) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-4624
	ctx.r8.s64 = ctx.r10.s64 + -4624;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83147750"))) PPC_WEAK_FUNC(sub_83147750);
PPC_FUNC_IMPL(__imp__sub_83147750) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,2047
	ctx.r10.s64 = 2047;
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,4048
	ctx.r8.s64 = ctx.r9.s64 + 4048;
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

__attribute__((alias("__imp__sub_83147774"))) PPC_WEAK_FUNC(sub_83147774);
PPC_FUNC_IMPL(__imp__sub_83147774) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147778"))) PPC_WEAK_FUNC(sub_83147778);
PPC_FUNC_IMPL(__imp__sub_83147778) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,1023
	ctx.r10.s64 = 1023;
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-4544
	ctx.r8.s64 = ctx.r9.s64 + -4544;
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

__attribute__((alias("__imp__sub_8314779C"))) PPC_WEAK_FUNC(sub_8314779C);
PPC_FUNC_IMPL(__imp__sub_8314779C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831477A0"))) PPC_WEAK_FUNC(sub_831477A0);
PPC_FUNC_IMPL(__imp__sub_831477A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// vspltisw128 v63,10
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xA)));
	// addi r10,r11,-4416
	ctx.r10.s64 = ctx.r11.s64 + -4416;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831477B4"))) PPC_WEAK_FUNC(sub_831477B4);
PPC_FUNC_IMPL(__imp__sub_831477B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831477B8"))) PPC_WEAK_FUNC(sub_831477B8);
PPC_FUNC_IMPL(__imp__sub_831477B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// vspltisw128 v63,11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_set1_epi32(int(0xB)));
	// addi r10,r11,-4592
	ctx.r10.s64 = ctx.r11.s64 + -4592;
	// stvx128 v63,r0,r10
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831477CC"))) PPC_WEAK_FUNC(sub_831477CC);
PPC_FUNC_IMPL(__imp__sub_831477CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831477D0"))) PPC_WEAK_FUNC(sub_831477D0);
PPC_FUNC_IMPL(__imp__sub_831477D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,21
	ctx.r10.s64 = 21;
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-4608
	ctx.r8.s64 = ctx.r9.s64 + -4608;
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

__attribute__((alias("__imp__sub_831477F4"))) PPC_WEAK_FUNC(sub_831477F4);
PPC_FUNC_IMPL(__imp__sub_831477F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831477F8"))) PPC_WEAK_FUNC(sub_831477F8);
PPC_FUNC_IMPL(__imp__sub_831477F8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// addi r11,r1,-16
	ctx.r11.s64 = ctx.r1.s64 + -16;
	// li r10,22
	ctx.r10.s64 = 22;
	// lis r9,-31952
	ctx.r9.s64 = -2094006272;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// addi r8,r9,-4384
	ctx.r8.s64 = ctx.r9.s64 + -4384;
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

__attribute__((alias("__imp__sub_8314781C"))) PPC_WEAK_FUNC(sub_8314781C);
PPC_FUNC_IMPL(__imp__sub_8314781C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83147820"))) PPC_WEAK_FUNC(sub_83147820);
PPC_FUNC_IMPL(__imp__sub_83147820) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,17684
	ctx.r9.s64 = ctx.r11.s64 + 17684;
	// addi r8,r10,-4208
	ctx.r8.s64 = ctx.r10.s64 + -4208;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83147840"))) PPC_WEAK_FUNC(sub_83147840);
PPC_FUNC_IMPL(__imp__sub_83147840) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,17688
	ctx.r9.s64 = ctx.r11.s64 + 17688;
	// addi r8,r10,-4352
	ctx.r8.s64 = ctx.r10.s64 + -4352;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83147860"))) PPC_WEAK_FUNC(sub_83147860);
PPC_FUNC_IMPL(__imp__sub_83147860) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,17692
	ctx.r9.s64 = ctx.r11.s64 + 17692;
	// addi r8,r10,-4576
	ctx.r8.s64 = ctx.r10.s64 + -4576;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83147880"))) PPC_WEAK_FUNC(sub_83147880);
PPC_FUNC_IMPL(__imp__sub_83147880) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,17696
	ctx.r9.s64 = ctx.r11.s64 + 17696;
	// addi r8,r10,-4560
	ctx.r8.s64 = ctx.r10.s64 + -4560;
	// lvlx128 v63,r0,r9
	temp.u32 = ctx.r9.u32;
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + (temp.u32 & ~0xF))), simde_mm_load_si128((simde__m128i*)&VectorMaskL[(temp.u32 & 0xF) * 16])));
	// vspltw128 v63,v63,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v63.u32), 0xFF));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831478A0"))) PPC_WEAK_FUNC(sub_831478A0);
PPC_FUNC_IMPL(__imp__sub_831478A0) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// addi r11,r31,27512
	ctx.r11.s64 = ctx.r31.s64 + 27512;
	// addi r4,r10,-20808
	ctx.r4.s64 = ctx.r10.s64 + -20808;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x831478CC;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23064
	ctx.r3.s64 = ctx.r9.s64 + 23064;
	// stw r11,27512(r31)
	PPC_STORE_U32(ctx.r31.u32 + 27512, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831478E4;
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

__attribute__((alias("__imp__sub_831478F8"))) PPC_WEAK_FUNC(sub_831478F8);
PPC_FUNC_IMPL(__imp__sub_831478F8) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,28912
	ctx.r11.s64 = ctx.r31.s64 + 28912;
	// addi r4,r10,24096
	ctx.r4.s64 = ctx.r10.s64 + 24096;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147924;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23088
	ctx.r3.s64 = ctx.r9.s64 + 23088;
	// stw r11,28912(r31)
	PPC_STORE_U32(ctx.r31.u32 + 28912, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8314793C;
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

__attribute__((alias("__imp__sub_83147950"))) PPC_WEAK_FUNC(sub_83147950);
PPC_FUNC_IMPL(__imp__sub_83147950) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,28956
	ctx.r11.s64 = ctx.r31.s64 + 28956;
	// addi r4,r10,24104
	ctx.r4.s64 = ctx.r10.s64 + 24104;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x8314797C;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23112
	ctx.r3.s64 = ctx.r9.s64 + 23112;
	// stw r11,28956(r31)
	PPC_STORE_U32(ctx.r31.u32 + 28956, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147994;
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

__attribute__((alias("__imp__sub_831479A8"))) PPC_WEAK_FUNC(sub_831479A8);
PPC_FUNC_IMPL(__imp__sub_831479A8) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29000
	ctx.r11.s64 = ctx.r31.s64 + 29000;
	// addi r4,r10,24116
	ctx.r4.s64 = ctx.r10.s64 + 24116;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x831479D4;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23136
	ctx.r3.s64 = ctx.r9.s64 + 23136;
	// stw r11,29000(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29000, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831479EC;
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

__attribute__((alias("__imp__sub_83147A00"))) PPC_WEAK_FUNC(sub_83147A00);
PPC_FUNC_IMPL(__imp__sub_83147A00) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29044
	ctx.r11.s64 = ctx.r31.s64 + 29044;
	// addi r4,r10,24132
	ctx.r4.s64 = ctx.r10.s64 + 24132;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147A2C;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23160
	ctx.r3.s64 = ctx.r9.s64 + 23160;
	// stw r11,29044(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29044, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147A44;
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

__attribute__((alias("__imp__sub_83147A58"))) PPC_WEAK_FUNC(sub_83147A58);
PPC_FUNC_IMPL(__imp__sub_83147A58) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29088
	ctx.r11.s64 = ctx.r31.s64 + 29088;
	// addi r4,r10,24148
	ctx.r4.s64 = ctx.r10.s64 + 24148;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147A84;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23184
	ctx.r3.s64 = ctx.r9.s64 + 23184;
	// stw r11,29088(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29088, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147A9C;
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

__attribute__((alias("__imp__sub_83147AB0"))) PPC_WEAK_FUNC(sub_83147AB0);
PPC_FUNC_IMPL(__imp__sub_83147AB0) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29132
	ctx.r11.s64 = ctx.r31.s64 + 29132;
	// addi r4,r10,24164
	ctx.r4.s64 = ctx.r10.s64 + 24164;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147ADC;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23208
	ctx.r3.s64 = ctx.r9.s64 + 23208;
	// stw r11,29132(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29132, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147AF4;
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

__attribute__((alias("__imp__sub_83147B08"))) PPC_WEAK_FUNC(sub_83147B08);
PPC_FUNC_IMPL(__imp__sub_83147B08) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29176
	ctx.r11.s64 = ctx.r31.s64 + 29176;
	// addi r4,r10,24180
	ctx.r4.s64 = ctx.r10.s64 + 24180;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147B34;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23232
	ctx.r3.s64 = ctx.r9.s64 + 23232;
	// stw r11,29176(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29176, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147B4C;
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

__attribute__((alias("__imp__sub_83147B60"))) PPC_WEAK_FUNC(sub_83147B60);
PPC_FUNC_IMPL(__imp__sub_83147B60) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29220
	ctx.r11.s64 = ctx.r31.s64 + 29220;
	// addi r4,r10,24196
	ctx.r4.s64 = ctx.r10.s64 + 24196;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147B8C;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23256
	ctx.r3.s64 = ctx.r9.s64 + 23256;
	// stw r11,29220(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29220, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147BA4;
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

__attribute__((alias("__imp__sub_83147BB8"))) PPC_WEAK_FUNC(sub_83147BB8);
PPC_FUNC_IMPL(__imp__sub_83147BB8) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29264
	ctx.r11.s64 = ctx.r31.s64 + 29264;
	// addi r4,r10,24212
	ctx.r4.s64 = ctx.r10.s64 + 24212;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147BE4;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23280
	ctx.r3.s64 = ctx.r9.s64 + 23280;
	// stw r11,29264(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29264, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147BFC;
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

__attribute__((alias("__imp__sub_83147C10"))) PPC_WEAK_FUNC(sub_83147C10);
PPC_FUNC_IMPL(__imp__sub_83147C10) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29308
	ctx.r11.s64 = ctx.r31.s64 + 29308;
	// addi r4,r10,24224
	ctx.r4.s64 = ctx.r10.s64 + 24224;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147C3C;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23304
	ctx.r3.s64 = ctx.r9.s64 + 23304;
	// stw r11,29308(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29308, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147C54;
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

__attribute__((alias("__imp__sub_83147C68"))) PPC_WEAK_FUNC(sub_83147C68);
PPC_FUNC_IMPL(__imp__sub_83147C68) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29352
	ctx.r11.s64 = ctx.r31.s64 + 29352;
	// addi r4,r10,24240
	ctx.r4.s64 = ctx.r10.s64 + 24240;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147C94;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23328
	ctx.r3.s64 = ctx.r9.s64 + 23328;
	// stw r11,29352(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29352, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147CAC;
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

__attribute__((alias("__imp__sub_83147CC0"))) PPC_WEAK_FUNC(sub_83147CC0);
PPC_FUNC_IMPL(__imp__sub_83147CC0) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29396
	ctx.r11.s64 = ctx.r31.s64 + 29396;
	// addi r4,r10,24256
	ctx.r4.s64 = ctx.r10.s64 + 24256;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147CEC;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23352
	ctx.r3.s64 = ctx.r9.s64 + 23352;
	// stw r11,29396(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29396, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147D04;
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

__attribute__((alias("__imp__sub_83147D18"))) PPC_WEAK_FUNC(sub_83147D18);
PPC_FUNC_IMPL(__imp__sub_83147D18) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29440
	ctx.r11.s64 = ctx.r31.s64 + 29440;
	// addi r4,r10,24272
	ctx.r4.s64 = ctx.r10.s64 + 24272;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147D44;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23376
	ctx.r3.s64 = ctx.r9.s64 + 23376;
	// stw r11,29440(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29440, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147D5C;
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

__attribute__((alias("__imp__sub_83147D70"))) PPC_WEAK_FUNC(sub_83147D70);
PPC_FUNC_IMPL(__imp__sub_83147D70) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29484
	ctx.r11.s64 = ctx.r31.s64 + 29484;
	// addi r4,r10,24288
	ctx.r4.s64 = ctx.r10.s64 + 24288;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147D9C;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23400
	ctx.r3.s64 = ctx.r9.s64 + 23400;
	// stw r11,29484(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29484, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147DB4;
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

__attribute__((alias("__imp__sub_83147DC8"))) PPC_WEAK_FUNC(sub_83147DC8);
PPC_FUNC_IMPL(__imp__sub_83147DC8) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29528
	ctx.r11.s64 = ctx.r31.s64 + 29528;
	// addi r4,r10,24304
	ctx.r4.s64 = ctx.r10.s64 + 24304;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147DF4;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23424
	ctx.r3.s64 = ctx.r9.s64 + 23424;
	// stw r11,29528(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29528, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147E0C;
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

__attribute__((alias("__imp__sub_83147E20"))) PPC_WEAK_FUNC(sub_83147E20);
PPC_FUNC_IMPL(__imp__sub_83147E20) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29572
	ctx.r11.s64 = ctx.r31.s64 + 29572;
	// addi r4,r10,24320
	ctx.r4.s64 = ctx.r10.s64 + 24320;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147E4C;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23448
	ctx.r3.s64 = ctx.r9.s64 + 23448;
	// stw r11,29572(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29572, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147E64;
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

__attribute__((alias("__imp__sub_83147E78"))) PPC_WEAK_FUNC(sub_83147E78);
PPC_FUNC_IMPL(__imp__sub_83147E78) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29616
	ctx.r11.s64 = ctx.r31.s64 + 29616;
	// addi r4,r10,24336
	ctx.r4.s64 = ctx.r10.s64 + 24336;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147EA4;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23472
	ctx.r3.s64 = ctx.r9.s64 + 23472;
	// stw r11,29616(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29616, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147EBC;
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

__attribute__((alias("__imp__sub_83147ED0"))) PPC_WEAK_FUNC(sub_83147ED0);
PPC_FUNC_IMPL(__imp__sub_83147ED0) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29660
	ctx.r11.s64 = ctx.r31.s64 + 29660;
	// addi r4,r10,24352
	ctx.r4.s64 = ctx.r10.s64 + 24352;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147EFC;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23496
	ctx.r3.s64 = ctx.r9.s64 + 23496;
	// stw r11,29660(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29660, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147F14;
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

__attribute__((alias("__imp__sub_83147F28"))) PPC_WEAK_FUNC(sub_83147F28);
PPC_FUNC_IMPL(__imp__sub_83147F28) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29704
	ctx.r11.s64 = ctx.r31.s64 + 29704;
	// addi r4,r10,24368
	ctx.r4.s64 = ctx.r10.s64 + 24368;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147F54;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23520
	ctx.r3.s64 = ctx.r9.s64 + 23520;
	// stw r11,29704(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29704, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147F6C;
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

__attribute__((alias("__imp__sub_83147F80"))) PPC_WEAK_FUNC(sub_83147F80);
PPC_FUNC_IMPL(__imp__sub_83147F80) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29748
	ctx.r11.s64 = ctx.r31.s64 + 29748;
	// addi r4,r10,24384
	ctx.r4.s64 = ctx.r10.s64 + 24384;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83147FAC;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23544
	ctx.r3.s64 = ctx.r9.s64 + 23544;
	// stw r11,29748(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29748, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83147FC4;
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

__attribute__((alias("__imp__sub_83147FD8"))) PPC_WEAK_FUNC(sub_83147FD8);
PPC_FUNC_IMPL(__imp__sub_83147FD8) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29792
	ctx.r11.s64 = ctx.r31.s64 + 29792;
	// addi r4,r10,24400
	ctx.r4.s64 = ctx.r10.s64 + 24400;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83148004;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23568
	ctx.r3.s64 = ctx.r9.s64 + 23568;
	// stw r11,29792(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29792, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8314801C;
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

__attribute__((alias("__imp__sub_83148030"))) PPC_WEAK_FUNC(sub_83148030);
PPC_FUNC_IMPL(__imp__sub_83148030) {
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
	// lis r31,-31959
	ctx.r31.s64 = -2094465024;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// addi r11,r31,29836
	ctx.r11.s64 = ctx.r31.s64 + 29836;
	// addi r4,r10,24412
	ctx.r4.s64 = ctx.r10.s64 + 24412;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x8314805C;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23592
	ctx.r3.s64 = ctx.r9.s64 + 23592;
	// stw r11,29836(r31)
	PPC_STORE_U32(ctx.r31.u32 + 29836, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83148074;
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

__attribute__((alias("__imp__sub_83148088"))) PPC_WEAK_FUNC(sub_83148088);
PPC_FUNC_IMPL(__imp__sub_83148088) {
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
	// lis r31,-31958
	ctx.r31.s64 = -2094399488;
	// lis r10,-32249
	ctx.r10.s64 = -2113470464;
	// addi r11,r31,-20520
	ctx.r11.s64 = ctx.r31.s64 + -20520;
	// addi r4,r10,-10852
	ctx.r4.s64 = ctx.r10.s64 + -10852;
	// li r5,32
	ctx.r5.s64 = 32;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x831480B4;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r9,23616
	ctx.r3.s64 = ctx.r9.s64 + 23616;
	// stw r11,-20520(r31)
	PPC_STORE_U32(ctx.r31.u32 + -20520, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831480CC;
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

__attribute__((alias("__imp__sub_831480E0"))) PPC_WEAK_FUNC(sub_831480E0);
PPC_FUNC_IMPL(__imp__sub_831480E0) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-4192
	ctx.r3.s64 = ctx.r11.s64 + -4192;
	// bl 0x8254dc78
	ctx.lr = 0x831480F8;
	sub_8254DC78(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,23640
	ctx.r3.s64 = ctx.r10.s64 + 23640;
	// bl 0x82ae4088
	ctx.lr = 0x83148104;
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

__attribute__((alias("__imp__sub_83148114"))) PPC_WEAK_FUNC(sub_83148114);
PPC_FUNC_IMPL(__imp__sub_83148114) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83148118"))) PPC_WEAK_FUNC(sub_83148118);
PPC_FUNC_IMPL(__imp__sub_83148118) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-3500
	ctx.r3.s64 = ctx.r11.s64 + -3500;
	// bl 0x8254e1e0
	ctx.lr = 0x83148130;
	sub_8254E1E0(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,23680
	ctx.r3.s64 = ctx.r10.s64 + 23680;
	// bl 0x82ae4088
	ctx.lr = 0x8314813C;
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

__attribute__((alias("__imp__sub_8314814C"))) PPC_WEAK_FUNC(sub_8314814C);
PPC_FUNC_IMPL(__imp__sub_8314814C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83148150"))) PPC_WEAK_FUNC(sub_83148150);
PPC_FUNC_IMPL(__imp__sub_83148150) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-3736
	ctx.r3.s64 = ctx.r11.s64 + -3736;
	// bl 0x8254e748
	ctx.lr = 0x83148168;
	sub_8254E748(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,23720
	ctx.r3.s64 = ctx.r10.s64 + 23720;
	// bl 0x82ae4088
	ctx.lr = 0x83148174;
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

__attribute__((alias("__imp__sub_83148184"))) PPC_WEAK_FUNC(sub_83148184);
PPC_FUNC_IMPL(__imp__sub_83148184) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83148188"))) PPC_WEAK_FUNC(sub_83148188);
PPC_FUNC_IMPL(__imp__sub_83148188) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-4040
	ctx.r3.s64 = ctx.r11.s64 + -4040;
	// bl 0x8254ea38
	ctx.lr = 0x831481A0;
	sub_8254EA38(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,23760
	ctx.r3.s64 = ctx.r10.s64 + 23760;
	// bl 0x82ae4088
	ctx.lr = 0x831481AC;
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

__attribute__((alias("__imp__sub_831481BC"))) PPC_WEAK_FUNC(sub_831481BC);
PPC_FUNC_IMPL(__imp__sub_831481BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831481C0"))) PPC_WEAK_FUNC(sub_831481C0);
PPC_FUNC_IMPL(__imp__sub_831481C0) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-3888
	ctx.r3.s64 = ctx.r11.s64 + -3888;
	// bl 0x8254ed28
	ctx.lr = 0x831481D8;
	sub_8254ED28(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,23800
	ctx.r3.s64 = ctx.r10.s64 + 23800;
	// bl 0x82ae4088
	ctx.lr = 0x831481E4;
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

__attribute__((alias("__imp__sub_831481F4"))) PPC_WEAK_FUNC(sub_831481F4);
PPC_FUNC_IMPL(__imp__sub_831481F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831481F8"))) PPC_WEAK_FUNC(sub_831481F8);
PPC_FUNC_IMPL(__imp__sub_831481F8) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,2456
	ctx.r3.s64 = ctx.r11.s64 + 2456;
	// bl 0x8254f018
	ctx.lr = 0x83148210;
	sub_8254F018(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,23840
	ctx.r3.s64 = ctx.r10.s64 + 23840;
	// bl 0x82ae4088
	ctx.lr = 0x8314821C;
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

__attribute__((alias("__imp__sub_8314822C"))) PPC_WEAK_FUNC(sub_8314822C);
PPC_FUNC_IMPL(__imp__sub_8314822C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83148230"))) PPC_WEAK_FUNC(sub_83148230);
PPC_FUNC_IMPL(__imp__sub_83148230) {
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
	// lis r9,-32249
	ctx.r9.s64 = -2113470464;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32176
	ctx.r10.s64 = -2108686336;
	// addi r4,r9,-10832
	ctx.r4.s64 = ctx.r9.s64 + -10832;
	// addi r3,r8,-4304
	ctx.r3.s64 = ctx.r8.s64 + -4304;
	// addi r6,r11,13776
	ctx.r6.s64 = ctx.r11.s64 + 13776;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,8712
	ctx.r5.s64 = ctx.r10.s64 + 8712;
	// bl 0x82d336b8
	ctx.lr = 0x8314826C;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,22568
	ctx.r3.s64 = ctx.r7.s64 + 22568;
	// bl 0x82ae4088
	ctx.lr = 0x83148278;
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

__attribute__((alias("__imp__sub_83148288"))) PPC_WEAK_FUNC(sub_83148288);
PPC_FUNC_IMPL(__imp__sub_83148288) {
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
	// lis r9,-32249
	ctx.r9.s64 = -2113470464;
	// lis r8,-31952
	ctx.r8.s64 = -2094006272;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32176
	ctx.r10.s64 = -2108686336;
	// addi r4,r9,-10812
	ctx.r4.s64 = ctx.r9.s64 + -10812;
	// addi r3,r8,-4512
	ctx.r3.s64 = ctx.r8.s64 + -4512;
	// addi r6,r11,15008
	ctx.r6.s64 = ctx.r11.s64 + 15008;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,9024
	ctx.r5.s64 = ctx.r10.s64 + 9024;
	// bl 0x82d336b8
	ctx.lr = 0x831482C4;
	sub_82D336B8(ctx, base);
	// lis r7,-31977
	ctx.r7.s64 = -2095644672;
	// addi r3,r7,22584
	ctx.r3.s64 = ctx.r7.s64 + 22584;
	// bl 0x82ae4088
	ctx.lr = 0x831482D0;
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

__attribute__((alias("__imp__sub_831482E0"))) PPC_WEAK_FUNC(sub_831482E0);
PPC_FUNC_IMPL(__imp__sub_831482E0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// li r10,0
	ctx.r10.s64 = 0;
	// lis r9,-31977
	ctx.r9.s64 = -2095644672;
	// addi r3,r9,22600
	ctx.r3.s64 = ctx.r9.s64 + 22600;
	// stw r10,-2864(r11)
	PPC_STORE_U32(ctx.r11.u32 + -2864, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831482F8"))) PPC_WEAK_FUNC(sub_831482F8);
PPC_FUNC_IMPL(__imp__sub_831482F8) {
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
	// lis r31,-31958
	ctx.r31.s64 = -2094399488;
	// li r5,260
	ctx.r5.s64 = 260;
	// addi r11,r31,-20476
	ctx.r11.s64 = ctx.r31.s64 + -20476;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,12
	ctx.r3.s64 = ctx.r11.s64 + 12;
	// bl 0x82bbd8a8
	ctx.lr = 0x83148320;
	sub_82BBD8A8(ctx, base);
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r11,r11,30324
	ctx.r11.s64 = ctx.r11.s64 + 30324;
	// addi r3,r10,23880
	ctx.r3.s64 = ctx.r10.s64 + 23880;
	// stw r11,-20476(r31)
	PPC_STORE_U32(ctx.r31.u32 + -20476, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83148338;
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

__attribute__((alias("__imp__sub_8314834C"))) PPC_WEAK_FUNC(sub_8314834C);
PPC_FUNC_IMPL(__imp__sub_8314834C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83148350"))) PPC_WEAK_FUNC(sub_83148350);
PPC_FUNC_IMPL(__imp__sub_83148350) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-3508
	ctx.r3.s64 = ctx.r11.s64 + -3508;
	// bl 0x82bbcc20
	ctx.lr = 0x83148368;
	sub_82BBCC20(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,22608
	ctx.r3.s64 = ctx.r10.s64 + 22608;
	// bl 0x82ae4088
	ctx.lr = 0x83148374;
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

__attribute__((alias("__imp__sub_83148384"))) PPC_WEAK_FUNC(sub_83148384);
PPC_FUNC_IMPL(__imp__sub_83148384) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83148388"))) PPC_WEAK_FUNC(sub_83148388);
PPC_FUNC_IMPL(__imp__sub_83148388) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// addi r3,r11,-3584
	ctx.r3.s64 = ctx.r11.s64 + -3584;
	// bl 0x8254f710
	ctx.lr = 0x831483A0;
	sub_8254F710(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,27504
	ctx.r3.s64 = ctx.r10.s64 + 27504;
	// bl 0x82ae4088
	ctx.lr = 0x831483AC;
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

__attribute__((alias("__imp__sub_831483BC"))) PPC_WEAK_FUNC(sub_831483BC);
PPC_FUNC_IMPL(__imp__sub_831483BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831483C0"))) PPC_WEAK_FUNC(sub_831483C0);
PPC_FUNC_IMPL(__imp__sub_831483C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10796
	ctx.r4.s64 = ctx.r11.s64 + -10796;
	// addi r3,r10,-328
	ctx.r3.s64 = ctx.r10.s64 + -328;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831483D8"))) PPC_WEAK_FUNC(sub_831483D8);
PPC_FUNC_IMPL(__imp__sub_831483D8) {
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
	// addi r3,r11,-10784
	ctx.r3.s64 = ctx.r11.s64 + -10784;
	// bl 0x8223ad60
	ctx.lr = 0x831483F0;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-260(r10)
	PPC_STORE_U32(ctx.r10.u32 + -260, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148408"))) PPC_WEAK_FUNC(sub_83148408);
PPC_FUNC_IMPL(__imp__sub_83148408) {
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
	// addi r3,r11,-10768
	ctx.r3.s64 = ctx.r11.s64 + -10768;
	// bl 0x8223ad60
	ctx.lr = 0x83148420;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-4628(r10)
	PPC_STORE_U32(ctx.r10.u32 + -4628, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148438"))) PPC_WEAK_FUNC(sub_83148438);
PPC_FUNC_IMPL(__imp__sub_83148438) {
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
	// addi r3,r11,-10740
	ctx.r3.s64 = ctx.r11.s64 + -10740;
	// bl 0x8223ad60
	ctx.lr = 0x83148450;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-2108(r10)
	PPC_STORE_U32(ctx.r10.u32 + -2108, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148468"))) PPC_WEAK_FUNC(sub_83148468);
PPC_FUNC_IMPL(__imp__sub_83148468) {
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
	// addi r3,r11,-10724
	ctx.r3.s64 = ctx.r11.s64 + -10724;
	// bl 0x8223ad60
	ctx.lr = 0x83148480;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,4432(r10)
	PPC_STORE_U32(ctx.r10.u32 + 4432, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148498"))) PPC_WEAK_FUNC(sub_83148498);
PPC_FUNC_IMPL(__imp__sub_83148498) {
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
	// addi r3,r11,-10704
	ctx.r3.s64 = ctx.r11.s64 + -10704;
	// bl 0x8223ad60
	ctx.lr = 0x831484B0;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-2680(r10)
	PPC_STORE_U32(ctx.r10.u32 + -2680, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831484C8"))) PPC_WEAK_FUNC(sub_831484C8);
PPC_FUNC_IMPL(__imp__sub_831484C8) {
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
	// addi r3,r11,-10692
	ctx.r3.s64 = ctx.r11.s64 + -10692;
	// bl 0x8223ad60
	ctx.lr = 0x831484E0;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-1448(r10)
	PPC_STORE_U32(ctx.r10.u32 + -1448, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831484F8"))) PPC_WEAK_FUNC(sub_831484F8);
PPC_FUNC_IMPL(__imp__sub_831484F8) {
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
	// addi r3,r11,-10680
	ctx.r3.s64 = ctx.r11.s64 + -10680;
	// bl 0x8223ad60
	ctx.lr = 0x83148510;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-576(r10)
	PPC_STORE_U32(ctx.r10.u32 + -576, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148528"))) PPC_WEAK_FUNC(sub_83148528);
PPC_FUNC_IMPL(__imp__sub_83148528) {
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
	// addi r3,r11,-10656
	ctx.r3.s64 = ctx.r11.s64 + -10656;
	// bl 0x8223ad60
	ctx.lr = 0x83148540;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-1444(r10)
	PPC_STORE_U32(ctx.r10.u32 + -1444, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148558"))) PPC_WEAK_FUNC(sub_83148558);
PPC_FUNC_IMPL(__imp__sub_83148558) {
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
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// addi r3,r11,22932
	ctx.r3.s64 = ctx.r11.s64 + 22932;
	// bl 0x8223ad60
	ctx.lr = 0x83148570;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-572(r10)
	PPC_STORE_U32(ctx.r10.u32 + -572, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148588"))) PPC_WEAK_FUNC(sub_83148588);
PPC_FUNC_IMPL(__imp__sub_83148588) {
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
	// addi r3,r11,-10636
	ctx.r3.s64 = ctx.r11.s64 + -10636;
	// bl 0x8223ad60
	ctx.lr = 0x831485A0;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-3348(r10)
	PPC_STORE_U32(ctx.r10.u32 + -3348, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831485B8"))) PPC_WEAK_FUNC(sub_831485B8);
PPC_FUNC_IMPL(__imp__sub_831485B8) {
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
	// addi r3,r11,-10616
	ctx.r3.s64 = ctx.r11.s64 + -10616;
	// bl 0x8223ad60
	ctx.lr = 0x831485D0;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-192(r10)
	PPC_STORE_U32(ctx.r10.u32 + -192, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831485E8"))) PPC_WEAK_FUNC(sub_831485E8);
PPC_FUNC_IMPL(__imp__sub_831485E8) {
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
	// addi r3,r11,-10608
	ctx.r3.s64 = ctx.r11.s64 + -10608;
	// bl 0x8223ad60
	ctx.lr = 0x83148600;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-2112(r10)
	PPC_STORE_U32(ctx.r10.u32 + -2112, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148618"))) PPC_WEAK_FUNC(sub_83148618);
PPC_FUNC_IMPL(__imp__sub_83148618) {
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
	// addi r3,r11,-10588
	ctx.r3.s64 = ctx.r11.s64 + -10588;
	// bl 0x8223ad60
	ctx.lr = 0x83148630;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-264(r10)
	PPC_STORE_U32(ctx.r10.u32 + -264, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148648"))) PPC_WEAK_FUNC(sub_83148648);
PPC_FUNC_IMPL(__imp__sub_83148648) {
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
	// addi r3,r11,-10576
	ctx.r3.s64 = ctx.r11.s64 + -10576;
	// bl 0x8223ad60
	ctx.lr = 0x83148660;
	sub_8223AD60(ctx, base);
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// stw r3,-2676(r10)
	PPC_STORE_U32(ctx.r10.u32 + -2676, ctx.r3.u32);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148678"))) PPC_WEAK_FUNC(sub_83148678);
PPC_FUNC_IMPL(__imp__sub_83148678) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10552
	ctx.r4.s64 = ctx.r11.s64 + -10552;
	// addi r3,r10,4616
	ctx.r3.s64 = ctx.r10.s64 + 4616;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148690"))) PPC_WEAK_FUNC(sub_83148690);
PPC_FUNC_IMPL(__imp__sub_83148690) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10540
	ctx.r4.s64 = ctx.r11.s64 + -10540;
	// addi r3,r10,-2224
	ctx.r3.s64 = ctx.r10.s64 + -2224;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831486A8"))) PPC_WEAK_FUNC(sub_831486A8);
PPC_FUNC_IMPL(__imp__sub_831486A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10528
	ctx.r4.s64 = ctx.r11.s64 + -10528;
	// addi r3,r10,-592
	ctx.r3.s64 = ctx.r10.s64 + -592;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831486C0"))) PPC_WEAK_FUNC(sub_831486C0);
PPC_FUNC_IMPL(__imp__sub_831486C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10516
	ctx.r4.s64 = ctx.r11.s64 + -10516;
	// addi r3,r10,-1544
	ctx.r3.s64 = ctx.r10.s64 + -1544;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831486D8"))) PPC_WEAK_FUNC(sub_831486D8);
PPC_FUNC_IMPL(__imp__sub_831486D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10504
	ctx.r4.s64 = ctx.r11.s64 + -10504;
	// addi r3,r10,4520
	ctx.r3.s64 = ctx.r10.s64 + 4520;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831486F0"))) PPC_WEAK_FUNC(sub_831486F0);
PPC_FUNC_IMPL(__imp__sub_831486F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10492
	ctx.r4.s64 = ctx.r11.s64 + -10492;
	// addi r3,r10,-2960
	ctx.r3.s64 = ctx.r10.s64 + -2960;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148708"))) PPC_WEAK_FUNC(sub_83148708);
PPC_FUNC_IMPL(__imp__sub_83148708) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10480
	ctx.r4.s64 = ctx.r11.s64 + -10480;
	// addi r3,r10,-2576
	ctx.r3.s64 = ctx.r10.s64 + -2576;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148720"))) PPC_WEAK_FUNC(sub_83148720);
PPC_FUNC_IMPL(__imp__sub_83148720) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10464
	ctx.r4.s64 = ctx.r11.s64 + -10464;
	// addi r3,r10,-1896
	ctx.r3.s64 = ctx.r10.s64 + -1896;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148738"))) PPC_WEAK_FUNC(sub_83148738);
PPC_FUNC_IMPL(__imp__sub_83148738) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,-10448
	ctx.r9.s64 = ctx.r11.s64 + -10448;
	// addi r8,r10,-256
	ctx.r8.s64 = ctx.r10.s64 + -256;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148754"))) PPC_WEAK_FUNC(sub_83148754);
PPC_FUNC_IMPL(__imp__sub_83148754) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83148758"))) PPC_WEAK_FUNC(sub_83148758);
PPC_FUNC_IMPL(__imp__sub_83148758) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r9,r11,-10432
	ctx.r9.s64 = ctx.r11.s64 + -10432;
	// addi r8,r10,-2288
	ctx.r8.s64 = ctx.r10.s64 + -2288;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83148774"))) PPC_WEAK_FUNC(sub_83148774);
PPC_FUNC_IMPL(__imp__sub_83148774) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83148778"))) PPC_WEAK_FUNC(sub_83148778);
PPC_FUNC_IMPL(__imp__sub_83148778) {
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
	// lis r11,-31952
	ctx.r11.s64 = -2094006272;
	// lis r4,4660
	ctx.r4.s64 = 305397760;
	// addi r3,r11,-136
	ctx.r3.s64 = ctx.r11.s64 + -136;
	// ori r4,r4,22136
	ctx.r4.u64 = ctx.r4.u64 | 22136;
	// bl 0x82bbccc0
	ctx.lr = 0x83148798;
	sub_82BBCCC0(ctx, base);
	// lis r10,-31977
	ctx.r10.s64 = -2095644672;
	// addi r3,r10,22624
	ctx.r3.s64 = ctx.r10.s64 + 22624;
	// bl 0x82ae4088
	ctx.lr = 0x831487A4;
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

__attribute__((alias("__imp__sub_831487B4"))) PPC_WEAK_FUNC(sub_831487B4);
PPC_FUNC_IMPL(__imp__sub_831487B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831487B8"))) PPC_WEAK_FUNC(sub_831487B8);
PPC_FUNC_IMPL(__imp__sub_831487B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10416
	ctx.r4.s64 = ctx.r11.s64 + -10416;
	// addi r3,r10,-184
	ctx.r3.s64 = ctx.r10.s64 + -184;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831487D0"))) PPC_WEAK_FUNC(sub_831487D0);
PPC_FUNC_IMPL(__imp__sub_831487D0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10404
	ctx.r4.s64 = ctx.r11.s64 + -10404;
	// addi r3,r10,3648
	ctx.r3.s64 = ctx.r10.s64 + 3648;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831487E8"))) PPC_WEAK_FUNC(sub_831487E8);
PPC_FUNC_IMPL(__imp__sub_831487E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,15304
	ctx.r4.s64 = ctx.r11.s64 + 15304;
	// addi r3,r10,-1960
	ctx.r3.s64 = ctx.r10.s64 + -1960;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148800"))) PPC_WEAK_FUNC(sub_83148800);
PPC_FUNC_IMPL(__imp__sub_83148800) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10392
	ctx.r4.s64 = ctx.r11.s64 + -10392;
	// addi r3,r10,3952
	ctx.r3.s64 = ctx.r10.s64 + 3952;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148818"))) PPC_WEAK_FUNC(sub_83148818);
PPC_FUNC_IMPL(__imp__sub_83148818) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10384
	ctx.r4.s64 = ctx.r11.s64 + -10384;
	// addi r3,r10,-1864
	ctx.r3.s64 = ctx.r10.s64 + -1864;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148830"))) PPC_WEAK_FUNC(sub_83148830);
PPC_FUNC_IMPL(__imp__sub_83148830) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-18896
	ctx.r4.s64 = ctx.r11.s64 + -18896;
	// addi r3,r10,-3008
	ctx.r3.s64 = ctx.r10.s64 + -3008;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148848"))) PPC_WEAK_FUNC(sub_83148848);
PPC_FUNC_IMPL(__imp__sub_83148848) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-18912
	ctx.r4.s64 = ctx.r11.s64 + -18912;
	// addi r3,r10,-1800
	ctx.r3.s64 = ctx.r10.s64 + -1800;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148860"))) PPC_WEAK_FUNC(sub_83148860);
PPC_FUNC_IMPL(__imp__sub_83148860) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10376
	ctx.r4.s64 = ctx.r11.s64 + -10376;
	// addi r3,r10,-3264
	ctx.r3.s64 = ctx.r10.s64 + -3264;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148878"))) PPC_WEAK_FUNC(sub_83148878);
PPC_FUNC_IMPL(__imp__sub_83148878) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10364
	ctx.r4.s64 = ctx.r11.s64 + -10364;
	// addi r3,r10,3536
	ctx.r3.s64 = ctx.r10.s64 + 3536;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148890"))) PPC_WEAK_FUNC(sub_83148890);
PPC_FUNC_IMPL(__imp__sub_83148890) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10352
	ctx.r4.s64 = ctx.r11.s64 + -10352;
	// addi r3,r10,-1784
	ctx.r3.s64 = ctx.r10.s64 + -1784;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831488A8"))) PPC_WEAK_FUNC(sub_831488A8);
PPC_FUNC_IMPL(__imp__sub_831488A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10336
	ctx.r4.s64 = ctx.r11.s64 + -10336;
	// addi r3,r10,-3072
	ctx.r3.s64 = ctx.r10.s64 + -3072;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831488C0"))) PPC_WEAK_FUNC(sub_831488C0);
PPC_FUNC_IMPL(__imp__sub_831488C0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10324
	ctx.r4.s64 = ctx.r11.s64 + -10324;
	// addi r3,r10,2440
	ctx.r3.s64 = ctx.r10.s64 + 2440;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831488D8"))) PPC_WEAK_FUNC(sub_831488D8);
PPC_FUNC_IMPL(__imp__sub_831488D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10308
	ctx.r4.s64 = ctx.r11.s64 + -10308;
	// addi r3,r10,-1608
	ctx.r3.s64 = ctx.r10.s64 + -1608;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831488F0"))) PPC_WEAK_FUNC(sub_831488F0);
PPC_FUNC_IMPL(__imp__sub_831488F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10292
	ctx.r4.s64 = ctx.r11.s64 + -10292;
	// addi r3,r10,-1688
	ctx.r3.s64 = ctx.r10.s64 + -1688;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148908"))) PPC_WEAK_FUNC(sub_83148908);
PPC_FUNC_IMPL(__imp__sub_83148908) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10276
	ctx.r4.s64 = ctx.r11.s64 + -10276;
	// addi r3,r10,-2824
	ctx.r3.s64 = ctx.r10.s64 + -2824;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148920"))) PPC_WEAK_FUNC(sub_83148920);
PPC_FUNC_IMPL(__imp__sub_83148920) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10268
	ctx.r4.s64 = ctx.r11.s64 + -10268;
	// addi r3,r10,-3296
	ctx.r3.s64 = ctx.r10.s64 + -3296;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148938"))) PPC_WEAK_FUNC(sub_83148938);
PPC_FUNC_IMPL(__imp__sub_83148938) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10256
	ctx.r4.s64 = ctx.r11.s64 + -10256;
	// addi r3,r10,-1752
	ctx.r3.s64 = ctx.r10.s64 + -1752;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148950"))) PPC_WEAK_FUNC(sub_83148950);
PPC_FUNC_IMPL(__imp__sub_83148950) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10244
	ctx.r4.s64 = ctx.r11.s64 + -10244;
	// addi r3,r10,-360
	ctx.r3.s64 = ctx.r10.s64 + -360;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148968"))) PPC_WEAK_FUNC(sub_83148968);
PPC_FUNC_IMPL(__imp__sub_83148968) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10232
	ctx.r4.s64 = ctx.r11.s64 + -10232;
	// addi r3,r10,-2640
	ctx.r3.s64 = ctx.r10.s64 + -2640;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148980"))) PPC_WEAK_FUNC(sub_83148980);
PPC_FUNC_IMPL(__imp__sub_83148980) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10220
	ctx.r4.s64 = ctx.r11.s64 + -10220;
	// addi r3,r10,4800
	ctx.r3.s64 = ctx.r10.s64 + 4800;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148998"))) PPC_WEAK_FUNC(sub_83148998);
PPC_FUNC_IMPL(__imp__sub_83148998) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10204
	ctx.r4.s64 = ctx.r11.s64 + -10204;
	// addi r3,r10,-1360
	ctx.r3.s64 = ctx.r10.s64 + -1360;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831489B0"))) PPC_WEAK_FUNC(sub_831489B0);
PPC_FUNC_IMPL(__imp__sub_831489B0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10188
	ctx.r4.s64 = ctx.r11.s64 + -10188;
	// addi r3,r10,-688
	ctx.r3.s64 = ctx.r10.s64 + -688;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831489C8"))) PPC_WEAK_FUNC(sub_831489C8);
PPC_FUNC_IMPL(__imp__sub_831489C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10172
	ctx.r4.s64 = ctx.r11.s64 + -10172;
	// addi r3,r10,-344
	ctx.r3.s64 = ctx.r10.s64 + -344;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831489E0"))) PPC_WEAK_FUNC(sub_831489E0);
PPC_FUNC_IMPL(__imp__sub_831489E0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10156
	ctx.r4.s64 = ctx.r11.s64 + -10156;
	// addi r3,r10,3808
	ctx.r3.s64 = ctx.r10.s64 + 3808;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831489F8"))) PPC_WEAK_FUNC(sub_831489F8);
PPC_FUNC_IMPL(__imp__sub_831489F8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10148
	ctx.r4.s64 = ctx.r11.s64 + -10148;
	// addi r3,r10,-2744
	ctx.r3.s64 = ctx.r10.s64 + -2744;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148A10"))) PPC_WEAK_FUNC(sub_83148A10);
PPC_FUNC_IMPL(__imp__sub_83148A10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10136
	ctx.r4.s64 = ctx.r11.s64 + -10136;
	// addi r3,r10,-2384
	ctx.r3.s64 = ctx.r10.s64 + -2384;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148A28"))) PPC_WEAK_FUNC(sub_83148A28);
PPC_FUNC_IMPL(__imp__sub_83148A28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10124
	ctx.r4.s64 = ctx.r11.s64 + -10124;
	// addi r3,r10,-3136
	ctx.r3.s64 = ctx.r10.s64 + -3136;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148A40"))) PPC_WEAK_FUNC(sub_83148A40);
PPC_FUNC_IMPL(__imp__sub_83148A40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10112
	ctx.r4.s64 = ctx.r11.s64 + -10112;
	// addi r3,r10,-1736
	ctx.r3.s64 = ctx.r10.s64 + -1736;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148A58"))) PPC_WEAK_FUNC(sub_83148A58);
PPC_FUNC_IMPL(__imp__sub_83148A58) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10096
	ctx.r4.s64 = ctx.r11.s64 + -10096;
	// addi r3,r10,-1168
	ctx.r3.s64 = ctx.r10.s64 + -1168;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148A70"))) PPC_WEAK_FUNC(sub_83148A70);
PPC_FUNC_IMPL(__imp__sub_83148A70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10080
	ctx.r4.s64 = ctx.r11.s64 + -10080;
	// addi r3,r10,-504
	ctx.r3.s64 = ctx.r10.s64 + -504;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148A88"))) PPC_WEAK_FUNC(sub_83148A88);
PPC_FUNC_IMPL(__imp__sub_83148A88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10068
	ctx.r4.s64 = ctx.r11.s64 + -10068;
	// addi r3,r10,-1280
	ctx.r3.s64 = ctx.r10.s64 + -1280;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148AA0"))) PPC_WEAK_FUNC(sub_83148AA0);
PPC_FUNC_IMPL(__imp__sub_83148AA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10052
	ctx.r4.s64 = ctx.r11.s64 + -10052;
	// addi r3,r10,3920
	ctx.r3.s64 = ctx.r10.s64 + 3920;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148AB8"))) PPC_WEAK_FUNC(sub_83148AB8);
PPC_FUNC_IMPL(__imp__sub_83148AB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10036
	ctx.r4.s64 = ctx.r11.s64 + -10036;
	// addi r3,r10,-1024
	ctx.r3.s64 = ctx.r10.s64 + -1024;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148AD0"))) PPC_WEAK_FUNC(sub_83148AD0);
PPC_FUNC_IMPL(__imp__sub_83148AD0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10024
	ctx.r4.s64 = ctx.r11.s64 + -10024;
	// addi r3,r10,-2320
	ctx.r3.s64 = ctx.r10.s64 + -2320;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148AE8"))) PPC_WEAK_FUNC(sub_83148AE8);
PPC_FUNC_IMPL(__imp__sub_83148AE8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10008
	ctx.r4.s64 = ctx.r11.s64 + -10008;
	// addi r3,r10,3600
	ctx.r3.s64 = ctx.r10.s64 + 3600;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148B00"))) PPC_WEAK_FUNC(sub_83148B00);
PPC_FUNC_IMPL(__imp__sub_83148B00) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,5132
	ctx.r4.s64 = ctx.r11.s64 + 5132;
	// addi r3,r10,-2776
	ctx.r3.s64 = ctx.r10.s64 + -2776;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148B18"))) PPC_WEAK_FUNC(sub_83148B18);
PPC_FUNC_IMPL(__imp__sub_83148B18) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,5128
	ctx.r4.s64 = ctx.r11.s64 + 5128;
	// addi r3,r10,-1640
	ctx.r3.s64 = ctx.r10.s64 + -1640;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148B30"))) PPC_WEAK_FUNC(sub_83148B30);
PPC_FUNC_IMPL(__imp__sub_83148B30) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,5124
	ctx.r4.s64 = ctx.r11.s64 + 5124;
	// addi r3,r10,-3088
	ctx.r3.s64 = ctx.r10.s64 + -3088;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148B48"))) PPC_WEAK_FUNC(sub_83148B48);
PPC_FUNC_IMPL(__imp__sub_83148B48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9992
	ctx.r4.s64 = ctx.r11.s64 + -9992;
	// addi r3,r10,-1528
	ctx.r3.s64 = ctx.r10.s64 + -1528;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148B60"))) PPC_WEAK_FUNC(sub_83148B60);
PPC_FUNC_IMPL(__imp__sub_83148B60) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9988
	ctx.r4.s64 = ctx.r11.s64 + -9988;
	// addi r3,r10,3888
	ctx.r3.s64 = ctx.r10.s64 + 3888;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148B78"))) PPC_WEAK_FUNC(sub_83148B78);
PPC_FUNC_IMPL(__imp__sub_83148B78) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9984
	ctx.r4.s64 = ctx.r11.s64 + -9984;
	// addi r3,r10,-1008
	ctx.r3.s64 = ctx.r10.s64 + -1008;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148B90"))) PPC_WEAK_FUNC(sub_83148B90);
PPC_FUNC_IMPL(__imp__sub_83148B90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,24984
	ctx.r4.s64 = ctx.r11.s64 + 24984;
	// addi r3,r10,-960
	ctx.r3.s64 = ctx.r10.s64 + -960;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148BA8"))) PPC_WEAK_FUNC(sub_83148BA8);
PPC_FUNC_IMPL(__imp__sub_83148BA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,26572
	ctx.r4.s64 = ctx.r11.s64 + 26572;
	// addi r3,r10,-608
	ctx.r3.s64 = ctx.r10.s64 + -608;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148BC0"))) PPC_WEAK_FUNC(sub_83148BC0);
PPC_FUNC_IMPL(__imp__sub_83148BC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,27756
	ctx.r4.s64 = ctx.r11.s64 + 27756;
	// addi r3,r10,-1480
	ctx.r3.s64 = ctx.r10.s64 + -1480;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148BD8"))) PPC_WEAK_FUNC(sub_83148BD8);
PPC_FUNC_IMPL(__imp__sub_83148BD8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9980
	ctx.r4.s64 = ctx.r11.s64 + -9980;
	// addi r3,r10,-832
	ctx.r3.s64 = ctx.r10.s64 + -832;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148BF0"))) PPC_WEAK_FUNC(sub_83148BF0);
PPC_FUNC_IMPL(__imp__sub_83148BF0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,24984
	ctx.r4.s64 = ctx.r11.s64 + 24984;
	// addi r3,r10,-1328
	ctx.r3.s64 = ctx.r10.s64 + -1328;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148C08"))) PPC_WEAK_FUNC(sub_83148C08);
PPC_FUNC_IMPL(__imp__sub_83148C08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-17568
	ctx.r4.s64 = ctx.r11.s64 + -17568;
	// addi r3,r10,-2480
	ctx.r3.s64 = ctx.r10.s64 + -2480;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148C20"))) PPC_WEAK_FUNC(sub_83148C20);
PPC_FUNC_IMPL(__imp__sub_83148C20) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9976
	ctx.r4.s64 = ctx.r11.s64 + -9976;
	// addi r3,r10,3664
	ctx.r3.s64 = ctx.r10.s64 + 3664;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148C38"))) PPC_WEAK_FUNC(sub_83148C38);
PPC_FUNC_IMPL(__imp__sub_83148C38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9972
	ctx.r4.s64 = ctx.r11.s64 + -9972;
	// addi r3,r10,9856
	ctx.r3.s64 = ctx.r10.s64 + 9856;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148C50"))) PPC_WEAK_FUNC(sub_83148C50);
PPC_FUNC_IMPL(__imp__sub_83148C50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9960
	ctx.r4.s64 = ctx.r11.s64 + -9960;
	// addi r3,r10,3712
	ctx.r3.s64 = ctx.r10.s64 + 3712;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148C68"))) PPC_WEAK_FUNC(sub_83148C68);
PPC_FUNC_IMPL(__imp__sub_83148C68) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,15304
	ctx.r4.s64 = ctx.r11.s64 + 15304;
	// addi r3,r10,-1672
	ctx.r3.s64 = ctx.r10.s64 + -1672;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148C80"))) PPC_WEAK_FUNC(sub_83148C80);
PPC_FUNC_IMPL(__imp__sub_83148C80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,15300
	ctx.r4.s64 = ctx.r11.s64 + 15300;
	// addi r3,r10,-1656
	ctx.r3.s64 = ctx.r10.s64 + -1656;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148C98"))) PPC_WEAK_FUNC(sub_83148C98);
PPC_FUNC_IMPL(__imp__sub_83148C98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9948
	ctx.r4.s64 = ctx.r11.s64 + -9948;
	// addi r3,r10,3504
	ctx.r3.s64 = ctx.r10.s64 + 3504;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148CB0"))) PPC_WEAK_FUNC(sub_83148CB0);
PPC_FUNC_IMPL(__imp__sub_83148CB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,24108
	ctx.r4.s64 = ctx.r11.s64 + 24108;
	// addi r3,r10,-1720
	ctx.r3.s64 = ctx.r10.s64 + -1720;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148CC8"))) PPC_WEAK_FUNC(sub_83148CC8);
PPC_FUNC_IMPL(__imp__sub_83148CC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9940
	ctx.r4.s64 = ctx.r11.s64 + -9940;
	// addi r3,r10,3824
	ctx.r3.s64 = ctx.r10.s64 + 3824;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148CE0"))) PPC_WEAK_FUNC(sub_83148CE0);
PPC_FUNC_IMPL(__imp__sub_83148CE0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9932
	ctx.r4.s64 = ctx.r11.s64 + -9932;
	// addi r3,r10,-2496
	ctx.r3.s64 = ctx.r10.s64 + -2496;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148CF8"))) PPC_WEAK_FUNC(sub_83148CF8);
PPC_FUNC_IMPL(__imp__sub_83148CF8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9920
	ctx.r4.s64 = ctx.r11.s64 + -9920;
	// addi r3,r10,-816
	ctx.r3.s64 = ctx.r10.s64 + -816;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148D10"))) PPC_WEAK_FUNC(sub_83148D10);
PPC_FUNC_IMPL(__imp__sub_83148D10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,29812
	ctx.r4.s64 = ctx.r11.s64 + 29812;
	// addi r3,r10,-1944
	ctx.r3.s64 = ctx.r10.s64 + -1944;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148D28"))) PPC_WEAK_FUNC(sub_83148D28);
PPC_FUNC_IMPL(__imp__sub_83148D28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9908
	ctx.r4.s64 = ctx.r11.s64 + -9908;
	// addi r3,r10,-1928
	ctx.r3.s64 = ctx.r10.s64 + -1928;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148D40"))) PPC_WEAK_FUNC(sub_83148D40);
PPC_FUNC_IMPL(__imp__sub_83148D40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,11840
	ctx.r4.s64 = ctx.r11.s64 + 11840;
	// addi r3,r10,-2416
	ctx.r3.s64 = ctx.r10.s64 + -2416;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148D58"))) PPC_WEAK_FUNC(sub_83148D58);
PPC_FUNC_IMPL(__imp__sub_83148D58) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,24984
	ctx.r4.s64 = ctx.r11.s64 + 24984;
	// addi r3,r10,-2808
	ctx.r3.s64 = ctx.r10.s64 + -2808;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148D70"))) PPC_WEAK_FUNC(sub_83148D70);
PPC_FUNC_IMPL(__imp__sub_83148D70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9896
	ctx.r4.s64 = ctx.r11.s64 + -9896;
	// addi r3,r10,-3040
	ctx.r3.s64 = ctx.r10.s64 + -3040;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148D88"))) PPC_WEAK_FUNC(sub_83148D88);
PPC_FUNC_IMPL(__imp__sub_83148D88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9884
	ctx.r4.s64 = ctx.r11.s64 + -9884;
	// addi r3,r10,4016
	ctx.r3.s64 = ctx.r10.s64 + 4016;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148DA0"))) PPC_WEAK_FUNC(sub_83148DA0);
PPC_FUNC_IMPL(__imp__sub_83148DA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9872
	ctx.r4.s64 = ctx.r11.s64 + -9872;
	// addi r3,r10,-152
	ctx.r3.s64 = ctx.r10.s64 + -152;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148DB8"))) PPC_WEAK_FUNC(sub_83148DB8);
PPC_FUNC_IMPL(__imp__sub_83148DB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-18920
	ctx.r4.s64 = ctx.r11.s64 + -18920;
	// addi r3,r10,3632
	ctx.r3.s64 = ctx.r10.s64 + 3632;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148DD0"))) PPC_WEAK_FUNC(sub_83148DD0);
PPC_FUNC_IMPL(__imp__sub_83148DD0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10256
	ctx.r4.s64 = ctx.r11.s64 + -10256;
	// addi r3,r10,-3184
	ctx.r3.s64 = ctx.r10.s64 + -3184;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148DE8"))) PPC_WEAK_FUNC(sub_83148DE8);
PPC_FUNC_IMPL(__imp__sub_83148DE8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10268
	ctx.r4.s64 = ctx.r11.s64 + -10268;
	// addi r3,r10,2376
	ctx.r3.s64 = ctx.r10.s64 + 2376;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148E00"))) PPC_WEAK_FUNC(sub_83148E00);
PPC_FUNC_IMPL(__imp__sub_83148E00) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10232
	ctx.r4.s64 = ctx.r11.s64 + -10232;
	// addi r3,r10,9936
	ctx.r3.s64 = ctx.r10.s64 + 9936;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148E18"))) PPC_WEAK_FUNC(sub_83148E18);
PPC_FUNC_IMPL(__imp__sub_83148E18) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-10244
	ctx.r4.s64 = ctx.r11.s64 + -10244;
	// addi r3,r10,-1312
	ctx.r3.s64 = ctx.r10.s64 + -1312;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83148E30"))) PPC_WEAK_FUNC(sub_83148E30);
PPC_FUNC_IMPL(__imp__sub_83148E30) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31952
	ctx.r10.s64 = -2094006272;
	// addi r4,r11,-9864
	ctx.r4.s64 = ctx.r11.s64 + -9864;
	// addi r3,r10,2424
	ctx.r3.s64 = ctx.r10.s64 + 2424;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

