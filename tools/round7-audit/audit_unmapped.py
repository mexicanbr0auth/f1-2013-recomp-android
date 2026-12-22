#!/usr/bin/env python3
"""Auditoria da classe UNMAPPED PPC CALL (F1 2013 recomp Android, rodada 7B).

Pergunta: depois do stall v197 (target=0x82EEC8AC, lr=0x82EEC82C), quantos
outros alvos nao mapeados esperam, de que classe, e quais provavelmente vem
logo em seguida no caminho boot/menu?

Fontes (somente leitura; nada de producao e alterado):
  - Fontes PPC EFETIVAMENTE linkados: espelho de OVERRIDE_SRC + 330 patchado
    de build/build.py sobre o generated autoritativo
    extracted/case-f1-2013/analysis/arm64-labels.rMqvQ6/generated/
    (403 ppc_recomp.*.cpp + ppc_func_mapping.cpp).
  - jump-tables.toml autoritativo + jump-tables-v130.toml (2 switches manuais
    do objeto 342) + f1-2013.toml (funcoes extras de config).
  - integration/runner/diag-runner-v197.cpp: mappings extras do runner
    (push_back com endereco literal).
  - Logs antigos em extracted/ (busca por "UNMAPPED PPC CALL") e presenca de
    imagem/XEX no repo (mapped_guest.bin / default.xex): sem imagem, o
    conteudo das tabelas de ponteiros (.rdata/vtables) NAO e enumeravel;
    o script diz isso em vez de inventar alvos.

Metodo:
  1. Mapping: inventario (sub_*, imports __imp__*, save/rest, _xstart),
     impls linkadas, alvos de bl direto, labels loc_*.
  2. PC de cada instrucao reconstruido por funcao (comentario de instrucao
     = 4 bytes, ancoras = inicio da funcao, labels e ctx.lr); divergencias
     contadas, label sempre vence (resync).
  3. Sites indiretos bctr/bctrl/blrl: cobertura por dispatcher manual/toml
     (if ctx.ctr== / switch logo apos o bctr) e proveniencia do mtctr por
     rastreio de definicao linear na funcao (const / tabela byte|half|abs
     com base constante / load de ponteiro TOC|stack|objeto / outro).
     Jump table descoberta sem dispatcher = alvo meio-de-funcao garantido
     fora do mapping (case nao e entrada de mapping) -> UNMAPPED se atingido.
  4. Candidatos a case de cada jump table descoberta: PCs na regiao
     alcancavel (base..base+offset maximo) precedidos de branch
     incondicional/blr/bctr ou label nao referenciado, fora do mapping.
     Heuristica declarada: sem a tabela guest nao da p/ saber quais cases
     existem de fato; a lista e teto, nao enumeracao.
  5. Constantes de endereco de codigo (lis/addi/ori/oris/li/mr, propagacao
     linear, volateis limpos em call): uso como valor de store, mtctr,
     argumento de call, retorno, base de load/store, soma com indice
     (base de jump table), comparacao. Fora do mapping + uso
     store/mtctr/arg/retorno = candidato a ponteiro de funcao faltante.
  6. Priorizacao boot/menu: BFS no grafo de chamadas diretas (bl + tail b
     p/ outra impl) a partir de _xstart (0x82AFC298). Distancia e proxy,
     nao prova de ordem de execucao; funcao so alcancavel via indireto
     fica sem distancia (declarado).

Uso: audit_unmapped.py [--json audit.json] [--top N]
Exit 0 sempre (auditoria, nao gate); numeros no stdout + JSON.
"""
import argparse, bisect, collections, json, re, sys
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]          # raiz do repo
EXT = Path(os.environ.get("F1_EXTRACTED_DIR", ROOT / "generated"))  # insumos gerados locais, fora do repo
GEN = EXT / "case-f1-2013/analysis/arm64-labels.rMqvQ6/generated"
PATCHES = EXT / "case-f1-2013/analysis/title-startup-patches"
AUDITD = EXT / "ci-workspace/productivity-audit-20261214"
# Espelho de build/build.py (OVERRIDE_SRC + patched_330).
OVERRIDE_SRC = {
    226: PATCHES / "ppc_recomp.226.v84.cpp",
    328: PATCHES / "ppc_recomp.328.v82.cpp",
    329: PATCHES / "ppc_recomp.329.v63.cpp",
    332: AUDITD / "ppc_recomp.332.v177-thread-correlation.cpp",
    334: AUDITD / "ppc_recomp.334.v186-exact-ea.cpp",
    336: PATCHES / "ppc_recomp.336.v87.cpp",
    338: AUDITD / "ppc_recomp.338.v186-overlap-ea.cpp",
    339: AUDITD / "ppc_recomp.339.v133-list-store-watch.cpp",
    340: ROOT / "dispatchers/fixes/ppc_recomp.340.v193-jumptable-fix.cpp",
    341: PATCHES / "ppc_recomp.341.v83.cpp",
    342: AUDITD / "ppc_recomp.342.v130-two-jumptables.cpp",
    330: ROOT / "build/patched/generated/ppc_recomp.330.cpp",
}
IMAGE_BASE, IMAGE_SIZE = 0x82000000, 0x14B0000
CODE_BASE, CODE_SIZE = 0x82200000, 0xF8F4F4
CODE_END = CODE_BASE + CODE_SIZE
STALL_TARGET, STALL_LR = 0x82EEC8AC, 0x82EEC82C
XSTART = 0x82AFC298

