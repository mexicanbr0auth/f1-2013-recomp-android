#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_83169D70"))) PPC_WEAK_FUNC(sub_83169D70);
PPC_FUNC_IMPL(__imp__sub_83169D70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25464
	ctx.r3.s64 = ctx.r11.s64 + -25464;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169D7C"))) PPC_WEAK_FUNC(sub_83169D7C);
PPC_FUNC_IMPL(__imp__sub_83169D7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169D80"))) PPC_WEAK_FUNC(sub_83169D80);
PPC_FUNC_IMPL(__imp__sub_83169D80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25456
	ctx.r3.s64 = ctx.r11.s64 + -25456;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169D8C"))) PPC_WEAK_FUNC(sub_83169D8C);
PPC_FUNC_IMPL(__imp__sub_83169D8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169D90"))) PPC_WEAK_FUNC(sub_83169D90);
PPC_FUNC_IMPL(__imp__sub_83169D90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25448
	ctx.r3.s64 = ctx.r11.s64 + -25448;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169D9C"))) PPC_WEAK_FUNC(sub_83169D9C);
PPC_FUNC_IMPL(__imp__sub_83169D9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169DA0"))) PPC_WEAK_FUNC(sub_83169DA0);
PPC_FUNC_IMPL(__imp__sub_83169DA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25440
	ctx.r3.s64 = ctx.r11.s64 + -25440;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169DAC"))) PPC_WEAK_FUNC(sub_83169DAC);
PPC_FUNC_IMPL(__imp__sub_83169DAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169DB0"))) PPC_WEAK_FUNC(sub_83169DB0);
PPC_FUNC_IMPL(__imp__sub_83169DB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25432
	ctx.r3.s64 = ctx.r11.s64 + -25432;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169DBC"))) PPC_WEAK_FUNC(sub_83169DBC);
PPC_FUNC_IMPL(__imp__sub_83169DBC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169DC0"))) PPC_WEAK_FUNC(sub_83169DC0);
PPC_FUNC_IMPL(__imp__sub_83169DC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25424
	ctx.r3.s64 = ctx.r11.s64 + -25424;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169DCC"))) PPC_WEAK_FUNC(sub_83169DCC);
PPC_FUNC_IMPL(__imp__sub_83169DCC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169DD0"))) PPC_WEAK_FUNC(sub_83169DD0);
PPC_FUNC_IMPL(__imp__sub_83169DD0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-25416
	ctx.r3.s64 = ctx.r11.s64 + -25416;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169DDC"))) PPC_WEAK_FUNC(sub_83169DDC);
PPC_FUNC_IMPL(__imp__sub_83169DDC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169DE0"))) PPC_WEAK_FUNC(sub_83169DE0);
PPC_FUNC_IMPL(__imp__sub_83169DE0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// li r4,16384
	ctx.r4.s64 = 16384;
	// addi r31,r11,5848
	ctx.r31.s64 = ctx.r11.s64 + 5848;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82cf38a8
	ctx.lr = 0x83169E04;
	sub_82CF38A8(ctx, base);
	// li r10,32
	ctx.r10.s64 = 32;
	// addi r11,r31,8
	ctx.r11.s64 = ctx.r31.s64 + 8;
	// stw r3,4(r31)
	PPC_STORE_U32(ctx.r31.u32 + 4, ctx.r3.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_83169E18:
	// stwu r9,4(r11)
	ea = 4 + ctx.r11.u32;
	PPC_STORE_U32(ea, ctx.r9.u32);
	ctx.r11.u32 = ea;
	// bdnz 0x83169e18
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_83169E18;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r10,r31,140
	ctx.r10.s64 = ctx.r31.s64 + 140;
	// stw r11,140(r31)
	PPC_STORE_U32(ctx.r31.u32 + 140, ctx.r11.u32);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// stw r10,144(r31)
	PPC_STORE_U32(ctx.r31.u32 + 144, ctx.r10.u32);
	// addi r3,r11,-24736
	ctx.r3.s64 = ctx.r11.s64 + -24736;
	// bl 0x82ae4088
	ctx.lr = 0x83169E3C;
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

__attribute__((alias("__imp__sub_83169E50"))) PPC_WEAK_FUNC(sub_83169E50);
PPC_FUNC_IMPL(__imp__sub_83169E50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-21320
	ctx.r3.s64 = ctx.r11.s64 + -21320;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169E5C"))) PPC_WEAK_FUNC(sub_83169E5C);
PPC_FUNC_IMPL(__imp__sub_83169E5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169E60"))) PPC_WEAK_FUNC(sub_83169E60);
PPC_FUNC_IMPL(__imp__sub_83169E60) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-21304
	ctx.r3.s64 = ctx.r11.s64 + -21304;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83169E6C"))) PPC_WEAK_FUNC(sub_83169E6C);
PPC_FUNC_IMPL(__imp__sub_83169E6C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169E70"))) PPC_WEAK_FUNC(sub_83169E70);
PPC_FUNC_IMPL(__imp__sub_83169E70) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6000
	ctx.r3.s64 = ctx.r11.s64 + 6000;
	// bl 0x82d06fa8
	ctx.lr = 0x83169E88;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24360
	ctx.r3.s64 = ctx.r10.s64 + -24360;
	// bl 0x82ae4088
	ctx.lr = 0x83169E94;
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

__attribute__((alias("__imp__sub_83169EA4"))) PPC_WEAK_FUNC(sub_83169EA4);
PPC_FUNC_IMPL(__imp__sub_83169EA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169EA8"))) PPC_WEAK_FUNC(sub_83169EA8);
PPC_FUNC_IMPL(__imp__sub_83169EA8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6064
	ctx.r3.s64 = ctx.r11.s64 + 6064;
	// bl 0x82d06fa8
	ctx.lr = 0x83169EC0;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24344
	ctx.r3.s64 = ctx.r10.s64 + -24344;
	// bl 0x82ae4088
	ctx.lr = 0x83169ECC;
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

__attribute__((alias("__imp__sub_83169EDC"))) PPC_WEAK_FUNC(sub_83169EDC);
PPC_FUNC_IMPL(__imp__sub_83169EDC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169EE0"))) PPC_WEAK_FUNC(sub_83169EE0);
PPC_FUNC_IMPL(__imp__sub_83169EE0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6128
	ctx.r3.s64 = ctx.r11.s64 + 6128;
	// bl 0x82d06fa8
	ctx.lr = 0x83169EF8;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24328
	ctx.r3.s64 = ctx.r10.s64 + -24328;
	// bl 0x82ae4088
	ctx.lr = 0x83169F04;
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

__attribute__((alias("__imp__sub_83169F14"))) PPC_WEAK_FUNC(sub_83169F14);
PPC_FUNC_IMPL(__imp__sub_83169F14) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169F18"))) PPC_WEAK_FUNC(sub_83169F18);
PPC_FUNC_IMPL(__imp__sub_83169F18) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6192
	ctx.r3.s64 = ctx.r11.s64 + 6192;
	// bl 0x82d06fa8
	ctx.lr = 0x83169F30;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24312
	ctx.r3.s64 = ctx.r10.s64 + -24312;
	// bl 0x82ae4088
	ctx.lr = 0x83169F3C;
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

__attribute__((alias("__imp__sub_83169F4C"))) PPC_WEAK_FUNC(sub_83169F4C);
PPC_FUNC_IMPL(__imp__sub_83169F4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169F50"))) PPC_WEAK_FUNC(sub_83169F50);
PPC_FUNC_IMPL(__imp__sub_83169F50) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6256
	ctx.r3.s64 = ctx.r11.s64 + 6256;
	// bl 0x82d06fa8
	ctx.lr = 0x83169F68;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24296
	ctx.r3.s64 = ctx.r10.s64 + -24296;
	// bl 0x82ae4088
	ctx.lr = 0x83169F74;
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

__attribute__((alias("__imp__sub_83169F84"))) PPC_WEAK_FUNC(sub_83169F84);
PPC_FUNC_IMPL(__imp__sub_83169F84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169F88"))) PPC_WEAK_FUNC(sub_83169F88);
PPC_FUNC_IMPL(__imp__sub_83169F88) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6320
	ctx.r3.s64 = ctx.r11.s64 + 6320;
	// bl 0x82d06fa8
	ctx.lr = 0x83169FA0;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24280
	ctx.r3.s64 = ctx.r10.s64 + -24280;
	// bl 0x82ae4088
	ctx.lr = 0x83169FAC;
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

__attribute__((alias("__imp__sub_83169FBC"))) PPC_WEAK_FUNC(sub_83169FBC);
PPC_FUNC_IMPL(__imp__sub_83169FBC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169FC0"))) PPC_WEAK_FUNC(sub_83169FC0);
PPC_FUNC_IMPL(__imp__sub_83169FC0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6384
	ctx.r3.s64 = ctx.r11.s64 + 6384;
	// bl 0x82d06fa8
	ctx.lr = 0x83169FD8;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24264
	ctx.r3.s64 = ctx.r10.s64 + -24264;
	// bl 0x82ae4088
	ctx.lr = 0x83169FE4;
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

__attribute__((alias("__imp__sub_83169FF4"))) PPC_WEAK_FUNC(sub_83169FF4);
PPC_FUNC_IMPL(__imp__sub_83169FF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83169FF8"))) PPC_WEAK_FUNC(sub_83169FF8);
PPC_FUNC_IMPL(__imp__sub_83169FF8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6448
	ctx.r3.s64 = ctx.r11.s64 + 6448;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A010;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24248
	ctx.r3.s64 = ctx.r10.s64 + -24248;
	// bl 0x82ae4088
	ctx.lr = 0x8316A01C;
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

__attribute__((alias("__imp__sub_8316A02C"))) PPC_WEAK_FUNC(sub_8316A02C);
PPC_FUNC_IMPL(__imp__sub_8316A02C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A030"))) PPC_WEAK_FUNC(sub_8316A030);
PPC_FUNC_IMPL(__imp__sub_8316A030) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6512
	ctx.r3.s64 = ctx.r11.s64 + 6512;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A048;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24232
	ctx.r3.s64 = ctx.r10.s64 + -24232;
	// bl 0x82ae4088
	ctx.lr = 0x8316A054;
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

__attribute__((alias("__imp__sub_8316A064"))) PPC_WEAK_FUNC(sub_8316A064);
PPC_FUNC_IMPL(__imp__sub_8316A064) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A068"))) PPC_WEAK_FUNC(sub_8316A068);
PPC_FUNC_IMPL(__imp__sub_8316A068) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6576
	ctx.r3.s64 = ctx.r11.s64 + 6576;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A080;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24216
	ctx.r3.s64 = ctx.r10.s64 + -24216;
	// bl 0x82ae4088
	ctx.lr = 0x8316A08C;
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

__attribute__((alias("__imp__sub_8316A09C"))) PPC_WEAK_FUNC(sub_8316A09C);
PPC_FUNC_IMPL(__imp__sub_8316A09C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A0A0"))) PPC_WEAK_FUNC(sub_8316A0A0);
PPC_FUNC_IMPL(__imp__sub_8316A0A0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6640
	ctx.r3.s64 = ctx.r11.s64 + 6640;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A0B8;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24200
	ctx.r3.s64 = ctx.r10.s64 + -24200;
	// bl 0x82ae4088
	ctx.lr = 0x8316A0C4;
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

__attribute__((alias("__imp__sub_8316A0D4"))) PPC_WEAK_FUNC(sub_8316A0D4);
PPC_FUNC_IMPL(__imp__sub_8316A0D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A0D8"))) PPC_WEAK_FUNC(sub_8316A0D8);
PPC_FUNC_IMPL(__imp__sub_8316A0D8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6704
	ctx.r3.s64 = ctx.r11.s64 + 6704;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A0F0;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24184
	ctx.r3.s64 = ctx.r10.s64 + -24184;
	// bl 0x82ae4088
	ctx.lr = 0x8316A0FC;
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

__attribute__((alias("__imp__sub_8316A10C"))) PPC_WEAK_FUNC(sub_8316A10C);
PPC_FUNC_IMPL(__imp__sub_8316A10C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A110"))) PPC_WEAK_FUNC(sub_8316A110);
PPC_FUNC_IMPL(__imp__sub_8316A110) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6768
	ctx.r3.s64 = ctx.r11.s64 + 6768;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A128;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24168
	ctx.r3.s64 = ctx.r10.s64 + -24168;
	// bl 0x82ae4088
	ctx.lr = 0x8316A134;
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

__attribute__((alias("__imp__sub_8316A144"))) PPC_WEAK_FUNC(sub_8316A144);
PPC_FUNC_IMPL(__imp__sub_8316A144) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A148"))) PPC_WEAK_FUNC(sub_8316A148);
PPC_FUNC_IMPL(__imp__sub_8316A148) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6832
	ctx.r3.s64 = ctx.r11.s64 + 6832;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A160;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24152
	ctx.r3.s64 = ctx.r10.s64 + -24152;
	// bl 0x82ae4088
	ctx.lr = 0x8316A16C;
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

__attribute__((alias("__imp__sub_8316A17C"))) PPC_WEAK_FUNC(sub_8316A17C);
PPC_FUNC_IMPL(__imp__sub_8316A17C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A180"))) PPC_WEAK_FUNC(sub_8316A180);
PPC_FUNC_IMPL(__imp__sub_8316A180) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,6896
	ctx.r3.s64 = ctx.r11.s64 + 6896;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A198;
	sub_82D06FA8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24136
	ctx.r3.s64 = ctx.r10.s64 + -24136;
	// bl 0x82ae4088
	ctx.lr = 0x8316A1A4;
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

__attribute__((alias("__imp__sub_8316A1B4"))) PPC_WEAK_FUNC(sub_8316A1B4);
PPC_FUNC_IMPL(__imp__sub_8316A1B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A1B8"))) PPC_WEAK_FUNC(sub_8316A1B8);
PPC_FUNC_IMPL(__imp__sub_8316A1B8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,6960
	ctx.r31.s64 = ctx.r11.s64 + 6960;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A1D8;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r11,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,72(r31)
	PPC_STORE_U32(ctx.r31.u32 + 72, ctx.r10.u32);
	// stw r11,104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 104, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r9,80(r31)
	PPC_STORE_U32(ctx.r31.u32 + 80, ctx.r9.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r11,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r11.u32);
	// stw r10,92(r31)
	PPC_STORE_U32(ctx.r31.u32 + 92, ctx.r10.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r9,96(r31)
	PPC_STORE_U32(ctx.r31.u32 + 96, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,108(r31)
	PPC_STORE_U32(ctx.r31.u32 + 108, ctx.r10.u32);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// stw r9,116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 116, ctx.r9.u32);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r3,r7,-23560
	ctx.r3.s64 = ctx.r7.s64 + -23560;
	// lwz r11,12176(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 12176);
	// stw r31,12176(r8)
	PPC_STORE_U32(ctx.r8.u32 + 12176, ctx.r31.u32);
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8316A248;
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

__attribute__((alias("__imp__sub_8316A25C"))) PPC_WEAK_FUNC(sub_8316A25C);
PPC_FUNC_IMPL(__imp__sub_8316A25C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A260"))) PPC_WEAK_FUNC(sub_8316A260);
PPC_FUNC_IMPL(__imp__sub_8316A260) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,7088
	ctx.r31.s64 = ctx.r11.s64 + 7088;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A280;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r11,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,72(r31)
	PPC_STORE_U32(ctx.r31.u32 + 72, ctx.r10.u32);
	// stw r11,104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 104, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r9,80(r31)
	PPC_STORE_U32(ctx.r31.u32 + 80, ctx.r9.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r11,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r11.u32);
	// stw r10,92(r31)
	PPC_STORE_U32(ctx.r31.u32 + 92, ctx.r10.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r9,96(r31)
	PPC_STORE_U32(ctx.r31.u32 + 96, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,108(r31)
	PPC_STORE_U32(ctx.r31.u32 + 108, ctx.r10.u32);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// stw r9,116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 116, ctx.r9.u32);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r3,r7,-23576
	ctx.r3.s64 = ctx.r7.s64 + -23576;
	// lwz r11,12176(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 12176);
	// stw r31,12176(r8)
	PPC_STORE_U32(ctx.r8.u32 + 12176, ctx.r31.u32);
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8316A2F0;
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

__attribute__((alias("__imp__sub_8316A304"))) PPC_WEAK_FUNC(sub_8316A304);
PPC_FUNC_IMPL(__imp__sub_8316A304) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A308"))) PPC_WEAK_FUNC(sub_8316A308);
PPC_FUNC_IMPL(__imp__sub_8316A308) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,7216
	ctx.r31.s64 = ctx.r11.s64 + 7216;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A328;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r11,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,72(r31)
	PPC_STORE_U32(ctx.r31.u32 + 72, ctx.r10.u32);
	// stw r11,104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 104, ctx.r11.u32);
	// li r11,1
	ctx.r11.s64 = 1;
	// stw r9,80(r31)
	PPC_STORE_U32(ctx.r31.u32 + 80, ctx.r9.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,1
	ctx.r9.s64 = 1;
	// stw r11,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r11.u32);
	// stw r10,92(r31)
	PPC_STORE_U32(ctx.r31.u32 + 92, ctx.r10.u32);
	// li r10,1
	ctx.r10.s64 = 1;
	// stw r9,96(r31)
	PPC_STORE_U32(ctx.r31.u32 + 96, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,108(r31)
	PPC_STORE_U32(ctx.r31.u32 + 108, ctx.r10.u32);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// stw r9,116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 116, ctx.r9.u32);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r3,r7,-23592
	ctx.r3.s64 = ctx.r7.s64 + -23592;
	// lwz r11,12176(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 12176);
	// stw r31,12176(r8)
	PPC_STORE_U32(ctx.r8.u32 + 12176, ctx.r31.u32);
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8316A398;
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

__attribute__((alias("__imp__sub_8316A3AC"))) PPC_WEAK_FUNC(sub_8316A3AC);
PPC_FUNC_IMPL(__imp__sub_8316A3AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A3B0"))) PPC_WEAK_FUNC(sub_8316A3B0);
PPC_FUNC_IMPL(__imp__sub_8316A3B0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,7344
	ctx.r31.s64 = ctx.r11.s64 + 7344;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A3D0;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r11.u32);
	// li r11,2
	ctx.r11.s64 = 2;
	// li r10,2
	ctx.r10.s64 = 2;
	// stw r11,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,72(r31)
	PPC_STORE_U32(ctx.r31.u32 + 72, ctx.r10.u32);
	// stw r11,104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 104, ctx.r11.u32);
	// li r11,2
	ctx.r11.s64 = 2;
	// stw r9,80(r31)
	PPC_STORE_U32(ctx.r31.u32 + 80, ctx.r9.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,2
	ctx.r9.s64 = 2;
	// stw r11,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r11.u32);
	// stw r10,92(r31)
	PPC_STORE_U32(ctx.r31.u32 + 92, ctx.r10.u32);
	// li r10,2
	ctx.r10.s64 = 2;
	// stw r9,96(r31)
	PPC_STORE_U32(ctx.r31.u32 + 96, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,108(r31)
	PPC_STORE_U32(ctx.r31.u32 + 108, ctx.r10.u32);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// stw r9,116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 116, ctx.r9.u32);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r3,r7,-23608
	ctx.r3.s64 = ctx.r7.s64 + -23608;
	// lwz r11,12176(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 12176);
	// stw r31,12176(r8)
	PPC_STORE_U32(ctx.r8.u32 + 12176, ctx.r31.u32);
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8316A440;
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

__attribute__((alias("__imp__sub_8316A454"))) PPC_WEAK_FUNC(sub_8316A454);
PPC_FUNC_IMPL(__imp__sub_8316A454) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A458"))) PPC_WEAK_FUNC(sub_8316A458);
PPC_FUNC_IMPL(__imp__sub_8316A458) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,7472
	ctx.r31.s64 = ctx.r11.s64 + 7472;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A478;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r11.u32);
	// li r11,2
	ctx.r11.s64 = 2;
	// li r10,2
	ctx.r10.s64 = 2;
	// stw r11,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,72(r31)
	PPC_STORE_U32(ctx.r31.u32 + 72, ctx.r10.u32);
	// stw r11,104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 104, ctx.r11.u32);
	// li r11,2
	ctx.r11.s64 = 2;
	// stw r9,80(r31)
	PPC_STORE_U32(ctx.r31.u32 + 80, ctx.r9.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,2
	ctx.r9.s64 = 2;
	// stw r11,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r11.u32);
	// stw r10,92(r31)
	PPC_STORE_U32(ctx.r31.u32 + 92, ctx.r10.u32);
	// li r10,2
	ctx.r10.s64 = 2;
	// stw r9,96(r31)
	PPC_STORE_U32(ctx.r31.u32 + 96, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,108(r31)
	PPC_STORE_U32(ctx.r31.u32 + 108, ctx.r10.u32);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// stw r9,116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 116, ctx.r9.u32);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r3,r7,-23624
	ctx.r3.s64 = ctx.r7.s64 + -23624;
	// lwz r11,12176(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 12176);
	// stw r31,12176(r8)
	PPC_STORE_U32(ctx.r8.u32 + 12176, ctx.r31.u32);
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8316A4E8;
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

__attribute__((alias("__imp__sub_8316A4FC"))) PPC_WEAK_FUNC(sub_8316A4FC);
PPC_FUNC_IMPL(__imp__sub_8316A4FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A500"))) PPC_WEAK_FUNC(sub_8316A500);
PPC_FUNC_IMPL(__imp__sub_8316A500) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,7600
	ctx.r31.s64 = ctx.r11.s64 + 7600;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A520;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r11.u32);
	// li r11,2
	ctx.r11.s64 = 2;
	// li r10,2
	ctx.r10.s64 = 2;
	// stw r11,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,72(r31)
	PPC_STORE_U32(ctx.r31.u32 + 72, ctx.r10.u32);
	// stw r11,104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 104, ctx.r11.u32);
	// li r11,2
	ctx.r11.s64 = 2;
	// stw r9,80(r31)
	PPC_STORE_U32(ctx.r31.u32 + 80, ctx.r9.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,2
	ctx.r9.s64 = 2;
	// stw r11,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r11.u32);
	// stw r10,92(r31)
	PPC_STORE_U32(ctx.r31.u32 + 92, ctx.r10.u32);
	// li r10,2
	ctx.r10.s64 = 2;
	// stw r9,96(r31)
	PPC_STORE_U32(ctx.r31.u32 + 96, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,108(r31)
	PPC_STORE_U32(ctx.r31.u32 + 108, ctx.r10.u32);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// stw r9,116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 116, ctx.r9.u32);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r3,r7,-23640
	ctx.r3.s64 = ctx.r7.s64 + -23640;
	// lwz r11,12176(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 12176);
	// stw r31,12176(r8)
	PPC_STORE_U32(ctx.r8.u32 + 12176, ctx.r31.u32);
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8316A590;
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

__attribute__((alias("__imp__sub_8316A5A4"))) PPC_WEAK_FUNC(sub_8316A5A4);
PPC_FUNC_IMPL(__imp__sub_8316A5A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A5A8"))) PPC_WEAK_FUNC(sub_8316A5A8);
PPC_FUNC_IMPL(__imp__sub_8316A5A8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,7728
	ctx.r31.s64 = ctx.r11.s64 + 7728;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A5C8;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r11.u32);
	// li r11,3
	ctx.r11.s64 = 3;
	// li r10,3
	ctx.r10.s64 = 3;
	// stw r11,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,72(r31)
	PPC_STORE_U32(ctx.r31.u32 + 72, ctx.r10.u32);
	// stw r11,104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 104, ctx.r11.u32);
	// li r11,3
	ctx.r11.s64 = 3;
	// stw r9,80(r31)
	PPC_STORE_U32(ctx.r31.u32 + 80, ctx.r9.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,3
	ctx.r9.s64 = 3;
	// stw r11,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r11.u32);
	// stw r10,92(r31)
	PPC_STORE_U32(ctx.r31.u32 + 92, ctx.r10.u32);
	// li r10,3
	ctx.r10.s64 = 3;
	// stw r9,96(r31)
	PPC_STORE_U32(ctx.r31.u32 + 96, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,108(r31)
	PPC_STORE_U32(ctx.r31.u32 + 108, ctx.r10.u32);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// stw r9,116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 116, ctx.r9.u32);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r3,r7,-23656
	ctx.r3.s64 = ctx.r7.s64 + -23656;
	// lwz r11,12176(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 12176);
	// stw r31,12176(r8)
	PPC_STORE_U32(ctx.r8.u32 + 12176, ctx.r31.u32);
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8316A638;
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

__attribute__((alias("__imp__sub_8316A64C"))) PPC_WEAK_FUNC(sub_8316A64C);
PPC_FUNC_IMPL(__imp__sub_8316A64C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A650"))) PPC_WEAK_FUNC(sub_8316A650);
PPC_FUNC_IMPL(__imp__sub_8316A650) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,7856
	ctx.r31.s64 = ctx.r11.s64 + 7856;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A670;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r11.u32);
	// li r11,3
	ctx.r11.s64 = 3;
	// li r10,3
	ctx.r10.s64 = 3;
	// stw r11,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,72(r31)
	PPC_STORE_U32(ctx.r31.u32 + 72, ctx.r10.u32);
	// stw r11,104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 104, ctx.r11.u32);
	// li r11,3
	ctx.r11.s64 = 3;
	// stw r9,80(r31)
	PPC_STORE_U32(ctx.r31.u32 + 80, ctx.r9.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,3
	ctx.r9.s64 = 3;
	// stw r11,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r11.u32);
	// stw r10,92(r31)
	PPC_STORE_U32(ctx.r31.u32 + 92, ctx.r10.u32);
	// li r10,3
	ctx.r10.s64 = 3;
	// stw r9,96(r31)
	PPC_STORE_U32(ctx.r31.u32 + 96, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,108(r31)
	PPC_STORE_U32(ctx.r31.u32 + 108, ctx.r10.u32);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// stw r9,116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 116, ctx.r9.u32);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r3,r7,-23672
	ctx.r3.s64 = ctx.r7.s64 + -23672;
	// lwz r11,12176(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 12176);
	// stw r31,12176(r8)
	PPC_STORE_U32(ctx.r8.u32 + 12176, ctx.r31.u32);
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8316A6E0;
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

__attribute__((alias("__imp__sub_8316A6F4"))) PPC_WEAK_FUNC(sub_8316A6F4);
PPC_FUNC_IMPL(__imp__sub_8316A6F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A6F8"))) PPC_WEAK_FUNC(sub_8316A6F8);
PPC_FUNC_IMPL(__imp__sub_8316A6F8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,7984
	ctx.r31.s64 = ctx.r11.s64 + 7984;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A718;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,68(r31)
	PPC_STORE_U32(ctx.r31.u32 + 68, ctx.r11.u32);
	// li r11,3
	ctx.r11.s64 = 3;
	// li r10,3
	ctx.r10.s64 = 3;
	// stw r11,84(r31)
	PPC_STORE_U32(ctx.r31.u32 + 84, ctx.r11.u32);
	// li r11,0
	ctx.r11.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,72(r31)
	PPC_STORE_U32(ctx.r31.u32 + 72, ctx.r10.u32);
	// stw r11,104(r31)
	PPC_STORE_U32(ctx.r31.u32 + 104, ctx.r11.u32);
	// li r11,3
	ctx.r11.s64 = 3;
	// stw r9,80(r31)
	PPC_STORE_U32(ctx.r31.u32 + 80, ctx.r9.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,3
	ctx.r9.s64 = 3;
	// stw r11,120(r31)
	PPC_STORE_U32(ctx.r31.u32 + 120, ctx.r11.u32);
	// stw r10,92(r31)
	PPC_STORE_U32(ctx.r31.u32 + 92, ctx.r10.u32);
	// li r10,3
	ctx.r10.s64 = 3;
	// stw r9,96(r31)
	PPC_STORE_U32(ctx.r31.u32 + 96, ctx.r9.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r10,108(r31)
	PPC_STORE_U32(ctx.r31.u32 + 108, ctx.r10.u32);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// stw r9,116(r31)
	PPC_STORE_U32(ctx.r31.u32 + 116, ctx.r9.u32);
	// mr r10,r31
	ctx.r10.u64 = ctx.r31.u64;
	// addi r3,r7,-23688
	ctx.r3.s64 = ctx.r7.s64 + -23688;
	// lwz r11,12176(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 12176);
	// stw r31,12176(r8)
	PPC_STORE_U32(ctx.r8.u32 + 12176, ctx.r31.u32);
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x8316A788;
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

__attribute__((alias("__imp__sub_8316A79C"))) PPC_WEAK_FUNC(sub_8316A79C);
PPC_FUNC_IMPL(__imp__sub_8316A79C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316A7A0"))) PPC_WEAK_FUNC(sub_8316A7A0);
PPC_FUNC_IMPL(__imp__sub_8316A7A0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8112
	ctx.r31.s64 = ctx.r11.s64 + 8112;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A7C0;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23288
	ctx.r3.s64 = ctx.r10.s64 + -23288;
	// bl 0x82ae4088
	ctx.lr = 0x8316A7D4;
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

__attribute__((alias("__imp__sub_8316A7E8"))) PPC_WEAK_FUNC(sub_8316A7E8);
PPC_FUNC_IMPL(__imp__sub_8316A7E8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8184
	ctx.r31.s64 = ctx.r11.s64 + 8184;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A808;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23304
	ctx.r3.s64 = ctx.r10.s64 + -23304;
	// bl 0x82ae4088
	ctx.lr = 0x8316A81C;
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

__attribute__((alias("__imp__sub_8316A830"))) PPC_WEAK_FUNC(sub_8316A830);
PPC_FUNC_IMPL(__imp__sub_8316A830) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8256
	ctx.r31.s64 = ctx.r11.s64 + 8256;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A850;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23320
	ctx.r3.s64 = ctx.r10.s64 + -23320;
	// bl 0x82ae4088
	ctx.lr = 0x8316A864;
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

__attribute__((alias("__imp__sub_8316A878"))) PPC_WEAK_FUNC(sub_8316A878);
PPC_FUNC_IMPL(__imp__sub_8316A878) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8328
	ctx.r31.s64 = ctx.r11.s64 + 8328;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A898;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23336
	ctx.r3.s64 = ctx.r10.s64 + -23336;
	// bl 0x82ae4088
	ctx.lr = 0x8316A8AC;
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

__attribute__((alias("__imp__sub_8316A8C0"))) PPC_WEAK_FUNC(sub_8316A8C0);
PPC_FUNC_IMPL(__imp__sub_8316A8C0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8400
	ctx.r31.s64 = ctx.r11.s64 + 8400;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A8E0;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23352
	ctx.r3.s64 = ctx.r10.s64 + -23352;
	// bl 0x82ae4088
	ctx.lr = 0x8316A8F4;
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

__attribute__((alias("__imp__sub_8316A908"))) PPC_WEAK_FUNC(sub_8316A908);
PPC_FUNC_IMPL(__imp__sub_8316A908) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8472
	ctx.r31.s64 = ctx.r11.s64 + 8472;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A928;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23368
	ctx.r3.s64 = ctx.r10.s64 + -23368;
	// bl 0x82ae4088
	ctx.lr = 0x8316A93C;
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

__attribute__((alias("__imp__sub_8316A950"))) PPC_WEAK_FUNC(sub_8316A950);
PPC_FUNC_IMPL(__imp__sub_8316A950) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8544
	ctx.r31.s64 = ctx.r11.s64 + 8544;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A970;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23384
	ctx.r3.s64 = ctx.r10.s64 + -23384;
	// bl 0x82ae4088
	ctx.lr = 0x8316A984;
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

__attribute__((alias("__imp__sub_8316A998"))) PPC_WEAK_FUNC(sub_8316A998);
PPC_FUNC_IMPL(__imp__sub_8316A998) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8616
	ctx.r31.s64 = ctx.r11.s64 + 8616;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316A9B8;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23400
	ctx.r3.s64 = ctx.r10.s64 + -23400;
	// bl 0x82ae4088
	ctx.lr = 0x8316A9CC;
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

__attribute__((alias("__imp__sub_8316A9E0"))) PPC_WEAK_FUNC(sub_8316A9E0);
PPC_FUNC_IMPL(__imp__sub_8316A9E0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8688
	ctx.r31.s64 = ctx.r11.s64 + 8688;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AA00;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23416
	ctx.r3.s64 = ctx.r10.s64 + -23416;
	// bl 0x82ae4088
	ctx.lr = 0x8316AA14;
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

__attribute__((alias("__imp__sub_8316AA28"))) PPC_WEAK_FUNC(sub_8316AA28);
PPC_FUNC_IMPL(__imp__sub_8316AA28) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8760
	ctx.r31.s64 = ctx.r11.s64 + 8760;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AA48;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23432
	ctx.r3.s64 = ctx.r10.s64 + -23432;
	// bl 0x82ae4088
	ctx.lr = 0x8316AA5C;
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

__attribute__((alias("__imp__sub_8316AA70"))) PPC_WEAK_FUNC(sub_8316AA70);
PPC_FUNC_IMPL(__imp__sub_8316AA70) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8832
	ctx.r31.s64 = ctx.r11.s64 + 8832;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AA90;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23448
	ctx.r3.s64 = ctx.r10.s64 + -23448;
	// bl 0x82ae4088
	ctx.lr = 0x8316AAA4;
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

__attribute__((alias("__imp__sub_8316AAB8"))) PPC_WEAK_FUNC(sub_8316AAB8);
PPC_FUNC_IMPL(__imp__sub_8316AAB8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8904
	ctx.r31.s64 = ctx.r11.s64 + 8904;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AAD8;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23464
	ctx.r3.s64 = ctx.r10.s64 + -23464;
	// bl 0x82ae4088
	ctx.lr = 0x8316AAEC;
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

__attribute__((alias("__imp__sub_8316AB00"))) PPC_WEAK_FUNC(sub_8316AB00);
PPC_FUNC_IMPL(__imp__sub_8316AB00) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,8976
	ctx.r31.s64 = ctx.r11.s64 + 8976;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AB20;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23480
	ctx.r3.s64 = ctx.r10.s64 + -23480;
	// bl 0x82ae4088
	ctx.lr = 0x8316AB34;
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

__attribute__((alias("__imp__sub_8316AB48"))) PPC_WEAK_FUNC(sub_8316AB48);
PPC_FUNC_IMPL(__imp__sub_8316AB48) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9048
	ctx.r31.s64 = ctx.r11.s64 + 9048;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AB68;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23496
	ctx.r3.s64 = ctx.r10.s64 + -23496;
	// bl 0x82ae4088
	ctx.lr = 0x8316AB7C;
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

__attribute__((alias("__imp__sub_8316AB90"))) PPC_WEAK_FUNC(sub_8316AB90);
PPC_FUNC_IMPL(__imp__sub_8316AB90) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9120
	ctx.r31.s64 = ctx.r11.s64 + 9120;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316ABB0;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23512
	ctx.r3.s64 = ctx.r10.s64 + -23512;
	// bl 0x82ae4088
	ctx.lr = 0x8316ABC4;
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

__attribute__((alias("__imp__sub_8316ABD8"))) PPC_WEAK_FUNC(sub_8316ABD8);
PPC_FUNC_IMPL(__imp__sub_8316ABD8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9192
	ctx.r31.s64 = ctx.r11.s64 + 9192;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316ABF8;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23528
	ctx.r3.s64 = ctx.r10.s64 + -23528;
	// bl 0x82ae4088
	ctx.lr = 0x8316AC0C;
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

__attribute__((alias("__imp__sub_8316AC20"))) PPC_WEAK_FUNC(sub_8316AC20);
PPC_FUNC_IMPL(__imp__sub_8316AC20) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9264
	ctx.r31.s64 = ctx.r11.s64 + 9264;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AC40;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23544
	ctx.r3.s64 = ctx.r10.s64 + -23544;
	// bl 0x82ae4088
	ctx.lr = 0x8316AC54;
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

__attribute__((alias("__imp__sub_8316AC68"))) PPC_WEAK_FUNC(sub_8316AC68);
PPC_FUNC_IMPL(__imp__sub_8316AC68) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9336
	ctx.r31.s64 = ctx.r11.s64 + 9336;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AC88;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23016
	ctx.r3.s64 = ctx.r10.s64 + -23016;
	// bl 0x82ae4088
	ctx.lr = 0x8316AC9C;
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

__attribute__((alias("__imp__sub_8316ACB0"))) PPC_WEAK_FUNC(sub_8316ACB0);
PPC_FUNC_IMPL(__imp__sub_8316ACB0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9408
	ctx.r31.s64 = ctx.r11.s64 + 9408;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316ACD0;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23032
	ctx.r3.s64 = ctx.r10.s64 + -23032;
	// bl 0x82ae4088
	ctx.lr = 0x8316ACE4;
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

__attribute__((alias("__imp__sub_8316ACF8"))) PPC_WEAK_FUNC(sub_8316ACF8);
PPC_FUNC_IMPL(__imp__sub_8316ACF8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9480
	ctx.r31.s64 = ctx.r11.s64 + 9480;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AD18;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23048
	ctx.r3.s64 = ctx.r10.s64 + -23048;
	// bl 0x82ae4088
	ctx.lr = 0x8316AD2C;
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

__attribute__((alias("__imp__sub_8316AD40"))) PPC_WEAK_FUNC(sub_8316AD40);
PPC_FUNC_IMPL(__imp__sub_8316AD40) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9552
	ctx.r31.s64 = ctx.r11.s64 + 9552;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AD60;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23064
	ctx.r3.s64 = ctx.r10.s64 + -23064;
	// bl 0x82ae4088
	ctx.lr = 0x8316AD74;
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

__attribute__((alias("__imp__sub_8316AD88"))) PPC_WEAK_FUNC(sub_8316AD88);
PPC_FUNC_IMPL(__imp__sub_8316AD88) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9624
	ctx.r31.s64 = ctx.r11.s64 + 9624;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316ADA8;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23080
	ctx.r3.s64 = ctx.r10.s64 + -23080;
	// bl 0x82ae4088
	ctx.lr = 0x8316ADBC;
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

__attribute__((alias("__imp__sub_8316ADD0"))) PPC_WEAK_FUNC(sub_8316ADD0);
PPC_FUNC_IMPL(__imp__sub_8316ADD0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9696
	ctx.r31.s64 = ctx.r11.s64 + 9696;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316ADF0;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23096
	ctx.r3.s64 = ctx.r10.s64 + -23096;
	// bl 0x82ae4088
	ctx.lr = 0x8316AE04;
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

__attribute__((alias("__imp__sub_8316AE18"))) PPC_WEAK_FUNC(sub_8316AE18);
PPC_FUNC_IMPL(__imp__sub_8316AE18) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9768
	ctx.r31.s64 = ctx.r11.s64 + 9768;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AE38;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23112
	ctx.r3.s64 = ctx.r10.s64 + -23112;
	// bl 0x82ae4088
	ctx.lr = 0x8316AE4C;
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

__attribute__((alias("__imp__sub_8316AE60"))) PPC_WEAK_FUNC(sub_8316AE60);
PPC_FUNC_IMPL(__imp__sub_8316AE60) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9840
	ctx.r31.s64 = ctx.r11.s64 + 9840;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AE80;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23128
	ctx.r3.s64 = ctx.r10.s64 + -23128;
	// bl 0x82ae4088
	ctx.lr = 0x8316AE94;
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

__attribute__((alias("__imp__sub_8316AEA8"))) PPC_WEAK_FUNC(sub_8316AEA8);
PPC_FUNC_IMPL(__imp__sub_8316AEA8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9912
	ctx.r31.s64 = ctx.r11.s64 + 9912;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AEC8;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23144
	ctx.r3.s64 = ctx.r10.s64 + -23144;
	// bl 0x82ae4088
	ctx.lr = 0x8316AEDC;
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

__attribute__((alias("__imp__sub_8316AEF0"))) PPC_WEAK_FUNC(sub_8316AEF0);
PPC_FUNC_IMPL(__imp__sub_8316AEF0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,9984
	ctx.r31.s64 = ctx.r11.s64 + 9984;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AF10;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23160
	ctx.r3.s64 = ctx.r10.s64 + -23160;
	// bl 0x82ae4088
	ctx.lr = 0x8316AF24;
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

__attribute__((alias("__imp__sub_8316AF38"))) PPC_WEAK_FUNC(sub_8316AF38);
PPC_FUNC_IMPL(__imp__sub_8316AF38) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,10056
	ctx.r31.s64 = ctx.r11.s64 + 10056;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AF58;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23176
	ctx.r3.s64 = ctx.r10.s64 + -23176;
	// bl 0x82ae4088
	ctx.lr = 0x8316AF6C;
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

__attribute__((alias("__imp__sub_8316AF80"))) PPC_WEAK_FUNC(sub_8316AF80);
PPC_FUNC_IMPL(__imp__sub_8316AF80) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,10128
	ctx.r31.s64 = ctx.r11.s64 + 10128;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AFA0;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23192
	ctx.r3.s64 = ctx.r10.s64 + -23192;
	// bl 0x82ae4088
	ctx.lr = 0x8316AFB4;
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

__attribute__((alias("__imp__sub_8316AFC8"))) PPC_WEAK_FUNC(sub_8316AFC8);
PPC_FUNC_IMPL(__imp__sub_8316AFC8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,10200
	ctx.r31.s64 = ctx.r11.s64 + 10200;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316AFE8;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23208
	ctx.r3.s64 = ctx.r10.s64 + -23208;
	// bl 0x82ae4088
	ctx.lr = 0x8316AFFC;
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

__attribute__((alias("__imp__sub_8316B010"))) PPC_WEAK_FUNC(sub_8316B010);
PPC_FUNC_IMPL(__imp__sub_8316B010) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,10272
	ctx.r31.s64 = ctx.r11.s64 + 10272;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316B030;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23224
	ctx.r3.s64 = ctx.r10.s64 + -23224;
	// bl 0x82ae4088
	ctx.lr = 0x8316B044;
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

__attribute__((alias("__imp__sub_8316B058"))) PPC_WEAK_FUNC(sub_8316B058);
PPC_FUNC_IMPL(__imp__sub_8316B058) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,10344
	ctx.r31.s64 = ctx.r11.s64 + 10344;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316B078;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23240
	ctx.r3.s64 = ctx.r10.s64 + -23240;
	// bl 0x82ae4088
	ctx.lr = 0x8316B08C;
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

__attribute__((alias("__imp__sub_8316B0A0"))) PPC_WEAK_FUNC(sub_8316B0A0);
PPC_FUNC_IMPL(__imp__sub_8316B0A0) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,10416
	ctx.r31.s64 = ctx.r11.s64 + 10416;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316B0C0;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23256
	ctx.r3.s64 = ctx.r10.s64 + -23256;
	// bl 0x82ae4088
	ctx.lr = 0x8316B0D4;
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

__attribute__((alias("__imp__sub_8316B0E8"))) PPC_WEAK_FUNC(sub_8316B0E8);
PPC_FUNC_IMPL(__imp__sub_8316B0E8) {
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
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r31,r11,10488
	ctx.r31.s64 = ctx.r11.s64 + 10488;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82d06fa8
	ctx.lr = 0x8316B108;
	sub_82D06FA8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// stw r11,64(r31)
	PPC_STORE_U32(ctx.r31.u32 + 64, ctx.r11.u32);
	// addi r3,r10,-23272
	ctx.r3.s64 = ctx.r10.s64 + -23272;
	// bl 0x82ae4088
	ctx.lr = 0x8316B11C;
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

__attribute__((alias("__imp__sub_8316B130"))) PPC_WEAK_FUNC(sub_8316B130);
PPC_FUNC_IMPL(__imp__sub_8316B130) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,-160
	ctx.r8.s64 = ctx.r11.s64 + -160;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,10560
	ctx.r3.s64 = ctx.r6.s64 + 10560;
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
	ctx.lr = 0x8316B17C;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22792
	ctx.r3.s64 = ctx.r5.s64 + -22792;
	// bl 0x82ae4088
	ctx.lr = 0x8316B188;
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

__attribute__((alias("__imp__sub_8316B198"))) PPC_WEAK_FUNC(sub_8316B198);
PPC_FUNC_IMPL(__imp__sub_8316B198) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,-148
	ctx.r8.s64 = ctx.r11.s64 + -148;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,10640
	ctx.r3.s64 = ctx.r6.s64 + 10640;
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
	ctx.lr = 0x8316B1E4;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22776
	ctx.r3.s64 = ctx.r5.s64 + -22776;
	// bl 0x82ae4088
	ctx.lr = 0x8316B1F0;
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

__attribute__((alias("__imp__sub_8316B200"))) PPC_WEAK_FUNC(sub_8316B200);
PPC_FUNC_IMPL(__imp__sub_8316B200) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,-136
	ctx.r7.s64 = ctx.r11.s64 + -136;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,10720
	ctx.r4.s64 = ctx.r5.s64 + 10720;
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
	ctx.lr = 0x8316B274;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-22760
	ctx.r3.s64 = ctx.r9.s64 + -22760;
	// bl 0x82ae4088
	ctx.lr = 0x8316B280;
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

__attribute__((alias("__imp__sub_8316B290"))) PPC_WEAK_FUNC(sub_8316B290);
PPC_FUNC_IMPL(__imp__sub_8316B290) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,10800
	ctx.r3.s64 = ctx.r11.s64 + 10800;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316B2A8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22744
	ctx.r3.s64 = ctx.r10.s64 + -22744;
	// bl 0x82ae4088
	ctx.lr = 0x8316B2B4;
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

__attribute__((alias("__imp__sub_8316B2C4"))) PPC_WEAK_FUNC(sub_8316B2C4);
PPC_FUNC_IMPL(__imp__sub_8316B2C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316B2C8"))) PPC_WEAK_FUNC(sub_8316B2C8);
PPC_FUNC_IMPL(__imp__sub_8316B2C8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,-72
	ctx.r7.s64 = ctx.r11.s64 + -72;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,10880
	ctx.r4.s64 = ctx.r5.s64 + 10880;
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
	// lwz r4,64(r9)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r9.u32 + 64);
	// stw r11,0(r4)
	PPC_STORE_U32(ctx.r4.u32 + 0, ctx.r11.u32);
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
	ctx.lr = 0x8316B3CC;
	sub_82D2B5C0(ctx, base);
	// lis r3,-31976
	ctx.r3.s64 = -2095579136;
	// addi r3,r3,-22728
	ctx.r3.s64 = ctx.r3.s64 + -22728;
	// bl 0x82ae4088
	ctx.lr = 0x8316B3D8;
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

__attribute__((alias("__imp__sub_8316B3E8"))) PPC_WEAK_FUNC(sub_8316B3E8);
PPC_FUNC_IMPL(__imp__sub_8316B3E8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,0
	ctx.r8.s64 = ctx.r11.s64 + 0;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,10960
	ctx.r3.s64 = ctx.r6.s64 + 10960;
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
	ctx.lr = 0x8316B434;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22712
	ctx.r3.s64 = ctx.r5.s64 + -22712;
	// bl 0x82ae4088
	ctx.lr = 0x8316B440;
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

__attribute__((alias("__imp__sub_8316B450"))) PPC_WEAK_FUNC(sub_8316B450);
PPC_FUNC_IMPL(__imp__sub_8316B450) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,12
	ctx.r7.s64 = ctx.r11.s64 + 12;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,11040
	ctx.r4.s64 = ctx.r5.s64 + 11040;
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
	ctx.lr = 0x8316B4C4;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-22696
	ctx.r3.s64 = ctx.r9.s64 + -22696;
	// bl 0x82ae4088
	ctx.lr = 0x8316B4D0;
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

__attribute__((alias("__imp__sub_8316B4E0"))) PPC_WEAK_FUNC(sub_8316B4E0);
PPC_FUNC_IMPL(__imp__sub_8316B4E0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r9,10
	ctx.r9.s64 = 10;
	// addi r11,r11,12712
	ctx.r11.s64 = ctx.r11.s64 + 12712;
	// li r8,0
	ctx.r8.s64 = 0;
	// addi r10,r11,-4
	ctx.r10.s64 = ctx.r11.s64 + -4;
	// mtctr r9
	ctx.ctr.u64 = ctx.r9.u64;
loc_8316B4F8:
	// stwu r8,4(r10)
	ea = 4 + ctx.r10.u32;
	PPC_STORE_U32(ea, ctx.r8.u32);
	ctx.r10.u32 = ea;
	// bdnz 0x8316b4f8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8316B4F8;
	// addi r9,r11,44
	ctx.r9.s64 = ctx.r11.s64 + 44;
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r9,44(r11)
	PPC_STORE_U32(ctx.r11.u32 + 44, ctx.r9.u32);
	// addi r8,r11,44
	ctx.r8.s64 = ctx.r11.s64 + 44;
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// stw r10,40(r11)
	PPC_STORE_U32(ctx.r11.u32 + 40, ctx.r10.u32);
	// stw r8,48(r11)
	PPC_STORE_U32(ctx.r11.u32 + 48, ctx.r8.u32);
	// stw r10,52(r11)
	PPC_STORE_U32(ctx.r11.u32 + 52, ctx.r10.u32);
	// addi r3,r9,-25408
	ctx.r3.s64 = ctx.r9.s64 + -25408;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316B528"))) PPC_WEAK_FUNC(sub_8316B528);
PPC_FUNC_IMPL(__imp__sub_8316B528) {
	PPC_FUNC_PROLOGUE();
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
	// li r10,11
	ctx.r10.s64 = 11;
	// addi r3,r11,11120
	ctx.r3.s64 = ctx.r11.s64 + 11120;
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// lwz r10,16(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,-1376(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
loc_8316B55C:
	// lwz r8,4(r8)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r8.u32 + 4);
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
	// stw r10,0(r8)
	PPC_STORE_U32(ctx.r8.u32 + 0, ctx.r10.u32);
	// lwz r10,-1376(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// lwz r5,16(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// lwz r8,10056(r7)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r7.u32 + 10056);
	// addi r6,r8,1
	ctx.r6.s64 = ctx.r8.s64 + 1;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stw r6,10056(r7)
	PPC_STORE_U32(ctx.r7.u32 + 10056, ctx.r6.u32);
	// add r8,r11,r5
	ctx.r8.u64 = ctx.r11.u64 + ctx.r5.u64;
	// stw r10,-1376(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1376, ctx.r10.u32);
	// bdnz 0x8316b55c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8316B55C;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316B590;
	sub_82D2B5C0(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-22680
	ctx.r3.s64 = ctx.r11.s64 + -22680;
	// bl 0x82ae4088
	ctx.lr = 0x8316B59C;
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

__attribute__((alias("__imp__sub_8316B5AC"))) PPC_WEAK_FUNC(sub_8316B5AC);
PPC_FUNC_IMPL(__imp__sub_8316B5AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316B5B0"))) PPC_WEAK_FUNC(sub_8316B5B0);
PPC_FUNC_IMPL(__imp__sub_8316B5B0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,36
	ctx.r7.s64 = ctx.r11.s64 + 36;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,11200
	ctx.r4.s64 = ctx.r5.s64 + 11200;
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
	ctx.lr = 0x8316B648;
	sub_82D2B5C0(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-22664
	ctx.r3.s64 = ctx.r8.s64 + -22664;
	// bl 0x82ae4088
	ctx.lr = 0x8316B654;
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

__attribute__((alias("__imp__sub_8316B664"))) PPC_WEAK_FUNC(sub_8316B664);
PPC_FUNC_IMPL(__imp__sub_8316B664) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316B668"))) PPC_WEAK_FUNC(sub_8316B668);
PPC_FUNC_IMPL(__imp__sub_8316B668) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,11280
	ctx.r3.s64 = ctx.r11.s64 + 11280;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316B680;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22648
	ctx.r3.s64 = ctx.r10.s64 + -22648;
	// bl 0x82ae4088
	ctx.lr = 0x8316B68C;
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

__attribute__((alias("__imp__sub_8316B69C"))) PPC_WEAK_FUNC(sub_8316B69C);
PPC_FUNC_IMPL(__imp__sub_8316B69C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316B6A0"))) PPC_WEAK_FUNC(sub_8316B6A0);
PPC_FUNC_IMPL(__imp__sub_8316B6A0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,204
	ctx.r8.s64 = ctx.r11.s64 + 204;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,11360
	ctx.r3.s64 = ctx.r6.s64 + 11360;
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
	ctx.lr = 0x8316B6EC;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22632
	ctx.r3.s64 = ctx.r5.s64 + -22632;
	// bl 0x82ae4088
	ctx.lr = 0x8316B6F8;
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

__attribute__((alias("__imp__sub_8316B708"))) PPC_WEAK_FUNC(sub_8316B708);
PPC_FUNC_IMPL(__imp__sub_8316B708) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,11440
	ctx.r3.s64 = ctx.r11.s64 + 11440;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316B720;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22616
	ctx.r3.s64 = ctx.r10.s64 + -22616;
	// bl 0x82ae4088
	ctx.lr = 0x8316B72C;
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

__attribute__((alias("__imp__sub_8316B73C"))) PPC_WEAK_FUNC(sub_8316B73C);
PPC_FUNC_IMPL(__imp__sub_8316B73C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316B740"))) PPC_WEAK_FUNC(sub_8316B740);
PPC_FUNC_IMPL(__imp__sub_8316B740) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,11520
	ctx.r3.s64 = ctx.r11.s64 + 11520;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316B758;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22600
	ctx.r3.s64 = ctx.r10.s64 + -22600;
	// bl 0x82ae4088
	ctx.lr = 0x8316B764;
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

__attribute__((alias("__imp__sub_8316B774"))) PPC_WEAK_FUNC(sub_8316B774);
PPC_FUNC_IMPL(__imp__sub_8316B774) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316B778"))) PPC_WEAK_FUNC(sub_8316B778);
PPC_FUNC_IMPL(__imp__sub_8316B778) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,11600
	ctx.r3.s64 = ctx.r11.s64 + 11600;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316B790;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22584
	ctx.r3.s64 = ctx.r10.s64 + -22584;
	// bl 0x82ae4088
	ctx.lr = 0x8316B79C;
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

__attribute__((alias("__imp__sub_8316B7AC"))) PPC_WEAK_FUNC(sub_8316B7AC);
PPC_FUNC_IMPL(__imp__sub_8316B7AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316B7B0"))) PPC_WEAK_FUNC(sub_8316B7B0);
PPC_FUNC_IMPL(__imp__sub_8316B7B0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,11680
	ctx.r3.s64 = ctx.r11.s64 + 11680;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316B7C8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22568
	ctx.r3.s64 = ctx.r10.s64 + -22568;
	// bl 0x82ae4088
	ctx.lr = 0x8316B7D4;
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

__attribute__((alias("__imp__sub_8316B7E4"))) PPC_WEAK_FUNC(sub_8316B7E4);
PPC_FUNC_IMPL(__imp__sub_8316B7E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316B7E8"))) PPC_WEAK_FUNC(sub_8316B7E8);
PPC_FUNC_IMPL(__imp__sub_8316B7E8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,11760
	ctx.r3.s64 = ctx.r11.s64 + 11760;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316B800;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22552
	ctx.r3.s64 = ctx.r10.s64 + -22552;
	// bl 0x82ae4088
	ctx.lr = 0x8316B80C;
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

__attribute__((alias("__imp__sub_8316B81C"))) PPC_WEAK_FUNC(sub_8316B81C);
PPC_FUNC_IMPL(__imp__sub_8316B81C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316B820"))) PPC_WEAK_FUNC(sub_8316B820);
PPC_FUNC_IMPL(__imp__sub_8316B820) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,216
	ctx.r7.s64 = ctx.r11.s64 + 216;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,11840
	ctx.r4.s64 = ctx.r5.s64 + 11840;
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
	ctx.lr = 0x8316B894;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-22536
	ctx.r3.s64 = ctx.r9.s64 + -22536;
	// bl 0x82ae4088
	ctx.lr = 0x8316B8A0;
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

__attribute__((alias("__imp__sub_8316B8B0"))) PPC_WEAK_FUNC(sub_8316B8B0);
PPC_FUNC_IMPL(__imp__sub_8316B8B0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,248
	ctx.r8.s64 = ctx.r11.s64 + 248;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,11920
	ctx.r3.s64 = ctx.r6.s64 + 11920;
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
	ctx.lr = 0x8316B8FC;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22520
	ctx.r3.s64 = ctx.r5.s64 + -22520;
	// bl 0x82ae4088
	ctx.lr = 0x8316B908;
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

__attribute__((alias("__imp__sub_8316B918"))) PPC_WEAK_FUNC(sub_8316B918);
PPC_FUNC_IMPL(__imp__sub_8316B918) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,260
	ctx.r7.s64 = ctx.r11.s64 + 260;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,12000
	ctx.r4.s64 = ctx.r5.s64 + 12000;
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
	ctx.lr = 0x8316B9B0;
	sub_82D2B5C0(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-22504
	ctx.r3.s64 = ctx.r8.s64 + -22504;
	// bl 0x82ae4088
	ctx.lr = 0x8316B9BC;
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

__attribute__((alias("__imp__sub_8316B9CC"))) PPC_WEAK_FUNC(sub_8316B9CC);
PPC_FUNC_IMPL(__imp__sub_8316B9CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316B9D0"))) PPC_WEAK_FUNC(sub_8316B9D0);
PPC_FUNC_IMPL(__imp__sub_8316B9D0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,12080
	ctx.r3.s64 = ctx.r11.s64 + 12080;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316B9E8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22488
	ctx.r3.s64 = ctx.r10.s64 + -22488;
	// bl 0x82ae4088
	ctx.lr = 0x8316B9F4;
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

__attribute__((alias("__imp__sub_8316BA04"))) PPC_WEAK_FUNC(sub_8316BA04);
PPC_FUNC_IMPL(__imp__sub_8316BA04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316BA08"))) PPC_WEAK_FUNC(sub_8316BA08);
PPC_FUNC_IMPL(__imp__sub_8316BA08) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,12160
	ctx.r3.s64 = ctx.r11.s64 + 12160;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316BA20;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22472
	ctx.r3.s64 = ctx.r10.s64 + -22472;
	// bl 0x82ae4088
	ctx.lr = 0x8316BA2C;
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

__attribute__((alias("__imp__sub_8316BA3C"))) PPC_WEAK_FUNC(sub_8316BA3C);
PPC_FUNC_IMPL(__imp__sub_8316BA3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316BA40"))) PPC_WEAK_FUNC(sub_8316BA40);
PPC_FUNC_IMPL(__imp__sub_8316BA40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32242
	ctx.r9.s64 = -2113011712;
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// addi r6,r11,-1936
	ctx.r6.s64 = ctx.r11.s64 + -1936;
	// addi r5,r10,15040
	ctx.r5.s64 = ctx.r10.s64 + 15040;
	// addi r4,r9,-1712
	ctx.r4.s64 = ctx.r9.s64 + -1712;
	// addi r3,r8,22464
	ctx.r3.s64 = ctx.r8.s64 + 22464;
	// addi r11,r7,12880
	ctx.r11.s64 = ctx.r7.s64 + 12880;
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

__attribute__((alias("__imp__sub_8316BA98"))) PPC_WEAK_FUNC(sub_8316BA98);
PPC_FUNC_IMPL(__imp__sub_8316BA98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32242
	ctx.r11.s64 = -2113011712;
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32242
	ctx.r9.s64 = -2113011712;
	// lis r8,-32256
	ctx.r8.s64 = -2113929216;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// addi r6,r11,-1936
	ctx.r6.s64 = ctx.r11.s64 + -1936;
	// addi r5,r10,15040
	ctx.r5.s64 = ctx.r10.s64 + 15040;
	// addi r4,r9,-1712
	ctx.r4.s64 = ctx.r9.s64 + -1712;
	// addi r3,r8,22464
	ctx.r3.s64 = ctx.r8.s64 + 22464;
	// addi r11,r7,13328
	ctx.r11.s64 = ctx.r7.s64 + 13328;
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

__attribute__((alias("__imp__sub_8316BAF0"))) PPC_WEAK_FUNC(sub_8316BAF0);
PPC_FUNC_IMPL(__imp__sub_8316BAF0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,296
	ctx.r8.s64 = ctx.r11.s64 + 296;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,12240
	ctx.r3.s64 = ctx.r6.s64 + 12240;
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
	ctx.lr = 0x8316BB3C;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22456
	ctx.r3.s64 = ctx.r5.s64 + -22456;
	// bl 0x82ae4088
	ctx.lr = 0x8316BB48;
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

__attribute__((alias("__imp__sub_8316BB58"))) PPC_WEAK_FUNC(sub_8316BB58);
PPC_FUNC_IMPL(__imp__sub_8316BB58) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,308
	ctx.r8.s64 = ctx.r11.s64 + 308;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,12320
	ctx.r3.s64 = ctx.r6.s64 + 12320;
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
	ctx.lr = 0x8316BBA4;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22440
	ctx.r3.s64 = ctx.r5.s64 + -22440;
	// bl 0x82ae4088
	ctx.lr = 0x8316BBB0;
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

__attribute__((alias("__imp__sub_8316BBC0"))) PPC_WEAK_FUNC(sub_8316BBC0);
PPC_FUNC_IMPL(__imp__sub_8316BBC0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,12400
	ctx.r3.s64 = ctx.r11.s64 + 12400;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316BBD8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22424
	ctx.r3.s64 = ctx.r10.s64 + -22424;
	// bl 0x82ae4088
	ctx.lr = 0x8316BBE4;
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

__attribute__((alias("__imp__sub_8316BBF4"))) PPC_WEAK_FUNC(sub_8316BBF4);
PPC_FUNC_IMPL(__imp__sub_8316BBF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316BBF8"))) PPC_WEAK_FUNC(sub_8316BBF8);
PPC_FUNC_IMPL(__imp__sub_8316BBF8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-24120
	ctx.r3.s64 = ctx.r11.s64 + -24120;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316BC04"))) PPC_WEAK_FUNC(sub_8316BC04);
PPC_FUNC_IMPL(__imp__sub_8316BC04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316BC08"))) PPC_WEAK_FUNC(sub_8316BC08);
PPC_FUNC_IMPL(__imp__sub_8316BC08) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r4,r11,-1012
	ctx.r4.s64 = ctx.r11.s64 + -1012;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,13292
	ctx.r3.s64 = ctx.r10.s64 + 13292;
	// bl 0x82a157d0
	ctx.lr = 0x8316BC2C;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25392
	ctx.r3.s64 = ctx.r9.s64 + -25392;
	// bl 0x82ae4088
	ctx.lr = 0x8316BC38;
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

__attribute__((alias("__imp__sub_8316BC48"))) PPC_WEAK_FUNC(sub_8316BC48);
PPC_FUNC_IMPL(__imp__sub_8316BC48) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// addi r4,r11,27468
	ctx.r4.s64 = ctx.r11.s64 + 27468;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,13108
	ctx.r3.s64 = ctx.r10.s64 + 13108;
	// bl 0x82a157d0
	ctx.lr = 0x8316BC6C;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25352
	ctx.r3.s64 = ctx.r9.s64 + -25352;
	// bl 0x82ae4088
	ctx.lr = 0x8316BC78;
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

__attribute__((alias("__imp__sub_8316BC88"))) PPC_WEAK_FUNC(sub_8316BC88);
PPC_FUNC_IMPL(__imp__sub_8316BC88) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32244
	ctx.r11.s64 = -2113142784;
	// addi r4,r11,760
	ctx.r4.s64 = ctx.r11.s64 + 760;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,13304
	ctx.r3.s64 = ctx.r10.s64 + 13304;
	// bl 0x82a157d0
	ctx.lr = 0x8316BCAC;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25312
	ctx.r3.s64 = ctx.r9.s64 + -25312;
	// bl 0x82ae4088
	ctx.lr = 0x8316BCB8;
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

__attribute__((alias("__imp__sub_8316BCC8"))) PPC_WEAK_FUNC(sub_8316BCC8);
PPC_FUNC_IMPL(__imp__sub_8316BCC8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r4,r11,-3016
	ctx.r4.s64 = ctx.r11.s64 + -3016;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,13076
	ctx.r3.s64 = ctx.r10.s64 + 13076;
	// bl 0x82a157d0
	ctx.lr = 0x8316BCEC;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25272
	ctx.r3.s64 = ctx.r9.s64 + -25272;
	// bl 0x82ae4088
	ctx.lr = 0x8316BCF8;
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

__attribute__((alias("__imp__sub_8316BD08"))) PPC_WEAK_FUNC(sub_8316BD08);
PPC_FUNC_IMPL(__imp__sub_8316BD08) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// addi r4,r11,19552
	ctx.r4.s64 = ctx.r11.s64 + 19552;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,12500
	ctx.r3.s64 = ctx.r10.s64 + 12500;
	// bl 0x82a157d0
	ctx.lr = 0x8316BD2C;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25232
	ctx.r3.s64 = ctx.r9.s64 + -25232;
	// bl 0x82ae4088
	ctx.lr = 0x8316BD38;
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

__attribute__((alias("__imp__sub_8316BD48"))) PPC_WEAK_FUNC(sub_8316BD48);
PPC_FUNC_IMPL(__imp__sub_8316BD48) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32245
	ctx.r11.s64 = -2113208320;
	// addi r4,r11,19540
	ctx.r4.s64 = ctx.r11.s64 + 19540;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,12700
	ctx.r3.s64 = ctx.r10.s64 + 12700;
	// bl 0x82a157d0
	ctx.lr = 0x8316BD6C;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25192
	ctx.r3.s64 = ctx.r9.s64 + -25192;
	// bl 0x82ae4088
	ctx.lr = 0x8316BD78;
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

__attribute__((alias("__imp__sub_8316BD88"))) PPC_WEAK_FUNC(sub_8316BD88);
PPC_FUNC_IMPL(__imp__sub_8316BD88) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r4,r11,-1004
	ctx.r4.s64 = ctx.r11.s64 + -1004;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,12688
	ctx.r3.s64 = ctx.r10.s64 + 12688;
	// bl 0x82a157d0
	ctx.lr = 0x8316BDAC;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25152
	ctx.r3.s64 = ctx.r9.s64 + -25152;
	// bl 0x82ae4088
	ctx.lr = 0x8316BDB8;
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

__attribute__((alias("__imp__sub_8316BDC8"))) PPC_WEAK_FUNC(sub_8316BDC8);
PPC_FUNC_IMPL(__imp__sub_8316BDC8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r4,r11,-984
	ctx.r4.s64 = ctx.r11.s64 + -984;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,12768
	ctx.r3.s64 = ctx.r10.s64 + 12768;
	// bl 0x82a157d0
	ctx.lr = 0x8316BDEC;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25112
	ctx.r3.s64 = ctx.r9.s64 + -25112;
	// bl 0x82ae4088
	ctx.lr = 0x8316BDF8;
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

__attribute__((alias("__imp__sub_8316BE08"))) PPC_WEAK_FUNC(sub_8316BE08);
PPC_FUNC_IMPL(__imp__sub_8316BE08) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r4,r11,-964
	ctx.r4.s64 = ctx.r11.s64 + -964;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,12528
	ctx.r3.s64 = ctx.r10.s64 + 12528;
	// bl 0x82a157d0
	ctx.lr = 0x8316BE2C;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25072
	ctx.r3.s64 = ctx.r9.s64 + -25072;
	// bl 0x82ae4088
	ctx.lr = 0x8316BE38;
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

__attribute__((alias("__imp__sub_8316BE48"))) PPC_WEAK_FUNC(sub_8316BE48);
PPC_FUNC_IMPL(__imp__sub_8316BE48) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r4,r11,-948
	ctx.r4.s64 = ctx.r11.s64 + -948;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,13096
	ctx.r3.s64 = ctx.r10.s64 + 13096;
	// bl 0x82a157d0
	ctx.lr = 0x8316BE6C;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-25032
	ctx.r3.s64 = ctx.r9.s64 + -25032;
	// bl 0x82ae4088
	ctx.lr = 0x8316BE78;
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

__attribute__((alias("__imp__sub_8316BE88"))) PPC_WEAK_FUNC(sub_8316BE88);
PPC_FUNC_IMPL(__imp__sub_8316BE88) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r4,r11,-932
	ctx.r4.s64 = ctx.r11.s64 + -932;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,12780
	ctx.r3.s64 = ctx.r10.s64 + 12780;
	// bl 0x82a157d0
	ctx.lr = 0x8316BEAC;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-24992
	ctx.r3.s64 = ctx.r9.s64 + -24992;
	// bl 0x82ae4088
	ctx.lr = 0x8316BEB8;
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

__attribute__((alias("__imp__sub_8316BEC8"))) PPC_WEAK_FUNC(sub_8316BEC8);
PPC_FUNC_IMPL(__imp__sub_8316BEC8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r4,r11,-904
	ctx.r4.s64 = ctx.r11.s64 + -904;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,12864
	ctx.r3.s64 = ctx.r10.s64 + 12864;
	// bl 0x82a157d0
	ctx.lr = 0x8316BEEC;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-24952
	ctx.r3.s64 = ctx.r9.s64 + -24952;
	// bl 0x82ae4088
	ctx.lr = 0x8316BEF8;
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

__attribute__((alias("__imp__sub_8316BF08"))) PPC_WEAK_FUNC(sub_8316BF08);
PPC_FUNC_IMPL(__imp__sub_8316BF08) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// li r5,0
	ctx.r5.s64 = 0;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r4,r11,-896
	ctx.r4.s64 = ctx.r11.s64 + -896;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r3,r10,12456
	ctx.r3.s64 = ctx.r10.s64 + 12456;
	// bl 0x82a157d0
	ctx.lr = 0x8316BF2C;
	sub_82A157D0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-24912
	ctx.r3.s64 = ctx.r9.s64 + -24912;
	// bl 0x82ae4088
	ctx.lr = 0x8316BF38;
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

__attribute__((alias("__imp__sub_8316BF48"))) PPC_WEAK_FUNC(sub_8316BF48);
PPC_FUNC_IMPL(__imp__sub_8316BF48) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,340
	ctx.r7.s64 = ctx.r11.s64 + 340;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,12496
	ctx.r4.s64 = ctx.r5.s64 + 12496;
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
	ctx.lr = 0x8316BFBC;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-22408
	ctx.r3.s64 = ctx.r9.s64 + -22408;
	// bl 0x82ae4088
	ctx.lr = 0x8316BFC8;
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

__attribute__((alias("__imp__sub_8316BFD8"))) PPC_WEAK_FUNC(sub_8316BFD8);
PPC_FUNC_IMPL(__imp__sub_8316BFD8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,376
	ctx.r7.s64 = ctx.r11.s64 + 376;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,12576
	ctx.r4.s64 = ctx.r5.s64 + 12576;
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
	// lwz r4,64(r9)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r9.u32 + 64);
	// stw r11,0(r4)
	PPC_STORE_U32(ctx.r4.u32 + 0, ctx.r11.u32);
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
	ctx.lr = 0x8316C0DC;
	sub_82D2B5C0(ctx, base);
	// lis r3,-31976
	ctx.r3.s64 = -2095579136;
	// addi r3,r3,-22392
	ctx.r3.s64 = ctx.r3.s64 + -22392;
	// bl 0x82ae4088
	ctx.lr = 0x8316C0E8;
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

__attribute__((alias("__imp__sub_8316C0F8"))) PPC_WEAK_FUNC(sub_8316C0F8);
PPC_FUNC_IMPL(__imp__sub_8316C0F8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,12656
	ctx.r3.s64 = ctx.r11.s64 + 12656;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316C110;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22376
	ctx.r3.s64 = ctx.r10.s64 + -22376;
	// bl 0x82ae4088
	ctx.lr = 0x8316C11C;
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

__attribute__((alias("__imp__sub_8316C12C"))) PPC_WEAK_FUNC(sub_8316C12C);
PPC_FUNC_IMPL(__imp__sub_8316C12C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316C130"))) PPC_WEAK_FUNC(sub_8316C130);
PPC_FUNC_IMPL(__imp__sub_8316C130) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,12736
	ctx.r3.s64 = ctx.r11.s64 + 12736;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316C148;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22360
	ctx.r3.s64 = ctx.r10.s64 + -22360;
	// bl 0x82ae4088
	ctx.lr = 0x8316C154;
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

__attribute__((alias("__imp__sub_8316C164"))) PPC_WEAK_FUNC(sub_8316C164);
PPC_FUNC_IMPL(__imp__sub_8316C164) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316C168"))) PPC_WEAK_FUNC(sub_8316C168);
PPC_FUNC_IMPL(__imp__sub_8316C168) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,448
	ctx.r7.s64 = ctx.r11.s64 + 448;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,12816
	ctx.r4.s64 = ctx.r5.s64 + 12816;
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
	ctx.lr = 0x8316C224;
	sub_82D2B5C0(ctx, base);
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-22344
	ctx.r3.s64 = ctx.r6.s64 + -22344;
	// bl 0x82ae4088
	ctx.lr = 0x8316C230;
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

__attribute__((alias("__imp__sub_8316C240"))) PPC_WEAK_FUNC(sub_8316C240);
PPC_FUNC_IMPL(__imp__sub_8316C240) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,364
	ctx.r8.s64 = ctx.r11.s64 + 364;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,12896
	ctx.r3.s64 = ctx.r6.s64 + 12896;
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
	ctx.lr = 0x8316C28C;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22328
	ctx.r3.s64 = ctx.r5.s64 + -22328;
	// bl 0x82ae4088
	ctx.lr = 0x8316C298;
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

__attribute__((alias("__imp__sub_8316C2A8"))) PPC_WEAK_FUNC(sub_8316C2A8);
PPC_FUNC_IMPL(__imp__sub_8316C2A8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,496
	ctx.r8.s64 = ctx.r11.s64 + 496;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,12976
	ctx.r3.s64 = ctx.r6.s64 + 12976;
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
	ctx.lr = 0x8316C2F4;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22312
	ctx.r3.s64 = ctx.r5.s64 + -22312;
	// bl 0x82ae4088
	ctx.lr = 0x8316C300;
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

__attribute__((alias("__imp__sub_8316C310"))) PPC_WEAK_FUNC(sub_8316C310);
PPC_FUNC_IMPL(__imp__sub_8316C310) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,508
	ctx.r7.s64 = ctx.r11.s64 + 508;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,13056
	ctx.r4.s64 = ctx.r5.s64 + 13056;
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
	ctx.lr = 0x8316C384;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-22296
	ctx.r3.s64 = ctx.r9.s64 + -22296;
	// bl 0x82ae4088
	ctx.lr = 0x8316C390;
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

__attribute__((alias("__imp__sub_8316C3A0"))) PPC_WEAK_FUNC(sub_8316C3A0);
PPC_FUNC_IMPL(__imp__sub_8316C3A0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,532
	ctx.r7.s64 = ctx.r11.s64 + 532;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,13136
	ctx.r4.s64 = ctx.r5.s64 + 13136;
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
	ctx.lr = 0x8316C414;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-22280
	ctx.r3.s64 = ctx.r9.s64 + -22280;
	// bl 0x82ae4088
	ctx.lr = 0x8316C420;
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

__attribute__((alias("__imp__sub_8316C430"))) PPC_WEAK_FUNC(sub_8316C430);
PPC_FUNC_IMPL(__imp__sub_8316C430) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,556
	ctx.r8.s64 = ctx.r11.s64 + 556;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,13216
	ctx.r3.s64 = ctx.r6.s64 + 13216;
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
	ctx.lr = 0x8316C47C;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22264
	ctx.r3.s64 = ctx.r5.s64 + -22264;
	// bl 0x82ae4088
	ctx.lr = 0x8316C488;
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

__attribute__((alias("__imp__sub_8316C498"))) PPC_WEAK_FUNC(sub_8316C498);
PPC_FUNC_IMPL(__imp__sub_8316C498) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,568
	ctx.r7.s64 = ctx.r11.s64 + 568;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,13296
	ctx.r4.s64 = ctx.r5.s64 + 13296;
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
	ctx.lr = 0x8316C50C;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-22248
	ctx.r3.s64 = ctx.r9.s64 + -22248;
	// bl 0x82ae4088
	ctx.lr = 0x8316C518;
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

__attribute__((alias("__imp__sub_8316C528"))) PPC_WEAK_FUNC(sub_8316C528);
PPC_FUNC_IMPL(__imp__sub_8316C528) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,592
	ctx.r8.s64 = ctx.r11.s64 + 592;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,13376
	ctx.r3.s64 = ctx.r6.s64 + 13376;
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
	ctx.lr = 0x8316C574;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22232
	ctx.r3.s64 = ctx.r5.s64 + -22232;
	// bl 0x82ae4088
	ctx.lr = 0x8316C580;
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

__attribute__((alias("__imp__sub_8316C590"))) PPC_WEAK_FUNC(sub_8316C590);
PPC_FUNC_IMPL(__imp__sub_8316C590) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,604
	ctx.r7.s64 = ctx.r11.s64 + 604;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,13456
	ctx.r4.s64 = ctx.r5.s64 + 13456;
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
	ctx.lr = 0x8316C628;
	sub_82D2B5C0(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-22216
	ctx.r3.s64 = ctx.r8.s64 + -22216;
	// bl 0x82ae4088
	ctx.lr = 0x8316C634;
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

__attribute__((alias("__imp__sub_8316C644"))) PPC_WEAK_FUNC(sub_8316C644);
PPC_FUNC_IMPL(__imp__sub_8316C644) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316C648"))) PPC_WEAK_FUNC(sub_8316C648);
PPC_FUNC_IMPL(__imp__sub_8316C648) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,13536
	ctx.r3.s64 = ctx.r11.s64 + 13536;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316C660;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22200
	ctx.r3.s64 = ctx.r10.s64 + -22200;
	// bl 0x82ae4088
	ctx.lr = 0x8316C66C;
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

__attribute__((alias("__imp__sub_8316C67C"))) PPC_WEAK_FUNC(sub_8316C67C);
PPC_FUNC_IMPL(__imp__sub_8316C67C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316C680"))) PPC_WEAK_FUNC(sub_8316C680);
PPC_FUNC_IMPL(__imp__sub_8316C680) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,688
	ctx.r7.s64 = ctx.r11.s64 + 688;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,13616
	ctx.r4.s64 = ctx.r5.s64 + 13616;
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
	// lwz r4,64(r9)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r9.u32 + 64);
	// stw r11,0(r4)
	PPC_STORE_U32(ctx.r4.u32 + 0, ctx.r11.u32);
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
	ctx.lr = 0x8316C784;
	sub_82D2B5C0(ctx, base);
	// lis r3,-31976
	ctx.r3.s64 = -2095579136;
	// addi r3,r3,-22184
	ctx.r3.s64 = ctx.r3.s64 + -22184;
	// bl 0x82ae4088
	ctx.lr = 0x8316C790;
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

__attribute__((alias("__imp__sub_8316C7A0"))) PPC_WEAK_FUNC(sub_8316C7A0);
PPC_FUNC_IMPL(__imp__sub_8316C7A0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,760
	ctx.r8.s64 = ctx.r11.s64 + 760;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,13696
	ctx.r3.s64 = ctx.r6.s64 + 13696;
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
	ctx.lr = 0x8316C7EC;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22168
	ctx.r3.s64 = ctx.r5.s64 + -22168;
	// bl 0x82ae4088
	ctx.lr = 0x8316C7F8;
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

__attribute__((alias("__imp__sub_8316C808"))) PPC_WEAK_FUNC(sub_8316C808);
PPC_FUNC_IMPL(__imp__sub_8316C808) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,13776
	ctx.r3.s64 = ctx.r11.s64 + 13776;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316C820;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22152
	ctx.r3.s64 = ctx.r10.s64 + -22152;
	// bl 0x82ae4088
	ctx.lr = 0x8316C82C;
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

__attribute__((alias("__imp__sub_8316C83C"))) PPC_WEAK_FUNC(sub_8316C83C);
PPC_FUNC_IMPL(__imp__sub_8316C83C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316C840"))) PPC_WEAK_FUNC(sub_8316C840);
PPC_FUNC_IMPL(__imp__sub_8316C840) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,13856
	ctx.r3.s64 = ctx.r11.s64 + 13856;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316C858;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22136
	ctx.r3.s64 = ctx.r10.s64 + -22136;
	// bl 0x82ae4088
	ctx.lr = 0x8316C864;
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

__attribute__((alias("__imp__sub_8316C874"))) PPC_WEAK_FUNC(sub_8316C874);
PPC_FUNC_IMPL(__imp__sub_8316C874) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316C878"))) PPC_WEAK_FUNC(sub_8316C878);
PPC_FUNC_IMPL(__imp__sub_8316C878) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,13936
	ctx.r3.s64 = ctx.r11.s64 + 13936;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316C890;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-22120
	ctx.r3.s64 = ctx.r10.s64 + -22120;
	// bl 0x82ae4088
	ctx.lr = 0x8316C89C;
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

__attribute__((alias("__imp__sub_8316C8AC"))) PPC_WEAK_FUNC(sub_8316C8AC);
PPC_FUNC_IMPL(__imp__sub_8316C8AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316C8B0"))) PPC_WEAK_FUNC(sub_8316C8B0);
PPC_FUNC_IMPL(__imp__sub_8316C8B0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,772
	ctx.r8.s64 = ctx.r11.s64 + 772;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,14016
	ctx.r3.s64 = ctx.r6.s64 + 14016;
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
	ctx.lr = 0x8316C8FC;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-22104
	ctx.r3.s64 = ctx.r5.s64 + -22104;
	// bl 0x82ae4088
	ctx.lr = 0x8316C908;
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

__attribute__((alias("__imp__sub_8316C918"))) PPC_WEAK_FUNC(sub_8316C918);
PPC_FUNC_IMPL(__imp__sub_8316C918) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,784
	ctx.r7.s64 = ctx.r11.s64 + 784;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,14096
	ctx.r4.s64 = ctx.r5.s64 + 14096;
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
	ctx.lr = 0x8316C98C;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-22088
	ctx.r3.s64 = ctx.r9.s64 + -22088;
	// bl 0x82ae4088
	ctx.lr = 0x8316C998;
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

__attribute__((alias("__imp__sub_8316C9A8"))) PPC_WEAK_FUNC(sub_8316C9A8);
PPC_FUNC_IMPL(__imp__sub_8316C9A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// addi r9,r1,-32
	ctx.r9.s64 = ctx.r1.s64 + -32;
	// addi r10,r1,-48
	ctx.r10.s64 = ctx.r1.s64 + -48;
	// addi r8,r1,-16
	ctx.r8.s64 = ctx.r1.s64 + -16;
	// addi r7,r1,-16
	ctx.r7.s64 = ctx.r1.s64 + -16;
	// lfs f0,9884(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// stfs f0,-32(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -32, temp.u32);
	// li r5,16
	ctx.r5.s64 = 16;
	// lvx128 v61,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r4,r6,12800
	ctx.r4.s64 = ctx.r6.s64 + 12800;
	// stfs f0,-48(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -48, temp.u32);
	// li r3,32
	ctx.r3.s64 = 32;
	// lvx128 v62,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// li r11,48
	ctx.r11.s64 = 48;
	// stfs f0,-16(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -16, temp.u32);
	// lvx128 v60,r0,r8
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stfs f0,-16(r1)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r1.u32 + -16, temp.u32);
	// lvx128 v59,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// vspltw128 v63,v59,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v59.u32), 0xFF));
	// stvx128 v63,r0,r4
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// vspltw128 v63,v61,0
	simde_mm_store_si128((simde__m128i*)ctx.v63.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v61.u32), 0xFF));
	// vspltw128 v62,v62,0
	simde_mm_store_si128((simde__m128i*)ctx.v62.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v62.u32), 0xFF));
	// vspltw128 v61,v60,0
	simde_mm_store_si128((simde__m128i*)ctx.v61.u32, simde_mm_shuffle_epi32(simde_mm_load_si128((simde__m128i*)ctx.v60.u32), 0xFF));
	// stvx128 v63,r4,r3
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r3.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v62,r4,r5
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r5.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v62.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v61,r4,r11
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r4.u32 + ctx.r11.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v61.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316CA18"))) PPC_WEAK_FUNC(sub_8316CA18);
PPC_FUNC_IMPL(__imp__sub_8316CA18) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,832
	ctx.r7.s64 = ctx.r11.s64 + 832;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,14176
	ctx.r4.s64 = ctx.r5.s64 + 14176;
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
	// lwz r4,64(r9)
	ctx.r4.u64 = PPC_LOAD_U32(ctx.r9.u32 + 64);
	// stw r11,0(r4)
	PPC_STORE_U32(ctx.r4.u32 + 0, ctx.r11.u32);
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
	ctx.lr = 0x8316CB1C;
	sub_82D2B5C0(ctx, base);
	// lis r3,-31976
	ctx.r3.s64 = -2095579136;
	// addi r3,r3,-22072
	ctx.r3.s64 = ctx.r3.s64 + -22072;
	// bl 0x82ae4088
	ctx.lr = 0x8316CB28;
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

__attribute__((alias("__imp__sub_8316CB38"))) PPC_WEAK_FUNC(sub_8316CB38);
PPC_FUNC_IMPL(__imp__sub_8316CB38) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,904
	ctx.r7.s64 = ctx.r11.s64 + 904;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,14256
	ctx.r4.s64 = ctx.r5.s64 + 14256;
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
	ctx.lr = 0x8316CBAC;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-22056
	ctx.r3.s64 = ctx.r9.s64 + -22056;
	// bl 0x82ae4088
	ctx.lr = 0x8316CBB8;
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

__attribute__((alias("__imp__sub_8316CBC8"))) PPC_WEAK_FUNC(sub_8316CBC8);
PPC_FUNC_IMPL(__imp__sub_8316CBC8) {
	PPC_FUNC_PROLOGUE();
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
	// li r10,54
	ctx.r10.s64 = 54;
	// addi r3,r11,14336
	ctx.r3.s64 = ctx.r11.s64 + 14336;
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// lwz r10,16(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,-1376(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
loc_8316CBFC:
	// lwz r8,4(r8)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r8.u32 + 4);
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
	// stw r10,0(r8)
	PPC_STORE_U32(ctx.r8.u32 + 0, ctx.r10.u32);
	// lwz r10,-1376(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// lwz r5,16(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// lwz r8,10056(r7)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r7.u32 + 10056);
	// addi r6,r8,1
	ctx.r6.s64 = ctx.r8.s64 + 1;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stw r6,10056(r7)
	PPC_STORE_U32(ctx.r7.u32 + 10056, ctx.r6.u32);
	// add r8,r11,r5
	ctx.r8.u64 = ctx.r11.u64 + ctx.r5.u64;
	// stw r10,-1376(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1376, ctx.r10.u32);
	// bdnz 0x8316cbfc
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8316CBFC;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316CC30;
	sub_82D2B5C0(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-22040
	ctx.r3.s64 = ctx.r11.s64 + -22040;
	// bl 0x82ae4088
	ctx.lr = 0x8316CC3C;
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

__attribute__((alias("__imp__sub_8316CC4C"))) PPC_WEAK_FUNC(sub_8316CC4C);
PPC_FUNC_IMPL(__imp__sub_8316CC4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316CC50"))) PPC_WEAK_FUNC(sub_8316CC50);
PPC_FUNC_IMPL(__imp__sub_8316CC50) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,1992
	ctx.r7.s64 = ctx.r11.s64 + 1992;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,14416
	ctx.r4.s64 = ctx.r5.s64 + 14416;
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
	ctx.lr = 0x8316CD0C;
	sub_82D2B5C0(ctx, base);
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-22024
	ctx.r3.s64 = ctx.r6.s64 + -22024;
	// bl 0x82ae4088
	ctx.lr = 0x8316CD18;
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

__attribute__((alias("__imp__sub_8316CD28"))) PPC_WEAK_FUNC(sub_8316CD28);
PPC_FUNC_IMPL(__imp__sub_8316CD28) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,2040
	ctx.r7.s64 = ctx.r11.s64 + 2040;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,14496
	ctx.r4.s64 = ctx.r5.s64 + 14496;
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
	ctx.lr = 0x8316CE50;
	sub_82D2B5C0(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-22008
	ctx.r3.s64 = ctx.r8.s64 + -22008;
	// bl 0x82ae4088
	ctx.lr = 0x8316CE5C;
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

__attribute__((alias("__imp__sub_8316CE6C"))) PPC_WEAK_FUNC(sub_8316CE6C);
PPC_FUNC_IMPL(__imp__sub_8316CE6C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316CE70"))) PPC_WEAK_FUNC(sub_8316CE70);
PPC_FUNC_IMPL(__imp__sub_8316CE70) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,2124
	ctx.r7.s64 = ctx.r11.s64 + 2124;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,14576
	ctx.r4.s64 = ctx.r5.s64 + 14576;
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
	ctx.lr = 0x8316CF08;
	sub_82D2B5C0(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-21992
	ctx.r3.s64 = ctx.r8.s64 + -21992;
	// bl 0x82ae4088
	ctx.lr = 0x8316CF14;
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

__attribute__((alias("__imp__sub_8316CF24"))) PPC_WEAK_FUNC(sub_8316CF24);
PPC_FUNC_IMPL(__imp__sub_8316CF24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316CF28"))) PPC_WEAK_FUNC(sub_8316CF28);
PPC_FUNC_IMPL(__imp__sub_8316CF28) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r6,r8,13120
	ctx.r6.s64 = ctx.r8.s64 + 13120;
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,13120(r8)
	PPC_STORE_U32(ctx.r8.u32 + 13120, ctx.r11.u32);
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// sth r10,6(r6)
	PPC_STORE_U16(ctx.r6.u32 + 6, ctx.r10.u16);
	// sth r9,4(r6)
	PPC_STORE_U16(ctx.r6.u32 + 4, ctx.r9.u16);
	// stw r8,8(r6)
	PPC_STORE_U32(ctx.r6.u32 + 8, ctx.r8.u32);
	// sth r11,14(r6)
	PPC_STORE_U16(ctx.r6.u32 + 14, ctx.r11.u16);
	// sth r7,12(r6)
	PPC_STORE_U16(ctx.r6.u32 + 12, ctx.r7.u16);
	// stw r10,16(r6)
	PPC_STORE_U32(ctx.r6.u32 + 16, ctx.r10.u32);
	// sth r9,22(r6)
	PPC_STORE_U16(ctx.r6.u32 + 22, ctx.r9.u16);
	// sth r8,20(r6)
	PPC_STORE_U16(ctx.r6.u32 + 20, ctx.r8.u16);
	// stw r11,24(r6)
	PPC_STORE_U32(ctx.r6.u32 + 24, ctx.r11.u32);
	// sth r7,30(r6)
	PPC_STORE_U16(ctx.r6.u32 + 30, ctx.r7.u16);
	// sth r10,28(r6)
	PPC_STORE_U16(ctx.r6.u32 + 28, ctx.r10.u16);
	// stw r9,32(r6)
	PPC_STORE_U32(ctx.r6.u32 + 32, ctx.r9.u32);
	// sth r8,38(r6)
	PPC_STORE_U16(ctx.r6.u32 + 38, ctx.r8.u16);
	// sth r11,36(r6)
	PPC_STORE_U16(ctx.r6.u32 + 36, ctx.r11.u16);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316CF84"))) PPC_WEAK_FUNC(sub_8316CF84);
PPC_FUNC_IMPL(__imp__sub_8316CF84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316CF88"))) PPC_WEAK_FUNC(sub_8316CF88);
PPC_FUNC_IMPL(__imp__sub_8316CF88) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,2160
	ctx.r7.s64 = ctx.r11.s64 + 2160;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,14656
	ctx.r4.s64 = ctx.r5.s64 + 14656;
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
	ctx.lr = 0x8316D0B0;
	sub_82D2B5C0(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-21976
	ctx.r3.s64 = ctx.r8.s64 + -21976;
	// bl 0x82ae4088
	ctx.lr = 0x8316D0BC;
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

__attribute__((alias("__imp__sub_8316D0CC"))) PPC_WEAK_FUNC(sub_8316D0CC);
PPC_FUNC_IMPL(__imp__sub_8316D0CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D0D0"))) PPC_WEAK_FUNC(sub_8316D0D0);
PPC_FUNC_IMPL(__imp__sub_8316D0D0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,14736
	ctx.r3.s64 = ctx.r11.s64 + 14736;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316D0E8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21960
	ctx.r3.s64 = ctx.r10.s64 + -21960;
	// bl 0x82ae4088
	ctx.lr = 0x8316D0F4;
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

__attribute__((alias("__imp__sub_8316D104"))) PPC_WEAK_FUNC(sub_8316D104);
PPC_FUNC_IMPL(__imp__sub_8316D104) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D108"))) PPC_WEAK_FUNC(sub_8316D108);
PPC_FUNC_IMPL(__imp__sub_8316D108) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,2244
	ctx.r7.s64 = ctx.r11.s64 + 2244;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,14816
	ctx.r4.s64 = ctx.r5.s64 + 14816;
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
	ctx.lr = 0x8316D1A0;
	sub_82D2B5C0(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-21944
	ctx.r3.s64 = ctx.r8.s64 + -21944;
	// bl 0x82ae4088
	ctx.lr = 0x8316D1AC;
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

__attribute__((alias("__imp__sub_8316D1BC"))) PPC_WEAK_FUNC(sub_8316D1BC);
PPC_FUNC_IMPL(__imp__sub_8316D1BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D1C0"))) PPC_WEAK_FUNC(sub_8316D1C0);
PPC_FUNC_IMPL(__imp__sub_8316D1C0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,2280
	ctx.r8.s64 = ctx.r11.s64 + 2280;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,14896
	ctx.r3.s64 = ctx.r6.s64 + 14896;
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
	ctx.lr = 0x8316D20C;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-21928
	ctx.r3.s64 = ctx.r5.s64 + -21928;
	// bl 0x82ae4088
	ctx.lr = 0x8316D218;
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

__attribute__((alias("__imp__sub_8316D228"))) PPC_WEAK_FUNC(sub_8316D228);
PPC_FUNC_IMPL(__imp__sub_8316D228) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,14976
	ctx.r6.s64 = ctx.r8.s64 + 14976;
	// addi r3,r7,-24720
	ctx.r3.s64 = ctx.r7.s64 + -24720;
	// lwz r11,12340(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12340);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,12340(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12340, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316D250"))) PPC_WEAK_FUNC(sub_8316D250);
PPC_FUNC_IMPL(__imp__sub_8316D250) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,14984
	ctx.r6.s64 = ctx.r8.s64 + 14984;
	// addi r3,r7,-24648
	ctx.r3.s64 = ctx.r7.s64 + -24648;
	// lwz r11,12340(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12340);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,12340(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12340, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316D278"))) PPC_WEAK_FUNC(sub_8316D278);
PPC_FUNC_IMPL(__imp__sub_8316D278) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,14992
	ctx.r6.s64 = ctx.r8.s64 + 14992;
	// addi r3,r7,-24576
	ctx.r3.s64 = ctx.r7.s64 + -24576;
	// lwz r11,12340(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12340);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,12340(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12340, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316D2A0"))) PPC_WEAK_FUNC(sub_8316D2A0);
PPC_FUNC_IMPL(__imp__sub_8316D2A0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r6,r8,15000
	ctx.r6.s64 = ctx.r8.s64 + 15000;
	// addi r3,r7,-24504
	ctx.r3.s64 = ctx.r7.s64 + -24504;
	// lwz r11,12340(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12340);
	// mr r10,r6
	ctx.r10.u64 = ctx.r6.u64;
	// stw r6,12340(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12340, ctx.r6.u32);
	// stw r11,4(r6)
	PPC_STORE_U32(ctx.r6.u32 + 4, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316D2C8"))) PPC_WEAK_FUNC(sub_8316D2C8);
PPC_FUNC_IMPL(__imp__sub_8316D2C8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,2292
	ctx.r7.s64 = ctx.r11.s64 + 2292;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,15008
	ctx.r4.s64 = ctx.r5.s64 + 15008;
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
	ctx.lr = 0x8316D360;
	sub_82D2B5C0(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-21912
	ctx.r3.s64 = ctx.r8.s64 + -21912;
	// bl 0x82ae4088
	ctx.lr = 0x8316D36C;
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

__attribute__((alias("__imp__sub_8316D37C"))) PPC_WEAK_FUNC(sub_8316D37C);
PPC_FUNC_IMPL(__imp__sub_8316D37C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D380"))) PPC_WEAK_FUNC(sub_8316D380);
PPC_FUNC_IMPL(__imp__sub_8316D380) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,2328
	ctx.r8.s64 = ctx.r11.s64 + 2328;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,15088
	ctx.r3.s64 = ctx.r6.s64 + 15088;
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
	ctx.lr = 0x8316D3CC;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-21896
	ctx.r3.s64 = ctx.r5.s64 + -21896;
	// bl 0x82ae4088
	ctx.lr = 0x8316D3D8;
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

__attribute__((alias("__imp__sub_8316D3E8"))) PPC_WEAK_FUNC(sub_8316D3E8);
PPC_FUNC_IMPL(__imp__sub_8316D3E8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,2340
	ctx.r8.s64 = ctx.r11.s64 + 2340;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,15168
	ctx.r3.s64 = ctx.r6.s64 + 15168;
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
	ctx.lr = 0x8316D434;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-21880
	ctx.r3.s64 = ctx.r5.s64 + -21880;
	// bl 0x82ae4088
	ctx.lr = 0x8316D440;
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

__attribute__((alias("__imp__sub_8316D450"))) PPC_WEAK_FUNC(sub_8316D450);
PPC_FUNC_IMPL(__imp__sub_8316D450) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,15248
	ctx.r3.s64 = ctx.r11.s64 + 15248;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316D468;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21864
	ctx.r3.s64 = ctx.r10.s64 + -21864;
	// bl 0x82ae4088
	ctx.lr = 0x8316D474;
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

__attribute__((alias("__imp__sub_8316D484"))) PPC_WEAK_FUNC(sub_8316D484);
PPC_FUNC_IMPL(__imp__sub_8316D484) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D488"))) PPC_WEAK_FUNC(sub_8316D488);
PPC_FUNC_IMPL(__imp__sub_8316D488) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,2352
	ctx.r8.s64 = ctx.r11.s64 + 2352;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,15328
	ctx.r3.s64 = ctx.r6.s64 + 15328;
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
	ctx.lr = 0x8316D4D4;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-21848
	ctx.r3.s64 = ctx.r5.s64 + -21848;
	// bl 0x82ae4088
	ctx.lr = 0x8316D4E0;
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

__attribute__((alias("__imp__sub_8316D4F0"))) PPC_WEAK_FUNC(sub_8316D4F0);
PPC_FUNC_IMPL(__imp__sub_8316D4F0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,15408
	ctx.r3.s64 = ctx.r11.s64 + 15408;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316D508;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21832
	ctx.r3.s64 = ctx.r10.s64 + -21832;
	// bl 0x82ae4088
	ctx.lr = 0x8316D514;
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

__attribute__((alias("__imp__sub_8316D524"))) PPC_WEAK_FUNC(sub_8316D524);
PPC_FUNC_IMPL(__imp__sub_8316D524) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D528"))) PPC_WEAK_FUNC(sub_8316D528);
PPC_FUNC_IMPL(__imp__sub_8316D528) {
	PPC_FUNC_PROLOGUE();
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
	// li r10,24
	ctx.r10.s64 = 24;
	// addi r3,r11,15488
	ctx.r3.s64 = ctx.r11.s64 + 15488;
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// li r11,0
	ctx.r11.s64 = 0;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// lwz r10,16(r3)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// add r8,r11,r10
	ctx.r8.u64 = ctx.r11.u64 + ctx.r10.u64;
	// lwz r10,-1376(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
loc_8316D55C:
	// lwz r8,4(r8)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r8.u32 + 4);
	// addi r11,r11,12
	ctx.r11.s64 = ctx.r11.s64 + 12;
	// stw r10,0(r8)
	PPC_STORE_U32(ctx.r8.u32 + 0, ctx.r10.u32);
	// lwz r10,-1376(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// lwz r5,16(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 16);
	// lwz r8,10056(r7)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r7.u32 + 10056);
	// addi r6,r8,1
	ctx.r6.s64 = ctx.r8.s64 + 1;
	// addi r10,r10,1
	ctx.r10.s64 = ctx.r10.s64 + 1;
	// stw r6,10056(r7)
	PPC_STORE_U32(ctx.r7.u32 + 10056, ctx.r6.u32);
	// add r8,r11,r5
	ctx.r8.u64 = ctx.r11.u64 + ctx.r5.u64;
	// stw r10,-1376(r9)
	PPC_STORE_U32(ctx.r9.u32 + -1376, ctx.r10.u32);
	// bdnz 0x8316d55c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8316D55C;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316D590;
	sub_82D2B5C0(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-21816
	ctx.r3.s64 = ctx.r11.s64 + -21816;
	// bl 0x82ae4088
	ctx.lr = 0x8316D59C;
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

__attribute__((alias("__imp__sub_8316D5AC"))) PPC_WEAK_FUNC(sub_8316D5AC);
PPC_FUNC_IMPL(__imp__sub_8316D5AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D5B0"))) PPC_WEAK_FUNC(sub_8316D5B0);
PPC_FUNC_IMPL(__imp__sub_8316D5B0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,15568
	ctx.r3.s64 = ctx.r11.s64 + 15568;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316D5C8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21800
	ctx.r3.s64 = ctx.r10.s64 + -21800;
	// bl 0x82ae4088
	ctx.lr = 0x8316D5D4;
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

__attribute__((alias("__imp__sub_8316D5E4"))) PPC_WEAK_FUNC(sub_8316D5E4);
PPC_FUNC_IMPL(__imp__sub_8316D5E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D5E8"))) PPC_WEAK_FUNC(sub_8316D5E8);
PPC_FUNC_IMPL(__imp__sub_8316D5E8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,15648
	ctx.r3.s64 = ctx.r11.s64 + 15648;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316D600;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21784
	ctx.r3.s64 = ctx.r10.s64 + -21784;
	// bl 0x82ae4088
	ctx.lr = 0x8316D60C;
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

__attribute__((alias("__imp__sub_8316D61C"))) PPC_WEAK_FUNC(sub_8316D61C);
PPC_FUNC_IMPL(__imp__sub_8316D61C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D620"))) PPC_WEAK_FUNC(sub_8316D620);
PPC_FUNC_IMPL(__imp__sub_8316D620) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,2656
	ctx.r7.s64 = ctx.r11.s64 + 2656;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,15728
	ctx.r4.s64 = ctx.r5.s64 + 15728;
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
	ctx.lr = 0x8316D694;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-21768
	ctx.r3.s64 = ctx.r9.s64 + -21768;
	// bl 0x82ae4088
	ctx.lr = 0x8316D6A0;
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

__attribute__((alias("__imp__sub_8316D6B0"))) PPC_WEAK_FUNC(sub_8316D6B0);
PPC_FUNC_IMPL(__imp__sub_8316D6B0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,15808
	ctx.r3.s64 = ctx.r11.s64 + 15808;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316D6C8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21752
	ctx.r3.s64 = ctx.r10.s64 + -21752;
	// bl 0x82ae4088
	ctx.lr = 0x8316D6D4;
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

__attribute__((alias("__imp__sub_8316D6E4"))) PPC_WEAK_FUNC(sub_8316D6E4);
PPC_FUNC_IMPL(__imp__sub_8316D6E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D6E8"))) PPC_WEAK_FUNC(sub_8316D6E8);
PPC_FUNC_IMPL(__imp__sub_8316D6E8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,15888
	ctx.r3.s64 = ctx.r11.s64 + 15888;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316D700;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21736
	ctx.r3.s64 = ctx.r10.s64 + -21736;
	// bl 0x82ae4088
	ctx.lr = 0x8316D70C;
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

__attribute__((alias("__imp__sub_8316D71C"))) PPC_WEAK_FUNC(sub_8316D71C);
PPC_FUNC_IMPL(__imp__sub_8316D71C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D720"))) PPC_WEAK_FUNC(sub_8316D720);
PPC_FUNC_IMPL(__imp__sub_8316D720) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,15968
	ctx.r11.s64 = ctx.r11.s64 + 15968;
	// beq cr6,0x8316d744
	if (ctx.cr6.eq) goto loc_8316D744;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316d74c
	goto loc_8316D74C;
loc_8316D744:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316D74C:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316d76c
	if (ctx.cr6.eq) goto loc_8316D76C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316d774
	goto loc_8316D774;
loc_8316D76C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316D774:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-24072
	ctx.r3.s64 = ctx.r8.s64 + -24072;
	// lwz r10,12348(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r11,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r11.u32);
	// stw r10,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316D794"))) PPC_WEAK_FUNC(sub_8316D794);
PPC_FUNC_IMPL(__imp__sub_8316D794) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D798"))) PPC_WEAK_FUNC(sub_8316D798);
PPC_FUNC_IMPL(__imp__sub_8316D798) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,15988
	ctx.r11.s64 = ctx.r11.s64 + 15988;
	// beq cr6,0x8316d7bc
	if (ctx.cr6.eq) goto loc_8316D7BC;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316d7c4
	goto loc_8316D7C4;
loc_8316D7BC:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316D7C4:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316d7e4
	if (ctx.cr6.eq) goto loc_8316D7E4;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316d7ec
	goto loc_8316D7EC;
loc_8316D7E4:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316D7EC:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-24056
	ctx.r3.s64 = ctx.r8.s64 + -24056;
	// lwz r10,12348(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r11,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r11.u32);
	// stw r10,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316D80C"))) PPC_WEAK_FUNC(sub_8316D80C);
PPC_FUNC_IMPL(__imp__sub_8316D80C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D810"))) PPC_WEAK_FUNC(sub_8316D810);
PPC_FUNC_IMPL(__imp__sub_8316D810) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16008
	ctx.r11.s64 = ctx.r11.s64 + 16008;
	// beq cr6,0x8316d834
	if (ctx.cr6.eq) goto loc_8316D834;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316d83c
	goto loc_8316D83C;
loc_8316D834:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316D83C:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316d85c
	if (ctx.cr6.eq) goto loc_8316D85C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316d864
	goto loc_8316D864;
loc_8316D85C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316D864:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-24040
	ctx.r3.s64 = ctx.r8.s64 + -24040;
	// lwz r10,12348(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r11,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r11.u32);
	// stw r10,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316D884"))) PPC_WEAK_FUNC(sub_8316D884);
PPC_FUNC_IMPL(__imp__sub_8316D884) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D888"))) PPC_WEAK_FUNC(sub_8316D888);
PPC_FUNC_IMPL(__imp__sub_8316D888) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16028
	ctx.r11.s64 = ctx.r11.s64 + 16028;
	// beq cr6,0x8316d8ac
	if (ctx.cr6.eq) goto loc_8316D8AC;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316d8b4
	goto loc_8316D8B4;
loc_8316D8AC:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316D8B4:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316d8d4
	if (ctx.cr6.eq) goto loc_8316D8D4;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316d8dc
	goto loc_8316D8DC;
loc_8316D8D4:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316D8DC:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-24024
	ctx.r3.s64 = ctx.r8.s64 + -24024;
	// lwz r10,12348(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r11,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r11.u32);
	// stw r10,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316D8FC"))) PPC_WEAK_FUNC(sub_8316D8FC);
PPC_FUNC_IMPL(__imp__sub_8316D8FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D900"))) PPC_WEAK_FUNC(sub_8316D900);
PPC_FUNC_IMPL(__imp__sub_8316D900) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16048
	ctx.r11.s64 = ctx.r11.s64 + 16048;
	// beq cr6,0x8316d924
	if (ctx.cr6.eq) goto loc_8316D924;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316d92c
	goto loc_8316D92C;
loc_8316D924:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316D92C:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316d94c
	if (ctx.cr6.eq) goto loc_8316D94C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316d954
	goto loc_8316D954;
loc_8316D94C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316D954:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-24008
	ctx.r3.s64 = ctx.r8.s64 + -24008;
	// lwz r10,12348(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r11,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r11.u32);
	// stw r10,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316D974"))) PPC_WEAK_FUNC(sub_8316D974);
PPC_FUNC_IMPL(__imp__sub_8316D974) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D978"))) PPC_WEAK_FUNC(sub_8316D978);
PPC_FUNC_IMPL(__imp__sub_8316D978) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16068
	ctx.r11.s64 = ctx.r11.s64 + 16068;
	// beq cr6,0x8316d99c
	if (ctx.cr6.eq) goto loc_8316D99C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316d9a4
	goto loc_8316D9A4;
loc_8316D99C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316D9A4:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316d9c4
	if (ctx.cr6.eq) goto loc_8316D9C4;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316d9cc
	goto loc_8316D9CC;
loc_8316D9C4:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316D9CC:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23992
	ctx.r3.s64 = ctx.r8.s64 + -23992;
	// lwz r10,12348(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r11,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r11.u32);
	// stw r10,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316D9EC"))) PPC_WEAK_FUNC(sub_8316D9EC);
PPC_FUNC_IMPL(__imp__sub_8316D9EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316D9F0"))) PPC_WEAK_FUNC(sub_8316D9F0);
PPC_FUNC_IMPL(__imp__sub_8316D9F0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r10,r8,16088
	ctx.r10.s64 = ctx.r8.s64 + 16088;
	// addi r3,r7,-23976
	ctx.r3.s64 = ctx.r7.s64 + -23976;
	// lwz r11,12348(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r10,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r10.u32);
	// stw r11,16088(r8)
	PPC_STORE_U32(ctx.r8.u32 + 16088, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316DA14"))) PPC_WEAK_FUNC(sub_8316DA14);
PPC_FUNC_IMPL(__imp__sub_8316DA14) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DA18"))) PPC_WEAK_FUNC(sub_8316DA18);
PPC_FUNC_IMPL(__imp__sub_8316DA18) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r10,r8,16108
	ctx.r10.s64 = ctx.r8.s64 + 16108;
	// addi r3,r7,-23960
	ctx.r3.s64 = ctx.r7.s64 + -23960;
	// lwz r11,12348(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r10,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r10.u32);
	// stw r11,16108(r8)
	PPC_STORE_U32(ctx.r8.u32 + 16108, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316DA3C"))) PPC_WEAK_FUNC(sub_8316DA3C);
PPC_FUNC_IMPL(__imp__sub_8316DA3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DA40"))) PPC_WEAK_FUNC(sub_8316DA40);
PPC_FUNC_IMPL(__imp__sub_8316DA40) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r10,r8,16128
	ctx.r10.s64 = ctx.r8.s64 + 16128;
	// addi r3,r7,-23944
	ctx.r3.s64 = ctx.r7.s64 + -23944;
	// lwz r11,12348(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r10,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r10.u32);
	// stw r11,16128(r8)
	PPC_STORE_U32(ctx.r8.u32 + 16128, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316DA64"))) PPC_WEAK_FUNC(sub_8316DA64);
PPC_FUNC_IMPL(__imp__sub_8316DA64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DA68"))) PPC_WEAK_FUNC(sub_8316DA68);
PPC_FUNC_IMPL(__imp__sub_8316DA68) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r10,r8,16148
	ctx.r10.s64 = ctx.r8.s64 + 16148;
	// addi r3,r7,-23928
	ctx.r3.s64 = ctx.r7.s64 + -23928;
	// lwz r11,12348(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r10,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r10.u32);
	// stw r11,16148(r8)
	PPC_STORE_U32(ctx.r8.u32 + 16148, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316DA8C"))) PPC_WEAK_FUNC(sub_8316DA8C);
PPC_FUNC_IMPL(__imp__sub_8316DA8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DA90"))) PPC_WEAK_FUNC(sub_8316DA90);
PPC_FUNC_IMPL(__imp__sub_8316DA90) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r10,r8,16168
	ctx.r10.s64 = ctx.r8.s64 + 16168;
	// addi r3,r7,-23912
	ctx.r3.s64 = ctx.r7.s64 + -23912;
	// lwz r11,12348(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r10,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r10.u32);
	// stw r11,16168(r8)
	PPC_STORE_U32(ctx.r8.u32 + 16168, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316DAB4"))) PPC_WEAK_FUNC(sub_8316DAB4);
PPC_FUNC_IMPL(__imp__sub_8316DAB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DAB8"))) PPC_WEAK_FUNC(sub_8316DAB8);
PPC_FUNC_IMPL(__imp__sub_8316DAB8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r10,r8,16188
	ctx.r10.s64 = ctx.r8.s64 + 16188;
	// addi r3,r7,-23896
	ctx.r3.s64 = ctx.r7.s64 + -23896;
	// lwz r11,12348(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r10,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r10.u32);
	// stw r11,16188(r8)
	PPC_STORE_U32(ctx.r8.u32 + 16188, ctx.r11.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316DADC"))) PPC_WEAK_FUNC(sub_8316DADC);
PPC_FUNC_IMPL(__imp__sub_8316DADC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DAE0"))) PPC_WEAK_FUNC(sub_8316DAE0);
PPC_FUNC_IMPL(__imp__sub_8316DAE0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16208
	ctx.r11.s64 = ctx.r11.s64 + 16208;
	// beq cr6,0x8316db04
	if (ctx.cr6.eq) goto loc_8316DB04;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316db0c
	goto loc_8316DB0C;
loc_8316DB04:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DB0C:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316db2c
	if (ctx.cr6.eq) goto loc_8316DB2C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316db34
	goto loc_8316DB34;
loc_8316DB2C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DB34:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23880
	ctx.r3.s64 = ctx.r8.s64 + -23880;
	// lwz r10,12348(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r11,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r11.u32);
	// stw r10,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316DB54"))) PPC_WEAK_FUNC(sub_8316DB54);
PPC_FUNC_IMPL(__imp__sub_8316DB54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DB58"))) PPC_WEAK_FUNC(sub_8316DB58);
PPC_FUNC_IMPL(__imp__sub_8316DB58) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16228
	ctx.r11.s64 = ctx.r11.s64 + 16228;
	// beq cr6,0x8316db7c
	if (ctx.cr6.eq) goto loc_8316DB7C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316db84
	goto loc_8316DB84;
loc_8316DB7C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DB84:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316dba4
	if (ctx.cr6.eq) goto loc_8316DBA4;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316dbac
	goto loc_8316DBAC;
loc_8316DBA4:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DBAC:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23864
	ctx.r3.s64 = ctx.r8.s64 + -23864;
	// lwz r10,12348(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r11,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r11.u32);
	// stw r10,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316DBCC"))) PPC_WEAK_FUNC(sub_8316DBCC);
PPC_FUNC_IMPL(__imp__sub_8316DBCC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DBD0"))) PPC_WEAK_FUNC(sub_8316DBD0);
PPC_FUNC_IMPL(__imp__sub_8316DBD0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16248
	ctx.r11.s64 = ctx.r11.s64 + 16248;
	// beq cr6,0x8316dbf4
	if (ctx.cr6.eq) goto loc_8316DBF4;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316dbfc
	goto loc_8316DBFC;
loc_8316DBF4:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DBFC:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316dc1c
	if (ctx.cr6.eq) goto loc_8316DC1C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316dc24
	goto loc_8316DC24;
loc_8316DC1C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DC24:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23848
	ctx.r3.s64 = ctx.r8.s64 + -23848;
	// lwz r10,12348(r9)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r9.u32 + 12348);
	// stw r11,12348(r9)
	PPC_STORE_U32(ctx.r9.u32 + 12348, ctx.r11.u32);
	// stw r10,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

