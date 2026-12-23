# R45 frente A — vertex/index no prepare (cache de indices + memo por endereco + pool)

Data: 2026-12-23. VM only, sem Drive/celular/push. Arquivo de producao:
so `renderer-draw/src/backend.cpp` (sha256 9cd3e515...; sem header/ABI,
sem vulkan_backend/draw_integration). Build isolado
`vm-test/r45a/build.sh` (recompila so backend.cpp, linka com objs
existentes; nao toca `vm-test/f1runner-host` nem WIP das outras
frentes) -> `vm-test/r45a/f1runner-r45a` sha256 413e722a...
Runner: `vm-test/run-r45a.sh` (clone do run-r44int, binario r45a).

## Causa medida (sub-timers novos R45_VTXIDX, nodump90 off)
- prepare 34,7/35,6 us/draw; vertex 21,0 (index 7,8/8,4, attr
  11,0/10,1, ssbo 2,3/2,4), texture 13,2/13,8.
- Indice era o unico sem cache: decode+scan de max a cada draw
  (idx_decode 1070/1231 ms, ~95M indices/90s).
- Fingerprint dominava o attr: attr_fp 936/968 ms (~21 us/lookup,
  2 read_guest de 512B; resolucao fisico->guest com scan de
  alocacoes no runner), contra attr_copy 149/184 e attr_decode
  342/376. Idem idx_fp 365/370 ms apos o cache de indices.

## Cortes (todos com rollback env, default ON)
1. Cache de indices decodificados (`F1_R45_INDEX_CACHE=0` legado):
   forma sem endereco (num/index32/endian) + fingerprint amostrado,
   admissao na 2a ocorrencia, revalidacao 64 hits (decode+memcmp),
   divergencia=volatil, invalidacao por resolve sobreposto, bypass
   num<128/invalido/ilegivel (erro legado exato). Hit = memcpy
   uint32[num] + vertex_count dos 2 maiores distintos cacheados
   (reset/indx_offset por draw, semantica do scan). Contadores
   R45_INDEX_CACHE; `F1_R45_INDEX_VERIFY=1` re-decodifica todo hit.
2. Memo por endereco attr+index (`F1_R45_VTX_MEMO=0`): desenho do
   memo SSBO r44c — serve sem fingerprint so com stable>=2,
   changes=0, janela 16 hits/4096 draws; refresh no hit/admit
   validado por fingerprint; resolve sobreposto invalida.
   `F1_R45_MEMO_VERIFY=1` confere fingerprint em todo serve.
3. Pool de buffers indices/vertex_data entre draws
   (`F1_R45_BUF_POOL=0`): sink sincrono, capacidade reusada
   (assign/resize sem alloc). Nao evita a copia da ABI.

Limite honesto: "sem materializar" de verdade (shared_ptr +
content_key tipo SSBO p/ vertex_data/indices, record reusando
VkBuffer persistente) exige ABI em xenos_draw.h + vulkan_backend +
draw_integration — outras frentes. Aqui a copia hit continua
(attr_copy ~105 ms, idx_copy ~28 ms/90s) e o upload no record
tambem. Proposta p/ integracao: `vertex_keys[]`/`index_key`
paralelos a `ssbo_keys`, preenchidos destes caches.

## A/B nodump90 (sequencial, sem outro runner; load = o proprio)
us/draw no ultimo DIAG_TIMING_PREPARE:
- off (INDEX=0 POOL=0): prep 34,7/35,6 vertex 21,0/21,0
  index 7,8/8,4 attr 11,0/10,1 seq 479/475
- index+pool: prep 34,8/32,1 vertex 16,6/17,2 index 3,9/4,4
  attr 10,5/10,1 seq 497/488 (idx hit ~11,9k, hit_indices ~75-82M,
  bypass_indices <0,5M, shapes 35, volatil 0, inval 0)
- +memo (final): prep 28,8/25,7 vertex 8,8/8,1 index 1,3/1,6
  attr 5,1/4,1 seq 490/499 (attr_memo hit ~39,8k, idx_memo ~13,4k)
Sub-timers final: attr_fp 936->53/99 ms, idx_fp 365->22/23,
idx_decode 1070->88/97. Vertex -61%, prepare -22% (texture varia
por fase 13-17 us e mascara o total; vertex e o sinal limpo).
Seq/pace nao afirmado (variancia de fase + teto llvmpipe r42).

## Correcao / frame
- verify90 (INDEX_VERIFY+ATTR_VERIFY): index verify_ok=11933
  mismatch=0; attr verify_ok=40115 mismatch=0.
- memoverify90 (MEMO_VERIFY): attr_memo vok=36941 vmis=0;
  idx_memo vok=13317 vmis=0; volatil 0 nos dois.
- dump90 final (dumpmemo90b): dumps=392 full=115 pink_total=0,
  melhor latch243 mean 112,97,86 nz 921510/921600, prep 24,1
  vertex 7,8. Par off (dumpoff90b): dumps=382 full=113 pink=0,
  melhor mean 119,73,24, prep 36,7 vertex 20,1. Hash nao igual
  (fase/animacao); equivalencia = frame cheio + pink0 nos dois.
  (dumpon90 pre-memo teve pink_px=2 num unico latch; nao
  reproduzido no par final, verify mismatch=0.)

## Notas
- Flake guest fault (tid12, lr 82b30c98) em runs on E off
  (on90b/off90b/off90c/memoff90/dumpmemo90): pre-existente, nao
  do corte; runs completas acima sao as sem fault.
- VM reiniciou no meio (driver A/B em background morreu, /tmp
  perdido); build/run refeitos em vm-test/r45a/ + run-r45a.sh.
- Resta no vertex: attr_decode ~340-478 ms (bypass_small ~21k
  vc<16 + reval), copias ABI, ssbo 2,4 us/draw. Proximo corte
  provavel: memo tambem p/ bypass pequeno ou ABI sem materializar.
