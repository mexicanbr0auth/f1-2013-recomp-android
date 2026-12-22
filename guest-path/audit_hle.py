#!/usr/bin/env python3
"""Auditoria HLE do F1 2013 recomp: imports referenciados pelo codigo gerado
vs definidos no runner vs traps noreturn (traps-v100.cpp, extracted/ somente
leitura). Uso: python3 guest-path/audit_hle.py [--runner v193|v194]
Saida: contagens + listas por categoria (stdout). Nao escreve nada."""
import os
import argparse, glob, re, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GEN = Path(os.environ.get("F1_GENERATED_DIR", ROOT / "generated"))
TRAPS = Path(os.environ.get("F1_TRAPS_SRC", ROOT / "generated/traps-v100.cpp"))

# Classificacao manual dos definidos no runner v193 (revisada lendo o codigo).
# stub = retorno fixo/noop/erro sem semantica completa; parcial = funciona
# num subconjunto e erra/sai fora dele.
STUB = {
    "VdRetrainEDRAM", "VdRetrainEDRAMWorker", "VdIsHSIOTrainingSucceeded",
    "VdSetSystemCommandBufferGpuIdentifierAddress", "KiApcNormalRoutineNop",
    "XGetAVPack", "XamUserGetSigninState", "XamInputGetState",
    "NtQueryFullAttributesFile", "VdCallGraphicsNotificationRoutines",
}
PARTIAL = {
    "XexLoadImage", "XexGetModuleHandle", "XexGetProcedureAddress",
    "XexUnloadImage", "ObReferenceObjectByHandle", "ExGetXConfigSetting",
    "RtlImageXexHeaderField", "MmGetPhysicalAddress", "KeWaitForSingleObject",
    "NtWaitForSingleObjectEx", "ExCreateThread", "RtlRaiseException",
    "KeEnableFpuExceptions", "XamNotifyCreateListener",
    "VdInitializeEngines", "VdShutdownEngines",
}

def defined(path):
    text = Path(path).read_text(errors="ignore")
    out = set(re.findall(r"void __imp__([A-Za-z0-9_]+)\s*\(", text))
    for name in re.findall(r"F1_SHA_IMPL\((Sha[0-9]+),", text):
        out |= {f"XeCrypt{name}{s}" for s in ("Init", "Update", "Final")}
    return out

def referenced():
    ref = set()
    for p in glob.glob(str(GEN / "ppc_recomp.*.cpp")):
        ref |= set(re.findall(r"__imp__([A-Za-z][A-Za-z0-9_]+)\s*\(",
                               Path(p).read_text(errors="ignore")))
    return ref

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--runner", default="v194")
    a = ap.parse_args()
    runner_src = ROOT / f"integration/runner/diag-runner-{a.runner}.cpp"
    run, traps, ref = defined(runner_src), defined(TRAPS), referenced()
    print(f"runner={runner_src.name} definidos={len(run)} traps_noreturn={len(traps)} "
          f"referenciados_gerado={len(ref)}")
    print(f"duplicados runner∩traps (link quebraria sem filtrar traps): {len(run & traps)}")
    if run & traps:
        print("  " + " ".join(sorted(run & traps)))
    print(f"referenciados sem definicao em nenhum: {sorted(ref - run - traps)}")
    print(f"\n[runner stub v193] {len(STUB & run)}: " + " ".join(sorted(STUB & run)))
    print(f"[runner parcial v193] {len(PARTIAL & run)}: " + " ".join(sorted(PARTIAL & run)))
    impl = run - STUB - PARTIAL
    print(f"[runner implementado/outro] {len(impl)}: " + " ".join(sorted(impl)))
    ausentes = sorted((traps - run) & ref)
    print(f"\n[ausente: trap noreturn _Exit(78) se chamado] {len(ausentes)}:")
    for i in range(0, len(ausentes), 6):
        print("  " + " ".join(ausentes[i:i+6]))
    nao_ref = sorted(traps - ref - run)
    print(f"[trap nao referenciado pelo gerado] {len(nao_ref)}: " + " ".join(nao_ref))
    return 0

if __name__ == "__main__":
    sys.exit(main())
