#!/usr/bin/env python3
"""Reproducible VM build for F1 2013 recomp Android (PPC->ARM64). v196: integration/ (draw wiring rodada 3) + runner v194 (HLE/VFS) + traps filtrado + fix 340 v193.

Modes:
  host     libf1host.so + libxenos_vulkan.a via android-app/CMakeLists (NDK r27d)
  sample   representative PPC TUs (min/p25/median/p75/max + func_mapping) + traps + runner obj
  ppc      all 403 ppc_recomp.*.cpp + ppc_func_mapping.cpp (resumable, --jobs N)
  link     link libf1runner.so from build/obj/*.o (needs all 404 + runner + traps + host-build)
  apk      package APK from --host/--runner inputs (default: new host + OLD runner fallback)
  partial  host + sample + apk(hybrid, labelled)

Generated PPC TUs (section C) live under generated/ in this repository
(F1_GENERATED_DIR can point elsewhere). Outputs only under build/.
RAM guard: PPC compiles default --jobs 1 (VM ~7.8GiB, often <1GiB available).
"""
import argparse, hashlib, json, os, resource, secrets, shutil, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent          # raiz do repo
BUILD = ROOT / "build"
OUT = BUILD / "out"
OBJ = BUILD / "obj"
def _env_path(name, default=""):
    v = os.environ.get(name, default)
    return Path(v) if v else Path("")