RE_MAP = re.compile(r"\{\s*(0x[0-9A-Fa-f]+),\s*([A-Za-z_][\w]*)\s*\}")
RE_FUNC = re.compile(r"PPC_FUNC_IMPL\(__imp__sub_([0-9A-Fa-f]{8})\)")
RE_FUNC_XSTART = re.compile(r"PPC_FUNC_IMPL\(__imp___xstart\)")
RE_LABEL = re.compile(r"^loc_([0-9A-Fa-f]{8}):$")
RE_LR = re.compile(r"ctx\.lr\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
RE_GOTO = re.compile(r"goto (loc_[0-9A-Fa-f]{8});")
RE_INSN = re.compile(r"^\s*// (\.[a-z]+|[a-z][a-z0-9]*(?:\.[a-z0-9]*)?[+\-]?)(?:(?::|\s)\s*(.*?))?\s*$")
RE_REG = re.compile(r"^r(\d+)$")
NON_INSN = {"error"}
VOLATILE = {0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12}
# Mnemonicos que NAO escrevem no primeiro operando rN.
NO_WRITE = {"stw", "stwu", "stb", "sth", "std", "stfd", "stfs", "stvx",
            "cmpwi", "cmplwi", "cmpw", "cmplw", "cmpd", "cmpld", "mtctr",
            "mtlr", "mtcrf", "mtmsrd", "mtspr", "b", "bl", "blr", "bctr",
            "bctrl", "blrl", "tw", "twi", "dcbf", "dcbst", "dcbt", "icbi",
            "sync", "eieio", "nop", "isync", "stwx", "stbx", "sthx", "stdx"}
BRANCH_COND = re.compile(r"^b(eq|ne|lt|gt|le|ge|dnz|dz|so|ns|un|nu)")


def hx(a):
    return f"0x{a:08X}"


def parse_operands(ops):
    """'r12,r12,17744' / 'r11,132(r30)' / 'cr6,r11,0' -> lista de tokens."""
    if not ops:
        return []
    ops = ops.split(":")[0].strip()  # sufixo manual apos ':'
    out, depth, cur = [], 0, ""
    for ch in ops:
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip()); cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def reg_of(tok):
    m = RE_REG.match(tok or "")
    return int(m.group(1)) if m else None


def mem_parts(tok):
    """'132(r30)' -> (132, 30); '-8(r1)' -> (-8, 1); senao None."""
    m = re.match(r"^(-?\d+)\(r?(\d+)\)$", tok or "")
    return (int(m.group(1)), int(m.group(2))) if m else None


def imm_of(tok):
    try:
        return int(tok, 0)
    except (TypeError, ValueError):
        return None


class Func:
    __slots__ = ("obj", "addr", "insns", "labels", "goto_refs", "end_pc",
                 "pc_mismatch", "lr_mismatch", "direct_calls", "tail_calls")

    def __init__(self, obj, addr):
        self.obj, self.addr = obj, addr
        self.insns = []        # (pc, mnem, operands_str, line_no)
        self.labels = {}       # addr -> pc reconstruido na posicao do label
        self.goto_refs = set()
        self.end_pc = addr
        self.pc_mismatch = 0
        self.lr_mismatch = 0
        self.direct_calls = set()
        self.tail_calls = set()


def parse_file(obj, path):
    """Funcoes com PC reconstruido; retorna (funcs, dispatcher_entries)."""
    lines = path.read_text(errors="ignore").splitlines()
    funcs, cur, pc = [], None, 0
    dispatch = []  # (func_addr, [alvos], forma, linha)
    for i, line in enumerate(lines):
        m = RE_FUNC.search(line)
        if m or RE_FUNC_XSTART.search(line):
            cur = Func(obj, int(m.group(1), 16) if m else XSTART); pc = cur.addr
            funcs.append(cur)
            continue
        if cur is None:
            continue
        if line.startswith("}"):
            cur.end_pc = pc; cur = None
            continue
        st = line.strip()
        m = RE_LABEL.match(st)
        if m:
            lab = int(m.group(1), 16)
            if lab != pc:
                cur.pc_mismatch += 1
            cur.labels[lab] = pc
            pc = lab  # label vence
            continue
        for g in RE_GOTO.findall(line):
            cur.goto_refs.add(int(g[4:], 16))
        m = RE_LR.search(line)
        if m and cur.insns and cur.insns[-1][1] in ("bl", "bctrl"):
            if int(m.group(1), 16) != pc:
                cur.lr_mismatch += 1
        m = RE_INSN.match(line)
        if m and m.group(1) not in NON_INSN:
            mn, ops = m.group(1), (m.group(2) or "")
            cur.insns.append((pc, mn, ops, i + 1))
            pc += 4
            if mn == "bl":
                t = imm_of(parse_operands(ops)[0]) if ops else None
                if t is not None:
                    cur.direct_calls.add(t & 0xFFFFFFFF)
            elif mn == "b":
                t = imm_of(parse_operands(ops)[0]) if ops else None
                if t is not None:
                    cur.tail_calls.add(t & 0xFFFFFFFF)
    if cur is not None:
        cur.end_pc = pc
    # Dispatchers: if/switch logo apos bctr (cobertura) - coletado no scan
    # principal via linhas; aqui so devolve funcs.
    return funcs, lines


