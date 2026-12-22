#!/usr/bin/env python3
"""Gera fonte corrigido movendo labels manuais WRONG para o PC certo.

Padrao v192: original preservado; saida em fixes/ppc_recomp.<n>.v193-
jumptable-fix.cpp (+ .diff). So move a linha `loc_<PC>:` para imediatamente
antes do comentario da instrucao cujo PC verificado (ancoras confiaveis,
segmento fechado) e exatamente <PC>. Recusa (sem chutar) se: label nao for
inserido manualmente, ocorrencia da instrucao alvo nao for unica na funcao,
ou segmento nao estiver verificado. Nenhuma outra linha muda -- o multiset
de linhas do arquivo e identico ao original.
"""
import difflib, hashlib, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_dispatchers as cd


def make_fix(obj):
    src = cd.linked_source(obj)
    lines = src.read_text(errors="ignore").splitlines(keepends=True)
    plain = [l.rstrip("\n") for l in lines]
    funcs = cd.parse_functions(plain)
    trusted = cd.gen_labels_by_func(obj)
    result = cd.check_object(obj)
    wrong = []
    for d in result["dispatchers"]:
        if not d["manual"]:
            continue
        for e in d["entries"]:
            if e["verdict"] == "WRONG":
                wrong.append((d["func"], e))
    if not wrong:
        print(f"obj {obj}: nenhum label WRONG, nada a gerar")
        return None
    moves = []  # (label_line0, insn_line0, target)
    seen = set()
    for func, e in wrong:
        target = e["label"]
        if target in seen:
            continue
        seen.add(target)
        if e.get("origin") != "inserted":
            raise SystemExit(f"{target:#x}: origem {e.get('origin')}, nao movo")
        s, en = next((s, en) for a, s, en in funcs if a == func)
        fc = cd.FuncCheck(plain, func, s, en, trusted.get(func, set()))
        occ = [i for i, pc in fc.insn_pc.items()
               if pc == target and fc.segment_verified(i) is True]
        if len(occ) != 1:
            raise SystemExit(f"{target:#010x}: {len(occ)} ocorrencias "
                             f"verificadas da instrucao alvo; nao chuto")
        moves.append((e["label_line"] - 1, occ[0], target))
    out = list(lines)
    # remove labels (de tras p/ frente) e reinsere antes do comentario alvo;
    # indices de insercao ajustados pelas remocoes anteriores a eles.
    removed = sorted(m[0] for m in moves)
    label_text = {m[2]: lines[m[0]] for m in moves}
    for li in sorted(removed, reverse=True):
        del out[li]
    for _, insn_line, target in sorted(moves, key=lambda m: m[1], reverse=True):
        adj = insn_line - sum(1 for r in removed if r < insn_line)
        out.insert(adj, label_text[target])
    assert sorted(out) == sorted(lines), "multiset de linhas mudou!"
    dst = cd.FIXES / f"ppc_recomp.{obj}.v193-jumptable-fix.cpp"
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_text("".join(out))
    diff = "".join(difflib.unified_diff(
        lines, out, fromfile=f"a/{src.name}", tofile=f"b/{dst.name}"))
    (cd.FIXES / f"ppc_recomp.{obj}.v193-jumptable-fix.diff").write_text(diff)
    sha = hashlib.sha256(dst.read_bytes()).hexdigest()
    print(f"obj {obj}: {len(moves)} labels movidos "
          f"{[hex(m[2]) for m in moves]}")
    print(f"  {dst} sha256={sha} bytes={dst.stat().st_size}")
    print(f"  diff: {len(diff.splitlines())} linhas")
    return dst


if __name__ == "__main__":
    objs = [int(x) for x in sys.argv[1:]] or [340]
    for o in objs:
        make_fix(o)