NDK = _env_path("ANDROID_NDK_HOME") or _env_path("ANDROID_NDK_ROOT")
SDK = _env_path("ANDROID_HOME") or _env_path("ANDROID_SDK_ROOT")
JDK = _env_path("JAVA_HOME")
NINJA = Path(os.environ.get("NINJA", "ninja"))
CXX = NDK / "toolchains/llvm/prebuilt/linux-x86_64/bin/aarch64-linux-android24-clang++"
LIBCXX = NDK / "toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/lib/aarch64-linux-android/libc++_shared.so"
GEN = _env_path("F1_GENERATED_DIR", str(ROOT / "generated"))  # TUs PPC geradas (seção C, no repo)
AUDIT = _env_path("F1_AUDIT_DIR", str(ROOT / "generated/audit"))
PATCHES = _env_path("F1_PATCHES_DIR", str(ROOT / "generated/patches"))
SMOKE = _env_path("F1_SMOKE_DIR", str(ROOT / "generated/smoke"))
GFX_INC = ROOT / "xenos-vulkan/include"
INTEGRATION = ROOT / "integration"
APP = INTEGRATION / "app"  # v195: app próprio (SAF + gera .bin do XEX do usuário)
DRAW_INC = ROOT / "renderer-draw/include"
SIMDE = _env_path("F1_SIMDE_DIR", str(ROOT / "generated/simde"))  # SIMDe (MIT), vendorizado em generated/simde
RUNNER_SRC = INTEGRATION / "runner/diag-runner-v197.cpp"  # v194 + input IPC touch + XAudio->AAudio + stall diag (rodada 6)
TRAPS_SRC = BUILD / "patched/traps-v194.cpp"  # gerado por guest-path/filter-traps.py (205 implementados removidos; restam RtlCaptureContext/RtlUnwind/__C_specific_handler)
OLD_RUNNER = _env_path("F1_OLD_RUNNER_SO", str(OUT / "libf1runner.so"))
# integration/include primeiro: headers copiados (pm4/gpu_worker/xenos_device/
# android_surface/bridge v2) vencem os de xenos-vulkan/.
INCLUDES = [INTEGRATION / "include", DRAW_INC, GFX_INC, SMOKE, GEN, SIMDE]
# v189 link replacements (prebuilt remote objects; sources only partly in backup).
# `ppc` mode compiles the generated originals; see build-report.md for the gap.
OVERRIDE_SRC = {
 336: PATCHES/"ppc_recomp.336.v87.cpp",
 339: AUDIT/"ppc_recomp.339.v133-list-store-watch.cpp",
 # round8 v199: dispatchers crus de jump table computada (lbzx/lhzx+add+bctr)
 # gerados por round8/fix_dispatchers.py a partir da fonte anterior do build
 # (override antigo/GEN/330 patchado preservado); checker round8/
 # check_no_raw_dispatchers.py = 0 crus. Inclui 324/326 (round7 v198 + novos).
 **{i: ROOT/f"generated/overrides/round8/ppc_recomp.{i}.v199-jumptable-fix.cpp" for i in
    (223, 226, 228, 229, 232, 233, 237, 238, 324, 325, 326, 327, 328, 329,
     330, 331, 332, 333, 334, 338, 340, 341, 342, 346, 360)},
 # rodada9 VM-test: dispatcher lwzx tabela absoluta sub_824BCEB8 (checker
 # round8 so via lbzx/lhzx+add); + cases 82EEC790/880 no fix 326 existente.
 # vm-test/fix-raw-dispatchers.py (tabela real do mapped_guest.bin):
 # 138 dispatchers crus lwzx/lbzx/lhzx viraram switch + cases faltantes
 # nos switches round7/8. Restam 84 sites nao resolvidos (alvos em outro
 # fragmento de funcao / sem guard / base nao-lis) - ver vm-test log.
 **{i: ROOT/f"generated/overrides/round8/ppc_recomp.{i}.rodada9-jumptable-fix.cpp" for i in
    (1, 8, 9, 22, 23, 24, 27, 28, 32, 35, 48, 49, 50, 51, 60, 71, 72, 80,
     81, 82, 85, 86, 88, 89, 93, 97, 100, 101, 103, 104, 105, 108, 112, 114,
     115, 117, 118, 119, 122, 128, 142, 143, 144, 145, 149, 150, 154, 156,
     158, 177, 181, 184, 191, 193, 194, 196, 197, 200, 205, 206, 210, 218,
     219, 231, 242, 243, 251, 261, 265, 271, 272, 274, 277, 292, 293, 296,
     300, 302, 305, 306, 311, 316, 320, 321, 322, 349, 351, 352, 402)},
 # rodada10: TU223 format parser sub_82AECA18, jump table lhzx completa
 # (56 entradas/15 alvos; antes if-chain com 2 alvos, %x UNMAPPED).
 223: ROOT/"generated/overrides/round10/ppc_recomp.223.rodada10-jumptable-fix.cpp",
 252: ROOT/"generated/overrides/round10/ppc_recomp.252.rodada10-jumptable-fix.cpp",
 269: ROOT/"generated/overrides/round10/ppc_recomp.269.rodada10-jumptable-fix.cpp",
 242: ROOT/"generated/overrides/round10/ppc_recomp.242.rodada10-jumptable-fix.cpp",
 228: ROOT/"generated/overrides/round8/ppc_recomp.228.v199-jumptable-fix.cpp",
 230: ROOT/"generated/overrides/round10/ppc_recomp.230.rodada10-callback-guard.cpp",
 270: ROOT/"generated/overrides/round10/ppc_recomp.270.rodada10-jumptable-fix.cpp",
 # rodada15: TU172 switch absoluto sub_82883DF0, case 0x82883E50 sem
 # mapping (tabela decodificada como codigo); switch direto nos cases.
 172: ROOT/"generated/overrides/round15/ppc_recomp.172.rodada15-jumptable-fix.cpp",
 # rodada16: TU111 switch absoluto sub_825CF778, case0 0x825CF870 sem
 # mapping (tabela 0x825CF7B4 decodificada como codigo); case0 inline.
 111: ROOT/"generated/overrides/round16/ppc_recomp.111.rodada16-jumptable-fix.cpp",
 # rodada20: jump tables (lwzx absoluto + lbzx/lhzx offset) com entradas
 # sem mapping/case (classe do UNMAPPED 0x82CF82C0 pos-video v210).
 # Alvos na funcao do dispatcher: case/label nestes overrides.
 # Alvos fora: fragmentos + mapping override abaixo.
 # Checker: round20/check_absolute_dispatchers.py (311 sites, 0 unresolved).
 **{i: ROOT/f"generated/overrides/round20/ppc_recomp.{i}.rodada20-jumptable-fix.cpp" for i in
    (223, 232, 233, 242, 327, 333, 334, 340)},
 # rodada22 frente A: vupkd3d128 FLOAT16_4/FLOAT16_2 + vpkd3d128
 # FLOAT16_2 eram __builtin_debugtrap() (fault pc=0 pos-video em
 # sub_8287E318, exit133). Gerados por round22/fix_vupkd3d128.py a
 # partir da fonte efetiva anterior; semantica em
 # round22/fixes/ppc_vupkd3d128.h (83+2+4 sites, 18 TUs).
 **{i: ROOT/f"generated/overrides/round22/ppc_recomp.{i}.rodada22-vupkd3d128-fix.cpp" for i in
    (93, 151, 156, 157, 158, 160, 170, 177, 191, 205, 212, 213, 214,
     228, 231, 234, 270, 271)},
 # rodada22 integrador: vcmpbfp128 debugtrap (proximo fault pos-vupk,
 # sub_824B4408 TU83 exit133 seq266). Spec AltiVec PEM em
 # round22/fixes/ppc_vcmpbfp128.h; gerados por
 # round22/fix_vcmpbfp128.py (7 sites, TU83/150/169/205; 205 empilha
 # sobre o override vupkd3d128 acima, conteudo preservado).
 **{i: ROOT/f"generated/overrides/round22/ppc_recomp.{i}.rodada22-vcmpbfp128-fix.cpp" for i in
    (83, 150, 169, 205)},
}  # per prepare_v186_runtime.py + build_v186_overlap_ea.py + round8
MAPPING_SRC = ROOT/"generated/overrides/round20/ppc_func_mapping.rodada20.cpp"  # GEN + 58 fragmentos rodada20
FRAGMENTS_SRC = ROOT/"generated/overrides/round20/ppc_recomp.round20-fragments.cpp"
def patched_330():
    d = BUILD/"patched/generated"; d.mkdir(parents=True, exist_ok=True)
    dst = d/"ppc_recomp.330.cpp"
    if not dst.is_file():
        shutil.copyfile(GEN/"ppc_recomp.330.cpp", dst)
        for n in ("ppc_recomp.330.cpp.diff","ppc_recomp.330.v59.cpp.diff","ppc_recomp.330.v60.cpp.diff"):
            subprocess.run(["patch","--batch","--forward","--fuzz=0","-p0","-i",str(PATCHES/n)],cwd=d,check=True)
    return dst

