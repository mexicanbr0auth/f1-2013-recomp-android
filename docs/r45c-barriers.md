# R45 Frente C — barreiras latch/resolve/flush + pipe (VM only, sem Drive/celular)

## Entrega (tudo default OFF, rollback = nao setar)
Sem tocar `backend.cpp`. Arquivos: `renderer-draw/src/vulkan_backend.cpp`,
`renderer-draw/include/xenos_draw/vulkan_backend.h`,
`integration/src/draw_integration.cpp`,
`integration/include/f1_draw_integration.h`.
Binario isolado `vm-test/r45c-barriers/f1runner-host-r45c`
86.901.984 B SHA-256
`f4056d02e5570a070f81379dfe7074ac8031c7b5c25398c2fb4699083d3ae7e6`
(objs `vm-test/obj` correntes + vulkan_backend/draw_integration/
runner-host desta frente — runner recompilado porque o layout de
`DrawIntegration` mudou no header; absolutos nao comparaveis fora
deste lote, A/B dentro do mesmo binario).

1. `F1_R45_PIPE_NOBARRIER=1` (so com `F1_R43_RECORD_PIPE=1`):
   - SSBO lazy: snapshot guest na worker no enqueue (endian aplicado,
     dedup por fonte, teto `F1_R45_LAZY_SNAP_KB` default 4096) em vez
     de inline+close+drain; falha de leitura cai no inline legado.
   - `set_active_scratch_slot` sem drain (worker_slot; thread de
     record poe `active_slot=job.slot`), `reset_scratch_slot` vira
     job FIFO kResetSlot (reap+reset na thread de record),
     `scratch_used_bytes` le cursor atomico por slot,
     `create_host_mrt/rt` sem drain. Destroy/alias-query/flush_scratch
     continuam drenando. Diag novo: atribuicao `drains_by=...`,
     `lazy_snap=n/MB/ms`, `copy_jobs/reset_jobs`.
2. `F1_R45_RESOLVE_COALESCE=1` (exige defer async+stash): copia do
   resolve com writeback gravada no batch aberto via novo
   `record_resolve_copy` (job FIFO kCopy com pipe, inline sem pipe,
   barriers attachment<->transfer), p/ anel de readbacks
   (`F1_R45_RESOLVE_RING` default 12, 2..32). Sem flush/submit
   separado por resolve. Completion diferida: oportunista por draw
   quando a fence do slot sinaliza, oldest no wrap do anel, forcada
   em latch/dump/evict/shutdown e no hook de fetch (so ate o
   pendente sobreposto). Fila de pendentes substitui o 1-deep;
   legado (flag OFF) identico, inclusive completion nos pontos de
   sempre (try_complete so age em pendente de anel).

## A/B nodump90 intercalado (13 runs; contencao/plateau fortes)
Load inicial 0,56-6,64 (outras frentes), plateau guest swap~270-300
em base90b/base90c(crash callback0 conhecido lr=0x82b30c98 aos 33s)/
nb90b, crash igual no dumpr45 aos 37s. Seq absoluto nao decide;
sinal = drains/attempt, batch medio, steady swap t55-85 quando o
menu e atingido, custos por draw.

| braco | seq | steady swap/s | batch medio | drains/attempt | drain us/attempt | inline_lazy | observacao |
|---|---|---|---|---|---|---|---|
| base90 | 318 | 0,97 | 5,7 | — | — | — | load 5,15 |
| pipe90 (r43) | 309 | 0,83 | 5,5 | 0,182 | 376 | 1535/21000 | drains_by endopen:3286 inline:524 create:4 |
| nb90 (pipe+nobarrier) | 469 | 1,83 | 6,8 | 0,145 | 81 | 0 | lazy_snap 1969/2819MB/708ms |
| nbcap90 (lazy cap 256KB) | 488 | 1,80 | 6,6 | 0,167 | 82 | 1953/42000 | inline volta, seq nao cai |
| r45b90 (nb+coalesce) | 446 | 1,83 | 9,0 | 0,110 | 62 | 0 | flush_ms resolve 0; defer_wait 28,1s |
| r45c90 (nb+coalesce) | 443 | 1,80 | 8,8 | 0,112 | 96 | 0 | defer_wait 28,0s; load 0,56 |
| coal90 (coalesce sem pipe) | 292 | plateau | 6,8 | — | — | — | prepare 269us/draw, defer_wait 19,4s |
| dumpbase90 | 396 | 1,73 | 6,5 | — | — | — | frame/pink abaixo |

