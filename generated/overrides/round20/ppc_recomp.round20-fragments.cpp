#include "ppc_recomp_shared.h"

// Rodada 20: fragmentos de jump table sem mapping (ver
// round20/check_absolute_dispatchers.py). Cada sub_<alvo> copia o
// corpo da funcao que contem o alvo a partir dele (inicio expandido
// p/ tras quando ha goto p/ antes do alvo). Entradas no mapping
// override ppc_func_mapping.rodada20.cpp.

PPC_EXTERN_FUNC(sub_8223A86C);
PPC_EXTERN_FUNC(sub_8223A97C);
PPC_EXTERN_FUNC(sub_8223AA44);
PPC_EXTERN_FUNC(sub_822D21FC);
PPC_EXTERN_FUNC(sub_822DF594);
PPC_EXTERN_FUNC(sub_822DF6B8);
PPC_EXTERN_FUNC(sub_82316FC0);
PPC_EXTERN_FUNC(sub_824801B8);
PPC_EXTERN_FUNC(sub_824BA8DC);
PPC_EXTERN_FUNC(sub_824EC6D4);
PPC_EXTERN_FUNC(sub_82567180);
PPC_EXTERN_FUNC(sub_825B77C8);
PPC_EXTERN_FUNC(sub_825BBEC4);
PPC_EXTERN_FUNC(sub_825BFBE8);
PPC_EXTERN_FUNC(sub_825BFFD0);
PPC_EXTERN_FUNC(sub_825E53E0);
PPC_EXTERN_FUNC(sub_825E5450);
PPC_EXTERN_FUNC(sub_826DCC20);
PPC_EXTERN_FUNC(sub_82776CA4);
PPC_EXTERN_FUNC(sub_82776D08);
PPC_EXTERN_FUNC(sub_82776FB0);
PPC_EXTERN_FUNC(sub_82779D6C);
PPC_EXTERN_FUNC(sub_82779E5C);
PPC_EXTERN_FUNC(sub_827C9000);
PPC_EXTERN_FUNC(sub_8287F23C);
PPC_EXTERN_FUNC(sub_8287F350);
PPC_EXTERN_FUNC(sub_8287F3D0);
PPC_EXTERN_FUNC(sub_82883C80);
PPC_EXTERN_FUNC(sub_82883D80);
PPC_EXTERN_FUNC(sub_829FB348);
PPC_EXTERN_FUNC(sub_829FB69C);
PPC_EXTERN_FUNC(sub_82AA99F0);
PPC_EXTERN_FUNC(sub_82AA99F8);
PPC_EXTERN_FUNC(sub_82AA9A00);
PPC_EXTERN_FUNC(sub_82AA9A08);
PPC_EXTERN_FUNC(sub_82AA9A10);
PPC_EXTERN_FUNC(sub_82BBC9D4);
PPC_EXTERN_FUNC(sub_82BBCA68);
PPC_EXTERN_FUNC(sub_82BBCA78);
PPC_EXTERN_FUNC(sub_82BBECA0);
PPC_EXTERN_FUNC(sub_82C5D39C);
PPC_EXTERN_FUNC(sub_82CF82C0);
PPC_EXTERN_FUNC(sub_82CFE044);
PPC_EXTERN_FUNC(sub_82CFE074);
PPC_EXTERN_FUNC(sub_82CFEA88);
PPC_EXTERN_FUNC(sub_82D0E9DC);
PPC_EXTERN_FUNC(sub_82D578CC);
PPC_EXTERN_FUNC(sub_82DD8C8C);
PPC_EXTERN_FUNC(sub_82DD8D08);
PPC_EXTERN_FUNC(sub_82E11C34);
PPC_EXTERN_FUNC(sub_82E11C5C);
PPC_EXTERN_FUNC(sub_82E11CA4);
PPC_EXTERN_FUNC(sub_82E8ABD4);
PPC_EXTERN_FUNC(sub_82EA8968);
PPC_EXTERN_FUNC(sub_82EA899C);
PPC_EXTERN_FUNC(sub_82EA9AA4);
PPC_EXTERN_FUNC(sub_82EA9AA8);
PPC_EXTERN_FUNC(sub_830D8C38);

// alvo 0x8223A86C: dentro de sub_8223A83C (TU6), copia desde 0x8223A86C
__attribute__((alias("__imp__sub_8223A86C"))) PPC_WEAK_FUNC(sub_8223A86C);
PPC_FUNC_IMPL(__imp__sub_8223A86C) {
	PPC_FUNC_PROLOGUE();
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

// alvo 0x8223A97C: dentro de sub_8223A908 (TU7), copia desde 0x8223A97C
__attribute__((alias("__imp__sub_8223A97C"))) PPC_WEAK_FUNC(sub_8223A97C);
PPC_FUNC_IMPL(__imp__sub_8223A97C) {
	PPC_FUNC_PROLOGUE();
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

// alvo 0x8223AA44: dentro de sub_8223AA14 (TU7), copia desde 0x8223AA44
__attribute__((alias("__imp__sub_8223AA44"))) PPC_WEAK_FUNC(sub_8223AA44);
PPC_FUNC_IMPL(__imp__sub_8223AA44) {
	PPC_FUNC_PROLOGUE();
	// li r3,8
	ctx.r3.s64 = 8;
	// blr 
	return;
}

// alvo 0x822D21FC: dentro de sub_822D21CC (TU26), copia desde 0x822D21FC
__attribute__((alias("__imp__sub_822D21FC"))) PPC_WEAK_FUNC(sub_822D21FC);
PPC_FUNC_IMPL(__imp__sub_822D21FC) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r3,r11,26028
	ctx.r3.s64 = ctx.r11.s64 + 26028;
	// blr 
	return;
}

// alvo 0x822DF594: dentro de sub_822DF564 (TU28), copia desde 0x822DF594
__attribute__((alias("__imp__sub_822DF594"))) PPC_WEAK_FUNC(sub_822DF594);
PPC_FUNC_IMPL(__imp__sub_822DF594) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// addi r4,r11,13140
	ctx.r4.s64 = ctx.r11.s64 + 13140;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

// alvo 0x822DF6B8: dentro de sub_822DF64C (TU28), copia desde 0x822DF6B8
__attribute__((alias("__imp__sub_822DF6B8"))) PPC_WEAK_FUNC(sub_822DF6B8);
PPC_FUNC_IMPL(__imp__sub_822DF6B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32255
	ctx.r11.s64 = -2113863680;
	// addi r4,r11,32324
	ctx.r4.s64 = ctx.r11.s64 + 32324;
	// b 0x8227abd8
	sub_8227ABD8(ctx, base);
	return;
}

// alvo 0x82316FC0: dentro de sub_82316F80 (TU37), copia desde 0x82316FC0
__attribute__((alias("__imp__sub_82316FC0"))) PPC_WEAK_FUNC(sub_82316FC0);
PPC_FUNC_IMPL(__imp__sub_82316FC0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r3,r11,17928
	ctx.r3.s64 = ctx.r11.s64 + 17928;
	// blr 
	return;
}

// alvo 0x824801B8: dentro de sub_82480168 (TU76), copia desde 0x824801B8
__attribute__((alias("__imp__sub_824801B8"))) PPC_WEAK_FUNC(sub_824801B8);
PPC_FUNC_IMPL(__imp__sub_824801B8) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// addi r3,r11,-25428
	ctx.r3.s64 = ctx.r11.s64 + -25428;
	// blr 
	return;
}

