# R54 Frente D — prepare tex: tf-cache memo-populate + janela estavel + 16 vias (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; isolado em
`vm-test/r54d/` (copia pristina r53int + `instrument.py` reproduz
`backend-r54d.cpp` byte a byte, patch `backend-r54d.patch` 224 linhas,
so `renderer-draw/src/backend.cpp`). Binario isolado
`vm-test/r54d/f1runner-host-r54d` 87.118.720 B SHA-256
`66abeac12e5c247c597dacce59f1146f59ac76d9b99c1f72dbfb1d1a9e4d03ff`
(backend isolado + objs r53int compartilhados; sem mudanca ABI/header).
Nao toquei latch/present (`draw_integration.cpp` so compilado nos gates).

## Alvo (census r54a nodump90 @150k draws, cpu125% limpo)

prepare 2887ms; texture 1316ms (tex_stash 379 + tex_key 326 + tex_post
595 one-off); tex_n=87839 stash_hit=18701 tf_hit=19019 tf_expire=8083
tf_populate=9485. Steady/6k draws: tex_n+4827, stash_hit+1046,
tf_hit+973 => ~2808 tex/6k ainda pagam footprint+memo/fingerprint+
tex_cache find. Causas: populate do tf-cache (r52) so em revalidacao
fp/hash (memo-hit nao populava) e janela fixa 16 hits/4096 draws;
4 vias thrash (slot_mismatch novo censo: 2353 @30k draws).

## Correcoes (default ON, rollback =0 cada)

- `F1_R54_TF_MEMO_POPULATE=0`: memo-hit nao-volatil popula tf-cache
  herdando a ancora do memo (`last_validate_draw`/`hits_since_validate`),
  sem estender o bound r34/r52.
- `F1_R54_TF_STABLE_WINDOW=0`: entrada stable>=2 (mesmo narrow+
  content_key em >=3 populates) serve ate 64 hits/16384 draws; mudou
  content_key no mesmo narrow => stable=0. Sem stable = legado.
- `F1_R54_TF_WAYS=4` (default 16, aceita 4/8/16): vias por tf.
  Teto pin decoded total 64MB com accounting (overlay_clear subtrai;
  `pinned_MB`/`pop_skip_cap` no censo) p/ nao reter alem do tex_cache.
- Censo `r54d[...]` no R49_PREP_SUB.

## A/B nodump90 mesmo binario (contencao forte das frentes r54a/b/c/e:
## cpu 32-62% nas pernas, exceto on1 v1 cpu97%; ms ruidoso, contadores
## @draws sao o sinal robusto)

v1 (memo+stable, 4 vias) @30k draws, par contendido on2 cpu40 vs
off2 cpu39: tf_hit 1964 vs 1527 (+29%), tf_expire 91 vs 713 (-87%),
tex_key 12 vs 15ms. on1 cpu97 @60k: tf_hit 6315, expire 287,
memo_pop 6381, slot_mismatch 6694 (baseline census @60k: tf_hit 4181,
expire 1758, prepare 1403ms; on1 prepare 1369ms, textura 713 vs 723).

v2 (+16 vias) @30k draws: off3/off4 cpu55/62 tf_hit 1494/1520,
expire 701/678, slot_mismatch 2353/2354, tex_n ~5105-5116;
on3 cpu54 tf_hit 3325 (+120%), expire 126 (-82%), slot_mismatch 1114
(-53%), memo_pop 1135, stable_serve 1574, pinned_MB=7, pop_skip_cap=0,
tex_n 5122. on4 cpu52 (fase tex_n 4211): tf_hit 2752, expire 110,
mismatch 1021, pinned_MB=9. ms de textura/prepare nao comparavel
entre pernas (spikes de contencao: tex_key on3 54ms vs on4 11ms);
steady/seq idem (veto r50c/plateau em algumas pernas, classes
conhecidas). Par extra on5 cpu52 vs off5 cpu57 @30k: tex_key 10 vs
22ms (-55%), tex_stash 37 vs 36ms, tf_hit 3164 vs 1519, expire 136
vs 664, mismatch 1303 vs 2387, pinned_MB=8, prepare 1147 vs 1154ms
(textura 648 vs 624, dentro do ruido), steady t55-85 2,10 vs 1,93
swap/s e seq 297 vs 302 (contendido, nao afirmo ganho de steady).
Ganho provado = caminho tex_key/fingerprint evitado por draw
(tf_hit ~2,1x, expire ~-80%, mismatch ~-50%).

## Frame + suites

Dump90 on v1: 278 dumps pink_total=0; dump90 on v2 seq268 e
dump90off2 seq282, pink_lines=0 nos dois. backend_gates_test com
fontes r54d PASS default, rollback completo
(memo=0/stable=0/ways=4) e BGRA fallback (`vm-test/r54d/gates.sh`).

## Recomendacao / proximo

Promover default ON os tres (rollbacks acima) na integracao r54;
conflito esperado so com r54a no mesmo backend.cpp (attr vs tex,
hunks distintos). Device quando liberar: prepare/tex no G57,
pinned_MB (7-9MB VM, teto 64MB), RSS. Restante tex: tex_stash
lookup+hook por tex (r54a hook dedup cobre metade) e slot_mismatch
residual 1114 @30k (working set >16 vias/tf ou populate churn).
Logs `vm-test/run-r54d-*.log`, saidas `vm-test/r54d/*.out`,
scripts `vm-test/r54d/{instrument.py,build.py,run.sh,ab.sh,parse.py,gates.sh}`.
Repo: nada pushado (frente isolada; integrador decide, head r53
2c7087e conforme CHECKPOINT).
