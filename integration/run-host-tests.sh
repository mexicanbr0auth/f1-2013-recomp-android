#!/usr/bin/env bash
# Teste de integração host v193 (lavapipe). Compila as cópias de integration/
# + renderer-draw (mesmo código do APK, exceto host Android/runner PPC).
set -euo pipefail
cd "$(dirname "$0")"
ROOT=..
GFX=$ROOT/xenos-vulkan
for icd in /usr/share/vulkan/icd.d/lvp_icd*.json; do
  [ -f "$icd" ] && export VK_ICD_FILENAMES="$icd"
done
# Fallback VM sem pacotes apt: lavapipe extraído de .deb em /tmp (ver REPORT).
if [ -z "${VK_ICD_FILENAMES:-}" ] && [ -f /tmp/lavapipe/root/usr/share/vulkan/icd.d/lvp_icd.json ]; then
  export VK_ICD_FILENAMES=/tmp/lavapipe/root/usr/share/vulkan/icd.d/lvp_icd.json
  export LD_LIBRARY_PATH="/tmp/lavapipe/root/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
fi
mkdir -p build-host
# Headers Vulkan: sistema (libvulkan-dev) ou vk-inc do NDK se a VM resetou.
VK_INC=()
VK_LIB=-lvulkan
if [ ! -f /usr/include/vulkan/vulkan.h ]; then
  NDK=${ANDROID_NDK_HOME:-}
  mkdir -p build-host/vk-inc
  ln -sfn "$NDK/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/include/vulkan" build-host/vk-inc/vulkan
  ln -sfn "$NDK/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/include/vk_video" build-host/vk-inc/vk_video
  VK_INC=(-Ibuild-host/vk-inc)
  VK_LIB=-l:libvulkan.so.1
fi
g++ -std=c++20 -O2 -Wall -Wextra -Wno-missing-field-initializers \
  "${VK_INC[@]}" -Iinclude -I"$GFX/include" -I"$ROOT/renderer-draw/include" \
  -I"$ROOT/renderer-draw/tests" \
  -o build-host/integration_fixture_test \
  tests/integration_fixture_test.cpp \
  src/draw_integration.cpp "$GFX/src/gpu_worker.cpp" src/pm4.cpp \
  src/xenos_device.cpp src/vulkan_device.cpp \
  "$GFX/src/guest_ring.cpp" "$GFX/src/guest_memory.cpp" \
  "$GFX/src/vulkan_queue_fence.cpp" "$GFX/src/vulkan_buffer.cpp" \
  "$ROOT/renderer-draw/src/backend.cpp" \
  "$ROOT/renderer-draw/src/shader.cpp" \
  "$ROOT/renderer-draw/src/state.cpp" \
  "$ROOT/renderer-draw/src/vulkan_backend.cpp" \
  $VK_LIB -pthread
./build-host/integration_fixture_test

# Fixture integrada v194 (bool/loop via SET_CONSTANT, mips, resolve writeback).
g++ -std=c++20 -O2 -Wall -Wextra -Wno-missing-field-initializers \
  "${VK_INC[@]}" -Iinclude -I"$GFX/include" -I"$ROOT/renderer-draw/include" \
  -I"$ROOT/renderer-draw/tests" \
  -o build-host/wiring_v194_test \
  tests/wiring_v194_test.cpp \
  src/draw_integration.cpp src/pm4.cpp \
  "$ROOT/renderer-draw/src/backend.cpp" \
  "$ROOT/renderer-draw/src/shader.cpp" \
  "$ROOT/renderer-draw/src/state.cpp" \
  "$ROOT/renderer-draw/src/vulkan_backend.cpp" \
  $VK_LIB -pthread
./build-host/wiring_v194_test
