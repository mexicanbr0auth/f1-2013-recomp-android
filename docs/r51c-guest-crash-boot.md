# r51 frente C — guest crash rc139 estocástico + boot tempo-até-menu

VM only. Sem Drive/celular/APK. Fontes compartilhadas NÃO alteradas;
candidato isolado em `vm-test/r51c/` (diag-runner-r51c.cpp +
runner-host-r51c.cpp + build.sh), binário
`vm-test/r51c/f1runner-host-r51c` 87.041.976 B
SHA-256 `d106bce6…eec0` (reusa vm-test/obj r50, só runner recompilado).
Rollback = `F1_R51C_FAULT_DIAG=0 F1_R51C_BOOT_LOG=0`.

## Classes rc139 (fato, agregado r46–r50 + r51c)

104 runs `.out` r46–r50: 15 rc139. Não é uma classe:

1. **0x68 / guest_tid=1 / active_ctx=nil** (6× `host-address=0x68`):
   r50int dump90/dump90b idênticos — 31,8 s, seq256/259,
   rendered=7800 exato, swap~220, attract.bik + START/A injetado.
   RIP `…effe2` em DSO (image_offset absurdo), rax=rsi=0, rcx=2,
   `[rsp]`=lixo (ret_sym=?). Ponto guest determinístico, desfecho
   estocástico: nodump on r50int 2/2 passou, dump90c limpo.
2. **0x0 / si_code=128 / guest_tid=1 / active_ctx=nil** (16× addr 0):
   ex. r50c-off4, r50a-off2 ~30 s, RIP `…f4227`, rdi=base+0x60.
3. **callback0 lr=0x82b30c98** — fechada r48c (closure), não reapareceu
   como assinatura nas runs r51c.
4. **Early stack page 0x111000** (8×): capturada com diag novo em
   r51c nodump90 (12,7 s sob contenção, guest_tid=9): RIP no runner
   `+0x720096` = `__wrap_sub_824BB130`, lr=0x82bbf354, r1=0x110b10,
   fault guest 0x111000 reserved-não-acessível. BT symbolizável:
   sub_82BBF330 → sub_82BCF900 → sub_824BAF90 → sub_829BDC08 →
   dispatch_guest_entry → GuestThread::run.

Causa-raiz das classes 1/2 NÃO fechada: o handler r24c só
symbolizava `[rsp]` (lixo quando rsp não é frame) e nunca o RIP,
nem nomeava a thread host. `guest_tid=1`+`active_ctx=nil` é
compatível com thread host (worker/latch/llvmpipe), não prova guest.

## Correção candidata isolada (diag fatal-only, custo zero no caminho normal)

1. `F1_R51C_FAULT_DIAG` (default ON no isolado, rollback =0): no
   fault fatal, `dladdr(RIP)` (dso/base/off/sym), nome da thread
   host (`pthread_getname_np`), `diag_tls_guest_tid`, r8–r15,
   `backtrace_symbols_fd` e scan de 256 qwords da stack por
   ponteiros symbolizáveis (`R51C_FAULT/R51C_BT/R51C_STACK`).
   Android: guardado `__linux__ && __x86_64__` (device usa o dump
   aarch64 existente; portar dladdr(RIP) é trivial se promover).
2. `F1_R51C_BOOT_LOG` (default ON, rollback =0): `R51C_BOOT
   swap=1/176/250/300/350 elapsed_ms since_first_swap_ms` no
   `diag_note_vd_swap` (proxy menu r49c, granularidade ms vs R24A 5 s).

## Prova VM (contenção frentes A/B forte: load até 21, cpu 38–132%)

- Diag provado na classe 4 (acima): dso/sym/thread/BT completos.
- Classe 0x68 NÃO recapturada: dump90/90b/90c/90d + nodump45a/b/c
  sem rc139 dessa classe (0/7; nodump90 foi classe 4). Taxa
  histórica ~14% ⇒ captura exige mais runs ou loop dedicado;
  não afirmar causa sem o RIP symbolizado.
- **Achado colateral (fato novo)**: `R50C_STALE_VETO` disparou em
  campo 3× (dump90b snap2401/cur9709; dump90c 4665/6573; dump90d
  6083/7947, ib_chunks=88) — primeira prova de campo do veto r50c.
  Desfecho NÃO foi recuperação: dump90b `R48C_RESTART rc=0` →
  zero-end → ring rejeitou wptr → `_Exit(78)` 38,6 s seq279;
  dump90c/90d plateau seq260/244. Sob contenção o parser atrasa,
  snapshot fica stale e veto+restart não fecha. Integrador:
  tratar veto-sem-restart-válido (não descartar segmento sem
  replay íntegro) antes de confiar no guard em device lento.
- A/B rollback dump90 (`F1_R51C_*=0`): seq381 rendered39000,
  383 dumps **pink_px=0 em todos**, zero linhas R51C, melhor
  latch134 nz921600/921600 mean17,15,17
  (`vm-test/frame-r51c-latch134.png` SHA `0b4b2f9c…4290`,
  idêntico ao frame r50int). Diag ON dump90b: 287 dumps pink0,
  latch131 mesmo mean/SHA de conteúdo.

## Boot tempo-até-menu (R51C_BOOT, ms)

- swap1: 0,4–1,7 s do start do processo.
- Nodump menos contendido: swap176 19,0/19,7 s, swap250
  29,7/31,1 s, swap300 (proxy menu) 42,0 s (nodump45c cpu107%).
- Dump: swap176 22,4–23,3 s, swap250 36,7 s (dump90b); sob
  contenção forte swap176 até 40,1 s (dump90d cpu51%).
- Referência r50int nodump limpo (R24A 5 s): swap176 t20,
  swap250 t30–40, swap300 t40–50, mgr200 t30.
- Leitura: boot VM até menu ≈40–45 s nodump sem contenção;
  gargalo é pkt60/loading (r49c), não o diag (rollback seq381
  vs diag seq comparável sob mesma contenção). Não é tempo device.

## Promoção sugerida ao integrador

Aplicar fault-diag v2 + R51C_BOOT em
`integration/runner/diag-runner-v197.cpp` default ON com rollbacks
`F1_R51C_FAULT_DIAG=0`/`F1_R51C_BOOT_LOG=0` (custo zero fora do
fault/marcos). Depois loop de captura nodump45/dump90 até o
primeiro `R51C_FAULT` classe 0x68/0x0 symbolizado — só então
correção de causa. Em paralelo, fechar veto+restart (acima).
Suítes + dump90 pink0 antes de promover; device só quando liberar.
