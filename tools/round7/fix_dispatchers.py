#!/usr/bin/env python3
"""Round7: dispatcher manual ctr_switch p/ jump tables lbzx/rlwinm/bctr que o
XenonAnalyse nao detectou (nop entre lis/addi quebra o pattern). Casos =
labels existentes + instrucao apos branch incondicional na regiao pos-bctr.
PC reconstruido por contagem de comentarios de instrucao a partir do endereco
da funcao, validado contra todos os loc_ e ctx.lr da funcao (ancoras)."""
import os
import re, sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
GEN=ROOT/"extracted/case-f1-2013/analysis/arm64-labels.rMqvQ6/generated"
OUT=Path(__file__).resolve().parent/"fixes"
RE_FUNC=re.compile(r"PPC_FUNC_IMPL\(__imp__sub_([0-9A-Fa-f]{8})\)")
RE_LABEL=re.compile(r"^loc_([0-9A-Fa-f]{8}):$")
RE_INSN=re.compile(r"^\s*// ([a-z][a-z0-9]*(?:\.[a-z0-9]*)?[+\-]?)(?:\s|:|$)")
RE_LR=re.compile(r"ctx\.lr\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
UNCOND=("b ","bctr","blr","bctrl")

def process(obj):
    src=GEN/f"ppc_recomp.{obj}.cpp"
    lines=src.read_text(errors="ignore").splitlines()
    # funcoes
    funcs=[]; cur=None
    for i,l in enumerate(lines):
        m=RE_FUNC.search(l)
        if m: cur=(int(m.group(1),16),i)
        elif cur and l.startswith("}"):
            funcs.append((cur[0],cur[1],i+1)); cur=None
    inserts={}  # line_idx -> [labels]
    replacements={}  # line_idx -> new text (multi)
    report=[]
    for faddr,fs,fe in funcs:
        # instrucoes da funcao: (line, mnemonic)
        insns=[]
        for i in range(fs,fe):
            m=RE_INSN.match(lines[i])
            if m and m.group(1)!="error":
                insns.append((i,m.group(1),lines[i].strip()[3:].strip()))
        if not insns: continue
        pc={line:faddr+4*k for k,(line,_,_) in enumerate(insns)}
        # validar ancoras
        ok=True
        for i in range(fs,fe):
            m=RE_LABEL.match(lines[i].strip())
            if m:
                nxt=[ln for ln,_,_ in insns if ln>i]
                if not nxt or pc[nxt[0]]!=int(m.group(1),16): ok=False
            m=RE_LR.search(lines[i])
            if m:
                prev=[ln for ln,_,_ in insns if ln<i]
                if not prev or pc[prev[-1]]+4!=int(m.group(1),16): ok=False
        # dispatchers lbzx
        for k,(line,mn,txt) in enumerate(insns):
            if mn!="lbzx": continue
            window="\n".join(lines[line:line+30])
            if "rlwinm" not in window or "// bctr" not in window: continue
            # achar bctr + PPC_CALL_INDIRECT_FUNC
            bctr=None
            for k2 in range(k,min(k+15,len(insns))):
                if insns[k2][1]=="bctr": bctr=k2; break
            if bctr is None: continue
            call_line=None
            for i in range(insns[bctr][0],min(insns[bctr][0]+6,fe)):
                if "PPC_CALL_INDIRECT_FUNC" in lines[i]: call_line=i
            if call_line is None: continue
            if not ok:
                report.append((obj,hex(faddr),"SKIP anchor mismatch")); continue
            # casos: regiao pos-bctr
            cases=[]
            for k2 in range(bctr+1,len(insns)):
                ln,mn2,txt2=insns[k2]
                has_label=any(RE_LABEL.match(lines[j].strip()) and int(RE_LABEL.match(lines[j].strip()).group(1),16)==pc[ln] for j in range(max(fs,ln-2),ln))
                prev_txt=insns[k2-1][2]
                after_uncond=prev_txt.startswith("b ") or prev_txt in ("bctr","blr") or prev_txt.startswith("bctr") or prev_txt.startswith("blr")
                if has_label or after_uncond:
                    cases.append((pc[ln],ln,has_label))
            # dedup
            seen=set(); cases=[c for c in cases if not (c[0] in seen or seen.add(c[0]))]
            for addr,ln,has_label in cases:
                if not has_label:
                    inserts.setdefault(ln,[]).append(f"loc_{addr:08X}:")
            sw=["\tswitch (ctx.ctr.u32) { // round7: jump table nao detectada (nop no pattern)"]
            for addr,ln,_ in cases:
                sw.append(f"\tcase 0x{addr:08X}: goto loc_{addr:08X};")
            sw.append("\tdefault: PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32); break;")
            sw.append("\t}")
            replacements[call_line]="\n".join(sw)
            report.append((obj,hex(faddr),f"bctr@{hex(pc[insns[bctr][0]])} cases={len(cases)} {[hex(c[0]) for c in cases]}"))
    out=[]
    for i,l in enumerate(lines):
        if i in inserts: out.extend(inserts[i])
        out.append(replacements.get(i,l))
    OUT.mkdir(parents=True,exist_ok=True)
    dst=OUT/f"ppc_recomp.{obj}.v198-jumptable-fix.cpp"
    dst.write_text("\n".join(out)+"\n")
    return report

if __name__=="__main__":
    objs=[int(x) for x in sys.argv[1:]] or [324,326]
    for o in objs:
        for r in process(o): print(r)
