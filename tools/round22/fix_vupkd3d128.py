#!/usr/bin/env python3
"""Rodada 22 frente A: gera overrides das TUs efetivas que contem
vupkd3d128 FLOAT16_4 (imm 20) / FLOAT16_2 (imm 12) e os 4 sites de
vpkd3d128 FLOAT16_2 (3,1,3) emitidos como __builtin_debugtrap().

Base de cada TU = fonte efetiva pre-rodada22 (GEN ou override
round8/round10). Saida: round22/fixes/ppc_recomp.<i>.rodada22-
vupkd3d128-fix.cpp, registrada em build/build.py OVERRIDE_SRC.
Idempotente: sempre parte da base, nunca da propria saida.
"""
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GEN = Path(os.environ.get("F1_GENERATED_DIR", ROOT / "generated"))
OUT = ROOT / "round22/fixes"

# TU -> base (None = GEN). Censo rodada22 sobre fontes efetivas
# (trap ate 2 linhas apos o comentario; fpscr pode intervir):
# vupk imm20: 83 sites, imm12: 2 sites, vpk 3,1,3: 4 sites.
BASE = {
    93: "round8/fixes/ppc_recomp.93.rodada9-jumptable-fix.cpp",
    151: None,
    156: "round8/fixes/ppc_recomp.156.rodada9-jumptable-fix.cpp",
    157: None,
    158: "round8/fixes/ppc_recomp.158.rodada9-jumptable-fix.cpp",
    160: None,
    170: None,
    177: "round8/fixes/ppc_recomp.177.rodada9-jumptable-fix.cpp",
    191: "round8/fixes/ppc_recomp.191.rodada9-jumptable-fix.cpp",
    205: "round8/fixes/ppc_recomp.205.rodada9-jumptable-fix.cpp",
    212: None,
    213: None,
    214: None,
    228: "round8/fixes/ppc_recomp.228.v199-jumptable-fix.cpp",
    231: "round8/fixes/ppc_recomp.231.rodada9-jumptable-fix.cpp",
    234: None,
    270: "round10/fixes/ppc_recomp.270.rodada10-jumptable-fix.cpp",
    271: "round8/fixes/ppc_recomp.271.rodada9-jumptable-fix.cpp",
}

PATTERNS = [
    (re.compile(r"(// vupkd3d128 (v\d+),(v\d+),20\n)\t__builtin_debugtrap\(\);"),
     r"\1\tf1_r22_vupkd3d128_float16_4(ctx.\2, ctx.\3);"),
    (re.compile(r"(// vupkd3d128 (v\d+),(v\d+),12\n)\t__builtin_debugtrap\(\);"),
     r"\1\tf1_r22_vupkd3d128_float16_2(ctx.\2, ctx.\3);"),
    # vpk pode ter linha de fpscr entre o comentario e o trap
    (re.compile(r"(// vpkd3d128 (v\d+),(v\d+),3,1,3\n"
                r"(?:\tctx\.fpscr\.\w+\(\);\n)?)"
                r"\t__builtin_debugtrap\(\);"),
     r"\1\tf1_r22_vpkd3d128_float16_2_chunk3(ctx.\2, ctx.\3);"),
]

EXPECTED = {"vupk20": 83, "vupk12": 2, "vpk3": 4}


def main() -> int:
    totals = [0, 0, 0]
    for tu, base_rel in sorted(BASE.items()):
        base = (ROOT / base_rel) if base_rel else GEN / f"ppc_recomp.{tu}.cpp"
        text = base.read_text()
        counts = []
        for idx, (pat, repl) in enumerate(PATTERNS):
            text, n = pat.subn(repl, text)
            counts.append(n)
            totals[idx] += n
        if not any(counts):
            print(f"ERRO TU{tu}: nenhum site substituido (base {base})")
            return 1
        # nenhum trap de vupk/vpk pode restar nesta TU
        leftover = re.findall(r"// (?:vupkd3d128|vpkd3d128)[^\n]*\n"
                              r"(?:\t[^\n]*\n)?\t__builtin_debugtrap", text)
        if leftover:
            print(f"ERRO TU{tu}: traps restantes {leftover}")
            return 1
        lines = text.splitlines(keepends=True)
        inc = [k for k, l in enumerate(lines[:10])
               if l.startswith('#include "ppc_recomp_shared.h"')]
        assert inc, lines[:3]
        lines.insert(inc[0] + 1,
                     '#include "ppc_vupkd3d128.h"  // rodada22 frente A\n')
        out = OUT / f"ppc_recomp.{tu}.rodada22-vupkd3d128-fix.cpp"
        out.write_text("".join(lines))
        print(f"TU{tu}: vupk20={counts[0]} vupk12={counts[1]} "
              f"vpk3={counts[2]} base={base_rel or 'GEN'} -> {out.name}")
    got = {"vupk20": totals[0], "vupk12": totals[1], "vpk3": totals[2]}
    if got != EXPECTED:
        print(f"ERRO totais {got} != esperado {EXPECTED}")
        return 1
    print(f"OK totais {got} em {len(BASE)} TUs")
    return 0


if __name__ == "__main__":
    sys.exit(main())
