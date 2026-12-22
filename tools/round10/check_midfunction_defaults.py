#!/usr/bin/env python3
"""Rodada 14 frente C: auditoria de defaults/cases mid-function replicados inline.

Padrao do bug 82BBEB58 (rodada 13): o fix de jump table da rodada 10
replicou inline o alvo mid-function 0x82BBEC38 como "addi r11,20960;
mr r3,r11; blr", mas no guest EC38 e so "mr r3,r11; blr" (rabo do case
EC30 lis/addi/mr/blr; o addi 20960 esta em EC34). O default reutiliza
esse rabo com r11 presetado pelo dispatcher ("eng"); a replica somava
20960 por cima e retornava lixo. Assinatura detectavel: corpo inline
replicado cuja sequencia de operacoes != instrucoes reais do guest a
partir do endereco alvo (tipicamente inclui instrucao anterior ao alvo,
do fragmento que contem o rabo).

COBERTURA (o que este checker prova):
  A. Todos os overrides aplicados de build/build.py OVERRIDE_SRC (120 TUs,
     rodadas 7/8/9/10 + 336/339/230): todos os `switch (ctx.ctr...)`,
     todos os cases de endereco classificados goto/direct-call/inline.
  B. Default de guard de cada switch: branch condicional com alvo mais
     proximo (<=60 linhas) antes do switch na mesma funcao; handling
     classificado goto/direct-call/inline/ERROR. TU252 (guard longe)
     aparece como no-guard e e reportado, nao provado aqui.
  C. Todo corpo inline (case ou default): decodifica as instrucoes reais
     em vm-test/device-test/mapped_guest.bin a partir do alvo ate o blr
     (decoder minimo lis/addi/li/ori/mr/blr; opcode fora disso =
     AMBIGUO, falha fechada) e compara simbolicamente com as atribuicoes
     C++ do corpo (const, reg+const, reg). Operacao extra/ausente = FAIL.
  D. Direct-call: alvo existe como fragmento sub_ na mesma TU e o
     fragmento termina em blr/bctr (sem truncamento por fallthrough).
  E. Goto: label existe na mesma funcao e o endereco mapeado da proxima
     instrucao == alvo do case (mapeamento por comentarios de instrucao,
     mnemonicos validados contra o conjunto do GEN p/ nao contar
     comentarios de fix como instrucao).
  F. Replica de sufixo f1_guest_hash_tail no diag-runner: sequencia de
     comentarios de instrucao comparada com o fragmento GEN sub_82EBDD1C.
  G. Override forte sub_82BBEB58 no diag-runner: reportado (fix deve
     viver no TU242; duplicata = FAIL).
  H. Fixes NAO aplicados (round7 v198, dispatchers 340 v193, round10
     diag 228/230): contagem informativa de corpos inline.

NAO COBRE: switches originais do GEN em TUs sem override (switch por
indice do gerador original); dispatchers crus restantes sem switch
(classe dos 84, rodada 10); completude das tabelas (case faltante cai
no default PPC_CALL_INDIRECT_FUNC); semantica de corpos goto/direct-call
alem de D/E (executam o codigo gerado original a partir do alvo);
defaults cujo guard nao e o branch mais proximo do switch (alem de
TU252, nenhum site ficou sem guard); instrucoes inline fora do decoder
minimo (viram AMBIGUO, nunca PASS silencioso).

Uso: check_midfunction_defaults.py [--verbose]
Exit 0 = nenhum FAIL/AMBIGUO; 1 = achados.
"""
import argparse, importlib.util, re, struct, sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
spec = importlib.util.spec_from_file_location("b", ROOT / "build/build.py")
b = importlib.util.module_from_spec(spec); spec.loader.exec_module(b)
GUEST = (ROOT / "vm-test/device-test/mapped_guest.bin").read_bytes()
GUEST_BASE = 0x82000000