def load_toml_switches(path):
    import tomllib
    data = tomllib.loads(path.read_text())
    return data.get("switch", [])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", default=str(Path(__file__).parent / "audit.json"))
    ap.add_argument("--top", type=int, default=25)
    args = ap.parse_args()

    # ---------- mapping ----------
    pairs = [(int(a, 16), n) for a, n in
             RE_MAP.findall((GEN / "ppc_func_mapping.cpp").read_text())]
    mapping = dict(pairs)
    map_set = set(mapping)
    kinds = collections.Counter()
    for a, n in pairs:
        if n.startswith("sub_"):
            kinds["sub"] += 1
        elif n.startswith("__imp__"):
            kinds["import_hle"] += 1
        elif n == "_xstart":
            kinds["xstart"] += 1
        else:
            kinds["save_rest"] += 1
    imports = {a: n[7:] for a, n in pairs if n.startswith("__imp__")}

    # mappings extras do runner v197 (literais)
    runner = (ROOT / "integration/runner/diag-runner-v197.cpp").read_text(errors="ignore")
    runner_extra = sorted({int(x, 16) for x in
                           re.findall(r"mappings\.push_back\(\{(0x[0-9A-Fa-f]+),", runner)})
    runner_named = sorted(set(re.findall(
        r"mappings\.push_back\(\{([a-z_][\w:]*),", runner)))
    effective = map_set | set(runner_extra)

    # ---------- fontes linkadas ----------
    all_funcs, file_lines = [], {}
    for obj in range(403):
        p = OVERRIDE_SRC.get(obj, GEN / f"ppc_recomp.{obj}.cpp")
        funcs, lines = parse_file(obj, p)
        all_funcs.extend(funcs)
        file_lines[obj] = lines
    impls = {f.addr for f in all_funcs}
    labels_all = set()
    for f in all_funcs:
        labels_all |= set(f.labels)
    direct_targets = set()
    for f in all_funcs:
        direct_targets |= f.direct_calls
    # extents p/ classificar meio-de-funcao vs gap
    extents = sorted((f.addr, f.end_pc, f.obj) for f in all_funcs
                     if f.end_pc > f.addr)
    ext_starts = [e[0] for e in extents]

    def containing(addr):
        i = bisect.bisect_right(ext_starts, addr) - 1
        best = None
        for j in range(max(0, i - 4), min(len(extents), i + 1)):
            s, e, o = extents[j]
            if s <= addr < e and (best is None or e - s < best[1] - best[0]):
                best = (s, e, o)
        return best

    # ---------- grafo de chamadas + BFS ----------
    edges = {}
    for f in all_funcs:
        tgt = set(f.direct_calls)
        tgt |= {t for t in f.tail_calls if t in impls and t != f.addr}
        edges.setdefault(f.addr, set()).update(tgt)
    dist = {XSTART: 0}
    frontier = [XSTART]
    while frontier:
        nxt = []
        for u in frontier:
            for v in edges.get(u, ()):
                if v not in dist:
                    dist[v] = dist[u] + 1
                    nxt.append(v)
        frontier = nxt
    stall_func = containing(STALL_TARGET)
    # proximidade do stall: forward (callees) e reverse (ancestrais) no
    # grafo direto; indegree = quantas funcs chamam direto.
    def bfs_from(start, graph):
        d = {start: 0}; fr = [start]
        while fr:
            nx = []
            for u in fr:
                for v in graph.get(u, ()):
                    if v not in d:
                        d[v] = d[u] + 1; nx.append(v)
            fr = nx
        return d
    rev_edges = collections.defaultdict(set)
    indegree = collections.Counter()
    for u, vs in edges.items():
        for v in vs:
            rev_edges[v].add(u); indegree[v] += 1
    stall_addr = stall_func[0] if stall_func else None
    dist_fwd_stall = bfs_from(stall_addr, edges) if stall_addr else {}
    dist_rev_stall = bfs_from(stall_addr, rev_edges) if stall_addr else {}

    # ---------- scan principal: indiretos + constantes ----------
    sites = []          # bctr/bctrl/blrl
    const_uses = []     # (valor, uso, func, pc, detalhe)
    unref_labels = []   # (label, func, obj)
    for f in all_funcs:
        lines = file_lines[f.obj]
        const = {}      # reg -> valor
        const_partial = set()  # reg so com lis (metade alta)
        rdef = {}       # reg -> (mnem, operands, pc, const_val, base_const)
        insns = f.insns
        for k, (pc, mn, ops, ln) in enumerate(insns):
            o = parse_operands(ops)
            dest = reg_of(o[0]) if o else None

            def note_const_use(reg, use, detail=""):
                v = const.get(reg)
                if v is not None and CODE_BASE <= v < CODE_END:
                    if reg in const_partial:
                        use = "partial_" + use
                    const_uses.append((v, use, f.addr, pc, detail))

            # --- usos de constante ---
            if mn in ("stw", "stwu", "stb", "sth", "std", "stfd", "stfs") and len(o) >= 2:
                if dest is not None:
                    note_const_use(dest, "store_value")
                mp = mem_parts(o[1])
                if mp:
                    note_const_use(mp[1], "store_base")
            elif mn.startswith("st") and mn.endswith("x") and len(o) >= 3:
                if dest is not None:
                    note_const_use(dest, "store_value")
            elif mn in ("lwz", "lbz", "lhz", "lha", "ld", "lfd", "lfs",
                        "lwzu", "lbzu", "lhzu") and len(o) >= 2:
                mp = mem_parts(o[1])
                if mp:
                    note_const_use(mp[1], "load_base")
            elif mn in ("cmpwi", "cmplwi") and o:
                # forma cmpwi rS,imm ou cmpwi crN,rS,imm
                r = reg_of(o[-2]) if len(o) >= 2 else None
                if r is not None:
                    note_const_use(r, "compare")
            elif mn in ("cmpw", "cmplw") and len(o) >= 2:
                for tok in o[-2:]:
                    r = reg_of(tok)
                    if r is not None:
                        note_const_use(r, "compare")
            elif mn == "add" and len(o) >= 3:
                ra, rb = reg_of(o[1]), reg_of(o[2])
                if ra is not None and rb is not None:
                    if ra in const and rb not in const:
                        note_const_use(ra, "add_index")
                    if rb in const and ra not in const:
                        note_const_use(rb, "add_index")
            if mn in ("bl", "bctrl"):
                for r in range(3, 11):
                    note_const_use(r, "call_arg", ops)
            if mn == "blr":
                note_const_use(3, "return_value")

            # --- site indireto ---
            if mn in ("bctr", "bctrl", "blrl"):
                # cobertura: proximas linhas nao vazias apos o comentario
                nxt = [x.strip() for x in lines[ln:ln + 10] if x.strip()]
                covered = False
                for x in nxt[:7]:
                    if x.startswith("if (ctx.ctr.u32 ==") or x.startswith("switch (ctx."):
                        covered = True; break
                    if "PPC_CALL_INDIRECT_FUNC" in x or x == "return;":
                        break
                entries = 0
                if covered:
                    for j in range(ln, min(len(lines), ln + 4000)):
                        stj = lines[j].strip()
                        if "if (ctx.ctr.u32 ==" in stj or re.match(r"case (?:0x[0-9A-Fa-f]+|\d+):", stj):
                            entries += 1
                        elif entries and (stj.startswith("default:")
                                          or "PPC_CALL_INDIRECT_FUNC" in stj):
                            break
                # mtctr fonte (insn anterior na janela)
                src = None
                for pc2, mn2, ops2, ln2 in reversed(insns[max(0, k - 6):k]):
                    if mn2 == "mtctr":
                        src = reg_of(parse_operands(ops2)[0])
                        break
                    if mn2 == "mtlr":
                        src = reg_of(parse_operands(ops2)[0])
                        break
                kind, table, base, bound = classify_site(
                    src, const, rdef, insns, k)
                sites.append({
                    "obj": f.obj, "func": f.addr, "pc": pc, "mnem": mn,
                    "covered": covered, "entries": entries, "kind": kind,
                    "table": table, "base": base, "bound": bound,
                    "dist": dist.get(f.addr),
                    "dist_fwd_stall": dist_fwd_stall.get(f.addr),
                    "dist_rev_stall": dist_rev_stall.get(f.addr),
                    "indegree": indegree.get(f.addr, 0),
                    "target_mapped": (base in effective) if kind == "const_target" and base else None,
                })

            # --- atualiza const/rdef ---
            new_const, base_const = None, None
            if mn == "lis" and dest is not None and len(o) >= 2:
                v = imm_of(o[1])
                if v is not None:
                    new_const = ((v & 0xFFFF) << 16) & 0xFFFFFFFF
            elif mn == "li" and dest is not None and len(o) >= 2:
                v = imm_of(o[1])
                if v is not None:
                    new_const = v & 0xFFFFFFFF
            elif mn in ("addi", "addic", "addic.") and dest is not None and len(o) >= 3:
                ra, v = reg_of(o[1]), imm_of(o[2])
                if ra in const and v is not None:
                    new_const = (const[ra] + v) & 0xFFFFFFFF
                elif ra == 0 and v is not None:
                    new_const = v & 0xFFFFFFFF
            elif mn in ("ori", "oris") and dest is not None and len(o) >= 3:
                ra, v = reg_of(o[1]), imm_of(o[2])
                if ra in const and v is not None:
                    new_const = (const[ra] | ((v & 0xFFFF) << (16 if mn == "oris" else 0))) & 0xFFFFFFFF
            elif mn in ("mr", "mr.") and dest is not None and len(o) >= 2:
                ra = reg_of(o[1])
                if ra in const:
                    new_const = const[ra]
            elif mn == "add" and dest is not None and len(o) >= 3:
                ra, rb = reg_of(o[1]), reg_of(o[2])
                if ra in const and rb in const:
                    new_const = (const[ra] + const[rb]) & 0xFFFFFFFF
            if mn in ("lwzx", "lbzx", "lhzx", "lhax", "lwz", "lbz", "lhz", "ld") and dest is not None:
                # base constante da tabela/objeto, p/ proveniencia
                if mn.endswith("x") and len(o) >= 3:
                    ra = reg_of(o[1])
                    base_const = const.get(ra) if ra is not None else None
                elif len(o) >= 2:
                    mp = mem_parts(o[1])
                    if mp and mp[1] in const:
                        base_const = (const[mp[1]] + mp[0]) & 0xFFFFFFFF
            if dest is not None and mn not in NO_WRITE and not BRANCH_COND.match(mn):
                snap = {r: const[r] for r in
                        (reg_of(t) for t in o[1:]) if r in const}
                if new_const is not None:
                    const[dest] = new_const
                    if mn == "lis" or (mn in ("mr", "mr.") and len(o) >= 2
                                       and reg_of(o[1]) in const_partial):
                        const_partial.add(dest)
                    else:
                        const_partial.discard(dest)
                else:
                    const.pop(dest, None)
                    const_partial.discard(dest)
                rdef[dest] = (mn, o, pc, new_const, base_const, snap, rdef.get(dest))
            if mn in ("bl", "bctrl", "blrl"):
                for r in VOLATILE:
                    const.pop(r, None)
                    const_partial.discard(r)
                    rdef.pop(r, None)
                rdef[3] = ("call_return", [], pc, None, None, {}, None)
        # labels nao referenciados nesta funcao
        for lab in f.labels:
            if lab not in f.goto_refs:
                unref_labels.append((lab, f.addr, f.obj))

    # ---------- candidatos a case das jump tables descobertas ----------
    func_by_addr = {}
    for f in all_funcs:
        func_by_addr.setdefault(f.addr, f)
    jt_kinds = {"jump_table_byte", "jump_table_half", "jump_table_abs"}
    for s in sites:
        s["candidates"] = []
        if s["covered"] or s["kind"] not in jt_kinds or s["mnem"] != "bctr":
            continue
        f = func_by_addr[s["func"]]
        if s["kind"] == "jump_table_byte" and s["base"] is not None:
            lo, hi = s["base"], s["base"] + 0x3FC
        elif s["kind"] == "jump_table_half" and s["base"] is not None:
            lo, hi = s["base"], s["base"] + 0x1000
        else:  # abs: sem tabela, regiao = resto da funcao apos o bctr
            lo, hi = s["pc"] + 4, min(f.end_pc, s["pc"] + 0x1000)
        cands = set()
        tbl_lo = s["table"] if s["kind"] == "jump_table_abs" else None
        tbl_hi = (tbl_lo + 4 * ((s["bound"] or 0) + 1)) if tbl_lo else None
        for k, (pc, mn, ops, ln) in enumerate(f.insns):
            if not (lo <= pc <= hi) or pc in effective:
                continue
            if tbl_lo is not None and tbl_lo <= pc < max(tbl_hi, tbl_lo + 4):
                continue  # entradas da tabela abs decodificadas como insn fake
            prev = f.insns[k - 1][1] if k else None
            if pc == s["pc"] + 4 or prev in ("b", "blr", "bctr", "blrl") \
                    or (pc in f.labels and pc not in f.goto_refs):
                cands.add(pc)
        s["candidates"] = sorted(cands)

    # Recuperacao exata das tabelas abs embutidas: as entradas da tabela
    # (enderecos guest) foram decodificadas pelo recompilador como insns
    # fake apos o bctr; re-encodificar a insn fake devolve o alvo exato,
    # sem precisar da imagem. Validacao: nos sites cobertos pelo toml,
    # os alvos recuperados devem bater com os labels do toml.
    global_by_pc = {}
    for f in all_funcs:
        for pc, mn, ops, ln in f.insns:
            global_by_pc.setdefault(pc, (mn, ops))
    abs_recovery = {"sites": 0, "entries": 0, "recovered": 0,
                    "unrecovered_mnem": collections.Counter(),
                    "targets_in_mapping": 0, "targets_unique": set(),
                    "covered_sites_checked": 0, "covered_match_toml": 0}
    for s in sites:
        if s["kind"] != "jump_table_abs" or s["mnem"] != "bctr" \
                or s["table"] is None or s["bound"] is None:
            continue
        by_pc = global_by_pc  # tabela pode ser a proxima impl fake
        targets = []
        for i in range(s["bound"] + 1):
            pc = s["table"] + 4 * i
            if not s["covered"]:
                abs_recovery["entries"] += 1
            if pc not in by_pc:
                if not s["covered"]:
                    abs_recovery["unrecovered_mnem"]["<sem_insn>"] += 1
                continue
            mn, ops = by_pc[pc]
            w = encode_word(mn, ops, pc)
            if w is None:
                if not s["covered"]:
                    abs_recovery["unrecovered_mnem"][mn] += 1
                    abs_recovery.setdefault("unrecovered_examples", []).append(
                        [hx(pc), mn, ops])
            else:
                targets.append(w)
        s["recovered_targets"] = targets
        if not s["covered"]:
            abs_recovery["sites"] += 1
            abs_recovery["recovered"] += len(targets)
            abs_recovery["targets_unique"] |= set(targets)
            abs_recovery["targets_in_mapping"] += sum(
                1 for t in targets if t in effective)
    # ---------- toml ----------
    toml_auth = load_toml_switches(
        EXT / "case-f1-2013/analysis/arm64-labels.rMqvQ6/jump-tables.toml")
    toml_v130 = load_toml_switches(AUDITD / "jump-tables-v130.toml")
    cfg = load_toml_switches(EXT / "case-f1-2013/analysis/arm64-labels.rMqvQ6/f1-2013.toml") \
        if False else None
    import tomllib
    cfg_data = tomllib.loads(
        (EXT / "case-f1-2013/analysis/arm64-labels.rMqvQ6/f1-2013.toml").read_text())
    cfg_funcs = cfg_data.get("main", {}).get("functions", [])

    def toml_stats(tables):
        labs = [int(x) for t in tables for x in t.get("labels", [])]
        return {
            "switches": len(tables), "label_entries": len(labs),
            "unique_labels": len(set(labs)),
            "labels_in_mapping": sum(1 for x in set(labs) if x in map_set),
            "labels_as_loc": sum(1 for x in set(labs) if x in labels_all),
            "labels_not_loc": sorted(hx(x) for x in set(labs) if x not in labels_all),
            "bases": [hx(int(t["base"])) for t in tables],
        }

    # ---------- imagem/logs no repo ----------
    image_candidates = [str(p.relative_to(ROOT)) for p in
                        list(ROOT.rglob("mapped_guest.bin")) +
                        list(ROOT.rglob("default.xex")) +
                        list(ROOT.rglob("selected_title.xex"))]
    unmapped_log_hits = []
    for p in list((EXT / "ci-workspace").rglob("*.log")) + \
            list((EXT / "case-f1-2013/analysis/renderer-host-integration-v189").rglob("*.log")):
        try:
            for line in p.read_text(errors="ignore").splitlines():
                if "UNMAPPED PPC CALL" in line:
                    unmapped_log_hits.append((str(p.relative_to(ROOT)), line.strip()))
        except OSError:
            pass

    toml_by_base = {int(t["base"]): [int(x) for x in t.get("labels", [])]
                    for t in toml_auth}
    for s in sites:
        if s.get("recovered_targets") is not None and s["covered"]:
            # base do toml = PC do lis (bctr-0x14 tipico); procura por tabela
            for base, labs in toml_by_base.items():
                if abs(base - s["pc"]) <= 0x20:
                    abs_recovery["covered_sites_checked"] += 1
                    if s["recovered_targets"] == labs[:len(s["recovered_targets"])]:
                        abs_recovery["covered_match_toml"] += 1
                    break
    abs_recovery["targets_unique"] = len(abs_recovery["targets_unique"])
    abs_recovery["unrecovered_mnem"] = dict(
        abs_recovery["unrecovered_mnem"].most_common(12))

    # ---------- constantes: classificacao ----------
    const_by_value = collections.defaultdict(list)
    for v, use, func, pc, detail in const_uses:
        const_by_value[v].append((use, func, pc, detail))
    const_classes = collections.Counter()
    const_candidates = []
    for v, uses in const_by_value.items():
        use_set = {u[0] for u in uses}
        if all(u[0].startswith("partial_") for u in uses):
            cls = "parcial_lis_falso_positivo"
        elif v in effective:
            cls = "mapeado"
        elif v in imports:
            cls = "import"
        elif use_set <= {"add_index"}:
            cls = "base_jump_table"
        elif use_set <= {"load_base", "store_base", "compare"}:
            cls = "dado_ou_falso_positivo"
        elif use_set & {"store_value", "mtctr", "call_arg", "return_value"}:
            cont = containing(v)
            if v in labels_all:
                cls = "meio_funcao_com_label"
            elif cont:
                cls = "meio_funcao_sem_label"
            else:
                cls = "funcao_faltante_ou_dado_em_gap"
            const_candidates.append({
                "value": v, "class": cls, "uses": sorted(use_set),
                "sites": len(uses),
                "funcs": sorted({u[1] for u in uses}),
                "dist_min": min((dist[u[1]] for u in uses if u[1] in dist),
                                default=None),
                "containing": cont[0] if cont else None,
            })
        else:
            cls = "outro"
        const_classes[cls] += 1
    const_candidates.sort(key=lambda c: (c["dist_min"] is None,
                                         c["dist_min"] or 0, -c["sites"]))

    # ---------- resumo sites ----------
    site_counts = collections.Counter(
        (s["mnem"], "covered" if s["covered"] else "uncovered", s["kind"])
        for s in sites)
    uncovered_jt = [s for s in sites if not s["covered"]
                    and s["kind"] in jt_kinds and s["mnem"] == "bctr"]
    uncovered_jt_bctrl = [s for s in sites if not s["covered"]
                          and s["kind"] in jt_kinds and s["mnem"] == "bctrl"]
    covered_sites = [s for s in sites if s["covered"]]
    cand_total = sum(len(s["candidates"]) for s in uncovered_jt)
    cand_unique = len({c for s in uncovered_jt for c in s["candidates"]})
    stall_site = [s for s in sites if s["func"] == (stall_func[0] if stall_func else None)
                  and s["kind"] in jt_kinds]
    ranked_jt = sorted(uncovered_jt,
                       key=lambda s: (s["dist"] is None, s["dist"] or 0,
                                      s["bound"] if s["bound"] is not None else 999))
    def stall_key(s):
        prox = [d for d in (s["dist_fwd_stall"], s["dist_rev_stall"]) if d is not None]
        return (0 if s["func"] == stall_addr else 1,
                min(prox) if prox else 999,
                s["dist"] if s["dist"] is not None else 999,
                abs(s["obj"] - 326))
    ranked_stall = sorted(uncovered_jt, key=stall_key)

    def site_json(s):
        return {"obj": s["obj"], "func": hx(s["func"]), "pc": hx(s["pc"]),
                "kind": s["kind"], "table": hx(s["table"]) if s["table"] else None,
                "base": hx(s["base"]) if s["base"] else None,
                "bound": s["bound"], "dist": s["dist"],
                "dist_fwd_stall": s["dist_fwd_stall"],
                "dist_rev_stall": s["dist_rev_stall"],
                "indegree": s["indegree"],
                "candidates": [hx(c) for c in s["candidates"]],
                "recovered_targets": [hx(t) for t in s.get("recovered_targets", [])]}

    report = {
        "mapping": {"entries": len(pairs), "kinds": dict(kinds),
                    "impls_linked": len(impls),
                    "mapping_not_impl": len(map_set - impls),
                    "impl_not_mapping": len(impls - map_set),
                    "direct_bl_targets": len(direct_targets),
                    "direct_bl_not_mapping": len(direct_targets - effective),
                    "labels_loc": len(labels_all),
                    "labels_in_mapping": len(labels_all & map_set),
                    "unref_labels": len(unref_labels),
                    "runner_extra_mappings": [hx(x) for x in runner_extra],
                    "runner_named_mappings": runner_named},
        "pc_reconstruction": {
            "label_mismatches": sum(f.pc_mismatch for f in all_funcs),
            "lr_mismatches": sum(f.lr_mismatch for f in all_funcs),
            "funcs": len(all_funcs)},
        "bfs": {"xstart": hx(XSTART), "reached_funcs": len(dist),
                "total_impls": len(impls),
                "stall_func": hx(stall_func[0]) if stall_func else None,
                "stall_func_dist": dist.get(stall_func[0]) if stall_func else None},
        "toml_authoritative": toml_stats(toml_auth),
        "toml_v130": toml_stats(toml_v130),
        "config_functions": [{"address": hx(int(x["address"])),
                              "size": int(x["size"]),
                              "in_mapping": int(x["address"]) in map_set}
                             for x in cfg_funcs],
        "sites": {f"{a}/{b}/{c}": n for (a, b, c), n in sorted(site_counts.items())},
        "covered_dispatcher_sites": len(covered_sites),
        "covered_entries_scanned": sum(s["entries"] for s in covered_sites),
        "uncovered_jump_table_bctr": len(uncovered_jt),
        "uncovered_jump_table_bctrl": len(uncovered_jt_bctrl),
        "candidate_cases_total": cand_total,
        "candidate_cases_unique": cand_unique,
        "stall_site": [{**s, "func": hx(s["func"]), "pc": hx(s["pc"]),
                        "table": hx(s["table"]) if s["table"] else None,
                        "base": hx(s["base"]) if s["base"] else None,
                        "candidates": [hx(c) for c in s["candidates"]],
                        "target_in_candidates": STALL_TARGET in s["candidates"]}
                       for s in stall_site],
        "ranked_uncovered_jump_tables": [site_json(s) for s in ranked_jt[:60]],
        "ranked_by_stall_proximity": [site_json(s) for s in ranked_stall[:60]],
        "all_uncovered_jump_tables": [site_json(s) for s in ranked_stall],
        "uncovered_jt_by_kind": dict(collections.Counter(s["kind"] for s in uncovered_jt)),
        "uncovered_jt_bound_none": sum(1 for s in uncovered_jt if s["bound"] is None),
        "uncovered_jt_cases_bound_sum": sum((s["bound"] + 1) for s in uncovered_jt
                                            if s["bound"] is not None),
        "covered_by_obj": dict(sorted(collections.Counter(
            s["obj"] for s in covered_sites).items())),
        "const_target_sites": {
            "total": sum(1 for s in sites if s["kind"] == "const_target"),
            "mapped": sum(1 for s in sites if s["kind"] == "const_target"
                          and s["target_mapped"]),
            "unmapped_values": sorted({hx(s["base"]) for s in sites
                                       if s["kind"] == "const_target"
                                       and not s["target_mapped"] and s["base"]})},
        "stall_callers": sorted(hx(x) for x in rev_edges.get(stall_addr, ())),
        "stall_callees": sorted(hx(x) for x in edges.get(stall_addr, ())),
        "xstart_callees": sorted(hx(x) for x in edges.get(XSTART, ())),
        "const_code_values": len(const_by_value),
        "const_classes": dict(const_classes),
        "const_candidates": [
            {**c, "value": hx(c["value"]),
             "funcs": [hx(x) for x in c["funcs"][:6]],
             "containing": hx(c["containing"]) if c["containing"] else None}
            for c in const_candidates[:60]],
        "abs_table_recovery": abs_recovery,
        "image_in_repo": image_candidates,
        "unmapped_in_old_logs": unmapped_log_hits,
    }
    Path(args.json).write_text(json.dumps(report, indent=2) + "\n")

    # ---------- stdout ----------
    print(f"mapping {len(pairs)} kinds={dict(kinds)} impls={len(impls)} "
          f"labels={len(labels_all)} unref_labels={len(unref_labels)}")
    print(f"direct bl targets {len(direct_targets)} fora do mapping "
          f"{len(direct_targets - effective)}")
    print(f"PC reconstruction: label mismatches "
          f"{report['pc_reconstruction']['label_mismatches']} lr mismatches "
          f"{report['pc_reconstruction']['lr_mismatches']} em {len(all_funcs)} funcs")
    print(f"BFS _xstart: {len(dist)}/{len(impls)} funcs; stall func "
          f"{report['bfs']['stall_func']} dist={report['bfs']['stall_func_dist']}")
    print(f"toml autoritativo: {report['toml_authoritative']}")
    print(f"toml v130: {report['toml_v130']}")
    for k, n in sorted(site_counts.items()):
        print(f"site {k}: {n}")
    print(f"jump tables bctr descobertas: {len(uncovered_jt)} "
          f"(+bctrl {len(uncovered_jt_bctrl)}); candidatos a case "
          f"{cand_total} ({cand_unique} unicos)")
    print(f"stall site: {json.dumps(report['stall_site'])}")
    print(f"constantes codigo: {len(const_by_value)} valores classes={dict(const_classes)}")
    print(f"recuperacao tabelas abs descobertas: {abs_recovery}")
    print(f"imagem no repo: {image_candidates} unmapped em logs antigos: "
          f"{len(unmapped_log_hits)}")
    print(f"\nTop {args.top} jump tables descobertas por distancia BFS:")
    for s in ranked_jt[:args.top]:
        print(f"  dist={s['dist']} obj={s['obj']} func={hx(s['func'])} "
              f"bctr={hx(s['pc'])} {s['kind']} table={hx(s['table']) if s['table'] else '-'} "
              f"base={hx(s['base']) if s['base'] else '-'} bound={s['bound']} "
              f"cands={len(s['candidates'])}")
    print(f"\nTop {args.top} jump tables descobertas por proximidade do stall:")
    for s in ranked_stall[:args.top]:
        print(f"  fwd={s['dist_fwd_stall']} rev={s['dist_rev_stall']} dist={s['dist']} "
              f"obj={s['obj']} func={hx(s['func'])} bctr={hx(s['pc'])} {s['kind']} "
              f"table={hx(s['table']) if s['table'] else '-'} "
              f"base={hx(s['base']) if s['base'] else '-'} bound={s['bound']} "
              f"cands={len(s['candidates'])} indeg={s['indegree']}")
    print(f"\nTop constantes candidatas (fora do mapping, uso store/mtctr/arg/ret):")
    for c in const_candidates[:args.top]:
        print(f"  {hx(c['value'])} {c['class']} uses={c['uses']} sites={c['sites']} "
              f"dist_min={c['dist_min']} containing={hx(c['containing']) if c['containing'] else '-'}")
    print(f"\nJSON: {args.json}")
    return 0


