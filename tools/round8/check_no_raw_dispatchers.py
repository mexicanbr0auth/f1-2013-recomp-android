#!/usr/bin/env python3
"""Checker round8: prova 0 dispatchers crus de jump table computada nos
fontes que entram no build (GEN autoritativo + OVERRIDE_SRC + 330, via
build/build.py), usando a mesma assinatura estrutural do gerador
(lbzx/lhzx + add base,offset com linkage de registradores + mtctr + bctr
+ PPC_CALL_INDIRECT_FUNC sem switch/if ctr== entre bctr e chamada).

Site com 0 casos na funcao e base no ppc_func_mapping e isento declarado
(alvos = entradas de funcao mapeadas; indirect ja resolve), listado a
parte. Qualquer outro site cru = FAIL (exit 1).

Tambem confere: 0x82EEFE48 (UNMAPPED do aparelho na v198) e case de um
dispatcher gerado, e todo case de switch ctx.ctr nos fontes tem label
correspondente na mesma funcao.
"""
import re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
from fix_dispatchers import build_sources, find_sites, fmt, mapping_addrs, parse_funcs

TARGET = 0x82EEFE48

def main():
    mapped = mapping_addrs()
    raw, exempt, covered = [], [], 0
    target_case_in = []
    label_errors = []
    for obj, src in build_sources():
        lines = Path(src).read_text(errors="ignore").splitlines()
        for s in find_sites(obj, src, lines, mapped):
            if s["covered"]:
                covered += 1
            elif s["exempt_mapped"]:
                exempt.append(s)
            else:
                raw.append(s)
        # cases de switch ctx.ctr: label existe na funcao? alvo do aparelho?
        for fn in parse_funcs(lines):
            for i in range(fn["start"], fn["end"]):
                m = re.match(r"\s*case 0x([0-9A-Fa-f]{8}): goto loc_([0-9A-Fa-f]{8});", lines[i])
                if not m:
                    continue
                addr = int(m.group(1), 16)
                if addr != int(m.group(2), 16) or addr not in fn["labels"]:
                    label_errors.append((obj, hex(fn["addr"]), lines[i].strip()))
                if addr == TARGET:
                    target_case_in.append((obj, hex(fn["addr"]), Path(src).name))
    print(f"covered={covered} exempt_mapped={len(exempt)} raw={len(raw)}")
    for s in exempt:
        print("EXEMPT-MAPPED", fmt(s))
    for s in raw:
        print("RAW", fmt(s), "src=", Path(s["src"]).name)
    print(f"target 0x{TARGET:08X} case in: {target_case_in}")
    print(f"switch-case label errors: {label_errors[:10]} (total {len(label_errors)})")
    ok = not raw and bool(target_case_in) and not label_errors
    print("PASS 0 raw dispatchers" if ok else "FAIL")
    return 0 if ok else 1

if __name__ == "__main__":
    sys.exit(main())
