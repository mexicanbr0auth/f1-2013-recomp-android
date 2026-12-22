#!/usr/bin/env python3
"""Rodada 20 checker: dispatchers de jump table nos fontes linkados
(build/build.py OVERRIDE_SRC + GEN autoritativo + 330 patchado).

Classe do UNMAPPED 0x82CF82C0 (v210, pos-video, lr=0x82D11678):
sub_82CF8248 le tabela absoluta lwzx em 0x82CF826C (21 entradas, guard
cmplwi 20/bgt); entrada 0 = 0x82CF82C0, logo apos a tabela. O gerador
decodificou a tabela como funcao falsa sub_82CF826C (os enderecos viram
lwz r22,imm(r15)) e o case0 (addi r3,r5,64; blr) ficou dentro dela, sem
entrada no ppc_func_mapping. PPC_CALL_INDIRECT_FUNC so resolve pelo
mapping, entao o case0 cai em UNMAPPED. Mesma classe das rodadas 15
(TU172) e 16 (TU111), corrigidas pontualmente; o fixer da rodada 9
rejeitava estes sites (exigia alvos dentro da mesma funcao), logo a
classe nunca foi varrida inteira.

Assinatura estrita (evita falso positivo de vtable/array antes de
bctrl): bctr com mtctr rT imediatamente antes e, a ate 14 instrucoes
antes, load de tabela alimentando rT:
  - lwzx rT,rBase,rIdx com rBase de lis/addi|ori  -> tabela absoluta
    de enderecos BE32 no mapped_guest.bin privado (leitura local);
  - lbzx/lhzx rD,... + rlwinm/slwi <<2 + add rT,rCode,rE com rCode de
    lis/addi -> tabela de offsets.
Guard cmp(l)wi imm + bgt/ble (entries=imm+1) ou bge/blt (entries=imm)
na janela. Cada entrada tem que resolver: ppc_func_mapping ou
case/if ctx.ctr== do bloco logo apos o bctr (ate o default:).
Entradas fora da faixa de codigo/alinhamento = site nao e jump table
absoluta (classificado a parte). Site da assinatura sem guard/base
analisavel = UNANALYZED com motivo (cobertura declarada).
Exit 1 se houver entrada nao resolvida.
"""
import importlib.util, re, struct, sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
spec = importlib.util.spec_from_file_location("b", ROOT / "build/build.py")
b = importlib.util.module_from_spec(spec); spec.loader.exec_module(b)
GUEST = (ROOT / "vm-test/device-test/mapped_guest.bin").read_bytes()
GUEST_BASE = 0x82000000
CODE_BASE, CODE_SIZE = 0x82200000, 0xF8F4F4

def guest_bytes(addr, n):
    off = addr - GUEST_BASE
    if off < 0 or off + n > len(GUEST):
        return None
    return GUEST[off:off + n]

def mapping_addrs():
    # mapping linkado pode ser override (rodada20); build.py declara.
    src = getattr(b, "MAPPING_SRC", b.GEN / "ppc_func_mapping.cpp")
    txt = Path(src).read_text(errors="ignore")
    addrs = {int(x, 16) for x in re.findall(r"\{\s*0x([0-9A-Fa-f]+),", txt)}
    # mappings manuais do runner (HLE/fragmentos antigos, ex. hash tail
    # 0x82EBDD28..90 e 0x82C5CE38/CEF0): resolvem no indirect igual.
    runner = ROOT / "integration/runner/diag-runner-v197.cpp"
    if runner.is_file():
        addrs |= {int(x, 16) for x in re.findall(
            r"mappings\.push_back\(\{0x([0-9A-Fa-f]+),", runner.read_text(errors="ignore"))}
    return addrs

FUNC = re.compile(r"PPC_FUNC_IMPL\(__imp__sub_([0-9A-F]+)\)")
INSTR = re.compile(r"^\t// ([a-z][a-z0-9._]*) ?(.*)$")

