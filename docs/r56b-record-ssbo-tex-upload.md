# R56 Frente B — record ssbo/tex upload restante (VM only)

Sem Drive/celular/APK. Isolado em `vm-test/r56b-src/` (fontes
compartilhadas intocadas por esta frente; mudaram por outras frentes
durante a rodada e o patch segue aplicando limpo com offset).
Patch p/ o integrador: `vm-test/r56b-src/r56b.patch` (580 linhas, 6
arquivos; `instrument.py` reproduz de `orig/` com assert por troca).
Binario isolado `vm-test/r56b-src/f1runner-host-r56b` 87.214.712 B
SHA-256 `2d7201e34b270001b38a6db1fc1ec638b28fdd7fa285369a012166f03b7e0347`
(3 TUs recompiladas: vulkan_backend, draw_integration, runner;
resto reusa `vm-test/obj`).

## Alvo (r55int steady/6k draws + census novo r56)

Record steady: ssbo_lazy ~18-21ms/144 usos/49MB (2 passadas:
reader guest->staging + swap-copy staging->mapped), tex_upload
516ms one-off flat pos-18k (221 uploads), ssbo_cache flat
pos-burst. Census novo (sub-timers no `R49_RECORD_SUB r56[...]`):
**escrita no mapped domina** — lazy reader 2-15ms vs swap
241-358ms @12k; tex make_image 2-34ms, staging memcpy
388-489ms, record barrier/copy ~1ms, sampler ~2ms. Alloc/view/
sampler NAO sao o custo; e a copia p/ memoria host-visible
(WC/first-touch no lavapipe; no Mali mapped WC idem).

## Correcoes (default ON no isolado, rollback =0 cada)

- **Borrow SSBO lazy** (`F1_R56_LAZY_BORROW=0` rollback): ABI nova
  opcional `GuestBorrowReader` (fn-ptr+ctx, padrao r53) em
  xenos_draw.h + `set_ssbo_borrow` + campo no fim do
  DrawIntegrationConfig + injecao no runner. Borrow valida range
  inteiro (resolve_interval: alocacao fisica + PROT_READ, mesma
  validacao do read_guest) e o record faz swap-copy direto
  guest->mapped (1 passada, write-only no mapped, leitura guest
  1x, sem staging). Generation revalidada apos a copia: mudou
  (free/realloc concorrente) descarta e refaz pelo staging
  legado. Cache TLS de intervalos no runner (padrao r55a, hit so
  por generation) pula mutex/scan/is_accessible. So endian!=kNone
  (kNone ja le direto) e >=64KB; fora disso legado exato.
  **ABI**: config ganha campo no fim; integrador recompila
  dependentes dos headers (draw_integration, vulkan_backend,
  runner, android_host/surface, testes).
- **Tex fast** (`F1_R56_TEX_FAST=0` rollback): sampler cacheado
  por parametros (imutavel; hit 197-200/miss 20 nos uploads;
  handle estavel ajuda desc hit; evict/destroy nao destroem
  sampler cacheado e invalida desc so pela view) + view unica
  com swizzle no make_image (sem create/destroy da identidade).
- Census `r56[borrow/fb/gen/reader/swap/texmake/texstage/texrec/
  texsamp/samphit/sampmiss/ssbohit/ssboadmit]` permanente diag.

## A/B nodump90 (mesmo binario; contencao severa das outras frentes)

Pernas on1/on2 limpas (cpu119%, seq355/335, rendered42k/39k);
off1/off2/off3/on3 contendedas (cpu31-55%, load ate 15 no meio da
perna) — seq nao decide, sinal = ms @draws fixos (inflado nas
contendedas, direcao consistente nas 3 off):

| @12k record | off2 (cpu55) | off3 (cpu46) | on1 (cpu119) | on2 (cpu119) |
|---|---|---|---|---|
| lazy_ms/usos/MB | 517/1165/397 | 841/1198/408 | 428/1145/390 | 259/1123/382 |
| reader/swap | 23/481 | 31/794 | 66/358 | 15/241 |
| tex_upload_ms | 1425 | 1334 | 654 | 773 |
| texmake/stage | 65/607 | 8/690 | 34/489* | 29/454* |

*texstage on @18k (uploads completos 234MB); off @12k ja 241MB.
Steady on (30-42k): lazy +21ms/6k draws, reader +2-4, swap +18 —
swap-copy p/ mapped e o restante irredutivel sem mudar o destino
(buffer device-local + copy GPU, ou decode/swap no shader).
Borrow em si: 2021 usos/688MB on1, fb=0, gen_stale=4 (redo
legado funcionou), reader com cache TLS ~0-4ms @6k nas pernas
dump90/on3. **Ganho steady provado e pequeno** (elimina a
passada staging RAM + lookup do reader; a escrita mapped, que
domina, fica); ganho maior esperado no device (banda RAM/WC,
sem staging de 256KB no cache) — nao provado aqui.

## Frame/pink

Dump90 on (cpu29 contendido): seq149, 150 dumps **pink_px=0 em
todos**, melhor latch142 nz921600/921600 mean116,40,69 pink0
(`vm-test/frame-r56b-latch142.png` SHA `c71c674a...21ba`,
**identico ao frame r54b** = pixel-igual com borrow+texfast).
Dump90 rollback: seq191, 195 dumps **pink_px=0 em todos**.

## Suites

backend_gates com fontes r56b: **PASS default e PASS rollback**
(`F1_R56_LAZY_BORROW=0 F1_R56_TEX_FAST=0`), build RC=0
(`vm-test/test-r56b-gates.log`, `test-r56b-gates-rb.log`).

## Recomendacao / proximo

Promover borrow + tex_fast default ON (risco baixo: fallback
legado em qualquer duvida, generation guard, sampler imutavel;
frame pixel-identico). Rollbacks acima. Integrador: aplicar
`r56b.patch`, recompilar dependentes dos 3 headers, suítes.
Restantes record: swap-copy/staging p/ mapped (destino
device-local + vkCmdCopyBuffer, ou SSBO como buffer guest
importado — desenho maior), tex staging pool reusado (first-
touch 8 slots), ssbo admit/evict waitIdle (admit 85-145ms
one-off @12k, hit 3-11ms total — hit e barato).
Device quando liberar: lazy swap_ms/MB e texstage no G57
(mapped WC), borrow fb/gen, desc hit com sampler estavel.
Logs: `vm-test/run-r56b-*.log`, saidas `vm-test/ab-r56b-*.out`,
scripts `vm-test/{run,ab}-r56b*.sh`, `vm-test/r56b-src/{build.py,
gates.sh,parse.py,instrument.py}`.
