# r49 frente C — plateau sem restore (WAIT insatisfazível) + pkt60 boot

VM only. Sem Drive/celular/APK. Fontes compartilhadas NÃO alteradas;
candidato isolado em `vm-test/r49c/` (pm4-r49c.cpp + build.sh),
binário `vm-test/r49c/f1runner-host-r49c` 86.979.208 B
SHA-256 `1a200207…5187` (reusa objs r48, só pm4 recompilado).

## Causa raiz do plateau restante sem restore (fato)

Plateau determinístico fence≈2229–2295, swap≈175–178, q≈248–250,
frozen 55s+, zero SEG_RESTORE (logs r46a-ab4, r47c-tt2, r48b-b32b,
r48c-c9/c10 + reprodução r49c-off1 fence2295 swap178 frozen55):

- Worker preso em `PM4_WAIT_REG_MEM_PENDING mem=0x1cdfe016
  value=0x264 mask=0x1844 reference=0x264 compare=3` (eq).
- `(value & mask) == reference` é **insatisfazível por construção**:
  reference tem bits fora da máscara (`0x264 & ~0x1844 = 0x220`);
  nenhum value casa. Timeout renovável = deadlock permanente.
- Pacote é snapshot IB de geração mista: na cauda de framing o
  stream genuíno é `…WAIT 1cdfe016 ref=264 mask=ffffffff wait=100`
  seguido de type0 reg `0x1844` val `1c3c0000`; no plateau os
  dwords mask/wait sumiram e o type0 seguinte virou mask/wait
  (`1cdfe016 00000264 00001844 1c3c0000`, 54–59× nas caudas dos
  logs plateau vs 0–1 nos bons). Remirror r16 já escreveu o
  contexto certo (value=reference); quem trava é só a comparação.

## Correção candidata isolada (env-gated)

`F1_R49C_WAIT_UNSAT=1`: WAIT eq com `(reference & ~mask) != 0`
pula nomeado `PM4_WAIT_UNSAT_SKIPPED` (mesma classe stale de
skip_untracked/resync-sem-WAIT), após o remirror scratch.
Rollback ausente/0 = legado. Sob a semântica atual o pacote é
deadlock garantido, então pular é estritamente melhor; não muda
semântica de WAIT satisfazível.

## Prova

- Fixture direta (`r49c/wait-unsat-fixture.cpp`, pacote exato do
  plateau, read=0x264): guard ON `code=complete rc=0` +
  `PM4_WAIT_UNSAT_SKIPPED n=1`; rollback OFF hang (timeout rc=124).
- A/B nodump90 mesmo binário ABBA (load 0,48→6,8, contenção das
  outras frentes a partir de on1): off1 plateau reproduzido
  (seq156 frozen55 fence2295); on1 seq348 frozen0 swap324;
  on2/off2 crash guest ~42s (on2 restore+fault página, off2
  fault addr 0x68 — classes conhecidas, 1 em cada braço).
- Honesto: guarda **não disparou** em 6 runs candidato nodump
  60–90s + dump90 + 4 drain (unsat=0 em todos; pacote é
  estocástico, ~1 plateau em 2 rollbacks nesta janela). Prova de
  campo do disparo segue pendente; a prova é fixture + causa
  algébrica + plateau reproduzido no rollback.
- Frame dump90 candidato: seq309, 310 dumps **pink_px=0 em
  todos**, melhor latch147 nz=921600/921600 mean17,15,17
  (`vm-test/frame-r49c-latch147.png` SHA `0b4b2f9c…4290`).

## pkt60 boot / tempo-até-menu

Parse novo `vm-test/r49c-parse.py` (milestones R24A + pkt60 por
marco WAIT + fase t55–85). Nodump, contenção variável:

- pkt60 é boot: WAIT n=4000 pkt60≈6,5–7,4s (t≈20–40), n=8000
  ≈9,4–12,6s; total 90s limpo r48int-def90 = 13,4s com só
  **142ms em t55–85** (steady ~0,1–0,2s/30s, confirma r46/r47).
- Tempo-até-menu (proxy swap/mgr, R24A 5s): swap176 t20–35,
  swap250 t35–55, swap300 t40–70, mgr200 t35–60 conforme load;
  plateau sem restore congela em swap≈176 (nunca menu).
- Drain-trailing A/B 60s intercalado x2/braço (guard ON nos dois,
  load 3,8–8,5): pkt60 W8000 drain 7896/7515 vs rollback
  9694/9299 = **−19% mediana** (W4000 −24%); mas swap250
  50/50 vs 45/50 e seq menor sob contenção — pkt60 cai sem
  tempo-até-menu mensurável nesta janela. Critério −30% segue
  não atingido (r46 −26/27, r47 −17/22, r49 −19); não promover.

## Promoção sugerida ao integrador

Aplicar guarda WAIT_UNSAT em `integration/src/pm4.cpp` default ON
rollback `F1_R49C_WAIT_UNSAT=0` (1 hunk, sem custo no caminho
normal: 1 AND por WAIT eq). Suítes + dump90 pink0 antes; campo
confirma quando `PM4_WAIT_UNSAT_SKIPPED` aparecer sem plateau.
Drain-trailing segue OFF. Plateau posterior tipo fence-gap
~450 sem WAIT pending (c6/c8b/r47int-def90) é outra classe
(fence perdido/restore), não esta.
