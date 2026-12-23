# R53 Frente A — GPU copy direto do buffer adotado no upload de textura (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; isolado em
`vm-test/r53a/` (copias + patches `*-r53a.patch` contra as fontes
compartilhadas; headers em `vm-test/r53a/include/`). Binario isolado
`vm-test/r53a/f1runner-host-r53a` 87.089.728 B SHA-256
`cb7108dae388abee6dcebaa1374eb375aecb8a2b9561a7a7137c8e82ba4611c2`.
ATENCAO integrador: ABI mudou (`TextureLevelRgba8` ext_vk_*,
`ResolveStash::PutRect` adopt_vk_*, `DrawResources::keep_alive`) —
recompilar backend/state/shader/vulkan/draw_integration E o runner
(runner-host.o velho = crash boot, medido na r52a).

## Alvo (r52a, proximo passo nomeado)

Upload do stash ainda copiava ext->staging: r52int tex_stash
143ms@30k draws, ~2,6k uploads/run. O buffer adotado ja e um
VkBuffer host-visible/coerente do anel de resolve; faltava
TRANSFER_SRC + retire por fence do batch.

## Correcao (default ON no isolado, rollback =0)

`F1_R53_TEX_GPU_COPY` (lido nos dois lados; =0 volta staging legado
sem gravar copy invalida):

- `draw_integration.cpp`: buffers do anel de resolve (coalescido e
  lazy) nascem `TRANSFER_DST|TRANSFER_SRC` com o env ON (OFF: so
  DST, como antes); a adocao r52 expoe `adopt_vk_buffer/offset=0`
  (readback comeca no inicio do buffer). Pool de buffers adotados
  reusa os mesmos buffers (usage ja com SRC no processo ON).
- `xenos_draw.h`: `TextureLevelRgba8::ext_vk_buffer/ext_vk_offset`
  (handle como inteiro, sem incluir Vulkan no header) propagados
  do `PutRect` na adocao e limpos na materializacao (banda/flip).
- `vulkan_backend.cpp`: upload do stash (imagem persistente) e
  upload legado de 1 nivel (stash sem imagem/LRU cheio) gravam
  `vkCmdCopyBufferToImage` direto do buffer adotado, sem suballoc
  nem memcpy ext->staging. Retire: `ext_owner` vai p/
  `DrawResources::keep_alive`, destruido so pos-fence do batch
  (slot/graveyard/sincrono, mesmo contrato dos demais recursos) —
  put novo pode trocar o nivel do stash antes do submit/fence sem
  o deleter devolver o buffer ao pool com a copy em voo. Shutdown:
  owner capturado mantem o pool vivo; com `pool->device` ja nulo o
  deleter destroi direto (ordem existente). Sem handle ou env=0:
  staging legado byte-identico.
- Caminho legado agora le nivel via `data()/size()` (nivel adotado
  tem `rgba` vazio e caia em "sem pixels" se o LRU do stash nao
  tivesse espaco; nearest sintetizado idem).
- Censo `r53[gpu_copy=n/MB staging_ext=n/MB]` no R49_RECORD_SUB
  (staging_ext conta so upload de nivel ext pelo staging).
- Barreira: nenhuma nova necessaria — a escrita do readback
  (copyImageToBuffer) ja foi esperada por fence na completion
  antes do put; upload so grava em batch posterior, mesma queue.
  Buffer segue mapeado (host nao escreve; sync CPU e leitura).

Risco device: copy GPU de memoria host-visible no Mali pode ser
mais lenta que staging device-local se a memoria for uncached —
mas elimina 1 copia CPU de ~0,9MB/upload e a leitura CPU do
mapeado que a r52a ja fazia; conferir tex_stash/record no G57.
Rollback =0 volta a copia.

## A/B (mesmo binario, flock, wait_load<2; contencao r53b/c)

ABBA off1/on1/on2/off2 + dump90, reposicoes on3/off3/off4/on4.
Pernas descartadas p/ steady: off1 cpu53% plateau seq295, on2
cpu71% seq321, off4 cpu39% HOST_FENCE_TIMEOUT seq261 (classes
conhecidas). Steady t55-85 contaminado em todas (1,27-1,70
swap/s vs ~1,9 r52int; frentes B/C rodando) — nao decide; o
discriminador e tex_stash@draws + censo r53:

| perna | cpu% | seq | tex_stash@24k | tex_stash@30k | r53 gpu_copy | staging_ext |
|---|---|---|---|---|---|---|
| off2 | 109 | 363 | 153ms/8712 | 177ms/12207 | 0/0MB | 1964/1811MB@30k |
| off3 | 90 | 352 | 183ms/8750 | — | 0/0MB | 1661/1540MB@24k |
| on1 | 97 | 350 | 24ms/8580 | 32ms/11970 | 1925/1782MB@30k | 0/0MB |
| on3 | 86 | 342 | 24ms/8695 | — | 1729/1544MB@24k | 0/0MB |
| on4 | 102 | 421 | — | 37ms/11710 | 1981/1934MB@30k | 0/0MB |
| dump90 | 102 | 320 | 24ms/8985 | — | 1705/1512MB@24k | 0/0MB |

tex_stash -82..-87% @24k (24 vs 153-183ms) e -79..-82% @30k
(32-37 vs 177ms); ~1,9k uploads/1,8-1,9GB sem copia CPU por run.
maxrss on 1,70-1,78GB vs off 1,78-1,79GB (sem regressao; keep_alive
segura <=1 owner por upload em voo, buffer ja existia no stash).

## Frame + suites

Dump90: 321 dumps pink_total=0; melhor latch166 nz921600/921600
mean17,15,17 pink0 (`vm-test/frame-r53a-latch166.png` SHA
`0b4b2f9c...4290`, identico ao frame r49-r52int).
backend_gates_test com fontes r53a PASS default, rollback
`F1_R53_TEX_GPU_COPY=0` PASS e BGRA fallback forcado PASS.
resolve_stash_test (com caso r53a: adopt_vk propagado, materialize
limpa ext_vk) PASS default e `F1_R52_PUT_ZC=0`.

## Recomendacao / proximo

Promover (integrador aplica patches xenos_draw.h/vulkan_backend.h/
vulkan_backend/draw_integration/resolve_stash_test; recompila
dependentes + runner; rollback =0). Conferir no device: tex_stash/
record G57 (copy de host-visible), RSS keep_alive, steady.
Restantes nomeados: tex_stash residual ~24ms@24k = lookup/hook +
barriers/view (upload CPU fechado); tex_upload one-off ~530-830ms
(decode inicial, nao stash); ssbo_lazy/record seguem maiores.
Logs: `vm-test/run-r53a-*.log`, saidas `vm-test/r53a/*.out`,
scripts `vm-test/r53a/{build.py,run.sh,ab.sh,ab2.sh,gates.sh,parse.py}`.