// alvo 0x824BA8DC: dentro de sub_824BA8A4 (TU84), copia desde 0x824BA8DC
__attribute__((alias("__imp__sub_824BA8DC"))) PPC_WEAK_FUNC(sub_824BA8DC);
PPC_FUNC_IMPL(__imp__sub_824BA8DC) {
	PPC_FUNC_PROLOGUE();
	// li r3,8
	ctx.r3.s64 = 8;
	// blr 
	return;
}

// alvo 0x824EC6D4: dentro de sub_824EC694 (TU89), copia desde 0x824EC6D4
__attribute__((alias("__imp__sub_824EC6D4"))) PPC_WEAK_FUNC(sub_824EC6D4);
PPC_FUNC_IMPL(__imp__sub_824EC6D4) {
	PPC_FUNC_PROLOGUE();
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

// alvo 0x82567180: dentro de sub_82567134 (TU102), copia desde 0x82567180
__attribute__((alias("__imp__sub_82567180"))) PPC_WEAK_FUNC(sub_82567180);
PPC_FUNC_IMPL(__imp__sub_82567180) {
	PPC_FUNC_PROLOGUE();
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

// alvo 0x825B77C8: dentro de sub_825B7794 (TU107), copia desde 0x825B77C8
__attribute__((alias("__imp__sub_825B77C8"))) PPC_WEAK_FUNC(sub_825B77C8);
PPC_FUNC_IMPL(__imp__sub_825B77C8) {
	PPC_FUNC_PROLOGUE();
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

// alvo 0x825BBEC4: dentro de sub_825BBE88 (TU108), copia desde 0x825BBEC4
__attribute__((alias("__imp__sub_825BBEC4"))) PPC_WEAK_FUNC(sub_825BBEC4);
PPC_FUNC_IMPL(__imp__sub_825BBEC4) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lis r11,-32256
	ctx.r11.s64 = -2113929216;
	// lfs f1,12636(r11)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r11.u32 + 12636);
	ctx.f1.f64 = double(temp.f32);
	// blr 
	return;
}

// alvo 0x825BFBE8: dentro de sub_825BFB2C (TU109), copia desde 0x825BFBE8
__attribute__((alias("__imp__sub_825BFBE8"))) PPC_WEAK_FUNC(sub_825BFBE8);
PPC_FUNC_IMPL(__imp__sub_825BFBE8) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,0(r11)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// rlwimi r10,r5,28,0,3
	ctx.r10.u64 = (__builtin_rotateleft32(ctx.r5.u32, 28) & 0xF0000000) | (ctx.r10.u64 & 0xFFFFFFFF0FFFFFFF);
	// stw r10,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r10.u32);
	// blr 
	return;
}

// alvo 0x825BFFD0: dentro de sub_825BFF14 (TU109), copia desde 0x825BFFD0
__attribute__((alias("__imp__sub_825BFFD0"))) PPC_WEAK_FUNC(sub_825BFFD0);
PPC_FUNC_IMPL(__imp__sub_825BFFD0) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,0(r11)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r11.u32 + 0);
	// rlwinm r3,r11,4,28,31
	ctx.r3.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 4) & 0xF;
	// blr 
	return;
}

// alvo 0x825E53E0: dentro de sub_825E53B8 (TU113), copia desde 0x825E53E0
__attribute__((alias("__imp__sub_825E53E0"))) PPC_WEAK_FUNC(sub_825E53E0);
PPC_FUNC_IMPL(__imp__sub_825E53E0) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// lwz r6,32(r3)
	ctx.r6.u64 = PPC_LOAD_U32(ctx.r3.u32 + 32);
	// lwz r8,28(r3)
	ctx.r8.u64 = PPC_LOAD_U32(ctx.r3.u32 + 28);
	// cmplw cr6,r8,r6
	ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r6.u32, ctx.xer);
	// beq cr6,0x825e5450
	if (ctx.cr6.eq) goto loc_825E5450;
loc_825E53F0:
	// lwz r10,520(r8)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r8.u32 + 520);
	// lwz r7,524(r8)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r8.u32 + 524);
	// cmplw cr6,r10,r7
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r7.u32, ctx.xer);
	// beq cr6,0x825e5444
	if (ctx.cr6.eq) goto loc_825E5444;
	// lwz r9,376(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 376);
loc_825E5404:
	// lwz r11,4(r10)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r10.u32 + 4);
	// rlwinm r11,r11,5,0,26
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 5) & 0xFFFFFFE0;
	// add r11,r11,r9
	ctx.r11.u64 = ctx.r11.u64 + ctx.r9.u64;
	// lbz r5,2(r11)
	ctx.r5.u64 = PPC_LOAD_U8(ctx.r11.u32 + 2);
	// cmplwi cr6,r5,0
	ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x825e5458
	if (!ctx.cr6.eq) goto loc_825E5458;
	// lbz r5,1(r11)
	ctx.r5.u64 = PPC_LOAD_U8(ctx.r11.u32 + 1);
	// cmplwi cr6,r5,0
	ctx.cr6.compare<uint32_t>(ctx.r5.u32, 0, ctx.xer);
	// bne cr6,0x825e5458
	if (!ctx.cr6.eq) goto loc_825E5458;
	// lbz r11,0(r11)
	ctx.r11.u64 = PPC_LOAD_U8(ctx.r11.u32 + 0);
	// addic r5,r11,-1
	ctx.xer.ca = ctx.r11.u32 > 0;
	ctx.r5.s64 = ctx.r11.s64 + -1;
	// subfe. r11,r5,r11
	temp.u8 = (~ctx.r5.u32 + ctx.r11.u32 < ~ctx.r5.u32) | (~ctx.r5.u32 + ctx.r11.u32 + ctx.xer.ca < ctx.xer.ca);
	ctx.r11.u64 = ~ctx.r5.u64 + ctx.r11.u64 + ctx.xer.ca;
	ctx.xer.ca = temp.u8;
	ctx.cr0.compare<int32_t>(ctx.r11.s32, 0, ctx.xer);
	// bgt 0x825e5458
	if (ctx.cr0.gt) goto loc_825E5458;
	// addi r10,r10,4000
	ctx.r10.s64 = ctx.r10.s64 + 4000;
	// cmplw cr6,r10,r7
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, ctx.r7.u32, ctx.xer);
	// bne cr6,0x825e5404
	if (!ctx.cr6.eq) goto loc_825E5404;
loc_825E5444:
	// addi r8,r8,544
	ctx.r8.s64 = ctx.r8.s64 + 544;
	// cmplw cr6,r8,r6
	ctx.cr6.compare<uint32_t>(ctx.r8.u32, ctx.r6.u32, ctx.xer);
	// bne cr6,0x825e53f0
	if (!ctx.cr6.eq) goto loc_825E53F0;
loc_825E5450:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_825E5458:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