FUNC = re.compile(r'PPC_FUNC_IMPL\(__imp__sub_([0-9A-F]+)\)')
LABEL = re.compile(r'loc_([0-9A-F]+):')
CASE = re.compile(r'case (0x[0-9A-Fa-f]+):\s*(.*)')
INSTR = re.compile(r'\t// ([a-z][a-z0-9._]*)')
BRANCH = re.compile(r'// (bgt|bge|blt|ble|beq|bne|bgtlr|bgelr|bltlr|blelr|beqlr|bnelr)'
                    r'\b(?: cr\d+,| )?(0x[0-9a-fA-F]+)?')

# Mnemonicos reais do GEN: comentario de fix ("// tabela ...") nao e instrucao.
def gen_mnemonics():
    mn = set()
    for p in b.GEN.glob("ppc_recomp.*.cpp"):
        for l in p.read_text(errors='ignore').split('\n'):
            m = INSTR.match(l)
            if m: mn.add(m.group(1))
    return mn
MNEMONICS = gen_mnemonics()

def guest_u32(addr):
    off = addr - GUEST_BASE
    if off < 0 or off + 4 > len(GUEST): return None
    return struct.unpack(">I", GUEST[off:off+4])[0]

def decode_guest(addr, max_instr=8):
    """Decodifica ate blr. Retorna (ops, erro). ops simbolicos:
    ('set', reg, ('const', v) | ('reg', src, delta))"""
    regs = {}
    ops = []
    for i in range(max_instr):
        w = guest_u32(addr + 4 * i)
        if w is None: return None, f"guest OOB em 0x{addr+4*i:08X}"
        op, rd, ra = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        imm = w & 0xffff
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if w == 0x4E800020:  # blr
            return ops, None
        if op == 15 and ra == 0:      # lis rd,imm (sign-extended)
            val = ('const', simm << 16)
        elif op == 14:                # addi rd,ra,simm (li se ra=0)
            if ra == 0:
                val = ('const', simm)
            else:
                base = regs.get(ra, ('reg', ra, 0))
                val = ('const', base[1] + simm) if base[0] == 'const' \
                    else ('reg', base[1], base[2] + simm)
        elif op == 24:                # ori rd,ra,imm
            base = regs.get(ra, ('reg', ra, 0))
            if base[0] != 'const':
                return None, f"ori sobre reg nao-const em 0x{addr+4*i:08X}"
            val = ('const', (base[1] & 0xffffffff) | imm)
        elif op == 31 and ((w >> 1) & 0x3ff) == 444 and rd == ((w >> 11) & 31):
            # mr ra,rd (or ra,rd,rd): X-form RS=rd-field, RA=ra-field
            val = regs.get(rd, ('reg', rd, 0)); rd = ra
        else:
            return None, f"opcode nao suportado 0x{w:08X} em 0x{addr+4*i:08X}"
        regs[rd] = val
        ops.append(('set', rd, val))
    return None, f"sem blr em {max_instr} instrucoes a partir de 0x{addr:08X}"

def parse_cpp_body(body):
    """Atribuicoes ctx.rN.(s64|u64) = ...; return; -> ops simbolicos."""
    ops, regs = [], {}
    for stmt in body.split(';'):
        s = stmt.strip().strip('{}').strip()
        if not s or s == 'return': continue
        m = re.fullmatch(r'ctx\.r(\d+)\.(?:s64|u64) = (.+)', s)
        if not m: return None, f"statement nao suportado: {s!r}"
        rd, expr = int(m.group(1)), m.group(2).strip()
        m2 = re.fullmatch(r'ctx\.r(\d+)\.(?:s64|u64)(?: \+ (-?\d+))?', expr)
        if m2:
            src, delta = int(m2.group(1)), int(m2.group(2) or 0)
            base = regs.get(src, ('reg', src, 0))
            val = ('const', base[1] + delta) if base[0] == 'const' \
                else ('reg', base[1], base[2] + delta)
        else:
            m2 = re.fullmatch(r'(-?\d+|0x[0-9A-Fa-f]+u?)', expr)
            if not m2: return None, f"expressao nao suportada: {expr!r}"
            val = ('const', int(m2.group(1).rstrip('u'), 0))
        regs[rd] = val
        ops.append(('set', rd, val))
    return ops, None

