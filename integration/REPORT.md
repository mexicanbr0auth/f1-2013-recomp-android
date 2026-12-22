# Integração v193 — renderer-draw ligado no APK (offline, 2026-12-21)

## Veredito

Caminho real ligado de ponta a ponta no APK: PM4 (ring/IB) → worker →
`DrawIntegration::handle_packet` → `DrawBackend` (SET_CONSTANT/IM_LOAD/
DRAW_INDX/2) → sink → `VulkanDrawRenderer::record_draw` em host RT
(extent/formato da swapchain) → publish `F1SharedFrameState` → render_loop
do host blita RT→swapchain e apresenta. Clear diagnóstico só até o 1º draw
publicado. Fix 340 v193 (11 labels) também entrou. **Não é frame do F1
provado**: nenhum DRAW_INDX real foi capturado ainda; isso só o aparelho+XEX
diz. É "APK com caminho de render ligado e validado offline com fixture",
não "jogo renderizando" confirmado.

Artefato único: `<apk-local>`
32.674.513 B, SHA-256
`ff57d0bcf7b04c43c558961527a4917b2272b234f9890bb3e0b039ad756ef6cd`,
apksigner v2+v3 OK, sem XEX/assets (9 arquivos: manifest, dex, 3 .so).
Dentro: `libf1host.so` 4.417.552 B SHA `2bd7f020…9274`,
`libf1runner.so` 91.315.408 B SHA `40ed6eb0…f52e`.
Superseded: v192 (`f1-recomp-v192-jumptable-bit15.apk`).

## O que foi ligado (código)

Novo em `integration/` (extracted/ **não editado**; cópias modificadas):

| Arquivo | Papel |
|---|---|
| `include/runner_vulkan_bridge.h` | Bridge v2: + extent/formato swapchain + `F1SharedFrameState` (mutex, imagem RT, sequence) |
| `include/f1_draw_integration.h`, `src/draw_integration.cpp` | Adapter handler+sink+present blit, compartilhado APK/teste host |
| `host/android_host.cpp` | Cópia: Vulkan 1.1, bridge v2, render_loop blita RT→swapchain (sequence>0) senão clear |
| `runner/diag-runner-v193.cpp` | Cópia v188: DrawBackend como handler type-3, read_reg unlocked, read_guest físico→guest, shutdown ordenado, validate bridge v2 |
| `include/xenos_vk/{pm4,gpu_worker,xenos_device,android_surface}.h`, `src/{pm4,xenos_device,android_surface,vulkan_device}.cpp` | Cópias com diffs mínimos (abaixo) |
| `CMakeLists.txt` | xenos_vulkan = cópias integration + extracted (guest_*/vulkan_buffer/fence/gpu_worker.cpp) + renderer-draw 4 .cpp |
| `tests/integration_fixture_test.cpp`, `run-host-tests.sh` | Teste host lavapipe do wiring completo |

Diffs das cópias vs extracted (conferível com `diff -u`):
- `gpu_worker.h`: `processor_mutex_` recursivo + `read_register_from_handler`
  (unlocked, só na worker thread sob o mutex). `.cpp` original sem cópia.
- `xenos_device.{h,cpp}`: `read_register_from_pm4_handler` sem `mmio_mutex_`
  (outra thread guest pode segurá-lo esperando ticket do worker — pegar aqui
  fecharia ciclo de deadlock), via `worker_ptr_` atômico limpo só após join.
- `pm4.{h,cpp}`: INVALIDATE_STATE encaminha ao handler (limpa overlay
  SET_CONSTANT); EVENT_WRITE_SHD presentation counter notifica handler
  (fronteira de frame: próximo draw limpa RT) e escreve contador monotônico
  no guest (aproximação, sem vsync).
- `android_surface.{h,cpp}`: swapchain pede TRANSFER_DST se suportado +
  `transfer_dst_supported()`.
- `vulkan_device.cpp`: instância headless Vulkan 1.1.

Fora de integration/: `build/build.py` (OVERRIDE 340 = fix v193, runner/host/
CMake de integration, includes integration>renderer-draw>extracted,
host-build-v193) e `renderer-draw` (host RT initialLayout=finalLayout p/
acumular draws do frame + dependency; barrier inicial do chamador;
render_smoke atualizado; log de opcode predicado em hex).

Decisões:
- **Degradação log+skip**: draw/shader/opcode não suportado é logado nomeado
  (`PM4_DRAW_SKIPPED`/`PM4_PACKET_SKIPPED`/`PM4_TYPE3_SKIPPED_UNKNOWN`, 1×
  por chave + contador) e pulado; worker não faulta, guest não morre. Motivo:
  título avança e o log revela o próximo gate em vez de parar no 1º.
  Contadores rendered/skipped no shutdown; nada finge draw.
