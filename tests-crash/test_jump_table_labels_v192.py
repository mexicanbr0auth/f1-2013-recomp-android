#!/usr/bin/env python3
"""Check hand-written jump-table labels in the linked 340 object.

Baseline generated code (case-f1-2013/analysis/generated/ppc_recomp.340.cpp)
has no labels for the switch cases at 0x83016058..0x83016110; PCs below are
reconstructed from the sequential instruction comments anchored by the
pre-existing labels loc_83016070/74, loc_830160C8, loc_830160E4 and
loc_83016120 and by bl return addresses (ctx.lr = pc+4).

The v89 patch (generate_340_table_v89.py) inserted loc_<target> labels and a
goto dispatcher; the v186 object linked into v188-v191 inherits them.
This test reports where each label actually lands.
"""
import re, sys
import os
from pathlib import Path

ROOT = Path(os.environ.get("F1_GENERATED_DIR", Path(__file__).resolve().parents[1] / "generated"))
V186 = ROOT / "ci-workspace/productivity-audit-20261214/ppc_recomp.340.v192-jumptable-fix.cpp"

# target -> (instruction comment at that PC, distinctive following text)
EXPECTED = {
    0x83016058: ("mr r5,r4", "bl 0x83005c18"),
    0x8301606C: ("mr r5,r4", "bl 0x83005b28"),
    0x83016080: ("mr r3,r31", "bl 0x83009858"),
    0x830160A4: ("mr r3,r31", "lwz r5,12(r4)"),
    0x830160C4: ("mr r5,r30", "bl 0x83005fd8"),
    0x830160D4: ("mr r5,r4", "b 0x830160c8"),
    0x830160E0: ("mr r5,r30", "bl 0x830060c8"),
    0x830160F0: ("mr r5,r4", "b 0x830160e4"),
    0x830160FC: ("mr r5,r4", "bl 0x83005ee8"),
    0x83016110: ("mr r5,r4", "bl 0x830061b8"),
}

lines = V186.read_text().splitlines()
# instruction comments in order, with line numbers, inside sub_83012CD8 switch
fn = next(i for i, l in enumerate(lines) if "PPC_FUNC_IMPL(__imp__sub_83012CD8)" in l)
disp = next(i for i in range(fn, len(lines)) if "ctx.ctr.u32 == 0x8301606C" in lines[i])
end = next(i for i in range(disp, len(lines)) if lines[i].startswith("loc_83016120:"))
comments = [(i, lines[i].strip()[3:]) for i in range(disp, end)
            if lines[i].strip().startswith("// ")]

bad = 0
for target, (insn, _follow) in EXPECTED.items():
    label = f"loc_{target:08X}:"
    hits = [i for i in range(disp, end) if lines[i].strip() == label]
    if not hits:
        print(f"{target:#010x} {label} MISSING"); bad += 1; continue
    li = hits[0]
    # next instruction comment at/after the label (label may sit between a
    # comment and its code, in which case that comment is just above)
    after = [c for i, c in comments if i > li]
    before = [c for i, c in comments if i < li]
    # label directly before an instruction comment lands on that instruction;
    # label between a comment and its code lands on that comment's instruction
    if li + 1 < len(lines) and lines[li + 1].strip().startswith("// "):
        landed = after[0]
    else:
        landed = before[-1] if before and li - [i for i, _ in comments if i < li][-1] <= 2 else (after[0] if after else "?")
    # distinctive following instruction must appear within the next 6
    # comments without an intervening unconditional branch/call boundary
    window = []
    for c in after[:6]:
        window.append(c)
        if c.startswith("b 0x"):
            break
    ok = landed == insn and _follow in window
    print(f"{target:#010x} label at line {li+1}: lands on '{landed}' "
          f"next={window[:3]} expected '{insn}' then '{_follow}' "
          f"{'OK' if ok else 'WRONG'}")
    bad += 0 if ok else 1

print(f"{bad}/{len(EXPECTED)} labels land on the wrong instruction")
# Regression test for v192 fix: exit 0 iff all labels land correctly.
sys.exit(0 if bad == 0 else 1)