D_FORM = {"lwz": 32, "lwzu": 33, "lbz": 34, "lbzu": 35, "stw": 36,
          "stwu": 37, "stb": 38, "stbu": 39, "lhz": 40, "lhzu": 41,
          "lha": 42, "lhau": 43, "sth": 44, "sthu": 45, "lmw": 46,
          "stmw": 47, "lfs": 48, "lfsu": 49, "lfd": 50, "lfdu": 51,
          "stfs": 52, "stfsu": 53, "stfd": 54, "stfdu": 55,
          "addi": 14, "addic": 12, "addic.": 13, "subfic": 8,
          "mulli": 7, "andi.": 28, "andis.": 29, "ori": 24, "oris": 25,
          "xori": 26, "xoris": 27, "addis": 15}


def encode_word(mn, ops, pc):
    """Re-encoda insn fake (entrada de tabela abs) -> palavra guest original.
    None se a forma nao e reconstruivel com certeza a partir do comentario."""
    o = parse_operands(ops)
    if mn == "nop":
        return 0x60000000
    if mn == ".long" and o:
        return imm_of(o[0])
    if mn in ("li", "lis") and len(o) >= 2:
        d, v = reg_of(o[0]), imm_of(o[1])
        if d is None or v is None:
            return None
        op = 14 if mn == "li" else 15
        return (op << 26) | (d << 21) | (v & 0xFFFF)
    if mn in D_FORM and len(o) >= 2:
        d = reg_of(o[0]) if not o[0].startswith("f") else imm_of(o[0][1:])
        mp = mem_parts(o[1])
        if mp is not None and d is not None:
            return (D_FORM[mn] << 26) | (d << 21) | (mp[1] << 16) | (mp[0] & 0xFFFF)
        if len(o) >= 3:
            a, v = reg_of(o[1]), imm_of(o[2])
            if d is not None and a is not None and v is not None:
                return (D_FORM[mn] << 26) | (d << 21) | (a << 16) | (v & 0xFFFF)
        return None
    if mn in ("b", "bl", "ba", "bla") and o:
        t = imm_of(o[0])
        if t is None:
            return None
        aa = 2 if mn in ("ba", "bla") else 0
        lk = 1 if mn in ("bl", "bla") else 0
        off = t if aa else (t - pc)
        return (18 << 26) | (off & 0x03FFFFFC) | aa | lk
    if mn in ("mr", "mr.") and len(o) >= 2:
        a, s_ = reg_of(o[0]), reg_of(o[1])
        if a is None or s_ is None:
            return None
        rc = 1 if mn == "mr." else 0
        return (31 << 26) | (s_ << 21) | (a << 16) | (s_ << 11) | (444 << 1) | rc
    if mn in ("rlwinm", "rlwinm.") and len(o) >= 5:
        a, s_ = reg_of(o[0]), reg_of(o[1])
        sh, mb, me = imm_of(o[2]), imm_of(o[3]), imm_of(o[4])
        if None in (a, s_, sh, mb, me):
            return None
        rc = 1 if mn.endswith(".") else 0
        return (21 << 26) | (s_ << 21) | (a << 16) | (sh << 11) | (mb << 6) | (me << 1) | rc
    if mn in ("add", "subf", "and", "or", "xor", "slw", "srw") and len(o) >= 3:
        xo = {"add": 266, "subf": 40, "and": 28, "or": 444, "xor": 316,
              "slw": 24, "srw": 536}[mn]
        d, a, b = reg_of(o[0]), reg_of(o[1]), reg_of(o[2])
        if None in (d, a, b):
            return None
        # subf rD,rA,rB: campos D,A,B como nos demais X-form aritmeticos
        return (31 << 26) | (d << 21) | (a << 16) | (b << 11) | (xo << 1)
    return None


