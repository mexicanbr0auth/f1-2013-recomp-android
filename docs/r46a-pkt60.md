# R46 Frente A — pkt60 WAIT / flags r41 trailing (VM only, sem Drive/celular/APK)

Binário: `vm-test/f1runner-host` r45 integrado (86.935.544 B,
SHA-256 7d454180…; strings confirmam F1_R41_DRAIN_TRAILING/
F1_R41_FLUSH_TRAILING). Backend/vulkan intocados. Nenhum código
editado, nada promovido.

## pkt60 atual (logs r45int, nodump90 limpo)
- nodump90: pkt60=11.674ms seq492; nodump90b: 11.564ms seq497.
  Steady t55–85: pkt60 só +104/+215ms em 30s (swap+57, 1,9/s);
  pkt54 (DRAW_INDX_2) +4.975/+5.064ms no mesmo trecho.
  Ou seja: ~11,3–11,5s do pkt60 já acumularam até t45
  (boot/vídeo/loading); pkt60 NÃO é o teto steady do menu —
  o teto steady é draw/record/resolve/latch + guest/llvmpipe.
- WAIT slept=1401/1410, avg 8,33/8,20ms por WAIT dormindo.
- dump90 (com latch dump): pkt60=5.032ms — dump muda o pacing,
  não comparável ao nodump.

## A/B intercalado nodump90 (contenção forte das outras frentes)
Lote1 base/drain/flush/AB x2 (logs `run-r46a-*-contam.log`),
lote2 base/AB x3, lote3 base/AB x2 + AB dump90. Load pré-run
1,2–9,7; cpu_pct 28–95%. Fases divergem (rendered 4,2k–29,4k);
números absolutos têm variância grande — mediana e marcos de
fase (WAIT n=4000/8000) são o sinal.

pkt60 total ms (runs completos, excl. fault/plateau):
- base: 7407(fault47s) 8167 9090 8403 10660(plateau) 9902
  mediana dos completos ≈ 8747
- AB (drain+flush): 6160 6330 7111 5104 6617 7464
  mediana ≈ 6474 → **−26,0%** (lote2 isolado: −27,2%)
- Marco WAIT n=8000 pkt60: base mediana 8370, AB 6105 → −27,1%
- seq mediana: base 307, AB 341 (não cai; sobe, mas com
  contenção/fase divergente não é prova de ganho)
- Isolado lote1: drain1 pkt60 6285 seq331 / drain2 fault73s;
  flush1 fault38s / flush2 7993 seq287. Flush trailing só
  site=escape, 7–19 retries logados/run (r43: 6–10/75s) —
  exposição desprezível. Drain trailing: log throttled
  (n<20), total não contável; DRAIN_EVENT limited=209–797.
- Segurança: guest fault callback0/page0 em base1, flush1,
  drain2, base5 (classe pré-existente, também sem flag);
  base3 plateau frozen25 + SEG_RESTORE_FAIL/zero-end;
  **ab4 plateau frozen60 + HOST_FENCE_TIMEOUT seq159**.
  Frame AB dump90: 321 dumps, pink_px=0 em todos.

## Decisão: NÃO promover (flags seguem default OFF)
Critério era pkt60 −30% mediana + seq/swap sem cair >2% +
zero fault/plateau novo + pink0. Resultado: −26/−27%
(não atinge −30), plateau/fence-timeout num run AB, e
contenção impede atribuição limpa. Sinal consistente de que
drain-trailing corta ~1/4 do pkt60 da fase inicial, mas
pkt60 steady é ~0,1–0,2s/30s — promover não move o menu
rumo a 60; o ganho seria tempo até o menu, não FPS steady.
Rollback segue = flag ausente/0 (default atual).

## Próximas rodadas encadeadas (VM, nesta ordem)
1. Diag runner (só diag, sem rebuild compartilhado no meio de
   build alheio): logar total exato de R41_DRAIN_TRAILING/
   FLUSH_TRAILING na linha DRAIN_EVENT (hoje throttle esconde
   a exposição) + pkt60 por fase (pré/pós t45). Sem isso o
   A/B de trailing continua sem denominador.
2. Re-A/B drain-only (flush fora: exposição nula) em janela
   sem contenção (flock entre frentes ou load<1,5), critério
   −30% no marco WAIT n=8000; se passar sem plateau, promover
   só F1_R41_DRAIN_TRAILING default ON, rollback =0.
3. IRQ pump: IRQ_DIAG src0 wait_ms acumulado 3,3–9,8s/run,
   wait_max 47–2130ms, run_ms pequeno, depth_max=2 — fila
   serial do pump espera scheduling, não handler. Testar
   prioridade/affinity do pump (runner) em A/B; é o resíduo
   que quantiza o WAIT inicial além do rate-limit.
4. Steady rumo a 60 não é pkt60: pkt54 draw +5,0s/30s e
   latch/resolve (outras frentes) + guest PPC. Não gastar
   mais rodada em WAIT steady.

Arquivos: `vm-test/run-r46a.sh`, `vm-test/r46a-parse.py`,
logs `vm-test/run-r46a-*.log`, resumos `vm-test/r46a-ab*.out`.
