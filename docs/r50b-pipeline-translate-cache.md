# R50 Frente B — VkPipelineCache persistente + pipecreate one-off + translate (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; trabalho isolado em
`vm-test/r50b/` (copias `backend-r50b.cpp`/`vulkan_backend-r50b.cpp`, patches
`*-r50b.patch` contra as fontes compartilhadas, binario
`vm-test/r50b/f1runner-host-r50b`, `instrument.py` reproduz).

## Custo alvo (r49)

- pipecreate 1539ms/158 pipelines distintos lavapipe (~9,7ms cada, one-off
  de loading: 167ms/44 @6k record, 322/91 @12k, salto p/ 1515/155 @18k —
  shaders do menu; depois plano). Legado passava `VK_NULL_HANDLE` como
  pipeline cache: driver recompila VS+PS a cada pipeline distinto mesmo
  compartilhando modulo. No G57 e compile do driver Mali, sem mesa cache.
- translate 225ms/162k prepare (vs86+ps86+re82), shader_miss=2416 com
  modulos distintos ~155: cap do shader_cache = 256 com `clear()` total
  ao encher gera re-miss ciclico. One-off pequeno, mas somado ao
  pipecreate e custo de cold start que cache persistente corta.

## Correcao (isolado, rollback por env)

1. `VkPipelineCache` criado no `attach()` e passado a todo
   `vkCreateGraphicsPipelines` do renderer. Default ON em memoria
   (reuso de shader compilado entre pipelines do mesmo run).
   `F1_R50_PIPE_CACHE_PATH=<arquivo>`: carrega blob do driver no attach
   (header validado: tamanho/versao/vendor/device/`pipelineCacheUUID`;
   invalido/recusado = ignora e comeca vazio, log `reject=`) e salva
   periodico a cada 16 pipelines novos + shutdown/~Impl, atomico
   tmp+rename, teto 64MB, custo proprio em `save_ms` fora do
   `pipecreate_ms`. Save periodico porque runner morto por timeout/crash
   nao roda shutdown. Rollback exato legado: `F1_R50_PIPE_CACHE=0`.
   Fora de escopo: pipeline do PresentFallback em `draw_integration.cpp`
   segue `VK_NULL_HANDLE` (1 pipeline; integrador pode reusar o mesmo
   cache se expuser o handle).
2. Translate persistente opt-in `F1_R50_TRANSLATE_CACHE_PATH=<arquivo>`:
   append-only versionado (magic+versao, checksum FNV por registro,
   bounds + magic SPIR-V validados no load, cauda truncada/corrompida
   cortada via ftruncate, header estranho = nao anexa). Serializa
   `TranslatedShader` inteiro (SPIR-V, fetches VS/SSBO/textura, masks,
   flags, `alu_const_used`). Load 1x antes do 1o lookup; append em batch
   (flush a cada 32 registros/256KB — fopen por registro custava
   ~1,7ms, mais que o translate economizado; cauda <32 perde no kill e
   re-anexa no proximo run). Rollback: `F1_R50_TRANSLATE_CACHE=0` ou sem
   path. **Integrador: path tem que ser versionado pela versao do
   app/build** — a chave (hash ucode+opcoes) nao inclui versao do
   translator; sem versionar, update do `shader.cpp` serve SPIR-V velho.
   O blob do VkPipelineCache nao tem esse problema (driver valida UUID
   e a chave interna inclui o SPIR-V).
3. Cap do shader_cache 256 -> 4096 default (`F1_R50_SHADER_ENTRIES=256`
   rollback do cap; sem isso o 1o miss apos load persistente >256
   daria `clear()` em tudo). Memoria: entradas reais medidas abaixo.

## A/B + frame

AB nodump90 mesmo binario `8313bcc2` (off1 crash guest rc139 aos 4,3s
classe conhecida, descartado; contencao forte load 0,7-6,9, cpu 43-79%,
seq absoluto nao decide — sinal = custo @draws comuns):

