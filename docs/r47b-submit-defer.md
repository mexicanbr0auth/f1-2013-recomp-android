# R47 Frente B — submit_wait/defer_wait (VM only, sem Drive/celular/APK)

Nao tocou pkt34 nem latch. Arquivo unico:
`integration/src/draw_integration.cpp` (aplicado da copia isolada
`vm-test/r47b/draw_integration-r47b.cpp`, SHA-256
`826042b700096eef7a0ed1f125b5f6cfc9efa862760966369d6e25267bb0d397`;
patch `vm-test/r47b/r47b.patch`). Binario isolado
`vm-test/r47b/f1runner-host-r47b` (objs correntes + esta TU).
Build compartilhado NAO refeito (outras frentes rodando); integrador
rebuilda. Tudo default OFF = legado; rollback = nao setar as envs.

## Quantificacao steady (r46 + split novo)

r46 nodump90 x2: steady t55-85 swap 1,93/s, sink draws ~620-640/s,
batches ~68/s (batch medio steady 9,1; total 6,7-6,9 — resolve/
latch flush quebram o batch de 32), record ~17-20ms/s,
submit_wait 107-113ms/s (167-182us/draw, 1,55-1,65ms/batch),
defer_wait ~15-17ms/s (49 completes/s, ~0,30-0,35ms/complete),
stash ~12ms/s steady. Total/90s: submit_wait 5,7-6,1s,
defer_wait ~2,0s.

Split novo no DIAG_TIMING_SINK (reuse/drain/reap/flush-reason,
so contadores sob F1_DIAG_TIMING) revelou a causa: **submit_wait
nao e backpressure de slot**. Par limpo base4 x retgrave1 abaixo:
reuse_wait = 5ms/90s (fence do slot mais antigo ja sinalizada em
~92-99% dos waits), drain_wait = 6045ms em 1425 drains, dos quais
1424 sao `flush[aux]` = aux-evict (cap 12, identidades churnam
~16/s; cada evict fazia complete_pending_resolve + flush_batch
drenando TODOS os slots, esperando o batch mais novo).
drain_scratch = 0 em todas as runs (scratch_max 28-58MB < 96MB;
a guarda scratch nao e o problema). Depth 8 (F1_ASYNC_BATCHES=8):
reuse_wait 5ms igual, drain igual — profundidade nao e alavanca
(cap 8 = kScratchSlots, nao subir).

## Entrega (env OFF)

1. `F1_R47B_EVICT_RETIRE=1`: evict sem drain. flush "full" submete
   o batch aberto async, MRT evictado vai p/ retired_aux_ com
   submit_seq (side-map, sem mudar header/layout) e so e destruido
   quando nenhum slot em voo tem seq <= seq do retire e sem alias
   pendente; alias pendente no retire = seq UINT64_MAX (so o drain
   legado destroi, pois a copia alias grava em batch futuro).
   Cap 8 retidos -> legado (drain) como backpressure de memoria.
   complete_pending_resolve sai do evict (dest do resolve nao e o
   MRT; copia ja submetida; completion segue fetch/next-resolve/
   latch/dump — defer_wait total nao cai, so muda de lugar).
2. `F1_R47B_REAP_DEFER=1`: DrawResources do slot esperado vao p/
   graveyard por submit_seq; destroy so de entradas >16 batches
   mais velhas (cap 128). Motivo medido: sem drain, reap_ms subiu
   19-168 -> 441-885ms/90s (vkDestroy com queue ocupada no
   llvmpipe); com graveyard volta a 49ms. E async completion por
   atraso, sem thread nova.
3. `F1_R47B_NO_SCRATCH_DRAIN=1`: pula a guarda scratch>96MB
   (nunca disparou; fica como A/B, nao promover sem disparo real).

Thread de completion: NAO implementada, com motivo. (a) Reaper de
batch: reuse_wait ~0 e graveyard ja corta o reap sem thread.
(b) Completion do resolve diferido: ResolveStash nao tem mutex
(put_rect x lookup no prepare) — thread exigiria mutex no stash/
backend, area pkt34 fora do escopo desta frente. (c) Record pipe
(r43) ja medido r45 sem ganho de steady. Coalesce retestado
(F1_R45_RESOLVE_COALESCE=1 + retire): defer_wait 31,0s/90,
pkt34 32,8s — confirma r45, nao promover. LP_NUM_THREADS=2:
plateau swap (steady 0,10/s), descartado.

## A/B nodump90 (intercalado; contencao A/C forte em varias runs)

