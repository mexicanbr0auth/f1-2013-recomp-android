#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_83170F38"))) PPC_WEAK_FUNC(sub_83170F38);
PPC_FUNC_IMPL(__imp__sub_83170F38) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31356
	ctx.r5.s64 = ctx.r7.s64 + 31356;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18496
	ctx.r3.s64 = ctx.r4.s64 + -18496;
	// lwz r10,20408(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 20408);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// stw r5,20408(r6)
	PPC_STORE_U32(ctx.r6.u32 + 20408, ctx.r5.u32);
	// stw r9,20352(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20352, ctx.r9.u32);
	// stw r11,20(r5)
	PPC_STORE_U32(ctx.r5.u32 + 20, ctx.r11.u32);
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// stw r10,4(r5)
	PPC_STORE_U32(ctx.r5.u32 + 4, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83170F74"))) PPC_WEAK_FUNC(sub_83170F74);
PPC_FUNC_IMPL(__imp__sub_83170F74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170F78"))) PPC_WEAK_FUNC(sub_83170F78);
PPC_FUNC_IMPL(__imp__sub_83170F78) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31380
	ctx.r5.s64 = ctx.r7.s64 + 31380;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18456
	ctx.r3.s64 = ctx.r4.s64 + -18456;
	// lwz r10,20408(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 20408);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// stw r5,20408(r6)
	PPC_STORE_U32(ctx.r6.u32 + 20408, ctx.r5.u32);
	// stw r9,20352(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20352, ctx.r9.u32);
	// stw r11,20(r5)
	PPC_STORE_U32(ctx.r5.u32 + 20, ctx.r11.u32);
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// stw r10,4(r5)
	PPC_STORE_U32(ctx.r5.u32 + 4, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83170FB4"))) PPC_WEAK_FUNC(sub_83170FB4);
PPC_FUNC_IMPL(__imp__sub_83170FB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170FB8"))) PPC_WEAK_FUNC(sub_83170FB8);
PPC_FUNC_IMPL(__imp__sub_83170FB8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31404
	ctx.r5.s64 = ctx.r7.s64 + 31404;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18416
	ctx.r3.s64 = ctx.r4.s64 + -18416;
	// lwz r10,20408(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 20408);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// stw r5,20408(r6)
	PPC_STORE_U32(ctx.r6.u32 + 20408, ctx.r5.u32);
	// stw r9,20352(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20352, ctx.r9.u32);
	// stw r11,20(r5)
	PPC_STORE_U32(ctx.r5.u32 + 20, ctx.r11.u32);
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// stw r10,4(r5)
	PPC_STORE_U32(ctx.r5.u32 + 4, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83170FF4"))) PPC_WEAK_FUNC(sub_83170FF4);
PPC_FUNC_IMPL(__imp__sub_83170FF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170FF8"))) PPC_WEAK_FUNC(sub_83170FF8);
PPC_FUNC_IMPL(__imp__sub_83170FF8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31428
	ctx.r5.s64 = ctx.r7.s64 + 31428;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18376
	ctx.r3.s64 = ctx.r4.s64 + -18376;
	// lwz r10,20408(r6)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r6.u32 + 20408);
	// addi r9,r11,1
	ctx.r9.s64 = ctx.r11.s64 + 1;
	// stw r5,20408(r6)
	PPC_STORE_U32(ctx.r6.u32 + 20408, ctx.r5.u32);
	// stw r9,20352(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20352, ctx.r9.u32);
	// stw r11,20(r5)
	PPC_STORE_U32(ctx.r5.u32 + 20, ctx.r11.u32);
	// mr r11,r5
	ctx.r11.u64 = ctx.r5.u64;
	// stw r10,4(r5)
	PPC_STORE_U32(ctx.r5.u32 + 4, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83171034"))) PPC_WEAK_FUNC(sub_83171034);
PPC_FUNC_IMPL(__imp__sub_83171034) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171038"))) PPC_WEAK_FUNC(sub_83171038);
PPC_FUNC_IMPL(__imp__sub_83171038) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32040
	ctx.r5.s64 = -2099773440;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,29756
	ctx.r7.s64 = ctx.r11.s64 + 29756;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,32008
	ctx.r4.s64 = ctx.r4.s64 + 32008;
	// addi r3,r3,20720
	ctx.r3.s64 = ctx.r3.s64 + 20720;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,19736
	ctx.r5.s64 = ctx.r5.s64 + 19736;
	// bl 0x82d336b8
	ctx.lr = 0x83171078;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19896
	ctx.r3.s64 = ctx.r11.s64 + -19896;
	// bl 0x82ae4088
	ctx.lr = 0x83171084;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171094"))) PPC_WEAK_FUNC(sub_83171094);
PPC_FUNC_IMPL(__imp__sub_83171094) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171098"))) PPC_WEAK_FUNC(sub_83171098);
PPC_FUNC_IMPL(__imp__sub_83171098) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r4,r9,32024
	ctx.r4.s64 = ctx.r9.s64 + 32024;
	// addi r3,r8,21120
	ctx.r3.s64 = ctx.r8.s64 + 21120;
	// addi r7,r11,29768
	ctx.r7.s64 = ctx.r11.s64 + 29768;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831710D4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19880
	ctx.r3.s64 = ctx.r7.s64 + -19880;
	// bl 0x82ae4088
	ctx.lr = 0x831710E0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831710F0"))) PPC_WEAK_FUNC(sub_831710F0);
PPC_FUNC_IMPL(__imp__sub_831710F0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// lis r10,-32240
	ctx.r10.s64 = -2112880640;
	// addi r3,r9,24192
	ctx.r3.s64 = ctx.r9.s64 + 24192;
	// addi r6,r11,21120
	ctx.r6.s64 = ctx.r11.s64 + 21120;
	// addi r4,r10,32036
	ctx.r4.s64 = ctx.r10.s64 + 32036;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83171128;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-19864
	ctx.r3.s64 = ctx.r8.s64 + -19864;
	// bl 0x82ae4088
	ctx.lr = 0x83171134;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171144"))) PPC_WEAK_FUNC(sub_83171144);
PPC_FUNC_IMPL(__imp__sub_83171144) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171148"))) PPC_WEAK_FUNC(sub_83171148);
PPC_FUNC_IMPL(__imp__sub_83171148) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32040
	ctx.r5.s64 = -2099773440;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,29792
	ctx.r7.s64 = ctx.r11.s64 + 29792;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,32060
	ctx.r4.s64 = ctx.r4.s64 + 32060;
	// addi r3,r3,22208
	ctx.r3.s64 = ctx.r3.s64 + 22208;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,-2784
	ctx.r5.s64 = ctx.r5.s64 + -2784;
	// bl 0x82d336b8
	ctx.lr = 0x83171188;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19848
	ctx.r3.s64 = ctx.r11.s64 + -19848;
	// bl 0x82ae4088
	ctx.lr = 0x83171194;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831711A4"))) PPC_WEAK_FUNC(sub_831711A4);
PPC_FUNC_IMPL(__imp__sub_831711A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831711A8"))) PPC_WEAK_FUNC(sub_831711A8);
PPC_FUNC_IMPL(__imp__sub_831711A8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,32080
	ctx.r4.s64 = ctx.r11.s64 + 32080;
	// addi r3,r10,21360
	ctx.r3.s64 = ctx.r10.s64 + 21360;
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
	ctx.lr = 0x831711DC;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-19832
	ctx.r3.s64 = ctx.r9.s64 + -19832;
	// bl 0x82ae4088
	ctx.lr = 0x831711E8;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831711F8"))) PPC_WEAK_FUNC(sub_831711F8);
PPC_FUNC_IMPL(__imp__sub_831711F8) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32041
	ctx.r5.s64 = -2099838976;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,29804
	ctx.r7.s64 = ctx.r11.s64 + 29804;
	// addi r6,r10,24192
	ctx.r6.s64 = ctx.r10.s64 + 24192;
	// addi r4,r4,32096
	ctx.r4.s64 = ctx.r4.s64 + 32096;
	// addi r3,r3,22544
	ctx.r3.s64 = ctx.r3.s64 + 22544;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,9864
	ctx.r5.s64 = ctx.r5.s64 + 9864;
	// bl 0x82d336b8
	ctx.lr = 0x83171238;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19816
	ctx.r3.s64 = ctx.r11.s64 + -19816;
	// bl 0x82ae4088
	ctx.lr = 0x83171244;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171254"))) PPC_WEAK_FUNC(sub_83171254);
PPC_FUNC_IMPL(__imp__sub_83171254) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171258"))) PPC_WEAK_FUNC(sub_83171258);
PPC_FUNC_IMPL(__imp__sub_83171258) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r9,32116
	ctx.r4.s64 = ctx.r9.s64 + 32116;
	// addi r3,r8,21856
	ctx.r3.s64 = ctx.r8.s64 + 21856;
	// addi r7,r11,29828
	ctx.r7.s64 = ctx.r11.s64 + 29828;
	// addi r6,r10,24192
	ctx.r6.s64 = ctx.r10.s64 + 24192;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83171294;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19800
	ctx.r3.s64 = ctx.r7.s64 + -19800;
	// bl 0x82ae4088
	ctx.lr = 0x831712A0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831712B0"))) PPC_WEAK_FUNC(sub_831712B0);
PPC_FUNC_IMPL(__imp__sub_831712B0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32240
	ctx.r10.s64 = -2112880640;
	// addi r3,r9,24096
	ctx.r3.s64 = ctx.r9.s64 + 24096;
	// addi r7,r11,29840
	ctx.r7.s64 = ctx.r11.s64 + 29840;
	// addi r4,r10,32132
	ctx.r4.s64 = ctx.r10.s64 + 32132;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,3
	ctx.r8.s64 = 3;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831712E8;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-19784
	ctx.r3.s64 = ctx.r8.s64 + -19784;
	// bl 0x82ae4088
	ctx.lr = 0x831712F4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171304"))) PPC_WEAK_FUNC(sub_83171304);
PPC_FUNC_IMPL(__imp__sub_83171304) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171308"))) PPC_WEAK_FUNC(sub_83171308);
PPC_FUNC_IMPL(__imp__sub_83171308) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// lis r10,-32040
	ctx.r10.s64 = -2099773440;
	// addi r4,r9,32152
	ctx.r4.s64 = ctx.r9.s64 + 32152;
	// addi r3,r8,21200
	ctx.r3.s64 = ctx.r8.s64 + 21200;
	// addi r6,r11,21856
	ctx.r6.s64 = ctx.r11.s64 + 21856;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-2320
	ctx.r5.s64 = ctx.r10.s64 + -2320;
	// bl 0x82d336b8
	ctx.lr = 0x83171344;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19768
	ctx.r3.s64 = ctx.r7.s64 + -19768;
	// bl 0x82ae4088
	ctx.lr = 0x83171350;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171360"))) PPC_WEAK_FUNC(sub_83171360);
PPC_FUNC_IMPL(__imp__sub_83171360) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// lis r10,-32040
	ctx.r10.s64 = -2099773440;
	// addi r4,r9,32176
	ctx.r4.s64 = ctx.r9.s64 + 32176;
	// addi r3,r8,21680
	ctx.r3.s64 = ctx.r8.s64 + 21680;
	// addi r6,r11,21856
	ctx.r6.s64 = ctx.r11.s64 + 21856;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-2080
	ctx.r5.s64 = ctx.r10.s64 + -2080;
	// bl 0x82d336b8
	ctx.lr = 0x8317139C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19752
	ctx.r3.s64 = ctx.r7.s64 + -19752;
	// bl 0x82ae4088
	ctx.lr = 0x831713A8;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831713B8"))) PPC_WEAK_FUNC(sub_831713B8);
PPC_FUNC_IMPL(__imp__sub_831713B8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// lis r10,-32040
	ctx.r10.s64 = -2099773440;
	// addi r4,r9,32208
	ctx.r4.s64 = ctx.r9.s64 + 32208;
	// addi r3,r8,22464
	ctx.r3.s64 = ctx.r8.s64 + 22464;
	// addi r6,r11,21200
	ctx.r6.s64 = ctx.r11.s64 + 21200;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-1704
	ctx.r5.s64 = ctx.r10.s64 + -1704;
	// bl 0x82d336b8
	ctx.lr = 0x831713F4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19736
	ctx.r3.s64 = ctx.r7.s64 + -19736;
	// bl 0x82ae4088
	ctx.lr = 0x83171400;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171410"))) PPC_WEAK_FUNC(sub_83171410);
PPC_FUNC_IMPL(__imp__sub_83171410) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,32228
	ctx.r4.s64 = ctx.r11.s64 + 32228;
	// addi r3,r10,20800
	ctx.r3.s64 = ctx.r10.s64 + 20800;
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
	ctx.lr = 0x83171444;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-19720
	ctx.r3.s64 = ctx.r9.s64 + -19720;
	// bl 0x82ae4088
	ctx.lr = 0x83171450;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171460"))) PPC_WEAK_FUNC(sub_83171460);
PPC_FUNC_IMPL(__imp__sub_83171460) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32042
	ctx.r5.s64 = -2099904512;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,29888
	ctx.r7.s64 = ctx.r11.s64 + 29888;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,32248
	ctx.r4.s64 = ctx.r4.s64 + 32248;
	// addi r3,r3,23136
	ctx.r3.s64 = ctx.r3.s64 + 23136;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r5,r5,30616
	ctx.r5.s64 = ctx.r5.s64 + 30616;
	// bl 0x82d336b8
	ctx.lr = 0x831714A0;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19704
	ctx.r3.s64 = ctx.r11.s64 + -19704;
	// bl 0x82ae4088
	ctx.lr = 0x831714AC;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831714BC"))) PPC_WEAK_FUNC(sub_831714BC);
PPC_FUNC_IMPL(__imp__sub_831714BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831714C0"))) PPC_WEAK_FUNC(sub_831714C0);
PPC_FUNC_IMPL(__imp__sub_831714C0) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32040
	ctx.r5.s64 = -2099773440;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,29984
	ctx.r7.s64 = ctx.r11.s64 + 29984;
	// addi r6,r10,24192
	ctx.r6.s64 = ctx.r10.s64 + 24192;
	// addi r4,r4,32264
	ctx.r4.s64 = ctx.r4.s64 + 32264;
	// addi r3,r3,23312
	ctx.r3.s64 = ctx.r3.s64 + 23312;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,6
	ctx.r8.s64 = 6;
	// addi r5,r5,19280
	ctx.r5.s64 = ctx.r5.s64 + 19280;
	// bl 0x82d336b8
	ctx.lr = 0x83171500;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19688
	ctx.r3.s64 = ctx.r11.s64 + -19688;
	// bl 0x82ae4088
	ctx.lr = 0x8317150C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317151C"))) PPC_WEAK_FUNC(sub_8317151C);
PPC_FUNC_IMPL(__imp__sub_8317151C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171520"))) PPC_WEAK_FUNC(sub_83171520);
PPC_FUNC_IMPL(__imp__sub_83171520) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32040
	ctx.r5.s64 = -2099773440;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,30056
	ctx.r7.s64 = ctx.r11.s64 + 30056;
	// addi r6,r10,23312
	ctx.r6.s64 = ctx.r10.s64 + 23312;
	// addi r4,r4,32284
	ctx.r4.s64 = ctx.r4.s64 + 32284;
	// addi r3,r3,23856
	ctx.r3.s64 = ctx.r3.s64 + 23856;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,19472
	ctx.r5.s64 = ctx.r5.s64 + 19472;
	// bl 0x82d336b8
	ctx.lr = 0x83171560;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19672
	ctx.r3.s64 = ctx.r11.s64 + -19672;
	// bl 0x82ae4088
	ctx.lr = 0x8317156C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317157C"))) PPC_WEAK_FUNC(sub_8317157C);
PPC_FUNC_IMPL(__imp__sub_8317157C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171580"))) PPC_WEAK_FUNC(sub_83171580);
PPC_FUNC_IMPL(__imp__sub_83171580) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32041
	ctx.r5.s64 = -2099838976;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,30080
	ctx.r7.s64 = ctx.r11.s64 + 30080;
	// addi r6,r10,24192
	ctx.r6.s64 = ctx.r10.s64 + 24192;
	// addi r4,r4,32304
	ctx.r4.s64 = ctx.r4.s64 + 32304;
	// addi r3,r3,21520
	ctx.r3.s64 = ctx.r3.s64 + 21520;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,10056
	ctx.r5.s64 = ctx.r5.s64 + 10056;
	// bl 0x82d336b8
	ctx.lr = 0x831715C0;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19656
	ctx.r3.s64 = ctx.r11.s64 + -19656;
	// bl 0x82ae4088
	ctx.lr = 0x831715CC;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831715DC"))) PPC_WEAK_FUNC(sub_831715DC);
PPC_FUNC_IMPL(__imp__sub_831715DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831715E0"))) PPC_WEAK_FUNC(sub_831715E0);
PPC_FUNC_IMPL(__imp__sub_831715E0) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32040
	ctx.r5.s64 = -2099773440;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,30104
	ctx.r7.s64 = ctx.r11.s64 + 30104;
	// addi r6,r10,24192
	ctx.r6.s64 = ctx.r10.s64 + 24192;
	// addi r4,r4,32324
	ctx.r4.s64 = ctx.r4.s64 + 32324;
	// addi r3,r3,23504
	ctx.r3.s64 = ctx.r3.s64 + 23504;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,19088
	ctx.r5.s64 = ctx.r5.s64 + 19088;
	// bl 0x82d336b8
	ctx.lr = 0x83171620;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19640
	ctx.r3.s64 = ctx.r11.s64 + -19640;
	// bl 0x82ae4088
	ctx.lr = 0x8317162C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317163C"))) PPC_WEAK_FUNC(sub_8317163C);
PPC_FUNC_IMPL(__imp__sub_8317163C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171640"))) PPC_WEAK_FUNC(sub_83171640);
PPC_FUNC_IMPL(__imp__sub_83171640) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,32344
	ctx.r4.s64 = ctx.r11.s64 + 32344;
	// addi r3,r10,22288
	ctx.r3.s64 = ctx.r10.s64 + 22288;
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
	ctx.lr = 0x83171674;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-19624
	ctx.r3.s64 = ctx.r9.s64 + -19624;
	// bl 0x82ae4088
	ctx.lr = 0x83171680;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171690"))) PPC_WEAK_FUNC(sub_83171690);
PPC_FUNC_IMPL(__imp__sub_83171690) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32040
	ctx.r5.s64 = -2099773440;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,29876
	ctx.r7.s64 = ctx.r11.s64 + 29876;
	// addi r6,r10,24192
	ctx.r6.s64 = ctx.r10.s64 + 24192;
	// addi r4,r4,32356
	ctx.r4.s64 = ctx.r4.s64 + 32356;
	// addi r3,r3,22880
	ctx.r3.s64 = ctx.r3.s64 + 22880;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,18648
	ctx.r5.s64 = ctx.r5.s64 + 18648;
	// bl 0x82d336b8
	ctx.lr = 0x831716D0;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19608
	ctx.r3.s64 = ctx.r11.s64 + -19608;
	// bl 0x82ae4088
	ctx.lr = 0x831716DC;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831716EC"))) PPC_WEAK_FUNC(sub_831716EC);
PPC_FUNC_IMPL(__imp__sub_831716EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831716F0"))) PPC_WEAK_FUNC(sub_831716F0);
PPC_FUNC_IMPL(__imp__sub_831716F0) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32040
	ctx.r5.s64 = -2099773440;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,30128
	ctx.r7.s64 = ctx.r11.s64 + 30128;
	// addi r6,r10,22880
	ctx.r6.s64 = ctx.r10.s64 + 22880;
	// addi r4,r4,32380
	ctx.r4.s64 = ctx.r4.s64 + 32380;
	// addi r3,r3,21040
	ctx.r3.s64 = ctx.r3.s64 + 21040;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,18840
	ctx.r5.s64 = ctx.r5.s64 + 18840;
	// bl 0x82d336b8
	ctx.lr = 0x83171730;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19592
	ctx.r3.s64 = ctx.r11.s64 + -19592;
	// bl 0x82ae4088
	ctx.lr = 0x8317173C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317174C"))) PPC_WEAK_FUNC(sub_8317174C);
PPC_FUNC_IMPL(__imp__sub_8317174C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171750"))) PPC_WEAK_FUNC(sub_83171750);
PPC_FUNC_IMPL(__imp__sub_83171750) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32042
	ctx.r5.s64 = -2099904512;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,30140
	ctx.r7.s64 = ctx.r11.s64 + 30140;
	// addi r6,r10,21120
	ctx.r6.s64 = ctx.r10.s64 + 21120;
	// addi r4,r4,32416
	ctx.r4.s64 = ctx.r4.s64 + 32416;
	// addi r3,r3,23760
	ctx.r3.s64 = ctx.r3.s64 + 23760;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,5
	ctx.r8.s64 = 5;
	// addi r5,r5,30448
	ctx.r5.s64 = ctx.r5.s64 + 30448;
	// bl 0x82d336b8
	ctx.lr = 0x83171790;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19576
	ctx.r3.s64 = ctx.r11.s64 + -19576;
	// bl 0x82ae4088
	ctx.lr = 0x8317179C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831717AC"))) PPC_WEAK_FUNC(sub_831717AC);
PPC_FUNC_IMPL(__imp__sub_831717AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831717B0"))) PPC_WEAK_FUNC(sub_831717B0);
PPC_FUNC_IMPL(__imp__sub_831717B0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32240
	ctx.r10.s64 = -2112880640;
	// addi r3,r9,24352
	ctx.r3.s64 = ctx.r9.s64 + 24352;
	// addi r7,r11,30204
	ctx.r7.s64 = ctx.r11.s64 + 30204;
	// addi r4,r10,32432
	ctx.r4.s64 = ctx.r10.s64 + 32432;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831717E8;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-19560
	ctx.r3.s64 = ctx.r8.s64 + -19560;
	// bl 0x82ae4088
	ctx.lr = 0x831717F4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171804"))) PPC_WEAK_FUNC(sub_83171804);
PPC_FUNC_IMPL(__imp__sub_83171804) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171808"))) PPC_WEAK_FUNC(sub_83171808);
PPC_FUNC_IMPL(__imp__sub_83171808) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32042
	ctx.r5.s64 = -2099904512;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,30216
	ctx.r7.s64 = ctx.r11.s64 + 30216;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,32448
	ctx.r4.s64 = ctx.r4.s64 + 32448;
	// addi r3,r3,21936
	ctx.r3.s64 = ctx.r3.s64 + 21936;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,29984
	ctx.r5.s64 = ctx.r5.s64 + 29984;
	// bl 0x82d336b8
	ctx.lr = 0x83171848;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19544
	ctx.r3.s64 = ctx.r11.s64 + -19544;
	// bl 0x82ae4088
	ctx.lr = 0x83171854;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171864"))) PPC_WEAK_FUNC(sub_83171864);
PPC_FUNC_IMPL(__imp__sub_83171864) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171868"))) PPC_WEAK_FUNC(sub_83171868);
PPC_FUNC_IMPL(__imp__sub_83171868) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32240
	ctx.r10.s64 = -2112880640;
	// addi r3,r9,22800
	ctx.r3.s64 = ctx.r9.s64 + 22800;
	// addi r6,r11,5560
	ctx.r6.s64 = ctx.r11.s64 + 5560;
	// addi r4,r10,32460
	ctx.r4.s64 = ctx.r10.s64 + 32460;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831718A0;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-19528
	ctx.r3.s64 = ctx.r8.s64 + -19528;
	// bl 0x82ae4088
	ctx.lr = 0x831718AC;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831718BC"))) PPC_WEAK_FUNC(sub_831718BC);
PPC_FUNC_IMPL(__imp__sub_831718BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831718C0"))) PPC_WEAK_FUNC(sub_831718C0);
PPC_FUNC_IMPL(__imp__sub_831718C0) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32040
	ctx.r5.s64 = -2099773440;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,30228
	ctx.r7.s64 = ctx.r11.s64 + 30228;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,32476
	ctx.r4.s64 = ctx.r4.s64 + 32476;
	// addi r3,r3,22960
	ctx.r3.s64 = ctx.r3.s64 + 22960;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,17512
	ctx.r5.s64 = ctx.r5.s64 + 17512;
	// bl 0x82d336b8
	ctx.lr = 0x83171900;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19512
	ctx.r3.s64 = ctx.r11.s64 + -19512;
	// bl 0x82ae4088
	ctx.lr = 0x8317190C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317191C"))) PPC_WEAK_FUNC(sub_8317191C);
PPC_FUNC_IMPL(__imp__sub_8317191C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171920"))) PPC_WEAK_FUNC(sub_83171920);
PPC_FUNC_IMPL(__imp__sub_83171920) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32240
	ctx.r10.s64 = -2112880640;
	// addi r3,r9,22704
	ctx.r3.s64 = ctx.r9.s64 + 22704;
	// addi r7,r11,30252
	ctx.r7.s64 = ctx.r11.s64 + 30252;
	// addi r4,r10,32492
	ctx.r4.s64 = ctx.r10.s64 + 32492;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83171958;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-19496
	ctx.r3.s64 = ctx.r8.s64 + -19496;
	// bl 0x82ae4088
	ctx.lr = 0x83171964;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171974"))) PPC_WEAK_FUNC(sub_83171974);
PPC_FUNC_IMPL(__imp__sub_83171974) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171978"))) PPC_WEAK_FUNC(sub_83171978);
PPC_FUNC_IMPL(__imp__sub_83171978) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,32504
	ctx.r4.s64 = ctx.r11.s64 + 32504;
	// addi r3,r10,22624
	ctx.r3.s64 = ctx.r10.s64 + 22624;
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
	ctx.lr = 0x831719AC;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-19480
	ctx.r3.s64 = ctx.r9.s64 + -19480;
	// bl 0x82ae4088
	ctx.lr = 0x831719B8;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831719C8"))) PPC_WEAK_FUNC(sub_831719C8);
PPC_FUNC_IMPL(__imp__sub_831719C8) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r4,r9,32516
	ctx.r4.s64 = ctx.r9.s64 + 32516;
	// addi r3,r8,20616
	ctx.r3.s64 = ctx.r8.s64 + 20616;
	// addi r7,r11,30276
	ctx.r7.s64 = ctx.r11.s64 + 30276;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83171A04;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19464
	ctx.r3.s64 = ctx.r7.s64 + -19464;
	// bl 0x82ae4088
	ctx.lr = 0x83171A10;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171A20"))) PPC_WEAK_FUNC(sub_83171A20);
PPC_FUNC_IMPL(__imp__sub_83171A20) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32040
	ctx.r5.s64 = -2099773440;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,30288
	ctx.r7.s64 = ctx.r11.s64 + 30288;
	// addi r6,r10,20616
	ctx.r6.s64 = ctx.r10.s64 + 20616;
	// addi r4,r4,32536
	ctx.r4.s64 = ctx.r4.s64 + 32536;
	// addi r3,r3,24432
	ctx.r3.s64 = ctx.r3.s64 + 24432;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,17672
	ctx.r5.s64 = ctx.r5.s64 + 17672;
	// bl 0x82d336b8
	ctx.lr = 0x83171A60;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19448
	ctx.r3.s64 = ctx.r11.s64 + -19448;
	// bl 0x82ae4088
	ctx.lr = 0x83171A6C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171A7C"))) PPC_WEAK_FUNC(sub_83171A7C);
PPC_FUNC_IMPL(__imp__sub_83171A7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171A80"))) PPC_WEAK_FUNC(sub_83171A80);
PPC_FUNC_IMPL(__imp__sub_83171A80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r9,r10,31760
	ctx.r9.s64 = ctx.r10.s64 + 31760;
	// lwz r11,30752(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 30752);
	// stw r11,4(r9)
	PPC_STORE_U32(ctx.r9.u32 + 4, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171A98"))) PPC_WEAK_FUNC(sub_83171A98);
PPC_FUNC_IMPL(__imp__sub_83171A98) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,24176
	ctx.r8.s64 = ctx.r10.s64 + 24176;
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

__attribute__((alias("__imp__sub_83171AB8"))) PPC_WEAK_FUNC(sub_83171AB8);
PPC_FUNC_IMPL(__imp__sub_83171AB8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,23040
	ctx.r8.s64 = ctx.r10.s64 + 23040;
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

__attribute__((alias("__imp__sub_83171AD8"))) PPC_WEAK_FUNC(sub_83171AD8);
PPC_FUNC_IMPL(__imp__sub_83171AD8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,21760
	ctx.r8.s64 = ctx.r10.s64 + 21760;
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

__attribute__((alias("__imp__sub_83171AF8"))) PPC_WEAK_FUNC(sub_83171AF8);
PPC_FUNC_IMPL(__imp__sub_83171AF8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,23488
	ctx.r8.s64 = ctx.r10.s64 + 23488;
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

__attribute__((alias("__imp__sub_83171B18"))) PPC_WEAK_FUNC(sub_83171B18);
PPC_FUNC_IMPL(__imp__sub_83171B18) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,22368
	ctx.r8.s64 = ctx.r10.s64 + 22368;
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

__attribute__((alias("__imp__sub_83171B38"))) PPC_WEAK_FUNC(sub_83171B38);
PPC_FUNC_IMPL(__imp__sub_83171B38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,22176
	ctx.r8.s64 = ctx.r10.s64 + 22176;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171B54"))) PPC_WEAK_FUNC(sub_83171B54);
PPC_FUNC_IMPL(__imp__sub_83171B54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171B58"))) PPC_WEAK_FUNC(sub_83171B58);
PPC_FUNC_IMPL(__imp__sub_83171B58) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,23216
	ctx.r8.s64 = ctx.r10.s64 + 23216;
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

__attribute__((alias("__imp__sub_83171B78"))) PPC_WEAK_FUNC(sub_83171B78);
PPC_FUNC_IMPL(__imp__sub_83171B78) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,20704
	ctx.r8.s64 = ctx.r10.s64 + 20704;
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

__attribute__((alias("__imp__sub_83171B98"))) PPC_WEAK_FUNC(sub_83171B98);
PPC_FUNC_IMPL(__imp__sub_83171B98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r9,r10,32560
	ctx.r9.s64 = ctx.r10.s64 + 32560;
	// lwz r11,30764(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 30764);
	// stw r11,4(r9)
	PPC_STORE_U32(ctx.r9.u32 + 4, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171BB0"))) PPC_WEAK_FUNC(sub_83171BB0);
PPC_FUNC_IMPL(__imp__sub_83171BB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r9,r10,32680
	ctx.r9.s64 = ctx.r10.s64 + 32680;
	// lwz r11,30772(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 30772);
	// stw r11,4(r9)
	PPC_STORE_U32(ctx.r9.u32 + 4, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171BC8"))) PPC_WEAK_FUNC(sub_83171BC8);
PPC_FUNC_IMPL(__imp__sub_83171BC8) {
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
	ctx.lr = 0x83171BEC;
	sub_82AE33A8(ctx, base);
	// frsp f30,f1
	ctx.fpscr.disableFlushMode();
	ctx.f30.f64 = double(float(ctx.f1.f64));
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82ae32c8
	ctx.lr = 0x83171BF8;
	sub_82AE32C8(ctx, base);
	// frsp f12,f1
	ctx.fpscr.disableFlushMode();
	ctx.f12.f64 = double(float(ctx.f1.f64));
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// addi r6,r8,23664
	ctx.r6.s64 = ctx.r8.s64 + 23664;
	// lfs f13,11792(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 11792);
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

__attribute__((alias("__imp__sub_83171C50"))) PPC_WEAK_FUNC(sub_83171C50);
PPC_FUNC_IMPL(__imp__sub_83171C50) {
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
	ctx.lr = 0x83171C74;
	sub_82AE33A8(ctx, base);
	// frsp f30,f1
	ctx.fpscr.disableFlushMode();
	ctx.f30.f64 = double(float(ctx.f1.f64));
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82ae32c8
	ctx.lr = 0x83171C80;
	sub_82AE32C8(ctx, base);
	// frsp f12,f1
	ctx.fpscr.disableFlushMode();
	ctx.f12.f64 = double(float(ctx.f1.f64));
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// addi r6,r8,23392
	ctx.r6.s64 = ctx.r8.s64 + 23392;
	// lfs f13,11792(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 11792);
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

__attribute__((alias("__imp__sub_83171CD8"))) PPC_WEAK_FUNC(sub_83171CD8);
PPC_FUNC_IMPL(__imp__sub_83171CD8) {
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
	ctx.lr = 0x83171CFC;
	sub_82AE33A8(ctx, base);
	// frsp f30,f1
	ctx.fpscr.disableFlushMode();
	ctx.f30.f64 = double(float(ctx.f1.f64));
	// fmr f1,f31
	ctx.f1.f64 = ctx.f31.f64;
	// bl 0x82ae32c8
	ctx.lr = 0x83171D08;
	sub_82AE32C8(ctx, base);
	// frsp f12,f1
	ctx.fpscr.disableFlushMode();
	ctx.f12.f64 = double(float(ctx.f1.f64));
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// lis r9,-32256
	ctx.r9.s64 = -2113929216;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// addi r7,r1,80
	ctx.r7.s64 = ctx.r1.s64 + 80;
	// addi r6,r8,22192
	ctx.r6.s64 = ctx.r8.s64 + 22192;
	// lfs f13,11792(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 11792);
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

__attribute__((alias("__imp__sub_83171D60"))) PPC_WEAK_FUNC(sub_83171D60);
PPC_FUNC_IMPL(__imp__sub_83171D60) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r9,-32239
	ctx.r9.s64 = -2112815104;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// lis r10,-32041
	ctx.r10.s64 = -2099838976;
	// addi r4,r9,-31184
	ctx.r4.s64 = ctx.r9.s64 + -31184;
	// addi r3,r8,22096
	ctx.r3.s64 = ctx.r8.s64 + 22096;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,4008
	ctx.r5.s64 = ctx.r10.s64 + 4008;
	// bl 0x82d336b8
	ctx.lr = 0x83171D9C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19432
	ctx.r3.s64 = ctx.r7.s64 + -19432;
	// bl 0x82ae4088
	ctx.lr = 0x83171DA8;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171DB8"))) PPC_WEAK_FUNC(sub_83171DB8);
PPC_FUNC_IMPL(__imp__sub_83171DB8) {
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
	// addi r5,r11,27616
	ctx.r5.s64 = ctx.r11.s64 + 27616;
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

__attribute__((alias("__imp__sub_83171E00"))) PPC_WEAK_FUNC(sub_83171E00);
PPC_FUNC_IMPL(__imp__sub_83171E00) {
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
	// addi r5,r11,24912
	ctx.r5.s64 = ctx.r11.s64 + 24912;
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

__attribute__((alias("__imp__sub_83171E48"))) PPC_WEAK_FUNC(sub_83171E48);
PPC_FUNC_IMPL(__imp__sub_83171E48) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,27744
	ctx.r8.s64 = ctx.r10.s64 + 27744;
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

__attribute__((alias("__imp__sub_83171E68"))) PPC_WEAK_FUNC(sub_83171E68);
PPC_FUNC_IMPL(__imp__sub_83171E68) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,24944
	ctx.r8.s64 = ctx.r10.s64 + 24944;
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

__attribute__((alias("__imp__sub_83171E88"))) PPC_WEAK_FUNC(sub_83171E88);
PPC_FUNC_IMPL(__imp__sub_83171E88) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,24672
	ctx.r8.s64 = ctx.r10.s64 + 24672;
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

__attribute__((alias("__imp__sub_83171EA8"))) PPC_WEAK_FUNC(sub_83171EA8);
PPC_FUNC_IMPL(__imp__sub_83171EA8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,27552
	ctx.r8.s64 = ctx.r10.s64 + 27552;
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

__attribute__((alias("__imp__sub_83171EC8"))) PPC_WEAK_FUNC(sub_83171EC8);
PPC_FUNC_IMPL(__imp__sub_83171EC8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,24832
	ctx.r8.s64 = ctx.r10.s64 + 24832;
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

__attribute__((alias("__imp__sub_83171EE8"))) PPC_WEAK_FUNC(sub_83171EE8);
PPC_FUNC_IMPL(__imp__sub_83171EE8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,24704
	ctx.r8.s64 = ctx.r10.s64 + 24704;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83171F04"))) PPC_WEAK_FUNC(sub_83171F04);
PPC_FUNC_IMPL(__imp__sub_83171F04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83171F08"))) PPC_WEAK_FUNC(sub_83171F08);
PPC_FUNC_IMPL(__imp__sub_83171F08) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,24976
	ctx.r8.s64 = ctx.r10.s64 + 24976;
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

__attribute__((alias("__imp__sub_83171F28"))) PPC_WEAK_FUNC(sub_83171F28);
PPC_FUNC_IMPL(__imp__sub_83171F28) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,24528
	ctx.r8.s64 = ctx.r10.s64 + 24528;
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

__attribute__((alias("__imp__sub_83171F48"))) PPC_WEAK_FUNC(sub_83171F48);
PPC_FUNC_IMPL(__imp__sub_83171F48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-27068
	ctx.r4.s64 = ctx.r11.s64 + -27068;
	// addi r3,r10,24744
	ctx.r3.s64 = ctx.r10.s64 + 24744;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83171F60"))) PPC_WEAK_FUNC(sub_83171F60);
PPC_FUNC_IMPL(__imp__sub_83171F60) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-27056
	ctx.r4.s64 = ctx.r11.s64 + -27056;
	// addi r3,r10,24600
	ctx.r3.s64 = ctx.r10.s64 + 24600;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83171F78"))) PPC_WEAK_FUNC(sub_83171F78);
PPC_FUNC_IMPL(__imp__sub_83171F78) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-27044
	ctx.r4.s64 = ctx.r11.s64 + -27044;
	// addi r3,r10,24728
	ctx.r3.s64 = ctx.r10.s64 + 24728;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83171F90"))) PPC_WEAK_FUNC(sub_83171F90);
PPC_FUNC_IMPL(__imp__sub_83171F90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-27028
	ctx.r4.s64 = ctx.r11.s64 + -27028;
	// addi r3,r10,27600
	ctx.r3.s64 = ctx.r10.s64 + 27600;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83171FA8"))) PPC_WEAK_FUNC(sub_83171FA8);
PPC_FUNC_IMPL(__imp__sub_83171FA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-17616
	ctx.r4.s64 = ctx.r11.s64 + -17616;
	// addi r3,r10,24656
	ctx.r3.s64 = ctx.r10.s64 + 24656;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83171FC0"))) PPC_WEAK_FUNC(sub_83171FC0);
PPC_FUNC_IMPL(__imp__sub_83171FC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-27012
	ctx.r4.s64 = ctx.r11.s64 + -27012;
	// addi r3,r10,24624
	ctx.r3.s64 = ctx.r10.s64 + 24624;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83171FD8"))) PPC_WEAK_FUNC(sub_83171FD8);
PPC_FUNC_IMPL(__imp__sub_83171FD8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-27000
	ctx.r4.s64 = ctx.r11.s64 + -27000;
	// addi r3,r10,27704
	ctx.r3.s64 = ctx.r10.s64 + 27704;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83171FF0"))) PPC_WEAK_FUNC(sub_83171FF0);
PPC_FUNC_IMPL(__imp__sub_83171FF0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,4012
	ctx.r4.s64 = ctx.r11.s64 + 4012;
	// addi r3,r10,24560
	ctx.r3.s64 = ctx.r10.s64 + 24560;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172008"))) PPC_WEAK_FUNC(sub_83172008);
PPC_FUNC_IMPL(__imp__sub_83172008) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32252
	ctx.r11.s64 = -2113667072;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,31328
	ctx.r4.s64 = ctx.r11.s64 + 31328;
	// addi r3,r10,24640
	ctx.r3.s64 = ctx.r10.s64 + 24640;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172020"))) PPC_WEAK_FUNC(sub_83172020);
PPC_FUNC_IMPL(__imp__sub_83172020) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26992
	ctx.r4.s64 = ctx.r11.s64 + -26992;
	// addi r3,r10,27672
	ctx.r3.s64 = ctx.r10.s64 + 27672;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172038"))) PPC_WEAK_FUNC(sub_83172038);
PPC_FUNC_IMPL(__imp__sub_83172038) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26976
	ctx.r4.s64 = ctx.r11.s64 + -26976;
	// addi r3,r10,24776
	ctx.r3.s64 = ctx.r10.s64 + 24776;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172050"))) PPC_WEAK_FUNC(sub_83172050);
PPC_FUNC_IMPL(__imp__sub_83172050) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26964
	ctx.r4.s64 = ctx.r11.s64 + -26964;
	// addi r3,r10,24960
	ctx.r3.s64 = ctx.r10.s64 + 24960;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172068"))) PPC_WEAK_FUNC(sub_83172068);
PPC_FUNC_IMPL(__imp__sub_83172068) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26952
	ctx.r4.s64 = ctx.r11.s64 + -26952;
	// addi r3,r10,27872
	ctx.r3.s64 = ctx.r10.s64 + 27872;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172080"))) PPC_WEAK_FUNC(sub_83172080);
PPC_FUNC_IMPL(__imp__sub_83172080) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,24804
	ctx.r4.s64 = ctx.r11.s64 + 24804;
	// addi r3,r10,27720
	ctx.r3.s64 = ctx.r10.s64 + 27720;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172098"))) PPC_WEAK_FUNC(sub_83172098);
PPC_FUNC_IMPL(__imp__sub_83172098) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,20296
	ctx.r4.s64 = ctx.r11.s64 + 20296;
	// addi r3,r10,27904
	ctx.r3.s64 = ctx.r10.s64 + 27904;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831720B0"))) PPC_WEAK_FUNC(sub_831720B0);
PPC_FUNC_IMPL(__imp__sub_831720B0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,344
	ctx.r4.s64 = ctx.r11.s64 + 344;
	// addi r3,r10,24576
	ctx.r3.s64 = ctx.r10.s64 + 24576;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831720C8"))) PPC_WEAK_FUNC(sub_831720C8);
PPC_FUNC_IMPL(__imp__sub_831720C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-8656
	ctx.r4.s64 = ctx.r11.s64 + -8656;
	// addi r3,r10,27888
	ctx.r3.s64 = ctx.r10.s64 + 27888;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831720E0"))) PPC_WEAK_FUNC(sub_831720E0);
PPC_FUNC_IMPL(__imp__sub_831720E0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26940
	ctx.r4.s64 = ctx.r11.s64 + -26940;
	// addi r3,r10,24848
	ctx.r3.s64 = ctx.r10.s64 + 24848;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831720F8"))) PPC_WEAK_FUNC(sub_831720F8);
PPC_FUNC_IMPL(__imp__sub_831720F8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32251
	ctx.r11.s64 = -2113601536;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,11332
	ctx.r4.s64 = ctx.r11.s64 + 11332;
	// addi r3,r10,27536
	ctx.r3.s64 = ctx.r10.s64 + 27536;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172110"))) PPC_WEAK_FUNC(sub_83172110);
PPC_FUNC_IMPL(__imp__sub_83172110) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26928
	ctx.r4.s64 = ctx.r11.s64 + -26928;
	// addi r3,r10,25008
	ctx.r3.s64 = ctx.r10.s64 + 25008;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172128"))) PPC_WEAK_FUNC(sub_83172128);
PPC_FUNC_IMPL(__imp__sub_83172128) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26916
	ctx.r4.s64 = ctx.r11.s64 + -26916;
	// addi r3,r10,24544
	ctx.r3.s64 = ctx.r10.s64 + 24544;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172140"))) PPC_WEAK_FUNC(sub_83172140);
PPC_FUNC_IMPL(__imp__sub_83172140) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26904
	ctx.r4.s64 = ctx.r11.s64 + -26904;
	// addi r3,r10,27584
	ctx.r3.s64 = ctx.r10.s64 + 27584;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172158"))) PPC_WEAK_FUNC(sub_83172158);
PPC_FUNC_IMPL(__imp__sub_83172158) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26892
	ctx.r4.s64 = ctx.r11.s64 + -26892;
	// addi r3,r10,27688
	ctx.r3.s64 = ctx.r10.s64 + 27688;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172170"))) PPC_WEAK_FUNC(sub_83172170);
PPC_FUNC_IMPL(__imp__sub_83172170) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26880
	ctx.r4.s64 = ctx.r11.s64 + -26880;
	// addi r3,r10,27808
	ctx.r3.s64 = ctx.r10.s64 + 27808;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172188"))) PPC_WEAK_FUNC(sub_83172188);
PPC_FUNC_IMPL(__imp__sub_83172188) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26892
	ctx.r4.s64 = ctx.r11.s64 + -26892;
	// addi r3,r10,27824
	ctx.r3.s64 = ctx.r10.s64 + 27824;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831721A0"))) PPC_WEAK_FUNC(sub_831721A0);
PPC_FUNC_IMPL(__imp__sub_831721A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26880
	ctx.r4.s64 = ctx.r11.s64 + -26880;
	// addi r3,r10,24792
	ctx.r3.s64 = ctx.r10.s64 + 24792;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831721B8"))) PPC_WEAK_FUNC(sub_831721B8);
PPC_FUNC_IMPL(__imp__sub_831721B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26872
	ctx.r4.s64 = ctx.r11.s64 + -26872;
	// addi r3,r10,27792
	ctx.r3.s64 = ctx.r10.s64 + 27792;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831721D0"))) PPC_WEAK_FUNC(sub_831721D0);
PPC_FUNC_IMPL(__imp__sub_831721D0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26860
	ctx.r4.s64 = ctx.r11.s64 + -26860;
	// addi r3,r10,27856
	ctx.r3.s64 = ctx.r10.s64 + 27856;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831721E8"))) PPC_WEAK_FUNC(sub_831721E8);
PPC_FUNC_IMPL(__imp__sub_831721E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26848
	ctx.r4.s64 = ctx.r11.s64 + -26848;
	// addi r3,r10,27776
	ctx.r3.s64 = ctx.r10.s64 + 27776;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172200"))) PPC_WEAK_FUNC(sub_83172200);
PPC_FUNC_IMPL(__imp__sub_83172200) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26832
	ctx.r4.s64 = ctx.r11.s64 + -26832;
	// addi r3,r10,24808
	ctx.r3.s64 = ctx.r10.s64 + 24808;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172218"))) PPC_WEAK_FUNC(sub_83172218);
PPC_FUNC_IMPL(__imp__sub_83172218) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-8580
	ctx.r4.s64 = ctx.r11.s64 + -8580;
	// addi r3,r10,27568
	ctx.r3.s64 = ctx.r10.s64 + 27568;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172230"))) PPC_WEAK_FUNC(sub_83172230);
PPC_FUNC_IMPL(__imp__sub_83172230) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,17252
	ctx.r4.s64 = ctx.r11.s64 + 17252;
	// addi r3,r10,27840
	ctx.r3.s64 = ctx.r10.s64 + 27840;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172248"))) PPC_WEAK_FUNC(sub_83172248);
PPC_FUNC_IMPL(__imp__sub_83172248) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26816
	ctx.r4.s64 = ctx.r11.s64 + -26816;
	// addi r3,r10,27632
	ctx.r3.s64 = ctx.r10.s64 + 27632;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172260"))) PPC_WEAK_FUNC(sub_83172260);
PPC_FUNC_IMPL(__imp__sub_83172260) {
	PPC_FUNC_PROLOGUE();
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
	// lis r4,4660
	ctx.r4.s64 = 305397760;
	// addi r3,r11,25024
	ctx.r3.s64 = ctx.r11.s64 + 25024;
	// ori r4,r4,22136
	ctx.r4.u64 = ctx.r4.u64 | 22136;
	// bl 0x82bbccc0
	ctx.lr = 0x83172280;
	sub_82BBCCC0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-18336
	ctx.r3.s64 = ctx.r10.s64 + -18336;
	// bl 0x82ae4088
	ctx.lr = 0x8317228C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317229C"))) PPC_WEAK_FUNC(sub_8317229C);
PPC_FUNC_IMPL(__imp__sub_8317229C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831722A0"))) PPC_WEAK_FUNC(sub_831722A0);
PPC_FUNC_IMPL(__imp__sub_831722A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26804
	ctx.r4.s64 = ctx.r11.s64 + -26804;
	// addi r3,r10,27656
	ctx.r3.s64 = ctx.r10.s64 + 27656;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831722B8"))) PPC_WEAK_FUNC(sub_831722B8);
PPC_FUNC_IMPL(__imp__sub_831722B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-26796
	ctx.r4.s64 = ctx.r11.s64 + -26796;
	// addi r3,r10,24760
	ctx.r3.s64 = ctx.r10.s64 + 24760;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831722D0"))) PPC_WEAK_FUNC(sub_831722D0);
PPC_FUNC_IMPL(__imp__sub_831722D0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32250
	ctx.r11.s64 = -2113536000;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,17252
	ctx.r4.s64 = ctx.r11.s64 + 17252;
	// addi r3,r10,24992
	ctx.r3.s64 = ctx.r10.s64 + 24992;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831722E8"))) PPC_WEAK_FUNC(sub_831722E8);
PPC_FUNC_IMPL(__imp__sub_831722E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,15260
	ctx.r4.s64 = ctx.r11.s64 + 15260;
	// addi r3,r10,24880
	ctx.r3.s64 = ctx.r10.s64 + 24880;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172300"))) PPC_WEAK_FUNC(sub_83172300);
PPC_FUNC_IMPL(__imp__sub_83172300) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,3892
	ctx.r4.s64 = ctx.r11.s64 + 3892;
	// addi r3,r10,27760
	ctx.r3.s64 = ctx.r10.s64 + 27760;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172318"))) PPC_WEAK_FUNC(sub_83172318);
PPC_FUNC_IMPL(__imp__sub_83172318) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,27740
	ctx.r3.s64 = ctx.r11.s64 + 27740;
	// b 0x82d8f028
	sub_82D8F028(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172324"))) PPC_WEAK_FUNC(sub_83172324);
PPC_FUNC_IMPL(__imp__sub_83172324) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172328"))) PPC_WEAK_FUNC(sub_83172328);
PPC_FUNC_IMPL(__imp__sub_83172328) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,24616
	ctx.r3.s64 = ctx.r11.s64 + 24616;
	// b 0x82d8f028
	sub_82D8F028(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172334"))) PPC_WEAK_FUNC(sub_83172334);
PPC_FUNC_IMPL(__imp__sub_83172334) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172338"))) PPC_WEAK_FUNC(sub_83172338);
PPC_FUNC_IMPL(__imp__sub_83172338) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// lis r10,-32704
	ctx.r10.s64 = -2143289344;
	// lis r9,2052
	ctx.r9.s64 = 134479872;
	// addi r8,r1,-16
	ctx.r8.s64 = ctx.r1.s64 + -16;
	// addi r7,r11,24864
	ctx.r7.s64 = ctx.r11.s64 + 24864;
	// ori r10,r10,8208
	ctx.r10.u64 = ctx.r10.u64 | 8208;
	// ori r11,r9,513
	ctx.r11.u64 = ctx.r9.u64 | 513;
	// stw r10,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r10.u32);
	// stw r11,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r11.u32);
	// stw r10,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r10.u32);
	// stw r11,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r11.u32);
	// lvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r7
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83172370"))) PPC_WEAK_FUNC(sub_83172370);
PPC_FUNC_IMPL(__imp__sub_83172370) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// lis r10,8
	ctx.r10.s64 = 524288;
	// addi r9,r1,-16
	ctx.r9.s64 = ctx.r1.s64 + -16;
	// addi r8,r11,24688
	ctx.r8.s64 = ctx.r11.s64 + 24688;
	// ori r11,r10,4120
	ctx.r11.u64 = ctx.r10.u64 | 4120;
	// stw r11,-16(r1)
	PPC_STORE_U32(ctx.r1.u32 + -16, ctx.r11.u32);
	// stw r11,-12(r1)
	PPC_STORE_U32(ctx.r1.u32 + -12, ctx.r11.u32);
	// stw r11,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r11.u32);
	// stw r11,-4(r1)
	PPC_STORE_U32(ctx.r1.u32 + -4, ctx.r11.u32);
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831723A0"))) PPC_WEAK_FUNC(sub_831723A0);
PPC_FUNC_IMPL(__imp__sub_831723A0) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// bl 0x82bcb918
	ctx.lr = 0x831723B0;
	sub_82BCB918(ctx, base);
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// li r11,0
	ctx.r11.s64 = 0;
	// addi r7,r8,24928
	ctx.r7.s64 = ctx.r8.s64 + 24928;
	// li r10,0
	ctx.r10.s64 = 0;
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r11,24928(r8)
	PPC_STORE_U32(ctx.r8.u32 + 24928, ctx.r11.u32);
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// stw r3,12(r7)
	PPC_STORE_U32(ctx.r7.u32 + 12, ctx.r3.u32);
	// addi r3,r6,-18280
	ctx.r3.s64 = ctx.r6.s64 + -18280;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r9,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r9.u32);
	// bl 0x82ae4088
	ctx.lr = 0x831723E0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831723F0"))) PPC_WEAK_FUNC(sub_831723F0);
PPC_FUNC_IMPL(__imp__sub_831723F0) {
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
	ctx.lr = 0x83172420;
	sub_82BBD8A8(ctx, base);
	// lis r31,-31940
	ctx.r31.s64 = -2093219840;
	// addi r4,r1,80
	ctx.r4.s64 = ctx.r1.s64 + 80;
	// addi r3,r31,28016
	ctx.r3.s64 = ctx.r31.s64 + 28016;
	// bl 0x82bf2250
	ctx.lr = 0x83172430;
	sub_82BF2250(ctx, base);
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r11,r11,-30872
	ctx.r11.s64 = ctx.r11.s64 + -30872;
	// addi r3,r9,-18296
	ctx.r3.s64 = ctx.r9.s64 + -18296;
	// stw r11,28016(r31)
	PPC_STORE_U32(ctx.r31.u32 + 28016, ctx.r11.u32);
	// bl 0x82ae4088
	ctx.lr = 0x83172448;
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

__attribute__((alias("__imp__sub_8317245C"))) PPC_WEAK_FUNC(sub_8317245C);
PPC_FUNC_IMPL(__imp__sub_8317245C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172460"))) PPC_WEAK_FUNC(sub_83172460);
PPC_FUNC_IMPL(__imp__sub_83172460) {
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
	// addi r5,r11,28384
	ctx.r5.s64 = ctx.r11.s64 + 28384;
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

__attribute__((alias("__imp__sub_831724A8"))) PPC_WEAK_FUNC(sub_831724A8);
PPC_FUNC_IMPL(__imp__sub_831724A8) {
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
	// addi r5,r11,28304
	ctx.r5.s64 = ctx.r11.s64 + 28304;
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

__attribute__((alias("__imp__sub_831724F0"))) PPC_WEAK_FUNC(sub_831724F0);
PPC_FUNC_IMPL(__imp__sub_831724F0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,28400
	ctx.r8.s64 = ctx.r10.s64 + 28400;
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

__attribute__((alias("__imp__sub_83172510"))) PPC_WEAK_FUNC(sub_83172510);
PPC_FUNC_IMPL(__imp__sub_83172510) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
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

__attribute__((alias("__imp__sub_83172530"))) PPC_WEAK_FUNC(sub_83172530);
PPC_FUNC_IMPL(__imp__sub_83172530) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,28176
	ctx.r8.s64 = ctx.r10.s64 + 28176;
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

__attribute__((alias("__imp__sub_83172550"))) PPC_WEAK_FUNC(sub_83172550);
PPC_FUNC_IMPL(__imp__sub_83172550) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,28368
	ctx.r8.s64 = ctx.r10.s64 + 28368;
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

__attribute__((alias("__imp__sub_83172570"))) PPC_WEAK_FUNC(sub_83172570);
PPC_FUNC_IMPL(__imp__sub_83172570) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,28288
	ctx.r8.s64 = ctx.r10.s64 + 28288;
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

__attribute__((alias("__imp__sub_83172590"))) PPC_WEAK_FUNC(sub_83172590);
PPC_FUNC_IMPL(__imp__sub_83172590) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,28272
	ctx.r8.s64 = ctx.r10.s64 + 28272;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831725AC"))) PPC_WEAK_FUNC(sub_831725AC);
PPC_FUNC_IMPL(__imp__sub_831725AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831725B0"))) PPC_WEAK_FUNC(sub_831725B0);
PPC_FUNC_IMPL(__imp__sub_831725B0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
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

__attribute__((alias("__imp__sub_831725D0"))) PPC_WEAK_FUNC(sub_831725D0);
PPC_FUNC_IMPL(__imp__sub_831725D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,-26732
	ctx.r9.s64 = ctx.r11.s64 + -26732;
	// addi r8,r10,28064
	ctx.r8.s64 = ctx.r10.s64 + 28064;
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

__attribute__((alias("__imp__sub_831725F0"))) PPC_WEAK_FUNC(sub_831725F0);
PPC_FUNC_IMPL(__imp__sub_831725F0) {
	PPC_FUNC_PROLOGUE();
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
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r11,28080
	ctx.r3.s64 = ctx.r11.s64 + 28080;
	// bl 0x82d33638
	ctx.lr = 0x8317260C;
	sub_82D33638(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-18264
	ctx.r3.s64 = ctx.r10.s64 + -18264;
	// bl 0x82ae4088
	ctx.lr = 0x83172618;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83172628"))) PPC_WEAK_FUNC(sub_83172628);
PPC_FUNC_IMPL(__imp__sub_83172628) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,28080
	ctx.r4.s64 = ctx.r11.s64 + 28080;
	// addi r3,r10,28192
	ctx.r3.s64 = ctx.r10.s64 + 28192;
	// bl 0x82d33638
	ctx.lr = 0x83172648;
	sub_82D33638(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-18248
	ctx.r3.s64 = ctx.r9.s64 + -18248;
	// bl 0x82ae4088
	ctx.lr = 0x83172654;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83172664"))) PPC_WEAK_FUNC(sub_83172664);
PPC_FUNC_IMPL(__imp__sub_83172664) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172668"))) PPC_WEAK_FUNC(sub_83172668);
PPC_FUNC_IMPL(__imp__sub_83172668) {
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
	// addi r5,r11,28608
	ctx.r5.s64 = ctx.r11.s64 + 28608;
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

__attribute__((alias("__imp__sub_831726B0"))) PPC_WEAK_FUNC(sub_831726B0);
PPC_FUNC_IMPL(__imp__sub_831726B0) {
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
	// addi r5,r11,28544
	ctx.r5.s64 = ctx.r11.s64 + 28544;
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

__attribute__((alias("__imp__sub_831726F8"))) PPC_WEAK_FUNC(sub_831726F8);
PPC_FUNC_IMPL(__imp__sub_831726F8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,28464
	ctx.r3.s64 = ctx.r11.s64 + 28464;
	// bl 0x82bbe9b8
	ctx.lr = 0x83172710;
	sub_82BBE9B8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-18232
	ctx.r3.s64 = ctx.r10.s64 + -18232;
	// bl 0x82ae4088
	ctx.lr = 0x8317271C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317272C"))) PPC_WEAK_FUNC(sub_8317272C);
PPC_FUNC_IMPL(__imp__sub_8317272C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172730"))) PPC_WEAK_FUNC(sub_83172730);
PPC_FUNC_IMPL(__imp__sub_83172730) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,28624
	ctx.r3.s64 = ctx.r11.s64 + 28624;
	// bl 0x82bbe9b8
	ctx.lr = 0x83172748;
	sub_82BBE9B8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-18216
	ctx.r3.s64 = ctx.r10.s64 + -18216;
	// bl 0x82ae4088
	ctx.lr = 0x83172754;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83172764"))) PPC_WEAK_FUNC(sub_83172764);
PPC_FUNC_IMPL(__imp__sub_83172764) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172768"))) PPC_WEAK_FUNC(sub_83172768);
PPC_FUNC_IMPL(__imp__sub_83172768) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,28656
	ctx.r8.s64 = ctx.r10.s64 + 28656;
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

__attribute__((alias("__imp__sub_83172788"))) PPC_WEAK_FUNC(sub_83172788);
PPC_FUNC_IMPL(__imp__sub_83172788) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,28560
	ctx.r8.s64 = ctx.r10.s64 + 28560;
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

__attribute__((alias("__imp__sub_831727A8"))) PPC_WEAK_FUNC(sub_831727A8);
PPC_FUNC_IMPL(__imp__sub_831727A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,28496
	ctx.r8.s64 = ctx.r10.s64 + 28496;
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

__attribute__((alias("__imp__sub_831727C8"))) PPC_WEAK_FUNC(sub_831727C8);
PPC_FUNC_IMPL(__imp__sub_831727C8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,28592
	ctx.r8.s64 = ctx.r10.s64 + 28592;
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

__attribute__((alias("__imp__sub_831727E8"))) PPC_WEAK_FUNC(sub_831727E8);
PPC_FUNC_IMPL(__imp__sub_831727E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,28528
	ctx.r8.s64 = ctx.r10.s64 + 28528;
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

__attribute__((alias("__imp__sub_83172808"))) PPC_WEAK_FUNC(sub_83172808);
PPC_FUNC_IMPL(__imp__sub_83172808) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,28512
	ctx.r8.s64 = ctx.r10.s64 + 28512;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83172824"))) PPC_WEAK_FUNC(sub_83172824);
PPC_FUNC_IMPL(__imp__sub_83172824) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172828"))) PPC_WEAK_FUNC(sub_83172828);
PPC_FUNC_IMPL(__imp__sub_83172828) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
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

__attribute__((alias("__imp__sub_83172848"))) PPC_WEAK_FUNC(sub_83172848);
PPC_FUNC_IMPL(__imp__sub_83172848) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,28448
	ctx.r8.s64 = ctx.r10.s64 + 28448;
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

__attribute__((alias("__imp__sub_83172868"))) PPC_WEAK_FUNC(sub_83172868);
PPC_FUNC_IMPL(__imp__sub_83172868) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-32035
	ctx.r11.s64 = -2099445760;
	// addi r3,r11,4632
	ctx.r3.s64 = ctx.r11.s64 + 4632;
	// bl 0x82bbc2f8
	ctx.lr = 0x83172880;
	sub_82BBC2F8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-18184
	ctx.r3.s64 = ctx.r10.s64 + -18184;
	// bl 0x82ae4088
	ctx.lr = 0x8317288C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317289C"))) PPC_WEAK_FUNC(sub_8317289C);
PPC_FUNC_IMPL(__imp__sub_8317289C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831728A0"))) PPC_WEAK_FUNC(sub_831728A0);
PPC_FUNC_IMPL(__imp__sub_831728A0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,28688
	ctx.r3.s64 = ctx.r11.s64 + 28688;
	// bl 0x82dd5b90
	ctx.lr = 0x831728B8;
	sub_82DD5B90(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-18200
	ctx.r3.s64 = ctx.r10.s64 + -18200;
	// bl 0x82ae4088
	ctx.lr = 0x831728C4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831728D4"))) PPC_WEAK_FUNC(sub_831728D4);
PPC_FUNC_IMPL(__imp__sub_831728D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831728D8"))) PPC_WEAK_FUNC(sub_831728D8);
PPC_FUNC_IMPL(__imp__sub_831728D8) {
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
	// addi r5,r11,29968
	ctx.r5.s64 = ctx.r11.s64 + 29968;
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

__attribute__((alias("__imp__sub_83172920"))) PPC_WEAK_FUNC(sub_83172920);
PPC_FUNC_IMPL(__imp__sub_83172920) {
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
	// addi r5,r11,29760
	ctx.r5.s64 = ctx.r11.s64 + 29760;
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

__attribute__((alias("__imp__sub_83172968"))) PPC_WEAK_FUNC(sub_83172968);
PPC_FUNC_IMPL(__imp__sub_83172968) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,30032
	ctx.r8.s64 = ctx.r10.s64 + 30032;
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

__attribute__((alias("__imp__sub_83172988"))) PPC_WEAK_FUNC(sub_83172988);
PPC_FUNC_IMPL(__imp__sub_83172988) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,29792
	ctx.r8.s64 = ctx.r10.s64 + 29792;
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

__attribute__((alias("__imp__sub_831729A8"))) PPC_WEAK_FUNC(sub_831729A8);
PPC_FUNC_IMPL(__imp__sub_831729A8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,29344
	ctx.r8.s64 = ctx.r10.s64 + 29344;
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

__attribute__((alias("__imp__sub_831729C8"))) PPC_WEAK_FUNC(sub_831729C8);
PPC_FUNC_IMPL(__imp__sub_831729C8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,29840
	ctx.r8.s64 = ctx.r10.s64 + 29840;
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

__attribute__((alias("__imp__sub_831729E8"))) PPC_WEAK_FUNC(sub_831729E8);
PPC_FUNC_IMPL(__imp__sub_831729E8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,29408
	ctx.r8.s64 = ctx.r10.s64 + 29408;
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

__attribute__((alias("__imp__sub_83172A08"))) PPC_WEAK_FUNC(sub_83172A08);
PPC_FUNC_IMPL(__imp__sub_83172A08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,29360
	ctx.r8.s64 = ctx.r10.s64 + 29360;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83172A24"))) PPC_WEAK_FUNC(sub_83172A24);
PPC_FUNC_IMPL(__imp__sub_83172A24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172A28"))) PPC_WEAK_FUNC(sub_83172A28);
PPC_FUNC_IMPL(__imp__sub_83172A28) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,29824
	ctx.r8.s64 = ctx.r10.s64 + 29824;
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

__attribute__((alias("__imp__sub_83172A48"))) PPC_WEAK_FUNC(sub_83172A48);
PPC_FUNC_IMPL(__imp__sub_83172A48) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,29248
	ctx.r8.s64 = ctx.r10.s64 + 29248;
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

__attribute__((alias("__imp__sub_83172A68"))) PPC_WEAK_FUNC(sub_83172A68);
PPC_FUNC_IMPL(__imp__sub_83172A68) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34cc
	ctx.lr = 0x83172A70;
	__savegprlr_29(ctx, base);
	// stwu r1,-112(r1)
	ea = -112 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31955
	ctx.r11.s64 = -2094202880;
	// li r31,3
	ctx.r31.s64 = 3;
	// addi r29,r11,-31152
	ctx.r29.s64 = ctx.r11.s64 + -31152;
	// addi r30,r29,108
	ctx.r30.s64 = ctx.r29.s64 + 108;
loc_83172A84:
	// li r5,36
	ctx.r5.s64 = 36;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r30
	ctx.r3.u64 = ctx.r30.u64;
	// bl 0x82af89b8
	ctx.lr = 0x83172A94;
	sub_82AF89B8(ctx, base);
	// addic. r31,r31,-1
	ctx.xer.ca = ctx.r31.u32 > 0;
	ctx.r31.s64 = ctx.r31.s64 + -1;
	ctx.cr0.compare<int32_t>(ctx.r31.s32, 0, ctx.xer);
	// addi r30,r30,36
	ctx.r30.s64 = ctx.r30.s64 + 36;
	// bge 0x83172a84
	if (!ctx.cr0.lt) goto loc_83172A84;
	// li r5,36
	ctx.r5.s64 = 36;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r29,252
	ctx.r3.s64 = ctx.r29.s64 + 252;
	// bl 0x82af89b8
	ctx.lr = 0x83172AB0;
	sub_82AF89B8(ctx, base);
	// li r11,0
	ctx.r11.s64 = 0;
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// stb r11,2352(r29)
	PPC_STORE_U8(ctx.r29.u32 + 2352, ctx.r11.u8);
	// bl 0x82dd7388
	ctx.lr = 0x83172AC0;
	sub_82DD7388(ctx, base);
	// mr r3,r29
	ctx.r3.u64 = ctx.r29.u64;
	// bl 0x82dd9f38
	ctx.lr = 0x83172AC8;
	sub_82DD9F38(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-18144
	ctx.r3.s64 = ctx.r11.s64 + -18144;
	// bl 0x82ae4088
	ctx.lr = 0x83172AD4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,112
	ctx.r1.s64 = ctx.r1.s64 + 112;
	// b 0x82ae351c
	__restgprlr_29(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172ADC"))) PPC_WEAK_FUNC(sub_83172ADC);
PPC_FUNC_IMPL(__imp__sub_83172ADC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172AE0"))) PPC_WEAK_FUNC(sub_83172AE0);
PPC_FUNC_IMPL(__imp__sub_83172AE0) {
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
	// li r5,1
	ctx.r5.s64 = 1;
	// addi r31,r11,29896
	ctx.r31.s64 = ctx.r11.s64 + 29896;
	// li r4,0
	ctx.r4.s64 = 0;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82bbd0b0
	ctx.lr = 0x83172B08;
	sub_82BBD0B0(ctx, base);
	// li r10,7
	ctx.r10.s64 = 7;
	// li r9,0
	ctx.r9.s64 = 0;
	// addi r11,r31,8
	ctx.r11.s64 = ctx.r31.s64 + 8;
	// stw r9,8(r31)
	PPC_STORE_U32(ctx.r31.u32 + 8, ctx.r9.u32);
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
loc_83172B1C:
	// stwu r9,4(r11)
	ea = 4 + ctx.r11.u32;
	PPC_STORE_U32(ea, ctx.r9.u32);
	ctx.r11.u32 = ea;
	// bdnz 0x83172b1c
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_83172B1C;
	// li r11,-1
	ctx.r11.s64 = -1;
	// li r10,-1
	ctx.r10.s64 = -1;
	// stw r11,40(r31)
	PPC_STORE_U32(ctx.r31.u32 + 40, ctx.r11.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// li r11,0
	ctx.r11.s64 = 0;
	// stw r10,44(r31)
	PPC_STORE_U32(ctx.r31.u32 + 44, ctx.r10.u32);
	// stw r9,48(r31)
	PPC_STORE_U32(ctx.r31.u32 + 48, ctx.r9.u32);
	// li r5,28
	ctx.r5.s64 = 28;
	// stw r11,52(r31)
	PPC_STORE_U32(ctx.r31.u32 + 52, ctx.r11.u32);
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r3,r31,12
	ctx.r3.s64 = ctx.r31.s64 + 12;
	// bl 0x82af89b8
	ctx.lr = 0x83172B54;
	sub_82AF89B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-18136
	ctx.r3.s64 = ctx.r11.s64 + -18136;
	// bl 0x82ae4088
	ctx.lr = 0x83172B60;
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

__attribute__((alias("__imp__sub_83172B74"))) PPC_WEAK_FUNC(sub_83172B74);
PPC_FUNC_IMPL(__imp__sub_83172B74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172B78"))) PPC_WEAK_FUNC(sub_83172B78);
PPC_FUNC_IMPL(__imp__sub_83172B78) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14528
	ctx.r4.s64 = ctx.r11.s64 + -14528;
	// addi r3,r10,29808
	ctx.r3.s64 = ctx.r10.s64 + 29808;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172B90"))) PPC_WEAK_FUNC(sub_83172B90);
PPC_FUNC_IMPL(__imp__sub_83172B90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14516
	ctx.r4.s64 = ctx.r11.s64 + -14516;
	// addi r3,r10,30096
	ctx.r3.s64 = ctx.r10.s64 + 30096;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172BA8"))) PPC_WEAK_FUNC(sub_83172BA8);
PPC_FUNC_IMPL(__imp__sub_83172BA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,13180
	ctx.r4.s64 = ctx.r11.s64 + 13180;
	// addi r3,r10,29440
	ctx.r3.s64 = ctx.r10.s64 + 29440;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172BC0"))) PPC_WEAK_FUNC(sub_83172BC0);
PPC_FUNC_IMPL(__imp__sub_83172BC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14508
	ctx.r4.s64 = ctx.r11.s64 + -14508;
	// addi r3,r10,29312
	ctx.r3.s64 = ctx.r10.s64 + 29312;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172BD8"))) PPC_WEAK_FUNC(sub_83172BD8);
PPC_FUNC_IMPL(__imp__sub_83172BD8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14496
	ctx.r4.s64 = ctx.r11.s64 + -14496;
	// addi r3,r10,29712
	ctx.r3.s64 = ctx.r10.s64 + 29712;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172BF0"))) PPC_WEAK_FUNC(sub_83172BF0);
PPC_FUNC_IMPL(__imp__sub_83172BF0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14480
	ctx.r4.s64 = ctx.r11.s64 + -14480;
	// addi r3,r10,29264
	ctx.r3.s64 = ctx.r10.s64 + 29264;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172C08"))) PPC_WEAK_FUNC(sub_83172C08);
PPC_FUNC_IMPL(__imp__sub_83172C08) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14468
	ctx.r4.s64 = ctx.r11.s64 + -14468;
	// addi r3,r10,29328
	ctx.r3.s64 = ctx.r10.s64 + 29328;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172C20"))) PPC_WEAK_FUNC(sub_83172C20);
PPC_FUNC_IMPL(__imp__sub_83172C20) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,17088
	ctx.r4.s64 = ctx.r11.s64 + 17088;
	// addi r3,r10,29776
	ctx.r3.s64 = ctx.r10.s64 + 29776;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172C38"))) PPC_WEAK_FUNC(sub_83172C38);
PPC_FUNC_IMPL(__imp__sub_83172C38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-29944
	ctx.r4.s64 = ctx.r11.s64 + -29944;
	// addi r3,r10,29280
	ctx.r3.s64 = ctx.r10.s64 + 29280;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172C50"))) PPC_WEAK_FUNC(sub_83172C50);
PPC_FUNC_IMPL(__imp__sub_83172C50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14452
	ctx.r4.s64 = ctx.r11.s64 + -14452;
	// addi r3,r10,30064
	ctx.r3.s64 = ctx.r10.s64 + 30064;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172C68"))) PPC_WEAK_FUNC(sub_83172C68);
PPC_FUNC_IMPL(__imp__sub_83172C68) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14440
	ctx.r4.s64 = ctx.r11.s64 + -14440;
	// addi r3,r10,30048
	ctx.r3.s64 = ctx.r10.s64 + 30048;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172C80"))) PPC_WEAK_FUNC(sub_83172C80);
PPC_FUNC_IMPL(__imp__sub_83172C80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14424
	ctx.r4.s64 = ctx.r11.s64 + -14424;
	// addi r3,r10,30000
	ctx.r3.s64 = ctx.r10.s64 + 30000;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172C98"))) PPC_WEAK_FUNC(sub_83172C98);
PPC_FUNC_IMPL(__imp__sub_83172C98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14516
	ctx.r4.s64 = ctx.r11.s64 + -14516;
	// addi r3,r10,30016
	ctx.r3.s64 = ctx.r10.s64 + 30016;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172CB0"))) PPC_WEAK_FUNC(sub_83172CB0);
PPC_FUNC_IMPL(__imp__sub_83172CB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,17688
	ctx.r4.s64 = ctx.r11.s64 + 17688;
	// addi r3,r10,30080
	ctx.r3.s64 = ctx.r10.s64 + 30080;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172CC8"))) PPC_WEAK_FUNC(sub_83172CC8);
PPC_FUNC_IMPL(__imp__sub_83172CC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14516
	ctx.r4.s64 = ctx.r11.s64 + -14516;
	// addi r3,r10,29984
	ctx.r3.s64 = ctx.r10.s64 + 29984;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172CE0"))) PPC_WEAK_FUNC(sub_83172CE0);
PPC_FUNC_IMPL(__imp__sub_83172CE0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-5804
	ctx.r4.s64 = ctx.r11.s64 + -5804;
	// addi r3,r10,29376
	ctx.r3.s64 = ctx.r10.s64 + 29376;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172CF8"))) PPC_WEAK_FUNC(sub_83172CF8);
PPC_FUNC_IMPL(__imp__sub_83172CF8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-5816
	ctx.r4.s64 = ctx.r11.s64 + -5816;
	// addi r3,r10,29880
	ctx.r3.s64 = ctx.r10.s64 + 29880;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172D10"))) PPC_WEAK_FUNC(sub_83172D10);
PPC_FUNC_IMPL(__imp__sub_83172D10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,17688
	ctx.r4.s64 = ctx.r11.s64 + 17688;
	// addi r3,r10,29952
	ctx.r3.s64 = ctx.r10.s64 + 29952;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172D28"))) PPC_WEAK_FUNC(sub_83172D28);
PPC_FUNC_IMPL(__imp__sub_83172D28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,13172
	ctx.r4.s64 = ctx.r11.s64 + 13172;
	// addi r3,r10,29424
	ctx.r3.s64 = ctx.r10.s64 + 29424;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172D40"))) PPC_WEAK_FUNC(sub_83172D40);
PPC_FUNC_IMPL(__imp__sub_83172D40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,13180
	ctx.r4.s64 = ctx.r11.s64 + 13180;
	// addi r3,r10,29296
	ctx.r3.s64 = ctx.r10.s64 + 29296;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172D58"))) PPC_WEAK_FUNC(sub_83172D58);
PPC_FUNC_IMPL(__imp__sub_83172D58) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14516
	ctx.r4.s64 = ctx.r11.s64 + -14516;
	// addi r3,r10,29864
	ctx.r3.s64 = ctx.r10.s64 + 29864;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172D70"))) PPC_WEAK_FUNC(sub_83172D70);
PPC_FUNC_IMPL(__imp__sub_83172D70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14528
	ctx.r4.s64 = ctx.r11.s64 + -14528;
	// addi r3,r10,29744
	ctx.r3.s64 = ctx.r10.s64 + 29744;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172D88"))) PPC_WEAK_FUNC(sub_83172D88);
PPC_FUNC_IMPL(__imp__sub_83172D88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14516
	ctx.r4.s64 = ctx.r11.s64 + -14516;
	// addi r3,r10,29392
	ctx.r3.s64 = ctx.r10.s64 + 29392;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172DA0"))) PPC_WEAK_FUNC(sub_83172DA0);
PPC_FUNC_IMPL(__imp__sub_83172DA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r4,r11,-14408
	ctx.r4.s64 = ctx.r11.s64 + -14408;
	// addi r3,r10,29728
	ctx.r3.s64 = ctx.r10.s64 + 29728;
	// li r5,16
	ctx.r5.s64 = 16;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172DB8"))) PPC_WEAK_FUNC(sub_83172DB8);
PPC_FUNC_IMPL(__imp__sub_83172DB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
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
	// addi r5,r11,-32176
	ctx.r5.s64 = ctx.r11.s64 + -32176;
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

__attribute__((alias("__imp__sub_83172E00"))) PPC_WEAK_FUNC(sub_83172E00);
PPC_FUNC_IMPL(__imp__sub_83172E00) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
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
	// addi r5,r11,-32240
	ctx.r5.s64 = ctx.r11.s64 + -32240;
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

__attribute__((alias("__imp__sub_83172E48"))) PPC_WEAK_FUNC(sub_83172E48);
PPC_FUNC_IMPL(__imp__sub_83172E48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
	// li r10,0
	ctx.r10.s64 = 0;
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-18120
	ctx.r3.s64 = ctx.r9.s64 + -18120;
	// stw r10,-32312(r11)
	PPC_STORE_U32(ctx.r11.u32 + -32312, ctx.r10.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83172E60"))) PPC_WEAK_FUNC(sub_83172E60);
PPC_FUNC_IMPL(__imp__sub_83172E60) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
	// addi r3,r11,-32144
	ctx.r3.s64 = ctx.r11.s64 + -32144;
	// bl 0x82def3e0
	ctx.lr = 0x83172E78;
	sub_82DEF3E0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-18112
	ctx.r3.s64 = ctx.r10.s64 + -18112;
	// bl 0x82ae4088
	ctx.lr = 0x83172E84;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83172E94"))) PPC_WEAK_FUNC(sub_83172E94);
PPC_FUNC_IMPL(__imp__sub_83172E94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172E98"))) PPC_WEAK_FUNC(sub_83172E98);
PPC_FUNC_IMPL(__imp__sub_83172E98) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,-32160
	ctx.r8.s64 = ctx.r10.s64 + -32160;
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

__attribute__((alias("__imp__sub_83172EB8"))) PPC_WEAK_FUNC(sub_83172EB8);
PPC_FUNC_IMPL(__imp__sub_83172EB8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-32224
	ctx.r8.s64 = ctx.r10.s64 + -32224;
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

__attribute__((alias("__imp__sub_83172ED8"))) PPC_WEAK_FUNC(sub_83172ED8);
PPC_FUNC_IMPL(__imp__sub_83172ED8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,-32288
	ctx.r8.s64 = ctx.r10.s64 + -32288;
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

__attribute__((alias("__imp__sub_83172EF8"))) PPC_WEAK_FUNC(sub_83172EF8);
PPC_FUNC_IMPL(__imp__sub_83172EF8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32239
	ctx.r11.s64 = -2112815104;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,-14324
	ctx.r9.s64 = ctx.r11.s64 + -14324;
	// addi r8,r10,-32192
	ctx.r8.s64 = ctx.r10.s64 + -32192;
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

__attribute__((alias("__imp__sub_83172F18"))) PPC_WEAK_FUNC(sub_83172F18);
PPC_FUNC_IMPL(__imp__sub_83172F18) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,-32256
	ctx.r8.s64 = ctx.r10.s64 + -32256;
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

__attribute__((alias("__imp__sub_83172F38"))) PPC_WEAK_FUNC(sub_83172F38);
PPC_FUNC_IMPL(__imp__sub_83172F38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-32272
	ctx.r8.s64 = ctx.r10.s64 + -32272;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83172F54"))) PPC_WEAK_FUNC(sub_83172F54);
PPC_FUNC_IMPL(__imp__sub_83172F54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83172F58"))) PPC_WEAK_FUNC(sub_83172F58);
PPC_FUNC_IMPL(__imp__sub_83172F58) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-32208
	ctx.r8.s64 = ctx.r10.s64 + -32208;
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

__attribute__((alias("__imp__sub_83172F78"))) PPC_WEAK_FUNC(sub_83172F78);
PPC_FUNC_IMPL(__imp__sub_83172F78) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-32304
	ctx.r8.s64 = ctx.r10.s64 + -32304;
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

__attribute__((alias("__imp__sub_83172F98"))) PPC_WEAK_FUNC(sub_83172F98);
PPC_FUNC_IMPL(__imp__sub_83172F98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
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
	// addi r5,r11,-31824
	ctx.r5.s64 = ctx.r11.s64 + -31824;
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

__attribute__((alias("__imp__sub_83172FE0"))) PPC_WEAK_FUNC(sub_83172FE0);
PPC_FUNC_IMPL(__imp__sub_83172FE0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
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
	// addi r5,r11,-31840
	ctx.r5.s64 = ctx.r11.s64 + -31840;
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

__attribute__((alias("__imp__sub_83173028"))) PPC_WEAK_FUNC(sub_83173028);
PPC_FUNC_IMPL(__imp__sub_83173028) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-96(r1)
	ea = -96 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
	// addi r3,r11,-31808
	ctx.r3.s64 = ctx.r11.s64 + -31808;
	// bl 0x82cf60b8
	ctx.lr = 0x83173040;
	sub_82CF60B8(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-18048
	ctx.r3.s64 = ctx.r10.s64 + -18048;
	// bl 0x82ae4088
	ctx.lr = 0x8317304C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317305C"))) PPC_WEAK_FUNC(sub_8317305C);
PPC_FUNC_IMPL(__imp__sub_8317305C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83173060"))) PPC_WEAK_FUNC(sub_83173060);
PPC_FUNC_IMPL(__imp__sub_83173060) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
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
	// addi r5,r11,-30992
	ctx.r5.s64 = ctx.r11.s64 + -30992;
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

__attribute__((alias("__imp__sub_831730A8"))) PPC_WEAK_FUNC(sub_831730A8);
PPC_FUNC_IMPL(__imp__sub_831730A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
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
	// addi r5,r11,-31088
	ctx.r5.s64 = ctx.r11.s64 + -31088;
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

__attribute__((alias("__imp__sub_831730F0"))) PPC_WEAK_FUNC(sub_831730F0);
PPC_FUNC_IMPL(__imp__sub_831730F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-31520
	ctx.r5.s64 = ctx.r11.s64 + -31520;
	// addi r4,r10,-6628
	ctx.r4.s64 = ctx.r10.s64 + -6628;
	// addi r3,r9,-30864
	ctx.r3.s64 = ctx.r9.s64 + -30864;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317310C"))) PPC_WEAK_FUNC(sub_8317310C);
PPC_FUNC_IMPL(__imp__sub_8317310C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83173110"))) PPC_WEAK_FUNC(sub_83173110);
PPC_FUNC_IMPL(__imp__sub_83173110) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-31712
	ctx.r5.s64 = ctx.r11.s64 + -31712;
	// addi r4,r10,-6600
	ctx.r4.s64 = ctx.r10.s64 + -6600;
	// addi r3,r9,-31376
	ctx.r3.s64 = ctx.r9.s64 + -31376;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317312C"))) PPC_WEAK_FUNC(sub_8317312C);
PPC_FUNC_IMPL(__imp__sub_8317312C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83173130"))) PPC_WEAK_FUNC(sub_83173130);
PPC_FUNC_IMPL(__imp__sub_83173130) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-31712
	ctx.r5.s64 = ctx.r11.s64 + -31712;
	// addi r4,r10,-6572
	ctx.r4.s64 = ctx.r10.s64 + -6572;
	// addi r3,r9,-31488
	ctx.r3.s64 = ctx.r9.s64 + -31488;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317314C"))) PPC_WEAK_FUNC(sub_8317314C);
PPC_FUNC_IMPL(__imp__sub_8317314C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83173150"))) PPC_WEAK_FUNC(sub_83173150);
PPC_FUNC_IMPL(__imp__sub_83173150) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-31712
	ctx.r5.s64 = ctx.r11.s64 + -31712;
	// addi r4,r10,-6544
	ctx.r4.s64 = ctx.r10.s64 + -6544;
	// addi r3,r9,-31552
	ctx.r3.s64 = ctx.r9.s64 + -31552;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317316C"))) PPC_WEAK_FUNC(sub_8317316C);
PPC_FUNC_IMPL(__imp__sub_8317316C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83173170"))) PPC_WEAK_FUNC(sub_83173170);
PPC_FUNC_IMPL(__imp__sub_83173170) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-10304
	ctx.r5.s64 = ctx.r11.s64 + -10304;
	// addi r4,r10,-6512
	ctx.r4.s64 = ctx.r10.s64 + -6512;
	// addi r3,r9,-31520
	ctx.r3.s64 = ctx.r9.s64 + -31520;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317318C"))) PPC_WEAK_FUNC(sub_8317318C);
PPC_FUNC_IMPL(__imp__sub_8317318C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83173190"))) PPC_WEAK_FUNC(sub_83173190);
PPC_FUNC_IMPL(__imp__sub_83173190) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-10304
	ctx.r5.s64 = ctx.r11.s64 + -10304;
	// addi r4,r10,-6492
	ctx.r4.s64 = ctx.r10.s64 + -6492;
	// addi r3,r9,-31232
	ctx.r3.s64 = ctx.r9.s64 + -31232;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831731AC"))) PPC_WEAK_FUNC(sub_831731AC);
PPC_FUNC_IMPL(__imp__sub_831731AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831731B0"))) PPC_WEAK_FUNC(sub_831731B0);
PPC_FUNC_IMPL(__imp__sub_831731B0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-31232
	ctx.r5.s64 = ctx.r11.s64 + -31232;
	// addi r4,r10,-6464
	ctx.r4.s64 = ctx.r10.s64 + -6464;
	// addi r3,r9,-30944
	ctx.r3.s64 = ctx.r9.s64 + -30944;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831731CC"))) PPC_WEAK_FUNC(sub_831731CC);
PPC_FUNC_IMPL(__imp__sub_831731CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831731D0"))) PPC_WEAK_FUNC(sub_831731D0);
PPC_FUNC_IMPL(__imp__sub_831731D0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-10304
	ctx.r5.s64 = ctx.r11.s64 + -10304;
	// addi r4,r10,-6424
	ctx.r4.s64 = ctx.r10.s64 + -6424;
	// addi r3,r9,-31648
	ctx.r3.s64 = ctx.r9.s64 + -31648;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831731EC"))) PPC_WEAK_FUNC(sub_831731EC);
PPC_FUNC_IMPL(__imp__sub_831731EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831731F0"))) PPC_WEAK_FUNC(sub_831731F0);
PPC_FUNC_IMPL(__imp__sub_831731F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-31648
	ctx.r5.s64 = ctx.r11.s64 + -31648;
	// addi r4,r10,-6400
	ctx.r4.s64 = ctx.r10.s64 + -6400;
	// addi r3,r9,-30832
	ctx.r3.s64 = ctx.r9.s64 + -30832;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317320C"))) PPC_WEAK_FUNC(sub_8317320C);
PPC_FUNC_IMPL(__imp__sub_8317320C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83173210"))) PPC_WEAK_FUNC(sub_83173210);
PPC_FUNC_IMPL(__imp__sub_83173210) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31939
	ctx.r11.s64 = -2093154304;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-31648
	ctx.r5.s64 = ctx.r11.s64 + -31648;
	// addi r4,r10,-6380
	ctx.r4.s64 = ctx.r10.s64 + -6380;
	// addi r3,r9,-30976
	ctx.r3.s64 = ctx.r9.s64 + -30976;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317322C"))) PPC_WEAK_FUNC(sub_8317322C);
PPC_FUNC_IMPL(__imp__sub_8317322C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83173230"))) PPC_WEAK_FUNC(sub_83173230);
PPC_FUNC_IMPL(__imp__sub_83173230) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-10304
	ctx.r5.s64 = ctx.r11.s64 + -10304;
	// addi r4,r10,-6360
	ctx.r4.s64 = ctx.r10.s64 + -6360;
	// addi r3,r9,-31072
	ctx.r3.s64 = ctx.r9.s64 + -31072;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317324C"))) PPC_WEAK_FUNC(sub_8317324C);
PPC_FUNC_IMPL(__imp__sub_8317324C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83173250"))) PPC_WEAK_FUNC(sub_83173250);
PPC_FUNC_IMPL(__imp__sub_83173250) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,17656
	ctx.r9.s64 = ctx.r11.s64 + 17656;
	// addi r8,r10,-30912
	ctx.r8.s64 = ctx.r10.s64 + -30912;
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

__attribute__((alias("__imp__sub_83173270"))) PPC_WEAK_FUNC(sub_83173270);
PPC_FUNC_IMPL(__imp__sub_83173270) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,11748
	ctx.r9.s64 = ctx.r11.s64 + 11748;
	// addi r8,r10,-31040
	ctx.r8.s64 = ctx.r10.s64 + -31040;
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

__attribute__((alias("__imp__sub_83173290"))) PPC_WEAK_FUNC(sub_83173290);
PPC_FUNC_IMPL(__imp__sub_83173290) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32248
	ctx.r11.s64 = -2113404928;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,21736
	ctx.r9.s64 = ctx.r11.s64 + 21736;
	// addi r8,r10,-31392
	ctx.r8.s64 = ctx.r10.s64 + -31392;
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

__attribute__((alias("__imp__sub_831732B0"))) PPC_WEAK_FUNC(sub_831732B0);
PPC_FUNC_IMPL(__imp__sub_831732B0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,9844
	ctx.r9.s64 = ctx.r11.s64 + 9844;
	// addi r8,r10,-31008
	ctx.r8.s64 = ctx.r10.s64 + -31008;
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

__attribute__((alias("__imp__sub_831732D0"))) PPC_WEAK_FUNC(sub_831732D0);
PPC_FUNC_IMPL(__imp__sub_831732D0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,17660
	ctx.r9.s64 = ctx.r11.s64 + 17660;
	// addi r8,r10,-31168
	ctx.r8.s64 = ctx.r10.s64 + -31168;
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

__attribute__((alias("__imp__sub_831732F0"))) PPC_WEAK_FUNC(sub_831732F0);
PPC_FUNC_IMPL(__imp__sub_831732F0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,17664
	ctx.r9.s64 = ctx.r11.s64 + 17664;
	// addi r8,r10,-31344
	ctx.r8.s64 = ctx.r10.s64 + -31344;
	// lvx128 v63,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// stvx128 v63,r0,r8
	simde_mm_store_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF)), simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)ctx.v63.u8), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317330C"))) PPC_WEAK_FUNC(sub_8317330C);
PPC_FUNC_IMPL(__imp__sub_8317330C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83173310"))) PPC_WEAK_FUNC(sub_83173310);
PPC_FUNC_IMPL(__imp__sub_83173310) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,17680
	ctx.r9.s64 = ctx.r11.s64 + 17680;
	// addi r8,r10,-31024
	ctx.r8.s64 = ctx.r10.s64 + -31024;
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

__attribute__((alias("__imp__sub_83173330"))) PPC_WEAK_FUNC(sub_83173330);
PPC_FUNC_IMPL(__imp__sub_83173330) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lis r10,-31939
	ctx.r10.s64 = -2093154304;
	// addi r9,r11,9840
	ctx.r9.s64 = ctx.r11.s64 + 9840;
	// addi r8,r10,-31728
	ctx.r8.s64 = ctx.r10.s64 + -31728;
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

__attribute__((alias("__imp__sub_83173350"))) PPC_WEAK_FUNC(sub_83173350);
PPC_FUNC_IMPL(__imp__sub_83173350) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31942
	ctx.r11.s64 = -2093350912;
	// lis r10,-32239
	ctx.r10.s64 = -2112815104;
	// lis r9,-31939
	ctx.r9.s64 = -2093154304;
	// addi r5,r11,-10304
	ctx.r5.s64 = ctx.r11.s64 + -10304;
	// addi r4,r10,-6344
	ctx.r4.s64 = ctx.r10.s64 + -6344;
	// addi r3,r9,-31616
	ctx.r3.s64 = ctx.r9.s64 + -31616;
	// b 0x82bf1ee0
	sub_82BF1EE0(ctx, base);
	return;
}