class TU:
    def __init__(self, idx, path):
        self.idx, self.path = idx, Path(path)
        self.lines = self.path.read_text(errors="ignore").split("\n")
        self.funcs, cur = [], None
        self.instr = {}  # line -> (mnemonic, operands)
        for j, l in enumerate(self.lines):
            m = FUNC.match(l)
            if m:
                if cur: self.funcs.append((cur[0], cur[1], j))
                cur = (int(m.group(1), 16), j)
            m = INSTR.match(l)
            if m: self.instr[j] = (m.group(1), m.group(2).strip())
        if cur: self.funcs.append((cur[0], cur[1], len(self.lines)))
        self.func_of_line = {}
        for start, s, e in self.funcs:
            for j in range(s, e):
                self.func_of_line[j] = (start, s, e)

    def prev_instr(self, j, n):
        lo = self.func_of_line.get(j, (0, 0, 0))[1]
        out, k = [], j - 1
        while k >= lo and len(out) < n:
            if k in self.instr:
                out.append((k, *self.instr[k]))
            k -= 1
        return out  # mais recente primeiro

    def lis_bases(self, lo, hi):
        """Eventos (linha, reg, valor): reg pode ser recarregado (idx base
        e code base no mesmo r11), entao valor vale na linha do uso."""
        lis, out = {}, []
        for j in range(lo, hi):
            if j not in self.instr: continue
            mn, ops = self.instr[j]
            m = re.match(r"(r\d+),(-?\d+)$", ops)
            if mn == "lis" and m:
                lis[m.group(1)] = int(m.group(2)) << 16
            m = re.match(r"(r\d+),(r\d+),(-?\d+)$", ops)
            if mn == "addi" and m and m.group(2) in lis:
                out.append((j, m.group(1),
                            (lis[m.group(2)] + int(m.group(3))) & 0xFFFFFFFF))
            m = re.match(r"(r\d+),(r\d+),(\d+)$", ops)
            if mn == "ori" and m and m.group(2) in lis:
                out.append((j, m.group(1),
                            (lis[m.group(2)] | int(m.group(3))) & 0xFFFFFFFF))
        return out

    @staticmethod
    def base_at(events, reg, line):
        val = None
        for j, r, v in events:
            if r == reg and j < line:
                val = v
        return val

    def guard_entries(self, lo, hi):
        g = None
        for j in range(lo, hi):
            if j not in self.instr: continue
            mn, ops = self.instr[j]
            if mn in ("cmplwi", "cmpwi"):
                m = re.search(r",(\d+)$", ops)
                if m: g = (j, int(m.group(1)))
        if g is None:
            return None, "sem-guard"
        j, imm = g
        for k in range(j + 1, min(j + 30, hi)):
            if k not in self.instr: continue
            mn, ops = self.instr[k]
            if mn in ("bgt", "ble", "bge", "blt", "bgtlr", "bgelr", "bltlr", "blelr"):
                base = mn[:3]
                return (imm + 1 if base in ("bgt", "ble") else imm), f"cmp{imm}/{mn}"
            if mn in ("beq", "bne", "beqlr", "bnelr"):
                return None, f"cmp{imm}/{mn}-nao-faixa"
        return None, f"cmp{imm}/sem-branch"