- Barreiras cairam de verdade: drains so `endopen` nos bracos nb/full
  (setactive/reset/scratch/create/inline = 0), drain 376 -> 62-96
  us/attempt, batch 5,5 -> 6,8 (nb) -> 8,8-9,0 (coalesce), segmento
  medio pipe 4,4 -> ~6,8 (nb) -> ~8,8 draws (full). Errors=0,
  slot_mismatch=0, segments=executed (exceto 6 em voo no kill) em
  todos os runs pipe.
- Mas o steady do menu nao sobe: 1,73-1,83 swap/s em todos os bracos
  que atingem o menu (teto llvmpipe/submit_wait, como r42/r43). O
  ganho e CPU da worker: sink record nb 29,7 vs full 34,7 us/draw;
  prepare nb 36,1 us/draw.
- Coalesce troca flush por espera de fence: flush_ms do resolve
  4546 (pipe90) -> 0, mas defer_wait 3,2s -> 28,0-28,1s e prepare
  36 -> 165-166 us/draw (hook de fetch completa pendente dentro do
  prepare; copia no batch de ~9-32 draws + 4 slots async = fence
  longe). try_complete resgata so ~430/5650. Sem thread de completion
  (ResolveStash nao tem mutex; backend.cpp fora do escopo) o coalesce
  nao paga na VM. No G57 a fence e mais barata que llvmpipe, mas isso
  e hipotese sem device.
- Lazy snapshot: 2,8GB/708-838ms por 90s (17-20us/attempt de worker)
  elimina 1535 barreiras inline; cap 256KB devolve inline e nao
  piora seq/steady neste lote — cap baixo e o ajuste seguro se o
  pipe um dia ligar.
- Latch segue barreira por swap (complete-all + flush + fence da
  copia; latch_ms ~4,5-5,5s/90s em todos os bracos). Async latch
  exigiria double-buffer do present + publicacao pos-fence: nao
  feito, fica como proxima frente se latch virar o teto.

## Frame/pink (dump90 par)
base: seq396, melhor latch.235 mean_rgb=173,129,126 nz=920192
pink=0; ultimo latch.396 mean=2,3,3 pink=0. r45 full: crash
callback0 conhecido aos 37s, melhor latch.219 mean=38,38,37
nz=921600/921600 pink=0; ultimo latch.273 mean=1,1,1 pink=0.
Frame cheio e pink=0 nos dois (mean difere por fase video/menu,
gamma escuro conhecido). Frames salvos em
`vm-test/r45c-barriers/frame-{base-latch235,r45-latch219}.ppm`.

## Recomendacao
NAO promover o pipe (nem nobarrier/coalesce): manter
`F1_R43_RECORD_PIPE`, `F1_R45_PIPE_NOBARRIER` e
`F1_R45_RESOLVE_COALESCE` default OFF. O mecanismo de barreiras
funciona e esta medido (drains/attempt -39%, drain us/attempt -74 a
-84%, batch +60%), mas steady VM nao sobe (teto llvmpipe) e o
coalesce move a espera p/ fence/prepare. Promover exige device
(G57: fence/record relativos diferentes) ou thread de completion
com mutex no stash + A/B sem contencao atingindo steady com
prepare+record da worker caindo >=5us/draw e zero crash novo.
Logs/scripts: `vm-test/r45c-barriers/run-*.log`, `out-*.txt`,
`ab1.sh`/`ab2.sh`/`ab3.sh`, `parse.py`, `build-r45c.py`.