// alvo 0x825E5450: dentro de sub_825E53B8 (TU113), copia desde 0x825E5450
__attribute__((alias("__imp__sub_825E5450"))) PPC_WEAK_FUNC(sub_825E5450);
PPC_FUNC_IMPL(__imp__sub_825E5450) {
	PPC_FUNC_PROLOGUE();
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_825E5458:
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

// alvo 0x826DCC20: dentro de sub_826DCBC4 (TU132), copia desde 0x826DCC20
__attribute__((alias("__imp__sub_826DCC20"))) PPC_WEAK_FUNC(sub_826DCC20);
PPC_FUNC_IMPL(__imp__sub_826DCC20) {
	PPC_FUNC_PROLOGUE();
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

// alvo 0x82776CA4: dentro de sub_82776C18 (TU148), copia desde 0x82776CA4
__attribute__((alias("__imp__sub_82776CA4"))) PPC_WEAK_FUNC(sub_82776CA4);
PPC_FUNC_IMPL(__imp__sub_82776CA4) {
	PPC_FUNC_PROLOGUE();
	// addi r11,r3,8
	ctx.r11.s64 = ctx.r3.s64 + 8;
	// b 0x82776d08
	sub_82776D08(ctx, base); return; // rodada20 ERROR-branch
}

// alvo 0x82776D08: dentro de sub_82776D00 (TU148), copia desde 0x82776D08
__attribute__((alias("__imp__sub_82776D08"))) PPC_WEAK_FUNC(sub_82776D08);
PPC_FUNC_IMPL(__imp__sub_82776D08) {
	PPC_FUNC_PROLOGUE();
	// stw r4,112(r3)
	PPC_STORE_U32(ctx.r3.u32 + 112, ctx.r4.u32);
	// mr r4,r11
	ctx.r4.u64 = ctx.r11.u64;
	// b 0x82776a70
	sub_82776A70(ctx, base);
	return;
}

// alvo 0x82776FB0: dentro de sub_82776F30 (TU148), copia desde 0x82776FB0
__attribute__((alias("__imp__sub_82776FB0"))) PPC_WEAK_FUNC(sub_82776FB0);
PPC_FUNC_IMPL(__imp__sub_82776FB0) {
	PPC_FUNC_PROLOGUE();
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

// alvo 0x82779D6C: dentro de sub_82779D3C (TU149), copia desde 0x82779D6C
__attribute__((alias("__imp__sub_82779D6C"))) PPC_WEAK_FUNC(sub_82779D6C);
PPC_FUNC_IMPL(__imp__sub_82779D6C) {
	PPC_FUNC_PROLOGUE();
	// addi r11,r3,28
	ctx.r11.s64 = ctx.r3.s64 + 28;
	// stw r11,116(r3)
	PPC_STORE_U32(ctx.r3.u32 + 116, ctx.r11.u32);
	// blr 
	return;
}

// alvo 0x82779E5C: dentro de sub_82779E2C (TU149), copia desde 0x82779E5C
__attribute__((alias("__imp__sub_82779E5C"))) PPC_WEAK_FUNC(sub_82779E5C);
PPC_FUNC_IMPL(__imp__sub_82779E5C) {
	PPC_FUNC_PROLOGUE();
	// addi r11,r3,28
	ctx.r11.s64 = ctx.r3.s64 + 28;
	// stw r11,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
	// blr 
	return;
}

// alvo 0x827C9000: dentro de sub_827C8FB0 (TU155), copia desde 0x827C9000
__attribute__((alias("__imp__sub_827C9000"))) PPC_WEAK_FUNC(sub_827C9000);
PPC_FUNC_IMPL(__imp__sub_827C9000) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r11,15116
	ctx.r3.s64 = ctx.r11.s64 + 15116;
	// blr 
	return;
}

// alvo 0x8287F23C: dentro de sub_8287F174 (TU171), copia desde 0x8287F23C
__attribute__((alias("__imp__sub_8287F23C"))) PPC_WEAK_FUNC(sub_8287F23C);
PPC_FUNC_IMPL(__imp__sub_8287F23C) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32249
	ctx.r11.s64 = -2113470464;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// addi r4,r11,18308
	ctx.r4.s64 = ctx.r11.s64 + 18308;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

// alvo 0x8287F350: dentro de sub_8287F2EC (TU171), copia desde 0x8287F350
__attribute__((alias("__imp__sub_8287F350"))) PPC_WEAK_FUNC(sub_8287F350);
PPC_FUNC_IMPL(__imp__sub_8287F350) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// addi r4,r11,12340
	ctx.r4.s64 = ctx.r11.s64 + 12340;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

// alvo 0x8287F3D0: dentro de sub_8287F380 (TU171), copia desde 0x8287F3D0
__attribute__((alias("__imp__sub_8287F3D0"))) PPC_WEAK_FUNC(sub_8287F3D0);
PPC_FUNC_IMPL(__imp__sub_8287F3D0) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32254
	ctx.r11.s64 = -2113798144;
	// mr r5,r4
	ctx.r5.u64 = ctx.r4.u64;
	// addi r4,r11,-28148
	ctx.r4.s64 = ctx.r11.s64 + -28148;
	// b 0x82bbd8a8
	sub_82BBD8A8(ctx, base);
	return;
}

// alvo 0x82883C80: dentro de sub_82883C50 (TU171), copia desde 0x82883C80
__attribute__((alias("__imp__sub_82883C80"))) PPC_WEAK_FUNC(sub_82883C80);
PPC_FUNC_IMPL(__imp__sub_82883C80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32246
	ctx.r11.s64 = -2113273856;
	// addi r3,r11,14172
	ctx.r3.s64 = ctx.r11.s64 + 14172;
	// blr 
	return;
}

// alvo 0x82883D80: dentro de sub_82883D40 (TU171), copia desde 0x82883D80
__attribute__((alias("__imp__sub_82883D80"))) PPC_WEAK_FUNC(sub_82883D80);
PPC_FUNC_IMPL(__imp__sub_82883D80) {
	PPC_FUNC_PROLOGUE();
	// lis r11,-32247
	ctx.r11.s64 = -2113339392;
	// addi r3,r11,-18292
	ctx.r3.s64 = ctx.r11.s64 + -18292;
	// blr 
	return;
}

// alvo 0x829FB348: dentro de sub_829FB188 (TU202), copia desde 0x829FB348
__attribute__((alias("__imp__sub_829FB348"))) PPC_WEAK_FUNC(sub_829FB348);
PPC_FUNC_IMPL(__imp__sub_829FB348) {
	PPC_FUNC_PROLOGUE();
	// stw r5,436(r3)
	PPC_STORE_U32(ctx.r3.u32 + 436, ctx.r5.u32);
	// blr 
	return;
}

// alvo 0x829FB69C: dentro de sub_829FB698 (TU203), copia desde 0x829FB69C
__attribute__((alias("__imp__sub_829FB69C"))) PPC_WEAK_FUNC(sub_829FB69C);
PPC_FUNC_IMPL(__imp__sub_829FB69C) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

// alvo 0x82AA99F0: dentro de sub_82AA9948 (TU217), copia desde 0x82AA99F0
__attribute__((alias("__imp__sub_82AA99F0"))) PPC_WEAK_FUNC(sub_82AA99F0);
PPC_FUNC_IMPL(__imp__sub_82AA99F0) {
	PPC_FUNC_PROLOGUE();
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
loc_82AA99F8:
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_82AA9A00:
	// li r3,3
	ctx.r3.s64 = 3;
	// blr 
	return;
loc_82AA9A08:
	// li r3,2
	ctx.r3.s64 = 2;
	// blr 
	return;
loc_82AA9A10:
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
}

// alvo 0x82AA99F8: dentro de sub_82AA9948 (TU217), copia desde 0x82AA99F8
__attribute__((alias("__imp__sub_82AA99F8"))) PPC_WEAK_FUNC(sub_82AA99F8);
PPC_FUNC_IMPL(__imp__sub_82AA99F8) {
	PPC_FUNC_PROLOGUE();
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
loc_82AA9A00:
	// li r3,3
	ctx.r3.s64 = 3;
	// blr 
	return;
loc_82AA9A08:
	// li r3,2
	ctx.r3.s64 = 2;
	// blr 
	return;
loc_82AA9A10:
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
}

// alvo 0x82AA9A00: dentro de sub_82AA9948 (TU217), copia desde 0x82AA9A00
__attribute__((alias("__imp__sub_82AA9A00"))) PPC_WEAK_FUNC(sub_82AA9A00);
PPC_FUNC_IMPL(__imp__sub_82AA9A00) {
	PPC_FUNC_PROLOGUE();
	// li r3,3
	ctx.r3.s64 = 3;
	// blr 
	return;
loc_82AA9A08:
	// li r3,2
	ctx.r3.s64 = 2;
	// blr 
	return;
loc_82AA9A10:
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
}

// alvo 0x82AA9A08: dentro de sub_82AA9948 (TU217), copia desde 0x82AA9A08
__attribute__((alias("__imp__sub_82AA9A08"))) PPC_WEAK_FUNC(sub_82AA9A08);
PPC_FUNC_IMPL(__imp__sub_82AA9A08) {
	PPC_FUNC_PROLOGUE();
	// li r3,2
	ctx.r3.s64 = 2;
	// blr 
	return;
loc_82AA9A10:
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
}

// alvo 0x82AA9A10: dentro de sub_82AA9948 (TU217), copia desde 0x82AA9A10
__attribute__((alias("__imp__sub_82AA9A10"))) PPC_WEAK_FUNC(sub_82AA9A10);
PPC_FUNC_IMPL(__imp__sub_82AA9A10) {
	PPC_FUNC_PROLOGUE();
	// li r3,-1
	ctx.r3.s64 = -1;
	// blr 
	return;
}

// alvo 0x82BBC9D4: dentro de sub_82BBC968 (TU242), copia desde 0x82BBC9D4
__attribute__((alias("__imp__sub_82BBC9D4"))) PPC_WEAK_FUNC(sub_82BBC9D4);
PPC_FUNC_IMPL(__imp__sub_82BBC9D4) {
	PPC_FUNC_PROLOGUE();
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

// alvo 0x82BBCA68: dentro de sub_82BBCA2C (TU242), copia desde 0x82BBCA68
__attribute__((alias("__imp__sub_82BBCA68"))) PPC_WEAK_FUNC(sub_82BBCA68);
PPC_FUNC_IMPL(__imp__sub_82BBCA68) {
	PPC_FUNC_PROLOGUE();
	// li r3,88
	ctx.r3.s64 = 88;
	// blr 
	return;
loc_82BBCA70:
	// li r3,17
	ctx.r3.s64 = 17;
	// blr 
	return;
loc_82BBCA78:
	// li r3,2
	ctx.r3.s64 = 2;
	// blr 
	return;
}

// alvo 0x82BBCA78: dentro de sub_82BBCA2C (TU242), copia desde 0x82BBCA78
__attribute__((alias("__imp__sub_82BBCA78"))) PPC_WEAK_FUNC(sub_82BBCA78);
PPC_FUNC_IMPL(__imp__sub_82BBCA78) {
	PPC_FUNC_PROLOGUE();
	// li r3,2
	ctx.r3.s64 = 2;
	// blr 
	return;
}

// alvo 0x82BBECA0: dentro de sub_82BBEC60 (TU242), copia desde 0x82BBECA0
__attribute__((alias("__imp__sub_82BBECA0"))) PPC_WEAK_FUNC(sub_82BBECA0);
PPC_FUNC_IMPL(__imp__sub_82BBECA0) {
	PPC_FUNC_PROLOGUE();
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

// alvo 0x82C5D39C: dentro de sub_82C5D374 (TU260), copia desde 0x82C5D39C
__attribute__((alias("__imp__sub_82C5D39C"))) PPC_WEAK_FUNC(sub_82C5D39C);
PPC_FUNC_IMPL(__imp__sub_82C5D39C) {
	PPC_FUNC_PROLOGUE();
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

// alvo 0x82CF82C0: dentro de sub_82CF826C (TU268), copia desde 0x82CF82C0
__attribute__((alias("__imp__sub_82CF82C0"))) PPC_WEAK_FUNC(sub_82CF82C0);
PPC_FUNC_IMPL(__imp__sub_82CF82C0) {
	PPC_FUNC_PROLOGUE();
	// addi r3,r5,64
	ctx.r3.s64 = ctx.r5.s64 + 64;
	// blr 
	return;
}

// alvo 0x82CFE044: dentro de sub_82CFE010 (TU269), copia desde 0x82CFE044
__attribute__((alias("__imp__sub_82CFE044"))) PPC_WEAK_FUNC(sub_82CFE044);
PPC_FUNC_IMPL(__imp__sub_82CFE044) {
	PPC_FUNC_PROLOGUE();
	// mr r3,r4
	ctx.r3.u64 = ctx.r4.u64;
	// blr 
	return;
}

// alvo 0x82CFE074: dentro de sub_82CFE070 (TU269), copia desde 0x82CFE074
__attribute__((alias("__imp__sub_82CFE074"))) PPC_WEAK_FUNC(sub_82CFE074);
PPC_FUNC_IMPL(__imp__sub_82CFE074) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

// alvo 0x82CFEA88: dentro de sub_82CFEA60 (TU270), copia desde 0x82CFEA88
__attribute__((alias("__imp__sub_82CFEA88"))) PPC_WEAK_FUNC(sub_82CFEA88);
PPC_FUNC_IMPL(__imp__sub_82CFEA88) {
	PPC_FUNC_PROLOGUE();
	// li r3,2
	ctx.r3.s64 = 2;
	// blr 
	return;
}

// alvo 0x82D0E9DC: dentro de sub_82D0E968 (TU271), copia desde 0x82D0E9DC
__attribute__((alias("__imp__sub_82D0E9DC"))) PPC_WEAK_FUNC(sub_82D0E9DC);
PPC_FUNC_IMPL(__imp__sub_82D0E9DC) {
	PPC_FUNC_PROLOGUE();
	// lwz r10,0(r4)
	ctx.r10.u64 = PPC_LOAD_U32(ctx.r4.u32 + 0);
	// lis r11,-31956
	ctx.r11.s64 = -2094268416;
	// addi r11,r11,-2016
	ctx.r11.s64 = ctx.r11.s64 + -2016;
	// rlwinm r9,r10,31,1,31
	ctx.r9.u64 = __builtin_rotateleft64(ctx.r10.u32 | (ctx.r10.u64 << 32), 31) & 0x7FFFFFFF;
	// addi r3,r11,192
	ctx.r3.s64 = ctx.r11.s64 + 192;
	// stw r9,0(r4)
	PPC_STORE_U32(ctx.r4.u32 + 0, ctx.r9.u32);
	// blr 
	return;
}

// alvo 0x82D578CC: dentro de sub_82D57888 (TU279), copia desde 0x82D578CC
__attribute__((alias("__imp__sub_82D578CC"))) PPC_WEAK_FUNC(sub_82D578CC);
PPC_FUNC_IMPL(__imp__sub_82D578CC) {
	PPC_FUNC_PROLOGUE();
	// lis r10,-32256
	ctx.r10.s64 = -2113929216;
	// li r3,0
	ctx.r3.s64 = 0;
	// addi r9,r10,4584
	ctx.r9.s64 = ctx.r10.s64 + 4584;
	// stw r9,0(r11)
	PPC_STORE_U32(ctx.r11.u32 + 0, ctx.r9.u32);
	// blr 
	return;
}

// alvo 0x82DD8C8C: dentro de sub_82DD8C64 (TU294), copia desde 0x82DD8C8C
__attribute__((alias("__imp__sub_82DD8C8C"))) PPC_WEAK_FUNC(sub_82DD8C8C);
PPC_FUNC_IMPL(__imp__sub_82DD8C8C) {
	PPC_FUNC_PROLOGUE();
	// li r11,247
	ctx.r11.s64 = 247;
	// li r3,1
	ctx.r3.s64 = 1;
	// stw r11,0(r5)
	PPC_STORE_U32(ctx.r5.u32 + 0, ctx.r11.u32);
	// blr 
	return;
}

// alvo 0x82DD8D08: dentro de sub_82DD8CFC (TU294), copia desde 0x82DD8D08
__attribute__((alias("__imp__sub_82DD8D08"))) PPC_WEAK_FUNC(sub_82DD8D08);
PPC_FUNC_IMPL(__imp__sub_82DD8D08) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

// alvo 0x82E11C34: dentro de sub_82E11C0C (TU302), copia desde 0x82E11C34
__attribute__((alias("__imp__sub_82E11C34"))) PPC_WEAK_FUNC(sub_82E11C34);
PPC_FUNC_IMPL(__imp__sub_82E11C34) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,0(r5)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r5.u32 + 0);
	// stw r11,4(r3)
	PPC_STORE_U32(ctx.r3.u32 + 4, ctx.r11.u32);
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

// alvo 0x82E11C5C: dentro de sub_82E11C54 (TU302), copia desde 0x82E11C5C
__attribute__((alias("__imp__sub_82E11C5C"))) PPC_WEAK_FUNC(sub_82E11C5C);
PPC_FUNC_IMPL(__imp__sub_82E11C5C) {
	PPC_FUNC_PROLOGUE();
	// lwz r11,0(r5)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r5.u32 + 0);
	// stw r11,16(r3)
	PPC_STORE_U32(ctx.r3.u32 + 16, ctx.r11.u32);
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

// alvo 0x82E11CA4: dentro de sub_82E11C9C (TU302), copia desde 0x82E11CA4
__attribute__((alias("__imp__sub_82E11CA4"))) PPC_WEAK_FUNC(sub_82E11CA4);
PPC_FUNC_IMPL(__imp__sub_82E11CA4) {
	PPC_FUNC_PROLOGUE();
	// li r3,1
	ctx.r3.s64 = 1;
	// blr 
	return;
}

// alvo 0x82E8ABD4: dentro de sub_82E8AB90 (TU320), copia desde 0x82E8ABD4
__attribute__((alias("__imp__sub_82E8ABD4"))) PPC_WEAK_FUNC(sub_82E8ABD4);
PPC_FUNC_IMPL(__imp__sub_82E8ABD4) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// rlwinm r8,r11,2,0,29
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r11.u32 | (ctx.r11.u64 << 32), 2) & 0xFFFFFFFC;
	// lfs f0,0(r5)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r5.u32 + 0);
	ctx.f0.f64 = double(temp.f32);
	// add r7,r11,r10
	ctx.r7.u64 = ctx.r11.u64 + ctx.r10.u64;
	// fctiwz f13,f0
	ctx.f13.s64 = (ctx.f0.f64 > double(INT_MAX)) ? INT_MAX : simde_mm_cvttsd_si32(simde_mm_load_sd(&ctx.f0.f64));
	// add r6,r11,r8
	ctx.r6.u64 = ctx.r11.u64 + ctx.r8.u64;
	// li r5,4
	ctx.r5.s64 = 4;
	// rlwinm r11,r6,2,0,29
	ctx.r11.u64 = __builtin_rotateleft64(ctx.r6.u32 | (ctx.r6.u64 << 32), 2) & 0xFFFFFFFC;
	// add r4,r11,r10
	ctx.r4.u64 = ctx.r11.u64 + ctx.r10.u64;
	// stfiwx f13,r4,r5
	PPC_STORE_U32(ctx.r4.u32 + ctx.r5.u32, ctx.f13.u32);
	// stb r9,72(r7)
	PPC_STORE_U8(ctx.r7.u32 + 72, ctx.r9.u8);
	// blr 
	return;
}

// alvo 0x82EA8968: dentro de sub_82EA88FC (TU322), copia desde 0x82EA8968
__attribute__((alias("__imp__sub_82EA8968"))) PPC_WEAK_FUNC(sub_82EA8968);
PPC_FUNC_IMPL(__imp__sub_82EA8968) {
	PPC_FUNC_PROLOGUE();
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}

// alvo 0x82EA899C: dentro de sub_82EA8998 (TU322), copia desde 0x82EA899C
__attribute__((alias("__imp__sub_82EA899C"))) PPC_WEAK_FUNC(sub_82EA899C);
PPC_FUNC_IMPL(__imp__sub_82EA899C) {
	PPC_FUNC_PROLOGUE();
	// blr 
	return;
}

// alvo 0x82EA9AA4: dentro de sub_82EA9A58 (TU322), copia desde 0x82EA9AA4
__attribute__((alias("__imp__sub_82EA9AA4"))) PPC_WEAK_FUNC(sub_82EA9AA4);
PPC_FUNC_IMPL(__imp__sub_82EA9AA4) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// li r9,0
	ctx.r9.s64 = 0;
loc_82EA9AA8:
	// clrlwi r11,r9,24
	ctx.r11.u64 = ctx.r9.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82ea9ac8
	if (!ctx.cr6.eq) goto loc_82EA9AC8;
	// lwz r11,4(r5)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r5.u32 + 4);
	// li r10,3
	ctx.r10.s64 = 3;
	// clrlwi r9,r11,18
	ctx.r9.u64 = ctx.r11.u32 & 0x3FFF;
	// ori r8,r9,49152
	ctx.r8.u64 = ctx.r9.u64 | 49152;
	// stw r8,4(r5)
	PPC_STORE_U32(ctx.r5.u32 + 4, ctx.r8.u32);
loc_82EA9AC8:
	// li r11,0
	ctx.r11.s64 = 0;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82ea9ae8
	if (ctx.cr6.eq) goto loc_82EA9AE8;
loc_82EA9AD4:
	// addi r9,r10,-1
	ctx.r9.s64 = ctx.r10.s64 + -1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// and r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 & ctx.r10.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82ea9ad4
	if (!ctx.cr6.eq) goto loc_82EA9AD4;
loc_82EA9AE8:
	// stw r11,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// lis r10,-32237
	ctx.r10.s64 = -2112684032;
	// lis r7,-32256
	ctx.r7.s64 = -2113929216;
	// lfs f13,-19856(r10)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + -19856);
	ctx.f13.f64 = double(temp.f32);
	// lfs f0,9840(r7)
	temp.u32 = PPC_LOAD_U32(ctx.r7.u32 + 9840);
	ctx.f0.f64 = double(temp.f32);
	// lwz r9,4(r5)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r5.u32 + 4);
	// rlwimi r9,r11,5,24,26
	ctx.r9.u64 = (__builtin_rotateleft32(ctx.r11.u32, 5) & 0xE0) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFF1F);
	// rlwinm r8,r9,0,29,26
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFFFFFFE7;
	// stw r8,4(r5)
	PPC_STORE_U32(ctx.r5.u32 + 4, ctx.r8.u32);
	// lwz r5,172(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 172);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// cmplwi cr6,r11,1
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 1, ctx.xer);
	// std r5,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r5.u64);
	// lfd f12,-16(r1)
	ctx.f12.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f11,f12
	ctx.f11.f64 = double(ctx.f12.s64);
	// frsp f10,f11
	ctx.f10.f64 = double(float(ctx.f11.f64));
	// fdivs f9,f13,f10
	ctx.f9.f64 = double(float(ctx.f13.f64 / ctx.f10.f64));
	// fsubs f8,f0,f9
	ctx.f8.f64 = double(float(ctx.f0.f64 - ctx.f9.f64));
	// stfs f8,96(r3)
	temp.f32 = float(ctx.f8.f64);
	PPC_STORE_U32(ctx.r3.u32 + 96, temp.u32);
	// beq cr6,0x82ea9b58
	if (ctx.cr6.eq) goto loc_82EA9B58;
	// cmplwi cr6,r11,2
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 2, ctx.xer);
	// beq cr6,0x82ea9b50
	if (ctx.cr6.eq) goto loc_82EA9B50;
	// cmplwi cr6,r11,4
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 4, ctx.xer);
	// bne cr6,0x82ea9b60
	if (!ctx.cr6.eq) goto loc_82EA9B60;
	// li r11,176
	ctx.r11.s64 = 176;
	// b 0x82ea9b5c
	goto loc_82EA9B5C;