def analyze(tu, j, mapped):
    func_start, fs, fe = tu.func_of_line[j]
    prev = tu.prev_instr(j, 14)  # limitado abaixo por fs
    if not prev or prev[0][1] != "mtctr":
        return None, "sem-mtctr-imediato"
    treg = prev[0][2].strip()
    lo = max(fs, j - 80)
    bases = tu.lis_bases(lo, j)
    # load de tabela alimentando treg (direto ou via add/rlwinm)
    load = None; code_base = None; add_regs = set()
    for k, mn, ops in prev[1:]:
        if mn == "lwzx":
            m = re.match(r"(r\d+),(r\d+),(r\d+)$", ops)
            if m and m.group(1) == treg:
                load = ("lwzx", m.group(2), m.group(3), k)
                break
        if mn == "add":
            m = re.match(r"(r\d+),(r\d+),(r\d+)$", ops)
            if m and m.group(1) == treg:
                add_regs = {m.group(2), m.group(3)}
                cand = [tu.base_at(bases, r, k) for r in (m.group(2), m.group(3))]
                cand = [c for c in cand if c is not None]
                if cand: code_base = cand[0]
                continue
        if mn in ("lbzx", "lhzx"):
            m = re.match(r"(r\d+),(r\d+),(r\d+)$", ops)
            # destino tem que alimentar o add (direto ou via shift p/ reg do add)
            if m and (m.group(1) in add_regs or m.group(1) == treg):
                load = (mn, m.group(2), m.group(3), k)
                break
            if m:
                # shift entre load e add: rlwinm/slwi rAdd,rLoad,n ja visto?
                for k2, mn2, ops2 in prev[1:]:
                    m2 = re.match(r"(r\d+),(r\d+),\d+", ops2)
                    if mn2 in ("rlwinm", "slwi") and m2 and m2.group(1) in add_regs \
                            and m2.group(2) == m.group(1):
                        load = (mn, m.group(2), m.group(3), k)
                        break
                if load:
                    break
    if load and load[0] == "lwzx":
        scaled = any(mn in ("rlwinm", "slwi") and
                     re.match(rf"{load[2]},r\d+,2(,|$)", ops)
                     for _, mn, ops in prev[1:])
        # indice pode vir pre-escalado do chamador se base e tabela em .text
        # e guard existe; mulli (array de structs) nao e jump table.
        mulli = any(mn == "mulli" and ops.startswith(load[2] + ",")
                    for _, mn, ops in prev[1:])
        if mulli and not scaled:
            return None, "sem-load-tabela"
    if not load:
        return None, "sem-load-tabela"
    kind, rbase, ridx, load_line = load
    entries, gdesc = tu.guard_entries(lo, j)
    if entries is None:
        return None, f"{kind} guard:{gdesc}"
    if entries <= 0 or entries > 4096:
        return None, f"{kind} entries={entries} ({gdesc})"
    if kind == "lwzx":
        table = tu.base_at(bases, rbase, load_line)
        if table is None:
            table = tu.base_at(bases, ridx, load_line)
        if table is None:
            return None, f"lwzx base-nao-lis rbase={rbase} ridx={ridx}"
        raw = guest_bytes(table, entries * 4)
        if raw is None:
            return None, f"lwzx tabela-oob 0x{table:08X}"
        targets = [struct.unpack(">I", raw[i*4:i*4+4])[0] for i in range(entries)]
        desc = f"lwzx table=0x{table:08X} entries={entries} {gdesc}"
    else:
        idx_base = tu.base_at(bases, rbase, load_line)
        if idx_base is None:
            idx_base = tu.base_at(bases, ridx, load_line)
        if idx_base is None:
            return None, f"{kind} idx-base-nao-lis rbase={rbase} ridx={ridx}"
        if code_base is None:
            return None, f"{kind} sem-code-base-add"
        # escala: shift entre load e add (rlwinm/slwi rX,rD,n); sem shift
        # a entrada ja e offset em bytes (padrao dominante; rodada10 TU223)
        scale = 1
        for k in range(load_line + 1, j):
            if k not in tu.instr: continue
            mn, ops = tu.instr[k]
            m = re.match(r"r\d+,r\d+,(\d+)", ops)
            if mn in ("rlwinm", "slwi", "rotlwi") and m:
                scale = 1 << int(m.group(1))
        if kind == "lbzx":
            raw = guest_bytes(idx_base, entries)
            if raw is None: return None, f"lbzx idx-oob 0x{idx_base:08X}"
            targets = [(code_base + raw[i] * scale) & 0xFFFFFFFF for i in range(entries)]
        else:
            raw = guest_bytes(idx_base, entries * 2)
            if raw is None: return None, f"lhzx idx-oob 0x{idx_base:08X}"
            targets = [(code_base + struct.unpack(">H", raw[i*2:i*2+2])[0] * scale) & 0xFFFFFFFF
                       for i in range(entries)]
        desc = f"{kind} idx=0x{idx_base:08X} code=0x{code_base:08X} scale={scale} entries={entries} {gdesc}"
    if any(t % 4 or not (CODE_BASE <= t < CODE_BASE + CODE_SIZE) for t in targets):
        return None, f"{desc} entradas-fora-de-codigo"
    # cobertura local: bloco apos bctr ate default: (max 1200 linhas)
    block = []
    for k in range(j, min(fe, j + 1200)):
        block.append(tu.lines[k])
        if "default:" in tu.lines[k]:
            break
    text = "\n".join(block)
    covered = {int(x, 16) for x in re.findall(r"case 0x([0-9A-Fa-f]+):", text)}
    covered |= {int(x, 16) for x in re.findall(r"ctx\.ctr\.u32 == 0x([0-9A-Fa-f]+)", text)}
    # switch(ctx.rN) por indice: case k: goto loc_ALVO (multilinha) cobre
    covered |= {int(x, 16) for x in re.findall(r"case \d+:\s*goto loc_([0-9A-Fa-f]+);", text)}
    unresolved = sorted({t for t in targets if t not in mapped and t not in covered})
    return {"tu": tu.idx, "line": j + 1, "func": func_start, "kind": kind,
            "desc": desc, "targets": targets, "covered": covered,
            "unresolved": unresolved, "src": tu.path.name}, None

