# r53 frente C — boot pkt60/tempo menu + stale veto arquitetural (snapshot geração)

VM only. Sem Drive/celular/APK. Fontes compartilhadas NÃO alteradas;
candidato isolado em `vm-test/r53c/` (diag-runner-r53c.cpp +
runner-host-r53c.cpp + build.sh + run.sh), binário
`vm-test/r53c/f1runner-host-r53c` 87.090.912 B
SHA-256 `cbb8954f49985d2d2a3dacd8c87ecce4fbe12cab87c85819b4d839858a38f496`
(reusa vm-test/obj r52, só runner recompilado).
Rollback = `F1_R53C_GEN_RING=0`/ausente (slot único legado, mesmo binário).

## Hipótese arquitetural testada

Coalesce limiar1 (r31): cópia pendente drena o conteúdo ATUAL do
segmento. Snapshot único com GEN_KEEP guardava a geração velha quando
havia cópia pendente e descartava a nova ⇒ restore vetado pelo guard
r50c (snap1907/cur5593 r51), fence tail perdido, plateau/_Exit78.
Candidato: ring de até 4 gerações por segmento (dedupe idêntica,
teto 8 restores/geração), restore usa a mais nova, veto só se até a
mais nova está stale, sem fallback p/ velha. Contadores novos
`R53C_STATS prepare/keep/push/dedupe/partial_keep` (keep = would-be
GEN_KEEP também no modo ring; log legado era amostrado e invisível).

## Resultado: mecanismo GEN_KEEP refutado em campo (fato)

- dump90 ring ON: `prepare=600 keep=0 push=402 dedupe=197
  partial_keep=0`. on3 nodump: `prepare=200 keep=0 push=107
  dedupe=92`. GEN_KEEP nunca dispara nesta janela ⇒ ring não
  exercita o caminho que pretendia corrigir; restore=0 em todas
  as runs (ring restore sem prova de campo).
- Veto só no rollback off2 (contenção forte): seg=0xdcdb1f80
  snap_fence_max=6113 cur=8015/8111, 4× veto, 2× zero-end,
  frozen=0, run seguiu (seq263). Imediatamente antes do veto:
  `SEG_SNAP_PARTIAL seg=0xdcdb1f80 pkt=seg+4 hdr=0 total=8` — o
  enqueue/prepare já encontra o segmento limpo; o snapshot é do
  ciclo anterior do mesmo endereço (pool rotativo, gap fence
  ~1900). A geração perdida nunca passou pelo prepare com
  conteúdo válido: não é descarte no snapshot, é falta de
  oportunidade de snapshot (produtor escreve+limpa antes do
  interrupt/enqueue, ou prepare retorna cedo sem log amostrado).
- on3 ring ON caiu rc=78 aos 44,4s seq199 SEM veto/restore/zero-end
  (IB framing geração mista + `GPU MMIO ... indirect inputs exceed
  aggregate limit` + WAIT_MULTI 10s) — classe conhecida, não
  atribuível ao ring (keep=0, restore nunca disparou), mas também
  não é evidência a favor.
- ABBA nodump90 mesmo binário sob contenção das frentes A/B
  (load 5,5–6,1, cpu 40–68%): off seq308/263, on seq297/301,
  veto off2=4, on=0/0, frozen=0 todos. Diferença de veto é
  fase/contenção, NÃO prova do ring.

## Boot pkt60 / tempo até menu

- dump90 ring ON (cpu132%): swap176 22,5s, swap250 36,2s,
  swap300 (proxy menu) 58,4s, swap350 86,8s; pkt60
  `n=17779 ms=6926`. Comparável ao r52int dump90 (swap300 56,5s,
  pkt60 6567ms): ring neutro no boot.
- Nodump sob contenção: swap176 23,5–35,1s, swap250 44,2–63,2s,
  pkt60 11,0–12,9s/90s — absoluto não comparável nesta janela;
  referência limpa segue r52int nodump swap300 ~36,8–37,2s.
  pkt60 continua sendo tempo-de-boot/loading, não steady
  (r46/r47/r49: 0,1–0,2s/30s steady), e drain-trailing segue
  sem critério −30% — nada novo a promover aqui.

## Frame

dump90 ring ON: seq380 rendered37800, 381 dumps **pink_px=0 em
todos**, melhor latch130 nz921600/921600 mean17,15,17
(`vm-test/frame-r53c-latch-best.png` SHA `0b4b2f9c…4290`,
idêntico ao frame r49/r50/r51int).

## Recomendação ao integrador

NÃO promover o ring como correção do stale veto: mecanismo
refutado (keep=0), custo real (cópia extra por push ~25–38KB,
dedupe memcmp por prepare, até 4 gens/slot) sem benefício medido.
Promover só os contadores `R53C_STATS` + campos r53c_gens/seq no
veto/restore (diag barato, prepare ~600/90s) se quiserem vigiar.
Correção arquitetural real continua aberta e é outra: snapshot
antes da limpeza (na submissão/escrita do segmento ou no
interrupt source, não no enqueue guest) ou impedir reuso até o
parser consumir sem escape que libere o produtor. Próximo passo
de medição: logar prepare com retorno cedo (cpu/device/walk
unknown/oversize) por seg p/ fechar onde a geração se perde.
Veto r50c NÃO remover.
