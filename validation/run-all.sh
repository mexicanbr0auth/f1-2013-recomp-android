#!/usr/bin/env bash
# F1 2013 recomp — offline validation harness (VM only, no device).
# 1) Vulkan host probe (lavapipe)  2) PM4 replay of captured v190/v191 logs
# 3) renderer smoke tests (CPU + Vulkan, incl. the 4 that needed headers)
# 4) SPIR-V compile+validate      5) synthetic triangle fixture + readback
# Exit nonzero if any step fails. Artifacts in out/, binaries in build/.
set -uo pipefail
cd "$(dirname "$0")"
ROOT=..
RENDERER=$ROOT/xenos-vulkan
LOGS=${F1_PM4_LOG_DIR:-}  # logs capturados locais (não versionados); replay pula sem eles
mkdir -p build out
FAIL=0
step() { echo; echo "=== $* ==="; }
run() { echo "+ $*"; "$@" || FAIL=1; }

# Force lavapipe when present so results are driver-deterministic.
for icd in /usr/share/vulkan/icd.d/lvp_icd*.json; do
  [ -f "$icd" ] && export VK_ICD_FILENAMES="$icd"
done
# Fallback VM sem pacotes apt (v194): lavapipe extraido em /tmp + headers
# Vulkan do NDK (vk-inc) + spirv-tools/glslc do NDK. Sem isso os smokes
# falham no link (-lvulkan) e spirv-val/glslang somem do PATH.
NDK=${ANDROID_NDK_HOME:-}
VK_INC=()
VK_LIB=-lvulkan
if [ -z "${VK_ICD_FILENAMES:-}" ] && [ -f /tmp/lavapipe/root/usr/share/vulkan/icd.d/lvp_icd.json ]; then
  export VK_ICD_FILENAMES=/tmp/lavapipe/root/usr/share/vulkan/icd.d/lvp_icd.json
  export LD_LIBRARY_PATH="/tmp/lavapipe/root/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
fi
if [ ! -f /usr/include/vulkan/vulkan.h ] && [ -d "$NDK" ]; then
  mkdir -p build/vk-inc
  ln -sfn "$NDK/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/include/vulkan" build/vk-inc/vulkan
  ln -sfn "$NDK/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/include/vk_video" build/vk-inc/vk_video
  VK_INC=(-Ibuild/vk-inc)
  VK_LIB=-l:libvulkan.so.1
fi
if ! command -v spirv-val >/dev/null && [ -x "$NDK/shader-tools/linux-x86_64/spirv-val" ]; then
  export PATH="$NDK/shader-tools/linux-x86_64:$PATH"
fi
echo "VK_ICD_FILENAMES=${VK_ICD_FILENAMES:-<default loader search>}"

step "toolchain"
for t in g++ glslangValidator spirv-val spirv-dis vulkaninfo; do
  printf '%-18s %s\n' "$t" "$(command -v "$t" || echo MISSING)"
done
dpkg -l libvulkan-dev mesa-vulkan-drivers vulkan-tools spirv-tools glslang-tools 2>/dev/null \
  | awk '/^ii/{print $2, $3}'

step "vulkan host probe"
run g++ -std=c++20 -O2 -Wall -Wextra -Wno-missing-field-initializers "${VK_INC[@]}" -o build/vk_fixture vk_fixture.cpp $VK_LIB
run ./build/vk_fixture --probe
if command -v vulkaninfo >/dev/null; then run vulkaninfo --summary; else echo "vulkaninfo MISSING (probe acima cobre)"; fi

step "PM4 replay (logs capturados v190/v191, parser atual)"
run g++ -std=c++20 -O2 -Wall -Wextra -Wno-missing-field-initializers -I"$RENDERER/include" \
  -o build/pm4_replay pm4_replay.cpp "$RENDERER/src/pm4.cpp"
if [ -n "$LOGS" ] && [ -f "$LOGS/runner-v190-captured.log" ]; then
  run ./build/pm4_replay "$LOGS/runner-v190-captured.log" \
                         "$LOGS/runner-v191-captured.log"
else
  echo "SKIP replay: defina F1_PM4_LOG_DIR com logs capturados locais"
fi

step "renderer smoke tests (compilados da fonte atual, sem editar renderer)"
# Library objects: every src/*.cpp except the Android-only surface.
LIBSRC=$(ls "$RENDERER"/src/*.cpp | grep -v android_surface)
mkdir -p build/libobj
LIBOBJ=""
for src in $LIBSRC; do
  obj="build/libobj/$(basename "$src" .cpp).o"
  g++ -std=c++20 -O2 -Wall -Wextra -Wno-missing-field-initializers \
    "${VK_INC[@]}" -I"$RENDERER/include" -c "$src" -o "$obj" || FAIL=1
  LIBOBJ="$LIBOBJ $obj"
done
for t in pm4-smoke gpu-worker-smoke guest-memory-ring-smoke \
         guest-ring-worker-smoke vulkan-attach-smoke vulkan-buffer-smoke \
         vulkan-capabilities xenos-device-smoke; do
  if g++ -std=c++20 -O2 -Wall -Wextra -Wno-missing-field-initializers "${VK_INC[@]}" -I"$RENDERER/include" \
       -o "build/$t" "$RENDERER/tests/$t.cpp" $LIBOBJ $VK_LIB -pthread \
       2> "out/$t.build.log"; then
    echo "+ $t (build ok)"
    timeout 30 "./build/$t" > "out/$t.log" 2>&1
    rc=$?
    echo "  exit=$rc  $(tail -n 1 "out/$t.log")"
    [ $rc -eq 0 ] || FAIL=1
  else
    echo "FAIL build $t (ver out/$t.build.log)"; FAIL=1
  fi
done

step "shaders GLSL -> SPIR-V 1.3 (vulkan1.1) + spirv-val"
if command -v glslangValidator >/dev/null; then
  run glslangValidator -V --target-env vulkan1.1 shaders/triangle.vert \
    -o build/triangle.vert.spv
  run glslangValidator -V --target-env vulkan1.1 shaders/triangle.frag \
    -o build/triangle.frag.spv
else
  # glslc do NDK (mesmo frontend glslang).
  run glslc --target-env=vulkan1.1 shaders/triangle.vert -o build/triangle.vert.spv
  run glslc --target-env=vulkan1.1 shaders/triangle.frag -o build/triangle.frag.spv
fi
run spirv-val --target-env vulkan1.1 build/triangle.vert.spv
run spirv-val --target-env vulkan1.1 build/triangle.frag.spv
spirv-dis build/triangle.frag.spv | head -n 5

step "fixture de render sintetico (NAO e frame do F1)"
run ./build/vk_fixture build/triangle.vert.spv build/triangle.frag.spv \
  out/triangle.ppm out/triangle.rgba
sha256sum build/triangle.vert.spv build/triangle.frag.spv \
          out/triangle.ppm out/triangle.rgba | tee out/hashes.txt
if [ -f expected-hashes.txt ]; then
  # Compare only the image hashes (SPIR-V may vary with glslang version).
  grep -E 'triangle\.(ppm|rgba)' out/hashes.txt > out/image-hashes.txt
  if diff -u expected-hashes.txt out/image-hashes.txt; then
    echo "PASS hash da imagem == expected-hashes.txt (lavapipe)"
  else
    echo "FAIL hash da imagem difere de expected-hashes.txt"; FAIL=1
  fi
fi

echo
[ $FAIL -eq 0 ] && echo "RUN-ALL PASS" || echo "RUN-ALL FAIL"
exit $FAIL