def main():
    verbose = "--verbose" in sys.argv
    mapped = mapping_addrs()
    sites, unanalyzed = [], []
    for i in range(403):
        src = b.OVERRIDE_SRC.get(i) or (
            ROOT / "build/patched/generated/ppc_recomp.330.cpp" if i == 330
            else b.GEN / f"ppc_recomp.{i}.cpp")
        tu = TU(i, src)
        for j, l in enumerate(tu.lines):
            if l.strip() != "// bctr" or j not in tu.func_of_line:
                continue
            info, err = analyze(tu, j, mapped)
            if info:
                sites.append(info)
            elif err not in ("sem-mtctr-imediato", "sem-load-tabela"):
                func = tu.func_of_line[j][0]
                unanalyzed.append((i, j + 1, func, err, Path(src).name))
    bad = [s for s in sites if s["unresolved"]]
    print(f"mapping={len(mapped)} sites_analisados={len(sites)} "
          f"entradas={sum(len(s['targets']) for s in sites)} "
          f"unresolved_sites={len(bad)} "
          f"unresolved_unicos={len({t for s in bad for t in s['unresolved']})} "
          f"unanalyzed={len(unanalyzed)}")
    for s in sites:
        if verbose or s["unresolved"]:
            print(f"TU{s['tu']} func=0x{s['func']:08X} line={s['line']} {s['desc']} "
                  f"uniq={len(set(s['targets']))} covered_local={len(s['covered'])} "
                  f"unresolved={[f'0x{x:08X}' for x in s['unresolved']]} src={s['src']}")
    reasons = Counter(e.split()[1] if len(e.split()) > 1 else e for *_, e, _s in
                      [(a, b_, c, d, e_) for a, b_, c, d, e_ in unanalyzed])
    print("unanalyzed_por_motivo:", dict(reasons))
    for i, line, func, err, src in unanalyzed:
        print(f"UNANALYZED TU{i} func=0x{func:08X} line={line} {err} src={src}")
    if bad:
        print("FAIL entradas de jump table sem mapping/case (UNMAPPED latente)")
        return 1
    print(f"PASS 0 entradas nao resolvidas (cobertura: {len(sites)} sites analisados, "
          f"{len(unanalyzed)} unanalyzed listados)")
    return 0

if __name__ == "__main__":
    sys.exit(main())
