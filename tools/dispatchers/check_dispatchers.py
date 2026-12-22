#!/usr/bin/env python3
"""Checker label-a-label dos dispatchers manuais de jump table (F1 recomp).

Problema (v191/v192): geradores manuais (generate_*_table_*.py, diffs
v59-v89, jump-tables-v130.toml) inseriram `loc_<PC>:` em lugares deslocados;
o dispatcher `if (ctx.ctr.u32 == PC) goto loc_<PC>;` caia no meio de outro
case. Este checker confere, para cada alvo de cada dispatcher nos fontes
EFETIVAMENTE linkados (build/build.py: generated autoritativo
arm64-labels.rMqvQ6 + overrides + 330 patchado), se o label cai na instrucao
cujo PC guest e o endereco do label.

Metodo (sem circularidade):
  - PC de cada comentario de instrucao (`// <mnemonico> ...`, +4 por
    comentario) e reconstruido por funcao a partir de ancoras CONFIAVEIS:
    endereco inicial da funcao (sub_<ADDR>), labels que ja existiam no
    generated autoritativo (mesma funcao) e `ctx.lr = 0x...` (= PC apos o
    `bl`/`bctrl`). Labels inseridos manualmente NUNCA sao ancora.
  - Um label manual so recebe veredito OK/WRONG se o segmento entre a
    ancora confiavel anterior e a seguinte fecha exato (contagem de
    instrucoes == delta de PC/4). Se nao fecha (drift), o veredito e
    UNVERIFIED -- nao se chuta correcao sem evidencia.
  - Label entre o comentario de uma instrucao e o codigo dela cai NESSA
    instrucao (landing = PC do comentario); label antes do comentario cai
    na instrucao do comentario seguinte.
  - Tambem confere: valor do case/if == endereco do label do goto;
    switch(ctx.rN) do 342 == labels do jump-tables-v130.toml (2 switches
    manuais) e os de 354-359 == jump-tables.toml original (gerados pelo
    XenonAnalyse, nao manuais, conferidos a parte); label duplicado na
    funcao; alvo `return` do 334 == funcao cujo 1o insn e `blr`.

Formas de dispatcher reconhecidas:
  A) if (ctx.ctr.u32 == 0xADDR) goto loc_ADDR;   (manual; no generated
     autoritativo so aparece no 223, patch embutido)
  B) switch (ctx.ctr.u32) { case 0xADDR: goto loc_ADDR; }  (manual, 330)
  C) switch (ctx.rN.u64) { case k: goto loc_ADDR; }  (recompilador a
     partir de toml; manual so quando ausente no generated do objeto: 342)

Uso:
  check_dispatchers.py [--json out.json] [--objects 226,328,...]
                       [--source-root DIR] [--fixes]
  --fixes: usa dispatchers/fixes/ppc_recomp.<n>.v193-jumptable-fix.cpp
           no lugar do fonte linkado, quando existir (regressao pos-fix).
Exit: 0 se nenhum WRONG/MISSING/UNVERIFIED nos dispatchers manuais;
      1 caso contrario. (Os gerados 354-359 sao reportados, nao contam.)
"""
import argparse, json, re, sys
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]          # raiz do repo
EXT = Path(os.environ.get("F1_EXTRACTED_DIR", ROOT / "generated"))  # insumos gerados locais, fora do repo
GEN = EXT / "case-f1-2013/analysis/arm64-labels.rMqvQ6/generated"
PATCHES = EXT / "case-f1-2013/analysis/title-startup-patches"
AUDIT = EXT / "ci-workspace/productivity-audit-20261214"
FIXES = Path(__file__).resolve().parent / "fixes"

# Fontes linkados: espelho de OVERRIDE_SRC em build/build.py (+330 patchado).
OVERRIDE_SRC = {
    226: PATCHES / "ppc_recomp.226.v84.cpp",
    328: PATCHES / "ppc_recomp.328.v82.cpp",
    329: PATCHES / "ppc_recomp.329.v63.cpp",
    332: AUDIT / "ppc_recomp.332.v177-thread-correlation.cpp",
    334: AUDIT / "ppc_recomp.334.v186-exact-ea.cpp",
    336: PATCHES / "ppc_recomp.336.v87.cpp",
    338: AUDIT / "ppc_recomp.338.v186-overlap-ea.cpp",
    339: AUDIT / "ppc_recomp.339.v133-list-store-watch.cpp",
    340: AUDIT / "ppc_recomp.340.v192-jumptable-fix.cpp",
    341: PATCHES / "ppc_recomp.341.v83.cpp",
    342: AUDIT / "ppc_recomp.342.v130-two-jumptables.cpp",
}
PATCHED_330 = ROOT / "build/patched/generated/ppc_recomp.330.cpp"
# Label inserido manualmente dentro do proprio generated autoritativo
# (ppc_recomp.223.cpp.diff): nao pode ser ancora confiavel.
MANUAL_LABELS_IN_GEN = {223: {0x82AED158}}

