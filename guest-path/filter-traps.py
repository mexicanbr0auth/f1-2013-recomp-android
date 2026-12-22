#!/usr/bin/env python3
"""Gera traps filtrado: remove de traps-v100.cpp (extracted/, somente
leitura) os __imp__* que o diag-runner-v194.cpp ja implementa, senao o
link falha com simbolo duplicado.

Uso: python3 guest-path/filter-traps.py [saida]
Padrao: build/patched/traps-v194.cpp
Coordenador: apontar TRAPS_SRC do build/build.py p/ a saida (e RUNNER_SRC
p/ diag-runner-v194.cpp, objeto runner-v194.o)."""
import re, sys
import os
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RUNNER = ROOT / "integration/runner/diag-runner-v194.cpp"
TRAPS = Path(os.environ.get("F1_TRAPS_SRC", ROOT / "generated/traps-v100.cpp"))

def main():
    out = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "build/patched/traps-v194.cpp"
    runner_text = RUNNER.read_text(errors="ignore")
    implemented = set(re.findall(r"void __imp__([A-Za-z0-9_]+)\s*\(",
                                 runner_text))
    for name in re.findall(r"F1_SHA_IMPL\((Sha[0-9]+),", runner_text):
        implemented |= {f"XeCrypt{name}{s}" for s in ("Init", "Update", "Final")}
    kept, removed = [], []
    for line in TRAPS.read_text(errors="ignore").splitlines(True):
        m = re.search(r"void __imp__([A-Za-z0-9_]+)\s*\(", line)
        if m and m.group(1) in implemented:
            removed.append(m.group(1))
        else:
            kept.append(line)
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("".join(kept))
    print(f"traps filtrado -> {out}")
    print(f"removidos (implementados na v194): {len(removed)}")
    print("restantes (trap noreturn): " +
          " ".join(sorted(set(re.findall(r'void __imp__([A-Za-z0-9_]+)\s*\(',
                                         ''.join(kept))))))
    return 0

if __name__ == "__main__":
    sys.exit(main())
