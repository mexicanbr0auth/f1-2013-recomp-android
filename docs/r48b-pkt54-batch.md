# R48 Frente B — pkt54 ~8,5s/90 + batch maior sem drain (VM only, sem Drive/celular/APK)

Nada promovido, fonte compartilhada intocada. Diag isolado em
`vm-test/r48b/draw_integration-r48b.cpp` (patch `vm-test/r48b/r48b-diag.patch`,
binario `vm-test/r48b/f1runner-host-r48b` 86.963.624 B SHA-256
`5ecdaa1d0ea7e3445812950f817eed0473e62247eb9515e7ec72cca2b4380012`):
sub-motivos do flush async (`full` alvo / `full-resolve` / `full-latch` /
`full-evict` / `full-coalesce`, todos async sem drain, comportamento
identico), histograma de tamanho de batch, flush vazio, tempo
vkEnd+vkQueueSubmit do flush. Rollback = nao usar o binario isolado;
batch segue default 32 (`F1_BATCH_DRAWS` unset = 32, =32 rollback explicito).

## Disseccao pkt54 (DRAW_INDX, r47 def90c limpo)

pkt54 = 8454ms/90s, n=123956 (68,2us/pkt) = prepare + sink.
prepare_ms=3486 (163800 prepared; vertex 1302, texture 1786, state 266,
translate 201, const 67, hash 398, decode 683 — sub-timers sobrepostos),
record_ms=4203 (43200 sink draws, 6557 batches, 97us/draw gravado),
submit_wait=12ms (reuse 10 + drain 1: fence de batch nao e custo),
reap=57ms. Resolve sink (n~10800, resolve_ms=3457) esta dentro do pkt54
mas defer_wait=2257 + stash=2105 tambem sao contados via fetch-hook no
prepare e no pkt34 — nao somar. Steady t55-85: 580 draws/s, 66 batches/s,
batch medio 8,8, record 21,0ms/s, defer 48,6 completes/s a 383us,
stash 11,6ms/s. Ou seja: pkt54 e CPU de prepare+record do worker;
batch/submit_wait nao aparece (12ms/90s).

## Quem quebra o batch de 32 (b32a, histograma novo)

Total 30614 draws / 4992 batches (media 6,1; steady 8,6), distribuicao
bimodal: hist[1=2982 2-4=941 5-8=80 9-16=157 17-31=511 32=321] —
60% dos batches tem 1 draw, mediana 1. Sub-motivos (chamadas/draws/
vazias): alvo-32 = 321/10272/0 (6% dos batches, 34% dos draws);
resolve writeback = 4968/14236/1162 (3806 batches nao-vazios, media
3,7 draws — e o quebrador dominante); latch = 430/3456/3 (media 8,0);
evict-retire = 835/2648/398. Resolve sem writeback ja nao flusha
(r22); quem flusha e o resolve com writeback (defer, submit async da
copia separado = 2 submits por resolve: batch + copia).

## A/B batch maior (nodump90, mesmo binario, sem drain nos dois)

Contencao forte das outras frentes (load ate 11,6; cpu 28-99% vs 132%
no r47 limpo; b32b plateau frozen conhecido swap175, b32c crash guest
fault page=0 aos 56s — classes conhecidas, descartadas). Seq/steady
absolutos NAO decidem; sinal estrutural por draw decide:

| braco | seq | steady swap/s | batch steady | batch total | hist 33-64 | defer us/complete |
|---|---|---|---|---|---|---|
| b32a (32) | 430 | 1,27 | 8,6 | 6,1 | 0 | 534 |
| b64 | 331 | 1,03 | 9,0 | 6,1 | 240 | 595 |
| b128a | 311 | 1,27 | 8,5 | 5,6 | 183 | 867 |
| b128b | 319 | 1,10 | 8,1 | 5,7 | 203 | 682 |

Batch 64/128: alvo quase nunca atingido (tgt=1 e 0 chamadas), batches
33-64 (~200) so absorvem os antigos 32+17-31, media nao sobe
(resolve/latch quebram antes, media 3,7/8,0). Custo colateral na
direcao errada: defer_wait/complete sobe com batch maior (fence da
copia atras de batch maior; mesma licao do coalesce r45/r47),
submit_ms do flush (vkEnd+QueueSubmit, sob contencao) 1207ms/4992
batches no b32a e maior por batch nos bracos 64/128, scratch_max
28-34MB sem drain_scratch em nenhum braco, reuse_wait <=12ms.
Nenhum ganho mensuravel; teto segue llvmpipe+guest+prepare/record.

## Frame/pink

dump90 com batch=128 (pior braco): seq263, 263 dumps, pink_total=0,
melhor latch159 nz=921600/921600 mean116,45,70 pink0,
`vm-test/frame-r48b-b128-latch159.png`. Batch maior nao quebra frame.

## Recomendacao

NAO promover batch maior: manter 32 (rollback ja e o default).
Alavanca real nao e o alvo, e o resolve writeback quebrando a cada
~3,7 draws com submit de copia separado — mas coalesce no batch ja
foi medido r45/r47 (defer_wait explode sem completion thread).
Proximo estrutural: completion thread com mutex no stash (destrava
coalesce) ou coalesce seletivo so p/ resolve cujo dest nao e
amostrado nos proximos N draws. No G57/TBDR cada submit e flush de
tile: 66 batches/s + ~55 copias resolve/s steady e hipotese de custo
device, sem prova sem device. Diag r48b pode ser portado p/ fonte
compartilhada pelo integrador se quiser (so contadores sob
F1_DIAG_TIMING + nomes full-*; flush[full] vira other= no contador
legado, atencao ao parse).
Logs: `vm-test/run-r48b-*.log`, saidas `vm-test/r48b/*.out`,
scripts `vm-test/r48b/{ab.sh,run.sh,parse.py,build.py}`.
