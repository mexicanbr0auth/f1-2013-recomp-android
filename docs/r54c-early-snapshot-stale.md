# r54 frente C — snapshot antes da limpeza do produtor/submissão (stale veto)

VM only. Sem Drive/celular/APK. Fontes compartilhadas NÃO alteradas
(diag-runner compartilhado SHA-256 `95104485…f36` inalterado);
candidato isolado em `vm-test/r54c/` (diag-runner-r54c.cpp +
runner-host-r54c.cpp + build.sh + run.sh), binário v2
`vm-test/r54c/f1runner-host-r54c` 87.121.440 B
SHA-256 `c4d9379ace47767a52927374e7a4b7095f1143812dce1b32c9779d65eb762934`
(reusa vm-test/obj r53int, só runner recompilado).
Rollback = `F1_R54C_EARLY_SNAP` ausente/0 (mesmo binário, OFF por padrão).

## Candidato

`F1_R54C_EARLY_SNAP=1`: scan dos slots de segmento conhecidos
(cap 64 mais recentes, throttle 2 ms entre scans) em gatilhos
host-side ANTES de liberar o produtor:

- v1: flush do fence pendente (antes do `write_be32` que publica)
  e `VdSwap` (antes do present guest);
- v2 (+doorbell): escrita CP_RB_WPTR (reg 0x1C5 em
  `ppc_mm_store_u32`) antes de `write_mmio` — ponto de submissão.

Scan barato: fingerprint FNV-1a do chunk0 (segmento próprio)
guardado no store vs hash atual; só segmento com `hdr(seg+4)!=0`
e chunk0 mudado chama o prepare completo. Em modo early o prepare
só guarda `walk_complete` com closure/IB completos (mid-write/
parcial/incompleto contam `partial_skip`/`incomplete_skip` e não
substituem snapshot bom). Origem da geração no slot
(`r54c_early`) logada em `SEG_RESTORE`/`R50C_STALE_VETO`.
Contadores `R54C_STATS` (scan/throttled/cand/unchanged/changed/
clean/early_store/partial_skip/incomplete_skip/partial_hdr0 +
retornos cedo do prepare ret_early/ret_device/ret_cap/ret_noslot,
pedido do r53c) junto do `R53C_STATS` a cada 200 prepares.

## Resultado: captura early real, mas NÃO fecha o stale veto (fato)

- Early store dispara com gerações reais e fence avançando:
  smoke45 v1 `early_store=49` (fence 547→1575+), on1 `33`,
  on3 v2 `34`, dump2 v2 `33` por 90 s. Mecanismo funciona.
- **Veto não fechado**: on1 (v1) teve 2 eventos completos —
  `SEG_SNAP_PARTIAL seg=0xdcd0fa00 pkt=seg+8 hdr=0` →
  `R50C_STALE_VETO snap_fence_max=5501 cur=7365 ib_chunks=88
  r53c_seq=2 r54c_early=0` ×2 + zero-end + HOST_FENCE_TIMEOUT;
  idem `seg=0xdcdb1f80 snap=5911 cur=7809 ib_chunks=88
  r54c_early=0`. São segmentos grandes (ib88 vs típico 22–26)
  cuja geração perdida nunca foi early-stored; run seguiu
  (seq296, frozen=0 no fim), veto r50c fez o papel dele.
- Por quê: nos gatilhos, segmento mudado está quase sempre
  mid-write — `partial_skip` ≈ `changed` em todas as pernas on
  (on1 13708/13742, on3 v2 28187/28222, dump2 9428/9462).
  Doorbell v2 aumentou scans (2370 vs 1573/90 s) sem aumentar
  early_store (34 vs 33): a janela completo→limpo do segmento
  grande não coincide com flush/vdswap/doorbell, ou é mais curta
  que o throttle/intervalo entre gatilhos sob contenção.
- Retornos cedo do prepare = 0 em todas as pernas on
  (ret_early/ret_device/ret_cap/ret_noslot=0): a geração não se
  perde em retorno cedo; perde-se em partial hdr=0 no enqueue
  (2 linhas `SEG_SNAP_PARTIAL` no on1, 0 nas outras pernas).
  Fecha a pergunta aberta do r53c nesse ponto.
- `incomplete_skip=0` sempre; `keep=0` (GEN_KEEP segue refutado).

## A/B nodump90 mesmo binário (contenção forte frentes A/B)

ABBA v1 off/on/on/off + dump90, depois v2 on3 + dump2
(on2 descartada: crash guest rc139 aos 6,5 s seq0, lr=0x82bbf354,
sem restore/veto/R54C — classe early-stack conhecida, não
atribuível ao candidato). Load de largada <2, mas cpu 33–50%
(contenção durante as pernas): seq absoluto NÃO comparável,
sem ganho/perda atribuível.

- off1 seq313 cpu50% rss1,69 GB; on1 seq296 cpu44% rss1,45 GB
  (veto×4/2 eventos, recuperou); off2 seq280 cpu37% rss1,02 GB.
- on3 v2 seq290 cpu33% rss1,00 GB, veto/restore/partial/
  fence_timeout = 0; off1 teve plateau frozen_s=10 +
  HOST_FENCE_TIMEOUT sem veto (outra classe/onset).
- Custo do candidato: prepares inflados pelos attempts parciais
  (on1 14,2k, on3 28,6k vs ~400 enqueue/90 s no off), hash de
  chunk0 ~50 cand/scan. Sem regressão de seq/RSS mensurável sob
  esta contenção, mas é trabalho real no caminho do produtor
  (doorbell/flush) — conferir no device antes de qualquer promoção.

## Frame

- dump90 v1: seq238, 241 dumps **pink_total=0**, melhor
  latch146 nz921600/921600 mean116,40,69
  (`vm-test/frame-r54c-latch146.png` SHA `c71c674a…1ba`).
- dump2 v2: seq227, 232 dumps **pink_total=0**, melhor
  latch230 nz921600/921600 mean52,49,49.

## Recomendação ao integrador

NÃO promover como correção do stale veto: captura early é real
(~33 gerações/90 s) mas o evento-alvo (segmento grande ib88)
continuou vetado com `r54c_early=0` no on1, e custo no caminho
quente não é zero. Promover só os contadores `R54C_STATS`/
retornos cedo + campo `r54c_early` no veto/restore (diag barato,
vigia a classe) se quiserem; o scan early fica OFF/candidato.
Próximo passo arquitetural continua aberto e é outro: snapshot
no sinal de conclusão de escrita do segmento pelo produtor
guest (função de submit do segmento no TU230, não doorbell do
ring), ou watcher com attempt-cache + pré-checagem de
completude p/ pegar a janela completo→limpo sem prepare parcial
em massa. Veto r50c NÃO remover.
