# R47 Frente C — pkt60 inicial / drain-only / IRQ pump / wait fallback (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; experimento
isolado em `vm-test/r47c/` (cópia do diag-runner + wrapper + build.sh),
binário `vm-test/f1runner-host-r47c` SHA-256 3b823f94… (reusa objs
compartilhados — inclui mudanças r47 de outras frentes, ex.
F1_R47_STASH_FAST nos objs; A/B drain-only inicial foi no binário r46
74a5d875…). Rollback de tudo: env ausente/0 = comportamento r46.

## Contenção (fato, invalida "sem contenção")
Load no início de cada run: 0,83→1,41→0,74→10,46 (A/B) e
6,43/2,84/1,10/0,70/6,38/11,97/7,94 (variantes). Outras frentes
rodando/compilando em paralelo; cpu_pct dos runs 25–119%. Fases
divergem muito (seq75s 163–530). Marco WAIT normaliza trabalho, mas
pkt60 é tempo de sono do worker: produtor lento por contenção muda o
marco. Números abaixo são sinal, não prova limpa; critério -30% NÃO
atingido em nenhuma leitura defensável.

## A/B drain-only intercalado 75s (binário r46, marco pkt60 ms)
Marco = pkt60 no 1º dump após DIAG_TIMING_WAIT n=marco
(`vm-test/r47c-parse.py`, `run-r47c.sh`).
- base1: W4000=7335 W6000=8219 W8000=8518 seq379 swap70=314 frozen5
- drain1 (F1_R41_DRAIN_TRAILING=1): 5873/8210/8466 seq530 swap70=411
- base2: 8133/9325/9424 seq318 swap70=287
- drain2: 5439/6137/6425 seq325 swap70=300 (load inicial 10,46)
- Mediana W8000: base 8971 vs drain 7446 = **-17,0%**; W4000:
  7234 vs 5656 = -21,8%; W6000: 8772 vs 7174 = -18,2%.
- Critério -30% no marco: **não atingido** (r46 AB -26/-27%, r47
  drain-only -17/-22% sob contenção). Zero fault/plateau nos 4.
- Não promover F1_R41_DRAIN_TRAILING default ON nesta rodada.
  Referência limpa r46: marco W8000=11227/11392 (nodump90) — marco
  r47 menor nos dois lados confirma viés de contenção/fase.

## Variantes isoladas r47c (75s, 1 run cada salvo tt)
Env novos, todos default OFF/legado:
- `F1_R47_TRAILING_THREAD=1` (+DRAIN_TRAILING): thread dedicada
  CV+deadline p/ trailing, em vez de std::thread destacada por evento
  limitado. tt1: W4000=6184 W6000=6978 W8000=7041 seq293
  (vs mediana base -21,5% W8000; vs mediana drain -5,4%).
  tt2 sob load 11,97: plateau frozen35 + HOST_FENCE_TIMEOUT seq163
  (classe conhecida sob contenção; descartada, mas conta contra
  critério de segurança). Sinal fraco a favor, sem prova.
- `F1_R47_IRQ_PUMP_PRIO=1`: SCHED_FIFO prio10 no pump +
  fallback nice -10. Resultado VM: `fifo_rc=1 nice_rc=-1 errno=13`
  (EPERM nos dois — VM sem privilégio; Android app idem esperado).
  prio1 foi no-op: W6000=8593 seq267. **Prioridade host não é rota**
  sem privilégio; não promover.
- `F1_R47_IRQ_PUMP_CPU=3`: affinity host do pump (rc=0).
  cpu3: W4000=7928 W6000=9104 seq295, IRQ src0 wait_ms=5741/3600 —
  sem ganho vs base; pinar não resolve (wait do pump é fila/CV sob
  contenção geral, avg ~1,3–1,6ms vs pkt60 slept avg ~8ms).
- `F1_R47_WAIT_QUANTUM_MS` (default 25, clamp 1..250; 3 sites
  Nt/Ke single + multi): objeto sinaliza via CV, quantum só limita
  APC/checkpoint/wakeups. q5: W8000=8158 seq313 (-9% vs mediana base,
  1 run); q100: W8000=9211 seq325 (+2,7%). Sem sinal consistente;
  manter 25. Latência guest wait/HLE não é o quantizador do pkt60.
- Diag: `DRAIN_EVENT ... trailing=%llu` exato (r46a item 1) na cópia
  isolada; ex. tt1 trailing>=499 no último log throttled.

## Frame
dump75 drain+trailing-thread: 239 dumps, **pink_px=0 em todos**,
melhor latch239 nz=920279/921600 mean20,19,17
(`vm-test/r47c-dumptt/latch.239.ppm`). Run terminou rc139 guest fault
page0 (classe callback0 conhecida) aos 73,5s, seq232 — frame válido,
segurança não limpa sob contenção.

## Decisão / próximo
- Nada promovido; flags seguem OFF. Drain-trailing corta ~1/5 do
  pkt60 inicial (tempo até menu/vídeo), não o steady (pkt60 steady
  0,1–0,2s/30s r46) — não move rumo a 60 FPS.
- Promover só com janela realmente sem contenção (flock entre
  frentes no integrador) e -30% no marco W8000 + zero plateau;
  candidato a levar: DRAIN_TRAILING + TRAILING_THREAD juntos
  (spawn por evento é custo evitável mesmo sem ganho provado).
- IRQ pump: encerrar rota prioridade/affinity. Wait quantum: manter.
- Arquivos: `vm-test/r47c/{diag-runner-r47c.cpp,runner-host-r47c.cpp,
  build.sh}`, `vm-test/run-r47c.sh`, `vm-test/r47c-parse.py`,
  logs `vm-test/run-r47c-*.log`, resumos `vm-test/r47c-*.out`.