loc_82EA9B50:
	// li r11,144
	ctx.r11.s64 = 144;
	// b 0x82ea9b5c
	goto loc_82EA9B5C;
loc_82EA9B58:
	// li r11,112
	ctx.r11.s64 = 112;
loc_82EA9B5C:
	// sth r11,180(r3)
	PPC_STORE_U16(ctx.r3.u32 + 180, ctx.r11.u16);
loc_82EA9B60:
	// lis r11,3
	ctx.r11.s64 = 196608;
	// lwz r9,80(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// lis r8,38
	ctx.r8.s64 = 2490368;
	// lfs f12,60(r4)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 60);
	ctx.f12.f64 = double(temp.f32);
	// ori r10,r11,17405
	ctx.r10.u64 = ctx.r11.u64 | 17405;
	// ori r11,r8,40643
	ctx.r11.u64 = ctx.r8.u64 | 40643;
	// mullw r7,r9,r10
	ctx.r7.s64 = int64_t(ctx.r9.s32) * int64_t(ctx.r10.s32);
	// add r6,r7,r11
	ctx.r6.u64 = ctx.r7.u64 + ctx.r11.u64;
	// lis r5,-32242
	ctx.r5.s64 = -2113011712;
	// clrldi r9,r6,32
	ctx.r9.u64 = ctx.r6.u64 & 0xFFFFFFFF;
	// stw r6,80(r3)
	PPC_STORE_U32(ctx.r3.u32 + 80, ctx.r6.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// std r9,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r9.u64);
	// lfd f11,-16(r1)
	ctx.f11.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f10,f11
	ctx.f10.f64 = double(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = double(float(ctx.f10.f64));
	// lfs f13,8012(r5)
	temp.u32 = PPC_LOAD_U32(ctx.r5.u32 + 8012);
	ctx.f13.f64 = double(temp.f32);
	// fmsubs f8,f9,f13,f0
	ctx.f8.f64 = double(float(ctx.f9.f64 * ctx.f13.f64 - ctx.f0.f64));
	// fmuls f7,f8,f12
	ctx.f7.f64 = double(float(ctx.f8.f64 * ctx.f12.f64));
	// stfs f7,64(r3)
	temp.f32 = float(ctx.f7.f64);
	PPC_STORE_U32(ctx.r3.u32 + 64, temp.u32);
	// lwz r7,80(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mullw r6,r7,r10
	ctx.r6.s64 = int64_t(ctx.r7.s32) * int64_t(ctx.r10.s32);
	// lfs f6,64(r4)
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 64);
	ctx.f6.f64 = double(temp.f32);
	// add r5,r6,r11
	ctx.r5.u64 = ctx.r6.u64 + ctx.r11.u64;
	// clrldi r9,r5,32
	ctx.r9.u64 = ctx.r5.u64 & 0xFFFFFFFF;
	// stw r5,80(r3)
	PPC_STORE_U32(ctx.r3.u32 + 80, ctx.r5.u32);
	// std r9,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r9.u64);
	// lfd f5,-16(r1)
	ctx.f5.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f4,f5
	ctx.f4.f64 = double(ctx.f5.s64);
	// frsp f3,f4
	ctx.f3.f64 = double(float(ctx.f4.f64));
	// fmsubs f2,f3,f13,f0
	ctx.f2.f64 = double(float(ctx.f3.f64 * ctx.f13.f64 - ctx.f0.f64));
	// fmuls f1,f2,f6
	ctx.f1.f64 = double(float(ctx.f2.f64 * ctx.f6.f64));
	// stfs f1,68(r3)
	temp.f32 = float(ctx.f1.f64);
	PPC_STORE_U32(ctx.r3.u32 + 68, temp.u32);
	// lwz r7,80(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mullw r6,r7,r10
	ctx.r6.s64 = int64_t(ctx.r7.s32) * int64_t(ctx.r10.s32);
	// lfs f12,68(r4)
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 68);
	ctx.f12.f64 = double(temp.f32);
	// add r5,r6,r11
	ctx.r5.u64 = ctx.r6.u64 + ctx.r11.u64;
	// clrldi r9,r5,32
	ctx.r9.u64 = ctx.r5.u64 & 0xFFFFFFFF;
	// stw r5,80(r3)
	PPC_STORE_U32(ctx.r3.u32 + 80, ctx.r5.u32);
	// std r9,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r9.u64);
	// lfd f11,-16(r1)
	ctx.f11.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f10,f11
	ctx.f10.f64 = double(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = double(float(ctx.f10.f64));
	// fmsubs f8,f9,f13,f0
	ctx.f8.f64 = double(float(ctx.f9.f64 * ctx.f13.f64 - ctx.f0.f64));
	// fmuls f7,f8,f12
	ctx.f7.f64 = double(float(ctx.f8.f64 * ctx.f12.f64));
	// stfs f7,72(r3)
	temp.f32 = float(ctx.f7.f64);
	PPC_STORE_U32(ctx.r3.u32 + 72, temp.u32);
	// lwz r7,80(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mullw r6,r7,r10
	ctx.r6.s64 = int64_t(ctx.r7.s32) * int64_t(ctx.r10.s32);
	// lfs f6,72(r4)
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 72);
	ctx.f6.f64 = double(temp.f32);
	// add r5,r6,r11
	ctx.r5.u64 = ctx.r6.u64 + ctx.r11.u64;
	// clrldi r4,r5,32
	ctx.r4.u64 = ctx.r5.u64 & 0xFFFFFFFF;
	// stw r5,80(r3)
	PPC_STORE_U32(ctx.r3.u32 + 80, ctx.r5.u32);
	// std r4,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r4.u64);
	// lfd f5,-16(r1)
	ctx.f5.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f4,f5
	ctx.f4.f64 = double(ctx.f5.s64);
	// frsp f3,f4
	ctx.f3.f64 = double(float(ctx.f4.f64));
	// fmsubs f2,f3,f13,f0
	ctx.f2.f64 = double(float(ctx.f3.f64 * ctx.f13.f64 - ctx.f0.f64));
	// fmuls f1,f2,f6
	ctx.f1.f64 = double(float(ctx.f2.f64 * ctx.f6.f64));
	// stfs f1,76(r3)
	temp.f32 = float(ctx.f1.f64);
	PPC_STORE_U32(ctx.r3.u32 + 76, temp.u32);
	// stb r8,182(r3)
	PPC_STORE_U8(ctx.r3.u32 + 182, ctx.r8.u8);
	// blr 
	return;
}

