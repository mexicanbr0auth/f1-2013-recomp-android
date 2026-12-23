# R52 Frente B — scratch teto/grow fino + UBO range/cursor + RSS (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; trabalho isolado em
`vm-test/r52b/` (copia `vulkan_backend-r52b.cpp`, patch
`vulkan_backend-r52b.patch` contra a fonte compartilhada, binario
`vm-test/r52b/f1runner-host-r52b` 87.062.280 B SHA-256
`bf4417b9ab638942315e2de6bbe5915ad5dc798f5a701344f0623366056baab8`,
`instrument.py` reproduz a partir de copia pristina; so a TU
vulkan_backend recompila, resto reusa `vm-test/obj` do r51int).

## Custo alvo (r51b/r51int)

Scratch residente 176-256MB (8 slots, cap dobrando 4->8->16->32MB, sem
teto, nunca encolhe) p/ cursor maximo de batch ~29MB
(`scratch_max_mb` r51int); UBO consumindo 8KB/draw de cursor/range mesmo
com sparse r51b (~60 vec4 escritos/draw). Caches com teto somam 336MB;
scratch era o unico sem teto.

## Correcao (default ON no binario isolado, rollback por env)

1. **UBO range/cursor por maior slot usado** (`F1_R52_UBO_RANGE=0`
   rollback). Mascara `alu_const_used` (VS+PS, dynamic = banco cheio)
   calculada antes do suballoc; range = `(max_slot+1)*16` quantizado a
   1KB (min 256B), `bool_loop` (offset 8192) = cheio. Range entra no
   descriptor (dinamico e legado) e na chave do desc cache (ja incluia
   `ubo_size`). Sparse r51b reusa a mesma mascara; memcpy cheio
   (sparse off) limitado ao range. Mesma premissa do sparse: slot fora
   da mascara nao e lido (dynamic cobre indexacao aL).
2. **Grow fino** (`F1_R52_SCRATCH_GROW=0` = dobrar legado). Cap novo =
   max(need*1,25, cap*1,25) arredondado a 1MB (cursor reinicia no grow,
   headroom p/ resto do batch), em vez de dobrar (desperdicio ate 2x/slot).
3. **Teto por slot** `F1_R52_SCRATCH_CEIL_MB=32` (0 = sem teto). Slot ja
   no teto + alloc que nao cabe (ou alloc unico > teto) = buffer
   overflow exato transiente, aposentado no slot e liberado no reset
   pos-fence (desc cache invalida junto, mesmo contrato do retired de
   grow). Batch gigante isolado nao infla o residente permanente.
4. **Census** `R52_RECORD` a cada 6000 draws (diag): cap/retired/
   cursor_max/peak por slot, grows/fine, overflow n/MB acumulado,
   ubo_range avg/full, desc hit/miss/inval/entries.

## A/B + frame

ABBA nodump90 mesmo binario (contencao forte das outras frentes: cpu
45-77% no nodump, load 2-4,6 na largada apesar do wait_load<2;
seq/steady nao decidem — sinal = cap/bytes @draws comuns). off = os 3
rollbacks. dump90 on limpo (cpu132%); dump90off contendido (cpu71%).

| braco | seq/rendered | @18k scratch cap | peak cursor | ubo avg range | maxrss |
|---|---|---|---|---|---|
| off1 | 304/11400 | 40MB @6k | 10MB | 8192B | 1667MB |
| on1 | 302/11400 | 41MB @6k | 9MB | 6028B | 1364MB |
| on2 | 326/23400 | **103MB** | 31MB | **6695B** | 1647MB |
| off2 | 312/21600 | **224MB** | 31MB | 8193B | 1746MB |
| dump90 on | 351/38400 | 116MB @18-36k | 29MB | 6721-7088B | 1763MB |
| dump90off | 281/14400 | 224MB @12k | 55MB* | 8194B | 1669MB |

*peak 55MB no dump90off = batch sem latch/drain frequente sob contencao
(cursor cresce ate o flush); on manteve peak 29MB com teto+overflow.

Sinal limpo @18k (on2 vs off2, mesmo peak 31MB): **cap 103 vs 224MB
(-121MB, -54%)**, ubo 114 vs 140MB acumulados (-19%, range medio
6695 vs 8193B; 70% dos draws ainda range cheio — PS le slot alto/
dynamic), desc miss 1927 vs 2224 e inval 15 vs 24 (buckets de range
sobem entries 440 vs 62, cap 1024 — vigiar gameplay), overflow
20 allocs/65MB acumulados transientes (retired_MB=0 no census; dump90
on: 1 alloc/21MB em 36k draws). maxrss on2 1647 vs off2 1746MB.
Steady llvmpipe nao decide (0,93-2,17 swap/s = fase/contencao).

Frame dump90 on: seq351 rendered38400, 353 dumps **pink_total=0**,
melhor latch134 nz921600/921600 mean17,15,17 pink0
(`vm-test/frame-r52b-latch134.png` SHA `0b4b2f9c...4290`). Rollback
dump90off: 282 dumps **pink_total=0**, latch134 identico — PPM on/off
byte-identicos (SHA `40e8c61c...d24`), mesmo frame r49/r50/r51int.

## RSS (census @18-36k on)

Residente renderer: scratch **103-116MB** (era 176-256), tex 127/128MB,
vkssbo 54-57/64MB, lazy 55-63/64MB, stash 17/64MB, r51 3/16MB =
~380-400MB retidos (era ~516MB). Teto teorico do scratch agora =
8 slots x 32MB = 256MB permanente + overflow transiente por batch;
na pratica 4 slots async dominam.

## Suites

backend_gates com fonte r52b: PASS default, PASS rollback (3 envs =0),
PASS teto apertado (`F1_R52_SCRATCH_CEIL_MB=1`, overflow exercitado).
Logs `vm-test/r52b/test-gates*.log`. Warning de indentacao no census
R49 e pre-existente na fonte compartilhada.

## Recomendacao / proximo

Promover os tres default ON (integrador aplica o patch; so
vulkan_backend.cpp, sem ABI). Rollbacks: `F1_R52_UBO_RANGE=0`,
`F1_R52_SCRATCH_GROW=0`, `F1_R52_SCRATCH_CEIL_MB=0`. Ponto p/ o
integrador decidir com a run integrada: teto 32 vs 48MB/slot — peak
de menu 29-31MB fica colado no teto 32 (overflow 20/18k draws no
on2, 1/36k no dump limpo); 48 corta overflow ao custo de ate
+64MB de cap permanente (4 slots). Device quando liberar: RSS
scratch ~116MB + caches ~260MB, overflow/inval do desc cache em
gameplay (batch maior), range do UBO no Mali (descriptor range <
struct declarado, acessos estaticos dentro do range — validar no
G57; rollback por env se o driver implicar). Restantes record:
ssbo_lazy volatil (zero-copy put), tex_stash, desc_write.
Logs: `vm-test/run-r52b-*.log`, saidas `vm-test/r52b/*.out`, scripts
`vm-test/r52b/{build.py,run.sh,ab.sh,parse.py,gates.sh,instrument.py}`.
