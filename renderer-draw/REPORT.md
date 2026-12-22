# Renderer draw — DRAW_INDX/DRAW_INDX_2 de ponta a ponta (offline)

Data: 2026-12-21. Frente exclusiva do draw; nada em `extracted/` foi alterado,
nenhum APK compilado, aparelho não tocado, nenhum XEX/jogo baixado.

## Resultado (fato medido na VM)

Caminho completo funcionando offline com fixture sintética própria:
PM4 (regs type-0 + `SET_CONSTANT` + `IM_LOAD_IMMEDIATE` VS/PS + `DRAW_INDX`
indexado) → estado decodificado → ucode traduzido p/ SPIR-V 1.3 → buffers
guest decodificados (endian) → textura BC1→RGBA8 → pipeline Vulkan →
render em **lavapipe** com readback conferido (centro do triângulo
RGBA=62,0,0,255 = interpolador × textura vermelha; canto = clear).
`spirv-val --target-env vulkan1.1` OK nos 3 shaders da fixture.
Compile Android arm64 (NDK r27d, API 26) OK nos 4 `.cpp`. Isso prova o
mecanismo; **não** prova que shader do F1 traduz (nenhum ucode real capturado
ainda — gates abaixo dizem exatamente onde ele pode cair).

## Arquivos (tudo novo, em `renderer-draw/`)

| Arquivo | Linhas | Conteúdo |
|---|---|---|
| `include/xenos_draw/xenos_draw.h` | 329 | API CPU: estado, fetch constants, buffers, BC, tradutor, `DrawBackend` |
| `include/xenos_draw/vulkan_backend.h` | 89 | API Vulkan: `VulkanDrawRenderer`, host RT, `record_draw`, `expand_primitives` |
| `src/state.cpp` | 615 | Decode registradores/viewport/scissor/blend/depth/stencil, draw packet, fetch constants, índices/vértices com endian+range-check, BC1/2/3→RGBA8, textura linear |
| `src/shader.cpp` | 1313 | Parser CF/fetch/ALU ucode + emissor SPIR-V 1.3 próprio (sem glslang) |
| `src/backend.cpp` | 324 | Handler PM4: SET_CONSTANT/2, SET_SHADER_CONSTANTS, LOAD_ALU_CONSTANT, IM_LOAD(_IMMEDIATE), DRAW_INDX(_2) → `PreparedDraw` |
| `src/vulkan_backend.cpp` | 848 | Pipeline cache, descritores (UBO c0..255 binding 0, texturas binding 1+tf), uploads, sampler por fetch constant, host RT cor+depth, record com viewport/scissor dinâmicos |
| `tests/fixture_common.h` | 165 | Mini-assembler ucode + guest + stream PM4 da fixture (reutilizável) |
| `tests/draw_fixture_test.cpp` | 341 | Parse→estado→SPIR-V→PreparedDraw via `CommandProcessor` existente + rejeições |
| `tests/render_smoke_test.cpp` | 168 | Render lavapipe/device real + readback (skip=77 sem device) |
| `CMakeLists.txt`, `LICENSE-THIRD-PARTY.md` | — | Build host/Android; licenças |

Alterações em arquivos existentes: **nenhuma**.

## O que está implementado

1. **Estado PM4**: viewport (PA_CL_VPORT scale/offset+VTE → VkViewport com
   altura negativa p/ flip Y D3D), scissor window∩screen+offset, blend
   RT0 (factor/op/máscara/constante), depth/stencil (func/ops/ref/mask,
   backface), cull/front, alpha test/to-mask (gate), surface/color/depth
   info, SQ_PROGRAM_CNTL, VGT_INDX_OFFSET/multi-prim reset.
2. **Draw packet**: `DRAW_INDX` (viz token) e `DRAW_INDX_2`; DMA indexado
   16/32-bit com os 4 endian (incl. troca de halfwords no dword p/ idx16),
   auto-index, `indx_offset` via vertexOffset, restart multi-prim →
   `0xFFFFFFFF`, quad list/strip e polygon expandidos, rectangle list = gate.
   BIN (0x34/0x35), índices imediatos e draw predicado/viz-condicional =
   erro nomeado.
3. **Buffers guest**: vfetch vira vertex input Vulkan — atributo decodificado
   na CPU p/ float4 (formatos 8_8_8_8, 2_10_10_10, 10_11_11, 11_11_10,
   16_16(_FLOAT), 16_16_16_16(_FLOAT), 32/32_32/32_32_32_32(_FLOAT),
   32_32_32_FLOAT; signed/normalized/exp_adjust/endian; range-check contra
   `size` da fetch constant e contra o guest). Só vértices referenciados
   (0..max_index). Índice calculado (src≠r0.x ou r0 sobrescrito) = gate.
4. **Shader ucode→SPIR-V 1.3**: CF nop/exec/exec_end/alloc/mark_vs_fetch_done;
   vfetch full/mini; tfetch2D (bias suportado; offset/LOD manual/denorm =
   gate); ALU vetorial add/mul(legada D3D9)/max/min/seq/sgt/sge/sne/frc/
   trunc/floor/mad(não-fused)/cnd_*/dp4/dp3/dp2add/max4/dst/kill_*;
   escalar adds/muls/maxs/mins/seqs/sgts/sges/snes/frcs/truncs/floors/exp/
   log(c)/rcp(c/f)/rsq(c/f)/subs(+prev)/setp_*/kills_*/sqrt/sin/cos/
   retain_prev; predicado p0; clamp; exports VS oPos+o0..15, PS oC0..3+
   oDepth, máscaras de export incl. const 0/1; constantes c0..255 em UBO.
   Rejeição explícita: cond/loop/call/jump CF, endereçamento relativo
   (aL/a0, temp relativo), memexport, cube/3D/1D tfetch, getCompTexLOD/
   gradients/weights, mulsc/addsc/subsc, maxas (a0), setp_*_push, cube,
   oPts/eA/eM, VS sem oPos, PS sem cor.