// alvo 0x82EA9AA8: dentro de sub_82EA9A58 (TU322), copia desde 0x82EA9AA8
__attribute__((alias("__imp__sub_82EA9AA8"))) PPC_WEAK_FUNC(sub_82EA9AA8);
PPC_FUNC_IMPL(__imp__sub_82EA9AA8) {
	PPC_FUNC_PROLOGUE();
	PPCRegister temp{};
	// clrlwi r11,r9,24
	ctx.r11.u64 = ctx.r9.u32 & 0xFF;
	// cmplwi cr6,r11,0
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 0, ctx.xer);
	// bne cr6,0x82ea9ac8
	if (!ctx.cr6.eq) goto loc_82EA9AC8;
	// lwz r11,4(r5)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r5.u32 + 4);
	// li r10,3
	ctx.r10.s64 = 3;
	// clrlwi r9,r11,18
	ctx.r9.u64 = ctx.r11.u32 & 0x3FFF;
	// ori r8,r9,49152
	ctx.r8.u64 = ctx.r9.u64 | 49152;
	// stw r8,4(r5)
	PPC_STORE_U32(ctx.r5.u32 + 4, ctx.r8.u32);
loc_82EA9AC8:
	// li r11,0
	ctx.r11.s64 = 0;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// beq cr6,0x82ea9ae8
	if (ctx.cr6.eq) goto loc_82EA9AE8;
