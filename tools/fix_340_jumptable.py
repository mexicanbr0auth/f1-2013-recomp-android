#!/usr/bin/env python3
"""Fix displaced jump-table labels in ppc_recomp.340 (switch 0x83016058).

Root cause (audit-crash.md): v89 manual dispatcher labels land -0x10/-0x14
before their PC, so cases enter mid-case with stale r5=q container and the
guest corrupts its own list -> SIGSEGV 0x34DFC770.

Fix: in the region dispatcher..loc_83016120, drop the 9 displaced labels and
re-insert each loc_<PC> immediately before the instruction comment whose
sequential PC (anchored: first case 0x83016058, +4 per instruction comment,
cross-checked by ctx.lr = bl_pc+4 and pre-existing labels 16070/74/C8/E4)
equals the label. Original file untouched; writes v192 copy.
"""
import os
from pathlib import Path

SRC = Path(os.environ.get("F1_TU340_SRC", Path(__file__).resolve().parents[2] / "generated/ppc_recomp.340.cpp"))
DST = SRC.with_name("ppc_recomp.340.v192-jumptable-fix.cpp")
TARGETS = {0x8301606C, 0x83016080, 0x830160A4, 0x830160C4, 0x830160D4,
           0x830160E0, 0x830160F0, 0x830160FC, 0x83016110}
ANCHORS = {0x83016070, 0x83016074, 0x830160C8, 0x830160E4}  # pre-existing, must agree

lines = SRC.read_text().splitlines(keepends=True)
disp = next(i for i, l in enumerate(lines) if "ctx.ctr.u32 == 0x8301606C" in l)
start = next(i for i in range(disp, len(lines)) if lines[i].strip() == "loc_83016058:")
end = next(i for i in range(start, len(lines)) if lines[i].strip() == "loc_83016120:")

region = [l for l in lines[start:end]
          if l.strip() not in {f"loc_{t:08X}:" for t in TARGETS}]
out, pc, placed = [], 0x83016058, set()
for l in region:
    if l.strip().startswith("// "):
        if pc in TARGETS:
            out.append(f"loc_{pc:08X}:\n"); placed.add(pc)
        pc += 4
    elif l.strip() in {f"loc_{a:08X}:" for a in ANCHORS}:
        assert pc == int(l.strip()[4:12], 16), f"anchor {l.strip()} at pc {pc:#x}"
    out.append(l)
assert pc == 0x83016120, hex(pc)
assert placed == TARGETS, placed ^ TARGETS
DST.write_text("".join(lines[:start] + out + lines[end:]))
print(f"wrote {DST.name}: {len(placed)} labels re-placed, anchors OK, end pc {pc:#x}")
