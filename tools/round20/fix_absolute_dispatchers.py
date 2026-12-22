#!/usr/bin/env python3
"""Rodada 20 fixer: gera correcao da classe jump-table sem mapping
(ver check_absolute_dispatchers.py). Rodar ANTES de apontar build.py
p/ os arquivos gerados; com tudo resolvido ele se recusa a sobrescrever.

Estrategia por alvo nao resolvido:
- alvo dentro da funcao do dispatcher: case/if no bloco apos o bctr
  (switch existente, if-chain existente ou switch novo no lugar do
  PPC_CALL_INDIRECT_FUNC) + label loc_ inserido se faltar. Override
  round20/fixes/ppc_recomp.<TU>.rodada20-jumptable-fix.cpp (copia da
  fonte linkada atual + edicoes; original intacto).
- alvo fora da funcao do dispatcher (tipico lwzx absoluto: case apos a
  tabela, dentro da funcao falsa que decodificou a tabela): fragmento
  sub_<alvo> em round20/fixes/ppc_recomp.round20-fragments.cpp copiando
  o corpo da funcao que contem o alvo, do alvo ate o fim dela
  (expandindo o inicio p/ tras se houver goto p/ antes do alvo, p/
  preservar loops; goto p/ fora da copia vira chamada de fragmento/
  sub_ mapeado + return, com fechamento recursivo) + entrada no
  mapping override round20/fixes/ppc_func_mapping.rodada20.cpp
  (GEN + entradas novas). Assim qualquer chamador resolve, nao so o
  dispatcher.

PC de cada instrucao reconstruido por contagem de comentarios de
instrucao a partir do inicio da funcao, validado contra os labels
loc_ existentes da funcao (mismatch = aborta o site).
"""
import importlib.util, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).parent))
import check_absolute_dispatchers as chk

b = chk.b
FIXES = ROOT / "round20/fixes"
MANUAL = ("rodada", "round", "ERROR")
INSTR_LINE = re.compile(r"^\t// (\S+)(?: (.*))?$")
LABEL_LINE = re.compile(r"^loc_([0-9A-Fa-f]+):")

def is_instr(line):
    m = INSTR_LINE.match(line)
    if not m:
        return False
    mn, ops = m.group(1), m.group(2) or ""
    if mn.startswith(MANUAL) or ops.startswith(":"):
        return False
    return bool(re.match(r"^[a-z][a-z0-9._]*$", mn) or mn in (".long", ".word"))

class FuncInfo:
    def __init__(self, tu_idx, tu, start, s, e):
        self.tu_idx, self.tu, self.start, self.s, self.e = tu_idx, tu, start, s, e
        self.pc_line = {}   # pc -> line index da instrucao
        self.labels = set()
        pc = start
        label_checks = []
        pending_labels = []
        for j in range(s, e):
            m = LABEL_LINE.match(tu.lines[j])
            if m:
                self.labels.add(int(m.group(1), 16))
                pending_labels.append(int(m.group(1), 16))
                continue
            if is_instr(tu.lines[j]):
                self.pc_line[pc] = j
                for lab in pending_labels:
                    label_checks.append(lab == pc)
                pending_labels = []
                pc += 4
        self.end_pc = pc
        self.label_ok = sum(label_checks)
        self.label_bad = len(label_checks) - self.label_ok

def build_index():
    tus, funcs = {}, []
    for i in range(403):
        src = b.OVERRIDE_SRC.get(i) or (
            ROOT / "build/patched/generated/ppc_recomp.330.cpp" if i == 330
            else b.GEN / f"ppc_recomp.{i}.cpp")
        tu = chk.TU(i, src)
        tus[i] = tu
        for start, s, e in tu.funcs:
            funcs.append(FuncInfo(i, tu, start, s, e))
    return tus, funcs