def norm_ops(ops):
    """Colapsa sets intermediarios do mesmo reg (lis+addi -> valor final),
    mantendo ordem de primeira escrita; const normalizado p/ s64."""
    final, order = {}, []
    for _, rd, val in ops:
        if rd not in final: order.append(rd)
        if val[0] == 'const':
            v = val[1] & 0xffffffffffffffff
            if v >= 1 << 63: v -= 1 << 64
            val = ('const', v)
        final[rd] = val
    return [(rd, final[rd]) for rd in order]

def check_inline(where, target, body, findings):
    guest_ops, err = decode_guest(target)
    if err:
        findings.append(('AMBIGUO', where, f"alvo 0x{target:08X}: {err}")); return
    cpp_ops, err = parse_cpp_body(body)
    if err:
        findings.append(('AMBIGUO', where, f"alvo 0x{target:08X}: {err}")); return
    g, c = norm_ops(guest_ops), norm_ops(cpp_ops)
    # C++ pode omitir escrita de reg temporario cujo valor final so alimenta
    # outro reg (ex.: lis/addi em r11 depois mr r3,r11 replicado como
    # r11=..; r11+=..; r3=r11 mantem; mas forma colapsada r3=const tambem
    # e aceita se o valor final de cada reg escrito no C++ confere e todo
    # reg final do guest esta no C++ ou e temporario consumido).
    gmap, cmap = dict(g), dict(c)
    problems = []
    for rd, val in c:
        if rd not in gmap:
            problems.append(f"C++ escreve r{rd}={val} mas guest nao escreve r{rd} "
                            f"a partir de 0x{target:08X} (instrucao anterior ao alvo?)")
        elif gmap[rd] != val:
            problems.append(f"r{rd}: C++ {val} != guest {gmap[rd]}")
    for rd, val in g:
        if rd not in cmap:
            # temporario ok apenas se outro reg final carrega o mesmo valor
            if val not in cmap.values():
                problems.append(f"guest escreve r{rd}={val} ausente no C++")
    if problems:
        findings.append(('FAIL', where, f"alvo 0x{target:08X}: " + '; '.join(problems)))
    else:
        findings.append(('OK', where, f"alvo 0x{target:08X} replica confere com guest"))

class TU:
    def __init__(self, idx, path):
        self.idx, self.path = idx, Path(path)
        self.lines = self.path.read_text(errors='ignore').split('\n')
        self.funcs = {}       # addr -> (start_line, [mnemonics])
        self.line_addr = {}   # instruction line -> guest addr
        self.labels = {}      # (func, label_addr) -> line
        self.func_of = {}
        cur, addr = None, None
        for j, l in enumerate(self.lines):
            m = FUNC.match(l)
            if m:
                cur, addr = int(m.group(1), 16), int(m.group(1), 16)
                self.funcs[cur] = (j, [])
                continue
            if cur is None: continue
            self.func_of[j] = cur
            m = LABEL.match(l)
            if m: self.labels.setdefault((cur, int(m.group(1), 16)), j)
            m = INSTR.match(l)
            if m and m.group(1) in MNEMONICS:
                self.line_addr[j] = addr
                self.funcs[cur][1].append(m.group(1))
                addr += 4

def case_body(lines, j, first_rest):
    body = [first_rest] if first_rest else []
    k = j + 1
    while not body or (not re.search(r'\b(goto|return|break)\b', body[-1]) and len(body) < 8):
        if k >= len(lines): break
        s = lines[k].strip(); k += 1
        if not s or s.startswith('//'): continue
        if CASE.search(s) or s.startswith('default:'): break
        body.append(s)
    return ' '.join(body)