5. **Pipeline/RT/present**: Vulkan 1.1, host RT único cor+depth/stencil 1x
   (`create_host_rt`, finalLayout TRANSFER_SRC p/ readback/cópia) ou
   render direto no render pass/framebuffer do owner (swapchain).
   `record_draw(cmd, render_pass, framebuffer, extent, ...)` grava uploads+
   barriers+render pass+draw fora de render pass; **submit/present são do
   owner** (serializado por ele); `DrawResources` vive até a fence;
   `renderer.shutdown()` antes de destruir o VkDevice.
6. **Textura**: fetch constant completa decodificada; BC1/BC2/BC3 e
   8_8_8_8 **lineares** → RGBA8 CPU (endian, pitch, swizzle via image view,
   sampler clamp/filter/mip da constante). Gates: tiled, outros formatos,
   dimensão ≠2D, sign≠unsigned, exp_adjust≠0, num_format inteiro, MRT,
   alpha test/to-mask, exp_bias≠0, resolve EDRAM (mode=copy), param_gen,
   VS export mode≠0.

## Licenças

Código próprio; layouts de hardware conforme definições públicas do Xenia
(BSD-3) consultadas como especificação — nenhum arquivo copiado (clone de
referência ficou em `/tmp`, fora do projeto). Detalhe em
`LICENSE-THIRD-PARTY.md`; headers de `xenos_draw.h`/`state.cpp`/`shader.cpp`
carregam o crédito.

## Como rodar os testes (host)

```sh
cd renderer-draw
NDK=${ANDROID_NDK_HOME:?defina ANDROID_NDK_HOME}
mkdir -p build-host/vk-inc
ln -sfn $NDK/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/include/vulkan build-host/vk-inc/vulkan
ln -sfn $NDK/toolchains/llvm/prebuilt/linux-x86_64/sysroot/usr/include/vk_video build-host/vk-inc/vk_video
cmake -S . -B build-host -G Ninja \
  -DXENOS_DRAW_BUILD_TESTS=ON -DVULKAN_INCLUDE_DIR=$PWD/build-host/vk-inc \
  -DVULKAN_LIBRARY="-l:libvulkan.so.1"
cmake --build build-host
./build-host/draw_fixture_test build-host        # PASS + escreve .spv
VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/lvp_icd.json ./build-host/render_smoke_test
$NDK/shader-tools/linux-x86_64/spirv-val --target-env vulkan1.1 build-host/fixture_vs.spv
```

(`vk-inc` isolado porque apontar p/ sysroot inteiro sombreia headers da
libc do host. Com SDK Vulkan instalado, omitir `VULKAN_INCLUDE_DIR`/
`VULKAN_LIBRARY` e usar `find_package(Vulkan)`.)

API p/ a frente lavapipe: `fixture::build_prepared_draw()` em
`tests/fixture_common.h` ou `DrawBackend` + sink capturando `PreparedDraw`;
render via `VulkanDrawRenderer::attach/create_host_rt/record_draw` como em
`tests/render_smoke_test.cpp`.

## Como integrar no build (quando o owner decidir)

1. `android-app/CMakeLists.txt`: adicionar os 4 `.cpp` de `renderer-draw/src`
   à lib (ou `add_subdirectory(renderer-draw)` com
   `XENOS_DRAW_BUILD_VULKAN=ON` — no Android linka `vulkan` do NDK) e
   `renderer-draw/include` aos includes do `f1host`.
2. No host/runner: criar `DrawBackend` com `read_reg` = register file do
   `CommandProcessor`, `read_guest` = memória física guest, sink que chama
   `VulkanDrawRenderer::record_draw` no command buffer/framebuffer da
   swapchain (ou host RT + cópia) e apresenta serializado.
3. Ligar como `PacketHandler` type-3 do `CommandProcessor`/`XenosDevice`
   (adaptador de 6 linhas, igual ao do fixture). Chamar
   `backend.invalidate_overlay()` em `INVALIDATE_STATE` (o CP trata 0x3B
   internamente e não chama o handler — overlay de SET_CONSTANT pode ficar
   stale se o título misturar type-0 e SET_CONSTANT na mesma faixa; limite
   conhecido).
4. Não compilar APK nesta frente (decisão do dono: só com render real do
   título, que depende da captura PM4 com DRAW_INDX).

## O que falta (gates, em ordem provável de impacto no título)

1. **Captura PM4 real com DRAW_INDX** — sem ela, não se sabe quais gates o
   F1 atinge primeiro (hipótese: textura tiled e CF condicional/loop).
2. **Detile Xenos** de textura (BC e demais formatos) + mips/packed_mips.
3. **CF condicional/loop/call** e endereçamento relativo (aL/a0) no tradutor
   — exige bool/loop constants no UBO e blocos SPIR-V estruturados.
4. **EDRAM/resolve/present do título**: host RT por (base,formato), resolve
   copy, EVENT_WRITE_SHD presentation counter, MSAA.
5. Alpha test (discard no PS), MRT, param_gen/vPos, point sprites, polygon
   offset/mode, interpolator flat/noperspective, depth D24FS8, formatos de
   textura além de BC/8888, vertex fetch com índice calculado (SSBO de
   memória guest em vez de vertex input CPU).
6. Perf: uploads por draw com alocação própria e decode CPU de vértice/
   textura são caminho de correção; cache de textura/pipeline persistente,
   subalocação e fence por batch ficam p/ depois do primeiro frame real.