def main():
    mapped = chk.mapping_addrs()
    tus, funcs = build_index()
    by_start = {}
    for f in funcs:
        by_start.setdefault(f.start, []).append(f)
    sites = []
    for i in range(403):
        tu = tus[i]
        for j, l in enumerate(tu.lines):
            if l.strip() != "// bctr" or j not in tu.func_of_line:
                continue
            info, err = chk.analyze(tu, j, mapped)
            if info and info["unresolved"]:
                info["bctr_line"] = j
                sites.append(info)
    if not sites:
        print("nenhum site nao resolvido; nada a gerar (build.py ja aponta p/ fixes?)")
        return 0
    print(f"sites={len(sites)} alvos_unicos={len({t for s in sites for t in s['unresolved']})}")

    def containing(target, prefer_tu=None):
        cands = [f for f in funcs if f.start <= target < f.end_pc and target in f.pc_line]
        if not cands:
            return None
        cands.sort(key=lambda f: (f.tu_idx != prefer_tu, f.end_pc - f.start))
        return cands[0]

    # classifica alvos
    same_edits = {}    # tu -> list of (site, [targets])
    fragments = {}     # target -> FuncInfo contendo
    problems = []
    for s in sites:
        tu = tus[s["tu"]]
        disp = [f for f in funcs if f.tu_idx == s["tu"] and f.start == s["func"]]
        disp = disp[0] if disp else None
        for t in s["unresolved"]:
            if disp and t in disp.pc_line:
                if disp.label_bad:
                    problems.append(f"TU{s['tu']} func 0x{disp.start:08X} labels bad={disp.label_bad}")
                    continue
                same_edits.setdefault(s["tu"], []).append((s, t, disp))
            else:
                f = containing(t, prefer_tu=s["tu"])
                if f is None:
                    problems.append(f"alvo 0x{t:08X} TU{s['tu']} sem funcao contendo")
                elif f.label_bad:
                    problems.append(f"alvo 0x{t:08X} func 0x{f.start:08X} TU{f.tu_idx} labels bad={f.label_bad}")
                else:
                    fragments[t] = f
    if problems:
        print("PROBLEMAS:"); [print(" ", p) for p in problems]
        return 1
    print(f"same_func_edits={sum(len(v) for v in same_edits.values())} "
          f"em {len(same_edits)} TUs; fragmentos={len(fragments)}")

    # ---- fragmentos (com fechamento de goto externo) ----
    frag_bodies = {}
    queue = list(fragments.items())
    while queue:
        target, f = queue.pop()
        if target in frag_bodies:
            continue
        # expande inicio p/ tras ate fechar gotos internos
        start_pc = target
        while True:
            lo_line = f.pc_line[start_pc]
            body = f.tu.lines[lo_line:f.e]
            gotos = {int(x, 16) for x in re.findall(r"goto loc_([0-9A-Fa-f]+);", "\n".join(body))}
            earlier = [g for g in gotos if f.start <= g < start_pc and g in f.pc_line]
            if not earlier:
                break
            start_pc = min(earlier)
        lo_line = f.pc_line[start_pc]
        # fim: ultima linha '}' antes do fim da funcao
        hi = f.e - 1
        while hi > lo_line and f.tu.lines[hi].strip() != "}":
            hi -= 1
        body_lines = list(f.tu.lines[lo_line:hi])
        body_text = "\n".join(body_lines)
        gotos = {int(x, 16) for x in re.findall(r"goto loc_([0-9A-Fa-f]+);", body_text)}
        defined = {int(x, 16) for x in re.findall(r"^loc_([0-9A-Fa-f]+):", body_text, re.M)}
        # labels faltantes dentro da copia: inserir na linha da instrucao
        inserts = {}  # offset em body_lines -> [labels]
        for g in sorted(gotos - defined):
            if start_pc <= g < f.end_pc and g in f.pc_line:
                inserts.setdefault(f.pc_line[g] - lo_line, []).append(g)
        # goto externo: vira chamada + return; fechamento recursivo
        external = [g for g in gotos if g not in defined and g not in inserts.values()
                    and not (start_pc <= g < f.end_pc and g in f.pc_line)]
        # branch p/ meio de funcao gerado como // ERROR X + return:
        # vira chamada de fragmento X (fechamento), nao retorno seco.
        for x in re.findall(r"// ERROR ([0-9A-Fa-f]{8})", body_text):
            g = int(x, 16)
            if g not in mapped and g not in fragments and g not in frag_bodies:
                cf = containing(g)
                if cf is None:
                    print(f"PROBLEMA ERROR branch 0x{g:08X} do fragmento 0x{target:08X} sem funcao")
                    return 1
                fragments[g] = cf
                queue.append((g, cf))
            body_text = re.sub(rf"// ERROR {x}\n\treturn;",
                               f"sub_{g:08X}(ctx, base); return; // rodada20 ERROR-branch",
                               body_text)
        for g in external:
            if g not in mapped and g not in fragments and g not in frag_bodies:
                cf = containing(g)
                if cf is None:
                    print(f"PROBLEMA goto externo 0x{g:08X} do fragmento 0x{target:08X} sem funcao")
                    return 1
                fragments[g] = cf
                queue.append((g, cf))
            body_text = body_text.replace(
                f"goto loc_{g:08X};", f"{{ sub_{g:08X}(ctx, base); return; }}")
            body_text = body_text.replace(
                f"goto loc_{g:08x};", f"{{ sub_{g:08X}(ctx, base); return; }}")
        body_lines = body_text.split("\n")
        for off in sorted(inserts, reverse=True):
            for g in inserts[off]:
                body_lines.insert(off, f"loc_{g:08X}: // rodada20 fragmento")
        if start_pc < target and target not in defined:
            off = f.pc_line[target] - lo_line
            # offset pode ter mudado com inserts antes dele
            off += sum(len(v) for k, v in inserts.items() if k <= f.pc_line[target] - lo_line)
            body_lines.insert(off, f"loc_{target:08X}: // rodada20 entrada")
        decls = []
        if re.search(r"\btemp\b", body_text) and "PPCRegister temp" not in body_text:
            decls.append("\tPPCRegister temp{};")
        if re.search(r"\bea\b", body_text) and "uint32_t ea" not in body_text:
            decls.append("\tuint32_t ea{};")
        entry = [f"\tgoto loc_{target:08X}; // rodada20: entrada no meio da funcao"] \
            if start_pc < target else []
        frag_bodies[target] = (f, start_pc, decls, entry, body_lines)
    print(f"fragmentos_total_com_fechamento={len(frag_bodies)} "
          f"linhas_copiadas={sum(len(v[4]) for v in frag_bodies.values())} "
          f"maior={max((len(v[4]), hex(k)) for k, v in frag_bodies.items())}")

    FIXES.mkdir(parents=True, exist_ok=True)
    # ---- arquivo de fragmentos ----
    out = ['#include "ppc_recomp_shared.h"', "",
           "// Rodada 20: fragmentos de jump table sem mapping (ver",
           "// round20/check_absolute_dispatchers.py). Cada sub_<alvo> copia o",
           "// corpo da funcao que contem o alvo a partir dele (inicio expandido",
           "// p/ tras quando ha goto p/ antes do alvo). Entradas no mapping",
           "// override ppc_func_mapping.rodada20.cpp.", ""]
    for t in sorted(frag_bodies):
        out.append(f"PPC_EXTERN_FUNC(sub_{t:08X});")
    out.append("")
    for t in sorted(frag_bodies):
        f, start_pc, decls, entry, body = frag_bodies[t]
        out.append(f"// alvo 0x{t:08X}: dentro de sub_{f.start:08X} (TU{f.tu_idx}), "
                   f"copia desde 0x{start_pc:08X}")
        out.append(f'__attribute__((alias("__imp__sub_{t:08X}"))) PPC_WEAK_FUNC(sub_{t:08X});')
        out.append(f"PPC_FUNC_IMPL(__imp__sub_{t:08X}) {{")
        out.append("\tPPC_FUNC_PROLOGUE();")
        out.extend(decls); out.extend(entry); out.extend(body)
        out.append("}")
        out.append("")
    (FIXES / "ppc_recomp.round20-fragments.cpp").write_text("\n".join(out))

    # ---- mapping override ----
    gen_map = (b.GEN / "ppc_func_mapping.cpp").read_text()
    decls = "\n".join(f"PPC_EXTERN_FUNC(sub_{t:08X}); // rodada20" for t in sorted(frag_bodies))
    gen_map = gen_map.replace('#include "ppc_recomp_shared.h"',
                              '#include "ppc_recomp_shared.h"\n\n' + decls, 1)
    entries = "\n".join(f"\t{{ 0x{t:08X}, sub_{t:08X} }}, // rodada20 jump table"
                        for t in sorted(frag_bodies))
    gen_map = gen_map.replace("\t{ 0, nullptr }", entries + "\n\t{ 0, nullptr }", 1)
    (FIXES / "ppc_func_mapping.rodada20.cpp").write_text(gen_map)

    # ---- overrides same-func ----
    override_tus = []
    for tu_idx in sorted(same_edits):
        tu = tus[tu_idx]
        lines = list(tu.lines)
        edits = same_edits[tu_idx]
        # agrupa por site
        by_site = {}
        for s, t, disp in edits:
            by_site.setdefault(s["bctr_line"], (s, disp, []))[2].append(t)
        inserts = {}   # line -> [text] inseridos ANTES da linha
        replaces = {}  # line -> text
        for bctr_line, (s, disp, targets) in by_site.items():
            targets = sorted(set(targets))
            # labels faltantes
            for t in targets:
                if t not in disp.labels:
                    inserts.setdefault(disp.pc_line[t], []).append(
                        f"loc_{t:08X}: // rodada20 case jump table")
            # forma do bloco apos bctr
            blk = lines[bctr_line + 1:bctr_line + 8]
            blk_text = "\n".join(blk)
            if "switch (ctx.ctr.u32)" in blk_text:
                # insere cases antes do default: (procurar ate 1500 linhas)
                for k in range(bctr_line, min(len(lines), bctr_line + 1500)):
                    if "default:" in lines[k]:
                        for t in targets:
                            inserts.setdefault(k, []).append(
                                f"\tcase 0x{t:08X}: goto loc_{t:08X}; // rodada20")
                        break
                else:
                    print(f"PROBLEMA TU{tu_idx} switch sem default"); return 1
            elif "if (ctx.ctr.u32 ==" in blk_text:
                for k in range(bctr_line, bctr_line + 40):
                    if "PPC_CALL_INDIRECT_FUNC" in lines[k]:
                        for t in targets:
                            inserts.setdefault(k, []).append(
                                f"\tif (ctx.ctr.u32 == 0x{t:08X}) goto loc_{t:08X}; // rodada20")
                        break
            elif "PPC_CALL_INDIRECT_FUNC" in blk_text:
                for k in range(bctr_line, bctr_line + 8):
                    if "PPC_CALL_INDIRECT_FUNC" in lines[k]:
                        cases = "\n".join(
                            f"\tcase 0x{t:08X}: goto loc_{t:08X}; // rodada20" for t in targets)
                        replaces[k] = ("\tswitch (ctx.ctr.u32) { // rodada20 jump table\n"
                                       + cases +
                                       "\n\tdefault: PPC_CALL_INDIRECT_FUNC(ctx.ctr.u32); break;\n\t}")
                        break
            else:
                print(f"PROBLEMA TU{tu_idx} line {bctr_line+1} forma desconhecida: {blk_text[:200]}")
                return 1
        for line_no in sorted(set(inserts) | set(replaces), reverse=True):
            if line_no in replaces:
                lines[line_no] = replaces[line_no]
            for txt in reversed(inserts.get(line_no, [])):
                lines.insert(line_no, txt)
        dst = FIXES / f"ppc_recomp.{tu_idx}.rodada20-jumptable-fix.cpp"
        dst.write_text("\n".join(lines))
        override_tus.append(tu_idx)
        print(f"TU{tu_idx} override {dst.name} sites={len(by_site)} "
              f"alvos={sum(len(v[2]) for v in by_site.values())}")
    print("OVERRIDE_TUS", override_tus)
    print("FRAGMENTS", len(frag_bodies))
    return 0

if __name__ == "__main__":
    sys.exit(main())
