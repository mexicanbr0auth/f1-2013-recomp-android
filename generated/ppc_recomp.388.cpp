#include "ppc_recomp_shared.h"

__attribute__((alias("__imp__sub_8316DC44"))) PPC_WEAK_FUNC(sub_8316DC44);
PPC_FUNC_IMPL(__imp__sub_8316DC44) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DC48"))) PPC_WEAK_FUNC(sub_8316DC48);
PPC_FUNC_IMPL(__imp__sub_8316DC48) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16268
	ctx.r11.s64 = ctx.r11.s64 + 16268;
	// beq cr6,0x8316dc6c
	if (ctx.cr6.eq) goto loc_8316DC6C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316dc74
	goto loc_8316DC74;
loc_8316DC6C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DC74:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316dc94
	if (ctx.cr6.eq) goto loc_8316DC94;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316dc9c
	goto loc_8316DC9C;
loc_8316DC94:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DC9C:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23832
	ctx.r3.s64 = ctx.r8.s64 + -23832;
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

__attribute__((alias("__imp__sub_8316DCBC"))) PPC_WEAK_FUNC(sub_8316DCBC);
PPC_FUNC_IMPL(__imp__sub_8316DCBC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DCC0"))) PPC_WEAK_FUNC(sub_8316DCC0);
PPC_FUNC_IMPL(__imp__sub_8316DCC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16288
	ctx.r11.s64 = ctx.r11.s64 + 16288;
	// beq cr6,0x8316dce4
	if (ctx.cr6.eq) goto loc_8316DCE4;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316dcec
	goto loc_8316DCEC;
loc_8316DCE4:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DCEC:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316dd0c
	if (ctx.cr6.eq) goto loc_8316DD0C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316dd14
	goto loc_8316DD14;
loc_8316DD0C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DD14:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23816
	ctx.r3.s64 = ctx.r8.s64 + -23816;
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

__attribute__((alias("__imp__sub_8316DD34"))) PPC_WEAK_FUNC(sub_8316DD34);
PPC_FUNC_IMPL(__imp__sub_8316DD34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DD38"))) PPC_WEAK_FUNC(sub_8316DD38);
PPC_FUNC_IMPL(__imp__sub_8316DD38) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16308
	ctx.r11.s64 = ctx.r11.s64 + 16308;
	// beq cr6,0x8316dd5c
	if (ctx.cr6.eq) goto loc_8316DD5C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316dd64
	goto loc_8316DD64;
loc_8316DD5C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DD64:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316dd84
	if (ctx.cr6.eq) goto loc_8316DD84;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316dd8c
	goto loc_8316DD8C;
loc_8316DD84:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DD8C:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23800
	ctx.r3.s64 = ctx.r8.s64 + -23800;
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

__attribute__((alias("__imp__sub_8316DDAC"))) PPC_WEAK_FUNC(sub_8316DDAC);
PPC_FUNC_IMPL(__imp__sub_8316DDAC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DDB0"))) PPC_WEAK_FUNC(sub_8316DDB0);
PPC_FUNC_IMPL(__imp__sub_8316DDB0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16328
	ctx.r11.s64 = ctx.r11.s64 + 16328;
	// beq cr6,0x8316ddd4
	if (ctx.cr6.eq) goto loc_8316DDD4;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316dddc
	goto loc_8316DDDC;
loc_8316DDD4:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DDDC:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316ddfc
	if (ctx.cr6.eq) goto loc_8316DDFC;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316de04
	goto loc_8316DE04;
loc_8316DDFC:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DE04:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23784
	ctx.r3.s64 = ctx.r8.s64 + -23784;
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

__attribute__((alias("__imp__sub_8316DE24"))) PPC_WEAK_FUNC(sub_8316DE24);
PPC_FUNC_IMPL(__imp__sub_8316DE24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DE28"))) PPC_WEAK_FUNC(sub_8316DE28);
PPC_FUNC_IMPL(__imp__sub_8316DE28) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16348
	ctx.r11.s64 = ctx.r11.s64 + 16348;
	// beq cr6,0x8316de4c
	if (ctx.cr6.eq) goto loc_8316DE4C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316de54
	goto loc_8316DE54;
loc_8316DE4C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DE54:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316de74
	if (ctx.cr6.eq) goto loc_8316DE74;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316de7c
	goto loc_8316DE7C;
loc_8316DE74:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DE7C:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23768
	ctx.r3.s64 = ctx.r8.s64 + -23768;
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

__attribute__((alias("__imp__sub_8316DE9C"))) PPC_WEAK_FUNC(sub_8316DE9C);
PPC_FUNC_IMPL(__imp__sub_8316DE9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DEA0"))) PPC_WEAK_FUNC(sub_8316DEA0);
PPC_FUNC_IMPL(__imp__sub_8316DEA0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16368
	ctx.r11.s64 = ctx.r11.s64 + 16368;
	// beq cr6,0x8316dec4
	if (ctx.cr6.eq) goto loc_8316DEC4;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316decc
	goto loc_8316DECC;
loc_8316DEC4:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DECC:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316deec
	if (ctx.cr6.eq) goto loc_8316DEEC;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316def4
	goto loc_8316DEF4;
loc_8316DEEC:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DEF4:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23752
	ctx.r3.s64 = ctx.r8.s64 + -23752;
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

__attribute__((alias("__imp__sub_8316DF14"))) PPC_WEAK_FUNC(sub_8316DF14);
PPC_FUNC_IMPL(__imp__sub_8316DF14) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DF18"))) PPC_WEAK_FUNC(sub_8316DF18);
PPC_FUNC_IMPL(__imp__sub_8316DF18) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16388
	ctx.r11.s64 = ctx.r11.s64 + 16388;
	// beq cr6,0x8316df3c
	if (ctx.cr6.eq) goto loc_8316DF3C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316df44
	goto loc_8316DF44;
loc_8316DF3C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DF44:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316df64
	if (ctx.cr6.eq) goto loc_8316DF64;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316df6c
	goto loc_8316DF6C;
loc_8316DF64:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DF6C:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23736
	ctx.r3.s64 = ctx.r8.s64 + -23736;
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

__attribute__((alias("__imp__sub_8316DF8C"))) PPC_WEAK_FUNC(sub_8316DF8C);
PPC_FUNC_IMPL(__imp__sub_8316DF8C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316DF90"))) PPC_WEAK_FUNC(sub_8316DF90);
PPC_FUNC_IMPL(__imp__sub_8316DF90) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16408
	ctx.r11.s64 = ctx.r11.s64 + 16408;
	// beq cr6,0x8316dfb4
	if (ctx.cr6.eq) goto loc_8316DFB4;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316dfbc
	goto loc_8316DFBC;
loc_8316DFB4:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316DFBC:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316dfdc
	if (ctx.cr6.eq) goto loc_8316DFDC;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316dfe4
	goto loc_8316DFE4;
loc_8316DFDC:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316DFE4:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23720
	ctx.r3.s64 = ctx.r8.s64 + -23720;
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

__attribute__((alias("__imp__sub_8316E004"))) PPC_WEAK_FUNC(sub_8316E004);
PPC_FUNC_IMPL(__imp__sub_8316E004) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E008"))) PPC_WEAK_FUNC(sub_8316E008);
PPC_FUNC_IMPL(__imp__sub_8316E008) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32046
	ctx.r11.s64 = -2100166656;
	// addi r10,r11,27488
	ctx.r10.s64 = ctx.r11.s64 + 27488;
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// addi r11,r11,16428
	ctx.r11.s64 = ctx.r11.s64 + 16428;
	// beq cr6,0x8316e02c
	if (ctx.cr6.eq) goto loc_8316E02C;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27488
	ctx.r10.s64 = ctx.r10.s64 + 27488;
	// b 0x8316e034
	goto loc_8316E034;
loc_8316E02C:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20624
	ctx.r10.s64 = ctx.r10.s64 + -20624;
loc_8316E034:
	// stw r10,8(r11)
	PPC_STORE_U32(ctx.r11.u32 + 8, ctx.r10.u32);
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r9,r10,27576
	ctx.r9.s64 = ctx.r10.s64 + 27576;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// beq cr6,0x8316e054
	if (ctx.cr6.eq) goto loc_8316E054;
	// lis r10,-32046
	ctx.r10.s64 = -2100166656;
	// addi r10,r10,27576
	ctx.r10.s64 = ctx.r10.s64 + 27576;
	// b 0x8316e05c
	goto loc_8316E05C;
loc_8316E054:
	// lis r10,-32048
	ctx.r10.s64 = -2100297728;
	// addi r10,r10,-20584
	ctx.r10.s64 = ctx.r10.s64 + -20584;
loc_8316E05C:
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// stw r10,12(r11)
	PPC_STORE_U32(ctx.r11.u32 + 12, ctx.r10.u32);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-23704
	ctx.r3.s64 = ctx.r8.s64 + -23704;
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

__attribute__((alias("__imp__sub_8316E07C"))) PPC_WEAK_FUNC(sub_8316E07C);
PPC_FUNC_IMPL(__imp__sub_8316E07C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E080"))) PPC_WEAK_FUNC(sub_8316E080);
PPC_FUNC_IMPL(__imp__sub_8316E080) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-21336
	ctx.r3.s64 = ctx.r11.s64 + -21336;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316E08C"))) PPC_WEAK_FUNC(sub_8316E08C);
PPC_FUNC_IMPL(__imp__sub_8316E08C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E090"))) PPC_WEAK_FUNC(sub_8316E090);
PPC_FUNC_IMPL(__imp__sub_8316E090) {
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
	// li r4,4096
	ctx.r4.s64 = 4096;
	// addi r31,r11,16448
	ctx.r31.s64 = ctx.r11.s64 + 16448;
	// mr r3,r31
	ctx.r3.u64 = ctx.r31.u64;
	// bl 0x82cf38a8
	ctx.lr = 0x8316E0B4;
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
loc_8316E0C8:
	// stwu r9,4(r11)
	ea = 4 + ctx.r11.u32;
	PPC_STORE_U32(ea, ctx.r9.u32);
	ctx.r11.u32 = ea;
	// bdnz 0x8316e0c8
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8316E0C8;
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
	// addi r3,r11,-24432
	ctx.r3.s64 = ctx.r11.s64 + -24432;
	// bl 0x82ae4088
	ctx.lr = 0x8316E0EC;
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

__attribute__((alias("__imp__sub_8316E100"))) PPC_WEAK_FUNC(sub_8316E100);
PPC_FUNC_IMPL(__imp__sub_8316E100) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// li r10,2
	ctx.r10.s64 = 2;
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// addi r11,r11,12480
	ctx.r11.s64 = ctx.r11.s64 + 12480;
	// mtctr r10
	ctx.ctr.u64 = ctx.r10.u64;
	// addi r11,r11,-4
	ctx.r11.s64 = ctx.r11.s64 + -4;
	// li r10,0
	ctx.r10.s64 = 0;
loc_8316E118:
	// stwu r10,4(r11)
	ea = 4 + ctx.r11.u32;
	PPC_STORE_U32(ea, ctx.r10.u32);
	ctx.r11.u32 = ea;
	// bdnz 0x8316e118
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8316E118;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E124"))) PPC_WEAK_FUNC(sub_8316E124);
PPC_FUNC_IMPL(__imp__sub_8316E124) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E128"))) PPC_WEAK_FUNC(sub_8316E128);
PPC_FUNC_IMPL(__imp__sub_8316E128) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,16600
	ctx.r3.s64 = ctx.r11.s64 + 16600;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316E140;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21720
	ctx.r3.s64 = ctx.r10.s64 + -21720;
	// bl 0x82ae4088
	ctx.lr = 0x8316E14C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E15C"))) PPC_WEAK_FUNC(sub_8316E15C);
PPC_FUNC_IMPL(__imp__sub_8316E15C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E160"))) PPC_WEAK_FUNC(sub_8316E160);
PPC_FUNC_IMPL(__imp__sub_8316E160) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,16680
	ctx.r3.s64 = ctx.r11.s64 + 16680;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316E178;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21704
	ctx.r3.s64 = ctx.r10.s64 + -21704;
	// bl 0x82ae4088
	ctx.lr = 0x8316E184;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E194"))) PPC_WEAK_FUNC(sub_8316E194);
PPC_FUNC_IMPL(__imp__sub_8316E194) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E198"))) PPC_WEAK_FUNC(sub_8316E198);
PPC_FUNC_IMPL(__imp__sub_8316E198) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,2768
	ctx.r8.s64 = ctx.r11.s64 + 2768;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,16760
	ctx.r3.s64 = ctx.r6.s64 + 16760;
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
	ctx.lr = 0x8316E1E4;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-21688
	ctx.r3.s64 = ctx.r5.s64 + -21688;
	// bl 0x82ae4088
	ctx.lr = 0x8316E1F0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E200"))) PPC_WEAK_FUNC(sub_8316E200);
PPC_FUNC_IMPL(__imp__sub_8316E200) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-24872
	ctx.r3.s64 = ctx.r11.s64 + -24872;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316E20C"))) PPC_WEAK_FUNC(sub_8316E20C);
PPC_FUNC_IMPL(__imp__sub_8316E20C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E210"))) PPC_WEAK_FUNC(sub_8316E210);
PPC_FUNC_IMPL(__imp__sub_8316E210) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-24864
	ctx.r3.s64 = ctx.r11.s64 + -24864;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316E21C"))) PPC_WEAK_FUNC(sub_8316E21C);
PPC_FUNC_IMPL(__imp__sub_8316E21C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E220"))) PPC_WEAK_FUNC(sub_8316E220);
PPC_FUNC_IMPL(__imp__sub_8316E220) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,16864
	ctx.r3.s64 = ctx.r11.s64 + 16864;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316E238;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21672
	ctx.r3.s64 = ctx.r10.s64 + -21672;
	// bl 0x82ae4088
	ctx.lr = 0x8316E244;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E254"))) PPC_WEAK_FUNC(sub_8316E254);
PPC_FUNC_IMPL(__imp__sub_8316E254) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E258"))) PPC_WEAK_FUNC(sub_8316E258);
PPC_FUNC_IMPL(__imp__sub_8316E258) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,16944
	ctx.r3.s64 = ctx.r11.s64 + 16944;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316E270;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21656
	ctx.r3.s64 = ctx.r10.s64 + -21656;
	// bl 0x82ae4088
	ctx.lr = 0x8316E27C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E28C"))) PPC_WEAK_FUNC(sub_8316E28C);
PPC_FUNC_IMPL(__imp__sub_8316E28C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E290"))) PPC_WEAK_FUNC(sub_8316E290);
PPC_FUNC_IMPL(__imp__sub_8316E290) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-24840
	ctx.r3.s64 = ctx.r11.s64 + -24840;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316E29C"))) PPC_WEAK_FUNC(sub_8316E29C);
PPC_FUNC_IMPL(__imp__sub_8316E29C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E2A0"))) PPC_WEAK_FUNC(sub_8316E2A0);
PPC_FUNC_IMPL(__imp__sub_8316E2A0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,17032
	ctx.r3.s64 = ctx.r11.s64 + 17032;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316E2B8;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21640
	ctx.r3.s64 = ctx.r10.s64 + -21640;
	// bl 0x82ae4088
	ctx.lr = 0x8316E2C4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E2D4"))) PPC_WEAK_FUNC(sub_8316E2D4);
PPC_FUNC_IMPL(__imp__sub_8316E2D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E2D8"))) PPC_WEAK_FUNC(sub_8316E2D8);
PPC_FUNC_IMPL(__imp__sub_8316E2D8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r11,r11,17112
	ctx.r11.s64 = ctx.r11.s64 + 17112;
	// addi r3,r11,4
	ctx.r3.s64 = ctx.r11.s64 + 4;
	// bl 0x8317bebc
	ctx.lr = 0x8316E2F4;
	__imp__RtlInitializeCriticalSection(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-24816
	ctx.r3.s64 = ctx.r10.s64 + -24816;
	// bl 0x82ae4088
	ctx.lr = 0x8316E300;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E310"))) PPC_WEAK_FUNC(sub_8316E310);
PPC_FUNC_IMPL(__imp__sub_8316E310) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,17144
	ctx.r3.s64 = ctx.r11.s64 + 17144;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316E328;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21624
	ctx.r3.s64 = ctx.r10.s64 + -21624;
	// bl 0x82ae4088
	ctx.lr = 0x8316E334;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E344"))) PPC_WEAK_FUNC(sub_8316E344);
PPC_FUNC_IMPL(__imp__sub_8316E344) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E348"))) PPC_WEAK_FUNC(sub_8316E348);
PPC_FUNC_IMPL(__imp__sub_8316E348) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,17224
	ctx.r3.s64 = ctx.r11.s64 + 17224;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316E360;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21608
	ctx.r3.s64 = ctx.r10.s64 + -21608;
	// bl 0x82ae4088
	ctx.lr = 0x8316E36C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E37C"))) PPC_WEAK_FUNC(sub_8316E37C);
PPC_FUNC_IMPL(__imp__sub_8316E37C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E380"))) PPC_WEAK_FUNC(sub_8316E380);
PPC_FUNC_IMPL(__imp__sub_8316E380) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r11,17304
	ctx.r3.s64 = ctx.r11.s64 + 17304;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316E398;
	sub_82D2B5C0(ctx, base);
	// lis r10,-31976
	ctx.r10.s64 = -2095579136;
	// addi r3,r10,-21592
	ctx.r3.s64 = ctx.r10.s64 + -21592;
	// bl 0x82ae4088
	ctx.lr = 0x8316E3A4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E3B4"))) PPC_WEAK_FUNC(sub_8316E3B4);
PPC_FUNC_IMPL(__imp__sub_8316E3B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E3B8"))) PPC_WEAK_FUNC(sub_8316E3B8);
PPC_FUNC_IMPL(__imp__sub_8316E3B8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r8,r11,2820
	ctx.r8.s64 = ctx.r11.s64 + 2820;
	// lis r7,-31940
	ctx.r7.s64 = -2093219840;
	// lis r6,-31956
	ctx.r6.s64 = -2094268416;
	// lwz r11,-1376(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + -1376);
	// addi r3,r6,17384
	ctx.r3.s64 = ctx.r6.s64 + 17384;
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
	ctx.lr = 0x8316E404;
	sub_82D2B5C0(ctx, base);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// addi r3,r5,-21576
	ctx.r3.s64 = ctx.r5.s64 + -21576;
	// bl 0x82ae4088
	ctx.lr = 0x8316E410;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E420"))) PPC_WEAK_FUNC(sub_8316E420);
PPC_FUNC_IMPL(__imp__sub_8316E420) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,2832
	ctx.r7.s64 = ctx.r11.s64 + 2832;
	// lis r5,-31956
	ctx.r5.s64 = -2094268416;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// addi r4,r5,17464
	ctx.r4.s64 = ctx.r5.s64 + 17464;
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
	ctx.lr = 0x8316E494;
	sub_82D2B5C0(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-21560
	ctx.r3.s64 = ctx.r9.s64 + -21560;
	// bl 0x82ae4088
	ctx.lr = 0x8316E4A0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E4B0"))) PPC_WEAK_FUNC(sub_8316E4B0);
PPC_FUNC_IMPL(__imp__sub_8316E4B0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34a4
	ctx.lr = 0x8316E4B8;
	__savegprlr_19(ctx, base);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r31,-31940
	ctx.r31.s64 = -2093219840;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r19,r31,12944
	ctx.r19.s64 = ctx.r31.s64 + 12944;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x82cfe538
	ctx.lr = 0x8316E4D0;
	sub_82CFE538(ctx, base);
	// li r5,7
	ctx.r5.s64 = 7;
	// li r4,1
	ctx.r4.s64 = 1;
	// stw r5,28(r19)
	PPC_STORE_U32(ctx.r19.u32 + 28, ctx.r5.u32);
	// li r10,6
	ctx.r10.s64 = 6;
	// li r9,7
	ctx.r9.s64 = 7;
	// stw r4,36(r19)
	PPC_STORE_U32(ctx.r19.u32 + 36, ctx.r4.u32);
	// li r6,0
	ctx.r6.s64 = 0;
	// stw r10,12944(r31)
	PPC_STORE_U32(ctx.r31.u32 + 12944, ctx.r10.u32);
	// stw r10,12(r19)
	PPC_STORE_U32(ctx.r19.u32 + 12, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r9,4(r19)
	PPC_STORE_U32(ctx.r19.u32 + 4, ctx.r9.u32);
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r6,20(r19)
	PPC_STORE_U32(ctx.r19.u32 + 20, ctx.r6.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// lis r6,-32256
	ctx.r6.s64 = -2113929216;
	// stw r10,84(r19)
	PPC_STORE_U32(ctx.r19.u32 + 84, ctx.r10.u32);
	// li r11,-1
	ctx.r11.s64 = -1;
	// stw r8,8(r19)
	PPC_STORE_U32(ctx.r19.u32 + 8, ctx.r8.u32);
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// stw r9,72(r19)
	PPC_STORE_U32(ctx.r19.u32 + 72, ctx.r9.u32);
	// li r7,7
	ctx.r7.s64 = 7;
	// stw r11,24(r19)
	PPC_STORE_U32(ctx.r19.u32 + 24, ctx.r11.u32);
	// li r3,6
	ctx.r3.s64 = 6;
	// stw r11,76(r19)
	PPC_STORE_U32(ctx.r19.u32 + 76, ctx.r11.u32);
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
	// lfs f13,9840(r6)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r6.u32 + 9840);
	ctx.f13.f64 = double(temp.f32);
	// stw r7,16(r19)
	PPC_STORE_U32(ctx.r19.u32 + 16, ctx.r7.u32);
	// li r7,0
	ctx.r7.s64 = 0;
	// stw r3,40(r19)
	PPC_STORE_U32(ctx.r19.u32 + 40, ctx.r3.u32);
	// li r31,0
	ctx.r31.s64 = 0;
	// li r30,0
	ctx.r30.s64 = 0;
	// lfs f0,9884(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// li r29,0
	ctx.r29.s64 = 0;
	// stw r11,100(r19)
	PPC_STORE_U32(ctx.r19.u32 + 100, ctx.r11.u32);
	// li r28,7
	ctx.r28.s64 = 7;
	// stw r11,116(r19)
	PPC_STORE_U32(ctx.r19.u32 + 116, ctx.r11.u32);
	// li r27,0
	ctx.r27.s64 = 0;
	// stw r11,120(r19)
	PPC_STORE_U32(ctx.r19.u32 + 120, ctx.r11.u32);
	// lbz r5,125(r19)
	ctx.r5.u64 = PPC_LOAD_U8(ctx.r19.u32 + 125);
	// li r26,7
	ctx.r26.s64 = 7;
	// lbz r24,126(r19)
	ctx.r24.u64 = PPC_LOAD_U8(ctx.r19.u32 + 126);
	// li r22,0
	ctx.r22.s64 = 0;
	// ori r4,r5,128
	ctx.r4.u64 = ctx.r5.u64 | 128;
	// lbz r23,127(r19)
	ctx.r23.u64 = PPC_LOAD_U8(ctx.r19.u32 + 127);
	// rlwinm r8,r24,0,24,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r24.u32 | (ctx.r24.u64 << 32), 0) & 0xFE;
	// lbz r25,124(r19)
	ctx.r25.u64 = PPC_LOAD_U8(ctx.r19.u32 + 124);
	// clrlwi r4,r4,24
	ctx.r4.u64 = ctx.r4.u32 & 0xFF;
	// stfs f0,32(r19)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r19.u32 + 32, temp.u32);
	// clrlwi r23,r23,25
	ctx.r23.u64 = ctx.r23.u32 & 0x7F;
	// stfs f0,52(r19)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r19.u32 + 52, temp.u32);
	// ori r9,r4,32
	ctx.r9.u64 = ctx.r4.u64 | 32;
	// stfs f0,56(r19)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r19.u32 + 56, temp.u32);
	// li r21,0
	ctx.r21.s64 = 0;
	// stfs f13,60(r19)
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r19.u32 + 60, temp.u32);
	// clrlwi r6,r9,24
	ctx.r6.u64 = ctx.r9.u32 & 0xFF;
	// stw r7,88(r19)
	PPC_STORE_U32(ctx.r19.u32 + 88, ctx.r7.u32);
	// li r20,0
	ctx.r20.s64 = 0;
	// stw r31,44(r19)
	PPC_STORE_U32(ctx.r19.u32 + 44, ctx.r31.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r30,48(r19)
	PPC_STORE_U32(ctx.r19.u32 + 48, ctx.r30.u32);
	// rlwinm r8,r8,0,28,26
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0xFFFFFFFFFFFFFFEF;
	// stw r29,64(r19)
	PPC_STORE_U32(ctx.r19.u32 + 64, ctx.r29.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r28,68(r19)
	PPC_STORE_U32(ctx.r19.u32 + 68, ctx.r28.u32);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// stw r27,80(r19)
	PPC_STORE_U32(ctx.r19.u32 + 80, ctx.r27.u32);
	// stw r26,92(r19)
	PPC_STORE_U32(ctx.r19.u32 + 92, ctx.r26.u32);
	// ori r10,r8,192
	ctx.r10.u64 = ctx.r8.u64 | 192;
	// stb r23,127(r19)
	PPC_STORE_U8(ctx.r19.u32 + 127, ctx.r23.u8);
	// ori r11,r6,3
	ctx.r11.u64 = ctx.r6.u64 | 3;
	// stw r22,96(r19)
	PPC_STORE_U32(ctx.r19.u32 + 96, ctx.r22.u32);
	// li r12,149
	ctx.r12.s64 = 149;
	// stw r21,104(r19)
	PPC_STORE_U32(ctx.r19.u32 + 104, ctx.r21.u32);
	// stw r20,108(r19)
	PPC_STORE_U32(ctx.r19.u32 + 108, ctx.r20.u32);
	// stw r3,112(r19)
	PPC_STORE_U32(ctx.r19.u32 + 112, ctx.r3.u32);
	// stb r9,128(r19)
	PPC_STORE_U8(ctx.r19.u32 + 128, ctx.r9.u8);
	// and r9,r25,r12
	ctx.r9.u64 = ctx.r25.u64 & ctx.r12.u64;
	// stb r10,126(r19)
	PPC_STORE_U8(ctx.r19.u32 + 126, ctx.r10.u8);
	// stb r11,125(r19)
	PPC_STORE_U8(ctx.r19.u32 + 125, ctx.r11.u8);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// stb r9,124(r19)
	PPC_STORE_U8(ctx.r19.u32 + 124, ctx.r9.u8);
	// addi r3,r5,-24416
	ctx.r3.s64 = ctx.r5.s64 + -24416;
	// bl 0x82ae4088
	ctx.lr = 0x8316E61C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// b 0x82ae34f4
	__restgprlr_19(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316E624"))) PPC_WEAK_FUNC(sub_8316E624);
PPC_FUNC_IMPL(__imp__sub_8316E624) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E628"))) PPC_WEAK_FUNC(sub_8316E628);
PPC_FUNC_IMPL(__imp__sub_8316E628) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// bl 0x82ae34a4
	ctx.lr = 0x8316E630;
	__savegprlr_19(ctx, base);
	// stwu r1,-192(r1)
	ea = -192 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r31,-31940
	ctx.r31.s64 = -2093219840;
	// li r4,0
	ctx.r4.s64 = 0;
	// addi r19,r31,12544
	ctx.r19.s64 = ctx.r31.s64 + 12544;
	// mr r3,r19
	ctx.r3.u64 = ctx.r19.u64;
	// bl 0x82cfe538
	ctx.lr = 0x8316E648;
	sub_82CFE538(ctx, base);
	// li r5,7
	ctx.r5.s64 = 7;
	// li r4,1
	ctx.r4.s64 = 1;
	// stw r5,28(r19)
	PPC_STORE_U32(ctx.r19.u32 + 28, ctx.r5.u32);
	// li r10,6
	ctx.r10.s64 = 6;
	// li r9,7
	ctx.r9.s64 = 7;
	// stw r4,36(r19)
	PPC_STORE_U32(ctx.r19.u32 + 36, ctx.r4.u32);
	// li r6,0
	ctx.r6.s64 = 0;
	// stw r10,12544(r31)
	PPC_STORE_U32(ctx.r31.u32 + 12544, ctx.r10.u32);
	// stw r10,12(r19)
	PPC_STORE_U32(ctx.r19.u32 + 12, ctx.r10.u32);
	// li r10,0
	ctx.r10.s64 = 0;
	// stw r9,4(r19)
	PPC_STORE_U32(ctx.r19.u32 + 4, ctx.r9.u32);
	// li r8,0
	ctx.r8.s64 = 0;
	// stw r6,20(r19)
	PPC_STORE_U32(ctx.r19.u32 + 20, ctx.r6.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// lis r6,-32256
	ctx.r6.s64 = -2113929216;
	// stw r10,84(r19)
	PPC_STORE_U32(ctx.r19.u32 + 84, ctx.r10.u32);
	// li r11,-1
	ctx.r11.s64 = -1;
	// stw r8,8(r19)
	PPC_STORE_U32(ctx.r19.u32 + 8, ctx.r8.u32);
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// stw r9,72(r19)
	PPC_STORE_U32(ctx.r19.u32 + 72, ctx.r9.u32);
	// li r7,7
	ctx.r7.s64 = 7;
	// stw r11,24(r19)
	PPC_STORE_U32(ctx.r19.u32 + 24, ctx.r11.u32);
	// li r3,6
	ctx.r3.s64 = 6;
	// stw r11,76(r19)
	PPC_STORE_U32(ctx.r19.u32 + 76, ctx.r11.u32);
	// mr r8,r11
	ctx.r8.u64 = ctx.r11.u64;
	// lfs f13,9840(r6)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r6.u32 + 9840);
	ctx.f13.f64 = double(temp.f32);
	// stw r7,16(r19)
	PPC_STORE_U32(ctx.r19.u32 + 16, ctx.r7.u32);
	// li r7,0
	ctx.r7.s64 = 0;
	// stw r3,40(r19)
	PPC_STORE_U32(ctx.r19.u32 + 40, ctx.r3.u32);
	// li r31,0
	ctx.r31.s64 = 0;
	// li r30,0
	ctx.r30.s64 = 0;
	// lfs f0,9884(r10)
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + 9884);
	ctx.f0.f64 = double(temp.f32);
	// li r29,0
	ctx.r29.s64 = 0;
	// stw r11,100(r19)
	PPC_STORE_U32(ctx.r19.u32 + 100, ctx.r11.u32);
	// li r28,7
	ctx.r28.s64 = 7;
	// stw r11,116(r19)
	PPC_STORE_U32(ctx.r19.u32 + 116, ctx.r11.u32);
	// li r27,0
	ctx.r27.s64 = 0;
	// stw r11,120(r19)
	PPC_STORE_U32(ctx.r19.u32 + 120, ctx.r11.u32);
	// lbz r5,125(r19)
	ctx.r5.u64 = PPC_LOAD_U8(ctx.r19.u32 + 125);
	// li r26,7
	ctx.r26.s64 = 7;
	// lbz r24,126(r19)
	ctx.r24.u64 = PPC_LOAD_U8(ctx.r19.u32 + 126);
	// li r22,0
	ctx.r22.s64 = 0;
	// ori r4,r5,128
	ctx.r4.u64 = ctx.r5.u64 | 128;
	// lbz r23,127(r19)
	ctx.r23.u64 = PPC_LOAD_U8(ctx.r19.u32 + 127);
	// rlwinm r8,r24,0,24,30
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r24.u32 | (ctx.r24.u64 << 32), 0) & 0xFE;
	// lbz r25,124(r19)
	ctx.r25.u64 = PPC_LOAD_U8(ctx.r19.u32 + 124);
	// clrlwi r4,r4,24
	ctx.r4.u64 = ctx.r4.u32 & 0xFF;
	// stfs f0,32(r19)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r19.u32 + 32, temp.u32);
	// clrlwi r23,r23,25
	ctx.r23.u64 = ctx.r23.u32 & 0x7F;
	// stfs f0,52(r19)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r19.u32 + 52, temp.u32);
	// ori r9,r4,32
	ctx.r9.u64 = ctx.r4.u64 | 32;
	// stfs f0,56(r19)
	temp.f32 = float(ctx.f0.f64);
	PPC_STORE_U32(ctx.r19.u32 + 56, temp.u32);
	// li r21,0
	ctx.r21.s64 = 0;
	// stfs f13,60(r19)
	temp.f32 = float(ctx.f13.f64);
	PPC_STORE_U32(ctx.r19.u32 + 60, temp.u32);
	// clrlwi r6,r9,24
	ctx.r6.u64 = ctx.r9.u32 & 0xFF;
	// stw r7,88(r19)
	PPC_STORE_U32(ctx.r19.u32 + 88, ctx.r7.u32);
	// li r20,0
	ctx.r20.s64 = 0;
	// stw r31,44(r19)
	PPC_STORE_U32(ctx.r19.u32 + 44, ctx.r31.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// stw r30,48(r19)
	PPC_STORE_U32(ctx.r19.u32 + 48, ctx.r30.u32);
	// rlwinm r8,r8,0,28,26
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r8.u32 | (ctx.r8.u64 << 32), 0) & 0xFFFFFFFFFFFFFFEF;
	// stw r29,64(r19)
	PPC_STORE_U32(ctx.r19.u32 + 64, ctx.r29.u32);
	// li r9,0
	ctx.r9.s64 = 0;
	// stw r28,68(r19)
	PPC_STORE_U32(ctx.r19.u32 + 68, ctx.r28.u32);
	// mr r10,r11
	ctx.r10.u64 = ctx.r11.u64;
	// stw r27,80(r19)
	PPC_STORE_U32(ctx.r19.u32 + 80, ctx.r27.u32);
	// stw r26,92(r19)
	PPC_STORE_U32(ctx.r19.u32 + 92, ctx.r26.u32);
	// ori r10,r8,192
	ctx.r10.u64 = ctx.r8.u64 | 192;
	// stb r23,127(r19)
	PPC_STORE_U8(ctx.r19.u32 + 127, ctx.r23.u8);
	// ori r11,r6,3
	ctx.r11.u64 = ctx.r6.u64 | 3;
	// stw r22,96(r19)
	PPC_STORE_U32(ctx.r19.u32 + 96, ctx.r22.u32);
	// li r12,149
	ctx.r12.s64 = 149;
	// stw r21,104(r19)
	PPC_STORE_U32(ctx.r19.u32 + 104, ctx.r21.u32);
	// stw r20,108(r19)
	PPC_STORE_U32(ctx.r19.u32 + 108, ctx.r20.u32);
	// stw r3,112(r19)
	PPC_STORE_U32(ctx.r19.u32 + 112, ctx.r3.u32);
	// stb r9,128(r19)
	PPC_STORE_U8(ctx.r19.u32 + 128, ctx.r9.u8);
	// and r9,r25,r12
	ctx.r9.u64 = ctx.r25.u64 & ctx.r12.u64;
	// stb r10,126(r19)
	PPC_STORE_U8(ctx.r19.u32 + 126, ctx.r10.u8);
	// stb r11,125(r19)
	PPC_STORE_U8(ctx.r19.u32 + 125, ctx.r11.u8);
	// lis r5,-31976
	ctx.r5.s64 = -2095579136;
	// stb r9,124(r19)
	PPC_STORE_U8(ctx.r19.u32 + 124, ctx.r9.u8);
	// addi r3,r5,-24408
	ctx.r3.s64 = ctx.r5.s64 + -24408;
	// bl 0x82ae4088
	ctx.lr = 0x8316E794;
	sub_82AE4088(ctx, base);
	// addi r1,r1,192
	ctx.r1.s64 = ctx.r1.s64 + 192;
	// b 0x82ae34f4
	__restgprlr_19(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316E79C"))) PPC_WEAK_FUNC(sub_8316E79C);
PPC_FUNC_IMPL(__imp__sub_8316E79C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E7A0"))) PPC_WEAK_FUNC(sub_8316E7A0);
PPC_FUNC_IMPL(__imp__sub_8316E7A0) {
	PPC_FUNC_PROLOGUE();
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
	// li r10,40
	ctx.r10.s64 = 40;
	// addi r3,r11,17592
	ctx.r3.s64 = ctx.r11.s64 + 17592;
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
loc_8316E7D4:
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
	// bdnz 0x8316e7d4
	--ctx.ctr.u64;
	if (ctx.ctr.u32 != 0) goto loc_8316E7D4;
	// bl 0x82d2b5c0
	ctx.lr = 0x8316E808;
	sub_82D2B5C0(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-21544
	ctx.r3.s64 = ctx.r11.s64 + -21544;
	// bl 0x82ae4088
	ctx.lr = 0x8316E814;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E824"))) PPC_WEAK_FUNC(sub_8316E824);
PPC_FUNC_IMPL(__imp__sub_8316E824) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316E828"))) PPC_WEAK_FUNC(sub_8316E828);
PPC_FUNC_IMPL(__imp__sub_8316E828) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316e85c
	if (ctx.cr6.eq) goto loc_8316E85C;
loc_8316E83C:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316e85c
	if (!ctx.cr6.lt) goto loc_8316E85C;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316e83c
	if (!ctx.cr6.eq) goto loc_8316E83C;
loc_8316E85C:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,20352
	ctx.r7.s64 = ctx.r8.s64 + 20352;
	// addi r9,r9,7616
	ctx.r9.s64 = ctx.r9.s64 + 7616;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-21288
	ctx.r3.s64 = ctx.r6.s64 + -21288;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,20352(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20352, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316E888"))) PPC_WEAK_FUNC(sub_8316E888);
PPC_FUNC_IMPL(__imp__sub_8316E888) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// addi r5,r11,17020
	ctx.r5.s64 = ctx.r11.s64 + 17020;
	// addi r3,r9,14120
	ctx.r3.s64 = ctx.r9.s64 + 14120;
	// li r6,128
	ctx.r6.s64 = 128;
	// addi r4,r10,1752
	ctx.r4.s64 = ctx.r10.s64 + 1752;
	// bl 0x82d0f0b8
	ctx.lr = 0x8316E8B4;
	sub_82D0F0B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-21264
	ctx.r3.s64 = ctx.r8.s64 + -21264;
	// bl 0x82ae4088
	ctx.lr = 0x8316E8C0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E8D0"))) PPC_WEAK_FUNC(sub_8316E8D0);
PPC_FUNC_IMPL(__imp__sub_8316E8D0) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// addi r5,r11,17024
	ctx.r5.s64 = ctx.r11.s64 + 17024;
	// addi r3,r9,14800
	ctx.r3.s64 = ctx.r9.s64 + 14800;
	// li r6,128
	ctx.r6.s64 = 128;
	// addi r4,r10,4928
	ctx.r4.s64 = ctx.r10.s64 + 4928;
	// bl 0x82d0f0b8
	ctx.lr = 0x8316E8FC;
	sub_82D0F0B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-21256
	ctx.r3.s64 = ctx.r8.s64 + -21256;
	// bl 0x82ae4088
	ctx.lr = 0x8316E908;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316E918"))) PPC_WEAK_FUNC(sub_8316E918);
PPC_FUNC_IMPL(__imp__sub_8316E918) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316e94c
	if (ctx.cr6.eq) goto loc_8316E94C;
loc_8316E92C:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316e94c
	if (!ctx.cr6.lt) goto loc_8316E94C;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316e92c
	if (!ctx.cr6.eq) goto loc_8316E92C;
loc_8316E94C:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,20368
	ctx.r7.s64 = ctx.r8.s64 + 20368;
	// addi r9,r9,7808
	ctx.r9.s64 = ctx.r9.s64 + 7808;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-21248
	ctx.r3.s64 = ctx.r6.s64 + -21248;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,20368(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20368, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316E978"))) PPC_WEAK_FUNC(sub_8316E978);
PPC_FUNC_IMPL(__imp__sub_8316E978) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r9,0
	ctx.r9.s64 = 0;
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// stw r9,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r9.u32);
	// addi r7,r10,-31592
	ctx.r7.s64 = ctx.r10.s64 + -31592;
	// lwz r11,13896(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 13896);
	// li r9,4
	ctx.r9.s64 = 4;
	// lis r6,-32042
	ctx.r6.s64 = -2099904512;
	// stw r7,108(r1)
	PPC_STORE_U32(ctx.r1.u32 + 108, ctx.r7.u32);
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// stw r9,116(r1)
	PPC_STORE_U32(ctx.r1.u32 + 116, ctx.r9.u32);
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r10,r8,18160
	ctx.r10.s64 = ctx.r8.s64 + 18160;
	// stw r11,100(r1)
	PPC_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// addi r4,r4,17028
	ctx.r4.s64 = ctx.r4.s64 + 17028;
	// addi r3,r3,14912
	ctx.r3.s64 = ctx.r3.s64 + 14912;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r6,r6,-17392
	ctx.r6.s64 = ctx.r6.s64 + -17392;
	// addi r5,r5,6592
	ctx.r5.s64 = ctx.r5.s64 + 6592;
	// bl 0x82d19530
	ctx.lr = 0x8316E9E8;
	sub_82D19530(ctx, base);
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-21224
	ctx.r3.s64 = ctx.r6.s64 + -21224;
	// bl 0x82ae4088
	ctx.lr = 0x8316E9F4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316EA04"))) PPC_WEAK_FUNC(sub_8316EA04);
PPC_FUNC_IMPL(__imp__sub_8316EA04) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316EA08"))) PPC_WEAK_FUNC(sub_8316EA08);
PPC_FUNC_IMPL(__imp__sub_8316EA08) {
	PPC_FUNC_PROLOGUE();
	uint32_t ea{};
	// mflr r12
	ctx.r12.u64 = ctx.lr;
	// stw r12,-8(r1)
	PPC_STORE_U32(ctx.r1.u32 + -8, ctx.r12.u32);
	// stwu r1,-128(r1)
	ea = -128 + ctx.r1.u32;
	PPC_STORE_U32(ea, ctx.r1.u32);
	ctx.r1.u32 = ea;
	// lis r11,-31940
	ctx.r11.s64 = -2093219840;
	// li r9,0
	ctx.r9.s64 = 0;
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// stw r9,92(r1)
	PPC_STORE_U32(ctx.r1.u32 + 92, ctx.r9.u32);
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// stw r9,84(r1)
	PPC_STORE_U32(ctx.r1.u32 + 84, ctx.r9.u32);
	// addi r7,r10,-31592
	ctx.r7.s64 = ctx.r10.s64 + -31592;
	// lwz r11,13892(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 13892);
	// li r9,4
	ctx.r9.s64 = 4;
	// lis r6,-32042
	ctx.r6.s64 = -2099904512;
	// stw r7,108(r1)
	PPC_STORE_U32(ctx.r1.u32 + 108, ctx.r7.u32);
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// stw r9,116(r1)
	PPC_STORE_U32(ctx.r1.u32 + 116, ctx.r9.u32);
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r10,r8,18172
	ctx.r10.s64 = ctx.r8.s64 + 18172;
	// stw r11,100(r1)
	PPC_STORE_U32(ctx.r1.u32 + 100, ctx.r11.u32);
	// addi r4,r4,17060
	ctx.r4.s64 = ctx.r4.s64 + 17060;
	// addi r3,r3,16896
	ctx.r3.s64 = ctx.r3.s64 + 16896;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r6,r6,-17128
	ctx.r6.s64 = ctx.r6.s64 + -17128;
	// addi r5,r5,6592
	ctx.r5.s64 = ctx.r5.s64 + 6592;
	// bl 0x82d19530
	ctx.lr = 0x8316EA78;
	sub_82D19530(ctx, base);
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-21208
	ctx.r3.s64 = ctx.r6.s64 + -21208;
	// bl 0x82ae4088
	ctx.lr = 0x8316EA84;
	sub_82AE4088(ctx, base);
	// addi r1,r1,128
	ctx.r1.s64 = ctx.r1.s64 + 128;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316EA94"))) PPC_WEAK_FUNC(sub_8316EA94);
PPC_FUNC_IMPL(__imp__sub_8316EA94) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316EA98"))) PPC_WEAK_FUNC(sub_8316EA98);
PPC_FUNC_IMPL(__imp__sub_8316EA98) {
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
	// addi r10,r10,12560
	ctx.r10.s64 = ctx.r10.s64 + 12560;
	// addi r9,r9,18496
	ctx.r9.s64 = ctx.r9.s64 + 18496;
	// addi r8,r8,18448
	ctx.r8.s64 = ctx.r8.s64 + 18448;
	// addi r7,r7,12528
	ctx.r7.s64 = ctx.r7.s64 + 12528;
	// addi r6,r6,18464
	ctx.r6.s64 = ctx.r6.s64 + 18464;
	// lvx128 v63,r0,r11
	simde_mm_store_si128((simde__m128i*)ctx.v63.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r11.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r5,r5,18480
	ctx.r5.s64 = ctx.r5.s64 + 18480;
	// lvx128 v62,r0,r10
	simde_mm_store_si128((simde__m128i*)ctx.v62.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r10.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r4,-32245
	ctx.r4.s64 = -2113208320;
	// lvx128 v61,r0,r9
	simde_mm_store_si128((simde__m128i*)ctx.v61.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r9.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// lvx128 v60,r0,r8
	simde_mm_store_si128((simde__m128i*)ctx.v60.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r8.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// lvx128 v59,r0,r7
	simde_mm_store_si128((simde__m128i*)ctx.v59.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r7.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r4,r4,17904
	ctx.r4.s64 = ctx.r4.s64 + 17904;
	// lvx128 v58,r0,r6
	simde_mm_store_si128((simde__m128i*)ctx.v58.u8, simde_mm_shuffle_epi8(simde_mm_load_si128((simde__m128i*)(base + ((ctx.r6.u32) & ~0xF))), simde_mm_load_si128((simde__m128i*)VectorMaskL)));
	// addi r3,r3,16768
	ctx.r3.s64 = ctx.r3.s64 + 16768;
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

__attribute__((alias("__imp__sub_8316EB40"))) PPC_WEAK_FUNC(sub_8316EB40);
PPC_FUNC_IMPL(__imp__sub_8316EB40) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,18232
	ctx.r7.s64 = ctx.r11.s64 + 18232;
	// addi r6,r10,13856
	ctx.r6.s64 = ctx.r10.s64 + 13856;
	// addi r4,r4,17096
	ctx.r4.s64 = ctx.r4.s64 + 17096;
	// addi r3,r3,15456
	ctx.r3.s64 = ctx.r3.s64 + 15456;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,6
	ctx.r8.s64 = 6;
	// addi r5,r5,6472
	ctx.r5.s64 = ctx.r5.s64 + 6472;
	// bl 0x82d336b8
	ctx.lr = 0x8316EB80;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-21192
	ctx.r3.s64 = ctx.r11.s64 + -21192;
	// bl 0x82ae4088
	ctx.lr = 0x8316EB8C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316EB9C"))) PPC_WEAK_FUNC(sub_8316EB9C);
PPC_FUNC_IMPL(__imp__sub_8316EB9C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316EBA0"))) PPC_WEAK_FUNC(sub_8316EBA0);
PPC_FUNC_IMPL(__imp__sub_8316EBA0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r9,16256
	ctx.r3.s64 = ctx.r9.s64 + 16256;
	// addi r7,r11,18196
	ctx.r7.s64 = ctx.r11.s64 + 18196;
	// addi r4,r10,17120
	ctx.r4.s64 = ctx.r10.s64 + 17120;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,3
	ctx.r8.s64 = 3;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x8316EBD8;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-21176
	ctx.r3.s64 = ctx.r8.s64 + -21176;
	// bl 0x82ae4088
	ctx.lr = 0x8316EBE4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316EBF4"))) PPC_WEAK_FUNC(sub_8316EBF4);
PPC_FUNC_IMPL(__imp__sub_8316EBF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316EBF8"))) PPC_WEAK_FUNC(sub_8316EBF8);
PPC_FUNC_IMPL(__imp__sub_8316EBF8) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// addi r4,r9,17148
	ctx.r4.s64 = ctx.r9.s64 + 17148;
	// addi r3,r8,14496
	ctx.r3.s64 = ctx.r8.s64 + 14496;
	// addi r6,r11,10880
	ctx.r6.s64 = ctx.r11.s64 + 10880;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,6328
	ctx.r5.s64 = ctx.r10.s64 + 6328;
	// bl 0x82d336b8
	ctx.lr = 0x8316EC34;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-21160
	ctx.r3.s64 = ctx.r7.s64 + -21160;
	// bl 0x82ae4088
	ctx.lr = 0x8316EC40;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316EC50"))) PPC_WEAK_FUNC(sub_8316EC50);
PPC_FUNC_IMPL(__imp__sub_8316EC50) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316ec84
	if (ctx.cr6.eq) goto loc_8316EC84;
loc_8316EC64:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316ec84
	if (!ctx.cr6.lt) goto loc_8316EC84;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316ec64
	if (!ctx.cr6.eq) goto loc_8316EC64;
loc_8316EC84:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,20384
	ctx.r7.s64 = ctx.r8.s64 + 20384;
	// addi r9,r9,7416
	ctx.r9.s64 = ctx.r9.s64 + 7416;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-21144
	ctx.r3.s64 = ctx.r6.s64 + -21144;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,20384(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20384, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316ECB0"))) PPC_WEAK_FUNC(sub_8316ECB0);
PPC_FUNC_IMPL(__imp__sub_8316ECB0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316ece4
	if (ctx.cr6.eq) goto loc_8316ECE4;
loc_8316ECC4:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316ece4
	if (!ctx.cr6.lt) goto loc_8316ECE4;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316ecc4
	if (!ctx.cr6.eq) goto loc_8316ECC4;
loc_8316ECE4:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,20400
	ctx.r7.s64 = ctx.r8.s64 + 20400;
	// addi r9,r9,8376
	ctx.r9.s64 = ctx.r9.s64 + 8376;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-21120
	ctx.r3.s64 = ctx.r6.s64 + -21120;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,20400(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20400, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316ED10"))) PPC_WEAK_FUNC(sub_8316ED10);
PPC_FUNC_IMPL(__imp__sub_8316ED10) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r10,15696
	ctx.r3.s64 = ctx.r10.s64 + 15696;
	// bl 0x82d33638
	ctx.lr = 0x8316ED30;
	sub_82D33638(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-21096
	ctx.r3.s64 = ctx.r9.s64 + -21096;
	// bl 0x82ae4088
	ctx.lr = 0x8316ED3C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316ED4C"))) PPC_WEAK_FUNC(sub_8316ED4C);
PPC_FUNC_IMPL(__imp__sub_8316ED4C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316ED50"))) PPC_WEAK_FUNC(sub_8316ED50);
PPC_FUNC_IMPL(__imp__sub_8316ED50) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-21080
	ctx.r3.s64 = ctx.r11.s64 + -21080;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316ED5C"))) PPC_WEAK_FUNC(sub_8316ED5C);
PPC_FUNC_IMPL(__imp__sub_8316ED5C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316ED60"))) PPC_WEAK_FUNC(sub_8316ED60);
PPC_FUNC_IMPL(__imp__sub_8316ED60) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316ed94
	if (ctx.cr6.eq) goto loc_8316ED94;
loc_8316ED74:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316ed94
	if (!ctx.cr6.lt) goto loc_8316ED94;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316ed74
	if (!ctx.cr6.eq) goto loc_8316ED74;
loc_8316ED94:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,20432
	ctx.r7.s64 = ctx.r8.s64 + 20432;
	// addi r9,r9,7416
	ctx.r9.s64 = ctx.r9.s64 + 7416;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-21072
	ctx.r3.s64 = ctx.r6.s64 + -21072;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,20432(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20432, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316EDC0"))) PPC_WEAK_FUNC(sub_8316EDC0);
PPC_FUNC_IMPL(__imp__sub_8316EDC0) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32042
	ctx.r10.s64 = -2099904512;
	// addi r4,r9,17188
	ctx.r4.s64 = ctx.r9.s64 + 17188;
	// addi r3,r8,14040
	ctx.r3.s64 = ctx.r8.s64 + 14040;
	// addi r6,r11,12400
	ctx.r6.s64 = ctx.r11.s64 + 12400;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-21496
	ctx.r5.s64 = ctx.r10.s64 + -21496;
	// bl 0x82d336b8
	ctx.lr = 0x8316EDFC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-21048
	ctx.r3.s64 = ctx.r7.s64 + -21048;
	// bl 0x82ae4088
	ctx.lr = 0x8316EE08;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316EE18"))) PPC_WEAK_FUNC(sub_8316EE18);
PPC_FUNC_IMPL(__imp__sub_8316EE18) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316ee4c
	if (ctx.cr6.eq) goto loc_8316EE4C;
loc_8316EE2C:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316ee4c
	if (!ctx.cr6.lt) goto loc_8316EE4C;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316ee2c
	if (!ctx.cr6.eq) goto loc_8316EE2C;
loc_8316EE4C:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,20448
	ctx.r7.s64 = ctx.r8.s64 + 20448;
	// addi r9,r9,8596
	ctx.r9.s64 = ctx.r9.s64 + 8596;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-21032
	ctx.r3.s64 = ctx.r6.s64 + -21032;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,20448(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20448, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316EE78"))) PPC_WEAK_FUNC(sub_8316EE78);
PPC_FUNC_IMPL(__imp__sub_8316EE78) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// addi r4,r9,17208
	ctx.r4.s64 = ctx.r9.s64 + 17208;
	// addi r3,r8,15296
	ctx.r3.s64 = ctx.r8.s64 + 15296;
	// addi r6,r11,12000
	ctx.r6.s64 = ctx.r11.s64 + 12000;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,14800
	ctx.r5.s64 = ctx.r10.s64 + 14800;
	// bl 0x82d336b8
	ctx.lr = 0x8316EEB4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-21008
	ctx.r3.s64 = ctx.r7.s64 + -21008;
	// bl 0x82ae4088
	ctx.lr = 0x8316EEC0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316EED0"))) PPC_WEAK_FUNC(sub_8316EED0);
PPC_FUNC_IMPL(__imp__sub_8316EED0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r9,14720
	ctx.r3.s64 = ctx.r9.s64 + 14720;
	// addi r7,r11,18328
	ctx.r7.s64 = ctx.r11.s64 + 18328;
	// addi r4,r10,17216
	ctx.r4.s64 = ctx.r10.s64 + 17216;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x8316EF08;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-20992
	ctx.r3.s64 = ctx.r8.s64 + -20992;
	// bl 0x82ae4088
	ctx.lr = 0x8316EF14;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316EF24"))) PPC_WEAK_FUNC(sub_8316EF24);
PPC_FUNC_IMPL(__imp__sub_8316EF24) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316EF28"))) PPC_WEAK_FUNC(sub_8316EF28);
PPC_FUNC_IMPL(__imp__sub_8316EF28) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r9,13960
	ctx.r3.s64 = ctx.r9.s64 + 13960;
	// addi r7,r11,18340
	ctx.r7.s64 = ctx.r11.s64 + 18340;
	// addi r4,r10,17236
	ctx.r4.s64 = ctx.r10.s64 + 17236;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x8316EF60;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-20976
	ctx.r3.s64 = ctx.r8.s64 + -20976;
	// bl 0x82ae4088
	ctx.lr = 0x8316EF6C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316EF7C"))) PPC_WEAK_FUNC(sub_8316EF7C);
PPC_FUNC_IMPL(__imp__sub_8316EF7C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316EF80"))) PPC_WEAK_FUNC(sub_8316EF80);
PPC_FUNC_IMPL(__imp__sub_8316EF80) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// addi r4,r9,17260
	ctx.r4.s64 = ctx.r9.s64 + 17260;
	// addi r3,r8,16176
	ctx.r3.s64 = ctx.r8.s64 + 16176;
	// addi r6,r11,13776
	ctx.r6.s64 = ctx.r11.s64 + 13776;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,15016
	ctx.r5.s64 = ctx.r10.s64 + 15016;
	// bl 0x82d336b8
	ctx.lr = 0x8316EFBC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20960
	ctx.r3.s64 = ctx.r7.s64 + -20960;
	// bl 0x82ae4088
	ctx.lr = 0x8316EFC8;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316EFD8"))) PPC_WEAK_FUNC(sub_8316EFD8);
PPC_FUNC_IMPL(__imp__sub_8316EFD8) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// addi r4,r9,17284
	ctx.r4.s64 = ctx.r9.s64 + 17284;
	// addi r3,r8,16448
	ctx.r3.s64 = ctx.r8.s64 + 16448;
	// addi r6,r11,13856
	ctx.r6.s64 = ctx.r11.s64 + 13856;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,15280
	ctx.r5.s64 = ctx.r10.s64 + 15280;
	// bl 0x82d336b8
	ctx.lr = 0x8316F014;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20944
	ctx.r3.s64 = ctx.r7.s64 + -20944;
	// bl 0x82ae4088
	ctx.lr = 0x8316F020;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F030"))) PPC_WEAK_FUNC(sub_8316F030);
PPC_FUNC_IMPL(__imp__sub_8316F030) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// addi r4,r9,17300
	ctx.r4.s64 = ctx.r9.s64 + 17300;
	// addi r3,r8,16528
	ctx.r3.s64 = ctx.r8.s64 + 16528;
	// addi r6,r11,15008
	ctx.r6.s64 = ctx.r11.s64 + 15008;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,15424
	ctx.r5.s64 = ctx.r10.s64 + 15424;
	// bl 0x82d336b8
	ctx.lr = 0x8316F06C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20928
	ctx.r3.s64 = ctx.r7.s64 + -20928;
	// bl 0x82ae4088
	ctx.lr = 0x8316F078;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F088"))) PPC_WEAK_FUNC(sub_8316F088);
PPC_FUNC_IMPL(__imp__sub_8316F088) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316f0bc
	if (ctx.cr6.eq) goto loc_8316F0BC;
loc_8316F09C:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316f0bc
	if (!ctx.cr6.lt) goto loc_8316F0BC;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316f09c
	if (!ctx.cr6.eq) goto loc_8316F09C;
loc_8316F0BC:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,20464
	ctx.r7.s64 = ctx.r8.s64 + 20464;
	// addi r9,r9,9144
	ctx.r9.s64 = ctx.r9.s64 + 9144;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20912
	ctx.r3.s64 = ctx.r6.s64 + -20912;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,20464(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20464, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316F0E8"))) PPC_WEAK_FUNC(sub_8316F0E8);
PPC_FUNC_IMPL(__imp__sub_8316F0E8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20888
	ctx.r3.s64 = ctx.r11.s64 + -20888;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316F0F4"))) PPC_WEAK_FUNC(sub_8316F0F4);
PPC_FUNC_IMPL(__imp__sub_8316F0F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F0F8"))) PPC_WEAK_FUNC(sub_8316F0F8);
PPC_FUNC_IMPL(__imp__sub_8316F0F8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20864
	ctx.r3.s64 = ctx.r11.s64 + -20864;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316F104"))) PPC_WEAK_FUNC(sub_8316F104);
PPC_FUNC_IMPL(__imp__sub_8316F104) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F108"))) PPC_WEAK_FUNC(sub_8316F108);
PPC_FUNC_IMPL(__imp__sub_8316F108) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20856
	ctx.r3.s64 = ctx.r11.s64 + -20856;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316F114"))) PPC_WEAK_FUNC(sub_8316F114);
PPC_FUNC_IMPL(__imp__sub_8316F114) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F118"))) PPC_WEAK_FUNC(sub_8316F118);
PPC_FUNC_IMPL(__imp__sub_8316F118) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20832
	ctx.r3.s64 = ctx.r11.s64 + -20832;
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316F124"))) PPC_WEAK_FUNC(sub_8316F124);
PPC_FUNC_IMPL(__imp__sub_8316F124) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F128"))) PPC_WEAK_FUNC(sub_8316F128);
PPC_FUNC_IMPL(__imp__sub_8316F128) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// addi r4,r9,17312
	ctx.r4.s64 = ctx.r9.s64 + 17312;
	// addi r3,r8,16368
	ctx.r3.s64 = ctx.r8.s64 + 16368;
	// addi r6,r11,13776
	ctx.r6.s64 = ctx.r11.s64 + 13776;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,17256
	ctx.r5.s64 = ctx.r10.s64 + 17256;
	// bl 0x82d336b8
	ctx.lr = 0x8316F164;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20824
	ctx.r3.s64 = ctx.r7.s64 + -20824;
	// bl 0x82ae4088
	ctx.lr = 0x8316F170;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F180"))) PPC_WEAK_FUNC(sub_8316F180);
PPC_FUNC_IMPL(__imp__sub_8316F180) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// addi r4,r9,17332
	ctx.r4.s64 = ctx.r9.s64 + 17332;
	// addi r3,r8,14336
	ctx.r3.s64 = ctx.r8.s64 + 14336;
	// addi r6,r11,12000
	ctx.r6.s64 = ctx.r11.s64 + 12000;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,18456
	ctx.r5.s64 = ctx.r10.s64 + 18456;
	// bl 0x82d336b8
	ctx.lr = 0x8316F1BC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20808
	ctx.r3.s64 = ctx.r7.s64 + -20808;
	// bl 0x82ae4088
	ctx.lr = 0x8316F1C8;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F1D8"))) PPC_WEAK_FUNC(sub_8316F1D8);
PPC_FUNC_IMPL(__imp__sub_8316F1D8) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,18360
	ctx.r7.s64 = ctx.r11.s64 + 18360;
	// addi r6,r10,4800
	ctx.r6.s64 = ctx.r10.s64 + 4800;
	// addi r4,r4,17356
	ctx.r4.s64 = ctx.r4.s64 + 17356;
	// addi r3,r3,15216
	ctx.r3.s64 = ctx.r3.s64 + 15216;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,18200
	ctx.r5.s64 = ctx.r5.s64 + 18200;
	// bl 0x82d336b8
	ctx.lr = 0x8316F218;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20792
	ctx.r3.s64 = ctx.r11.s64 + -20792;
	// bl 0x82ae4088
	ctx.lr = 0x8316F224;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F234"))) PPC_WEAK_FUNC(sub_8316F234);
PPC_FUNC_IMPL(__imp__sub_8316F234) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F238"))) PPC_WEAK_FUNC(sub_8316F238);
PPC_FUNC_IMPL(__imp__sub_8316F238) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,18372
	ctx.r7.s64 = ctx.r11.s64 + 18372;
	// addi r6,r10,13136
	ctx.r6.s64 = ctx.r10.s64 + 13136;
	// addi r4,r4,17380
	ctx.r4.s64 = ctx.r4.s64 + 17380;
	// addi r3,r3,15536
	ctx.r3.s64 = ctx.r3.s64 + 15536;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,5
	ctx.r8.s64 = 5;
	// addi r5,r5,17928
	ctx.r5.s64 = ctx.r5.s64 + 17928;
	// bl 0x82d336b8
	ctx.lr = 0x8316F278;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20776
	ctx.r3.s64 = ctx.r11.s64 + -20776;
	// bl 0x82ae4088
	ctx.lr = 0x8316F284;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F294"))) PPC_WEAK_FUNC(sub_8316F294);
PPC_FUNC_IMPL(__imp__sub_8316F294) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F298"))) PPC_WEAK_FUNC(sub_8316F298);
PPC_FUNC_IMPL(__imp__sub_8316F298) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,18432
	ctx.r7.s64 = ctx.r11.s64 + 18432;
	// addi r6,r10,13136
	ctx.r6.s64 = ctx.r10.s64 + 13136;
	// addi r4,r4,17416
	ctx.r4.s64 = ctx.r4.s64 + 17416;
	// addi r3,r3,14416
	ctx.r3.s64 = ctx.r3.s64 + 14416;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,17496
	ctx.r5.s64 = ctx.r5.s64 + 17496;
	// bl 0x82d336b8
	ctx.lr = 0x8316F2D8;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20760
	ctx.r3.s64 = ctx.r11.s64 + -20760;
	// bl 0x82ae4088
	ctx.lr = 0x8316F2E4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F2F4"))) PPC_WEAK_FUNC(sub_8316F2F4);
PPC_FUNC_IMPL(__imp__sub_8316F2F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F2F8"))) PPC_WEAK_FUNC(sub_8316F2F8);
PPC_FUNC_IMPL(__imp__sub_8316F2F8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r9,15776
	ctx.r3.s64 = ctx.r9.s64 + 15776;
	// addi r7,r11,18444
	ctx.r7.s64 = ctx.r11.s64 + 18444;
	// addi r4,r10,17444
	ctx.r4.s64 = ctx.r10.s64 + 17444;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x8316F330;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-20744
	ctx.r3.s64 = ctx.r8.s64 + -20744;
	// bl 0x82ae4088
	ctx.lr = 0x8316F33C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F34C"))) PPC_WEAK_FUNC(sub_8316F34C);
PPC_FUNC_IMPL(__imp__sub_8316F34C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F350"))) PPC_WEAK_FUNC(sub_8316F350);
PPC_FUNC_IMPL(__imp__sub_8316F350) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316f384
	if (ctx.cr6.eq) goto loc_8316F384;
loc_8316F364:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316f384
	if (!ctx.cr6.lt) goto loc_8316F384;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316f364
	if (!ctx.cr6.eq) goto loc_8316F364;
loc_8316F384:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,20520
	ctx.r7.s64 = ctx.r8.s64 + 20520;
	// addi r9,r9,8524
	ctx.r9.s64 = ctx.r9.s64 + 8524;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20728
	ctx.r3.s64 = ctx.r6.s64 + -20728;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,20520(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20520, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316F3B0"))) PPC_WEAK_FUNC(sub_8316F3B0);
PPC_FUNC_IMPL(__imp__sub_8316F3B0) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// addi r4,r9,17468
	ctx.r4.s64 = ctx.r9.s64 + 17468;
	// addi r3,r8,15376
	ctx.r3.s64 = ctx.r8.s64 + 15376;
	// addi r6,r11,12400
	ctx.r6.s64 = ctx.r11.s64 + 12400;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,13896
	ctx.r5.s64 = ctx.r10.s64 + 13896;
	// bl 0x82d336b8
	ctx.lr = 0x8316F3EC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20704
	ctx.r3.s64 = ctx.r7.s64 + -20704;
	// bl 0x82ae4088
	ctx.lr = 0x8316F3F8;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F408"))) PPC_WEAK_FUNC(sub_8316F408);
PPC_FUNC_IMPL(__imp__sub_8316F408) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,18460
	ctx.r7.s64 = ctx.r11.s64 + 18460;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,17480
	ctx.r4.s64 = ctx.r4.s64 + 17480;
	// addi r3,r3,16608
	ctx.r3.s64 = ctx.r3.s64 + 16608;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,23280
	ctx.r5.s64 = ctx.r5.s64 + 23280;
	// bl 0x82d336b8
	ctx.lr = 0x8316F448;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20688
	ctx.r3.s64 = ctx.r11.s64 + -20688;
	// bl 0x82ae4088
	ctx.lr = 0x8316F454;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F464"))) PPC_WEAK_FUNC(sub_8316F464);
PPC_FUNC_IMPL(__imp__sub_8316F464) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F468"))) PPC_WEAK_FUNC(sub_8316F468);
PPC_FUNC_IMPL(__imp__sub_8316F468) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,18472
	ctx.r7.s64 = ctx.r11.s64 + 18472;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,17492
	ctx.r4.s64 = ctx.r4.s64 + 17492;
	// addi r3,r3,16016
	ctx.r3.s64 = ctx.r3.s64 + 16016;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,23448
	ctx.r5.s64 = ctx.r5.s64 + 23448;
	// bl 0x82d336b8
	ctx.lr = 0x8316F4A8;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20672
	ctx.r3.s64 = ctx.r11.s64 + -20672;
	// bl 0x82ae4088
	ctx.lr = 0x8316F4B4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F4C4"))) PPC_WEAK_FUNC(sub_8316F4C4);
PPC_FUNC_IMPL(__imp__sub_8316F4C4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F4C8"))) PPC_WEAK_FUNC(sub_8316F4C8);
PPC_FUNC_IMPL(__imp__sub_8316F4C8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r11,17504
	ctx.r4.s64 = ctx.r11.s64 + 17504;
	// addi r3,r10,17200
	ctx.r3.s64 = ctx.r10.s64 + 17200;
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
	ctx.lr = 0x8316F4FC;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-20656
	ctx.r3.s64 = ctx.r9.s64 + -20656;
	// bl 0x82ae4088
	ctx.lr = 0x8316F508;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F518"))) PPC_WEAK_FUNC(sub_8316F518);
PPC_FUNC_IMPL(__imp__sub_8316F518) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,18496
	ctx.r7.s64 = ctx.r11.s64 + 18496;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,17512
	ctx.r4.s64 = ctx.r4.s64 + 17512;
	// addi r3,r3,16688
	ctx.r3.s64 = ctx.r3.s64 + 16688;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,24232
	ctx.r5.s64 = ctx.r5.s64 + 24232;
	// bl 0x82d336b8
	ctx.lr = 0x8316F558;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20640
	ctx.r3.s64 = ctx.r11.s64 + -20640;
	// bl 0x82ae4088
	ctx.lr = 0x8316F564;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F574"))) PPC_WEAK_FUNC(sub_8316F574);
PPC_FUNC_IMPL(__imp__sub_8316F574) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F578"))) PPC_WEAK_FUNC(sub_8316F578);
PPC_FUNC_IMPL(__imp__sub_8316F578) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,18520
	ctx.r7.s64 = ctx.r11.s64 + 18520;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,17532
	ctx.r4.s64 = ctx.r4.s64 + 17532;
	// addi r3,r3,14816
	ctx.r3.s64 = ctx.r3.s64 + 14816;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,24568
	ctx.r5.s64 = ctx.r5.s64 + 24568;
	// bl 0x82d336b8
	ctx.lr = 0x8316F5B8;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20624
	ctx.r3.s64 = ctx.r11.s64 + -20624;
	// bl 0x82ae4088
	ctx.lr = 0x8316F5C4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F5D4"))) PPC_WEAK_FUNC(sub_8316F5D4);
PPC_FUNC_IMPL(__imp__sub_8316F5D4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F5D8"))) PPC_WEAK_FUNC(sub_8316F5D8);
PPC_FUNC_IMPL(__imp__sub_8316F5D8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r9,17120
	ctx.r3.s64 = ctx.r9.s64 + 17120;
	// addi r7,r11,18544
	ctx.r7.s64 = ctx.r11.s64 + 18544;
	// addi r4,r10,17552
	ctx.r4.s64 = ctx.r10.s64 + 17552;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,3
	ctx.r8.s64 = 3;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x8316F610;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-20608
	ctx.r3.s64 = ctx.r8.s64 + -20608;
	// bl 0x82ae4088
	ctx.lr = 0x8316F61C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F62C"))) PPC_WEAK_FUNC(sub_8316F62C);
PPC_FUNC_IMPL(__imp__sub_8316F62C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F630"))) PPC_WEAK_FUNC(sub_8316F630);
PPC_FUNC_IMPL(__imp__sub_8316F630) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r9,17040
	ctx.r3.s64 = ctx.r9.s64 + 17040;
	// addi r7,r11,18580
	ctx.r7.s64 = ctx.r11.s64 + 18580;
	// addi r4,r10,17560
	ctx.r4.s64 = ctx.r10.s64 + 17560;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,4
	ctx.r8.s64 = 4;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x8316F668;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-20592
	ctx.r3.s64 = ctx.r8.s64 + -20592;
	// bl 0x82ae4088
	ctx.lr = 0x8316F674;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F684"))) PPC_WEAK_FUNC(sub_8316F684);
PPC_FUNC_IMPL(__imp__sub_8316F684) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F688"))) PPC_WEAK_FUNC(sub_8316F688);
PPC_FUNC_IMPL(__imp__sub_8316F688) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,18628
	ctx.r7.s64 = ctx.r11.s64 + 18628;
	// addi r6,r10,12400
	ctx.r6.s64 = ctx.r10.s64 + 12400;
	// addi r4,r4,17572
	ctx.r4.s64 = ctx.r4.s64 + 17572;
	// addi r3,r3,15136
	ctx.r3.s64 = ctx.r3.s64 + 15136;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,24840
	ctx.r5.s64 = ctx.r5.s64 + 24840;
	// bl 0x82d336b8
	ctx.lr = 0x8316F6C8;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20576
	ctx.r3.s64 = ctx.r11.s64 + -20576;
	// bl 0x82ae4088
	ctx.lr = 0x8316F6D4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F6E4"))) PPC_WEAK_FUNC(sub_8316F6E4);
PPC_FUNC_IMPL(__imp__sub_8316F6E4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F6E8"))) PPC_WEAK_FUNC(sub_8316F6E8);
PPC_FUNC_IMPL(__imp__sub_8316F6E8) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32240
	ctx.r4.s64 = -2112880640;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,18640
	ctx.r7.s64 = ctx.r11.s64 + 18640;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,17588
	ctx.r4.s64 = ctx.r4.s64 + 17588;
	// addi r3,r3,14136
	ctx.r3.s64 = ctx.r3.s64 + 14136;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,26544
	ctx.r5.s64 = ctx.r5.s64 + 26544;
	// bl 0x82d336b8
	ctx.lr = 0x8316F728;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20560
	ctx.r3.s64 = ctx.r11.s64 + -20560;
	// bl 0x82ae4088
	ctx.lr = 0x8316F734;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F744"))) PPC_WEAK_FUNC(sub_8316F744);
PPC_FUNC_IMPL(__imp__sub_8316F744) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F748"))) PPC_WEAK_FUNC(sub_8316F748);
PPC_FUNC_IMPL(__imp__sub_8316F748) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32042
	ctx.r10.s64 = -2099904512;
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// addi r5,r11,17600
	ctx.r5.s64 = ctx.r11.s64 + 17600;
	// addi r3,r9,14320
	ctx.r3.s64 = ctx.r9.s64 + 14320;
	// li r6,128
	ctx.r6.s64 = 128;
	// addi r4,r10,-14816
	ctx.r4.s64 = ctx.r10.s64 + -14816;
	// bl 0x82d0f0b8
	ctx.lr = 0x8316F774;
	sub_82D0F0B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-20544
	ctx.r3.s64 = ctx.r8.s64 + -20544;
	// bl 0x82ae4088
	ctx.lr = 0x8316F780;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F790"))) PPC_WEAK_FUNC(sub_8316F790);
PPC_FUNC_IMPL(__imp__sub_8316F790) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316f7c4
	if (ctx.cr6.eq) goto loc_8316F7C4;
loc_8316F7A4:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316f7c4
	if (!ctx.cr6.lt) goto loc_8316F7C4;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316f7a4
	if (!ctx.cr6.eq) goto loc_8316F7A4;
loc_8316F7C4:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,20536
	ctx.r7.s64 = ctx.r8.s64 + 20536;
	// addi r9,r9,7416
	ctx.r9.s64 = ctx.r9.s64 + 7416;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20536
	ctx.r3.s64 = ctx.r6.s64 + -20536;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,20536(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20536, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316F7F0"))) PPC_WEAK_FUNC(sub_8316F7F0);
PPC_FUNC_IMPL(__imp__sub_8316F7F0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,18664
	ctx.r7.s64 = ctx.r11.s64 + 18664;
	// addi r6,r10,13776
	ctx.r6.s64 = ctx.r10.s64 + 13776;
	// addi r4,r4,17604
	ctx.r4.s64 = ctx.r4.s64 + 17604;
	// addi r3,r3,14216
	ctx.r3.s64 = ctx.r3.s64 + 14216;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,8
	ctx.r8.s64 = 8;
	// addi r5,r5,-18368
	ctx.r5.s64 = ctx.r5.s64 + -18368;
	// bl 0x82d336b8
	ctx.lr = 0x8316F830;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20512
	ctx.r3.s64 = ctx.r11.s64 + -20512;
	// bl 0x82ae4088
	ctx.lr = 0x8316F83C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F84C"))) PPC_WEAK_FUNC(sub_8316F84C);
PPC_FUNC_IMPL(__imp__sub_8316F84C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_8316F850"))) PPC_WEAK_FUNC(sub_8316F850);
PPC_FUNC_IMPL(__imp__sub_8316F850) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32042
	ctx.r10.s64 = -2099904512;
	// addi r4,r9,17628
	ctx.r4.s64 = ctx.r9.s64 + 17628;
	// addi r3,r8,14976
	ctx.r3.s64 = ctx.r8.s64 + 14976;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-4000
	ctx.r5.s64 = ctx.r10.s64 + -4000;
	// bl 0x82d336b8
	ctx.lr = 0x8316F88C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20496
	ctx.r3.s64 = ctx.r7.s64 + -20496;
	// bl 0x82ae4088
	ctx.lr = 0x8316F898;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F8A8"))) PPC_WEAK_FUNC(sub_8316F8A8);
PPC_FUNC_IMPL(__imp__sub_8316F8A8) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32042
	ctx.r10.s64 = -2099904512;
	// addi r4,r9,17656
	ctx.r4.s64 = ctx.r9.s64 + 17656;
	// addi r3,r8,14640
	ctx.r3.s64 = ctx.r8.s64 + 14640;
	// addi r6,r11,13056
	ctx.r6.s64 = ctx.r11.s64 + 13056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-3808
	ctx.r5.s64 = ctx.r10.s64 + -3808;
	// bl 0x82d336b8
	ctx.lr = 0x8316F8E4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20480
	ctx.r3.s64 = ctx.r7.s64 + -20480;
	// bl 0x82ae4088
	ctx.lr = 0x8316F8F0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F900"))) PPC_WEAK_FUNC(sub_8316F900);
PPC_FUNC_IMPL(__imp__sub_8316F900) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316f934
	if (ctx.cr6.eq) goto loc_8316F934;
loc_8316F914:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316f934
	if (!ctx.cr6.lt) goto loc_8316F934;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316f914
	if (!ctx.cr6.eq) goto loc_8316F914;
loc_8316F934:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,20552
	ctx.r7.s64 = ctx.r8.s64 + 20552;
	// addi r9,r9,7416
	ctx.r9.s64 = ctx.r9.s64 + 7416;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20464
	ctx.r3.s64 = ctx.r6.s64 + -20464;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,20552(r8)
	PPC_STORE_U32(ctx.r8.u32 + 20552, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316F960"))) PPC_WEAK_FUNC(sub_8316F960);
PPC_FUNC_IMPL(__imp__sub_8316F960) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,20768
	ctx.r7.s64 = ctx.r8.s64 + 20768;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F980"))) PPC_WEAK_FUNC(sub_8316F980);
PPC_FUNC_IMPL(__imp__sub_8316F980) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,21348
	ctx.r7.s64 = ctx.r8.s64 + 21348;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F9A0"))) PPC_WEAK_FUNC(sub_8316F9A0);
PPC_FUNC_IMPL(__imp__sub_8316F9A0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,21408
	ctx.r7.s64 = ctx.r8.s64 + 21408;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F9C0"))) PPC_WEAK_FUNC(sub_8316F9C0);
PPC_FUNC_IMPL(__imp__sub_8316F9C0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,21708
	ctx.r7.s64 = ctx.r8.s64 + 21708;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316F9E0"))) PPC_WEAK_FUNC(sub_8316F9E0);
PPC_FUNC_IMPL(__imp__sub_8316F9E0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,21848
	ctx.r7.s64 = ctx.r8.s64 + 21848;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FA00"))) PPC_WEAK_FUNC(sub_8316FA00);
PPC_FUNC_IMPL(__imp__sub_8316FA00) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,21908
	ctx.r7.s64 = ctx.r8.s64 + 21908;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FA20"))) PPC_WEAK_FUNC(sub_8316FA20);
PPC_FUNC_IMPL(__imp__sub_8316FA20) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,22208
	ctx.r7.s64 = ctx.r8.s64 + 22208;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FA40"))) PPC_WEAK_FUNC(sub_8316FA40);
PPC_FUNC_IMPL(__imp__sub_8316FA40) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,22388
	ctx.r7.s64 = ctx.r8.s64 + 22388;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FA60"))) PPC_WEAK_FUNC(sub_8316FA60);
PPC_FUNC_IMPL(__imp__sub_8316FA60) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,22648
	ctx.r7.s64 = ctx.r8.s64 + 22648;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FA80"))) PPC_WEAK_FUNC(sub_8316FA80);
PPC_FUNC_IMPL(__imp__sub_8316FA80) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,22948
	ctx.r7.s64 = ctx.r8.s64 + 22948;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FAA0"))) PPC_WEAK_FUNC(sub_8316FAA0);
PPC_FUNC_IMPL(__imp__sub_8316FAA0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,23168
	ctx.r7.s64 = ctx.r8.s64 + 23168;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FAC0"))) PPC_WEAK_FUNC(sub_8316FAC0);
PPC_FUNC_IMPL(__imp__sub_8316FAC0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,23908
	ctx.r7.s64 = ctx.r8.s64 + 23908;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FAE0"))) PPC_WEAK_FUNC(sub_8316FAE0);
PPC_FUNC_IMPL(__imp__sub_8316FAE0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,24008
	ctx.r7.s64 = ctx.r8.s64 + 24008;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FB00"))) PPC_WEAK_FUNC(sub_8316FB00);
PPC_FUNC_IMPL(__imp__sub_8316FB00) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,24188
	ctx.r7.s64 = ctx.r8.s64 + 24188;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FB20"))) PPC_WEAK_FUNC(sub_8316FB20);
PPC_FUNC_IMPL(__imp__sub_8316FB20) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,24368
	ctx.r7.s64 = ctx.r8.s64 + 24368;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FB40"))) PPC_WEAK_FUNC(sub_8316FB40);
PPC_FUNC_IMPL(__imp__sub_8316FB40) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,24468
	ctx.r7.s64 = ctx.r8.s64 + 24468;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FB60"))) PPC_WEAK_FUNC(sub_8316FB60);
PPC_FUNC_IMPL(__imp__sub_8316FB60) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,24568
	ctx.r7.s64 = ctx.r8.s64 + 24568;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FB80"))) PPC_WEAK_FUNC(sub_8316FB80);
PPC_FUNC_IMPL(__imp__sub_8316FB80) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,24708
	ctx.r7.s64 = ctx.r8.s64 + 24708;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FBA0"))) PPC_WEAK_FUNC(sub_8316FBA0);
PPC_FUNC_IMPL(__imp__sub_8316FBA0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,24848
	ctx.r7.s64 = ctx.r8.s64 + 24848;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FBC0"))) PPC_WEAK_FUNC(sub_8316FBC0);
PPC_FUNC_IMPL(__imp__sub_8316FBC0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,24948
	ctx.r7.s64 = ctx.r8.s64 + 24948;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FBE0"))) PPC_WEAK_FUNC(sub_8316FBE0);
PPC_FUNC_IMPL(__imp__sub_8316FBE0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,25168
	ctx.r7.s64 = ctx.r8.s64 + 25168;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FC00"))) PPC_WEAK_FUNC(sub_8316FC00);
PPC_FUNC_IMPL(__imp__sub_8316FC00) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,25308
	ctx.r7.s64 = ctx.r8.s64 + 25308;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FC20"))) PPC_WEAK_FUNC(sub_8316FC20);
PPC_FUNC_IMPL(__imp__sub_8316FC20) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,25528
	ctx.r7.s64 = ctx.r8.s64 + 25528;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FC40"))) PPC_WEAK_FUNC(sub_8316FC40);
PPC_FUNC_IMPL(__imp__sub_8316FC40) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,25588
	ctx.r7.s64 = ctx.r8.s64 + 25588;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FC60"))) PPC_WEAK_FUNC(sub_8316FC60);
PPC_FUNC_IMPL(__imp__sub_8316FC60) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,25888
	ctx.r7.s64 = ctx.r8.s64 + 25888;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FC80"))) PPC_WEAK_FUNC(sub_8316FC80);
PPC_FUNC_IMPL(__imp__sub_8316FC80) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,25948
	ctx.r7.s64 = ctx.r8.s64 + 25948;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FCA0"))) PPC_WEAK_FUNC(sub_8316FCA0);
PPC_FUNC_IMPL(__imp__sub_8316FCA0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,26128
	ctx.r7.s64 = ctx.r8.s64 + 26128;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FCC0"))) PPC_WEAK_FUNC(sub_8316FCC0);
PPC_FUNC_IMPL(__imp__sub_8316FCC0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,26228
	ctx.r7.s64 = ctx.r8.s64 + 26228;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FCE0"))) PPC_WEAK_FUNC(sub_8316FCE0);
PPC_FUNC_IMPL(__imp__sub_8316FCE0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,26368
	ctx.r7.s64 = ctx.r8.s64 + 26368;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FD00"))) PPC_WEAK_FUNC(sub_8316FD00);
PPC_FUNC_IMPL(__imp__sub_8316FD00) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,26708
	ctx.r7.s64 = ctx.r8.s64 + 26708;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FD20"))) PPC_WEAK_FUNC(sub_8316FD20);
PPC_FUNC_IMPL(__imp__sub_8316FD20) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,26808
	ctx.r7.s64 = ctx.r8.s64 + 26808;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FD40"))) PPC_WEAK_FUNC(sub_8316FD40);
PPC_FUNC_IMPL(__imp__sub_8316FD40) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,27068
	ctx.r7.s64 = ctx.r8.s64 + 27068;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FD60"))) PPC_WEAK_FUNC(sub_8316FD60);
PPC_FUNC_IMPL(__imp__sub_8316FD60) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,27208
	ctx.r7.s64 = ctx.r8.s64 + 27208;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FD80"))) PPC_WEAK_FUNC(sub_8316FD80);
PPC_FUNC_IMPL(__imp__sub_8316FD80) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,27308
	ctx.r7.s64 = ctx.r8.s64 + 27308;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FDA0"))) PPC_WEAK_FUNC(sub_8316FDA0);
PPC_FUNC_IMPL(__imp__sub_8316FDA0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,27448
	ctx.r7.s64 = ctx.r8.s64 + 27448;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FDC0"))) PPC_WEAK_FUNC(sub_8316FDC0);
PPC_FUNC_IMPL(__imp__sub_8316FDC0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,27508
	ctx.r7.s64 = ctx.r8.s64 + 27508;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FDE0"))) PPC_WEAK_FUNC(sub_8316FDE0);
PPC_FUNC_IMPL(__imp__sub_8316FDE0) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,27568
	ctx.r7.s64 = ctx.r8.s64 + 27568;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FE00"))) PPC_WEAK_FUNC(sub_8316FE00);
PPC_FUNC_IMPL(__imp__sub_8316FE00) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// addi r4,r9,19324
	ctx.r4.s64 = ctx.r9.s64 + 19324;
	// addi r3,r8,15616
	ctx.r3.s64 = ctx.r8.s64 + 15616;
	// addi r6,r11,3896
	ctx.r6.s64 = ctx.r11.s64 + 3896;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,32520
	ctx.r5.s64 = ctx.r10.s64 + 32520;
	// bl 0x82d336b8
	ctx.lr = 0x8316FE3C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20440
	ctx.r3.s64 = ctx.r7.s64 + -20440;
	// bl 0x82ae4088
	ctx.lr = 0x8316FE48;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FE58"))) PPC_WEAK_FUNC(sub_8316FE58);
PPC_FUNC_IMPL(__imp__sub_8316FE58) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316fe8c
	if (ctx.cr6.eq) goto loc_8316FE8C;
loc_8316FE6C:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316fe8c
	if (!ctx.cr6.lt) goto loc_8316FE8C;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316fe6c
	if (!ctx.cr6.eq) goto loc_8316FE6C;
loc_8316FE8C:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,27588
	ctx.r7.s64 = ctx.r8.s64 + 27588;
	// addi r9,r9,13764
	ctx.r9.s64 = ctx.r9.s64 + 13764;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20424
	ctx.r3.s64 = ctx.r6.s64 + -20424;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,27588(r8)
	PPC_STORE_U32(ctx.r8.u32 + 27588, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316FEB8"))) PPC_WEAK_FUNC(sub_8316FEB8);
PPC_FUNC_IMPL(__imp__sub_8316FEB8) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32043
	ctx.r10.s64 = -2099970048;
	// addi r4,r9,19344
	ctx.r4.s64 = ctx.r9.s64 + 19344;
	// addi r3,r8,16960
	ctx.r3.s64 = ctx.r8.s64 + 16960;
	// addi r6,r11,3896
	ctx.r6.s64 = ctx.r11.s64 + 3896;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,32248
	ctx.r5.s64 = ctx.r10.s64 + 32248;
	// bl 0x82d336b8
	ctx.lr = 0x8316FEF4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20400
	ctx.r3.s64 = ctx.r7.s64 + -20400;
	// bl 0x82ae4088
	ctx.lr = 0x8316FF00;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8316FF10"))) PPC_WEAK_FUNC(sub_8316FF10);
PPC_FUNC_IMPL(__imp__sub_8316FF10) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316ff44
	if (ctx.cr6.eq) goto loc_8316FF44;
loc_8316FF24:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316ff44
	if (!ctx.cr6.lt) goto loc_8316FF44;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316ff24
	if (!ctx.cr6.eq) goto loc_8316FF24;
loc_8316FF44:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,27604
	ctx.r7.s64 = ctx.r8.s64 + 27604;
	// addi r9,r9,7416
	ctx.r9.s64 = ctx.r9.s64 + 7416;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20384
	ctx.r3.s64 = ctx.r6.s64 + -20384;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,27604(r8)
	PPC_STORE_U32(ctx.r8.u32 + 27604, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316FF70"))) PPC_WEAK_FUNC(sub_8316FF70);
PPC_FUNC_IMPL(__imp__sub_8316FF70) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8316ffa4
	if (ctx.cr6.eq) goto loc_8316FFA4;
loc_8316FF84:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8316ffa4
	if (!ctx.cr6.lt) goto loc_8316FFA4;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8316ff84
	if (!ctx.cr6.eq) goto loc_8316FF84;
loc_8316FFA4:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,27620
	ctx.r7.s64 = ctx.r8.s64 + 27620;
	// addi r9,r9,10276
	ctx.r9.s64 = ctx.r9.s64 + 10276;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20360
	ctx.r3.s64 = ctx.r6.s64 + -20360;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,27620(r8)
	PPC_STORE_U32(ctx.r8.u32 + 27620, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_8316FFD0"))) PPC_WEAK_FUNC(sub_8316FFD0);
PPC_FUNC_IMPL(__imp__sub_8316FFD0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,20136
	ctx.r7.s64 = ctx.r11.s64 + 20136;
	// addi r6,r10,13056
	ctx.r6.s64 = ctx.r10.s64 + 13056;
	// addi r4,r4,19368
	ctx.r4.s64 = ctx.r4.s64 + 19368;
	// addi r3,r3,16096
	ctx.r3.s64 = ctx.r3.s64 + 16096;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,15
	ctx.r8.s64 = 15;
	// addi r5,r5,-4192
	ctx.r5.s64 = ctx.r5.s64 + -4192;
	// bl 0x82d336b8
	ctx.lr = 0x83170010;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20336
	ctx.r3.s64 = ctx.r11.s64 + -20336;
	// bl 0x82ae4088
	ctx.lr = 0x8317001C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317002C"))) PPC_WEAK_FUNC(sub_8317002C);
PPC_FUNC_IMPL(__imp__sub_8317002C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170030"))) PPC_WEAK_FUNC(sub_83170030);
PPC_FUNC_IMPL(__imp__sub_83170030) {
	PPC_FUNC_PROLOGUE();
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
	// lis r5,-32043
	ctx.r5.s64 = -2099970048;
	// lis r4,-32249
	ctx.r4.s64 = -2113470464;
	// lis r3,-31940
	ctx.r3.s64 = -2093219840;
	// addi r7,r11,20316
	ctx.r7.s64 = ctx.r11.s64 + 20316;
	// addi r6,r10,12400
	ctx.r6.s64 = ctx.r10.s64 + 12400;
	// addi r4,r4,-26960
	ctx.r4.s64 = ctx.r4.s64 + -26960;
	// addi r3,r3,15056
	ctx.r3.s64 = ctx.r3.s64 + 15056;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,26800
	ctx.r5.s64 = ctx.r5.s64 + 26800;
	// bl 0x82d336b8
	ctx.lr = 0x83170070;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20320
	ctx.r3.s64 = ctx.r11.s64 + -20320;
	// bl 0x82ae4088
	ctx.lr = 0x8317007C;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_8317008C"))) PPC_WEAK_FUNC(sub_8317008C);
PPC_FUNC_IMPL(__imp__sub_8317008C) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170090"))) PPC_WEAK_FUNC(sub_83170090);
PPC_FUNC_IMPL(__imp__sub_83170090) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r11,19384
	ctx.r4.s64 = ctx.r11.s64 + 19384;
	// addi r3,r10,15936
	ctx.r3.s64 = ctx.r10.s64 + 15936;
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
	ctx.lr = 0x831700C4;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-20304
	ctx.r3.s64 = ctx.r9.s64 + -20304;
	// bl 0x82ae4088
	ctx.lr = 0x831700D0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831700E0"))) PPC_WEAK_FUNC(sub_831700E0);
PPC_FUNC_IMPL(__imp__sub_831700E0) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x83170114
	if (ctx.cr6.eq) goto loc_83170114;
loc_831700F4:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x83170114
	if (!ctx.cr6.lt) goto loc_83170114;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x831700f4
	if (!ctx.cr6.eq) goto loc_831700F4;
loc_83170114:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,27636
	ctx.r7.s64 = ctx.r8.s64 + 27636;
	// addi r9,r9,14008
	ctx.r9.s64 = ctx.r9.s64 + 14008;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20288
	ctx.r3.s64 = ctx.r6.s64 + -20288;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,27636(r8)
	PPC_STORE_U32(ctx.r8.u32 + 27636, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_83170140"))) PPC_WEAK_FUNC(sub_83170140);
PPC_FUNC_IMPL(__imp__sub_83170140) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32042
	ctx.r10.s64 = -2099904512;
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// addi r5,r11,19392
	ctx.r5.s64 = ctx.r11.s64 + 19392;
	// addi r3,r9,16352
	ctx.r3.s64 = ctx.r9.s64 + 16352;
	// li r6,128
	ctx.r6.s64 = 128;
	// addi r4,r10,-29008
	ctx.r4.s64 = ctx.r10.s64 + -29008;
	// bl 0x82d0f0b8
	ctx.lr = 0x8317016C;
	sub_82D0F0B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-20264
	ctx.r3.s64 = ctx.r8.s64 + -20264;
	// bl 0x82ae4088
	ctx.lr = 0x83170178;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170188"))) PPC_WEAK_FUNC(sub_83170188);
PPC_FUNC_IMPL(__imp__sub_83170188) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x831701bc
	if (ctx.cr6.eq) goto loc_831701BC;
loc_8317019C:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x831701bc
	if (!ctx.cr6.lt) goto loc_831701BC;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8317019c
	if (!ctx.cr6.eq) goto loc_8317019C;
loc_831701BC:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,27652
	ctx.r7.s64 = ctx.r8.s64 + 27652;
	// addi r9,r9,7416
	ctx.r9.s64 = ctx.r9.s64 + 7416;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20256
	ctx.r3.s64 = ctx.r6.s64 + -20256;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,27652(r8)
	PPC_STORE_U32(ctx.r8.u32 + 27652, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831701E8"))) PPC_WEAK_FUNC(sub_831701E8);
PPC_FUNC_IMPL(__imp__sub_831701E8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r11,5560
	ctx.r4.s64 = ctx.r11.s64 + 5560;
	// addi r3,r10,15856
	ctx.r3.s64 = ctx.r10.s64 + 15856;
	// bl 0x82d33638
	ctx.lr = 0x83170208;
	sub_82D33638(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-20232
	ctx.r3.s64 = ctx.r9.s64 + -20232;
	// bl 0x82ae4088
	ctx.lr = 0x83170214;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170224"))) PPC_WEAK_FUNC(sub_83170224);
PPC_FUNC_IMPL(__imp__sub_83170224) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170228"))) PPC_WEAK_FUNC(sub_83170228);
PPC_FUNC_IMPL(__imp__sub_83170228) {
	PPC_FUNC_PROLOGUE();
	// lis r9,-31940
	ctx.r9.s64 = -2093219840;
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// addi r7,r8,27708
	ctx.r7.s64 = ctx.r8.s64 + 27708;
	// lwz r11,13948(r9)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r9.u32 + 13948);
	// mr r10,r7
	ctx.r10.u64 = ctx.r7.u64;
	// stw r7,13948(r9)
	PPC_STORE_U32(ctx.r9.u32 + 13948, ctx.r7.u32);
	// stw r11,8(r7)
	PPC_STORE_U32(ctx.r7.u32 + 8, ctx.r11.u32);
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170248"))) PPC_WEAK_FUNC(sub_83170248);
PPC_FUNC_IMPL(__imp__sub_83170248) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8317027c
	if (ctx.cr6.eq) goto loc_8317027C;
loc_8317025C:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8317027c
	if (!ctx.cr6.lt) goto loc_8317027C;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8317025c
	if (!ctx.cr6.eq) goto loc_8317025C;
loc_8317027C:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,27728
	ctx.r7.s64 = ctx.r8.s64 + 27728;
	// addi r9,r9,7416
	ctx.r9.s64 = ctx.r9.s64 + 7416;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20216
	ctx.r3.s64 = ctx.r6.s64 + -20216;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,27728(r8)
	PPC_STORE_U32(ctx.r8.u32 + 27728, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831702A8"))) PPC_WEAK_FUNC(sub_831702A8);
PPC_FUNC_IMPL(__imp__sub_831702A8) {
	PPC_FUNC_PROLOGUE();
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
	// lis r10,-32042
	ctx.r10.s64 = -2099904512;
	// addi r4,r9,19732
	ctx.r4.s64 = ctx.r9.s64 + 19732;
	// addi r3,r8,17288
	ctx.r3.s64 = ctx.r8.s64 + 17288;
	// addi r6,r11,13776
	ctx.r6.s64 = ctx.r11.s64 + 13776;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-1048
	ctx.r5.s64 = ctx.r10.s64 + -1048;
	// bl 0x82d336b8
	ctx.lr = 0x831702E4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20192
	ctx.r3.s64 = ctx.r7.s64 + -20192;
	// bl 0x82ae4088
	ctx.lr = 0x831702F0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170300"))) PPC_WEAK_FUNC(sub_83170300);
PPC_FUNC_IMPL(__imp__sub_83170300) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r9,21600
	ctx.r3.s64 = ctx.r9.s64 + 21600;
	// addi r7,r11,29648
	ctx.r7.s64 = ctx.r11.s64 + 29648;
	// addi r4,r10,31188
	ctx.r4.s64 = ctx.r10.s64 + 31188;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,3
	ctx.r8.s64 = 3;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x83170338;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-20176
	ctx.r3.s64 = ctx.r8.s64 + -20176;
	// bl 0x82ae4088
	ctx.lr = 0x83170344;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170354"))) PPC_WEAK_FUNC(sub_83170354);
PPC_FUNC_IMPL(__imp__sub_83170354) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170358"))) PPC_WEAK_FUNC(sub_83170358);
PPC_FUNC_IMPL(__imp__sub_83170358) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,29636
	ctx.r7.s64 = ctx.r11.s64 + 29636;
	// addi r6,r10,12400
	ctx.r6.s64 = ctx.r10.s64 + 12400;
	// addi r4,r4,31204
	ctx.r4.s64 = ctx.r4.s64 + 31204;
	// addi r3,r3,22016
	ctx.r3.s64 = ctx.r3.s64 + 22016;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// addi r5,r5,-5224
	ctx.r5.s64 = ctx.r5.s64 + -5224;
	// bl 0x82d336b8
	ctx.lr = 0x83170398;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-20160
	ctx.r3.s64 = ctx.r11.s64 + -20160;
	// bl 0x82ae4088
	ctx.lr = 0x831703A4;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831703B4"))) PPC_WEAK_FUNC(sub_831703B4);
PPC_FUNC_IMPL(__imp__sub_831703B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831703B8"))) PPC_WEAK_FUNC(sub_831703B8);
PPC_FUNC_IMPL(__imp__sub_831703B8) {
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
	// addi r5,r11,23840
	ctx.r5.s64 = ctx.r11.s64 + 23840;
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

__attribute__((alias("__imp__sub_83170400"))) PPC_WEAK_FUNC(sub_83170400);
PPC_FUNC_IMPL(__imp__sub_83170400) {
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
	// addi r5,r11,22784
	ctx.r5.s64 = ctx.r11.s64 + 22784;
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

__attribute__((alias("__imp__sub_83170448"))) PPC_WEAK_FUNC(sub_83170448);
PPC_FUNC_IMPL(__imp__sub_83170448) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-31940
	ctx.r10.s64 = -2093219840;
	// addi r11,r10,9816
	ctx.r11.s64 = ctx.r10.s64 + 9816;
	// lwz r10,9816(r10)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r10.u32 + 9816);
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x8317047c
	if (ctx.cr6.eq) goto loc_8317047C;
loc_8317045C:
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lwz r9,12(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 12);
	// cmplwi cr6,r9,255
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 255, ctx.xer);
	// bge cr6,0x8317047c
	if (!ctx.cr6.lt) goto loc_8317047C;
	// lwz r9,4(r10)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// addi r11,r10,4
	ctx.r11.s64 = ctx.r10.s64 + 4;
	// cmplwi cr6,r9,0
	ctx.cr6.compare<uint32_t>(ctx.r9.u32, 0, ctx.xer);
	// bne cr6,0x8317045c
	if (!ctx.cr6.eq) goto loc_8317045C;
loc_8317047C:
	// lis r8,-31956
	ctx.r8.s64 = -2094268416;
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// lis r9,-32240
	ctx.r9.s64 = -2112880640;
	// addi r7,r8,30780
	ctx.r7.s64 = ctx.r8.s64 + 30780;
	// addi r9,r9,20768
	ctx.r9.s64 = ctx.r9.s64 + 20768;
	// lis r6,-31976
	ctx.r6.s64 = -2095579136;
	// addi r3,r6,-20144
	ctx.r3.s64 = ctx.r6.s64 + -20144;
	// stw r10,4(r7)
	PPC_STORE_U32(ctx.r7.u32 + 4, ctx.r10.u32);
	// stw r7,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r7.u32);
	// stw r9,30780(r8)
	PPC_STORE_U32(ctx.r8.u32 + 30780, ctx.r9.u32);
	// b 0x82ae4088
	sub_82AE4088(ctx, base);
	return;
}

__attribute__((alias("__imp__sub_831704A8"))) PPC_WEAK_FUNC(sub_831704A8);
PPC_FUNC_IMPL(__imp__sub_831704A8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r3,r9,23408
	ctx.r3.s64 = ctx.r9.s64 + 23408;
	// addi r7,r11,29684
	ctx.r7.s64 = ctx.r11.s64 + 29684;
	// addi r4,r10,31216
	ctx.r4.s64 = ctx.r10.s64 + 31216;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,1
	ctx.r8.s64 = 1;
	// li r6,0
	ctx.r6.s64 = 0;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x831704E0;
	sub_82D336B8(ctx, base);
	// lis r8,-31976
	ctx.r8.s64 = -2095579136;
	// addi r3,r8,-20120
	ctx.r3.s64 = ctx.r8.s64 + -20120;
	// bl 0x82ae4088
	ctx.lr = 0x831704EC;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831704FC"))) PPC_WEAK_FUNC(sub_831704FC);
PPC_FUNC_IMPL(__imp__sub_831704FC) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170500"))) PPC_WEAK_FUNC(sub_83170500);
PPC_FUNC_IMPL(__imp__sub_83170500) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31240
	ctx.r4.s64 = ctx.r9.s64 + 31240;
	// addi r3,r8,21280
	ctx.r3.s64 = ctx.r8.s64 + 21280;
	// addi r7,r11,29696
	ctx.r7.s64 = ctx.r11.s64 + 29696;
	// addi r6,r10,12400
	ctx.r6.s64 = ctx.r10.s64 + 12400;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,3
	ctx.r8.s64 = 3;
	// li r5,0
	ctx.r5.s64 = 0;
	// bl 0x82d336b8
	ctx.lr = 0x8317053C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20104
	ctx.r3.s64 = ctx.r7.s64 + -20104;
	// bl 0x82ae4088
	ctx.lr = 0x83170548;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170558"))) PPC_WEAK_FUNC(sub_83170558);
PPC_FUNC_IMPL(__imp__sub_83170558) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31256
	ctx.r4.s64 = ctx.r9.s64 + 31256;
	// addi r3,r8,20880
	ctx.r3.s64 = ctx.r8.s64 + 20880;
	// addi r6,r11,21280
	ctx.r6.s64 = ctx.r11.s64 + 21280;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-4992
	ctx.r5.s64 = ctx.r10.s64 + -4992;
	// bl 0x82d336b8
	ctx.lr = 0x83170594;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20088
	ctx.r3.s64 = ctx.r7.s64 + -20088;
	// bl 0x82ae4088
	ctx.lr = 0x831705A0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831705B0"))) PPC_WEAK_FUNC(sub_831705B0);
PPC_FUNC_IMPL(__imp__sub_831705B0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31276
	ctx.r4.s64 = ctx.r9.s64 + 31276;
	// addi r3,r8,21776
	ctx.r3.s64 = ctx.r8.s64 + 21776;
	// addi r6,r11,21280
	ctx.r6.s64 = ctx.r11.s64 + 21280;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-4744
	ctx.r5.s64 = ctx.r10.s64 + -4744;
	// bl 0x82d336b8
	ctx.lr = 0x831705EC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20072
	ctx.r3.s64 = ctx.r7.s64 + -20072;
	// bl 0x82ae4088
	ctx.lr = 0x831705F8;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170608"))) PPC_WEAK_FUNC(sub_83170608);
PPC_FUNC_IMPL(__imp__sub_83170608) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31300
	ctx.r4.s64 = ctx.r9.s64 + 31300;
	// addi r3,r8,24272
	ctx.r3.s64 = ctx.r8.s64 + 24272;
	// addi r6,r11,21280
	ctx.r6.s64 = ctx.r11.s64 + 21280;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-4456
	ctx.r5.s64 = ctx.r10.s64 + -4456;
	// bl 0x82d336b8
	ctx.lr = 0x83170644;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20056
	ctx.r3.s64 = ctx.r7.s64 + -20056;
	// bl 0x82ae4088
	ctx.lr = 0x83170650;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170660"))) PPC_WEAK_FUNC(sub_83170660);
PPC_FUNC_IMPL(__imp__sub_83170660) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31324
	ctx.r4.s64 = ctx.r9.s64 + 31324;
	// addi r3,r8,20960
	ctx.r3.s64 = ctx.r8.s64 + 20960;
	// addi r6,r11,21280
	ctx.r6.s64 = ctx.r11.s64 + 21280;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-4264
	ctx.r5.s64 = ctx.r10.s64 + -4264;
	// bl 0x82d336b8
	ctx.lr = 0x8317069C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20040
	ctx.r3.s64 = ctx.r7.s64 + -20040;
	// bl 0x82ae4088
	ctx.lr = 0x831706A8;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831706B8"))) PPC_WEAK_FUNC(sub_831706B8);
PPC_FUNC_IMPL(__imp__sub_831706B8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31348
	ctx.r4.s64 = ctx.r9.s64 + 31348;
	// addi r3,r8,23680
	ctx.r3.s64 = ctx.r8.s64 + 23680;
	// addi r6,r11,21280
	ctx.r6.s64 = ctx.r11.s64 + 21280;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-4072
	ctx.r5.s64 = ctx.r10.s64 + -4072;
	// bl 0x82d336b8
	ctx.lr = 0x831706F4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20024
	ctx.r3.s64 = ctx.r7.s64 + -20024;
	// bl 0x82ae4088
	ctx.lr = 0x83170700;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170710"))) PPC_WEAK_FUNC(sub_83170710);
PPC_FUNC_IMPL(__imp__sub_83170710) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31376
	ctx.r4.s64 = ctx.r9.s64 + 31376;
	// addi r3,r8,23584
	ctx.r3.s64 = ctx.r8.s64 + 23584;
	// addi r6,r11,21280
	ctx.r6.s64 = ctx.r11.s64 + 21280;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-3880
	ctx.r5.s64 = ctx.r10.s64 + -3880;
	// bl 0x82d336b8
	ctx.lr = 0x8317074C;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-20008
	ctx.r3.s64 = ctx.r7.s64 + -20008;
	// bl 0x82ae4088
	ctx.lr = 0x83170758;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170768"))) PPC_WEAK_FUNC(sub_83170768);
PPC_FUNC_IMPL(__imp__sub_83170768) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31404
	ctx.r4.s64 = ctx.r9.s64 + 31404;
	// addi r3,r8,21440
	ctx.r3.s64 = ctx.r8.s64 + 21440;
	// addi r6,r11,21280
	ctx.r6.s64 = ctx.r11.s64 + 21280;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-3688
	ctx.r5.s64 = ctx.r10.s64 + -3688;
	// bl 0x82d336b8
	ctx.lr = 0x831707A4;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19992
	ctx.r3.s64 = ctx.r7.s64 + -19992;
	// bl 0x82ae4088
	ctx.lr = 0x831707B0;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831707C0"))) PPC_WEAK_FUNC(sub_831707C0);
PPC_FUNC_IMPL(__imp__sub_831707C0) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31432
	ctx.r4.s64 = ctx.r9.s64 + 31432;
	// addi r3,r8,24016
	ctx.r3.s64 = ctx.r8.s64 + 24016;
	// addi r6,r11,21280
	ctx.r6.s64 = ctx.r11.s64 + 21280;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-3496
	ctx.r5.s64 = ctx.r10.s64 + -3496;
	// bl 0x82d336b8
	ctx.lr = 0x831707FC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19976
	ctx.r3.s64 = ctx.r7.s64 + -19976;
	// bl 0x82ae4088
	ctx.lr = 0x83170808;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170818"))) PPC_WEAK_FUNC(sub_83170818);
PPC_FUNC_IMPL(__imp__sub_83170818) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31460
	ctx.r4.s64 = ctx.r9.s64 + 31460;
	// addi r3,r8,23936
	ctx.r3.s64 = ctx.r8.s64 + 23936;
	// addi r6,r11,21280
	ctx.r6.s64 = ctx.r11.s64 + 21280;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-3304
	ctx.r5.s64 = ctx.r10.s64 + -3304;
	// bl 0x82d336b8
	ctx.lr = 0x83170854;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19960
	ctx.r3.s64 = ctx.r7.s64 + -19960;
	// bl 0x82ae4088
	ctx.lr = 0x83170860;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170870"))) PPC_WEAK_FUNC(sub_83170870);
PPC_FUNC_IMPL(__imp__sub_83170870) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r9,31488
	ctx.r4.s64 = ctx.r9.s64 + 31488;
	// addi r3,r8,23056
	ctx.r3.s64 = ctx.r8.s64 + 23056;
	// addi r6,r11,21280
	ctx.r6.s64 = ctx.r11.s64 + 21280;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,0
	ctx.r8.s64 = 0;
	// li r7,0
	ctx.r7.s64 = 0;
	// addi r5,r10,-3112
	ctx.r5.s64 = ctx.r10.s64 + -3112;
	// bl 0x82d336b8
	ctx.lr = 0x831708AC;
	sub_82D336B8(ctx, base);
	// lis r7,-31976
	ctx.r7.s64 = -2095579136;
	// addi r3,r7,-19944
	ctx.r3.s64 = ctx.r7.s64 + -19944;
	// bl 0x82ae4088
	ctx.lr = 0x831708B8;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_831708C8"))) PPC_WEAK_FUNC(sub_831708C8);
PPC_FUNC_IMPL(__imp__sub_831708C8) {
	PPC_FUNC_PROLOGUE();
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
	// addi r4,r11,31512
	ctx.r4.s64 = ctx.r11.s64 + 31512;
	// addi r3,r10,23232
	ctx.r3.s64 = ctx.r10.s64 + 23232;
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
	ctx.lr = 0x831708FC;
	sub_82D336B8(ctx, base);
	// lis r9,-31976
	ctx.r9.s64 = -2095579136;
	// addi r3,r9,-19928
	ctx.r3.s64 = ctx.r9.s64 + -19928;
	// bl 0x82ae4088
	ctx.lr = 0x83170908;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170918"))) PPC_WEAK_FUNC(sub_83170918);
PPC_FUNC_IMPL(__imp__sub_83170918) {
	PPC_FUNC_PROLOGUE();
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
	// addi r7,r11,29732
	ctx.r7.s64 = ctx.r11.s64 + 29732;
	// addi r6,r10,12240
	ctx.r6.s64 = ctx.r10.s64 + 12240;
	// addi r4,r4,31524
	ctx.r4.s64 = ctx.r4.s64 + 31524;
	// addi r3,r3,22384
	ctx.r3.s64 = ctx.r3.s64 + 22384;
	// li r9,0
	ctx.r9.s64 = 0;
	// li r8,2
	ctx.r8.s64 = 2;
	// addi r5,r5,29808
	ctx.r5.s64 = ctx.r5.s64 + 29808;
	// bl 0x82d336b8
	ctx.lr = 0x83170958;
	sub_82D336B8(ctx, base);
	// lis r11,-31976
	ctx.r11.s64 = -2095579136;
	// addi r3,r11,-19912
	ctx.r3.s64 = ctx.r11.s64 + -19912;
	// bl 0x82ae4088
	ctx.lr = 0x83170964;
	sub_82AE4088(ctx, base);
	// addi r1,r1,96
	ctx.r1.s64 = ctx.r1.s64 + 96;
	// lwz r12,-8(r1)
	ctx.r12.u64 = PPC_LOAD_U32(ctx.r1.u32 + -8);
	// mtlr r12
	ctx.lr = ctx.r12.u64;
	// blr 
	return;
}

__attribute__((alias("__imp__sub_83170974"))) PPC_WEAK_FUNC(sub_83170974);
PPC_FUNC_IMPL(__imp__sub_83170974) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170978"))) PPC_WEAK_FUNC(sub_83170978);
PPC_FUNC_IMPL(__imp__sub_83170978) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,30804
	ctx.r5.s64 = ctx.r7.s64 + 30804;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19416
	ctx.r3.s64 = ctx.r4.s64 + -19416;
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

__attribute__((alias("__imp__sub_831709B4"))) PPC_WEAK_FUNC(sub_831709B4);
PPC_FUNC_IMPL(__imp__sub_831709B4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831709B8"))) PPC_WEAK_FUNC(sub_831709B8);
PPC_FUNC_IMPL(__imp__sub_831709B8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,30828
	ctx.r5.s64 = ctx.r7.s64 + 30828;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19376
	ctx.r3.s64 = ctx.r4.s64 + -19376;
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

__attribute__((alias("__imp__sub_831709F4"))) PPC_WEAK_FUNC(sub_831709F4);
PPC_FUNC_IMPL(__imp__sub_831709F4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_831709F8"))) PPC_WEAK_FUNC(sub_831709F8);
PPC_FUNC_IMPL(__imp__sub_831709F8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,30852
	ctx.r5.s64 = ctx.r7.s64 + 30852;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19336
	ctx.r3.s64 = ctx.r4.s64 + -19336;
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

__attribute__((alias("__imp__sub_83170A34"))) PPC_WEAK_FUNC(sub_83170A34);
PPC_FUNC_IMPL(__imp__sub_83170A34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170A38"))) PPC_WEAK_FUNC(sub_83170A38);
PPC_FUNC_IMPL(__imp__sub_83170A38) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,30876
	ctx.r5.s64 = ctx.r7.s64 + 30876;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19296
	ctx.r3.s64 = ctx.r4.s64 + -19296;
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

__attribute__((alias("__imp__sub_83170A74"))) PPC_WEAK_FUNC(sub_83170A74);
PPC_FUNC_IMPL(__imp__sub_83170A74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170A78"))) PPC_WEAK_FUNC(sub_83170A78);
PPC_FUNC_IMPL(__imp__sub_83170A78) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,30900
	ctx.r5.s64 = ctx.r7.s64 + 30900;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19256
	ctx.r3.s64 = ctx.r4.s64 + -19256;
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

__attribute__((alias("__imp__sub_83170AB4"))) PPC_WEAK_FUNC(sub_83170AB4);
PPC_FUNC_IMPL(__imp__sub_83170AB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170AB8"))) PPC_WEAK_FUNC(sub_83170AB8);
PPC_FUNC_IMPL(__imp__sub_83170AB8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,30924
	ctx.r5.s64 = ctx.r7.s64 + 30924;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19216
	ctx.r3.s64 = ctx.r4.s64 + -19216;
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

__attribute__((alias("__imp__sub_83170AF4"))) PPC_WEAK_FUNC(sub_83170AF4);
PPC_FUNC_IMPL(__imp__sub_83170AF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170AF8"))) PPC_WEAK_FUNC(sub_83170AF8);
PPC_FUNC_IMPL(__imp__sub_83170AF8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,30948
	ctx.r5.s64 = ctx.r7.s64 + 30948;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19176
	ctx.r3.s64 = ctx.r4.s64 + -19176;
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

__attribute__((alias("__imp__sub_83170B34"))) PPC_WEAK_FUNC(sub_83170B34);
PPC_FUNC_IMPL(__imp__sub_83170B34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170B38"))) PPC_WEAK_FUNC(sub_83170B38);
PPC_FUNC_IMPL(__imp__sub_83170B38) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,30972
	ctx.r5.s64 = ctx.r7.s64 + 30972;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19136
	ctx.r3.s64 = ctx.r4.s64 + -19136;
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

__attribute__((alias("__imp__sub_83170B74"))) PPC_WEAK_FUNC(sub_83170B74);
PPC_FUNC_IMPL(__imp__sub_83170B74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170B78"))) PPC_WEAK_FUNC(sub_83170B78);
PPC_FUNC_IMPL(__imp__sub_83170B78) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,30996
	ctx.r5.s64 = ctx.r7.s64 + 30996;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19096
	ctx.r3.s64 = ctx.r4.s64 + -19096;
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

__attribute__((alias("__imp__sub_83170BB4"))) PPC_WEAK_FUNC(sub_83170BB4);
PPC_FUNC_IMPL(__imp__sub_83170BB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170BB8"))) PPC_WEAK_FUNC(sub_83170BB8);
PPC_FUNC_IMPL(__imp__sub_83170BB8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31020
	ctx.r5.s64 = ctx.r7.s64 + 31020;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19056
	ctx.r3.s64 = ctx.r4.s64 + -19056;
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

__attribute__((alias("__imp__sub_83170BF4"))) PPC_WEAK_FUNC(sub_83170BF4);
PPC_FUNC_IMPL(__imp__sub_83170BF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170BF8"))) PPC_WEAK_FUNC(sub_83170BF8);
PPC_FUNC_IMPL(__imp__sub_83170BF8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31044
	ctx.r5.s64 = ctx.r7.s64 + 31044;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-19016
	ctx.r3.s64 = ctx.r4.s64 + -19016;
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

__attribute__((alias("__imp__sub_83170C34"))) PPC_WEAK_FUNC(sub_83170C34);
PPC_FUNC_IMPL(__imp__sub_83170C34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170C38"))) PPC_WEAK_FUNC(sub_83170C38);
PPC_FUNC_IMPL(__imp__sub_83170C38) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31068
	ctx.r5.s64 = ctx.r7.s64 + 31068;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18976
	ctx.r3.s64 = ctx.r4.s64 + -18976;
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

__attribute__((alias("__imp__sub_83170C74"))) PPC_WEAK_FUNC(sub_83170C74);
PPC_FUNC_IMPL(__imp__sub_83170C74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170C78"))) PPC_WEAK_FUNC(sub_83170C78);
PPC_FUNC_IMPL(__imp__sub_83170C78) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31092
	ctx.r5.s64 = ctx.r7.s64 + 31092;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18936
	ctx.r3.s64 = ctx.r4.s64 + -18936;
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

__attribute__((alias("__imp__sub_83170CB4"))) PPC_WEAK_FUNC(sub_83170CB4);
PPC_FUNC_IMPL(__imp__sub_83170CB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170CB8"))) PPC_WEAK_FUNC(sub_83170CB8);
PPC_FUNC_IMPL(__imp__sub_83170CB8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31116
	ctx.r5.s64 = ctx.r7.s64 + 31116;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18896
	ctx.r3.s64 = ctx.r4.s64 + -18896;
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

__attribute__((alias("__imp__sub_83170CF4"))) PPC_WEAK_FUNC(sub_83170CF4);
PPC_FUNC_IMPL(__imp__sub_83170CF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170CF8"))) PPC_WEAK_FUNC(sub_83170CF8);
PPC_FUNC_IMPL(__imp__sub_83170CF8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31140
	ctx.r5.s64 = ctx.r7.s64 + 31140;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18856
	ctx.r3.s64 = ctx.r4.s64 + -18856;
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

__attribute__((alias("__imp__sub_83170D34"))) PPC_WEAK_FUNC(sub_83170D34);
PPC_FUNC_IMPL(__imp__sub_83170D34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170D38"))) PPC_WEAK_FUNC(sub_83170D38);
PPC_FUNC_IMPL(__imp__sub_83170D38) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31164
	ctx.r5.s64 = ctx.r7.s64 + 31164;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18816
	ctx.r3.s64 = ctx.r4.s64 + -18816;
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

__attribute__((alias("__imp__sub_83170D74"))) PPC_WEAK_FUNC(sub_83170D74);
PPC_FUNC_IMPL(__imp__sub_83170D74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170D78"))) PPC_WEAK_FUNC(sub_83170D78);
PPC_FUNC_IMPL(__imp__sub_83170D78) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31188
	ctx.r5.s64 = ctx.r7.s64 + 31188;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18776
	ctx.r3.s64 = ctx.r4.s64 + -18776;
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

__attribute__((alias("__imp__sub_83170DB4"))) PPC_WEAK_FUNC(sub_83170DB4);
PPC_FUNC_IMPL(__imp__sub_83170DB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170DB8"))) PPC_WEAK_FUNC(sub_83170DB8);
PPC_FUNC_IMPL(__imp__sub_83170DB8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31212
	ctx.r5.s64 = ctx.r7.s64 + 31212;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18736
	ctx.r3.s64 = ctx.r4.s64 + -18736;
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

__attribute__((alias("__imp__sub_83170DF4"))) PPC_WEAK_FUNC(sub_83170DF4);
PPC_FUNC_IMPL(__imp__sub_83170DF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170DF8"))) PPC_WEAK_FUNC(sub_83170DF8);
PPC_FUNC_IMPL(__imp__sub_83170DF8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31236
	ctx.r5.s64 = ctx.r7.s64 + 31236;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18696
	ctx.r3.s64 = ctx.r4.s64 + -18696;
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

__attribute__((alias("__imp__sub_83170E34"))) PPC_WEAK_FUNC(sub_83170E34);
PPC_FUNC_IMPL(__imp__sub_83170E34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170E38"))) PPC_WEAK_FUNC(sub_83170E38);
PPC_FUNC_IMPL(__imp__sub_83170E38) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31260
	ctx.r5.s64 = ctx.r7.s64 + 31260;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18656
	ctx.r3.s64 = ctx.r4.s64 + -18656;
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

__attribute__((alias("__imp__sub_83170E74"))) PPC_WEAK_FUNC(sub_83170E74);
PPC_FUNC_IMPL(__imp__sub_83170E74) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170E78"))) PPC_WEAK_FUNC(sub_83170E78);
PPC_FUNC_IMPL(__imp__sub_83170E78) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31284
	ctx.r5.s64 = ctx.r7.s64 + 31284;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18616
	ctx.r3.s64 = ctx.r4.s64 + -18616;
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

__attribute__((alias("__imp__sub_83170EB4"))) PPC_WEAK_FUNC(sub_83170EB4);
PPC_FUNC_IMPL(__imp__sub_83170EB4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170EB8"))) PPC_WEAK_FUNC(sub_83170EB8);
PPC_FUNC_IMPL(__imp__sub_83170EB8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31308
	ctx.r5.s64 = ctx.r7.s64 + 31308;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18576
	ctx.r3.s64 = ctx.r4.s64 + -18576;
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

__attribute__((alias("__imp__sub_83170EF4"))) PPC_WEAK_FUNC(sub_83170EF4);
PPC_FUNC_IMPL(__imp__sub_83170EF4) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

__attribute__((alias("__imp__sub_83170EF8"))) PPC_WEAK_FUNC(sub_83170EF8);
PPC_FUNC_IMPL(__imp__sub_83170EF8) {
	PPC_FUNC_PROLOGUE();
	// lis r8,-31940
	ctx.r8.s64 = -2093219840;
	// lis r6,-31940
	ctx.r6.s64 = -2093219840;
	// lis r7,-31956
	ctx.r7.s64 = -2094268416;
	// lis r4,-31976
	ctx.r4.s64 = -2095579136;
	// addi r5,r7,31332
	ctx.r5.s64 = ctx.r7.s64 + 31332;
	// lwz r11,20352(r8)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r8.u32 + 20352);
	// addi r3,r4,-18536
	ctx.r3.s64 = ctx.r4.s64 + -18536;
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

__attribute__((alias("__imp__sub_83170F34"))) PPC_WEAK_FUNC(sub_83170F34);
PPC_FUNC_IMPL(__imp__sub_83170F34) {
	PPC_FUNC_PROLOGUE();
	// .long 0x0
}

