# R45 frente B — textura prepare/record: cap de entradas do cache VK (VM only)

Data: 2026-12-23 madrugada. Sem Drive/celular. Arquivo tocado:
`renderer-draw/src/vulkan_backend.cpp` (só cache de textura/censo).
`backend.cpp` (vertex) e `draw_integration.cpp` (barreiras) intocados.
Build isolado `vm-test/r45b-tex/f1runner-host-r45b` SHA-256
`8f71c96466ba3b7a4d427a67c466453d404a0ee3c0cdde5ecf113cf5e7d94a55`
(objs copiados + TU própria; `vm-test/f1runner-host` compartilhado
intocado). Nota: outra frente editou `vulkan_backend.cpp` em paralelo
(hunks pipe/record ~03:06, posteriores ao meu build 03:02); meus hunks
R45 conferidos intactos na árvore.

## Causa (censo novo R45_TEX_CENSUS, por caminho do tex_ms)

Prepare textura já não é o gargalo: hash_ms 219–269, decode_ms
857–1231 (one-off das ~108 distintas), TEX_CACHE backend miss=108–109
hit=36–54k, inval=0 (inval_skipped ~3k stash mode2), memo volatile=1.
Hash/fingerprint/decode/invalidação estão resolvidos desde r36/r44.

O gargalo era admissão/cap do cache VkImage no record: cap fixo de
**64 entradas** com working set de ~108 conteúdos/109–113 chaves.
Cache travava em 64 entradas/76–77MB (teto de bytes 128MB nunca
atingido), admit/evict congelavam (96/32–35) porque todas as entradas
tinham uso há <1024 draws (guarda de idade) e `tex_cache_make_room`
retornava false p/ sempre. Resultado (base64a90, census total=72k
fetches): **byp_room=5.192 uploads repetidos de só 23 chaves
distintas, 6.102MB re-upados, 9.799ms = 96% do tex_ms**;
room_fail_e=5.192, room_fail_b=0. Demais caminhos pequenos:
stash_up 2.387/2.764MB/238ms, admit 99/141MB/235ms,
byp_first 116/173MB/180ms, vk_hit 51.312/23ms, nokey=0, alias=0.

## Correção

- Cap de entradas 64 → **192 default** (`F1_R45_VK_TEX_ENTRIES=64` =
  rollback legado exato), teto de bytes **inalterado 128MB**
  (`F1_R45_VK_TEX_MB` ajusta; default 128). Memória device admitida
  não passa do teto já existente; uso real sobe 76→~124–127MB.
- `F1_R45_TEX_ADMIT1=1` (default OFF): admite na 1ª aparição se couber
  sem evictar. Estrutural OK (byp_first 113→7, some o upload duplo
  first+admit ~165MB/~300ms por 90s), mas ganho pequeno e risco de
  frame de vídeo YUV poluindo o cache — não promover sem device.
- Censo permanente `R45_TEX_CENSUS` a cada 6000 fetches (F1_DIAG_TIMING):
  n/MB/ms por caminho (alias/stash_up/stash_reuse/vk_hit/admit/
  byp_first/byp_room/nokey), repeat, distintas, motivo do room-fail,
  waits de eviction, caps.

## A/B nodump90 intercalado (mesmo binário, env alterna)

Contenção externa forte nas runs finais (load até 6,24, cpu_pct
65–100%) e variância de fase conhecida: seq/steady NÃO discriminados
(base64a seq472/steady1,57 foi a melhor apesar do tex; teto é
guest/llvmpipe/sync). Sinal limpo = custo por draw.

| run | seq | tex µs/draw | record µs/draw | byp_room | entries/cacheMB |
|---|---|---|---|---|---|
| base64a90 | 472 | 282 (10.161ms/36k) | 376 | 5.192/6.102MB/9.799ms | 64/76 |
| e192a90 | 443 | **35** (1.044ms/30k) | **173** | **0** | 93/127 evict17 waits5 |
| base64b90 | 353 | 431 (10.335ms/24k) | 640 | 5.318/3.951MB/9.929ms | 64/77 |
| e192b90 | 356 | **36** (870ms/24k) | **185** | **0** | 93/127 evict17 waits5 |
| e192mb192b90 | 316* | 185* | 623* | 0 | 109/153 evict0 waits0 |
| admit1-90 | 327* | 40* | 261* | 0 | 93/127 evict20 |

*contenção severa (admit 2.697ms vs 374ms limpo); só estrutura vale:
working set real = 109 entradas/153MB est.; MB=192 zera evict/waits
mas custa +64MB device p/ eliminar 5 waitIdle/90s — manter 128.

tex_ms/draw cai **8–12×**, record/draw cai ~200–455µs na fase
loading/transição. byp_room=0 em todas as runs 192.

## Frame/pink (dump90b, default 192/128)

seq335 rendered24.000, tex 35µs/draw, pink_px=0 em todos os latch.
Frame cheio latch.218 mean_rgb=112,97,86 nz=921.510/921.600 pink0
(`vm-test/frame-r45b-best.png`); latch.336 mean=4,5,5 nz=90.079
(menu escuro gamma conhecido, `vm-test/frame-r45b-latch336.png`).
Crash guest callback0 `lr=0x82b30c98` pós-SEG_RESTORE em 2/8 runs
(mb192 1ª e dump90 1ª) — classe pré-existente r38/r40/r43, census de
textura limpo nas duas; não atribuível a esta frente.

## Recomendação / limites

- Promover entries=192 (já default; rollback `F1_R45_VK_TEX_ENTRIES=64`).
  MB=128 e ADMIT1=OFF mantidos.
- Custo: +~50MB device-local realmente usados (76→127MB) sobre os
  189MB do cache decodificado CPU — conferir RSS no G57 quando liberar.
- Variantes view/sampler não multiplicam entradas (108 conteúdos vs
  109–113 chaves): compartilhar imagem entre variantes não vale agora.
- Próximo em textura: ADMIT1 e MB=192 só com medida no device;
  stash_up ~2GB/90s de memcpy é barato na VM (115–238ms) e trivial
  em banda (~22MB/s), não atacar.
- Pace/60FPS não provado aqui: ganho é CPU do worker (record), que é
  onde o G57 paga; seq VM segue teto guest/llvmpipe.

Logs: `vm-test/run-r45b-*.log`, script `vm-test/r45b-tex/run-r45b.sh`,
build `vm-test/r45b-tex/build-r45b.sh`, summarize
`vm-test/r45b-tex/summarize.py`, orig `vm-test/r45b-tex/vulkan_backend.cpp.orig`.
