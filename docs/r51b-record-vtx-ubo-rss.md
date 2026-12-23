# R51 Frente B — record vtx/idx persistente + UBO sparse + RSS caps (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; trabalho isolado em
`vm-test/r51b/` (copias `backend-r51b.cpp`/`vulkan_backend-r51b.cpp`/
`include/xenos_draw/xenos_draw.h`, patches `*-r51b.patch` contra as fontes
compartilhadas, binario `vm-test/r51b/f1runner-host-r51b`,
`instrument.py` reproduz a partir de copias pristinas).

## Custo alvo (r50int @36k record)

vtxup 69ms/1071MB, idxup 16ms/272MB, ubo 22ms/281MB (8KB/draw sempre),
ssbo_lazy 472ms/619MB (r50a ja persistente), tex_upload 868ms e
pipecreate 1438ms one-off. Working set decodificado no backend e
minusculo (attr 92 entradas/2MB, index 30/~0MB, hit_vcount 93M) mas sem
chave de conteudo o record re-upava tudo p/ o scratch a cada draw:
cursor do scratch + flush + banda write-combined no device. UBO:
~18-58 vec4 usados/draw de 512 (const_used_vec4), memcpy cheio de 8KB.

## Correcao (default ON no binario isolado, rollback por env)

1. **Vertex/index persistente por content-key.** Header: `PreparedDraw`
   ganha `vertex_keys` (paralelo a vertex_data) + `index_key` (0 = sem
   cache). Backend emite a chave (shape+fingerprint+count, mesma
   identidade dos caches attr/index r41/r45) so em hit/memo/admissao;
   bypass_small, placeholder 1a ocorrencia e volatil = 0. Record mantem
   VkBuffer persistente por chave (desenho do cache SSBO r36/r49):
   evict LRU idade>1024 draws + waitIdle (vtx/idx nao entram em
   descriptor set). Validade: vertex_key ignorada em rectangle list
   (prim8 expande vertex_data); index_key ignorada em prim8/13, com
   reescrita de restart, ou se indices expandidos != decodificados.
   Caps RSS: `F1_R51_VTXIDX_ENTRIES=256`, `F1_R51_VTXIDX_MB=16`
   (compartilhado; entrada > cap/4 bypassa). Rollback
   `F1_R51_VTXIDX_CACHE=0` = upload scratch legado exato.
   **ABI**: header muda — integrador recompila dependentes
   (draw_integration/shader/state/backend/vulkan; no Android tambem
   android_surface/host).
2. **UBO sparse.** Record direct escreve so os vec4 que VS/PS leem
   (`alu_const_used`; dinamico = banco inteiro do stage) em runs
   consecutivos; >384 vec4 usados = memcpy cheio. Mesma premissa do
   fill r44c no backend (slot nao usado nao e lido; stale no scratch
   irrelevante). Cursor continua 8KB/draw (range do descriptor nao
   encolhe). Rollback `F1_R51_UBO_SPARSE=0`.
3. **Census RSS caps** `R51_RECORD` a cada 6000 draws (diag): hit/
   admit/bypass vtx+idx, saved/copied MB, entries/MB, ubo sparse
   vec4/full, bytes residentes scratch/tex/vkssbo/lazy/stash/r51.

## A/B + frame

ABBA nodump90 mesmo binario `34f08820` (contencao forte: frentes
r51a/c em paralelo, load 1-5,6, cpu 48-72%; seq/steady nao decidem —
sinal = bytes/ms @draws comuns). off = os dois rollbacks =0.

| braco | seq/rendered | @18k vtxup | @18k idxup | @18k ubo | maxrss |
|---|---|---|---|---|---|
| off1 | 356/18600 | 23ms/241MB | 7ms/68MB | 17ms | 1676MB |
| on1 | 325/19800 | 14ms/253MB | 6ms/74MB | 13ms | 1666MB |
| on2 | 301/12000* | @12k 19ms/20MB | @12k 7ms/9MB | @12k 16ms | 1650MB |
| off2 | 315/21600 | 84ms/290MB | 10ms/84MB | 17ms | 1753MB |

