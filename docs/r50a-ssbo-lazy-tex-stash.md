# R50 Frente A — ssbo_lazy persistente por endereco + tex_stash prepare (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; trabalho isolado em
`vm-test/r50a/` (copias `backend-r50a.cpp`/`vulkan_backend-r50a.cpp`,
header `include/xenos_draw/xenos_draw.h`, patches `*-r50a.patch` contra as
fontes compartilhadas, binario `vm-test/r50a/f1runner-host-r50a`
SHA-256 `e0dfa1b3a53b1b24b05fe62efdcb1c0e58425857a151dc63fbdf4785b04f0c83`).
Build recompila tambem draw_integration/state/shader com o header novo
(ResolveStash ganhou membros; integrador deve recompilar quem inclui o header).

## ssbo_lazy: buffer persistente por (endereco, slot) + epoch

r49: lazy 615ms/2000 usos/681MB, distinct=103, repeat=1897,
bypass_ssbo=1981 (quase todo uso lazy quebrava o desc cache) + 681MB
atravessando o cursor do scratch. Conteudo e volatil: a copia
guest->buffer continua por uso (nao e cache de conteudo).

- `F1_R50_SSBO_LAZY_PERSIST` default ON, `=0` rollback scratch legado.
  Entrada por (chave addr/size/endian, slot de scratch), mapped
  host-coherent persistente, handle estavel => desc cache hit.
- Seguranca: so 1 atualizacao por epoch do slot. Epoch avanca em
  `scratch_reset_slot` (pos-fence do slot no batch; inicio do record sem
  batch = contrato submit+wait) — mesma premissa do reuso do cursor do
  scratch. Repeticao da mesma chave no mesmo epoch (conteudo pode ter
  mudado entre draws do batch) cai p/ scratch, preservando o snapshot
  por draw. Sem endian: leitura direta no mapped (1 copia).
- Admissao na 2a ocorrencia da chave; cap 512 entradas /
  `F1_R50_SSBO_LAZY_MB` default 64MB; evict LRU idade>1024 draws +
  waitIdle + desc_invalidate (guarda do cache SSBO r36). Uso >8MB nao admite.
- `F1_R50_SSBO_SWAP_FAST` default ON, `=0` legado: swap endian SWAR
  2 dwords/iteracao, switch fora do loop. Legado chamava `gpu_swap32`
  (outra TU, sem LTO) por dword (~170M calls/90s). Vale p/ persistente
  e p/ fallback scratch. (Snapshot lazy do record pipe segue legado;
  pipe default OFF.)

## tex_stash prepare

r49: tex_stash 513ms/98k tex, miss_no_entry 67k, entries=75, sync
overlap=0: todo miss varria `map_` inteiro em `sync_overlapping` +
calculava `texture_footprint` (vector novo) e depois de novo no tex cache.

- Header `F1_R50_STASH_FAST` default ON, `=0` scan legado:
  `sync_overlapping`/`invalidate_overlap` so visitam a janela ordenada
  (dest em (base-max_extent, base+size); `max_extent_` teto monotono,
  superestima apos evict = scan maior, nunca menor; mesmo conjunto
  sincronizado/invalidado). `dirty_count_` mantido em put/sync/erase;
  sem dirty, retorna apos o pending_hook (hook nao e pulado).
  Census `r50_scan[calls/visited]` na linha R32B_STASH.
- Backend `F1_R50_TEX_STASH_FAST` default ON, `=0` legado: footprint do
  miss reusado no tex cache (era 2x), `regions` hoisted (capacidade
  fica entre tex; rollback shrink p/ alloc legado), alias find pulado
  com mapa vazio.

## A/B (mesmo binario, nodump90, flock+wait_load<2; contencao das
## outras frentes durante as runs: load 3-17 entre pernas)

ABBA off1/on1/on2/off2 + reposicao off3/on3 (off2 crash guest rc139
58,5s, classe conhecida ret=0, descartada). Rollback = 4 flags =0.
Seq/rendered absoluto nao decide (fase/contencao); sinal = custo
@draws comuns:

| metrica | off1 | off3 | on2 | on3 |
|---|---|---|---|---|
| record@12k ssbo_lazy_ms/n | 1044/1168 | 845/1140 | 805/1194 | 508/1162 |
| record@18k ssbo_lazy_ms/n | - | 1210/1430 | - | 784/1448 (-35%) |
| record@18k desc_write_ms | - | 92 | - | 60 |
| bypass_ssbo (fim) | 1149 | 1410 | 56 | 132 |
| prep tex_stash us/tex (ultimo) | 14,7 | 13,1 | 26,6* | 11,8 |
| prep tex_key_ms (ultimo) | 390@60k | 552@84k | 132@48k | 244@66k |
| scan visited/call | 75 (legado) | 75 | 2,03 | 1,28 |

*on2 sob contencao pesada (pipecreate 4450ms vs 1539 limpo r49).

Persistente on3@18k: persist=1298/1448 usos (442MB), epoch_repeat=48,
first_skip=102, fallback=0, admit=159, evict=0, entries=159, MB=54
(dentro do cap 64; conferir RSS device: +~54MB host-visible alem do
cache SSBO r49 ~57MB — integrador pode baixar F1_R50_SSBO_LAZY_MB).
RSS max: off 1,60/1,60GB, on 1,48/1,73/1,68GB (faixas sobrepostas).

## Frame + suites

Dump90 default ON: seq387 rendered39000, 388 dumps pink_total=0,
melhor latch133 nz921600/921600 mean17,15,17 pink0
(`vm-test/frame-r50a-latch133.png`, SHA-256 `0b4b2f9c...4290`,
identico ao frame r49int).
Suites isoladas PASS: backend_gates_test default e rollback 4 flags=0;
resolve_stash_test default e F1_R50_STASH_FAST=0.

## Recomendacao / proximo

Promover os 3 patches (default ON, rollback por env). Device quando
liberar: RSS lazy persistente ~54MB + SSBO cache 57MB + anel lazy +
tex192 + latch; desc hit com handle persistente no TBDR; steady/
record/prepare G57. Restantes: pipecreate/pipeline cache, zero-copy
put, swap do snapshot pipe.
Logs: `vm-test/run-r50a-*.log`, saidas `vm-test/r50a/*.out`,
scripts `vm-test/r50a/{build.py,run.sh,ab.sh,ab2.sh,parse.py}`.
