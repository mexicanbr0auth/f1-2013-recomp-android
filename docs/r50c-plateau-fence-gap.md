# r50 frente C — plateau fence-gap ~450 sem WAIT pending + guest wait

VM only. Sem Drive/celular/APK. Fontes compartilhadas NÃO alteradas;
candidato isolado em `vm-test/r50c/` (diag-runner-r50c.cpp +
runner-host-r50c.cpp + build.sh), binário
`vm-test/r50c/f1runner-host-r50c` 87.002.592 B
SHA-256 `9efde0c6…d6f02` (reusa vm-test/obj r49, só runner recompilado).
Rollback = flags ausentes/0 (comportamento r49).

## Causa (fato, logs c6/c8b/r47int-def90/r49a-off2/r49b-off2 + r50c)

Classe distinta do WAIT_UNSAT r49c: `PM4_WAIT_REG_MEM_PENDING=0`,
backlog=0, parser_active=0, pending_mirrors=0, fence congelado,
`next` subindo ~82-90 por ciclo de timeout do guest (10 s,
`HOST_FENCE_TIMEOUT ret=1`, swap +1/ciclo), gap final 444-570.

Onset é sempre `SEG_RESTORE seg+4` (closure r48c) ou restart:
segmento+listas restaurados, mas os IBs referenciados pelos pacotes
`0x81/0x8f` (elem DA80 `{hdr,w1}`: `hdr&0xffffff`=dwords, w1=gpu addr)
e `0x8e` já foram reusados pelo produtor. Replay submete IB de
geração mista (`PM4_IB_TRUNCATED/FRAMING_SKIPPED`, `FENCE_TAIL`
antigo, `FENCE_MONOTONIC_SKIP` logo após o restore) e o fence do
tail se perde: produtor espera fence nunca submetido.

Segundo fato, descoberto nesta rodada: snapshot pode ser de geração
velha (partial walk no enqueue não substitui snapshot maior; ex.
spin250: snapshot fence~195 restaurado com fence atual 10891,
segmento atual já com fence 10851 no dump). Replay de snapshot
stale é veneno mesmo com IB íntegro: com IB closure sem guard,
4/4 runs entraram em loop de replay (spin250 q2 468→1985,
skip_n=6024; spin2000b q2→1105 skip=2664; noguard1 q2→6251
skip=23298 frozen55s; noguard2 q2→1377 skip=3472 frozen45s).
IB closure sozinha PIORA (replay limpo do IB velho re-enfileira
via interrupt); guard é obrigatório junto.

## Correção candidata isolada (env-gated, OFF por padrão)

1. `F1_R50C_IB_CLOSURE=1`: snapshot no enqueue também do payload
   de cada IB `0x81/0x8f/0x8e`, recursivo via INDIRECT `0x3f/0x37`
   enquadrado (caps: IB ≤16384 dw, slot 16 KB→256 KB só com flag;
   típico refs=18-22, ib_chunks=22-26, ib_bytes≈34-38 KB,
   total≈35-38 KB, incomplete=0; segmento grande ib_bytes=71 KB).
   Restore reaplica segmento+listas+IBs da mesma geração.
2. `F1_R50C_STALE_GUARD=1`: `snap_fence_max` = maior fence
   EVENT_WRITE_SHD plausível no snapshot (scan só com flag);
   restore/restart veta nomeado `R50C_STALE_VETO` /
   `SEG_RESTORE_FAIL why=snapshot-stale-fence` se
   `cur_fence > snap_fence_max + 512`. Não inventa fence.

## Prova A/B nodump90 mesmo binário (contenção frentes A/B forte)

- Closure OFF (rollback): off1 plateau reproduzido (restore+restart,
  fence8619 frozen, HOST_FENCE_TIMEOUT x4, cpu41%); off2/off3 limpos;
  off4 crash guest conhecido 30 s. Plateau 1/3 completas.
- Closure ON sem guard: plateau replay 4/4 (acima). NÃO promover só.
- Closure+guard ON: guard1/3/4/5 + dump90guard sem plateau, sem
  restore/veto disparado (evento estocástico não ocorreu no braço;
  veto segue sem prova de campo, prova = causa + noguard 4/4).
  guard4 seq436 steady t55-85 1,83; guard5 seq451 steady 1,90;
  guard2 crash guest 30 s (classe conhecida, sem restore).
- Frame dump90guard: seq392, 392 dumps `pink_px=0` em todos,
  swap351 fence18425. Dump90 closure-only também pink0 (356 dumps).
- Custo/RSS: maxrss guard 1,59-1,72 GB sob contenção, sem sinal de
  regressão vs off (1,10-1,70 GB); slot típico +38 KB, teto 256 KB
  x slots vivos — conferir RSS device antes de promover.

## Guest wait latência

- Poll de fence do present (A4A0): throttle atual dorme 2000 µs a
  cada 256 polls sustentados ⇒ teto ~128k polls/s, latência de
  notar fence ≤2 ms (média ~1 ms). Medido: 10-14M polls/90 s.
- A/B `F1_FENCE_SPIN_SLEEP_US=250`: 35-39M polls/90 s (3x CPU do
  spin), sem ganho de seq/steady (spin250b steady 0,67 sob
  contenção; spin250 plateau stale). Não promover redução na VM;
  no device 2 ms = 12% do frame 60 FPS — reavaliar só com medição
  no aparelho, não por hipótese.
- Timeout do guest no plateau é 10 s/ciclo (HOST_FENCE_TIMEOUT);
  host não deve encurtar/inventar fence — prevenção é closure+guard.

## Promoção sugerida ao integrador

Aplicar IB closure + stale guard JUNTOS em
`integration/runner/diag-runner-v197.cpp`, default ON com rollbacks
`F1_R50C_IB_CLOSURE=0` / `F1_R50C_STALE_GUARD=0` (guard sem closure
não tem snap_fence_max de IB; closure sem guard é regressão provada).
Suítes + dump90 pink0 + A/B intercalado; campo confirma quando
`R50C_STALE_VETO` aparecer sem plateau, ou restore com
`ib_chunks>0` seguir sem freeze. Limite honesto: veto não disparou
em 5 runs guard; plateau sem restore (outra classe) não é fechado
por isto.