loc_82EA9AD4:
	// addi r9,r10,-1
	ctx.r9.s64 = ctx.r10.s64 + -1;
	// addi r11,r11,1
	ctx.r11.s64 = ctx.r11.s64 + 1;
	// and r10,r9,r10
	ctx.r10.u64 = ctx.r9.u64 & ctx.r10.u64;
	// cmplwi cr6,r10,0
	ctx.cr6.compare<uint32_t>(ctx.r10.u32, 0, ctx.xer);
	// bne cr6,0x82ea9ad4
	if (!ctx.cr6.eq) goto loc_82EA9AD4;
loc_82EA9AE8:
	// stw r11,0(r3)
	PPC_STORE_U32(ctx.r3.u32 + 0, ctx.r11.u32);
	// lis r10,-32237
	ctx.r10.s64 = -2112684032;
	// lis r7,-32256
	ctx.r7.s64 = -2113929216;
	// lfs f13,-19856(r10)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r10.u32 + -19856);
	ctx.f13.f64 = double(temp.f32);
	// lfs f0,9840(r7)
	temp.u32 = PPC_LOAD_U32(ctx.r7.u32 + 9840);
	ctx.f0.f64 = double(temp.f32);
	// lwz r9,4(r5)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r5.u32 + 4);
	// rlwimi r9,r11,5,24,26
	ctx.r9.u64 = (__builtin_rotateleft32(ctx.r11.u32, 5) & 0xE0) | (ctx.r9.u64 & 0xFFFFFFFFFFFFFF1F);
	// rlwinm r8,r9,0,29,26
	ctx.r8.u64 = __builtin_rotateleft64(ctx.r9.u32 | (ctx.r9.u64 << 32), 0) & 0xFFFFFFFFFFFFFFE7;
	// stw r8,4(r5)
	PPC_STORE_U32(ctx.r5.u32 + 4, ctx.r8.u32);
	// lwz r5,172(r3)
	ctx.r5.u64 = PPC_LOAD_U32(ctx.r3.u32 + 172);
	// lwz r11,0(r3)
	ctx.r11.u64 = PPC_LOAD_U32(ctx.r3.u32 + 0);
	// cmplwi cr6,r11,1
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 1, ctx.xer);
	// std r5,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r5.u64);
	// lfd f12,-16(r1)
	ctx.f12.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f11,f12
	ctx.f11.f64 = double(ctx.f12.s64);
	// frsp f10,f11
	ctx.f10.f64 = double(float(ctx.f11.f64));
	// fdivs f9,f13,f10
	ctx.f9.f64 = double(float(ctx.f13.f64 / ctx.f10.f64));
	// fsubs f8,f0,f9
	ctx.f8.f64 = double(float(ctx.f0.f64 - ctx.f9.f64));
	// stfs f8,96(r3)
	temp.f32 = float(ctx.f8.f64);
	PPC_STORE_U32(ctx.r3.u32 + 96, temp.u32);
	// beq cr6,0x82ea9b58
	if (ctx.cr6.eq) goto loc_82EA9B58;
	// cmplwi cr6,r11,2
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 2, ctx.xer);
	// beq cr6,0x82ea9b50
	if (ctx.cr6.eq) goto loc_82EA9B50;
	// cmplwi cr6,r11,4
	ctx.cr6.compare<uint32_t>(ctx.r11.u32, 4, ctx.xer);
	// bne cr6,0x82ea9b60
	if (!ctx.cr6.eq) goto loc_82EA9B60;
	// li r11,176
	ctx.r11.s64 = 176;
	// b 0x82ea9b5c
	goto loc_82EA9B5C;
