# Rodada47 frente A — pkt34 resolve/stash dissecado + put_rect fast

VM only, sem Drive/celular/APK. Nao tocou latch nem runner guest.
Fonte: `renderer-draw/include/xenos_draw/xenos_draw.h` (ResolveStash::put_rect).

## Dissecacao (r46 nodump90, sem contencao)
- pkt34 = opcode 0x22 DRAW_INDX (key decimal): n=43786 ms=12769
  (292us/pkt); pkt54=10199ms, pkt60 WAIT=12040ms.
- Resolve (edram_mode6, via pkt34): DIAG_TIMING_RESOLVE n=10800
  resolve_ms=3538, stash_ms=4076/6062 puts (672us/put),
  defer_wait_ms=2003 (fence llvmpipe), flush_ms=111, pack_ms=29,
  latch_ms=67. resolve_ms < stash_ms: completion diferida 1-deep
  roda fora do sink_resolve (hook no prepare do fetch / proximo
  resolve), entao o custo espalha por pkt34/pkt54.
- Censo put (sub-timer novo R47_STASH_PUT, put=2000, mesma fase):
  px=1,21-1,25B (605-625k px/put, ~2,45MB/put), rows~1,03-1,05M
  (515/put), identity (memcpy) so 433-448/2000 = 22%; 78% troca
  R/B escalar por pixel.
- Legado put=2000: copy_ms=2240 (92%) + cover_ms=186 (8%).
  cover_row alocava vector + sort por linha mesmo com entrada ja
  completa (added=0); copy escalar memcpy/pixel sem vetorizar
  (-O1 x86-64-v2 host; ARM -O2 pode vetorizar, SWAR nao piora).

## Correcao (default ON, rollback F1_R47_STASH_FAST=0)
- Entrada completa: pula cobertura (99% das linhas; banda parcial
  nao descompleta). Incompleta: cover_row_fast merge in-place sem
  alocacao/sort, mesma semantica (adjacentes fundem).
- Troca R/B SWAR 2px/palavra 64-bit + cauda escalar.
- Copy/cobertura em passes separados nos dois modos (rollback =
  semantica legada, escalonamento de cache difere).
- Sub-timers copy/cover + censo sob F1_DIAG_TIMING (R47_STASH_PUT
  a cada 2000 puts).

## A/B (mesmo binario host 2e76af03, nodump90 intercalado)
Contencao severa: 3 frentes r47 em paralelo na VM 1,5 CPU
(load ate 8,7); seq 281-307 em todas as runs vs 513 r46 sem
contencao — seq/steady NAO discriminam nesta rodada. Numero
valido = per-put mesma fase (put=2000, px/identity iguais):
- fast x2: copy 1513/1494ms + cover 1ms = ~1504ms
- rollback: copy 2240ms + cover 186ms = 2426ms
- put total -38% (copy -33%, cover -99,5%).
Microbench isolado (vm-test/r47a-stash-bench.cpp, put 1280x720
swap, pares alternados x3): fast/rb us/put 2359/3578, 2268/3023,
1696/2919 (mediana -34%); checksum do decoded identico nos dois
modos (sum=470016036) = semantica byte-identica.
Extrapolacao (hipotese): stash r46 4,07s/90s -> ~2,5s, economia
~1,5s/90s de CPU da worker; confirmar seq/steady sem contencao
no integrador.

## Frame
dump90 fast: 282 dumps latch, todos pink_px=0
(vm-test/run-r47a-dump90-fast.log; melhor latch.140 nz=921600/921600 mean17,15,17, frame-r47a-latch-best.png).
resolve_stash_test PASS nos dois modos (fast e rollback).

## Decisao / proximo
PROMOVER default ON (rollback env mantido). Restante do pkt34:
copy ainda ~2,45MB/put read+write (banda) + defer_wait fence
llvmpipe 2,0s/90. Estrutural seguinte (nao nesta frente):
zero-copy (alias readback/GPU RT->stash image; alias r31a
quebrava sem drain), lazy materialize no fetch, ou censo de
put morto (dest sobrescrito antes de qualquer fetch).