Par limpo (load baixo, cpu ~132% nos dois, comparavel ao r46):

| braco | seq | rendered | swap85 | steady swap/s | submit_wait ms | reuse/drain ms | pkt54 ms | defer_wait ms |
|---|---|---|---|---|---|---|---|---|
| base4 (legado) | 512 | 45000 | 421 | 1,93 | 6051 | 5/6045 | 9098 | 2251 |
| retgrave1 (retire+reap) | 510 | 45000 | 419 | 1,93 | 11 | 10/1 | 8126 | 2062 |

evict_retire=1422 reap=1419 fallback=0 retired_max=5,
graveyard_max=17, reap_ms=49. **Steady VM nao sobe**: liberar
~6s/90 de wait da worker nao move swap/draws — teto segue
llvmpipe+guest (cpu total identico). Ganho e CPU da worker
(pkt54 -11%) e, hipotese p/ device, tirar 1424 drain-all/90s do
caminho do G57 (TBDR: drain = flush da tile memory; custo
relativo maior que no llvmpipe — sem prova sem device).

Runs sob contencao (load ate 9,6, 3 runners): base2/base3/
noscratch1 submit_wait 1,2-3,7s (drain_flush=aux em todas,
drain_scratch=0); retire2/retire3 submit_wait 30/8ms,
evict_retire 201/781 fallback=0. Crashes callback0 conhecidos
(lr=0x82b30c98) em base1/retire1/dump90, descartados — mesma
classe do r46, sem crash novo atribuivel (retire2/3, retgrave1,
coalret1, base4 completaram 90s).

## Frame/pink

dump90 retire+graveyard (crash conhecido aos 45s): 315 dumps,
pink_total=0, melhor latch260 nz=921600/921600 pink0, frame
`vm-test/frame-r47b-latch260.png` = menu GAME MODE/F1 2013 +
YOUNG DRIVER TEST integro (escuro = gamma conhecido).

## Recomendacao

Promover retire+reap_defer so com device (A/B G57: drain-all
16/s fora do caminho) ou se o integrador aceitar VM-neutro com
worker -6s/90. Criterio: steady device nao cair, RSS +<=5 MRT
retidos + graveyard <=17 batches de resources, zero crash novo.
Rollback imediato: nao setar F1_R47B_EVICT_RETIRE/
F1_R47B_REAP_DEFER (legado byte-equivalente em comportamento;
split diag so conta sob F1_DIAG_TIMING).
Logs: `vm-test/run-r47b-*.log`, saidas `vm-test/r47b/*.out`,
parser `vm-test/r47b/parse.py`, build `vm-test/r47b/build.py`.

## Decisao do integrador r47 (A/B limpo sequencial flock)

PROMOVIDO default ON: `F1_R47B_EVICT_RETIRE` e `F1_R47B_REAP_DEFER`
(rollback `=0` em cada um = legado). A/B nodump90 ABBA x2/braco
validos, mesmo binario compartilhado, stash fast ON nos dois
(leg1 descartada: crash de boot conhecido lr=0x82bbf354 seq0,
reposta por leg3):
- candidato seq 486/484, steady t55-85 1,90/1,80 swap/s,
  submit_wait 13/17ms, pkt54 8219/8295ms, maxrss
  1514088/1566340KB, evict_retire 1394/1280 fallback=0,
  retired_max=5, graveyard_max=17, reap 26/29ms.
- legado seq 507/492, steady 1,87/1,83 swap/s, submit_wait
  6017/6349ms (drain 6011/6343), pkt54 8823/8800ms, maxrss
  1538796/1470024KB.
- Mediana steady igual (1,85 vs 1,85), pkt54 -6,6%, RSS mediano
  +2,4% com faixas sobrepostas, seq mediano -2,9% (variancia de
  fase; rendered 43,2/41,4k vs 43,2/42,6k). Ganho VM = worker
  -6s/90 de drain; steady nao sobe (teto llvmpipe+guest).
- Default pos-flip: nodump90 seq510 steady1,87 submit_wait12ms
  maxrss1535752KB; dump90 seq389 steady1,83, 390 dumps
  pink_total=0, melhor latch134 nz921600/921600 mean17,15,17.
  Plateau (def90) e crash callback0 lr=0x82b30c98 (def90b) nas
  tentativas de confirmacao = classes conhecidas pre-r47.
- `F1_R47B_NO_SCRATCH_DRAIN` segue OFF (nunca disparou).
  Conferir no device quando liberar: RSS dos <=5 MRT retidos +
  graveyard, steady G57.
