# R46 Frente C — latch async (VM only, sem Drive/celular/APK)

## Disseccao (o que eram os ~5,3s/90s do r45)
Latch legado (`draw_integration.cpp:latch_frame`): `complete_pending_resolve`
+ `flush_batch("full")` + `vkCmdCopyImage` 1280x720 RT0->present_image_
+ submit + **`vkWaitForFences` na worker**. Sem copia CPU, sem readback
(dump/`F1_DIAG_PINK` desligados no nodump; guest_rect steady = 1280x720
inteiro, subrect nao economiza). A fence drena a fila inteira: batches
async em voo (inflight medio 2,9/latch) + a copia fullscreen (3,69MB).
Sub-timers novos em `DIAG_TIMING_RESOLVE` (`latch_complete/flush/record/
wait/dump/reuse_wait_ms`, `latch_async/skip_complete/skip_redundant/
draws/pending/inflight`; record async inclui reuse-wait, que foi 0).

Par casado em fase (base90f x async90c, swap85 275x274, seq 290x290):
latch 7568 -> 845ms (-89%); wait 6880 -> 0; complete 318 -> 0 (skip);
flush 313 -> 703 e record 51 -> 128 (backpressure de submit/queue
migra p/ flush+record, nao some); pkt54 21413 -> 14596ms (mesmo n~35k);
resolve_ms 17635 -> 11263. Steady t55-85 igual (2,03 x 2,00 swap/s,
load 9,3 de outras frentes): teto segue guest/llvmpipe/pkt60, ganho e
worker CPU/drain removido — relevante p/ G57, nao prova 60 FPS.

## Correcao (default OFF, rollback = nao setar)
So `integration/src/draw_integration.cpp` (sem header: layout de
`DrawIntegration` intacto, dependentes nao recompilam; sem runner/
backend/prepare). Binario isolado `vm-test/r46c-latch/f1runner-host-r46c`
86.942.960 B SHA-256 `408d9589...e8c19` (objs snapshot r45 + este TU;
rebuild com fonte original reproduziu o binario r45 byte-identico
`7d454180...cd16`, A/B no mesmo binario por env).

- `F1_R46_LATCH_ASYNC=1`: anel de imagens de present
  (`F1_R46_LATCH_RING` default 3, 2..4; +2 imagens 1280x720 device-local
  vs legado), slot com cmd/fence proprios (sync cmd/`fence_` livres p/
  resolve/dump reusarem sem esperar a copia). Copia submetida na mesma
  queue apos os draws do frame e antes dos seguintes, publica sem
  esperar; fence do slot so no reuso (ring-1 frames depois:
  `latch_reuse_wait_ms=0` em todas as runs async) ou antes de dump.
  Seguranca: ordem de submit + dep externa do RP (src TRANSFER_READ)
  cobre copia->proximo draw no RT; barreira do slot alargada
  (TRANSFER|FRAGMENT, TRANSFER_READ|SHADER_READ) cobre present
  blit/shader em voo -> sobrescrita; host present segura
  `shared.mutex` so no record+submit, por isso o anel. Shutdown:
  queue idle -> destroi anel. Extent/formato/device mudou: queue idle
  + recria anel.
- Skip complete no latch (default async; `F1_R46_LATCH_SKIP_COMPLETE=0`
  volta): latch nao le dest do resolve; completion segue fetch-hook/
  next-resolve/evict/dump/shutdown. Variante noskip90: latch
  510ms/311 (complete 135ms) vs async skip 474-845ms — skip nao e o
  ganho principal, mas remove 0,14-1,2ms/latch de complete+stash da
  fronteira. Com dump/diag ligado completa e espera a fence do slot
  antes de ler pixels (dump continua sincrono e caro: latch_dump
  35,3s/253 no dumpasync180 — custo do dump, nao do latch).
- Skip redundante (`F1_R46_LATCH_SKIP_REDUNDANT=0` desliga, so async):
  draws_since_latch=0 com frame publicado. Contador 0 em todas as
  runs: chamadores ja gateiam, nao ha latch redundante p/ cortar.

## A/B nodump90 (mesmo binario, intercalado; contencao forte, load
## 1,2-9,3 de outras frentes — seq absoluto nao decide)
| braco | seq | latch ms/n = ms/latch | wait | flush | record | complete | steady |
|---|---|---|---|---|---|---|---|
| base90c (crash 82,9s callback0) | 282 | 8258/278=29,7 | 25,9 | 2,6 | 0,02 | 1,2 | — |
| async90 | 352 | 769/353=2,2 | 0 | 1,6 | 0,5 | 0 | 2,63 |
| async90b (plateau swap291) | 320 | 474/316=1,5 | 0 | 1,1 | 0,4 | 0 | 0,67 |
| base90d | 465 | 5458/466=11,7 | 11,5 | 0,06 | 0,00 | 0,14 | 1,27 |
| asyncnoskip90 | 314 | 510/311=1,6 | 0 | 0,8 | 0,4 | 0,4 | 0,70 |
| base90e | 387 | 5910/382=15,5 | 14,7 | 0,4 | 0,01 | 0,3 | 0,90 |
| base90f | 290 | 7568/287=26,4 | 24,0 | 1,1 | 0,2 | 1,1 | 2,03 |
| async90c | 290 | 845/286=3,0 | 0 | 2,5 | 0,4 | 0 | 2,00 |

Latch/latch cai 11,7-29,7 -> 1,5-3,0ms (-85..-92%); wait e 84-98% do
latch legado. Espera nao some do sistema: migra p/ submit_wait do
slot async/resolve defer_wait (llvmpipe e o teto na VM); no G57 o
drain por frame + copia fullscreen sincrona e o que sai do caminho.

## Frame/present
- dumpasync180: 257 dumps, pink_total=0, 56 nz>900k; latch209
  nz=908096/921600 mean=119,74,25 = menu GAME MODE/F1 2013/YOUNG
  DRIVER TEST integro (`vm-test/r46c-latch/frame-dumpasync209.png`).
  Crash aos 85,3s lr=0x82b30c98 (callback0, classe conhecida r45c,
  tambem no base90c) — nao atribuido ao latch.
- dumpasync90: 190 dumps pink_total=0, exit78 WPTR sob contencao+
  dump lento (latch_dump 77ms/dump), so loading/video.
- `backend_gates_test` isolado (snapshot r45 + este TU): PASS legado
  e `F1_R46_LATCH_ASYNC=1` (present shader+blit leem imagem publicada
  async, letterbox ok).
- Nao provado: present no aparelho (blit/shader contra anel, RSS
  +2 imagens), steady sem contencao, suites completas no fonte
  compartilhado (integrador).

## Decisao
Promover `F1_R46_LATCH_ASYNC` a default ON no integrador (rollback
`=0`), junto das outras frentes r46, com A/B device quando liberar
(present/RSS) — na VM o drain do latch esta provado removido sem
quebrar frame/pink/present-fixture. Proximo gargalo VM: pkt60 WAIT +
guest PPC + submit_wait/defer_wait (espera migrada) + ssbo.
