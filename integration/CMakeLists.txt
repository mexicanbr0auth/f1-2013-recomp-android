# Build Android v193: host + xenos_vulkan + renderer-draw integrados.
# Fontes modificadas vivem em integration/ (cópias); base em xenos-vulkan/.
# Ordem de includes: integration/include primeiro (headers copiados vencem),
# depois xenos-vulkan (guest_ring/guest_memory/vulkan_buffer/vulkan_queue_fence)
# e renderer-draw/include.
cmake_minimum_required(VERSION 3.22.1)
project(f1_recomp_android_v193 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(F1_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(XENOS_ROOT "${F1_ROOT}/xenos-vulkan")
set(DRAW_ROOT "${F1_ROOT}/renderer-draw")
add_library(xenos_vulkan STATIC
    src/android_surface.cpp
    src/draw_integration.cpp
    ${XENOS_ROOT}/src/gpu_worker.cpp
    src/pm4.cpp
    src/vulkan_device.cpp
    src/xenos_device.cpp
    ${XENOS_ROOT}/src/guest_memory.cpp
    ${XENOS_ROOT}/src/guest_ring.cpp
    ${XENOS_ROOT}/src/vulkan_buffer.cpp
    ${XENOS_ROOT}/src/vulkan_queue_fence.cpp
    ${DRAW_ROOT}/src/backend.cpp
    ${DRAW_ROOT}/src/shader.cpp
    ${DRAW_ROOT}/src/state.cpp
    ${DRAW_ROOT}/src/vulkan_backend.cpp)
target_include_directories(xenos_vulkan PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${XENOS_ROOT}/include
    ${DRAW_ROOT}/include)
target_compile_definitions(xenos_vulkan PUBLIC VK_USE_PLATFORM_ANDROID_KHR)
# -Wno-missing-field-initializers: renderer-draw usa designated-less
# aggregate init de structs Vulkan (sType only); resto continua -Werror.
target_compile_options(xenos_vulkan PRIVATE -Wall -Wextra -Wpedantic -Werror
    -Wno-missing-field-initializers)
find_library(vulkan-lib vulkan REQUIRED)
find_library(android-lib android REQUIRED)
find_library(log-lib log REQUIRED)
# v195: geração do mapped_guest.bin a partir do XEX no próprio app.
# libmspack (LZX) é LGPL-2.1: fica em .so separada, linkada dinamicamente.
set(XEXGEN_ROOT "${F1_ROOT}/xexgen")
add_library(f1lzx SHARED
    ${XEXGEN_ROOT}/src/f1_lzx.cpp
    ${XEXGEN_ROOT}/thirdparty/libmspack/mspack/lzxd.c)
target_include_directories(f1lzx PRIVATE
    ${XEXGEN_ROOT}/thirdparty/libmspack/mspack)
add_library(f1host SHARED host/android_host.cpp
    ${XEXGEN_ROOT}/src/xexgen.cpp
    ${XEXGEN_ROOT}/thirdparty/tiny-aes/aes.c)
target_include_directories(f1host PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${XENOS_ROOT}/include
    ${DRAW_ROOT}/include
    ${XEXGEN_ROOT}/include)
target_compile_options(f1host PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_link_libraries(f1host PRIVATE xenos_vulkan f1lzx ${vulkan-lib} ${android-lib} ${log-lib} dl)
