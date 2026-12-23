# R53 Frente B — state bulk reader ABI + attr copy/fp (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; isolado em
`vm-test/r53b/` (copias + patches `*-r53b.patch` contra as fontes
compartilhadas r52int; `instrument.py` reproduz byte a byte de copias
pristinas, conferido por sha256). Binario isolado
`vm-test/r53b/f1runner-host-r53b` 87.111.416 B SHA-256
`696c89d5f3ef2da27cc71c4871d3ee126a404afb7f45659dc09e8a02358cc903`.
ATENCAO integrador: ABI mudou (`RegisterBulkReader`,
`PreparedDraw.vertex_shared`, snapshot/fetch-dwords em xenos_draw.h;
bulk em pm4.h/gpu_worker.h/xenos_device.h) — recompilar
backend/state/vulkan/shader/draw_integration/xenos_device E o runner.

## Alvo (r51a/r52int)

state residual = `std::function read_reg` ~52x/draw (r52int on1:
state 176ms/157k, reg_legacy 8,07M = 51,7/draw); attr_copy 112ms +
attr_fp 109ms @157k, memo_hit 46k (copia float4[vc] p/ a ABI mesmo
com VkBuffer persistente r51b acertando no record).

## Correcoes (default ON no isolado, rollback =0 cada)

- **Bulk reader ABI** (`F1_R53_STATE_BULK=0` rollback):
  `RegisterBulkReader{ctx, fn-ptr}` em xenos_draw.h, injetado via
  `DrawIntegrationConfig.read_reg_bulk` -> `DrawBackend::
  set_bulk_register_reader`; runner liga em
  `XenosGraphicsDevice::read_registers_bulk_from_pm4_handler`
  (worker_ptr_ 1x -> `CommandProcessor::read_registers_bulk` direto
  no array, sem call/atomic por registrador). Backend resolve
  overlay-first (flat r51; miss do CP numa chamada; sem bulk
  injetado loopa read_reg; sem flat cai no reg_read legado).
  Usos: snapshot unico state+resolve+blend MRT+color_info (42 regs,
  tabela+switch gerados da mesma lista em state.cpp; decode vira
  template interno, legado delega; snapshot decodifica direto nos
  campos, sem std::function nem copia de struct) e fetch constants
  vertex/ssbo (2 dw) + textura (6 dw) via `decode_*_dwords`.
  Nota: slot duplicado 0x2002 = kRbColorInfo+1 e kRbDepthInfo sao o
  mesmo registrador no legado; tabela mantem os dois slots.
  `F1_R53_VERIFY=1` confere valores bulk vs reg_read/draw:
  vmis=0, unk=0 (smoke45 + dump90v3).
- **Attr shared** (`F1_R53_ATTR_SHARED=0` rollback):
  `PreparedDraw.vertex_shared[loc]` autoritativo quando nao-null
  (vertex_data[loc] vazio); hit memo/cache entrega shared_ptr sem
  copiar float4[vc], admissao move o decode fresco p/ o cache (sem
  copia p/ cache nem ABI). Record le via `vertex_attribute_data()`
  span (upload so no miss do VkBuffer r51b; rect list materializa a
  copia expandida; pipe snapshot vira shared_ptr, teto de bytes
  conta a fonte efetiva). Diag da integracao migrado p/ o helper.
- **Attr fp** (`F1_R53_ATTR_FP=0` rollback): fingerprint de 1 regiao
  sem alloc de `vector<GuestRegion>`/lookup, sequencia de hash
  identica (chave nao muda).
- **Const/bool bulk OPT-IN** (`F1_R53_CONST_BULK=1`): fill faltante
  do mirror em bulk direto no CP. Medido pior (abaixo), default OFF
  = fill legado; codigo fica atras da flag.

Iteracoes medidas: v1 (bulk via loop no runner + 3 alloc/draw no
const fill) state88/const42 @60k vs off69/16; v2 (bulk CP direto +
scratch pilha/membro) e v3 (decode template sem copia) corrigiram;
v4 const CP-direto ainda +17ms @120k; v5 const opt-in.

## A/B (mesmo binario; contencao forte das outras frentes nas 1as
pernas cpu31-73% descartadas p/ steady; par limpo on5/off5
cpu134/136% + on6 final cpu133%)

| @120k draws | off5 (3 rollbacks) | on5 | on6 (const opt-in off) |
|---|---|---|---|
| state_ms | 139 | 110 (-21%) | 111 |
| prepare_ms | 2364 | 2136 (-10%) | 2352* |
| const_ms | 55 | 72 | 56 |
| attr_ms | 472 | 389 | 517* |
| attr_fp/copy_ms | 51/105 | 47/0 | 45/0 |
| seq/steady55-85 | 391/1,767 | 387/1,800 | 376/1,800 |

*on6 attr_decode 391 vs 302/279 (outlier de fase/contencao);
sinal limpo = on5 vs off5. @60k: state 53 vs 71 (-25%), prepare
1176 vs 1355 (-13%), attr 166 vs 198, copy 0 vs 16.
Censo on6 @120k: bulk_calls=318k bulk_regs=5,74M (47,8/draw,
era 13,9M com const bulk), shared=35,6k hits/1.155MB de copia
evitada, fp=2.528, vmis=0 unk=0. maxrss on ~1.69-1.77GB vs off
~1,74GB (sem regressao; shared nao retem alem do cache existente).

## Frame + suites

Dump90 on6: seq376, 377 dumps **pink_total=0**, melhor latch131
nz921600/921600 mean17,15,17 pink0
(`vm-test/frame-r53b-latch131.png` SHA `0b4b2f9c...4290`, identico
ao frame r49-r52int). Rollback dump90off/off5: pink_total=0,
mesmo frame. Crash guest rc139 numa perna verify (lr=0x82b2ff4c,
classe estocastica conhecida, plateau/fence antes; pink0 ate la).
backend_gates_test com fontes r53b PASS default, rollback
(3 envs =0) PASS e BGRA fallback PASS (`vm-test/r53b/gates.sh`).

## Recomendacao / proximo

Promover bulk state/fetch + attr shared + fp default ON; const bulk
segue opt-in OFF (ou nem promover o trecho). Rollbacks:
`F1_R53_STATE_BULK=0`, `F1_R53_ATTR_SHARED=0`, `F1_R53_ATTR_FP=0`.
Integrador: aplicar patches xenos_draw.h/f1_draw_integration.h/
pm4.h/gpu_worker.h/xenos_device.h+cpp/backend/state/vulkan/
draw_integration/diag-runner; recompilar dependentes + runner.
Device quando liberar: state/prepare/attr no G57 (bulk CP e array
direto, sem custo novo de memoria; shared reduz copia CPU e o
snapshot do pipe), RSS. Restantes: const fill legado (~55ms/120k,
collect/scatter nao pagou), attr_decode, tex_key/tex_stash.
Logs: `vm-test/run-r53b-*.log`, saidas `vm-test/r53b/*.out`,
scripts `vm-test/r53b/{instrument.py,build.py,run.sh,ab.sh,parse.py,gates.sh}`.