loc_82EA9B50:
	// li r11,144
	ctx.r11.s64 = 144;
	// b 0x82ea9b5c
	goto loc_82EA9B5C;
loc_82EA9B58:
	// li r11,112
	ctx.r11.s64 = 112;
loc_82EA9B5C:
	// sth r11,180(r3)
	PPC_STORE_U16(ctx.r3.u32 + 180, ctx.r11.u16);
loc_82EA9B60:
	// lis r11,3
	ctx.r11.s64 = 196608;
	// lwz r9,80(r3)
	ctx.r9.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// lis r8,38
	ctx.r8.s64 = 2490368;
	// lfs f12,60(r4)
	ctx.fpscr.disableFlushMode();
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 60);
	ctx.f12.f64 = double(temp.f32);
	// ori r10,r11,17405
	ctx.r10.u64 = ctx.r11.u64 | 17405;
	// ori r11,r8,40643
	ctx.r11.u64 = ctx.r8.u64 | 40643;
	// mullw r7,r9,r10
	ctx.r7.s64 = int64_t(ctx.r9.s32) * int64_t(ctx.r10.s32);
	// add r6,r7,r11
	ctx.r6.u64 = ctx.r7.u64 + ctx.r11.u64;
	// lis r5,-32242
	ctx.r5.s64 = -2113011712;
	// clrldi r9,r6,32
	ctx.r9.u64 = ctx.r6.u64 & 0xFFFFFFFF;
	// stw r6,80(r3)
	PPC_STORE_U32(ctx.r3.u32 + 80, ctx.r6.u32);
	// li r8,1
	ctx.r8.s64 = 1;
	// std r9,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r9.u64);
	// lfd f11,-16(r1)
	ctx.f11.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f10,f11
	ctx.f10.f64 = double(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = double(float(ctx.f10.f64));
	// lfs f13,8012(r5)
	temp.u32 = PPC_LOAD_U32(ctx.r5.u32 + 8012);
	ctx.f13.f64 = double(temp.f32);
	// fmsubs f8,f9,f13,f0
	ctx.f8.f64 = double(float(ctx.f9.f64 * ctx.f13.f64 - ctx.f0.f64));
	// fmuls f7,f8,f12
	ctx.f7.f64 = double(float(ctx.f8.f64 * ctx.f12.f64));
	// stfs f7,64(r3)
	temp.f32 = float(ctx.f7.f64);
	PPC_STORE_U32(ctx.r3.u32 + 64, temp.u32);
	// lwz r7,80(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mullw r6,r7,r10
	ctx.r6.s64 = int64_t(ctx.r7.s32) * int64_t(ctx.r10.s32);
	// lfs f6,64(r4)
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 64);
	ctx.f6.f64 = double(temp.f32);
	// add r5,r6,r11
	ctx.r5.u64 = ctx.r6.u64 + ctx.r11.u64;
	// clrldi r9,r5,32
	ctx.r9.u64 = ctx.r5.u64 & 0xFFFFFFFF;
	// stw r5,80(r3)
	PPC_STORE_U32(ctx.r3.u32 + 80, ctx.r5.u32);
	// std r9,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r9.u64);
	// lfd f5,-16(r1)
	ctx.f5.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f4,f5
	ctx.f4.f64 = double(ctx.f5.s64);
	// frsp f3,f4
	ctx.f3.f64 = double(float(ctx.f4.f64));
	// fmsubs f2,f3,f13,f0
	ctx.f2.f64 = double(float(ctx.f3.f64 * ctx.f13.f64 - ctx.f0.f64));
	// fmuls f1,f2,f6
	ctx.f1.f64 = double(float(ctx.f2.f64 * ctx.f6.f64));
	// stfs f1,68(r3)
	temp.f32 = float(ctx.f1.f64);
	PPC_STORE_U32(ctx.r3.u32 + 68, temp.u32);
	// lwz r7,80(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mullw r6,r7,r10
	ctx.r6.s64 = int64_t(ctx.r7.s32) * int64_t(ctx.r10.s32);
	// lfs f12,68(r4)
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 68);
	ctx.f12.f64 = double(temp.f32);
	// add r5,r6,r11
	ctx.r5.u64 = ctx.r6.u64 + ctx.r11.u64;
	// clrldi r9,r5,32
	ctx.r9.u64 = ctx.r5.u64 & 0xFFFFFFFF;
	// stw r5,80(r3)
	PPC_STORE_U32(ctx.r3.u32 + 80, ctx.r5.u32);
	// std r9,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r9.u64);
	// lfd f11,-16(r1)
	ctx.f11.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f10,f11
	ctx.f10.f64 = double(ctx.f11.s64);
	// frsp f9,f10
	ctx.f9.f64 = double(float(ctx.f10.f64));
	// fmsubs f8,f9,f13,f0
	ctx.f8.f64 = double(float(ctx.f9.f64 * ctx.f13.f64 - ctx.f0.f64));
	// fmuls f7,f8,f12
	ctx.f7.f64 = double(float(ctx.f8.f64 * ctx.f12.f64));
	// stfs f7,72(r3)
	temp.f32 = float(ctx.f7.f64);
	PPC_STORE_U32(ctx.r3.u32 + 72, temp.u32);
	// lwz r7,80(r3)
	ctx.r7.u64 = PPC_LOAD_U32(ctx.r3.u32 + 80);
	// mullw r6,r7,r10
	ctx.r6.s64 = int64_t(ctx.r7.s32) * int64_t(ctx.r10.s32);
	// lfs f6,72(r4)
	temp.u32 = PPC_LOAD_U32(ctx.r4.u32 + 72);
	ctx.f6.f64 = double(temp.f32);
	// add r5,r6,r11
	ctx.r5.u64 = ctx.r6.u64 + ctx.r11.u64;
	// clrldi r4,r5,32
	ctx.r4.u64 = ctx.r5.u64 & 0xFFFFFFFF;
	// stw r5,80(r3)
	PPC_STORE_U32(ctx.r3.u32 + 80, ctx.r5.u32);
	// std r4,-16(r1)
	PPC_STORE_U64(ctx.r1.u32 + -16, ctx.r4.u64);
	// lfd f5,-16(r1)
	ctx.f5.u64 = PPC_LOAD_U64(ctx.r1.u32 + -16);
	// fcfid f4,f5
	ctx.f4.f64 = double(ctx.f5.s64);
	// frsp f3,f4
	ctx.f3.f64 = double(float(ctx.f4.f64));
	// fmsubs f2,f3,f13,f0
	ctx.f2.f64 = double(float(ctx.f3.f64 * ctx.f13.f64 - ctx.f0.f64));
	// fmuls f1,f2,f6
	ctx.f1.f64 = double(float(ctx.f2.f64 * ctx.f6.f64));
	// stfs f1,76(r3)
	temp.f32 = float(ctx.f1.f64);
	PPC_STORE_U32(ctx.r3.u32 + 76, temp.u32);
	// stb r8,182(r3)
	PPC_STORE_U8(ctx.r3.u32 + 182, ctx.r8.u8);
	// blr 
	return;
}

// alvo 0x830D8C38: dentro de sub_830D8C08 (TU354), copia desde 0x830D8C38
__attribute__((alias("__imp__sub_830D8C38"))) PPC_WEAK_FUNC(sub_830D8C38);
PPC_FUNC_IMPL(__imp__sub_830D8C38) {
	PPC_FUNC_PROLOGUE();
	// li r11,16000
	ctx.r11.s64 = 16000;
loc_830D8C3C:
	// stw r11,0(r5)
	PPC_STORE_U32(ctx.r5.u32 + 0, ctx.r11.u32);
	// li r3,0
	ctx.r3.s64 = 0;
	// blr 
	return;
}
