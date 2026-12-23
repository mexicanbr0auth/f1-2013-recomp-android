# Rodada49 frente A — resolve coalesce seletivo (dest nao amostrado)

VM only, sem Drive/celular/APK. Isolado em `vm-test/r49a/` (copia +
`draw_integration.cpp.patch` contra a fonte compartilhada, intocada;
sem mudar layout de header — estado file-static). Binario final
`vm-test/r49a/f1runner-host-r49a` 86.990.840 B SHA-256
`5616f935acc2753d76e3afaeed8a86873e7751761804ae1f652de63dd7cf30d6`
(so `integration-draw_integration.o` substituido; resto `vm-test/obj`
r48). Default OFF; rollback = `F1_R49_COALESCE_SEL=0`.

## Mecanismo

Historico por dest (hook do stash kind0 = fetch; resolve writeback):
desfecho dead (resolve novo sobreposto antes de fetch) vs sampled
(gap em draws). Coalesce no batch aberto (copia `record_resolve_copy`
r45, sem flush/submit separado) SO se dest nunca amostrado apos
resolve (`dead>=2, sampled==0`) ou gap sempre >24 draws, e so apos
warmup de 600 resolves (`F1_R49_SEL_WARMUP`). Pendente coalescido
ganha semantica lazy r48 (`pr.lazy=true, slot>=0`): drop do morto no
resolve seguinte mesmo dest/rect, keep em latch/dump/aux-evict,
completion so no fetch sobreposto/anel cheio/shutdown/readback.
Anel compartilhado com o lazy (16); entrada coalescida descartada so
reusa apos submit+fence do slot do batch (fence propria da entrada e
do uso lazy antigo — reap novo em `reap_dropped_ring` + carimbo no
`flush_batch`). Dest amostrado cedo segue lazy r48 (flush+submit
separado, GPU comeca ja). Censo `F1_R49_CENSUS=1` nos dois bracos
(would-be + `R49_SEL` a cada 600 resolves, split wait_coal/lazy).

Variantes medidas e rejeitadas: `F1_R49_SEL_MODE=0`
(dead>=sampled, smoke35: would 88%, coalesced 975, sampled_early 147,
defer_wait 2.191ms) — frouxo demais, volta a licao r45. Sem warmup:
defer_wait 246-943ms todo nos primeiros 600 resolves (boot), steady
flat depois; com warmup 600: defer_wait total 3ms/90s.

## Completion thread / mutex no stash: nao feito, com motivo

Put consumido = stash_ms 254ms/90s (warmon) e o decoded e mutado
in-place enquanto o record copia p/ staging; mutex teria que cobrir
lookup+copia do record, contencao na worker pelo mesmo custo, sem
copy-on-write no stash. Com o seletivo, `wait_coal_ms=0` e
defer_wait=3ms (= rollback): nao ha espera p/ thread esconder.
Thread so pagaria p/ coalesce total (r45) ou put zero-copy (r48a).

## A/B (mesmo binario por par; contencao das frentes B/C declarada)

ABBA nodump90 pre-warmup sob contencao forte (load ate 15 entre runs;
seq/steady NAO decidem): off seq296/286, on309/325; batches/draw
0,206/0,211 vs 0,146/0,138 (-30%); defer_wait off1/0 vs on322/943ms
(tudo no boot, acima). off2 plateau steady0 (classe conhecida).

Par limpo pos-warmup nodump90 (cpu 129% nos dois, load ~1,4-2,4):

| braco | seq | steady55-85 | batches | sub res | submit_ms | flush_ms | resolve_ms | defer_wait | coalesced |
|---|---|---|---|---|---|---|---|---|---|
| on | 464 | 1,867 | 5.448 | 4.826 | 124 | 82 | 198 | 3 | 1.202 |
| off (rollback) | 483 | 2,000 | 6.699 | 6.243 | 240 | 162 | 325 | 3 | 0 |

Estrutural: batches -19% (-15%/draw), submits de resolve -23%,
submit_ms/flush/resolve_ms ~-50%, stash 254 vs 295ms, lazy_drop
2.285 vs 2.335, coal_dead 1.545, coal_sampled_early 3/1.202,
wait_coal=0. Seq/steady -4/-6,7% num par so = variancia/fase ou teto
llvmpipe; NAO prova ganho nem perda de steady na VM. No G57/TBDR,
-1.250 submits/90s steady e hipotese de custo device sem prova.

## Frame/pink (dump90 on vs rollback, pre-warmup)

on: seq304, 305 dumps, pink_total=0, melhor latch147
nz921600/921600 mean17,15,17 pink0. off: seq387, 388 dumps,
pink_total=0, melhor latch132 nz921600/921600 mean17,15,17 pink0.
PNGs byte-identicos (SHA-256 `0b4b2f9c...743c4290` nos dois):
`vm-test/frame-r49a-dump90on-latch147.png` =
`vm-test/frame-r49a-dump90off-latch132.png` (frame escuro da fase,
equivalencia on/off; nao e prova de menu).

## Decisao / proximo (integrador)

Candidato isolado default OFF, NAO promover ainda: aplicar o patch
nas fontes compartilhadas, suites completas e ABBA limpo pos-warmup
(>=2 pares, load<2) — promover default ON so se steady nao piorar e
batches/submit cairem como no par limpo; device quando liberar mede
o submit TBDR. Rollback `F1_R49_COALESCE_SEL=0` (censo idem nos dois
bracos). Risco residual: fetch com base != dest (overlap) nao entra
no historico (mispredict = completion forcada correta, so espera;
medido sampled_early 3/1.202); flush com submit falho deixa entrada
descartada coalescida sem reap (fault path raro, anel encolhe).
Logs/scripts: `vm-test/r49a/{ab,dump}.out`, `vm-test/run-r49a-*.log`,
`vm-test/r49a/{build,parse}.py`, `vm-test/r49a/run.sh`.