def audit_applied(findings, stats):
    for i, p in sorted(b.OVERRIDE_SRC.items()):
        tu = TU(i, p)
        for j, l in enumerate(tu.lines):
            if 'switch (ctx.ctr' in l:
                stats['switches'] += 1
                audit_guard(tu, j, findings, stats)
            m = CASE.search(l)
            if not m or not m.group(1).lower().startswith('0x8'):
                continue
            target = int(m.group(1), 16)
            body = re.sub(r'//.*$', '', case_body(tu.lines, j, m.group(2).strip())).strip()
            stats['addr_cases'] += 1
            where = f"TU{i}:{j+1} case"
            gm = re.fullmatch(r'goto loc_([0-9A-F]+);', body)
            cm = re.fullmatch(r'sub_([0-9A-F]+)\(ctx, base\); return;', body)
            if gm:
                stats['case_goto'] += 1
                lab = int(gm.group(1), 16)
                lj = tu.labels.get((tu.func_of.get(j), lab))
                if lab != target or lj is None:
                    findings.append(('FAIL', where, f"goto loc_{lab:08X} != alvo/label ausente"))
                else:
                    na = next((tu.line_addr[k] for k in range(lj+1, min(lj+6, len(tu.lines)))
                               if k in tu.line_addr), None)
                    if na != target:
                        findings.append(('FAIL', where,
                            f"label loc_{lab:08X} mapeia p/ {na and hex(na)} != alvo"))
                    else:
                        stats['case_goto_ok'] += 1
            elif cm:
                stats['case_direct'] += 1
                check_direct(tu, where, int(cm.group(1), 16), target, findings, stats)
            elif 'PPC_CALL_INDIRECT' in body:
                stats['case_indirect'] += 1
            else:
                stats['case_inline'] += 1
                check_inline(where, target, body, findings)

def check_direct(tu, where, callee, target, findings, stats):
    if callee != target:
        findings.append(('FAIL', where, f"direct-call sub_{callee:08X} != alvo 0x{target:08X}"))
        return
    frag = tu.funcs.get(callee)
    if frag is None:
        findings.append(('AMBIGUO', where, f"fragmento sub_{callee:08X} fora da TU{tu.idx}"))
    elif not frag[1] or frag[1][-1] not in ('blr', 'bctr', 'bctrl'):
        findings.append(('AMBIGUO', where,
            f"fragmento sub_{callee:08X} nao termina em blr/bctr (ultimas: {frag[1][-3:]})"))
    else:
        stats['direct_ok'] += 1

def audit_guard(tu, switch_line, findings, stats):
    func = tu.func_of.get(switch_line)
    found = None
    for k in range(switch_line - 1, max(0, switch_line - 60) - 1, -1):
        if tu.func_of.get(k) != func: break
        m = BRANCH.search(tu.lines[k])
        if m:
            found = (k, m.group(1), m.group(2)); break
    where = f"TU{tu.idx}:{switch_line+1} guard-default"
    if not found:
        stats['guard_none'] += 1
        findings.append(('INFO', where, "sem branch de guard a <=60 linhas (guard longe)"))
        return
    k, mn, tgt = found
    body_lines = []
    for t in range(k + 1, min(k + 9, len(tu.lines))):
        s = tu.lines[t].strip()
        if s.startswith('//') and 'ERROR' not in s: continue
        body_lines.append(s)
        if 'return' in s or 'goto' in s: break
    body = ' '.join(body_lines)
    target = int(tgt, 16) if tgt else None
    mid = target is not None and target not in tu.funcs
    stats[f'guard_{"mid" if mid else "func"}'] += 1
    if mn.endswith('lr'):
        stats['guard_return'] += 1
    elif 'ERROR' in body:
        stats['guard_error'] += 1
        findings.append(('FAIL', where, f"{mn} 0x{target:08X} ainda ERROR-return"))
    elif 'goto loc_' in body:
        stats['guard_goto'] += 1
        lab = int(re.search(r'goto loc_([0-9A-F]+)', body).group(1), 16)
        if lab != target:
            findings.append(('FAIL', where, f"goto loc_{lab:08X} != alvo 0x{target:08X}"))
    elif re.search(r'sub_[0-9A-F]+\(ctx, base\)', body):
        stats['guard_direct'] += 1
        callee = int(re.search(r'sub_([0-9A-F]+)\(ctx, base\)', body).group(1), 16)
        check_direct(tu, where, callee, target, findings, stats)
    else:
        stats['guard_inline'] += 1
        inner = re.sub(r'^if \([^)]*\) \{', '', body).strip()
        check_inline(where, target, inner, findings)

