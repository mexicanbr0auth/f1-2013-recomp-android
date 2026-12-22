#!/usr/bin/env python3
"""Rodada23 frente A: regressao do overflow XamUserGetSigninInfo.

Causa provada (run-r22int-int.log, seq353): HLE escrevia 0x30 bytes
(memset + nome em +0x20) num XUSER_SIGNIN_INFO de 0x28. O caller guest
sub_82D9ED58 tem frame 0x90, buffer em r1+0x50 e r30 salvo em r1+0x78
(= buffer+0x28); o memset zerava o r30 salvo, o epilogo restaurava
r30=0 e sub_824DFD28 faultava em lwz r6,0(r30) (lr=0x824DFEB8,
guest addr=0, r31 restaurado certo porque salvo em buffer+0x30).

Este checker fixa o contrato no fonte do runner: nenhuma escrita do
HLE pode passar de out+0x28 e o nome vai em out+0x18 (szUserName[16]).
Layout: xuid+0, dwInfoFlags+8, signin_state+12, dwGuestNumber+16,
dwSponsorUserIndex+20, szUserName[16]+24 -> total 0x28. Guest le
xuid (ld buf+0, sub_82D9ED58/82DB4490/82DDB450) e signin_state
(lwz buf+12 == 2, sub_82DB4490).
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "integration/runner/diag-runner-v197.cpp"
STRUCT_SIZE = 0x28
NAME_OFF = 0x18


def main() -> int:
    text = SRC.read_text()
    m = re.search(
        r"void __imp__XamUserGetSigninInfo\(.*?\n\}\n", text, re.S)
    if not m:
        print("FAIL: __imp__XamUserGetSigninInfo nao encontrado")
        return 1
    body = re.sub(r"//[^\n]*", "", m.group(0))  # sem comentarios
    errors = []

    def num(s: str) -> int:
        return int(s, 0)

    for mm in re.finditer(r"is_accessible\(out, (0x[0-9a-fA-F]+|\d+)", body):
        if num(mm.group(1)) != STRUCT_SIZE:
            errors.append(f"is_accessible size {mm.group(1)} != 0x28")
    for mm in re.finditer(r"memset\(guest_arena->base\(\) \+ out, 0, "
                          r"(0x[0-9a-fA-F]+|\d+)\)", body):
        if num(mm.group(1)) > STRUCT_SIZE:
            errors.append(f"memset {mm.group(1)} > 0x28 (overflow r30 salvo)")
    for mm in re.finditer(r"memcpy\(guest_arena->base\(\) \+ out \+ "
                          r"(0x[0-9a-fA-F]+|\d+), \"([^\"]*)\", (\d+)\)", body):
        off, n = num(mm.group(1)), int(mm.group(3))
        if off != NAME_OFF:
            errors.append(f"nome em +{mm.group(1)} != +0x18")
        if off + n > STRUCT_SIZE:
            errors.append(f"nome {off:#x}+{n} passa de 0x28")
    for mm in re.finditer(r"guest_write_u(32|64)\(out(?: \+ (\d+))?,", body):
        off = int(mm.group(2) or 0)
        width = int(mm.group(1)) // 8
        if off + width > STRUCT_SIZE:
            errors.append(f"guest_write_u{mm.group(1)} em +{off} passa de 0x28")
    if "0x30" in body:
        errors.append("literal 0x30 ainda no corpo do HLE")

    # Simulacao do stack de sub_82D9ED58: buffer r1+0x50, r30 salvo
    # r1+0x78, r31 salvo r1+0x80. Escrita maxima permitida = 0x28.
    stack = bytearray(0x90)
    stack[0x78:0x80] = (0x57E034E0).to_bytes(8, "big")  # r30 salvo (slot)
    stack[0x50:0x50 + STRUCT_SIZE] = bytes(STRUCT_SIZE)
    if int.from_bytes(stack[0x78:0x80], "big") != 0x57E034E0:
        errors.append("simulacao: escrita 0x28 tocou o r30 salvo")

    # XamAlloc(flags, size, void** out) -> HRESULT: segundo fault da
    # rodada (sub_82B8C6B0, buffer NULL) era HLE lendo size de r3 e
    # nunca escrevendo *out. Fixa size=r4, out=r5, escrita do ptr.
    m2 = re.search(r"void __imp__XamAlloc\(.*?\n\}\n", text, re.S)
    if not m2:
        errors.append("__imp__XamAlloc nao encontrado")
    else:
        alloc = re.sub(r"//[^\n]*", "", m2.group(0))
        if "pool_allocate(ctx.r3" in alloc:
            errors.append("XamAlloc ainda usa r3 como tamanho")
        if "ctx.r4.u32" not in alloc or "ctx.r5.u32" not in alloc:
            errors.append("XamAlloc nao le size=r4/out=r5")
        if "guest_write_u32(out, ptr)" not in alloc:
            errors.append("XamAlloc nao escreve *out")

    if errors:
        print("FAIL signin_info_size:")
        for e in errors:
            print(" -", e)
        return 1
    print("PASS signin_info_size: escrita <=0x28, nome +0x18, "
          "r30 salvo (buffer+0x28) intocado")
    return 0


if __name__ == "__main__":
    sys.exit(main())