RE_FUNC = re.compile(r"PPC_FUNC_IMPL\(__imp__sub_([0-9A-Fa-f]{8})\)")
RE_LABEL = re.compile(r"^loc_([0-9A-Fa-f]{8}):$")
RE_LR = re.compile(r"ctx\.lr\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
RE_CTR_IF = re.compile(
    r"if \(ctx\.ctr\.u32 == (0x[0-9A-Fa-f]+)\)\s*(?:goto (loc_[0-9A-Fa-f]{8});|(return;))")
RE_CTR_SWITCH = re.compile(r"switch \(ctx\.ctr\.u32\) \{")
RE_R_SWITCH = re.compile(r"switch \(ctx\.(r\d+)\.u64\) \{")
RE_CASE_HEX = re.compile(r"case (0x[0-9A-Fa-f]+): goto (loc_[0-9A-Fa-f]{8});")
RE_CASE_DEC = re.compile(r"case (\d+):\s*(?:goto (loc_[0-9A-Fa-f]{8});)?")
# Comentario de instrucao: mnemonico PPC minusculo. Exclui notas manuais
# (// The..., // ERROR ..., // Values...) e aceita sufixo manual apos ':'
# (ex.: "// bctr: the XEX table's ...", que E a instrucao bctr).
RE_INSN = re.compile(r"^\s*// ([a-z][a-z0-9]*(?:\.[a-z0-9]*)?[+\-]?)(?:\s|:|$)")
NON_INSN = {"error"}


def is_insn_comment(line):
    m = RE_INSN.match(line)
    return bool(m) and m.group(1) not in NON_INSN


def parse_functions(lines):
    """[(addr, start_line, end_line)] 0-based, end exclusivo (linha do '}')."""
    funcs, cur = [], None
    for i, l in enumerate(lines):
        m = RE_FUNC.search(l)
        if m:
            cur = (int(m.group(1), 16), i)
        elif cur and l.startswith("}"):
            funcs.append((cur[0], cur[1], i + 1))
            cur = None
    return funcs


def gen_labels_by_func(obj):
    """Labels do generated autoritativo, por endereco de funcao (ancoras)."""
    p = GEN / f"ppc_recomp.{obj}.cpp"
    if not p.is_file():
        return {}
    lines = p.read_text(errors="ignore").splitlines()
    out = {}
    for addr, s, e in parse_functions(lines):
        labs = set()
        for l in lines[s:e]:
            m = RE_LABEL.match(l.strip())
            if m:
                labs.add(int(m.group(1), 16))
        out.setdefault(addr, set()).update(labs)
    for a in MANUAL_LABELS_IN_GEN.get(obj, ()):  # patch embutido no GEN
        for labs in out.values():
            labs.discard(a)
    return out


class FuncCheck:
    """Reconstrucao de PC de uma funcao + veredito por label."""

    def __init__(self, lines, addr, s, e, trusted_labels):
        self.addr, self.s, self.e = addr, s, e
        self.lines = lines
        # eventos: (linha, tipo, valor) tipo in insn/label/lr
        self.events = []
        for i in range(s, e):
            st = lines[i].strip()
            m = RE_LABEL.match(st)
            if m:
                self.events.append((i, "label", int(m.group(1), 16)))
                continue
            if is_insn_comment(lines[i]):
                self.events.append((i, "insn", st[3:].strip()))
                continue
            m = RE_LR.search(lines[i])
            if m:
                self.events.append((i, "lr", int(m.group(1), 16)))
        # Passada com resync nas ancoras; registra cada ancora como
        # (idx_evento, pc_esperado_na_posicao, pc_contado, ok)
        self.insn_pc = {}       # linha do comentario -> pc contado
        self.label_landing = {}  # linha do label -> pc da instrucao que executa
        self.label_after_comment = {}
        self.anchors = []       # (linha, pc_posicao, ok, tipo)
        pc = addr
        self.anchors.append((s, addr, True, "func-start"))
        prev_insn = None        # (linha, pc) do ultimo comentario de insn
        prev_event_was_insn = False
        for (i, kind, val) in self.events:
            if kind == "insn":
                self.insn_pc[i] = pc
                prev_insn = (i, pc)
                pc += 4
                prev_event_was_insn = True
            elif kind == "lr":
                ok = (pc == val)
                self.anchors.append((i, val, ok, "lr"))
                pc = val
                prev_event_was_insn = False
            else:  # label
                # after_comment so se a linha anterior (pulando labels) e o
                # comentario da instrucao: label entre comentario e codigo.
                j = i - 1
                while j >= s and RE_LABEL.match(lines[j].strip()):
                    j -= 1
                after = j >= s and is_insn_comment(lines[j])
                if after:
                    # Se a instrucao anterior nao emitiu codigo (nop, tw*),
                    # a proxima linha e outro comentario/label/}: o label
                    # cai na instrucao seguinte, nao na anterior.
                    k = i + 1
                    while k < e and RE_LABEL.match(lines[k].strip()):
                        k += 1
                    if k >= e or is_insn_comment(lines[k]) or lines[k].startswith("}"):
                        after = False
                self.label_after_comment[i] = after
                landing = prev_insn[1] if after else pc
                self.label_landing[i] = landing
                if val in trusted_labels:
                    ok = (landing == val)
                    # posicao (pc corrente) esperada apos o label:
                    pos_pc = val + 4 if after else val
                    self.anchors.append((i, pos_pc, ok and pc == pos_pc, "label"))
                    pc = pos_pc
                prev_event_was_insn = False
        # fim da funcao nao e ancora (proxima funcao pode nao ser contigua)

    def segment_verified(self, line):
        """True se ancoras vizinhas (ant./seg.) fecham exato com a contagem.

        A ancora seguinte so valida o segmento se ela propria conferiu
        (ok) -- ou seja, a contagem desde a ancora anterior (com resync)
        bateu nela. Como ha resync em cada ancora, basta: a primeira
        ancora apos `line` tem ok=True, ou nao ha ancora apos (segmento
        final: so a ancora anterior sustenta -- marcado 'tail')."""
        nxt = [a for a in self.anchors if a[0] > line]
        if not nxt:
            return "tail"
        return nxt[0][2]


def find_dispatchers(lines, funcs):
    """Grupos de dispatcher: dict(kind, line, func, entries=[(valor,label|None)])."""
    func_of = {}
    for addr, s, e in funcs:
        for i in range(s, e):
            func_of[i] = addr
    out, i, n = [], 0, len(lines)
    while i < n:
        if RE_CTR_SWITCH.search(lines[i]):
            entries, j = [], i + 1
            while j < n and "default:" not in lines[j] and lines[j].strip() != "}":
                m = RE_CASE_HEX.search(lines[j])
                if m:
                    entries.append((int(m.group(1), 16),
                                    int(m.group(2)[4:], 16)))
                j += 1
            out.append(dict(kind="ctr_switch", line=i, func=func_of.get(i),
                            entries=entries))
            i = j
            continue
        m = RE_R_SWITCH.search(lines[i])
        if m:
            entries, j = [], i + 1
            while j < n and "default:" not in lines[j] and lines[j].strip() != "}":
                mm = RE_CASE_DEC.search(lines[j])
                if mm:
                    lab = mm.group(2)
                    if lab is None and j + 1 < n:
                        gm = re.search(r"goto (loc_[0-9A-Fa-f]{8});", lines[j + 1])
                        sm = re.search(r"sub_([0-9A-Fa-f]{8})\(ctx, base\);", lines[j + 1])
                        if gm:
                            lab = gm.group(1)
                        elif sm:  # tail-call p/ funcao: alvo = inicio dela
                            entries.append((int(mm.group(1)),
                                            -int(sm.group(1), 16)))
                        j += 1
                    if lab:
                        entries.append((int(mm.group(1)), int(lab[4:], 16)))
                j += 1
            out.append(dict(kind="r_switch", reg=m.group(1), line=i,
                            func=func_of.get(i), entries=entries))
            i = j
            continue
        if RE_CTR_IF.search(lines[i]):
            entries, j = [], i
            while j < n:
                mm = RE_CTR_IF.search(lines[j])
                if not mm:
                    break
                entries.append((int(mm.group(1), 16),
                                int(mm.group(2)[4:], 16) if mm.group(2) else None))
                j += 1
            out.append(dict(kind="ctr_if", line=i, func=func_of.get(i),
                            entries=entries))
            i = j
            continue
        i += 1
    return out


def parse_toml_switches(path):
    """[[switch]] base/r/default/labels de um jump-tables*.toml."""
    if not path.is_file():
        return []
    text = path.read_text(errors="ignore")
    out = []
    for blk in re.split(r"\[\[switch\]\]", text)[1:]:
        base = re.search(r"base\s*=\s*(0x[0-9A-Fa-f]+)", blk)
        r = re.search(r"\br\s*=\s*(\d+)", blk)
        default = re.search(r"default\s*=\s*(0x[0-9A-Fa-f]+)", blk)
        labs = re.search(r"labels\s*=\s*\[(.*?)\]", blk, re.S)
        labels = [int(x, 16) for x in re.findall(r"0x[0-9A-Fa-f]+", labs.group(1))] if labs else []
        out.append(dict(base=int(base.group(1), 16) if base else None,
                        r=int(r.group(1)) if r else None,
                        default=int(default.group(1), 16) if default else None,
                        labels=labels))
    return out


SOURCE_OVERRIDE = {}

def linked_source(obj, use_fixes=False):
    if obj in SOURCE_OVERRIDE:
        return SOURCE_OVERRIDE[obj]
    if use_fixes:
        f = FIXES / f"ppc_recomp.{obj}.v193-jumptable-fix.cpp"
        if f.is_file():
            return f
    if obj == 330:
        return PATCHED_330
    if obj in OVERRIDE_SRC:
        return OVERRIDE_SRC[obj]
    return GEN / f"ppc_recomp.{obj}.cpp"


def check_object(obj, use_fixes=False):
    src = linked_source(obj, use_fixes)
    if not src.is_file():
        return dict(obj=obj, src=str(src), error="missing source", dispatchers=[])
    lines = src.read_text(errors="ignore").splitlines()
    funcs = parse_functions(lines)
    disps = find_dispatchers(lines, funcs)
    if not disps:
        return dict(obj=obj, src=str(src), dispatchers=[])
    trusted = gen_labels_by_func(obj)
    gen_has_r_switch = False
    gen_p = GEN / f"ppc_recomp.{obj}.cpp"
    if gen_p.is_file():
        gen_has_r_switch = bool(RE_R_SWITCH.search(gen_p.read_text(errors="ignore")))
    checks = {}
    for addr, s, e in funcs:
        checks.setdefault(addr, []).append(
            FuncCheck(lines, addr, s, e, trusted.get(addr, set())))
    # label -> [(func_addr, linha, FuncCheck)] em todo o arquivo
    label_defs = {}
    for addr, s, e in funcs:
        fc = checks[addr][0]
        for (i, kind, val) in fc.events:
            if kind == "label":
                label_defs.setdefault(val, []).append((addr, i, fc))
    toml_manual = parse_toml_switches(AUDIT / "jump-tables-v130.toml")[-2:]
    toml_orig = parse_toml_switches(EXT / "case-f1-2013/analysis/jump-tables.toml")

    results = []
    for d in disps:
        manual = d["kind"] in ("ctr_if", "ctr_switch") or not gen_has_r_switch
        entries = []
        for (val, lab) in d["entries"]:
            ent = dict(value=val, label=abs(lab) if lab is not None else None)
            if lab is not None and lab < 0:
                ent["verdict"] = ("OK-CALL" if -lab in checks else
                                  "UNVERIFIED-CALL (funcao fora do objeto)")
                entries.append(ent)
                continue
            if lab is None:  # if (...) return; -- alvo deve ser um blr
                ent["verdict"] = check_return_target(lines, checks, val)
                entries.append(ent)
                continue
            if d["kind"] in ("ctr_if", "ctr_switch") and val != lab:
                ent["verdict"] = "WRONG-ENTRY"
                entries.append(ent)
                continue
            defs = [x for x in label_defs.get(lab, []) if x[0] == d["func"]]
            if not defs:
                ent["verdict"] = "MISSING"
                ent["note"] = ("label definido em outra funcao"
                               if label_defs.get(lab) else "label inexistente")
                entries.append(ent)
                continue
            if len(defs) > 1:
                ent["verdict"] = "DUPLICATE"
                ent["lines"] = [x[1] + 1 for x in defs]
                entries.append(ent)
                continue
            _, li, fc = defs[0]
            landing = fc.label_landing[li]
            seg = fc.segment_verified(li)
            ent.update(label_line=li + 1, landing=landing,
                       delta=landing - lab,
                       after_comment=fc.label_after_comment[li],
                       origin=("pre-existing" if lab in trusted.get(d["func"], set())
                               else "inserted"),
                       segment=str(seg))
            if seg is False:
                ent["verdict"] = "UNVERIFIED"
            else:
                ent["verdict"] = "OK" if landing == lab else "WRONG"
            entries.append(ent)
        # conferencia com toml (r_switch): sequencia de alvos por indice
        toml_note = None
        if d["kind"] == "r_switch":
            seq = [abs(lab) for (_, lab) in sorted(d["entries"])]
            pool = toml_manual if manual else toml_orig
            match = [t for t in pool if t["labels"] == seq]
            toml_note = (f"toml base {match[0]['base']:#010x} r{match[0]['r']} "
                         f"default {match[0]['default']:#010x}: sequencia confere"
                         if match else "SEM match de sequencia no toml")
        results.append(dict(kind=d["kind"], reg=d.get("reg"), line=d["line"] + 1,
                            func=d["func"], manual=manual, entries=entries,
                            toml=toml_note))
    return dict(obj=obj, src=str(src), dispatchers=results)


def check_return_target(lines, checks, target):
    """Alvo de `return` deve ser instrucao `blr` no PC exato (ex.: 334
    0x82F7BF34 e o blr de sub_82F7BF30, nao inicio de funcao)."""
    for addr, fcs in checks.items():
        fc = fcs[0]
        for i, pc in fc.insn_pc.items():
            if pc == target and fc.segment_verified(i) is not False:
                insn = lines[i].strip()
                return "OK-RETURN" if insn.startswith("// blr") \
                    else f"WRONG-RETURN (insn no alvo: {insn})"
    return "UNVERIFIED-RETURN (nenhum insn verificado nesse PC no objeto)"


def summarize(results):
    agg = {}
    for r in results:
        for d in r["dispatchers"]:
            for e in d["entries"]:
                k = ("manual" if d["manual"] else "generated", e["verdict"])
                agg[k] = agg.get(k, 0) + 1
    return agg


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--json")
    ap.add_argument("--objects", help="lista separada por virgula; padrao: todos os linkados")
    ap.add_argument("--fixes", action="store_true",
                    help="usa dispatchers/fixes/*.v193-*.cpp quando existir")
    ap.add_argument("--detail", action="store_true", help="lista cada label nao-OK")
    ap.add_argument("--source", action="append", default=[],
                    help="OBJ=CAMINHO: fonte alternativo (ex. regressao no v186)")
    a = ap.parse_args()
    for kv in a.source:
        k, v = kv.split("=", 1)
        SOURCE_OVERRIDE[int(k)] = Path(v)
    if a.objects:
        objs = [int(x) for x in a.objects.split(",")]
    else:
        objs = list(range(403))  # todos os linkados; scan rapido por regex
    results = []
    for obj in objs:
        src = linked_source(obj, a.fixes)
        if not src.is_file():
            print(f"{obj}: FONTE AUSENTE {src}")
            continue
        # scan rapido: so aprofunda quem tem forma de dispatcher
        raw = src.read_bytes()
        if not (b"ctx.ctr.u32 ==" in raw or b"switch (ctx.ctr.u32)" in raw
                or b"switch (ctx.r" in raw):
            continue
        r = check_object(obj, a.fixes)
        if r["dispatchers"]:
            results.append(r)
    bad = 0
    for r in results:
        for d in r["dispatchers"]:
            vs = {}
            for e in d["entries"]:
                vs[e["verdict"]] = vs.get(e["verdict"], 0) + 1
            uniq = len({e["label"] for e in d["entries"] if e["label"] is not None})
            print(f"obj {r['obj']} {'MANUAL' if d['manual'] else 'gerado'} "
                  f"{d['kind']}{(' '+d['reg']) if d.get('reg') else ''} "
                  f"func sub_{d['func']:08X} linha {d['line']}: "
                  f"{len(d['entries'])} entradas, {uniq} alvos unicos, {vs}"
                  + (f" | {d['toml']}" if d.get("toml") else ""))
            if d["manual"]:
                bad += sum(v for k, v in vs.items()
                           if k not in ("OK", "OK-RETURN", "OK-CALL"))
            if a.detail:
                for e in d["entries"]:
                    if e["verdict"] not in ("OK", "OK-RETURN", "OK-CALL"):
                        print(f"    {e['verdict']} alvo "
                              f"{(e['label'] or e['value']):#010x} "
                              f"label_linha={e.get('label_line')} "
                              f"landing={e.get('landing') and hex(e['landing'])} "
                              f"delta={e.get('delta')} origem={e.get('origin')} "
                              f"segmento={e.get('segment')} {e.get('note','')}")
    print("RESUMO", {f"{k[0]}/{k[1]}": v for k, v in sorted(summarize(results).items())})
    if a.json:
        Path(a.json).write_text(json.dumps(results, indent=1))
        print("json:", a.json)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
