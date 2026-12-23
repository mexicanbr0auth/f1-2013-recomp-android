# Rodada48 frente A — censo put morto + rbflag (memcpy) + lazy-put

VM only, sem Drive/celular/APK. Trabalho isolado em `vm-test/r48a/`
(copias + patches `.patch` contra as fontes compartilhadas; nada
aplicado nas fontes compartilhadas). Binario isolado
`vm-test/r48a/f1runner-host-r48a` SHA-256
`107fb31fd0ce58d7f9c6492366d990d7fd7c3ee9a1d90df77ee79e940f82423f`
(backend/vulkan_backend/draw_integration recompilados com headers
r48a; resto dos objs compartilhados).

## Censo put morto (instrumentacao no ResolveStash, F1_DIAG_TIMING)

Pending rects por entrada desde o ultimo consumo (hit/sync/
mismatch-decode); `R48_STASH_CENSUS` a cada 2000 puts. Sem lazy,
put=2000 mesma fase, 3 runs + cand3 put=4000:

- dead_overwrite = 80,7–84,8% do put_px (sobrescrito por resolve
  novo no mesmo dest/rect antes de qualquer consumo);
  dead_put_full ~1.350/2.000 puts identicos mortos.
- full-rect = 98–100% do put_px; identity = 31–32% do put_px;
  consumed_hit = 14,7–19,0%; dead_drop ~0,07%; overflow=0.
- Conclusao: lazy/zero-copy e o corte estrutural (put morto ~5/6
  da banda de ~2,45MB/put r47).

## rbflag: put sem troca R/B (default ON, rollback F1_R48_STASH_RBFLAG=0)

Decoded guarda bytes na ordem do readback + flag `rb_swapped`
quando difere da ordem decodificada legada (68% dos px). Upload
Vulkan usa imagem `B8G8R8A8_UNORM` (componente R = byte2; recreate
se formato muda; fallback legado idem); `sync_entry` troca
byte0/byte2 da palavra. Put vira memcpy sempre.

- Microbench 1280x720 (vm-test/r48a/stash-bench, pares alternados):
  rbflag 392/602/377 us/put vs rollback 2342/2374/2001 (checksum
  identico, first4 confirma ordem trocada).
- VM copy/2000 puts mesma fase: rollback 1329ms vs cand 785/1008ms
  (contencao r48b/c, load 3–11; seq/steady nao discriminam).
- resolve_stash_test PASS rbflag on/off e F1_R47_STASH_FAST=0
  (equivalencia modulo rb_swapped + sync==pack + censo).
- dump90 cand: 262 dumps pink_px=0 todos.
- Risco device: BGRA8 sampled+transfer_dst e formato mandatorio
  Vulkan 1.1, mas conferir no G57/FlareVK antes de promover.

## Lazy-put (F1_R48_LAZY_PUT=1, default OFF; anel F1_R48_LAZY_RING=16)

Cada resolve diferido copia p/ readback proprio do anel (fence
propria); put so sob demanda real (hook fetch/sync/invalidate de
outro dest, anel cheio=oldest forcado, shutdown). Resolve novo no
mesmo dest com rect sobreposto descarta o pendente morto sem
fence-wait/put/map (entrada do anel reusa apos fence sinalizar).
Dois gates que matavam o lazy, medidos drop=0 antes do fix:
(1) complete_pending(all) em latch/dump/aux-evict/readback forcava
put — lazy pula (nao leem stash/readback; copia ja submetida);
(2) prepare de todo resolve chamava invalidate_overlap -> hook
completava o pendente do mesmo dest — hook ganhou kind
(1=invalidate; mesmo dest nao completa, sink decide drop por rect;
fetch posterior completa se o resolve nao vier).

- lazy1/lazy2/dump90lazy nodump/dump90: lazy_drop=1794/2244/1828,
  drop_px=1,47/1,88/1,50B, forced=123 (anel), stash_n=2823/2628/
  2817 p/ resolve_n=8400, stash_ms=275/259/289,
  defer_wait_ms=3/2/2 (cand sem lazy: stash_ms=670–1206,
  defer_wait=2401–5764; rollback stash_ms=1274–2018 — fases/load
  diferentes, numero valido e drop+wait~0+stash_n).
- seq/rendered: lazy 346/31800 e 465/29400, cand3 457/38400,
  rb3 plateau 254/7200, rb1 crash boot lr=0x82bbf354 (classe
  conhecida), lazy3 crash lr=0x82b30c98 callback0 (classe
  conhecida r38/r40). Contencao+plateau: seq/steady NAO provam
  ganho; integrador precisa ABBA limpo sem contencao.
- dump90lazy: 359 dumps pink_px=0 todos, melhor latch.224
  nz=921600/921600 (vm-test/frame-r48a-lazy-latch224.png, cores
  corretas).
- Memoria: anel ate 16 readbacks host-visible (<=~59MB se todos
  1280x720; entradas crescem sob demanda) — conferir RSS device.
- Restante zero-copy: put consumido (~15–19%) ainda copia
  readback->stash + staging->imagem; adotar o buffer do anel como
  fonte do vkCmdCopyBufferToImage eliminaria as duas copias CPU.

## Decisao / proximo (integrador)

Aplicar patches r48a (xenos_draw.h, backend.cpp,
vulkan_backend.cpp, draw_integration.cpp, f1_draw_integration.h,
resolve_stash_test.cpp), suites completas, ABBA limpo lazy on/off
mesmo binario; promover rbflag default ON ja no codigo e lazy
default ON se seq/steady nao piorar e RSS/BGRA conferidos no
device quando liberar. Rollbacks: F1_R48_STASH_RBFLAG=0,
F1_R48_LAZY_PUT=0 (default atual).
