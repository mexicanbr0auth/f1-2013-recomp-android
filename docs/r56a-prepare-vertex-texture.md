# R56 Frente A — prepare restante vertex/texture (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; isolado em
`vm-test/r56a/` (backend.cpp+state.cpp, patch `r56a.patch` aplica
limpo dry-run nas compartilhadas atuais, base = r55int f034c3b +
warmup r56/r57 ja na arvore; prefixo R56A p/ nao colidir com o
warmup). Binario `vm-test/r56a/f1runner-host-r56a` 87.241.480 B
SHA-256 `2f38641a00e564531412250502bcd06233a5d040ad7aeedcdada1cefb744417a`.
Sem mudanca de ABI/layout: integrador recompila backend+state
(+dependentes se quiser) e o runner.

## Disseccao (r55int on1c + censo r56a)

Prepare steady r55 @160k draws: 1708ms (10,6us/draw); texture
1035 (decode 549 one-off + tex_stash 324 + tex_key 156 + const/hash
~150), vertex 345 (ssbo 149 + attr 126 + index 70), state 204,
translate 144. Censo r56a (instrumentacao descartavel, contendido
cpu27): tex_lookup = 94/101ms do tex_stash — e o pending_hook
completando resolve diferido (trabalho necessario atribuido ao
lookup, nao desperdicio; mexer nisso e frente de resolve/coalesce,
nao prepare). tex_fetch_bulk ~0ms, vf_bulk ~0,1us/chamada.
Restante exato no prepare: alloc/free dos vetores paralelos do
PreparedDraw (~6/draw, so indices/vertex_data tinham pool r45),
releitura da mesma vertex fetch constant (attr+ssbo), slot tf
recalculado 3-5x/textura, swap endian SSBO escalar por dword.

## Correcoes (default ON no isolado, rollback =0 cada)

1. `F1_R56A_POOL`: pool de capacidade dos vetores paralelos
   (vertex_keys/shared, ssbo_data/sources/keys, textures).
   Reclaim limpa shared_ptrs (release no mesmo ponto da destruicao
   legada, sink sincrono) e guarda capacidade <=64.
2. `F1_R56A_VF_DEDUP`: dedup da vertex fetch constant por draw
   (cache local 24 entradas vf_index->constant; registrador nao
   muda durante o prepare, sem PM4 intercalado).
3. `F1_R56A_TF_SLOT`: slot do tf-cache calculado 1x por textura
   (era 3-5x, 8 hash_mix64 cada); rollback recalcula legado.
4. `F1_R56A_SSBO_SWAP` (state.cpp): swap endian do buffer SSBO
   2 dwords/uint64 SWAR exato (8in16/8in32/16in32 validados contra
   o escalar em 10k casos aleatorios/modo); cauda impar escalar.
Censo `R56A_PREP pool_reuse/vf_n/vf_dup` sob F1_DIAG_TIMING.

## A/B (mesmo binario, ABBA nodump90 flock+wait_load<2)

Contencao forte das outras frentes r56 (cpu 44-57%, load5 4-5;
seq off238/171 vs on229/244 nao decide). Discriminador estrutural
@42k draws: bulk_calls off 97.529/98.098 vs on 73.528/73.326
(-25%, dedup vf); vf_dup 31.451/60.166 chamadas (52%) @54k;
pool_reuse 323.912 @54k draws (~6/draw, allocs removidos).
Sub-timers @42k misturam fase (decode one-off 343-572ms entre
pernas) e contencao: prepare off 963/944 vs on 1152/1181 nao e
prova de regressao nem de ganho — magnitude fica p/ o integrador
com pernas limpas. Estimativa pelo censo: ~0,5-0,7us/draw
(pool+dedup+slot+swap), ~5% do prepare steady r55; no G57
alloc/bulk CP tendem a custar mais que no lavapipe (hipotese).
maxrss on/off 1,69-1,80GB sem regressao visivel (pool <=64
entradas/vetor, capacidade minuscula).

## Frame + suites

Dump90 default: seq129 (contendido), 191 dumps pink_px=0 em
todos, melhor latch99 nz104459/921600 mean10,10,10 pink0
(`vm-test/frame-r56a-latch99.png` SHA ddbccb2b...d23f; fase
escura pos-video, nao e o frame de menu r49-r55).
backend_gates_test com fontes r56a PASS default, rollback
(4 envs =0) e BGRA (`vm-test/r56a/gates.sh`, LP_NUM_THREADS=1).

## Recomendacao / proximo

Promover os 4 default ON (integrador aplica `r56a.patch`;
rollbacks `F1_R56A_POOL/VF_DEDUP/TF_SLOT/SSBO_SWAP=0`). Risco
baixo: tudo exato, sem janela/memo novo. Restantes nomeados:
tex_stash = completions do pending_hook (frente resolve),
tex_key/hash_memo+tex_cache finds, decode one-off 549ms,
state/translate fora do escopo. Device quando liberar:
prepare/alloc/bulk no G57.
Logs: `vm-test/run-r56a-*.log`, saidas `vm-test/r56a/*.out`,
scripts `vm-test/r56a/{apply_r56a.py,build.py,run.sh,ab.sh,gates.sh}`.