def classify_site(src, const, rdef, insns, k):
    """Proveniencia do alvo indireto. Retorna (kind, table, base, bound)."""
    if src is None:
        return "sem_mtctr_na_janela", None, None, None
    if src in const:
        if CODE_BASE <= const[src] < CODE_END:
            return "const_target", None, const[src], None
        return "const_pequena_ou_parcial", None, const[src], None
    d = rdef.get(src)
    if d is None:
        return "reg_sem_def", None, None, None
    mn, o, pc, cval, base_const, snap, prev = d
    # bound do indice: cmplwi/cmpwi rIdx,N na janela anterior
    def find_bound(idx_reg):
        if idx_reg is None:
            return None
        for pc2, mn2, ops2, ln2 in reversed(insns[max(0, k - 40):k]):
            if mn2 in ("cmplwi", "cmpwi"):
                oo = parse_operands(ops2)
                if len(oo) >= 2 and reg_of(oo[-2]) == idx_reg:
                    return imm_of(oo[-1])
        return None

    if mn == "add" and len(o) >= 3:
        ra, rb = reg_of(o[1]), reg_of(o[2])
        for base_reg, off_reg in ((ra, rb), (rb, ra)):
            if base_reg in snap and CODE_BASE <= snap[base_reg] < CODE_END:
                # offset vem de lbzx/lhzx (talvez via rlwinm/slwi/extsh)
                kind, table, idx = trace_offset(off_reg, rdef)
                if kind:
                    return kind, table, snap[base_reg], find_bound(idx)
        return "add_outro", None, None, None
    if mn in ("lwzx", "lbzx", "lhzx", "lhax"):
        if base_const is not None and IMAGE_BASE <= base_const < IMAGE_BASE + IMAGE_SIZE:
            idx = reg_of(o[2]) if len(o) >= 3 else None
            # indice pode vir de rlwinm rIdx,rOrig,2 -> bound no rOrig
            # (rdef[idx] ja e o proprio lwzx se dest==idx; usa prev)
            d2 = prev if (prev and prev[0] in ("rlwinm", "rlwinm.", "slwi",
                                               "clrlwi", "clrlwi.")) else \
                (rdef.get(idx) if idx is not None else None)
            if d2 and d2[0] in ("rlwinm", "rlwinm.", "slwi", "clrlwi", "clrlwi."):
                idx = reg_of(d2[1][1]) if len(d2[1]) >= 2 else idx
            return "jump_table_abs", base_const, None, find_bound(idx)
        return "pointer_load_indexed", None, None, None
    if mn in ("lwz", "ld", "lwzu"):
        mp = mem_parts(o[1]) if len(o) >= 2 else None
        if base_const is not None:
            return "pointer_load_const_addr", base_const, None, None
        if mp and mp[1] == 2:
            return "pointer_load_toc", None, None, None
        if mp and mp[1] == 1:
            return "pointer_load_stack", None, None, None
        return "pointer_load_object", None, None, None
    if mn == "mr" or mn == "mr.":
        ra = reg_of(o[1]) if len(o) >= 2 else None
        if ra is not None and ra != src:
            # um nivel de indirecao
            saved = rdef.pop(src, None)
            out = classify_site(ra, const, rdef, insns, k)
            if saved:
                rdef[src] = saved
            return out
        return "reg_passthrough", None, None, None
    if mn == "call_return":
        return "retorno_de_call", None, None, None
    return f"outro_{mn}", None, None, None


def trace_offset(off_reg, rdef, depth=0, d=None):
    """Offset de jump table: lbzx->byte, lhzx/lhax->half, via rlwinm/slwi."""
    if off_reg is None or depth > 4:
        return None, None, None
    if d is None:
        d = rdef.get(off_reg)
    if d is None:
        return None, None, None
    mn, o, pc, cval, base_const, snap, prev = d
    if mn in ("lbzx", "lhzx", "lhax"):
        kind = "jump_table_byte" if mn == "lbzx" else "jump_table_half"
        idx = reg_of(o[2]) if len(o) >= 3 else None
        return kind, base_const, idx
    if mn in ("rlwinm", "rlwinm.", "slwi", "clrlwi", "clrlwi.", "extsh", "extsb") \
            and len(o) >= 2:
        src = reg_of(o[1])
        # dest==src: definicao anterior esta em prev (ex.: lbzx r0; rlwinm r0,r0)
        return trace_offset(src, rdef, depth + 1,
                            d=prev if src == off_reg else None)
    return None, None, None


if __name__ == "__main__":
    sys.exit(main())
