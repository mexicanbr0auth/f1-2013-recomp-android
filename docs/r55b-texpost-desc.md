# R55 Frente B — tex_post one-off + desc miss/inval (VM only)

Snapshot isolado em `vm-test/r55b-src/` (fontes compartilhadas estavam
sendo editadas/compiladas pelas frentes r55a/r55c/r56; nada aplicado
nelas). Patch p/ o integrador: `vm-test/r55b-src/r55b.patch`
(state.cpp + vulkan_backend.cpp; base = snapshot 17:58 UTC, state
idêntico ao compartilhado, vulkan divergiu depois só nos hunks r56
de binding stages, disjuntos).

## Censo (run-r55-on1, binário compartilhado r54+r55a/c parcial)
- tex_post 915ms flat one-off (= decode inicial; decode_ms 966 @90k
  draws, não cresce). Formatos dominantes: BC tiled endian 8in16
  (18/51/52/53/20), 8_8_8_8 tiled endian 8in32 (6/50), fmt2.
- desc @24k draws: hit20716 miss3090 inval39 entries40,
  desc_write 153ms. Inval = evict tex17 + ssbo24: cada evict limpava
  o cache inteiro; sets alocados nunca voltavam ao pool (cap 1024 —
  lavapipe mascara, no Mali esgotaria e viraria bypass permanente).

## Mudanças (default ON, rollback =0 cada)
1. `F1_R55_TEX_DECODE_FAST` (state.cpp): decode rápido byte-idêntico
   com storage bulk p/ BC 4x4 (18/19/20/49/58/59), 8_8_8_8 (6/14) e
   8-bit endian-none (2/8/9): offset tiled com pitch/log2 hoisted,
   endian SWAR em registrador, decode direto nas linhas de saída
   (sem block_rgba+scatter), storage TLS só cresce + span de extent
   exato (sem re-zero a cada resize). Fora dessas condições, loop
   legado idêntico; offset fora do storage = mesmo erro nomeado.
2. `F1_R55_DESC_SELECTIVE` (vulkan_backend.cpp): invalidação só das
   entradas cuja chave contém handle que morre (view/sampler/buffer
   dos 7 sites: stash evict/recreate, tex evict, ssbo evict, lazy
   evict, alias recreate, scratch retired). Todos os handles
   referenciados estão na chave por construção; colisão com palavra
   de tamanho/binding só apaga a mais. Set apagado recicla p/ miss
   do mesmo layout_key (write_set reescreve todos os bindings);
   apagado sem drain (retired) vai p/ quarentena e só recicla após
   inval drenado (waitIdle). Censo novo em R52_RECORD desc r55[...].

## Equivalência
- r55b_equiv_test (22 formatos × 11 tamanhos × tiled/linear ×
  4 endian × packed × mips + cube): fast e rollback
  ok=6988 fail=756 hash=edc8322765ce11b8 idêntico.
- texture_detile_test: 2 falhas pré-existentes idênticas nos dois
  modos (cube stacked=0, linha 579-580; 153701 checks).

## A/B (preencher)
- ABBA nodump90 (off/on/on/off, mesmo binário r55b): pernas
  contaminadas pelas frentes r55a/r55c concorrentes (cpu 33-58%,
  seq não comparável); métricas @draws fixos consistentes.
- Par limpo mesmo binário: offclean nodump90 cpu115 seq366 vs
  dump90 on cpu125 seq286 (dump tem overhead; comparar @draws):
  - tex_post flat 847 -> 419ms (-51%); decode 849 -> 425;
    texture@120k 1336 -> 936; prepare@120k 2179 -> 1829.
  - desc@36k record: miss 6361 -> 1389 (-78%), inval 74 -> 24
    (sel_calls53, sel_erased676), entries 149 -> 713,
    desc_write 119 -> 25ms (-79%), reused378 free298 quar0.
    desc@24k: miss 3171 -> 1371, desc_write 63 -> 24.
  - Pool 2x cap (entradas+free; sem isso free+entries estourava
    maxSets1024: on tinha 713+298=1011 sets). Smoke60 pós-pool:
    seq319 cpu117, desc@24k miss1468 reused390 entries751.
- Frame dump90 on: 286 dumps pink_px=0 em todos, melhor latch214
  nz921600/921600 mean3,3,4 pink0.
- Patch aplica limpo (dry-run) nas fontes compartilhadas atuais
  (offset só dos hunks r56). NÃO aplicado nelas nem em APK/Drive/
  celular (ordem VM only); integrador aplica + suítes.
- Binário vm-test/r55b-src/f1runner-host-r55b SHA aa894baf...
  (objs compartilhados + state/vulkan r55b + backend snapshot r56).