*on2 fase lenta (plateau), so 12k record.

Sinal limpo (dump90 on, cpu113%, @30k record): vtx logico 782MB +
idx 218MB, **saved=986MB, copied=3MB, entries=126, MB=3, evict=0,
bypass=0** (vtx hit 29641/admit 95, idx hit 9194/admit 31). UBO
sparse 30000/30000 draws, vec4=1,73M (58/draw = 925B escritos vs
8192B, -89% bytes; @18k on1 34 vec4/draw). ms VM e pequeno (memcpy
em RAM): o ganho e bytes/cursor/banda no device, nao provavel em
steady llvmpipe (off 1,73/0,93 vs on 2,27/1,53 swap/s = fase/
contencao, nao cravar).

Frame dump90 on: seq336 rendered31200, 336 dumps **pink_total=0**,
melhor latch236 nz921536/921600 mean69,59,60 pink0
(`vm-test/frame-r51b-latch236.png` SHA `57c7087d...a1f`, menu
GAME MODE/F1 2013/YOUNG DRIVER TEST legivel). Rollback dump90off
crash guest rc139 aos 32,6s (classe estocastica conhecida; 263 dumps
pink_total=0 ate o crash) + dump90off2 limpo seq245, 245 dumps
**pink_total=0**.

## RSS caps (census @18-30k on)

Residente renderer: scratch **224-256MB** (8 slots x maior batch,
cap so cresce, sem teto proprio), tex 124/128MB, vkssbo 57/64MB,
lazy 59/64MB, stash 17/64MB, r51 **3/16MB** = ~516MB retidos;
tetos dos caches somam 336MB (tex128+vkssbo64+lazy64+stash64+r51 16)
+ scratch sem teto. maxrss total on 1,65-1,74GB vs off 1,68-1,75GB
(faixa; cache novo +3MB). Scratch nao encolheu com vtx/idx fora do
cursor: UBO 8KB/draw + staging SSBO/tex dominam o crescimento.
Candidatos device (VM nao decide): shrink/ceiling de scratch com
flush na integracao, A/B de `F1_R45_VK_TEX_MB`/`F1_R50_SSBO_LAZY_MB`
menores no G57 conferindo hit/evict + RSS.

## Suites

backend_gates com fontes r51b: PASS default, PASS rollback
(`F1_R51_VTXIDX_CACHE=0 F1_R51_UBO_SPARSE=0`), PASS caps apertados
(`F1_R51_VTXIDX_ENTRIES=8 F1_R51_VTXIDX_MB=1`). Logs
`vm-test/r51b/test-gates*.log`. Warning de indentacao no census R49
e pre-existente na fonte compartilhada.

## Recomendacao / proximo

Promover os dois default ON (integrador aplica os 3 patches;
recompilar dependentes do header). Rollbacks:
`F1_R51_VTXIDX_CACHE=0`, `F1_R51_UBO_SPARSE=0`, caps por env acima.
Device quando liberar: RSS (scratch ~256 + caches ~260MB residentes),
vtxup/idxup/ubo ms e flush full no G57, hit/evict do r51 em gameplay
(mesh maior que menu pode estourar cap16MB -> evict/bypass no census
diz). Restantes record: ssbo_lazy 472ms/619MB (copia volatil, so
zero-copy put corta), tex_stash 164ms, desc_write ~100ms, cursor UBO
8KB (range por max slot usado = proxima alavanca de scratch).
Logs: `vm-test/run-r51b-*.log`, saidas `vm-test/r51b/*.out`, scripts
`vm-test/r51b/{build.py,run.sh,ab.sh,parse.py,gates.sh,instrument.py}`.
Binario isolado 87.049.136 B SHA-256
`34f08820421ed3fbf538758b4cb8d90a2d2ea8c9abd8b22ccd5b5660508f8e48`.
