# R55 Frente A — read_guest cache de intervalo no runner (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas (hashes conferidos
antes/depois: diag-runner `5160821f…`, xbox-physical-memory `269f0a11…`);
isolado em `vm-test/r55a/` (copias + patches `*-r55a.patch`;
`instrument.py` reproduz de copias pristinas da base r54int+r55 CS/HLE).
Binario ABBA `vm-test/r55a/f1runner-host-r55a` 87.146.296 B SHA-256
`e0b599f4ba65a83da81862aa30c10a35d90a5b812fabd1bdfd070c0940c02411`;
binario final (so contador diag `vgen` a mais) SHA-256
`6ae664d1f117805d15c084ee3066235ce601ffb7dd66025a58658ddd5d8fe678`.
ATENCAO integrador: aplicar 2 patches (`xbox-physical-memory.h` em
`extracted/ci-workspace/smoke/` + `diag-runner-v197.cpp`); recompilar so
o runner (header so entra nele e nos smokes). Sem mudanca de ABI/layout.

## Problema (r54a nomeou, aqui fecha)
`read_guest` legado por chamada: mutex + scan linear de `allocations_`
(map por alias guest) + `is_accessible` (mutex + scan de paginas) **2x**
(dentro de `guest_address_from_physical` e de novo no lambda). Pago por
toda leitura de fingerprint/attr/tex/ssbo/index/shader: off3 limpa
(cpu127%) = 180.224 chamadas/90s ate seq378.

## Correcao (default ON, rollback `F1_R55_READ_GUEST_CACHE=0` = legado exato)
- `XboxPhysicalMemory::generation()` atomico, sobe em todo
  allocate/release bem-sucedido — unico caminho que muda o conjunto de
  alocacoes e a protecao dos aliases fisicos A/C/E (grep
  `arena_.protect` em alias fisico so ali; virtual memory nao alcanca).
- `resolve_interval()` = resolucao legada identica (scan sob mutex,
  primeira alocacao que contem o range, `is_accessible` no alias dela;
  `guest_address_from_physical` vira wrapper), devolvendo tambem o
  intervalo inteiro da alocacao + generation snapshot sob o mesmo lock.
- `read_guest`: cache **TLS** de 16 intervalos MRU
  `[phys_begin,phys_end)->guest_begin+generation`. Hit com generation
  atual copia direto, sem lock/scan/is_accessible. Miss resolve pelo
  lento, preenche o cache e dispensa a 2a `is_accessible` redundante
  (mesmo range/alias ja validado sob lock). Generation re-checada apos
  o memcpy do hit: mudou durante a copia (free/realloc concorrente,
  corrida que o legado tambem tem entre resolve e memcpy) => refaz pelo
  lento 1x. Owner (`physical_memory.get()`) troca => cache limpa.
- Verify opt-in `F1_R55_READ_GUEST_VERIFY=1`: hit tambem resolve pelo
  lento e compara endereco; mismatch usa o lento e invalida o slot.
  Stats `R55A_RG` a cada 16.384 chamadas/thread sob `F1_DIAG_TIMING`
  (contadores TLS, sem atomico no caminho quente).
- `write_guest` (resolve EDRAM) intocado de proposito: frequencia baixa
  e intervalo validado p/ leitura nao pode autorizar `PROT_WRITE`
  (alocacao read-only). Se um dia cachear, chave tem que incluir perms.

## Evidencia
- Unit: `physical_interval_test` PASS (intervalo meio/fim cruzando,
  read-only resolve leitura e nao escrita, generation +1 em
  allocate/release e nao sobe em release invalido) + smoke legado
  `xbox-physical-memory-smoke` PASS contra o header patcheado.
- Verify60b (cpu93%): **vok=79.850 vmis=0** (vgen=81 = generation mudou
  durante o verify mas endereco identico), hit 79.850/81.920 = 97,5%,
  gen_stale=507, unmapped=444, bytes_hit=727 MB. Verify60 anterior:
  vok=15.886 vmis=24 — os 24 eram a definicao antiga de mismatch
  (incluia vgen); com a definicao separada, mismatch real = 0.
- ABBA nodump90 mesmo binario (contencao forte das frentes B/C: pernas
  cpu29-45%, steady nao decide; discriminador = hit rate/contagens):

  | perna | cpu% | seq | steady55-85 | calls | hit | gen_stale | unmapped |
  |---|---|---|---|---|---|---|---|
  | off1 | 29 | 210 | 1,400 | 16.384 | 0 | 0 | 2 |
  | on1 | 30 | 215 | 1,600 | 32.768 | 96,5% | 506 | 513 |
  | on2 | 33 | 219 | 1,700 | 32.768 | 96,4% | 545 | 513 |
  | off2 | 45 | 235 | 1,533 | 49.152 | 0 | 0 | 660 |
  | off3 (final) | 127 | 378 | 1,900 | 180.224 | 0 | 0 | 445 |
  | on3 (final) | 36 | 223 | 0,100* | 32.768 | 95,5% | 852 | 992 |

  *on3 com HOST_FENCE_TIMEOUT repetido sob contencao (mesma classe na
  off2 rollback; nao atribuido ao cache — verify vmis=0). Prepare @36k
  entre pernas contended mistura fase/contencao (on 422-1721 vs off
  488-1354): magnitude NAO provada aqui. Sinal estrutural: ~96-97% das
  ~180k chamadas/90s limpa deixam de pagar 3 locks + 2 scans; projecao
  honesta depende do custo real do scan sem contencao — conferir no
  ABBA limpo da integracao @120k/150k (off3 baseline prepare@150k=2519,
  hash=194, attr=274, tex=1449).
- Frame: dump90 on = 174 dumps **pink_total=0**, melhor latch124
  nz921600/921600 mean17,15,17 pink0 (mesma media do frame menu
  r49-r54int). dump90off rollback = 189 dumps pink_total=0.

## Recomendacao / proximo
Promover default ON (integrador aplica os 2 patches, recompila runner,
rollback `F1_R55_READ_GUEST_CACHE=0`; verify fica opt-in). Risco
principal = protecao de alias mudando fora de allocate/release: nao
existe caminho hoje (grep acima); se um dia MmProtect alcancar alias
fisico, tem que subir a generation junto. Device quando liberar: scan
existe no aparelho tambem, cache TLS sem lock vale mais no G57; conferir
`R55A_RG` hit/gen_stale no log e prepare/hash/attr no HUD.
Logs: `vm-test/run-r55a-*.log`, saidas `vm-test/r55a/*.out`, scripts
`vm-test/r55a/{instrument.py,build.py,run.sh,ab.sh,parse.py,frame.py,
physical_interval_test.cpp}`.
