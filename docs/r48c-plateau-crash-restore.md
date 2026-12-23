# r48 frente C — plateau/crash callback0 lr=0x82b30c98 + restore stale

VM only. Sem Drive/celular/APK. Binários isolados em `vm-test/r48c/`,
fontes compartilhadas NÃO alteradas (integrador decide promoção).

## Causa raiz (fato, não hipótese)

Agregado logs r40–r47 (187 runs): `SEG_RESTORE` em `pkt=seg+4`
`hdr=0x80000000` = **26/26 crash** `lr=0x82b30c98`; restore
mid-segmento (off 8/296) sobreviveu 2/2. `SEG_RESTORE_FAIL`
snapshot-zero 22 + pkt-fora-snapshot 4 = plateau (zero-end descarta
segmento, fence seguinte nunca submete, q para, fence gap 110–600).

Discriminador `F1_R48C_DIAG=1` (meta do slot + chunks + pacotes +
listas + filas + estado do parser no restore), captura diag4
(`run-r48c-diag4.log`, crash reproduzido):

- Enqueue genuíno: `snap_count=3 pending=0 append=2 partial_keep=1`,
  último snapshot q440/440, restore 65 ms depois q441/441, segmento
  já limpo pelo produtor (chunk0 diff 62/74 dwords, cur=0).
- Pacote `0x89` em seg+276: `w1=seg+0x1080 w2=seg+0x2100` — listas
  C90 **fora do snapshot** (bytes=1244, chunk0 len=296).
  `*w1` (end da lista) limpo = 0.
- Crash: parser B 0x89 → `sub_82B31668(state+116, w1, w2)` →
  `sub_82B30C90` lê `end=*node=0`, `r10=node+4=seg+0x1084`,
  `r31=*r10=0`, loop `r3=0` fault. `r12=0x82b31684` confirma o
  call site; `r10-seg=0x1084` em todas as 23 capturas com regs.
- Guarda r39 só valida gramática de headers dentro do snapshot;
  `snap32` fora dos chunks retorna `0xffffffff` = walk_ok. Payload
  `0x89/0x8a` (ponteiros de lista) nunca foi validado nem
  snapshotado. Restore replaya segmento sem a closure referenciada.
- Plateau é o mesmo evento com outro desfecho: snapshot-zero em
  `pkt=seg+0x14` (parser mid-batch) ou pkt-fora-snapshot
  (`pkt=0xc0012704`, c12: idx16/16, segmento limpo no meio do
  drain) → zero-end descarta → fence perdido → plateau.
- Produtor limpa porque fence/present/escape liberam reuso antes
  do parser consumir (escape 100 ms com parser_active=1 nas 3
  capturas; segurar fence = plateau conhecido r36 escape 60 s).
  Serializar produtor/parser via gate sozinho não fecha.

## Correção sem máscara (candidata isolada, env-gated)

1. **Closure snapshot** (`F1_R48C_CLOSURE=1`,
   `r48c/diag-runner-r48c-closure.cpp`): no enqueue, walk principal
   coleta ponteiros de lista `0x89` w1/w2 e `0x8a` w2/w3; snapshot
   inclui cada lista C90 (`node..end+4`, term `0xc0000000` ou
   próximo node, caps sane/8 nodes/8 KB/16 KB slot). Lista inválida
   no enqueue → `closure_incomplete` no slot. Restore restaura
   segmento+listas; guarda veta nomeado
   (`snapshot-closure-incomplete/-list-fora/-list-term`) em vez de
   crash quando a closure não foi capturada.
2. **Restart replay** (`F1_R48C_RESTART=1`,
   `r48c/diag-runner-r48c-restart.cpp` + `r48c/tu230-r48c.cpp`):
   zero-end com restore no pkt falhando (snapshot-zero seg+0x14 /
   pkt-fora mid-batch) → `f1_segment_restore_full` (segmento+
   closure inteiros, mesma guarda/limite 8) + reset do estado do
   parser p/ valores de entrada observados (cb/arg/idx/count/data/
   pend80/loop372/376=0, depth68=1) + replay desde seg+4. Não é
   skip/máscara: o segmento perdido é reexecutado inteiro.

Rollback: flags ausentes/0 = comportamento atual. Diag
`F1_R48C_DIAG=1` só loga.

## Prova VM (nodump90, contenção frentes A/B variável)

- Baseline diag (sem closure): diag4 crash lr82b30c98 pós-restore
  seg+4 (captura acima); diag1/2/3/5/6/7 sem restore.
- Closure c1–c12 (c8 morto por restart do serviço, descartado):
  restore seg+4 em c6/c8b/c11, **zero crash** (antes 26/26);
  c11 seguiu seq443 fence15055 q706; c6/c8b plateau depois do
  restore (fence8401/7863, contenção); c12 plateau pkt-fora
  (motivo do restart); c9/c10 plateau seq190 sem restore sob
  contenção forte da frente A.
- Restart r1–r4: r1 snapshot-zero seg+0x14 → restart rc=1 →
  **seq464 fence16721 q780** (plateau recuperado); r2 seq484,
  r4 seq492 sem evento; r3 restore seg+4 sem crash, plateau
  posterior distinto (q1769 backlog1 framing8593).
- Limite honesto: plateau não fechado em todas as runs (c6/c8b/r3
  + c9/c10 sem restore); closure+restart fecham o crash e
  recuperam o plateau de segmento perdido quando o snapshot tem
  closure válida. Seq limpo 443–492 nas runs sem contenção forte
  não é ganho atribuível (variância/contenção).

## Promoção sugerida ao integrador

Aplicar closure+restart nas fontes compartilhadas
(`integration/runner/diag-runner-v197.cpp` +
`round10/fixes/ppc_recomp.230...cpp`) default ON com rollback
`F1_R48C_CLOSURE=0`/`F1_R48C_RESTART=0`, sem o diag pesado
(manter meta mínima ou nada). Conferir custo do walk de listas no
enqueue (ptrs coletados no walk principal, sem segundo walk) e
RSS do slot (cap 16 KB inalterado). Suítes + A/B nodump90
intercalado antes de promover; device só quando liberar.
