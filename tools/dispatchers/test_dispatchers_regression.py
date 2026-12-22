#!/usr/bin/env python3
"""Regressao dos dispatchers manuais: antes/depois do fix v193.

1. Fontes linkados atuais (v192): exatamente 11 labels manuais WRONG,
   todos no objeto 340, nenhum UNVERIFIED/MISSING; dispatchers gerados
   (354-359, jump-tables.toml original) todos OK.
2. Fonte historico 340 v186 (pre-v192): 20 WRONG = 9 do switch
   0x83016058 (auditoria v191) + os mesmos 11.
3. Com fixes/ (v193): 0 WRONG/UNVERIFIED/MISSING em todos os manuais.
4. Fix so move linhas de label: multiset de linhas identico ao v192.
"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_dispatchers as cd

EXPECTED_WRONG_340 = {0x8301BA98, 0x830162A0, 0x83016750, 0x8301B004,
                      0x8301B0C0, 0x8301B574, 0x8301B628, 0x8301B630,
                      0x8301B638, 0x8301B640, 0x8301B648}
OK_VERDICTS = ("OK", "OK-RETURN", "OK-CALL")


def collect(use_fixes=False):
    manual_bad, generated_bad, manual_total = [], [], 0
    for obj in range(403):
        src = cd.linked_source(obj, use_fixes)
        if not src.is_file():
            continue
        raw = src.read_bytes()
        if not (b"ctx.ctr.u32 ==" in raw or b"switch (ctx.ctr.u32)" in raw
                or b"switch (ctx.r" in raw):
            continue
        r = cd.check_object(obj, use_fixes)
        for d in r["dispatchers"]:
            for e in d["entries"]:
                if d["manual"]:
                    manual_total += 1
                    if e["verdict"] not in OK_VERDICTS:
                        manual_bad.append((obj, e["label"], e["verdict"]))
                elif e["verdict"] not in OK_VERDICTS:
                    generated_bad.append((obj, e["label"], e["verdict"]))
    return manual_total, manual_bad, generated_bad


def main():
    total, bad, gen_bad = collect()
    wrong = {lab for _, lab, v in bad if v == "WRONG"}
    print(f"antes (linkados v192): {total} entradas manuais, "
          f"{len(bad)} nao-OK {bad}")
    assert wrong == EXPECTED_WRONG_340 and len(bad) == 11, bad
    assert not gen_bad, gen_bad
    print("gerados 354-359: todos OK")

    cd.SOURCE_OVERRIDE[340] = (cd.AUDIT /
                               "ppc_recomp.340.v186-overlap-ea.cpp")
    r = cd.check_object(340)
    bad186 = [e for d in r["dispatchers"] for e in d["entries"]
              if e["verdict"] not in OK_VERDICTS]
    print(f"historico 340 v186: {len(bad186)} WRONG "
          f"(9 do switch 16058 + 11 restantes)")
    assert len(bad186) == 20 and all(e["verdict"] == "WRONG" for e in bad186)
    del cd.SOURCE_OVERRIDE[340]

    total2, bad2, gen_bad2 = collect(use_fixes=True)
    print(f"depois (fixes v193): {total2} entradas manuais, "
          f"{len(bad2)} nao-OK {bad2}")
    assert not bad2 and not gen_bad2

    orig = cd.linked_source(340).read_text().splitlines()
    fixed = (cd.FIXES / "ppc_recomp.340.v193-jumptable-fix.cpp") \
        .read_text().splitlines()
    assert sorted(orig) == sorted(fixed)
    print("fix 340: multiset de linhas identico ao v192 (so labels movidos)")
    print("PASS: 11/11 errados -> 0; v186 reproduz 20 (9+11)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
