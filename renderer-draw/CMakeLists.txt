cmake_minimum_required(VERSION 3.22)
project(xenos_draw LANGUAGES CXX)

# Núcleo CPU (estado/shader/backend PM4): sem dependência de Vulkan.
add_library(xenos_draw STATIC
  src/state.cpp
  src/shader.cpp
  src/backend.cpp)
target_include_directories(xenos_draw PUBLIC include)
target_compile_features(xenos_draw PUBLIC cxx_std_20)
target_compile_options(xenos_draw PRIVATE -Wall -Wextra -Wpedantic -Werror -Wno-missing-field-initializers)

# Backend Vulkan 1.1. Headers: find_package(Vulkan) ou -DVULKAN_INCLUDE_DIR=
# (ex.: sysroot do NDK no host sem SDK Vulkan instalado).
option(XENOS_DRAW_BUILD_VULKAN "Build Vulkan backend" ON)
if(XENOS_DRAW_BUILD_VULKAN)
  add_library(xenos_draw_vulkan STATIC src/vulkan_backend.cpp)
  target_include_directories(xenos_draw_vulkan PUBLIC include)
  target_compile_features(xenos_draw_vulkan PUBLIC cxx_std_20)
  target_compile_options(xenos_draw_vulkan PRIVATE -Wall -Wextra -Wpedantic -Werror -Wno-missing-field-initializers)
  target_link_libraries(xenos_draw_vulkan PUBLIC xenos_draw)
  if(DEFINED VULKAN_INCLUDE_DIR)
    target_include_directories(xenos_draw_vulkan PUBLIC ${VULKAN_INCLUDE_DIR})
    if(ANDROID)
      target_link_libraries(xenos_draw_vulkan PUBLIC vulkan)
    elseif(DEFINED VULKAN_LIBRARY)
      target_link_libraries(xenos_draw_vulkan PUBLIC ${VULKAN_LIBRARY})
    endif()
  else()
    find_package(Vulkan REQUIRED)
    target_link_libraries(xenos_draw_vulkan PUBLIC Vulkan::Vulkan)
  endif()
endif()

option(XENOS_DRAW_BUILD_TESTS "Build host fixture test" OFF)
if(XENOS_DRAW_BUILD_TESTS)
  # CommandProcessor existente (PM4) p/ exercitar a integração real.
  set(XENOS_VK_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../xenos-vulkan"
      CACHE PATH "xenos-vulkan existente")
  add_executable(draw_fixture_test tests/draw_fixture_test.cpp
    ${XENOS_VK_DIR}/src/pm4.cpp)
  target_include_directories(draw_fixture_test PRIVATE ${XENOS_VK_DIR}/include)
  target_link_libraries(draw_fixture_test PRIVATE xenos_draw xenos_draw_vulkan)
  target_compile_options(draw_fixture_test PRIVATE -Wall -Wextra -Wpedantic -Werror -Wno-missing-field-initializers)
  add_executable(shader_cf_test tests/shader_cf_test.cpp)
  target_link_libraries(shader_cf_test PRIVATE xenos_draw xenos_draw_vulkan)
  target_compile_options(shader_cf_test PRIVATE -Wall -Wextra -Wpedantic -Werror -Wno-missing-field-initializers)
  add_executable(shader_real_ucode_test tests/shader_real_ucode_test.cpp)
  target_link_libraries(shader_real_ucode_test PRIVATE xenos_draw)
  target_compile_options(shader_real_ucode_test PRIVATE -Wall -Wextra -Wpedantic -Werror -Wno-missing-field-initializers)
  add_executable(texture_detile_test tests/texture_detile_test.cpp)
  target_link_libraries(texture_detile_test PRIVATE xenos_draw)
  target_compile_options(texture_detile_test PRIVATE -Wall -Wextra -Wpedantic -Werror -Wno-missing-field-initializers)
  add_executable(render_smoke_test tests/render_smoke_test.cpp
    ${XENOS_VK_DIR}/src/pm4.cpp)
  target_include_directories(render_smoke_test PRIVATE ${XENOS_VK_DIR}/include)
  target_link_libraries(render_smoke_test PRIVATE xenos_draw xenos_draw_vulkan)
  target_compile_options(render_smoke_test PRIVATE -Wall -Wextra -Wpedantic -Werror -Wno-missing-field-initializers)
endif()