def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def run(cmd, **kw):
    print("+", " ".join(map(str, cmd)), flush=True)
    t = time.time(); r = subprocess.run(list(map(str, cmd)), **kw)
    print(f"  exit={r.returncode} wall={time.time()-t:.1f}s "
          f"child_maxrss={resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss//1024}MiB", flush=True)
    return r

def compile_one(src, obj, extra=()):
    obj.parent.mkdir(parents=True, exist_ok=True)
    if obj.is_file() and obj.stat().st_mtime >= Path(src).stat().st_mtime:
        print(f"skip (fresh) {obj.name}"); return (str(src), 0, 0.0, obj.stat().st_size)
    cmd = [CXX, "-std=c++20", "-O2", "-fPIC"]
    cmd += [f"-I{i}" for i in INCLUDES] + list(extra) + ["-c", src, "-o", obj]
    print("+", " ".join(map(str, cmd)), flush=True)
    t = time.time(); r = subprocess.run(list(map(str, cmd)))
    wall = time.time() - t
    rss = resource.getrusage(resource.RUSAGE_CHILDREN).ru_maxrss // 1024
    size = obj.stat().st_size if obj.is_file() else 0
    print(f"  {Path(src).name}: exit={r.returncode} wall={wall:.1f}s child_maxrss={rss}MiB obj={size}", flush=True)
    return (str(src), r.returncode, wall, size)

def host():
    bdir = BUILD / "host-build-v197"
    env = dict(os.environ, PATH=f"{JDK}/bin:{os.environ['PATH']}", JAVA_HOME=str(JDK))
    r = run(["cmake", "-S", INTEGRATION, "-B", bdir, "-G", "Ninja",
             f"-DCMAKE_MAKE_PROGRAM={NINJA}",
             f"-DCMAKE_TOOLCHAIN_FILE={NDK}/build/cmake/android.toolchain.cmake",
             "-DANDROID_ABI=arm64-v8a", "-DANDROID_PLATFORM=24",
             "-DCMAKE_BUILD_TYPE=Release"], env=env)
    if r.returncode: return r.returncode
    r = run(["cmake", "--build", bdir, "--parallel", "2"], env=env)
    if r.returncode: return r.returncode
    OUT.mkdir(parents=True, exist_ok=True)
    shutil.copy2(bdir / "libf1host.so", OUT / "libf1host.so")
    shutil.copy2(bdir / "libf1lzx.so", OUT / "libf1lzx.so")
    print("libf1host.so", (OUT/"libf1host.so").stat().st_size, sha(OUT/"libf1host.so"))
    print("libf1lzx.so", (OUT/"libf1lzx.so").stat().st_size, sha(OUT/"libf1lzx.so"))
    return 0

