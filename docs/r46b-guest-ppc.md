# r46b frente B — guest PPC profile + FPE/notify (VM only)

## Método
- Sampler SIGPROF/ITIMER_PROF LD_PRELOAD (`vm-test/r46b-prof.cpp`, 1ms CPU,
  RIP+tid+stack-scan, resolve offline `r46b-analyze.py`), nodump90 mesmo
  env r45int. Contenção: frentes A/C rodando em paralelo, quota ~1,5 core;
  shares % e contadores valem, swap/s absoluto não comparável ao r45
  (1,9 swap/s steady limpo).
- VIÉS MEDIDO: leaf futex 39-40% é artefato (SIGPROF pendente entregue no
  wake do futex); sys guest real = 2,6-3,1s/90s. Ranking CPU válido é
  /proc por thread + utime_d R24A_THREAD.

## Ranking steady (fix1, cpu_pct=115, swap338, seq372)
CPU processo 103,8s/90s = 307ms CPU/swap:
- llvmpipe 4 threads: 56,3s (167ms/swap) — teto VM, não guest.
- worker/backend: ~27s (81ms/swap; prepare 24,8us/draw r45).
- guest threads total: 14,2s (42ms/swap, 12% de 1 core wall):
  tid20 2,38s HLE1,00M; tid1 main 2,34s HLE1,19M; tid16 2,07s;
  tid12 1,29s; tid48 AK::EventManager 1,01s; tid17 0,85s HLE325k;
  tid46 0,75s HLE314k; tid27 0,50s HLE560k.
- HLE total 4,42M/90s = 49k/s. Guest PPC leaf só 3,4% dos samples;
  top sub_82B1A4A0 (fence poll tid1) 0,36%, sub_82EA0F90 (AK) 0,34%.
  Sem spin PPC quente: guest espera (wait/HLE), não computa.
  Distância 60 FPS NÃO é guest PPC na VM; é llvmpipe+worker+pkt60.

## Causa clara 1: SIGFPE storm (host VM x86)
- HOST_FPE_RECOVER 215-232k/90s baseline (~640/swap), 3,6% CPU steady.
- Causa: csr guest zerado; storeFromGuest setcsr(round) desmascara
  MXCSR (mask bits 7-12); KeEnableFpuExceptions limpava bits ARM
  8-12/15 (errado p/ x86). Handler remascarava, próximo store
  desmascarava. FP div0/overflow guest = SIGFPE cada.
- Fix (cópia isolada r46b): semear csr|=0x1f80 em guest_thread_enter +
  KeEnableFpuExceptions x86; ARM64 inalterado. Rollback
  F1_R46B_FPE_MASK=0.
- Resultado: FPE 215k->1 (fix1/fix2/dump90), guest sys 3,1->2,6s com
  mais swaps. Ganho swap/s NÃO provado (contenção/plateau: steady
  t55-86 fix1 1,71 vs rb1 0,81 com cpu 115 vs 77; fix2 plateau).
  Promover: sim p/ host VM (correção, zero risco device); device
  ARM não tinha o problema.

## Causa 2: notify_all herd (sem ganho medido)
- Event auto-reset/Semaphore/NotifyListener notify_all -> notify_one
  (x adjustment), manual só na transição. Rollback
  F1_R46B_NOTIFY_ONE=0. Futex share igual (39,2 vs 39,1, viés) e
  sys guest sem delta atribuível. Semântica = kernel real; manter
  atrás de env até A/B device/limpo, não vender como ganho.

## A/B nodump90 intercalado (mesmo binário r46b, env on/off)
- fix1: cpu115 seq372 swap338 FPE1 | rb1: cpu77 seq344 swap305 FPE215k
- rb2: cpu81 swap299 FPE232k | fix2: cpu65 seq411 swap334 FPE1 plateau t60+
- dump90 fix: pink_px=0 todos, latch247 nz909337/921600 mean100,62,21.

## Arquivos (isolado, fontes compartilhadas intocadas)
- vm-test/r46b/{diag-runner-r46b.cpp,runner-host-r46b.cpp,include/
  runtime-services.h,include/xbox-thread-runtime.h,build.sh,run.sh,
  f1runner-host-r46b sha838f7b0a}
- vm-test/r46b-prof.{cpp,so} r46b-analyze.py; logs run-r46b-*.log
- Promoção integrador: aplicar diffs em integration/runner/
  diag-runner-v197.cpp + extracted/ci-workspace/smoke/{runtime-
  services.h,xbox-thread-runtime.h} (headers vão p/ Android: notify
  afeta device, FPE é #ifdef x86_64).

## HLE_TOP (hletop2-90, t=85)
- RtlLeaveCS 1,516M + RtlEnterCS 1,515M (69% HLE), KeTlsGetValue
  772k (18%), wait_multi checkpoint 116k, NtWaitSingle 158k,
  XamInputGetState 27k, KeSetEvent 26k.
- Custo por CS: find (mutex global+map) + is_accessible (mutex arena)
  + sync 3x write_be32 (mutex arena) + checkpoint (clock/mutex).
- HLE_FAST (cache CS thread_local+geracao, sync direto, TLS sem
  mutex, checkpoint amostrado 1/256): guest 29 vs 30ms/swap = ruido;
  crash guest fault tid12 lr82b31738 em fast1 (63s), nao reproduziu
  sem ckpt nem ckpt-only. Default OFF opt-in
  F1_R46B_HLE_FAST=1 / F1_R46B_CKPT_FAST=1. Nao promover sem
  discriminar crash + A/B limpo. Guest total ~30ms/swap vs frame
  ~526ms: teto nao e guest.

## Próximo guest
- wait fallback 25ms x ~40 threads = 1,6k wakeups/s (latência, não
  CPU); poll fence tid1 sub_82B1A4A0; CS fast-path guest-side
  (wrapper titulo le owner/recursion) se device mostrar CS quente.
