# R52 Frente A — tex_key/tex_stash steady + zero-copy put consumido (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; isolado em
`vm-test/r52a/` (copias + patches `*-r52a.patch` contra as fontes
compartilhadas; headers em `vm-test/r52a/include/`). Binario isolado
`vm-test/r52a/f1runner-host-r52a` 87.079.904 B SHA-256
`8566b77786aa7b43c98109bba921f21e01bd917158f18c6eee8bb73971c01d98`.
ATENCAO integrador: ABI mudou (`TextureLevelRgba8` ext/owner,
`DrawIntegration` pool) — recompilar backend/vulkan/state/shader/
draw_integration E o runner (runner-host.o velho = crash boot addr0,
medido nesta frente).

## Disseccao r51 (prepare steady)

r51int on1 @144k draws: tex_n=81.315, tex_stash=369ms
(stash_hit=17.422), tex_key=467ms (tex_hit=63.047, memo_hit=50,6k,
texfp_hit=9,3k, hash_calls=108, hash_ms=353 incl. ssbo/attr fp).
Put consumido: stash_ms=245/3.446 puts, copy ~99ms/2.000 puts
(R47_STASH_PUT), adoptavel full-cover = 94% do put_px, consumed_hit
378M/436M px. Cortes exatos achados: 6 reg_read mortos por tex
(fetch_dw com chave estreita), copia+alloc de `regions` por memo
hit (50k), footprint+memo find+fingerprint+tex_cache find por tex
mesmo com fetch repetida na janela do memo.

## Correcoes (default ON no isolado, rollback =0 cada)

- `F1_R52_TEX_FAST` (backend.cpp): (1) sem fetch_dw com narrow key;
  (2) memo hit sem copia de regions (so verify copia); (3) cache
  por tf_index 4 vias (slot por hash do narrow_dw[8] completo,
  memcmp exato) servindo content_key+decoded apos stash miss
  reason<2, na MESMA janela do memo r34 (16 hits/4096 draws desde
  a revalidacao; popula so em ponto de revalidacao fingerprint/
  hash/decode nao-volatil, nunca em memo hit, p/ nao dobrar a
  janela; decoded >8MB nao pinado). Hit pula footprint, memo find,
  fingerprint e tex_cache find; stash lookup/hook e
  sync_overlapping (regions guardadas, deterministicas) continuam.
  Mismatch reason>=2 nao serve (conservador). Invalidacao por
  resolve sobreposto = mesma regra do memo (guest_written).
  Verify r34 desliga o serve/populate. Censo `r52[tf_hit/expire/
  populate]` no R49_PREP_SUB. 1 via thrashava (hit=7,1k/populate=
  7,0k @120k); 4 vias hit=12,8k.
- `F1_R52_PUT_ZC` (xenos_draw.h + draw_integration.cpp +
  f1_draw_integration.h + vulkan_backend.cpp): put full-cover do
  anel de readback ADOTA o buffer Vk mapeado (sem memcpy
  readback->decoded). `TextureLevelRgba8` ganha ext_data/ext_size/
  ext_owner + data()/size() (consumidores stash/upload/sync/diag
  migrados); owner deleter desmapeia e devolve o buffer a um pool
  (cap 8) reusado na alocacao do anel lazy/coalescido antes de
  vkAllocateMemory. Banda parcial ou flip R/B sobre nivel adotado
  materializa p/ rgba (memcpy 1x, censo adopt_materialize).
  Sem rbflag nao adota (ordem legada exige troca R/B). Shutdown:
  `stash_->clear_sync()` + pool destruido com device vivo.
  Upload ainda copia ext->staging (GPU copy direto do buffer
  adotado = proximo passo, exige TRANSFER_SRC + retire por fence
  do batch; nao feito). Risco device: leitura CPU de memoria
  host-visible no upload/sync pode ser mais lenta no Mali se
  uncached — conferir no G57; rollback =0 volta a copia.

## A/B (mesmo binario, flock, wait_load<2; contencao das frentes B/C)

1a ABBA sujo (off1 cpu40%, on1 crash classe 0x68 conhecida 34,5s,
off2 rollback crash guest 8,2s) descartado p/ steady. Pernas
limpas cpu115-127% (off4/on3/on4 1 via; on5/off5 4 vias):

| @120k draws | off4 (1via rb) | on3/on4 (1 via) | off5 | on5 (4 vias) |
|---|---|---|---|---|
| tex_stash_ms | 293 | 287/274 | 323 | 290 (-10%) |
| tex_key_ms | 298 | 279/306 | 324 | 314 (-3%) |
| texture_ms | 1257 | 1340/1324 | 1219 | 1140 (-6,5%) |
| prepare_ms | 2407 | 2637/2634 | 2745 | 2521 (-8%) |
| hash_ms | 180 | 178/188 | 241 | 181 (-25%) |
| tf_hit/expire/pop | 0 | 7,1k/2,0k/7,0k | 0 | 12,8k/4,7k/7,2k |

tex_post difere por fase (decode one-off) entre pernas; prepare
total mistura isso. Steady t55-85: on5 1,967 vs off5 1,833 swap/s
(seq 437 vs 430; teto llvmpipe, nao decide sozinho). Put: copy
15-24ms/2.000 puts on vs 100-111ms off (-80%); stash_ms 93-100 on
vs 242-281 off (-62%); adopt=1.847-1.850/2.000 puts,
adopt_px ~408-416M, materialize=1. maxrss on ~1.692-1.697MB vs
off ~1.681MB (pool <=8 buffers + decoded pinado por tf).

## Frame + suites

Dump90 final (4 vias): crash classe 0x68 conhecida aos 31s, 250
dumps pink_total=0, melhor latch134 nz921600/921600 mean17,15,17
pink0 (`vm-test/frame-r52a-latch-best.png` SHA `0b4b2f9c...4290`,
identico ao frame r49/r50/r51int). Dump90 anterior (1 via): 308
dumps pink0, mesmo frame.
backend_gates_test com fontes r52a PASS default, rollback
`F1_R52_TEX_FAST=0 F1_R52_PUT_ZC=0` PASS e BGRA fallback forcado
PASS. resolve_stash_test (com caso adopt novo: equivalencia,
sync==pack, banda materializa, census) PASS default,
`F1_R52_PUT_ZC=0`, `F1_R48_STASH_RBFLAG=0`, `F1_R47_STASH_FAST=0`.

## Recomendacao / proximo

Promover os dois (integrador aplica patches backend/xenos_draw.h/
draw_integration/f1_draw_integration.h/vulkan_backend/
resolve_stash_test; recompilar dependentes + runner; rollbacks
=0). Conferir no device: RSS pool adotado (<=8 readbacks) +
decoded pinado 4 vias/tf, leitura host-visible no upload G57,
steady/record/prepare. Restantes nomeados: tex_stash residual =
decode fetch constant (6 reg_read CP) + lookup/hook por tex;
tex_key residual = fingerprint nos expires (4,7k) + finds fora do
tf cache; upload stash ainda copia ext->staging (GPU copy direto
do adotado eliminaria a 2a copia CPU).
Logs: `vm-test/run-r52a-*.log`, saidas `vm-test/r52a/*.out`,
scripts `vm-test/r52a/{build.py,run.sh,ab.sh,ab2.sh,ab3.sh,
gates.sh,parse.py}`.