| braco | seq/rendered | pipecreate @12k record | translate @60k prepare | shader miss/entries |
|---|---|---|---|---|
| off2 (rollback) | 300/12000 | 4231ms/150 | — (@42k prep_sub vs+ps+re=120) | 286/134 cap256 |
| cap1 (pipe off, cap4096) | 304/14400 | 3215ms/147 | — (@54k =160) | 584/508 |
| cold1 | 362/23400 | 2913ms/143 | 154ms | 748/631 appended631 save87ms |
| warm1 | 277/10800* | 390ms/69 @6k | — | 85/647 loaded646 load90ms |
| warm2 | 313/21600 | 2607ms/149 | 268ms (incl. load119) | 114/651 disk_hit66907 |
| cold2 | 321/19800 | 3492ms/154 | 171ms | 694/585 appended585 save61ms |

*warm1 plateau frozen_s=10, so 6k record.

Leitura honesta:
- **Blob persistente lavapipe = 32 bytes (so header)** em todas as runs:
  Mesa nao guarda pipeline compilado no VkPipelineCache (usa o
  mesa_shader_cache em disco, 14MB nesta VM). Persistente pipe na VM =
  ganho zero por construcao; warm nao cai vs cold por esse caminho.
  No Mali/G57 nao ha mesa cache e o blob e o mecanismo padrao — e la
  que ele paga, **sem prova VM possivel**.
- Cache **em memoria** (cold/warm 2607-3492ms @12k vs pipe-off
  3215/4231ms) sugere -9..-31% de pipecreate por reuso intra-run, mas
  contencao impede cravar magnitude. Save periodico custou 3-7ms total.
- Translate persistente funciona (loaded646, miss 694-748 -> 85-114,
  arquivo 5,5MB, SPIR-V 5,3MB/646 entradas) mas **liquido ~zero na VM**:
  load 90-119ms sob contencao (17-38ms nos gates) come o translate
  economizado; translate_ms@60k warm2 268 > cold 154/171. Parse upfront
  de 646 entradas custa ~metade do translate por entrada.
- Cap: distintos reais 508-651 em 90s > 256 provado; cap4096 evita o
  clear() ciclico (r49 miss2416) por ~5,3MB de SPIR-V residente.
- Frame dump90 warm: seq180 (contencao cpu32%), 183 dumps
  **pink_total=0**, melhor latch146 nz921600/921600 mean77,27,49 pink0
  (`vm-test/frame-r50b-warm-latch146.png` SHA `1ff558dd...b5942`).
  Rollback dump90: seq292, 293 dumps **pink_total=0**, latch177
  nz921600 mean116,40,69 pink0.

## Suites

backend_gates com fontes r50b finais: PASS default (pipe memoria,
cap4096), PASS rollback (`F1_R50_PIPE_CACHE=0 F1_R50_TRANSLATE_CACHE=0
F1_R50_SHADER_ENTRIES=256`), PASS warm com paths (loaded594 do arquivo
da run real), PASS arquivo corrompido (pipe reject=header -> cold;
translate reject=header broken=1 sem anexar) e cauda truncada
(reject=tail-truncated, corta e segue). Logs `vm-test/r50b/test-gates*.log`.

## Recomendacao / proximo

Promover (integrador): (1) VkPipelineCache default ON em memoria +
path persistente ligado no diretorio de arquivos do app (sem path =
so memoria, sem regressao); rollback `F1_R50_PIPE_CACHE=0`.
(2) Cap shader 4096 default, rollback `F1_R50_SHADER_ENTRIES=256`.
**Nao promover translate persistente como default**: manter opt-in por
path (liquido zero na VM, risco de SPIR-V velho sem path versionado);
reavaliar so com medida device de translate vs load, ou com load lazy
(indice de offsets, parse sob demanda) se um dia importar.
Proximo device quando liberar: tamanho do blob Mali + pipecreate
cold vs warm no G57 (a prova que a VM nao pode dar), RSS +~5MB cap.
Steady VM segue teto llvmpipe ~1,9 swap/s = ~31x p/ 60; esta frente e
cold-start/one-off, nao move o steady.
Logs `vm-test/run-r50b-*.log`, saidas `vm-test/r50b/*.out`,
scripts `vm-test/r50b/{build.py,run.sh,ab.sh,parse.py,instrument.py}`.
Binario isolado 87.023.232 B SHA-256
`8313bcc2c2758eeee935e8212648ba114bb8b3573f83f37813a21b741e8bb4f7`.
