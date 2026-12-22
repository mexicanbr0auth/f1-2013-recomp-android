#!/usr/bin/env python3
"""Round8: fecha a classe inteira dos dispatchers crus de jump table computada.

Assinatura estrutural (validada em todos os fontes que entram no build):
  lbzx|lhzx (tabela de offsets byte/halfword, com ou sem rlwinm de escala)
  ... lis/addi base ... add base,base,offset ... mtctr base ... bctr
  seguido de PPC_CALL_INDIRECT_FUNC sem dispatcher manual (switch/if ctr==)
  entre o bctr e a chamada. Linkage de registradores conferida:
  add usa o destino do load indexado e o mtctr usa o destino do add.

A rodada 7 so pegava lbzx+rlwinm (9 sites em 324/326); o stall seguinte no
aparelho (UNMAPPED ctr=0x82eefe48, sub_82EEF8B8 obj 326) era a variante
lhzx, e ha tambem lbzx sem rlwinm (offset ja em bytes). Este gerador cobre
todas: gera switch (ctx.ctr.u32) com casos = inicios de bloco (label
existente ou instrucao apos branch incondicional) apos o bctr ou >= base
(base pode ficar antes do bctr quando dois dispatchers compartilham a
regiao de casos), + a propria base. Caso a mais e inofensivo: so salta se
o ctr calculado for exatamente aquele endereco; default mantem o
PPC_CALL_INDIRECT_FUNC (loga alvo inesperado).

PC reconstruido por contagem de comentarios de instrucao a partir do
endereco da funcao, validado contra TODAS as ancoras loc_/ctx.lr da funcao
(criterio rodada 7). Site em funcao com anchor mismatch: nao gera, declara.

Site com 0 casos na funcao e base presente no ppc_func_mapping: alvos sao
entradas de funcao mapeadas (casos viraram funcoes separadas), o
PPC_CALL_INDIRECT_FUNC ja resolve; nao gera switch vazio, declara isento.

Uso: python3 round8/fix_dispatchers.py [obj ...]
Sem args: escaneia os 403 fontes do build (GEN + OVERRIDE_SRC + 330
patchado, via build/build.py) e gera round8/fixes/ppc_recomp.<obj>.v199-
jumptable-fix.cpp p/ cada objeto com site cru geravel, a partir da fonte
atual do build (override antigo preservado). Apos registrar os overrides
v199 em build.py, rodar de novo nao regenera nada (0 crus) - idempotente.
"""
import os
import bisect, importlib.util, json, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
GEN = Path(os.environ.get("F1_GENERATED_DIR", ROOT / "generated"))
OUT = Path(__file__).resolve().parent / "fixes"
RE_FUNC = re.compile(r"PPC_FUNC_IMPL\(__imp__sub_([0-9A-Fa-f]{8})\)")
RE_LABEL = re.compile(r"^loc_([0-9A-Fa-f]{8}):$")
RE_INSN = re.compile(r"^\s*// ([a-z][a-z0-9]*(?:\.[a-z0-9]*)?[+\-]?)(?:\s|:|$)")
RE_LR = re.compile(r"ctx\.lr\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
LOADS = ("lbzx", "lhzx", "lwzx", "lhax")


def build_module():
    spec = importlib.util.spec_from_file_location("f1build", ROOT / "build/build.py")
    b = importlib.util.module_from_spec(spec); spec.loader.exec_module(b)
    return b


def build_sources():
    b = build_module()
    for i in range(403):
        yield i, b.OVERRIDE_SRC.get(i) or (b.patched_330() if i == 330 else GEN / f"ppc_recomp.{i}.cpp")


def mapping_addrs():
    t = (GEN / "ppc_func_mapping.cpp").read_text(errors="ignore")
    return {int(x, 16) for x in re.findall(r"\{ 0x([0-9A-Fa-f]{8}),", t)}


def parse_funcs(lines):
    funcs, cur = [], None
    for i, l in enumerate(lines):
        m = RE_FUNC.search(l)
        if m:
            cur = (int(m.group(1), 16), i)
        elif cur and l.startswith("}"):
            funcs.append((cur[0], cur[1], i + 1)); cur = None
    out = []
    for faddr, fs, fe in funcs:
        insns = []
        for i in range(fs, fe):
            m = RE_INSN.match(lines[i])
            if m and m.group(1) != "error":
                insns.append((i, m.group(1), lines[i].strip()[3:].strip()))
        labels = {}  # addr -> line, qualquer label da funcao
        for i in range(fs, fe):
            m = RE_LABEL.match(lines[i].strip())
            if m:
                labels.setdefault(int(m.group(1), 16), i)
        # ancoras: label -> proxima instrucao; ctx.lr -> instrucao anterior +4
        ilines = [x[0] for x in insns]
        nanch, bad = 0, []
        for i in range(fs, fe):
            m = RE_LABEL.match(lines[i].strip())
            if m:
                nanch += 1
                k = bisect.bisect_right(ilines, i)
                if k >= len(insns) or faddr + 4 * k != int(m.group(1), 16):
                    bad.append(("label", lines[i].strip()))
            m = RE_LR.search(lines[i])
            if m:
                nanch += 1
                k = bisect.bisect_left(ilines, i) - 1
                if k < 0 or faddr + 4 * k + 4 != int(m.group(1), 16):
                    bad.append(("lr", m.group(1)))
        out.append(dict(addr=faddr, start=fs, end=fe, insns=insns,
                        labels=labels, nanch=nanch, bad=bad))
    return out


def find_sites(obj, src, lines=None, mapped=None):
    """Todos os sites estruturais do objeto (cobertos, crus, isentos)."""
    if lines is None:
        lines = Path(src).read_text(errors="ignore").splitlines()
    if mapped is None:
        mapped = mapping_addrs()
    sites = []
    for fn in parse_funcs(lines):
        faddr, fs, fe, insns = fn["addr"], fn["start"], fn["end"], fn["insns"]
        if not insns:
            continue
        for k, (line, mn, txt) in enumerate(insns):
            if mn != "bctr" or k == 0 or insns[k - 1][1] != "mtctr":
                continue
            # bloco de codigo apos o bctr ate o proximo comentario de insn
            call = None
            for i in range(line + 1, min(fe, line + 2000)):
                if RE_INSN.match(lines[i]):
                    break
                if "PPC_CALL_INDIRECT_FUNC" in lines[i]:
                    call = i; break
            if call is None:
                continue
            between = "\n".join(lines[line:call + 1])
            covered = ("switch (ctx.ctr" in between or "ctx.ctr.u32 ==" in between
                       or lines[call].strip().startswith("default:"))
            prev = insns[max(0, k - 14):k]; bi = max(0, k - 14)
            loads = [(bi + j, x[1], x[2]) for j, x in enumerate(prev) if x[1] in LOADS]
            adds = [(bi + j, x[2]) for j, x in enumerate(prev) if x[1] == "add"]
            cand = None
            for lk, lmn, lt in loads:
                for ak, at in adds:
                    if ak <= lk:
                        continue
                    ld = lt.split()[1].split(",")[0]
                    parts = at.split()[1].split(",")
                    if len(parts) == 3 and ld in parts[1:] and insns[k - 1][2] == f"mtctr {parts[0]}":
                        cand = (lk, lmn, ak, parts[0])
            if cand is None:
                continue
            lk, lmn, ak, dest = cand
            # base: lis dest,hi / addi dest,dest,lo antes do add
            base = None; lis = None
            for kk in range(max(0, k - 14), ak):
                t = insns[kk][2]
                if t.startswith(f"lis {dest},"):
                    lis = int(t.split(",")[1]) << 16
                elif t.startswith(f"addi {dest},{dest},") and lis is not None:
                    base = (lis + int(t.split(",")[2])) & 0xFFFFFFFF
            bctr_pc = faddr + 4 * k
            # casos: inicios de bloco apos o bctr ou >= base, + a base
            cases = {}
            for k2, (ln, mn2, txt2) in enumerate(insns):
                addr = faddr + 4 * k2
                if addr <= bctr_pc and not (base is not None and addr >= base):
                    continue
                has_label = any(
                    RE_LABEL.match(lines[j].strip())
                    and int(RE_LABEL.match(lines[j].strip()).group(1), 16) == addr
                    for j in range(max(fs, ln - 2), ln))
                prev_txt = insns[k2 - 1][2] if k2 else ""
                after_uncond = (prev_txt.startswith("b ") or prev_txt.startswith("bctr")
                                or prev_txt.startswith("blr"))
                if has_label or after_uncond or addr == base:
                    cases[addr] = (ln, addr in fn["labels"])
            cases = sorted((addr, ln, lab) for addr, (ln, lab) in cases.items())
            exempt = (not cases and base is not None and base in mapped)
            sites.append(dict(obj=obj, func=faddr, bctr=bctr_pc, line=line + 1,
                              call_line=call, covered=covered, load=lmn, base=base,
                              cases=cases, nanch=fn["nanch"], bad=fn["bad"],
                              exempt_mapped=exempt, src=str(src)))
    return sites


def process(obj, src, dst=None, mapped=None):
    """Gera o fix v199 do objeto a partir de src. Retorna (sites_gerados, declarados)."""
    src = Path(src)
    lines = src.read_text(errors="ignore").splitlines()
    sites = find_sites(obj, src, lines, mapped)
    gen, declared = [], []
    inserts, replacements = {}, {}
    for s in sites:
        if s["covered"] or s["exempt_mapped"]:
            declared.append(s); continue
        if s["bad"] or not s["cases"]:
            declared.append(s); continue  # anchor mismatch / sem casos nao-mapeado: declara
        for addr, ln, has_label in s["cases"]:
            if not has_label:
                inserts.setdefault(ln, set()).add(f"loc_{addr:08X}:")
        sw = ["\tswitch (ctx.ctr.u32) { // round8: jump table computada nao detectada (lbzx/lhzx+add+bctr)"]
        sw += [f"\tcase 0x{addr:08X}: goto loc_{addr:08X};" for addr, _, _ in s["cases"]]
        sw.append("\tdefault: PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32); break;")
        sw.append("\t}")
        replacements[s["call_line"]] = "\n".join(sw)
        gen.append(s)
    if gen:
        out = []
        for i, l in enumerate(lines):
            if i in inserts:
                out.extend(sorted(inserts[i]))
            out.append(replacements.get(i, l))
        dst = Path(dst) if dst else OUT / f"ppc_recomp.{obj}.v199-jumptable-fix.cpp"
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_text("\n".join(out) + "\n")
    return gen, declared


def fmt(s):
    return (f"obj{s['obj']} sub_{s['func']:08X} bctr=0x{s['bctr']:08X} {s['load']} "
            f"base={hex(s['base']) if s['base'] else None} cases={len(s['cases'])} "
            f"anch={s['nanch']} bad={len(s['bad'])}")


def main(argv):
    want = [int(x) for x in argv] or None
    mapped = mapping_addrs()
    report = {"generated": [], "exempt_mapped": [], "declared": []}
    for obj, src in build_sources():
        if want and obj not in want:
            continue
        gen, declared = process(obj, src, mapped=mapped)
        for s in gen:
            print("GEN ", fmt(s), "src=", Path(s["src"]).name)
            report["generated"].append({**{k: s[k] for k in ("obj", "func", "bctr", "load", "base", "nanch")},
                                        "cases": [c[0] for c in s["cases"]], "src": s["src"]})
        for s in declared:
            if s["covered"]:
                continue
            kind = "exempt_mapped" if s["exempt_mapped"] else "declared"
            print(kind.upper(), fmt(s), "src=", Path(s["src"]).name)
            report[kind].append({k: s[k] for k in ("obj", "func", "bctr", "load", "base", "nanch")})
    tot_cases = sum(len(g["cases"]) for g in report["generated"])
    objs = sorted({g["obj"] for g in report["generated"]})
    print(f"TOTAL generated sites={len(report['generated'])} cases={tot_cases} objs={objs}")
    print(f"TOTAL exempt_mapped={len(report['exempt_mapped'])} declared_unresolved={len(report['declared'])}")
    (Path(__file__).parent / "report.json").write_text(json.dumps(report, indent=1))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