- **Sink síncrono**: submit+fence por draw sob mutex do frame + queue_mutex;
  host record+submit do blit sob o mesmo mutex do frame (ordem frame→queue
  dos dois lados). Correção > performance.
- **RT = extent/formato da swapchain**, viewport guest como está (sem escala
  de surface ainda). Clear preto no 1º draw e após presentation counter.
- **read_guest**: endereço físico mascarado 0x1FFFFFFF →
  `guest_address_from_physical` (alocação rastreada inteira) → bytes crus BE
  da arena; endian aplicado pelo decoder. Fora de alocação rastreada =
  `PM4_DRAW_GUEST_READ_UNMAPPED` + draw pulado.
- Headless (sem bridge): RT fallback 1280×720 RGBA8, draw executa, nada
  apresenta.

## Evidência offline (fato medido na VM)

VM estava sem pacotes Vulkan do apt (update travado em mirror lento);
lavapipe/ferramentas foram extraídos de .deb oficiais em `/tmp/lavapipe` e
`/tmp/vktools` (mesmas versões do validation/REPORT: mesa 25.2.8,
llvmpipe LLVM 20.1.2). `run-host-tests.sh` tem fallback p/ esse caminho.

1. **Teste de integração novo PASS** (`integration/run-host-tests.sh`):
   fixture PM4 → GpuCommandWorker real (handler sob processor_mutex_,
   read_reg unlocked + relock recursivo conferidos a cada leitura) →
   DrawBackend → sink/record_draw → publish sequence=1 → `record_present_blit`
   (mesma função do host) → readback centro RGBA=62,0,0,255, canto=clear.
   BIN + draw predicado + opcode 0x77 logados+pulados sem faultar;
   INVALIDATE limpou overlay; presentation counter escreveu 1 e depois 2 no
   guest; 2º stream renderizou (sequence=2, mesmo readback); shutdown
   despublicou RT. `integration_fixture_test PASS`.
2. **renderer-draw**: `draw_fixture_test PASS` (VS 648/PS 634 dwords SPIR-V),
   `spirv-val --target-env vulkan1.1` OK nos 3 .spv, `render_smoke_test PASS`
   lavapipe (centro 62,0,0,255) com a barrier inicial nova.
3. **validation/run-all.sh PASS** inteiro (replay PM4, smokes 8/8, fixture
   hash `4b83d56e…` confere) — com PATH/CPLUS_INCLUDE_PATH dos .deb extraídos.
4. **Dispatchers**: `test_dispatchers_regression.py` PASS — depois do fix
   v193: 962 entradas manuais, 0 não-OK (antes 11 WRONG no 340).
5. **Build arm64**: host CMake integration OK (-Werror, exceto
   missing-field-initializers do renderer-draw), objeto 340 recompilado do
   fix v193 (SHA fonte `4c62d0f6…2c75`, fonte mais novo que o .o — skip por
   mtime furado), runner v193 compilou, link OK, APK apksigner v2+v3,
   símbolos `f1_runner_run_embedded/validate` exportados, strings
   PM4_DRAW_* presentes nos dois .so.

## Limites / gates restantes (ordem provável)

1. **Frame real depende de aparelho+XEX**: guest precisa passar do drain
   (fix 340 v192+v193, hipótese até log) e emitir DRAW_INDX. Log esperado:
   `PM4_DRAW_BACKEND_READY`, `PM4_DRAW_RENDERED sequence=1`,
   `PM4_DRAW_PRESENTED` (logcat) — ou `PM4_DRAW_SKIPPED <gate nomeado>`.
2. Gates do renderer-draw: textura tiled (detile), CF cond/loop/call +
   endereçamento relativo, EDRAM/resolve/MSAA, alpha test/MRT/param_gen,
   formatos além BC/8888 lineares. Cada um aparece como skip nomeado.
3. Present: se swapchain não suportar TRANSFER_DST ou formato divergir,
   draw renderiza mas não apresenta (`PM4_DRAW_PRESENT_GATE` no logcat);
   sem fallback fullscreen-triangle ainda. Mali-G57: confirmar no aparelho.
4. Sem escala surface→swapchain (viewport guest cru no RT do tamanho da
   tela), sem frame boundary além do presentation counter (contador sem
   vsync), clear só por fronteira/1º draw.
5. Perf: fence+upload+decode CPU por draw; uploads/allocações por draw.
   Medir só depois do 1º frame real.
6. Cópias em integration/ podem divergir de extracted/ — diffs listados
   acima são o contrato; validation/run-all continua testando extracted,
   o teste de integração testa as cópias que vão no APK.
7. Lifecycle: surface stop/restart com runner vivo não é suportado (mesmo
   limite anterior); shutdown ordenado é worker→draw→owner no runner e
   entry retorna antes de surface.stop no host.
