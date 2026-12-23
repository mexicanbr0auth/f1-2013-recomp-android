# r52 frente C — fault 0x68/0x0: causa fechada (reset de cmd pending no resolve lazy) + fix isolado

VM only. Sem Drive/celular/APK. Fontes compartilhadas NÃO alteradas;
candidato isolado em `vm-test/r52c/` (draw_integration-r52c.cpp +
include/f1_draw_integration.h + build.sh + run.sh + loop-capture.py),
binário `vm-test/r52c/f1runner-host-r52c-fix` 87.059.792 B
SHA-256 `f25d68320b2444f4bbd60037ea7bfa0b7fc374629de4a8b04b09a13dc76978da`
(reusa vm-test/obj r51, só draw_integration recompilado).
Rollback do fix = `F1_R52C_SYNC_CMD_FIX=0` (legado, mesmo binário).

## Captura (loop + diag)

Loop nodump no binário r51 congelado (215bd053): cap1–cap7 sem
0x68/0x0 (cap2 veto×2, cap6 veto×4, load A/B até 27). Symbolização
offline a partir do histórico: rip−rsp constante (0xabce672 classe
0x68, 0xabd2797 classe 0x0) + maps snapshot (stack 8 MB logo abaixo
de libLLVM/libvulkan_lvp) ⇒ RIP em `libvulkan_lvp.so+0xeffe2`
(`mov 0x68(%rax),%rsi`, rax=0) e `+0xf4227` (`mov 0x10(%rax),%eax`,
rax não-canônico tipo hash ⇒ si_addr=0/si_code=128). Funções por
FDE: `0xefea0..0xf03cd` e `0xf41d0..0xf7a42` (esta com
"Unsupported command %s" = lvp_execute_cmds, Mesa 25.2.8; itera
lista intrusiva de cmds, node+0x10=type, node+8=next — classe 0x0
é node=hash, lista corrompida/UAF).

Captura ao vivo no 1º run diag legado (`run-r52c-diag-legacy60.log`,
31 s, seq301 rendered8400): rc139 host-address=0x68,
`R51C_FAULT dso=.../libvulkan_lvp.so dso_off=0xeffe2
thread=f1runner-host-r diag_tls_guest_tid=0`, BT
`+0xeffe2 ← +0xf5710 (lvp_execute_cmds, retorno do call efea0)
← +0xf808a ← +0xe4c4c ← +0x86da6 ← +0x8705e ← +0x17eb0c ← libc
thread` — thread de execute da queue lavapipe, não guest/worker.

## Causa-raiz

Resolve lazy r48 (default ON): cada cópia RT→readback é submetida
no `sync_command_buffer_` único com fence própria do anel e
completion diferida; o próximo resolve lazy faz
`vkResetCommandBuffer(sync)` **sem esperar a fence da cópia
anterior** (lazy pula o `complete_pending_resolve("next-resolve")`
que protegia o caminho defer 1-deep). Reset de command buffer em
pending state é invalid usage: o lavapipe libera a lista de cmds
que a thread de execute ainda vai percorrer (submit guarda só o
ponteiro do cmd_buffer; execute lê a lista na execução). Resultado:
node/payload liberados e reusados ⇒ `*(cmd+0x20)=0` → fault 0x68
em efea0, ou node=hash → fault 0x0 em lvp_execute_cmds. Ponto guest
determinístico (attract/menu, rendered~7800–9600), desfecho
estocástico conforme a queue atrasou. Histórico: 0 ocorrências
0x68/0x0 em 145 logs r46–r48, estreia r49 (coalesce seletivo
aumenta backlog da queue; lazy é do r48).

Prova determinística (contador diag no candidato, modo legado):
reset com cópia anterior pending em **toda** run —
diag-legacy60: pending n=1 total1061 rendered6120, burst
n=3–5 total1689–1691 rendered8980, fault logo depois;
diag-legacy60b (limpa): mesmos pontos (total1079/6215,
1679–1681/8937), pending_n=70 em total3000. Invalid usage é
determinístico; o crash é que é estocástico.

## Fix candidato isolado

Cmd próprio por entrada do anel de resolve
(`ResolveRingEntry.cmd`, alocado do command_pool_, morre com o
pool no shutdown): cópia lazy grava/submete no cmd da entrada;
entrada livre ⇒ fence sinalizada (complete_one espera a fence
antes de `in_use=false`; reap de dropped exige fence sinalizada;
gate só pós-wait) ⇒ reset seguro. Sem fence-wait novo, sem
serializar. Diag `R52C_SYNC_RESET_PENDING/OK` conta resets
pending (só no legado; custo = vkGetFenceStatus por entrada
in_use a cada resolve lazy — integrador pode gatear em diag ou
remover ao promover). Nota: caminho coalesce-grow faz
`entry = ResolveRingEntry{}` e perderia o handle do cmd (leak
de 1 cmd buffer, sem UAF); preservar `cmd` ali ao promover.

## Prova VM

- fix90 nodump (`F1_R52C_SYNC_CMD_FIX=1`): seq446 rendered42000,
  pending_n=0 em >4000 resets, sem fault.
- fix-dump90b: seq374 rendered37800, 375 dumps **pink_px=0 em
  todos**, pending_n=0. (fix-dump90 caiu na classe 4 early-stack
  guest_tid=9/0x111000 aos 4 s — classe separada conhecida r51c,
  não é 0x68 nem regressão do fix.)
- Legado mesmo binário: captura 0x68 acima + pending determinístico.
- Suítes não rodadas no isolado (compilam das fontes
  compartilhadas); integrador roda ao aplicar.

## Promoção sugerida ao integrador

Aplicar em `integration/src/draw_integration.cpp` +
`integration/include/f1_draw_integration.h` default ON, rollback
`F1_R52C_SYNC_CMD_FIX=0`; preservar `entry.cmd` no
coalesce-grow; decidir manter o contador diag (gate
F1_DIAG_TIMING) ou remover. Depois suites + dump90 pink0 +
loop legado/fix. Device: mesmo bug vale no Mali (reset pending é
UB em qualquer driver; no G57 pode corromper em silêncio em vez
de crashar) — fix é correção de correção, não só lavapipe.
Classe 4 early-stack segue aberta e separada.
