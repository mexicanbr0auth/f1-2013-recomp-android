#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_8317AC84"))) PPC_WEAK_FUNC(sub_8317AC84);
PPC_FUNC_IMPL(__imp__sub_8317AC84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AC88"))) PPC_WEAK_FUNC(sub_8317AC88);
PPC_FUNC_IMPL(__imp__sub_8317AC88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,4456
	ctx.r3.s64 = ctx.r11.s64 + 4456;
	// b 0x82d22728
	sub_82D22728(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AC94"))) PPC_WEAK_FUNC(sub_8317AC94);
PPC_FUNC_IMPL(__imp__sub_8317AC94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AC98"))) PPC_WEAK_FUNC(sub_8317AC98);
PPC_FUNC_IMPL(__imp__sub_8317AC98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r3,r11,4544
	ctx.r3.s64 = ctx.r11.s64 + 4544;
	// b 0x82d22728
	sub_82D22728(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317ACA4"))) PPC_WEAK_FUNC(sub_8317ACA4);
PPC_FUNC_IMPL(__imp__sub_8317ACA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317ACA8"))) PPC_WEAK_FUNC(sub_8317ACA8);
PPC_FUNC_IMPL(__imp__sub_8317ACA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,13160
	ctx.r3.s64 = ctx.r11.s64 + 13160;
	// b 0x82d2a818
	sub_82D2A818(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317ACB4"))) PPC_WEAK_FUNC(sub_8317ACB4);
PPC_FUNC_IMPL(__imp__sub_8317ACB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317ACB8"))) PPC_WEAK_FUNC(sub_8317ACB8);
PPC_FUNC_IMPL(__imp__sub_8317ACB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,12488
	ctx.r3.s64 = ctx.r11.s64 + 12488;
	// b 0x82d437c0
	sub_82D437C0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317ACC4"))) PPC_WEAK_FUNC(sub_8317ACC4);
PPC_FUNC_IMPL(__imp__sub_8317ACC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317ACC8"))) PPC_WEAK_FUNC(sub_8317ACC8);
PPC_FUNC_IMPL(__imp__sub_8317ACC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,12676
	ctx.r3.s64 = ctx.r11.s64 + 12676;
	// b 0x82d437c0
	sub_82D437C0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317ACD4"))) PPC_WEAK_FUNC(sub_8317ACD4);
PPC_FUNC_IMPL(__imp__sub_8317ACD4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317ACD8"))) PPC_WEAK_FUNC(sub_8317ACD8);
PPC_FUNC_IMPL(__imp__sub_8317ACD8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,20352
	ctx.r3.s64 = ctx.r10.s64 + 20352;
	// addi r11,r11,7616
	ctx.r11.s64 = ctx.r11.s64 + 7616;
	// stw r11,20352(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20352, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317ACF0"))) PPC_WEAK_FUNC(sub_8317ACF0);
PPC_FUNC_IMPL(__imp__sub_8317ACF0) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317ACF4"))) PPC_WEAK_FUNC(sub_8317ACF4);
PPC_FUNC_IMPL(__imp__sub_8317ACF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317ACF8"))) PPC_WEAK_FUNC(sub_8317ACF8);
PPC_FUNC_IMPL(__imp__sub_8317ACF8) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317ACFC"))) PPC_WEAK_FUNC(sub_8317ACFC);
PPC_FUNC_IMPL(__imp__sub_8317ACFC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AD00"))) PPC_WEAK_FUNC(sub_8317AD00);
PPC_FUNC_IMPL(__imp__sub_8317AD00) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,20368
	ctx.r3.s64 = ctx.r10.s64 + 20368;
	// addi r11,r11,7808
	ctx.r11.s64 = ctx.r11.s64 + 7808;
	// stw r11,20368(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20368, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AD18"))) PPC_WEAK_FUNC(sub_8317AD18);
PPC_FUNC_IMPL(__imp__sub_8317AD18) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14912
	ctx.r3.s64 = ctx.r11.s64 + 14912;
	// b 0x82d195b0
	sub_82D195B0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AD24"))) PPC_WEAK_FUNC(sub_8317AD24);
PPC_FUNC_IMPL(__imp__sub_8317AD24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AD28"))) PPC_WEAK_FUNC(sub_8317AD28);
PPC_FUNC_IMPL(__imp__sub_8317AD28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16896
	ctx.r3.s64 = ctx.r11.s64 + 16896;
	// b 0x82d195b0
	sub_82D195B0(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AD34"))) PPC_WEAK_FUNC(sub_8317AD34);
PPC_FUNC_IMPL(__imp__sub_8317AD34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AD38"))) PPC_WEAK_FUNC(sub_8317AD38);
PPC_FUNC_IMPL(__imp__sub_8317AD38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15456
	ctx.r3.s64 = ctx.r11.s64 + 15456;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AD44"))) PPC_WEAK_FUNC(sub_8317AD44);
PPC_FUNC_IMPL(__imp__sub_8317AD44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AD48"))) PPC_WEAK_FUNC(sub_8317AD48);
PPC_FUNC_IMPL(__imp__sub_8317AD48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16256
	ctx.r3.s64 = ctx.r11.s64 + 16256;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AD54"))) PPC_WEAK_FUNC(sub_8317AD54);
PPC_FUNC_IMPL(__imp__sub_8317AD54) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AD58"))) PPC_WEAK_FUNC(sub_8317AD58);
PPC_FUNC_IMPL(__imp__sub_8317AD58) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14496
	ctx.r3.s64 = ctx.r11.s64 + 14496;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AD64"))) PPC_WEAK_FUNC(sub_8317AD64);
PPC_FUNC_IMPL(__imp__sub_8317AD64) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AD68"))) PPC_WEAK_FUNC(sub_8317AD68);
PPC_FUNC_IMPL(__imp__sub_8317AD68) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,20384
	ctx.r3.s64 = ctx.r10.s64 + 20384;
	// addi r11,r11,7416
	ctx.r11.s64 = ctx.r11.s64 + 7416;
	// stw r11,20384(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20384, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AD80"))) PPC_WEAK_FUNC(sub_8317AD80);
PPC_FUNC_IMPL(__imp__sub_8317AD80) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,20400
	ctx.r3.s64 = ctx.r10.s64 + 20400;
	// addi r11,r11,8376
	ctx.r11.s64 = ctx.r11.s64 + 8376;
	// stw r11,20400(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20400, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AD98"))) PPC_WEAK_FUNC(sub_8317AD98);
PPC_FUNC_IMPL(__imp__sub_8317AD98) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15696
	ctx.r3.s64 = ctx.r11.s64 + 15696;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317ADA4"))) PPC_WEAK_FUNC(sub_8317ADA4);
PPC_FUNC_IMPL(__imp__sub_8317ADA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317ADA8"))) PPC_WEAK_FUNC(sub_8317ADA8);
PPC_FUNC_IMPL(__imp__sub_8317ADA8) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317ADAC"))) PPC_WEAK_FUNC(sub_8317ADAC);
PPC_FUNC_IMPL(__imp__sub_8317ADAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317ADB0"))) PPC_WEAK_FUNC(sub_8317ADB0);
PPC_FUNC_IMPL(__imp__sub_8317ADB0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,20432
	ctx.r3.s64 = ctx.r10.s64 + 20432;
	// addi r11,r11,7416
	ctx.r11.s64 = ctx.r11.s64 + 7416;
	// stw r11,20432(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20432, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317ADC8"))) PPC_WEAK_FUNC(sub_8317ADC8);
PPC_FUNC_IMPL(__imp__sub_8317ADC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14040
	ctx.r3.s64 = ctx.r11.s64 + 14040;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317ADD4"))) PPC_WEAK_FUNC(sub_8317ADD4);
PPC_FUNC_IMPL(__imp__sub_8317ADD4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317ADD8"))) PPC_WEAK_FUNC(sub_8317ADD8);
PPC_FUNC_IMPL(__imp__sub_8317ADD8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,20448
	ctx.r3.s64 = ctx.r10.s64 + 20448;
	// addi r11,r11,8596
	ctx.r11.s64 = ctx.r11.s64 + 8596;
	// stw r11,20448(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20448, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317ADF0"))) PPC_WEAK_FUNC(sub_8317ADF0);
PPC_FUNC_IMPL(__imp__sub_8317ADF0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15296
	ctx.r3.s64 = ctx.r11.s64 + 15296;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317ADFC"))) PPC_WEAK_FUNC(sub_8317ADFC);
PPC_FUNC_IMPL(__imp__sub_8317ADFC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AE00"))) PPC_WEAK_FUNC(sub_8317AE00);
PPC_FUNC_IMPL(__imp__sub_8317AE00) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14720
	ctx.r3.s64 = ctx.r11.s64 + 14720;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AE0C"))) PPC_WEAK_FUNC(sub_8317AE0C);
PPC_FUNC_IMPL(__imp__sub_8317AE0C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AE10"))) PPC_WEAK_FUNC(sub_8317AE10);
PPC_FUNC_IMPL(__imp__sub_8317AE10) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,13960
	ctx.r3.s64 = ctx.r11.s64 + 13960;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AE1C"))) PPC_WEAK_FUNC(sub_8317AE1C);
PPC_FUNC_IMPL(__imp__sub_8317AE1C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AE20"))) PPC_WEAK_FUNC(sub_8317AE20);
PPC_FUNC_IMPL(__imp__sub_8317AE20) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16176
	ctx.r3.s64 = ctx.r11.s64 + 16176;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AE2C"))) PPC_WEAK_FUNC(sub_8317AE2C);
PPC_FUNC_IMPL(__imp__sub_8317AE2C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AE30"))) PPC_WEAK_FUNC(sub_8317AE30);
PPC_FUNC_IMPL(__imp__sub_8317AE30) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16448
	ctx.r3.s64 = ctx.r11.s64 + 16448;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AE3C"))) PPC_WEAK_FUNC(sub_8317AE3C);
PPC_FUNC_IMPL(__imp__sub_8317AE3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AE40"))) PPC_WEAK_FUNC(sub_8317AE40);
PPC_FUNC_IMPL(__imp__sub_8317AE40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16528
	ctx.r3.s64 = ctx.r11.s64 + 16528;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AE4C"))) PPC_WEAK_FUNC(sub_8317AE4C);
PPC_FUNC_IMPL(__imp__sub_8317AE4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AE50"))) PPC_WEAK_FUNC(sub_8317AE50);
PPC_FUNC_IMPL(__imp__sub_8317AE50) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,20464
	ctx.r3.s64 = ctx.r10.s64 + 20464;
	// addi r11,r11,9144
	ctx.r11.s64 = ctx.r11.s64 + 9144;
	// stw r11,20464(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20464, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AE68"))) PPC_WEAK_FUNC(sub_8317AE68);
PPC_FUNC_IMPL(__imp__sub_8317AE68) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r11,r11,-21676
	ctx.r11.s64 = ctx.r11.s64 + -21676;
	// stw r11,20480(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20480, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317AE7C"))) PPC_WEAK_FUNC(sub_8317AE7C);
PPC_FUNC_IMPL(__imp__sub_8317AE7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AE80"))) PPC_WEAK_FUNC(sub_8317AE80);
PPC_FUNC_IMPL(__imp__sub_8317AE80) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317AE84"))) PPC_WEAK_FUNC(sub_8317AE84);
PPC_FUNC_IMPL(__imp__sub_8317AE84) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AE88"))) PPC_WEAK_FUNC(sub_8317AE88);
PPC_FUNC_IMPL(__imp__sub_8317AE88) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// addi r11,r11,-21676
	ctx.r11.s64 = ctx.r11.s64 + -21676;
	// stw r11,20500(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20500, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317AE9C"))) PPC_WEAK_FUNC(sub_8317AE9C);
PPC_FUNC_IMPL(__imp__sub_8317AE9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AEA0"))) PPC_WEAK_FUNC(sub_8317AEA0);
PPC_FUNC_IMPL(__imp__sub_8317AEA0) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317AEA4"))) PPC_WEAK_FUNC(sub_8317AEA4);
PPC_FUNC_IMPL(__imp__sub_8317AEA4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AEA8"))) PPC_WEAK_FUNC(sub_8317AEA8);
PPC_FUNC_IMPL(__imp__sub_8317AEA8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16368
	ctx.r3.s64 = ctx.r11.s64 + 16368;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AEB4"))) PPC_WEAK_FUNC(sub_8317AEB4);
PPC_FUNC_IMPL(__imp__sub_8317AEB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AEB8"))) PPC_WEAK_FUNC(sub_8317AEB8);
PPC_FUNC_IMPL(__imp__sub_8317AEB8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14336
	ctx.r3.s64 = ctx.r11.s64 + 14336;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AEC4"))) PPC_WEAK_FUNC(sub_8317AEC4);
PPC_FUNC_IMPL(__imp__sub_8317AEC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AEC8"))) PPC_WEAK_FUNC(sub_8317AEC8);
PPC_FUNC_IMPL(__imp__sub_8317AEC8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15216
	ctx.r3.s64 = ctx.r11.s64 + 15216;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AED4"))) PPC_WEAK_FUNC(sub_8317AED4);
PPC_FUNC_IMPL(__imp__sub_8317AED4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AED8"))) PPC_WEAK_FUNC(sub_8317AED8);
PPC_FUNC_IMPL(__imp__sub_8317AED8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15536
	ctx.r3.s64 = ctx.r11.s64 + 15536;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AEE4"))) PPC_WEAK_FUNC(sub_8317AEE4);
PPC_FUNC_IMPL(__imp__sub_8317AEE4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AEE8"))) PPC_WEAK_FUNC(sub_8317AEE8);
PPC_FUNC_IMPL(__imp__sub_8317AEE8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14416
	ctx.r3.s64 = ctx.r11.s64 + 14416;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AEF4"))) PPC_WEAK_FUNC(sub_8317AEF4);
PPC_FUNC_IMPL(__imp__sub_8317AEF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AEF8"))) PPC_WEAK_FUNC(sub_8317AEF8);
PPC_FUNC_IMPL(__imp__sub_8317AEF8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15776
	ctx.r3.s64 = ctx.r11.s64 + 15776;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AF04"))) PPC_WEAK_FUNC(sub_8317AF04);
PPC_FUNC_IMPL(__imp__sub_8317AF04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AF08"))) PPC_WEAK_FUNC(sub_8317AF08);
PPC_FUNC_IMPL(__imp__sub_8317AF08) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,20520
	ctx.r3.s64 = ctx.r10.s64 + 20520;
	// addi r11,r11,8524
	ctx.r11.s64 = ctx.r11.s64 + 8524;
	// stw r11,20520(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20520, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AF20"))) PPC_WEAK_FUNC(sub_8317AF20);
PPC_FUNC_IMPL(__imp__sub_8317AF20) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15376
	ctx.r3.s64 = ctx.r11.s64 + 15376;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AF2C"))) PPC_WEAK_FUNC(sub_8317AF2C);
PPC_FUNC_IMPL(__imp__sub_8317AF2C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AF30"))) PPC_WEAK_FUNC(sub_8317AF30);
PPC_FUNC_IMPL(__imp__sub_8317AF30) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16608
	ctx.r3.s64 = ctx.r11.s64 + 16608;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AF3C"))) PPC_WEAK_FUNC(sub_8317AF3C);
PPC_FUNC_IMPL(__imp__sub_8317AF3C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AF40"))) PPC_WEAK_FUNC(sub_8317AF40);
PPC_FUNC_IMPL(__imp__sub_8317AF40) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16016
	ctx.r3.s64 = ctx.r11.s64 + 16016;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AF4C"))) PPC_WEAK_FUNC(sub_8317AF4C);
PPC_FUNC_IMPL(__imp__sub_8317AF4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AF50"))) PPC_WEAK_FUNC(sub_8317AF50);
PPC_FUNC_IMPL(__imp__sub_8317AF50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,17200
	ctx.r3.s64 = ctx.r11.s64 + 17200;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AF5C"))) PPC_WEAK_FUNC(sub_8317AF5C);
PPC_FUNC_IMPL(__imp__sub_8317AF5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AF60"))) PPC_WEAK_FUNC(sub_8317AF60);
PPC_FUNC_IMPL(__imp__sub_8317AF60) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16688
	ctx.r3.s64 = ctx.r11.s64 + 16688;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AF6C"))) PPC_WEAK_FUNC(sub_8317AF6C);
PPC_FUNC_IMPL(__imp__sub_8317AF6C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AF70"))) PPC_WEAK_FUNC(sub_8317AF70);
PPC_FUNC_IMPL(__imp__sub_8317AF70) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14816
	ctx.r3.s64 = ctx.r11.s64 + 14816;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AF7C"))) PPC_WEAK_FUNC(sub_8317AF7C);
PPC_FUNC_IMPL(__imp__sub_8317AF7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AF80"))) PPC_WEAK_FUNC(sub_8317AF80);
PPC_FUNC_IMPL(__imp__sub_8317AF80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,17120
	ctx.r3.s64 = ctx.r11.s64 + 17120;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AF8C"))) PPC_WEAK_FUNC(sub_8317AF8C);
PPC_FUNC_IMPL(__imp__sub_8317AF8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AF90"))) PPC_WEAK_FUNC(sub_8317AF90);
PPC_FUNC_IMPL(__imp__sub_8317AF90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,17040
	ctx.r3.s64 = ctx.r11.s64 + 17040;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AF9C"))) PPC_WEAK_FUNC(sub_8317AF9C);
PPC_FUNC_IMPL(__imp__sub_8317AF9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AFA0"))) PPC_WEAK_FUNC(sub_8317AFA0);
PPC_FUNC_IMPL(__imp__sub_8317AFA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15136
	ctx.r3.s64 = ctx.r11.s64 + 15136;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AFAC"))) PPC_WEAK_FUNC(sub_8317AFAC);
PPC_FUNC_IMPL(__imp__sub_8317AFAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AFB0"))) PPC_WEAK_FUNC(sub_8317AFB0);
PPC_FUNC_IMPL(__imp__sub_8317AFB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14136
	ctx.r3.s64 = ctx.r11.s64 + 14136;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AFBC"))) PPC_WEAK_FUNC(sub_8317AFBC);
PPC_FUNC_IMPL(__imp__sub_8317AFBC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AFC0"))) PPC_WEAK_FUNC(sub_8317AFC0);
PPC_FUNC_IMPL(__imp__sub_8317AFC0) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317AFC4"))) PPC_WEAK_FUNC(sub_8317AFC4);
PPC_FUNC_IMPL(__imp__sub_8317AFC4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AFC8"))) PPC_WEAK_FUNC(sub_8317AFC8);
PPC_FUNC_IMPL(__imp__sub_8317AFC8) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,20536
	ctx.r3.s64 = ctx.r10.s64 + 20536;
	// addi r11,r11,7416
	ctx.r11.s64 = ctx.r11.s64 + 7416;
	// stw r11,20536(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20536, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AFE0"))) PPC_WEAK_FUNC(sub_8317AFE0);
PPC_FUNC_IMPL(__imp__sub_8317AFE0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14216
	ctx.r3.s64 = ctx.r11.s64 + 14216;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AFEC"))) PPC_WEAK_FUNC(sub_8317AFEC);
PPC_FUNC_IMPL(__imp__sub_8317AFEC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317AFF0"))) PPC_WEAK_FUNC(sub_8317AFF0);
PPC_FUNC_IMPL(__imp__sub_8317AFF0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14976
	ctx.r3.s64 = ctx.r11.s64 + 14976;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317AFFC"))) PPC_WEAK_FUNC(sub_8317AFFC);
PPC_FUNC_IMPL(__imp__sub_8317AFFC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B000"))) PPC_WEAK_FUNC(sub_8317B000);
PPC_FUNC_IMPL(__imp__sub_8317B000) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,14640
	ctx.r3.s64 = ctx.r11.s64 + 14640;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B00C"))) PPC_WEAK_FUNC(sub_8317B00C);
PPC_FUNC_IMPL(__imp__sub_8317B00C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B010"))) PPC_WEAK_FUNC(sub_8317B010);
PPC_FUNC_IMPL(__imp__sub_8317B010) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,20552
	ctx.r3.s64 = ctx.r10.s64 + 20552;
	// addi r11,r11,7416
	ctx.r11.s64 = ctx.r11.s64 + 7416;
	// stw r11,20552(r10)
	PPC_STORE_U32(ctx.r10.u32 + 20552, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B028"))) PPC_WEAK_FUNC(sub_8317B028);
PPC_FUNC_IMPL(__imp__sub_8317B028) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15616
	ctx.r3.s64 = ctx.r11.s64 + 15616;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B034"))) PPC_WEAK_FUNC(sub_8317B034);
PPC_FUNC_IMPL(__imp__sub_8317B034) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B038"))) PPC_WEAK_FUNC(sub_8317B038);
PPC_FUNC_IMPL(__imp__sub_8317B038) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,27588
	ctx.r3.s64 = ctx.r10.s64 + 27588;
	// addi r11,r11,13764
	ctx.r11.s64 = ctx.r11.s64 + 13764;
	// stw r11,27588(r10)
	PPC_STORE_U32(ctx.r10.u32 + 27588, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B050"))) PPC_WEAK_FUNC(sub_8317B050);
PPC_FUNC_IMPL(__imp__sub_8317B050) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16960
	ctx.r3.s64 = ctx.r11.s64 + 16960;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B05C"))) PPC_WEAK_FUNC(sub_8317B05C);
PPC_FUNC_IMPL(__imp__sub_8317B05C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B060"))) PPC_WEAK_FUNC(sub_8317B060);
PPC_FUNC_IMPL(__imp__sub_8317B060) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,27604
	ctx.r3.s64 = ctx.r10.s64 + 27604;
	// addi r11,r11,7416
	ctx.r11.s64 = ctx.r11.s64 + 7416;
	// stw r11,27604(r10)
	PPC_STORE_U32(ctx.r10.u32 + 27604, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B078"))) PPC_WEAK_FUNC(sub_8317B078);
PPC_FUNC_IMPL(__imp__sub_8317B078) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,27620
	ctx.r3.s64 = ctx.r10.s64 + 27620;
	// addi r11,r11,10276
	ctx.r11.s64 = ctx.r11.s64 + 10276;
	// stw r11,27620(r10)
	PPC_STORE_U32(ctx.r10.u32 + 27620, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B090"))) PPC_WEAK_FUNC(sub_8317B090);
PPC_FUNC_IMPL(__imp__sub_8317B090) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,16096
	ctx.r3.s64 = ctx.r11.s64 + 16096;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B09C"))) PPC_WEAK_FUNC(sub_8317B09C);
PPC_FUNC_IMPL(__imp__sub_8317B09C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B0A0"))) PPC_WEAK_FUNC(sub_8317B0A0);
PPC_FUNC_IMPL(__imp__sub_8317B0A0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15056
	ctx.r3.s64 = ctx.r11.s64 + 15056;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B0AC"))) PPC_WEAK_FUNC(sub_8317B0AC);
PPC_FUNC_IMPL(__imp__sub_8317B0AC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B0B0"))) PPC_WEAK_FUNC(sub_8317B0B0);
PPC_FUNC_IMPL(__imp__sub_8317B0B0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15936
	ctx.r3.s64 = ctx.r11.s64 + 15936;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B0BC"))) PPC_WEAK_FUNC(sub_8317B0BC);
PPC_FUNC_IMPL(__imp__sub_8317B0BC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B0C0"))) PPC_WEAK_FUNC(sub_8317B0C0);
PPC_FUNC_IMPL(__imp__sub_8317B0C0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,27636
	ctx.r3.s64 = ctx.r10.s64 + 27636;
	// addi r11,r11,14008
	ctx.r11.s64 = ctx.r11.s64 + 14008;
	// stw r11,27636(r10)
	PPC_STORE_U32(ctx.r10.u32 + 27636, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B0D8"))) PPC_WEAK_FUNC(sub_8317B0D8);
PPC_FUNC_IMPL(__imp__sub_8317B0D8) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317B0DC"))) PPC_WEAK_FUNC(sub_8317B0DC);
PPC_FUNC_IMPL(__imp__sub_8317B0DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B0E0"))) PPC_WEAK_FUNC(sub_8317B0E0);
PPC_FUNC_IMPL(__imp__sub_8317B0E0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,27652
	ctx.r3.s64 = ctx.r10.s64 + 27652;
	// addi r11,r11,7416
	ctx.r11.s64 = ctx.r11.s64 + 7416;
	// stw r11,27652(r10)
	PPC_STORE_U32(ctx.r10.u32 + 27652, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B0F8"))) PPC_WEAK_FUNC(sub_8317B0F8);
PPC_FUNC_IMPL(__imp__sub_8317B0F8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,15856
	ctx.r3.s64 = ctx.r11.s64 + 15856;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B104"))) PPC_WEAK_FUNC(sub_8317B104);
PPC_FUNC_IMPL(__imp__sub_8317B104) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B108"))) PPC_WEAK_FUNC(sub_8317B108);
PPC_FUNC_IMPL(__imp__sub_8317B108) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,27728
	ctx.r3.s64 = ctx.r10.s64 + 27728;
	// addi r11,r11,7416
	ctx.r11.s64 = ctx.r11.s64 + 7416;
	// stw r11,27728(r10)
	PPC_STORE_U32(ctx.r10.u32 + 27728, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B120"))) PPC_WEAK_FUNC(sub_8317B120);
PPC_FUNC_IMPL(__imp__sub_8317B120) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,17288
	ctx.r3.s64 = ctx.r11.s64 + 17288;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B12C"))) PPC_WEAK_FUNC(sub_8317B12C);
PPC_FUNC_IMPL(__imp__sub_8317B12C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B130"))) PPC_WEAK_FUNC(sub_8317B130);
PPC_FUNC_IMPL(__imp__sub_8317B130) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21600
	ctx.r3.s64 = ctx.r11.s64 + 21600;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B13C"))) PPC_WEAK_FUNC(sub_8317B13C);
PPC_FUNC_IMPL(__imp__sub_8317B13C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B140"))) PPC_WEAK_FUNC(sub_8317B140);
PPC_FUNC_IMPL(__imp__sub_8317B140) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22016
	ctx.r3.s64 = ctx.r11.s64 + 22016;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B14C"))) PPC_WEAK_FUNC(sub_8317B14C);
PPC_FUNC_IMPL(__imp__sub_8317B14C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B150"))) PPC_WEAK_FUNC(sub_8317B150);
PPC_FUNC_IMPL(__imp__sub_8317B150) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31956
	ctx.r10.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r3,r10,30780
	ctx.r3.s64 = ctx.r10.s64 + 30780;
	// addi r11,r11,20768
	ctx.r11.s64 = ctx.r11.s64 + 20768;
	// stw r11,30780(r10)
	PPC_STORE_U32(ctx.r10.u32 + 30780, ctx.r11.u32);
	// b 0x82253598
	sub_82253598(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B168"))) PPC_WEAK_FUNC(sub_8317B168);
PPC_FUNC_IMPL(__imp__sub_8317B168) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23408
	ctx.r3.s64 = ctx.r11.s64 + 23408;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B174"))) PPC_WEAK_FUNC(sub_8317B174);
PPC_FUNC_IMPL(__imp__sub_8317B174) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B178"))) PPC_WEAK_FUNC(sub_8317B178);
PPC_FUNC_IMPL(__imp__sub_8317B178) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21280
	ctx.r3.s64 = ctx.r11.s64 + 21280;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B184"))) PPC_WEAK_FUNC(sub_8317B184);
PPC_FUNC_IMPL(__imp__sub_8317B184) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B188"))) PPC_WEAK_FUNC(sub_8317B188);
PPC_FUNC_IMPL(__imp__sub_8317B188) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,20880
	ctx.r3.s64 = ctx.r11.s64 + 20880;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B194"))) PPC_WEAK_FUNC(sub_8317B194);
PPC_FUNC_IMPL(__imp__sub_8317B194) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B198"))) PPC_WEAK_FUNC(sub_8317B198);
PPC_FUNC_IMPL(__imp__sub_8317B198) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21776
	ctx.r3.s64 = ctx.r11.s64 + 21776;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B1A4"))) PPC_WEAK_FUNC(sub_8317B1A4);
PPC_FUNC_IMPL(__imp__sub_8317B1A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B1A8"))) PPC_WEAK_FUNC(sub_8317B1A8);
PPC_FUNC_IMPL(__imp__sub_8317B1A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,24272
	ctx.r3.s64 = ctx.r11.s64 + 24272;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B1B4"))) PPC_WEAK_FUNC(sub_8317B1B4);
PPC_FUNC_IMPL(__imp__sub_8317B1B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B1B8"))) PPC_WEAK_FUNC(sub_8317B1B8);
PPC_FUNC_IMPL(__imp__sub_8317B1B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,20960
	ctx.r3.s64 = ctx.r11.s64 + 20960;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B1C4"))) PPC_WEAK_FUNC(sub_8317B1C4);
PPC_FUNC_IMPL(__imp__sub_8317B1C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B1C8"))) PPC_WEAK_FUNC(sub_8317B1C8);
PPC_FUNC_IMPL(__imp__sub_8317B1C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23680
	ctx.r3.s64 = ctx.r11.s64 + 23680;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B1D4"))) PPC_WEAK_FUNC(sub_8317B1D4);
PPC_FUNC_IMPL(__imp__sub_8317B1D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B1D8"))) PPC_WEAK_FUNC(sub_8317B1D8);
PPC_FUNC_IMPL(__imp__sub_8317B1D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23584
	ctx.r3.s64 = ctx.r11.s64 + 23584;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B1E4"))) PPC_WEAK_FUNC(sub_8317B1E4);
PPC_FUNC_IMPL(__imp__sub_8317B1E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B1E8"))) PPC_WEAK_FUNC(sub_8317B1E8);
PPC_FUNC_IMPL(__imp__sub_8317B1E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21440
	ctx.r3.s64 = ctx.r11.s64 + 21440;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B1F4"))) PPC_WEAK_FUNC(sub_8317B1F4);
PPC_FUNC_IMPL(__imp__sub_8317B1F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B1F8"))) PPC_WEAK_FUNC(sub_8317B1F8);
PPC_FUNC_IMPL(__imp__sub_8317B1F8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,24016
	ctx.r3.s64 = ctx.r11.s64 + 24016;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B204"))) PPC_WEAK_FUNC(sub_8317B204);
PPC_FUNC_IMPL(__imp__sub_8317B204) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B208"))) PPC_WEAK_FUNC(sub_8317B208);
PPC_FUNC_IMPL(__imp__sub_8317B208) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23936
	ctx.r3.s64 = ctx.r11.s64 + 23936;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B214"))) PPC_WEAK_FUNC(sub_8317B214);
PPC_FUNC_IMPL(__imp__sub_8317B214) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B218"))) PPC_WEAK_FUNC(sub_8317B218);
PPC_FUNC_IMPL(__imp__sub_8317B218) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23056
	ctx.r3.s64 = ctx.r11.s64 + 23056;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B224"))) PPC_WEAK_FUNC(sub_8317B224);
PPC_FUNC_IMPL(__imp__sub_8317B224) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B228"))) PPC_WEAK_FUNC(sub_8317B228);
PPC_FUNC_IMPL(__imp__sub_8317B228) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23232
	ctx.r3.s64 = ctx.r11.s64 + 23232;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B234"))) PPC_WEAK_FUNC(sub_8317B234);
PPC_FUNC_IMPL(__imp__sub_8317B234) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B238"))) PPC_WEAK_FUNC(sub_8317B238);
PPC_FUNC_IMPL(__imp__sub_8317B238) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22384
	ctx.r3.s64 = ctx.r11.s64 + 22384;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B244"))) PPC_WEAK_FUNC(sub_8317B244);
PPC_FUNC_IMPL(__imp__sub_8317B244) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B248"))) PPC_WEAK_FUNC(sub_8317B248);
PPC_FUNC_IMPL(__imp__sub_8317B248) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,20720
	ctx.r3.s64 = ctx.r11.s64 + 20720;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B254"))) PPC_WEAK_FUNC(sub_8317B254);
PPC_FUNC_IMPL(__imp__sub_8317B254) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B258"))) PPC_WEAK_FUNC(sub_8317B258);
PPC_FUNC_IMPL(__imp__sub_8317B258) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21120
	ctx.r3.s64 = ctx.r11.s64 + 21120;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B264"))) PPC_WEAK_FUNC(sub_8317B264);
PPC_FUNC_IMPL(__imp__sub_8317B264) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B268"))) PPC_WEAK_FUNC(sub_8317B268);
PPC_FUNC_IMPL(__imp__sub_8317B268) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,24192
	ctx.r3.s64 = ctx.r11.s64 + 24192;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B274"))) PPC_WEAK_FUNC(sub_8317B274);
PPC_FUNC_IMPL(__imp__sub_8317B274) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B278"))) PPC_WEAK_FUNC(sub_8317B278);
PPC_FUNC_IMPL(__imp__sub_8317B278) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22208
	ctx.r3.s64 = ctx.r11.s64 + 22208;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B284"))) PPC_WEAK_FUNC(sub_8317B284);
PPC_FUNC_IMPL(__imp__sub_8317B284) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B288"))) PPC_WEAK_FUNC(sub_8317B288);
PPC_FUNC_IMPL(__imp__sub_8317B288) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21360
	ctx.r3.s64 = ctx.r11.s64 + 21360;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B294"))) PPC_WEAK_FUNC(sub_8317B294);
PPC_FUNC_IMPL(__imp__sub_8317B294) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B298"))) PPC_WEAK_FUNC(sub_8317B298);
PPC_FUNC_IMPL(__imp__sub_8317B298) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22544
	ctx.r3.s64 = ctx.r11.s64 + 22544;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B2A4"))) PPC_WEAK_FUNC(sub_8317B2A4);
PPC_FUNC_IMPL(__imp__sub_8317B2A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B2A8"))) PPC_WEAK_FUNC(sub_8317B2A8);
PPC_FUNC_IMPL(__imp__sub_8317B2A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21856
	ctx.r3.s64 = ctx.r11.s64 + 21856;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B2B4"))) PPC_WEAK_FUNC(sub_8317B2B4);
PPC_FUNC_IMPL(__imp__sub_8317B2B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B2B8"))) PPC_WEAK_FUNC(sub_8317B2B8);
PPC_FUNC_IMPL(__imp__sub_8317B2B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,24096
	ctx.r3.s64 = ctx.r11.s64 + 24096;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B2C4"))) PPC_WEAK_FUNC(sub_8317B2C4);
PPC_FUNC_IMPL(__imp__sub_8317B2C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B2C8"))) PPC_WEAK_FUNC(sub_8317B2C8);
PPC_FUNC_IMPL(__imp__sub_8317B2C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21200
	ctx.r3.s64 = ctx.r11.s64 + 21200;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B2D4"))) PPC_WEAK_FUNC(sub_8317B2D4);
PPC_FUNC_IMPL(__imp__sub_8317B2D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B2D8"))) PPC_WEAK_FUNC(sub_8317B2D8);
PPC_FUNC_IMPL(__imp__sub_8317B2D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21680
	ctx.r3.s64 = ctx.r11.s64 + 21680;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B2E4"))) PPC_WEAK_FUNC(sub_8317B2E4);
PPC_FUNC_IMPL(__imp__sub_8317B2E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B2E8"))) PPC_WEAK_FUNC(sub_8317B2E8);
PPC_FUNC_IMPL(__imp__sub_8317B2E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22464
	ctx.r3.s64 = ctx.r11.s64 + 22464;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B2F4"))) PPC_WEAK_FUNC(sub_8317B2F4);
PPC_FUNC_IMPL(__imp__sub_8317B2F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B2F8"))) PPC_WEAK_FUNC(sub_8317B2F8);
PPC_FUNC_IMPL(__imp__sub_8317B2F8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,20800
	ctx.r3.s64 = ctx.r11.s64 + 20800;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B304"))) PPC_WEAK_FUNC(sub_8317B304);
PPC_FUNC_IMPL(__imp__sub_8317B304) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B308"))) PPC_WEAK_FUNC(sub_8317B308);
PPC_FUNC_IMPL(__imp__sub_8317B308) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23136
	ctx.r3.s64 = ctx.r11.s64 + 23136;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B314"))) PPC_WEAK_FUNC(sub_8317B314);
PPC_FUNC_IMPL(__imp__sub_8317B314) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B318"))) PPC_WEAK_FUNC(sub_8317B318);
PPC_FUNC_IMPL(__imp__sub_8317B318) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23312
	ctx.r3.s64 = ctx.r11.s64 + 23312;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B324"))) PPC_WEAK_FUNC(sub_8317B324);
PPC_FUNC_IMPL(__imp__sub_8317B324) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B328"))) PPC_WEAK_FUNC(sub_8317B328);
PPC_FUNC_IMPL(__imp__sub_8317B328) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23856
	ctx.r3.s64 = ctx.r11.s64 + 23856;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B334"))) PPC_WEAK_FUNC(sub_8317B334);
PPC_FUNC_IMPL(__imp__sub_8317B334) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B338"))) PPC_WEAK_FUNC(sub_8317B338);
PPC_FUNC_IMPL(__imp__sub_8317B338) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21520
	ctx.r3.s64 = ctx.r11.s64 + 21520;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B344"))) PPC_WEAK_FUNC(sub_8317B344);
PPC_FUNC_IMPL(__imp__sub_8317B344) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B348"))) PPC_WEAK_FUNC(sub_8317B348);
PPC_FUNC_IMPL(__imp__sub_8317B348) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23504
	ctx.r3.s64 = ctx.r11.s64 + 23504;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B354"))) PPC_WEAK_FUNC(sub_8317B354);
PPC_FUNC_IMPL(__imp__sub_8317B354) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B358"))) PPC_WEAK_FUNC(sub_8317B358);
PPC_FUNC_IMPL(__imp__sub_8317B358) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22288
	ctx.r3.s64 = ctx.r11.s64 + 22288;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B364"))) PPC_WEAK_FUNC(sub_8317B364);
PPC_FUNC_IMPL(__imp__sub_8317B364) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B368"))) PPC_WEAK_FUNC(sub_8317B368);
PPC_FUNC_IMPL(__imp__sub_8317B368) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22880
	ctx.r3.s64 = ctx.r11.s64 + 22880;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B374"))) PPC_WEAK_FUNC(sub_8317B374);
PPC_FUNC_IMPL(__imp__sub_8317B374) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B378"))) PPC_WEAK_FUNC(sub_8317B378);
PPC_FUNC_IMPL(__imp__sub_8317B378) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21040
	ctx.r3.s64 = ctx.r11.s64 + 21040;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B384"))) PPC_WEAK_FUNC(sub_8317B384);
PPC_FUNC_IMPL(__imp__sub_8317B384) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B388"))) PPC_WEAK_FUNC(sub_8317B388);
PPC_FUNC_IMPL(__imp__sub_8317B388) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,23760
	ctx.r3.s64 = ctx.r11.s64 + 23760;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B394"))) PPC_WEAK_FUNC(sub_8317B394);
PPC_FUNC_IMPL(__imp__sub_8317B394) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B398"))) PPC_WEAK_FUNC(sub_8317B398);
PPC_FUNC_IMPL(__imp__sub_8317B398) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,24352
	ctx.r3.s64 = ctx.r11.s64 + 24352;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B3A4"))) PPC_WEAK_FUNC(sub_8317B3A4);
PPC_FUNC_IMPL(__imp__sub_8317B3A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B3A8"))) PPC_WEAK_FUNC(sub_8317B3A8);
PPC_FUNC_IMPL(__imp__sub_8317B3A8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,21936
	ctx.r3.s64 = ctx.r11.s64 + 21936;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B3B4"))) PPC_WEAK_FUNC(sub_8317B3B4);
PPC_FUNC_IMPL(__imp__sub_8317B3B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B3B8"))) PPC_WEAK_FUNC(sub_8317B3B8);
PPC_FUNC_IMPL(__imp__sub_8317B3B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22800
	ctx.r3.s64 = ctx.r11.s64 + 22800;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B3C4"))) PPC_WEAK_FUNC(sub_8317B3C4);
PPC_FUNC_IMPL(__imp__sub_8317B3C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B3C8"))) PPC_WEAK_FUNC(sub_8317B3C8);
PPC_FUNC_IMPL(__imp__sub_8317B3C8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22960
	ctx.r3.s64 = ctx.r11.s64 + 22960;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B3D4"))) PPC_WEAK_FUNC(sub_8317B3D4);
PPC_FUNC_IMPL(__imp__sub_8317B3D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B3D8"))) PPC_WEAK_FUNC(sub_8317B3D8);
PPC_FUNC_IMPL(__imp__sub_8317B3D8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22704
	ctx.r3.s64 = ctx.r11.s64 + 22704;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B3E4"))) PPC_WEAK_FUNC(sub_8317B3E4);
PPC_FUNC_IMPL(__imp__sub_8317B3E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B3E8"))) PPC_WEAK_FUNC(sub_8317B3E8);
PPC_FUNC_IMPL(__imp__sub_8317B3E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22624
	ctx.r3.s64 = ctx.r11.s64 + 22624;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B3F4"))) PPC_WEAK_FUNC(sub_8317B3F4);
PPC_FUNC_IMPL(__imp__sub_8317B3F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B3F8"))) PPC_WEAK_FUNC(sub_8317B3F8);
PPC_FUNC_IMPL(__imp__sub_8317B3F8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,20616
	ctx.r3.s64 = ctx.r11.s64 + 20616;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B404"))) PPC_WEAK_FUNC(sub_8317B404);
PPC_FUNC_IMPL(__imp__sub_8317B404) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B408"))) PPC_WEAK_FUNC(sub_8317B408);
PPC_FUNC_IMPL(__imp__sub_8317B408) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,24432
	ctx.r3.s64 = ctx.r11.s64 + 24432;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B414"))) PPC_WEAK_FUNC(sub_8317B414);
PPC_FUNC_IMPL(__imp__sub_8317B414) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B418"))) PPC_WEAK_FUNC(sub_8317B418);
PPC_FUNC_IMPL(__imp__sub_8317B418) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r3,r11,22096
	ctx.r3.s64 = ctx.r11.s64 + 22096;
	// b 0x82d2b5b8
	sub_82D2B5B8(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B424"))) PPC_WEAK_FUNC(sub_8317B424);
PPC_FUNC_IMPL(__imp__sub_8317B424) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B428"))) PPC_WEAK_FUNC(sub_8317B428);
PPC_FUNC_IMPL(__imp__sub_8317B428) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,30804
	ctx.r10.s64 = ctx.r9.s64 + 30804;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,30804(r9)
	PPC_STORE_U32(ctx.r9.u32 + 30804, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B44C"))) PPC_WEAK_FUNC(sub_8317B44C);
PPC_FUNC_IMPL(__imp__sub_8317B44C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B450"))) PPC_WEAK_FUNC(sub_8317B450);
PPC_FUNC_IMPL(__imp__sub_8317B450) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,30828
	ctx.r10.s64 = ctx.r9.s64 + 30828;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,30828(r9)
	PPC_STORE_U32(ctx.r9.u32 + 30828, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B474"))) PPC_WEAK_FUNC(sub_8317B474);
PPC_FUNC_IMPL(__imp__sub_8317B474) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B478"))) PPC_WEAK_FUNC(sub_8317B478);
PPC_FUNC_IMPL(__imp__sub_8317B478) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,30852
	ctx.r10.s64 = ctx.r9.s64 + 30852;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,30852(r9)
	PPC_STORE_U32(ctx.r9.u32 + 30852, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B49C"))) PPC_WEAK_FUNC(sub_8317B49C);
PPC_FUNC_IMPL(__imp__sub_8317B49C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B4A0"))) PPC_WEAK_FUNC(sub_8317B4A0);
PPC_FUNC_IMPL(__imp__sub_8317B4A0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,30876
	ctx.r10.s64 = ctx.r9.s64 + 30876;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,30876(r9)
	PPC_STORE_U32(ctx.r9.u32 + 30876, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B4C4"))) PPC_WEAK_FUNC(sub_8317B4C4);
PPC_FUNC_IMPL(__imp__sub_8317B4C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B4C8"))) PPC_WEAK_FUNC(sub_8317B4C8);
PPC_FUNC_IMPL(__imp__sub_8317B4C8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,30900
	ctx.r10.s64 = ctx.r9.s64 + 30900;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,30900(r9)
	PPC_STORE_U32(ctx.r9.u32 + 30900, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B4EC"))) PPC_WEAK_FUNC(sub_8317B4EC);
PPC_FUNC_IMPL(__imp__sub_8317B4EC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B4F0"))) PPC_WEAK_FUNC(sub_8317B4F0);
PPC_FUNC_IMPL(__imp__sub_8317B4F0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,30924
	ctx.r10.s64 = ctx.r9.s64 + 30924;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,30924(r9)
	PPC_STORE_U32(ctx.r9.u32 + 30924, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B514"))) PPC_WEAK_FUNC(sub_8317B514);
PPC_FUNC_IMPL(__imp__sub_8317B514) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B518"))) PPC_WEAK_FUNC(sub_8317B518);
PPC_FUNC_IMPL(__imp__sub_8317B518) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,30948
	ctx.r10.s64 = ctx.r9.s64 + 30948;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,30948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 30948, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B53C"))) PPC_WEAK_FUNC(sub_8317B53C);
PPC_FUNC_IMPL(__imp__sub_8317B53C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B540"))) PPC_WEAK_FUNC(sub_8317B540);
PPC_FUNC_IMPL(__imp__sub_8317B540) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,30972
	ctx.r10.s64 = ctx.r9.s64 + 30972;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,30972(r9)
	PPC_STORE_U32(ctx.r9.u32 + 30972, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B564"))) PPC_WEAK_FUNC(sub_8317B564);
PPC_FUNC_IMPL(__imp__sub_8317B564) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B568"))) PPC_WEAK_FUNC(sub_8317B568);
PPC_FUNC_IMPL(__imp__sub_8317B568) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,30996
	ctx.r10.s64 = ctx.r9.s64 + 30996;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,30996(r9)
	PPC_STORE_U32(ctx.r9.u32 + 30996, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B58C"))) PPC_WEAK_FUNC(sub_8317B58C);
PPC_FUNC_IMPL(__imp__sub_8317B58C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B590"))) PPC_WEAK_FUNC(sub_8317B590);
PPC_FUNC_IMPL(__imp__sub_8317B590) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31020
	ctx.r10.s64 = ctx.r9.s64 + 31020;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31020(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31020, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B5B4"))) PPC_WEAK_FUNC(sub_8317B5B4);
PPC_FUNC_IMPL(__imp__sub_8317B5B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B5B8"))) PPC_WEAK_FUNC(sub_8317B5B8);
PPC_FUNC_IMPL(__imp__sub_8317B5B8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31044
	ctx.r10.s64 = ctx.r9.s64 + 31044;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31044(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31044, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B5DC"))) PPC_WEAK_FUNC(sub_8317B5DC);
PPC_FUNC_IMPL(__imp__sub_8317B5DC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B5E0"))) PPC_WEAK_FUNC(sub_8317B5E0);
PPC_FUNC_IMPL(__imp__sub_8317B5E0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31068
	ctx.r10.s64 = ctx.r9.s64 + 31068;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31068(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31068, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B604"))) PPC_WEAK_FUNC(sub_8317B604);
PPC_FUNC_IMPL(__imp__sub_8317B604) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B608"))) PPC_WEAK_FUNC(sub_8317B608);
PPC_FUNC_IMPL(__imp__sub_8317B608) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31092
	ctx.r10.s64 = ctx.r9.s64 + 31092;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31092(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31092, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B62C"))) PPC_WEAK_FUNC(sub_8317B62C);
PPC_FUNC_IMPL(__imp__sub_8317B62C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B630"))) PPC_WEAK_FUNC(sub_8317B630);
PPC_FUNC_IMPL(__imp__sub_8317B630) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31116
	ctx.r10.s64 = ctx.r9.s64 + 31116;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31116(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31116, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B654"))) PPC_WEAK_FUNC(sub_8317B654);
PPC_FUNC_IMPL(__imp__sub_8317B654) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B658"))) PPC_WEAK_FUNC(sub_8317B658);
PPC_FUNC_IMPL(__imp__sub_8317B658) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31140
	ctx.r10.s64 = ctx.r9.s64 + 31140;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31140(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31140, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B67C"))) PPC_WEAK_FUNC(sub_8317B67C);
PPC_FUNC_IMPL(__imp__sub_8317B67C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B680"))) PPC_WEAK_FUNC(sub_8317B680);
PPC_FUNC_IMPL(__imp__sub_8317B680) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31164
	ctx.r10.s64 = ctx.r9.s64 + 31164;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31164(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31164, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B6A4"))) PPC_WEAK_FUNC(sub_8317B6A4);
PPC_FUNC_IMPL(__imp__sub_8317B6A4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B6A8"))) PPC_WEAK_FUNC(sub_8317B6A8);
PPC_FUNC_IMPL(__imp__sub_8317B6A8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31188
	ctx.r10.s64 = ctx.r9.s64 + 31188;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31188(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31188, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B6CC"))) PPC_WEAK_FUNC(sub_8317B6CC);
PPC_FUNC_IMPL(__imp__sub_8317B6CC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B6D0"))) PPC_WEAK_FUNC(sub_8317B6D0);
PPC_FUNC_IMPL(__imp__sub_8317B6D0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31212
	ctx.r10.s64 = ctx.r9.s64 + 31212;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31212(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31212, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B6F4"))) PPC_WEAK_FUNC(sub_8317B6F4);
PPC_FUNC_IMPL(__imp__sub_8317B6F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B6F8"))) PPC_WEAK_FUNC(sub_8317B6F8);
PPC_FUNC_IMPL(__imp__sub_8317B6F8) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31236
	ctx.r10.s64 = ctx.r9.s64 + 31236;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31236(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31236, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B71C"))) PPC_WEAK_FUNC(sub_8317B71C);
PPC_FUNC_IMPL(__imp__sub_8317B71C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8317B720"))) PPC_WEAK_FUNC(sub_8317B720);
PPC_FUNC_IMPL(__imp__sub_8317B720) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31956
	ctx.r9.s64 = -2094268416;
	// lis r11,-32240
	ctx.r11.s64 = -2112880640;
	// addi r10,r9,31260
	ctx.r10.s64 = ctx.r9.s64 + 31260;
	// addi r11,r11,22180
	ctx.r11.s64 = ctx.r11.s64 + 22180;
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// stw r11,31260(r9)
	PPC_STORE_U32(ctx.r9.u32 + 31260, ctx.r11.u32);
	// addi r3,r10,4
	ctx.r3.s64 = ctx.r10.s64 + 4;
	// addi r4,r8,20408
	ctx.r4.s64 = ctx.r8.s64 + 20408;
	// b 0x824f8828
	sub_824F8828(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8317B744"))) PPC_WEAK_FUNC(sub_8317B744);
PPC_FUNC_IMPL(__imp__sub_8317B744) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

