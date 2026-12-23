# R43 Frente C — A/B flags r41 (VM only, sem Drive/celular, sem push)

Build host: `vm-test/build-host-runner.sh` OK (3 TUs r41; binário
1cde3914…). Após fix attr (abaixo): dfe1a292… (inclui mudança
concorrente de outra frente em integration/src/draw_integration.cpp
02:01 UTC — comparar dentro de cada lote). 16 runs nodump75
intercalados (lote1 pré-fix, lote2 pós-fix) + 2 alldump90.
Janela steady t55–70, delta DIAG_TIMING entre snapshots R24A.
Contenção externa forte (load 0,7–6,2, cpu_pct 46–136%): ms/swap e
seq/s têm variância grande; µs/draw e hit-rates são o sinal.

## Bug corrigido (mínimo, renderer-draw/src/backend.cpp)

F1_R41_ATTR_CACHE hit=0 com admit=11910/75s: `overlay_clear()`
(INVALIDATE_STATE) limpava o cache entre a 2ª ocorrência (admissão)
e qualquer hit (shapes ciclando 59→0). Entrada é forma+fingerprint
de conteúdo, sem relação com overlay. Fix: não limpar attr_cache no
overlay_clear (rede = fingerprint amostrado + revalidação 64 hits +
evicção por resolve sobreposto, mesma classe do tex_cache).
Pós-fix: hit=30984 miss=193 admit=92 shapes=97 MB=2;
VERIFY: verify_ok=8581+26699, verify_mismatch=0, volatile=0.

## Números steady t55–70 (µs/draw; ms/swap; swap/s)

| braço | seq/75s | steady | prepare | attr | record | desc | submit_wait |
|---|---|---|---|---|---|---|---|
| base2 (l1) | 440 | 600ms 1,67 | 78,2 | 20,6 | 20,1 | 10,0 | 141,7 |
| attr pré-fix (l1) | 443 | 600ms 1,67 | 79,6 | 29,6 | 22,9 | 12,3 | 146,3 |
| attr pós-fix (l2) | 439 | 625ms 1,60 | 69,0 | 14,9 | 26,2 | 13,1 | 166,4 |
| all pré-fix (l1) | 375 | 833ms 1,20 | 109,5 | 43,4 | 16,4 | 3,6 | 239,4 |
| all pós-fix (l2) | 497 | 600ms 1,67 | 77,9 | 13,0 | 11,2 | 2,0 | 161,4 |
| base/drain/flush/desc (l2) | 293–316 | plateau/contenção, steady inválido | — | — | — | — | — |

Desc isolado nunca teve steady limpo (l1 crash callback0 35s;
l2 plateau frozen swap246→250 t30–70 + SEG_RESTORE_FAIL
snapshot-zero), mas hit-rate e desc µs são consistentes em
desc/all/alldump: hit 26392–102051, miss ~2–5% (bypass_ssbo
dominante), entries 66–243, inval 47–171, desc 2,0–3,6 µs/draw
vs 10,0–13,1 base (−70–85%), record 11,2–16,4 vs 20,1–22,9.

pkt60 final/seq (ms): base 22,3 (l1) / 26,6 (l2 contenção);
drain 19,0 / 23,1; flush 25,6 / 22,7; attr pós-fix 23,2;
all 14,1 / 16,0 (inclui corte CPU attr+desc, não prova trailing).
Exposição: flush trailing exato 6 e 10 retries/75s (desprezível);
drain trailing total não contável pelo log (throttle n<20 depois
1000; limitado por DRAIN_EVENT limited=432–794). Nenhum dos dois
atinge o critério r41 de pkt60 −30%.

Frame/pink: alldump90 pós-fix+VERIFY seq369 rendered96000,
último dump latch.369 mean_rgb=3,4,5 pink_px=0 (r40 dump:
4,4/5,2/5,4 pink0) — sem regressão visual/pink.
Faults: 3× guest fault lr=0x82b30c98 callback0 pré-existente
(base1, desc l1, alldump l1 — mesma classe r38/r40, também no
base sem flag); 1× SEG_RESTORE_FAIL snapshot-zero (desc l2,
guarda r39 funcionando); frozen_max=5 drain l1/desc l2 (plateau
conhecido). Nenhum fault novo atribuível às flags.

## Recomendação por flag

- F1_R41_ATTR_CACHE: PROMOVER (com o fix do overlay_clear).
  attr −28% isolado (20,6→14,9 µs/draw), −37% no all (13,0);
  prepare 78,2→69,0; verify_mismatch=0 em ~35k hits.
  Próximo corte: hit ainda copia float4[vc] (alloc+memcpy).
- F1_R41_DESC_CACHE: PROMOVER. desc −70–85% µs/draw, hit ~97%,
  UBO dinâmico com gate de alinhamento, frame/pink limpo.
- F1_R41_DRAIN_TRAILING: NÃO promover ainda (manter OFF).
  Sem −30% pkt60, exposição não mensurável pelo log atual;
  r42 mostra pkt60 steady só 5–10ms/swap (não é o teto).
  Se retestar: logar total trailing no fim.
- F1_R41_FLUSH_TRAILING: NÃO promover (manter OFF).
  6–10 retries/75s, efeito nulo mensurável.
- Combinado attr+desc: seq/75s 440→497 (+13% throughput total),
  steady VM segue 600ms/1,67 swap/s — teto é submit_wait
  llvmpipe (161 µs/draw), como r42 previu; o ganho é CPU do
  worker (prepare+record), que é o que importa no G57.

Defaults NÃO alterados nesta frente (decisão do integrador);
nenhum push, nenhum teste em celular/Drive.
Logs: vm-test/run-r40-r43c*.log/.out, r43c-ab.log, r43c-ab2.log.
