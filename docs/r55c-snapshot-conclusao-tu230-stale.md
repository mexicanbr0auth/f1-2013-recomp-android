# r55 frente C — snapshot no sinal de conclusão TU230 + watcher (stale veto)

VM only. Sem Drive/celular/APK. Fontes compartilhadas NÃO alteradas
(diag-runner SHA-256 `5160821f…ac17`, TU230 override
`09dd85a1…fd53`, zero `R55C` nelas); candidato isolado em
`vm-test/r55c/` (diag-runner-r55c.cpp + ppc_recomp.230-r55c.cpp +
runner-host-r55c.cpp + patch.py + build.sh/run.sh/ab.sh), binário
`vm-test/r55c/f1runner-host-r55c` 87.147.976 B
SHA-256 `e433bba0e6d40bdbef67727cc407203e5a2f6a6a5b95ed5d05396b5d038aa2d6`
(reusa vm-test/obj compartilhado, só runner+TU230 recompilados).
Rollback = env ausente/0 (mesmo binário, OFF por padrão).

## Mapeamento TU230 (fato)

- Enqueue `sub_82B30F08` é callback de interrupção (lr
  `0x82b1d31c`, handler `sub_82B1D2E8` TU228, fn em device+11028+16,
  arg=seg em +20): snapshot no enqueue já é tarde quando o produtor
  reusou/limpou (partial hdr=0, r53c/r54c).
- Sinal de conclusão do segmento: `sub_82B30D98(state, queue, pkt)`
  — end marker real `*pkt==0xc0000000` decrementa contadores,
  sinaliza consumed (device+11664+108*cpu) p/ todas as filas,
  chama drain `sub_82B30BF0` e limpa state+0. É o ponto em que o
  produtor é liberado p/ reusar o segmento. Zero-end chama o mesmo
  D98 com pkt=state+92 (scratch 0xc0000000) — distinguível.

## Candidato (2 vias, env separadas)

- `F1_R55C_CONCL=1`: hook na entrada do D98 (TU230 isolado) só no
  end marker real (pkt dentro do segmento, seg=state+84), antes de
  consumed++/drain: `f1_segment_snapshot_concl` → prepare completo
  (closure r48c + IB r50c frescos) da geração recém-concluída.
- `F1_R55C_WATCH=1`: watcher thread (poll `F1_R55C_WATCH_US`,
  default 250 µs) dos 64 slots recentes: pré-checagem de completude
  (walk só de headers, mesma gramática, sem cópia) + fingerprint
  FNV chunk0 + attempt-cache (128); prepare só com walk completo e
  geração nova. É a 2ª opção do r54c (janela completo→limpo sem
  prepare parcial em massa).
- Ambas: só guardam `walk_complete` com closure/IB completos;
  parcial/incompleto/GEN_KEEP contam skip e não substituem snapshot
  bom. Origem no slot (`r55c_origin` 0=enqueue/1=watch/2=concl)
  logada em `R50C_STALE_VETO`/`SEG_RESTORE`; `R55C_STATS` a cada
  200 prepares. Veto r50c intacto.

## Resultado: captura provada nas 2 vias; veto NÃO reproduzido

Smoke45 both: `watch_store=27 concl_call=49 concl_store=49
partial_skip=0 incomplete_skip=0` (pré-checagem elimina o
partial≈changed do r54c: incomplete_walk fica no walk barato,
prepare parcial = 0 em todas as pernas).

A/B nodump90 mesmo binário, contenção forte das outras frentes
(seq 205–238 vs ~380–450 limpo; cpu 27–48%; load de largada <2,
contenção durante): absoluto NÃO comparável, sem ganho/perda
atribuível.

- off1 seq205 cpu27 rss956MB; watch1 seq210 cpu33;
  concl1 seq216 cpu31; both1 seq238 cpu48 rss1,15GB;
  off2 seq214 cpu31. frozen_s=0 em todas.
- watch1: poll=29.699 cand=559.527 clean=17.997
  unchanged=338.648 incomplete_walk=202.856 complete_new=26
  watch_store=26 attempt_skip=0. Poll efetivo ~330/s (250 µs
  nominal + custo do scan sob contenção).
- concl1: concl_call=109 concl_store=109 (100% das conclusões
  guardadas), prepare 400 vs 200 do off (dobra prepares).
- both1: watch_store=57 concl_store=164 complete_new=57
  attempt_skip=2 partial/incomplete/keep_skip=0.
- **Veto/restore/partial/zero-end = 0 em TODAS as pernas,
  inclusive off**: o evento-alvo (seg grande stale vetado) não
  reproduziu nesta janela/fase, então NÃO é prova de correção do
  stale veto — só de captura. `r55c_origin` em veto/restore segue
  sem exercício de campo.

## Custo (real, medir limpo antes de promover)

- Watcher: walk de headers por candidato/poll é o custo dominante
  (incomplete_walk 203k watch1, 1,11M both1/dump90; cand/poll
  19→48 conforme slots acumulam). Otimização óbvia se promover:
  incomplete-cache por hash chunk0 (pular walk se geração
  incompleta não mudou) e/ou poll adaptativo; no device (G57)
  thread extra + walk não é grátis.
- Concl: +1 prepare completo por conclusão (~109–164/90 s,
  closure+IB copy) no caminho do parser. Seq/cpu neutros sob esta
  contenção, sem prova limpa.

## Frame

dump90 both: seq188, 189 dumps **pink_total=0**, melhor latch107
nz921600/921600 mean17,15,17 (frame de menu conhecido).
frozen_s=16 transitório sob contenção, recuperou (swap251 no fim),
veto/restore/zero=0.

## Recomendação ao integrador

NÃO promover como correção provada do stale veto (evento não
reproduziu nem no off). Se promover algo: `F1_R55C_CONCL` é a via
barata/determinística (sinal real TU230, 100% store, sem thread) —
mas dobra prepares e o benefício (restore origin=2) não foi
exercido; watcher captura gerações que enqueue/concl não veem
(26–57/90 s) ao custo de thread+walk. Promoção defensável hoje:
só contadores `R55C_STATS` + campo `r55c_origin` (vigia), vias
OFF/opt-in, até uma janela com veto no off e `r55c_origin!=0`
(ou ausência dele) no on discriminar. Veto r50c NÃO remover.
