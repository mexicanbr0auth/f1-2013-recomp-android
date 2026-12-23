# R43 frente A — draws auxiliares: censo + corte nowrite (flag OFF)

Data: 2026-12-22 noite. VM only, sem Drive/celular/push. Binário isolado
/tmp/r43/f1runner-r43 (TU draw_integration recompilada + objs existentes
vm-test/obj, que incluem r41 attr/desc/trailing default OFF de outra
frente). Fonte alterada: só `integration/src/draw_integration.cpp`
(+~150 linhas, sem header/ABI).

## Flags (default OFF)
- `F1_R43_CENSUS=1` — censo diag por janela de 6000 draws no sink:
  front/aux, pitch/fmt/msaa/base/depth_tiles, prim, idx, vp, scissor,
  mask/export, depth/stencil, tex0 destino (base/fmt/WxH), ps/vs hash,
  viz, nowrite, clear_next, virgin. Top24 por janela (R43_CENSUS).
- `F1_R43_SKIP_NOWRITE=1` — corte aux-only abaixo. Log R43_CUT_NOWRITE_AUX.

## Censo steady (run-r43-census90.log, última janela 6000 draws,
## seq311 swap289, ~1200 draws/swap; kinds=186)
- **aux nowrite prim1 idx1 tex0 viz0 clear_next0 virgin0: 3489/6000
  (58%, ~698/swap)** — pitch1280 fmt1 msaa2: 3111; pitch1280 fmt0 msaa2:
  138; pitch640 fmt0: 120; pitch1040 fmt1: 120. Todos mask0 export1
  depth0/0 sten0 sc16x16, mesmo PS (b94160b9). Dummy/set-surface do D3D.
- FRONT nowrite prim1 idêntico: 642/6000 (10,7%, ~128/swap) — NÃO cortado
  (alimenta front_clear/front_content_since_clear do latch; candidato
  futuro preservando essa bookkeeping).
- aux cena real pitch1280 fmt1 msaa2 prim4 mask15 depth1/1 sc1280x256/208
  (bandas), tex até 7 (destino amostrado 422809600/f6/1280x720 etc.):
  ~1090/6000, idx_aux ~3,8M/janela — resolve/sampled pelo composite, manter.
- aux pitch1040 fmt1 prim4 idx~16k mask0 **depth_write1** sc1024x1024
  (shadow/depth, n=40, idx_sum 459k) — escreve depth, manter.
- resto: p6=162, p8=99 (rect/sprites pitch320/160/80 fmt7/1 etc.),
  clear_aux=111/janela. R25_WIN confere: front1154 aux4846.

## Corte implementado (seguro por construção)
Aux + write_mask0 em todos os targets exportados (+RT0) + depth_write0 +
stencil_test0 + alpha_to_mask0 + aux já inicializada (!virgin) + sem
clear pendente (!clear_next). Com clear pendente o record faria loadOp
CLEAR (escrita real) e virgem faria a transição que o resolve espera —
ambos excluídos. Memexport e viz condicional nunca chegam ao sink
(rejeitados no prepare/translator); viz não-condicional já não é
implementado guest-visível. Preserva bookkeeping do record:
last_mrt/last_surf_by_pitch_base (fonte do resolve), last_band,
draws_since_latch (fallback latch); draws_rendered não sobe (honesto).
Prepare NÃO é economizado (corte no sink; p1 tem 1 vértice/tex0, mas
const/hash snapshot do prepare continua).

## A/B VM 90s (env run-r40, input START/A 20s)
Pace nodump NÃO comparável entre runs: base90/base2-90 caíram no plateau
intermitente conhecido (swap~203, rendered~26,5k, frozen) e cut90/cut2-90
navegaram p/ fase de menu mais pesada (idx_aux 9,6M vs 3,8M/janela;
steady t55-85 25/20 swaps vs census-base 46 swaps=652ms/swap) — fase
depende do timing do input, não só do flag. Não afirmar ganho de pace VM.
- census90 (base+censo): seq312 rendered60600, steady 46 swaps/30s.
- cut90: seq320 rendered45600 cut>=24000; cut2-90: seq361 rendered45600
  cut>=18000. Arrivals/swap steady ~1200, rendered/swap cai ~58% na
  composição do censo (698 cortados/swap).
- **Par dump mesma fase (prova limpa)**: dumpbase90 seq290 swap270@t85
  rendered48600 vs dumpcut90 seq285 swap269 rendered35400 cut~13,2k;
  prepare draws idênticos 54600/54600. record_ms 9368->8229 (-12%,
  -1139ms ≈ 86us/draw cortado), batches 3656->3392, steady t55-85
  57 vs 55 swaps (dump flush domina o pace). Extrapolação p/ composição
  steady do censo: ~698 x 86us ≈ 60ms/swap de CPU do worker, fora
  RP-switch/llvmpipe evitados (submit_wait census 5888ms total vs
  cut90 3228ms mesmo com cena mais pesada — indicativo, não prova).
- Frame: latch dumpbase290 mean(5.0,6.3,6.7) pink0 nz10,6% vs
  dumpcut286 mean(4.8,5.9,6.4) pink0 nz9,4%; PNGs
  vm-test/frame-r43-dump{base,cut}90.png (brightened x6) = mesmo
  menu/logo/carro, só fase da animação. Hash não igual (animação),
  prova = predicado + frame equivalente + pink0.

## Riscos / próximo
- Promover só após A/B nodump mesma fase (toggle intra-run ou input
  determinístico por seq) + device (record/RP no Mali é onde 86us/draw
  + RP-switch pesam; prepare continua). 
- Candidatos seguintes: FRONT nowrite (128/swap, preservar latch),
  corte no prepare (backend) p/ economizar const/hash/attr do p1.
- Plateau base 2/2 vs census/cut/dump 0/5: timing do worker muda a
  race conhecida; não atribuir ao flag sem repetição.