def audit_runner(findings, stats):
    runner = ROOT / "integration/runner/diag-runner-v197.cpp"
    text = runner.read_text(errors='ignore')
    if re.search(r'^PPC_FUNC\(sub_82BBEB58\)', text, re.M):
        findings.append(('FAIL', 'diag-runner',
            "override forte sub_82BBEB58 ainda no runner (fix deve viver no TU242)"))
    else:
        stats['runner_override_removed'] += 1
    # F: hash tail vs GEN TU324 fragmento sub_82EBDD1C
    lines = text.split('\n')
    tail, cur = [], None
    for l in lines:
        m = re.match(r'guest_tail_([0-9a-f]+):', l)
        if m: cur = int(m.group(1), 16); continue
        if cur is not None:
            m = INSTR.match(l)
            if m and m.group(1) in MNEMONICS:
                tail.append((cur, l.strip()[3:].strip())); cur += 4
            if l.startswith('}') and tail: break
    gen = TU(324, b.GEN / "ppc_recomp.324.cpp")
    start = gen.funcs[0x82EBDD1C][0]
    frag = []
    addr = 0x82EBDD1C
    for j in range(start, len(gen.lines)):
        if j > start and FUNC.match(gen.lines[j]): break
        m = INSTR.match(gen.lines[j])
        if m and m.group(1) in MNEMONICS:
            frag.append((addr, gen.lines[j].strip()[3:].strip())); addr += 4
    stats['hash_tail_instr'] += len(tail)
    if tail == frag[:len(tail)] and len(tail) == len(frag):
        stats['hash_tail_ok'] += 1
    else:
        findings.append(('FAIL', 'diag-runner hash-tail',
            f"replica {len(tail)} instr != fragmento GEN {len(frag)} instr ou conteudo difere"))

def audit_nonapplied(stats):
    for rel in ("round7/fixes/ppc_recomp.324.v198-jumptable-fix.cpp",
                "round7/fixes/ppc_recomp.326.v198-jumptable-fix.cpp",
                "dispatchers/fixes/ppc_recomp.340.v193-jumptable-fix.cpp",
                "round10/fixes/ppc_recomp.228.rodada10-cas-diag.cpp",
                "round10/fixes/ppc_recomp.230.rodada10-fence-diag.cpp"):
        lines = (ROOT / rel).read_text(errors='ignore').split('\n')
        for j, l in enumerate(lines):
            m = CASE.search(l)
            if not m or not m.group(1).lower().startswith('0x8'): continue
            body = re.sub(r'//.*$', '', case_body(lines, j, m.group(2).strip())).strip()
            stats['nonapplied_cases'] += 1
            if not body.startswith('goto') and not re.match(r'sub_', body):
                stats['nonapplied_inline'] += 1

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--verbose', action='store_true')
    args = ap.parse_args()
    findings, stats = [], Counter()
    stats['override_tus'] = len(b.OVERRIDE_SRC)
    audit_applied(findings, stats)
    audit_runner(findings, stats)
    audit_nonapplied(stats)
    print("STATS", dict(sorted(stats.items())))
    bad = 0
    for kind, where, msg in findings:
        if kind in ('FAIL', 'AMBIGUO'): bad += 1
        if args.verbose or kind != 'OK':
            print(f"{kind} {where}: {msg}")
    print(f"RESULT {'FAIL' if bad else 'PASS'} fail/ambiguo={bad} "
          f"inline_ok={sum(1 for f in findings if f[0]=='OK')}")
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main())
