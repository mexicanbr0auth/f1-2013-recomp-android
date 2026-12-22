#!/usr/bin/env python3
"""Rodada 22 integrador: gera overrides das TUs efetivas que contem
vcmpbfp128 emitido como __builtin_debugtrap() (7 sites: TU83 1,
TU150 1, TU169 1, TU205 4). Semantica provada em
round22/fixes/ppc_vcmpbfp128.h (AltiVec PEM vcmpbfp).

Base de cada TU = fonte efetiva pre-vcmpbfp: GEN (83/169),
round8 rodada9 (150) e o override rodada22 vupkd3d128 (205, que ja
inclui ppc_vupkd3d128.h; este gerador empilha por cima dele).
Saida: round22/fixes/ppc_recomp.<i>.rodada22-vcmpbfp128-fix.cpp,
registrada em build/build.py OVERRIDE_SRC (205 substitui a entrada
vupkd3d128, conteudo preservado). Idempotente: parte da base.
"""
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GEN = Path(os.environ.get("F1_GENERATED_DIR", ROOT / "generated"))
OUT = ROOT / "round22/fixes"

BASE = {
    83: None,
    150: "round8/fixes/ppc_recomp.150.rodada9-jumptable-fix.cpp",
    169: None,
    205: "round22/fixes/ppc_recomp.205.rodada22-vupkd3d128-fix.cpp",
}
EXPECTED = {83: 1, 150: 1, 169: 1, 205: 4}
PAT = re.compile(r"(// vcmpbfp128 (v\d+),(v\d+),(v\d+)\n)\t__builtin_debugtrap\(\);")


def main() -> int:
    total = 0
    for tu, base_rel in sorted(BASE.items()):
        base = (ROOT / base_rel) if base_rel else GEN / f"ppc_recomp.{tu}.cpp"
        text = base.read_text()
        text, n = PAT.subn(r"\1\tf1_r22_vcmpbfp128(ctx.\2, ctx.\3, ctx.\4);", text)
        if n != EXPECTED[tu]:
            print(f"ERRO TU{tu}: {n} sites != esperado {EXPECTED[tu]} (base {base})")
            return 1
        total += n
        if "vcmpbfp128" in text and "__builtin_debugtrap" in text:
            leftover = re.findall(r"// vcmpbfp128[^\n]*\n\t__builtin_debugtrap", text)
            if leftover:
                print(f"ERRO TU{tu}: traps vcmpbfp restantes {leftover}")
                return 1
        lines = text.splitlines(keepends=True)
        inc = [k for k, l in enumerate(lines[:10])
               if l.startswith('#include "ppc_recomp_shared.h"')]
        assert inc, lines[:3]
        lines.insert(inc[0] + 1,
                     '#include "ppc_vcmpbfp128.h"  // rodada22 integrador\n')
        out = OUT / f"ppc_recomp.{tu}.rodada22-vcmpbfp128-fix.cpp"
        out.write_text("".join(lines))
        print(f"TU{tu}: vcmpbfp={n} base={base_rel or 'GEN'} -> {out.name}")
    print(f"OK total {total} sites em {len(BASE)} TUs")
    return 0


if __name__ == "__main__":
    sys.exit(main())