def sample():
    files = sorted(GEN.glob("ppc_recomp.*.cpp"), key=lambda p: p.stat().st_size)
    picks = [("min", files[0]), ("p25", files[len(files)//4]), ("median", files[len(files)//2]),
             ("p75", files[3*len(files)//4]), ("max", files[-1])]
    results = []
    for label, f in picks:
        print(f"== sample {label} {f.name} src={f.stat().st_size}")
        results.append((label, compile_one(f, OBJ / (f.stem + ".o"))))
    print("== ppc_func_mapping.cpp"); results.append(("mapping", compile_one(GEN/"ppc_func_mapping.cpp", OBJ/"ppc_func_mapping.o")))
    print("== traps-v194.cpp (filtrado)"); results.append(("traps", compile_one(TRAPS_SRC, OBJ/"traps-v194.o")))
    print("== runner diag v197"); results.append(("runner", compile_one(RUNNER_SRC, OBJ/"runner-v197.o")))
    (BUILD/"sample-results.json").write_text(json.dumps(results, indent=2))
    return 0 if all(rc == 0 for _, (_, rc, _, _) in results) else 1

def ppc(jobs):
    jobs_list = []
    for i in range(403):
        src = OVERRIDE_SRC.get(i) or (patched_330() if i == 330 else GEN / f"ppc_recomp.{i}.cpp")
        jobs_list.append((src, OBJ / f"ppc_recomp.{i}.o"))
    jobs_list.append((MAPPING_SRC, OBJ / "ppc_func_mapping.o"))
    jobs_list.append((FRAGMENTS_SRC, OBJ / "ppc_recomp.round20-fragments.o"))
    missing = [s for s, _ in jobs_list if not s.is_file()]
    if missing: print("missing", missing); return 2
    print(f"compiling {len(jobs_list)} TUs jobs={jobs} overrides={sorted(OVERRIDE_SRC)+[330]}", flush=True)
    with ThreadPoolExecutor(max_workers=jobs) as ex:
        res = list(ex.map(lambda so: compile_one(so[0], so[1]), jobs_list))
    bad = [r for r in res if r[1] != 0]
    print(f"done ok={len(res)-len(bad)} fail={len(bad)} total_wall_sum={sum(r[2] for r in res):.0f}s")
    return 1 if bad else 0

def link():
    objs = [OBJ / f"ppc_recomp.{i}.o" for i in range(403)] + [OBJ / "ppc_func_mapping.o", OBJ / "ppc_recomp.round20-fragments.o"]
    need = [OBJ/"runner-v197.o", OBJ/"traps-v194.o", BUILD/"host-build-v197/libxenos_vulkan.a"] + objs
    missing = [str(p) for p in need if not p.is_file()]
    if missing: print(f"link: {len(missing)} missing inputs, first: {missing[:5]}"); return 2
    OUT.mkdir(parents=True, exist_ok=True)
    out = OUT / "libf1runner.so"
    r = run([CXX, "-shared", "-fPIC", "-Wl,--wrap=_Z12sub_82F8FA28R10PPCContextPh",
             "-Wl,--gc-sections", "-Wl,-z,max-page-size=16384", "-Wl,-soname,libf1runner.so",
             "-o", out, OBJ/"runner-v197.o", OBJ/"traps-v194.o", *objs,
             BUILD/"host-build-v197/libxenos_vulkan.a", "-lvulkan", "-landroid", "-llog", "-ldl", "-pthread"])
    if r.returncode == 0: print(out, out.stat().st_size, sha(out))
    return r.returncode

def apk(host_so, runner_so, out_name):
    bt = SDK / "build-tools/35.0.0"
    jar = SDK / "platforms/android-35/android.jar"
    work = BUILD / "apk-work"; shutil.rmtree(work, ignore_errors=True)
    (work/"classes").mkdir(parents=True); (work/"dex").mkdir(); (work/"stage/lib/arm64-v8a").mkdir(parents=True)
    env = dict(os.environ, PATH=f"{JDK}/bin:{bt}:{os.environ['PATH']}", JAVA_HOME=str(JDK))
    steps = [
        [JDK/"bin/javac", "--release", "8", "-encoding", "UTF-8", "-classpath", jar, "-d", work/"classes",
         APP/"src/main/java/com/f1recomp/MainActivity.java",
         APP/"src/main/java/com/f1recomp/RunnerService.java",
         APP/"src/main/java/com/f1recomp/SurfaceCycle.java",
         APP/"src/main/java/com/f1recomp/HudMetrics.java",
         APP/"src/main/java/com/f1recomp/HubConfig.java",
         APP/"src/main/java/com/f1recomp/HudView.java",
         APP/"src/main/java/com/f1recomp/InputStateWriter.java",
         APP/"src/main/java/com/f1recomp/TouchMath.java",
         APP/"src/main/java/com/f1recomp/TouchControlsView.java"],
        [JDK/"bin/jar", "cf", work/"classes.jar", "-C", work/"classes", "."],
        [bt/"d8", "--min-api", "24", "--lib", jar, "--output", work/"dex", work/"classes.jar"],
        [bt/"aapt2", "link", "-I", jar, "--manifest", APP/"src/main/AndroidManifest.xml",
         "-A", APP/"src/main/assets", "-o", work/"unsigned.apk"],
    ]
    for s in steps:
        r = run(s, env=env)
        if r.returncode: return r.returncode
    run(["zip", "-qj", work/"unsigned.apk", work/"dex/classes.dex"], env=env)
    shutil.copy2(host_so, work/"stage/lib/arm64-v8a/libf1host.so")
    shutil.copy2(runner_so, work/"stage/lib/arm64-v8a/libf1runner.so")
    shutil.copy2(LIBCXX, work/"stage/lib/arm64-v8a/libc++_shared.so")
    shutil.copy2(OUT/"libf1lzx.so", work/"stage/lib/arm64-v8a/libf1lzx.so")
    run(["zip", "-q", "-r", work/"unsigned.apk", "lib"], cwd=work/"stage", env=env)
    ks = BUILD / "debug.keystore"
    ks_pass_file = BUILD / "debug-keystore-password.txt"  # local, gitignored
    ks_pass = os.environ.get("F1_DEBUG_KEYSTORE_PASSWORD", "")
    if not ks_pass and ks_pass_file.is_file():
        ks_pass = ks_pass_file.read_text().strip()
    if not ks.is_file():
        if not ks_pass:
            ks_pass = secrets.token_urlsafe(24)
            BUILD.mkdir(parents=True, exist_ok=True)
            ks_pass_file.write_text(ks_pass + "\n")
            ks_pass_file.chmod(0o600)
        r = run([JDK/"bin/keytool", "-genkeypair", "-keystore", ks, "-storepass", ks_pass,
                 "-keypass", ks_pass, "-alias", "f1recompdev", "-keyalg", "RSA", "-keysize", "2048",
                 "-validity", "10000", "-dname", "CN=F1 Recomp Development,O=Local,C=BR"], env=env)
        if r.returncode: return r.returncode
    OUT.mkdir(parents=True, exist_ok=True)
    out = OUT / out_name
    r = run([bt/"zipalign", "-f", "4", work/"unsigned.apk", work/"aligned.apk"], env=env)
    if r.returncode: return r.returncode
    r = run([bt/"apksigner", "sign", "--ks", ks, "--ks-key-alias", "f1recompdev",
             "--ks-pass", f"pass:{ks_pass}", "--key-pass", f"pass:{ks_pass}",
             "--out", out, work/"aligned.apk"], env=env)
    if r.returncode: return r.returncode
    r = run([bt/"apksigner", "verify", "--verbose", out], env=env)
    print(out, out.stat().st_size, sha(out))
    return r.returncode

def main():
    ap = argparse.ArgumentParser(); ap.add_argument("mode", choices=["host","sample","ppc","link","apk","partial"])
    ap.add_argument("--jobs", type=int, default=1)
    ap.add_argument("--host", default=str(OUT/"libf1host.so"))
    ap.add_argument("--runner", default=str(OLD_RUNNER))
    ap.add_argument("--apk-name", default="F1-Recomp-dev-vm-host-oldrunner.apk")
    a = ap.parse_args()
    missing_env = [n for n, v in [("ANDROID_NDK_HOME", NDK), ("ANDROID_HOME", SDK), ("JAVA_HOME", JDK)] if not str(v)]
    if missing_env:
        print("defina no ambiente:", ", ".join(missing_env)); return 2
    for p in [CXX, JDK/"bin/java"]:
        if not Path(p).exists(): print("missing toolchain", p); return 2
    if a.mode == "host": return host()
    if a.mode == "sample": return sample()
    if a.mode == "ppc": return ppc(a.jobs)
    if a.mode == "link": return link()
    if a.mode == "apk": return apk(a.host, a.runner, a.apk_name)
    rc = host() or sample()
    return rc or apk(a.host, a.runner, a.apk_name)

if __name__ == "__main__": sys.exit(main())
