# R49 Frente B — prepare/record sub-timers restantes + cap SSBO VK (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; trabalho isolado em
`vm-test/r49b/` (copias `backend-r49b.cpp`/`vulkan_backend-r49b.cpp`, patches
`*-r49b.patch` contra as fontes compartilhadas, binario
`vm-test/r49b/f1runner-host-r49b`).

## Sub-timers novos (diag only, F1_DIAG_TIMING)

- Prepare `R49_PREP_SUB` a cada 6000: gate/vs/ps/retranslate, ssbo_read
  n/MB, textura stash (lookup+sync/put) / key (footprint+memo+hash) /
  post (decode+insert), hits.
- Record `R49_RECORD_SUB` a cada 6000: module/layout/pipekey/pipecreate
  (+misses), ubo/vtx/ssbo/idx upload ms/MB, textura stash/cache/upload,
  ssbo cache/lazy/copy ms/n/MB + slots, desc key/write, censo vkssbo
  (hit/admit/evict/entries/MB, distinct content_key, copy_repeat,
  distinct lazy, lazy_repeat).

## Disseccao (r48 def90 + diag90b/d)

r48 def90: prepare 3627ms/153k (texture 1917 incl. const 160, hash 425,
decode 734; vertex 1235 = index 231+attr 647+ssbo 357; state 303;
translate 233), record sink 5491ms/41,4k (pipe 2201, tex 1627, upload
1067, desc 240, cmd 158, expand 32 @36k).

Restantes nomeados (diag90b, 24k draws record / 96k prepare):
- pipecreate 1540ms/158 misses (~9,7ms/pipeline lavapipe, one-off
  loading; module 18, layout 10, pipekey 2 — chave/layout nao sao custo).
- ssboup 1324ms = lazy 903/1588/541MB + copy 324/7998/1401MB +
  cache 78/15436. Slots 62.459/24k draws.
- desc_write 589ms (desc_key 75): bypass do desc cache por SSBO
  volatil (lazy/copy) forca alloc+update por draw.
- tex_upload 621ms/221 uploads (one-off; byp_first+admit r45),
  tex_stash 279ms/8470, tex_cache 17ms/31947.
- Prepare: tex_stash 845ms (sync/put do lazy r48), tex_post 730
  (~decode), attr 645, ssbo 553 (read 331/286/66MB), state 285,
  translate 249 (vs 93+ps 114+re 57), tex_key 266 (hash 191).

## Maior custo corrigivel: cap de entradas do cache SSBO VK = 32

diag90d @6000 draws: vkssbo entries=32 (cap), MB=2 de 64MB, hit 6448,
admit 58, evict 26, distinct content_key=104, copy_repeat=12183,
ssbo_copy 479ms/5781 uploads/949MB ja nos primeiros 6k draws.
Mesmo padrao do tex r45 (64->192): working set > cap de entradas,
guarda de idade (1024 draws) bloqueia eviction, fallback copia p/
scratch todo draw e ainda quebra o desc cache (SSBO volatil).

## Correcao (default ON no binario isolado, rollback por env)

`F1_R49_VK_SSBO_ENTRIES` default 256 (teto de bytes 64MB inalterado;
memoria admitida nao passa do teto ja existente), `=32` rollback legado
exato. So o `while` de eviction em `ssbo_cache_get`.

## A/B + frame


ABBA nodump90 mesmo binario (contencao load 8,2->0,4; off2 plateau
seq285/rendered10800, seq absoluto nao decide; sinal = custo @draws
comuns):

| braco | seq/rendered | @18k upload | ssbo_copy | desc_write | vkssbo entries/MB |
|---|---|---|---|---|---|
| off1 (32) | 318/23400 | 1621ms | 350ms/6869/1268MB | 393ms | 32/2MB evict60 |
| on1 (256) | 326/22200 | 963ms | **0** | 109ms | 250/54MB evict0 |
| on2 (256) | 329/22200 | 1167ms | **0** | 160ms | 249/~54MB evict0 |
| off2 (32) | 285/10800* | @6k 795ms | @6k 365ms/4012/1031MB | @6k 184ms | 32/3MB |

@6k: copy off 267/365ms -> on 0/0; desc_write 123/184 -> 27/26ms;
upload 534/795 -> 317/298ms. Admit on ~250 entradas/54MB (< teto
64MB), hit ~20,2k @18k. Custo device: +~52MB host-visible realmente
usados (2->54MB) dentro do teto ja existente — conferir RSS G57.

Frame dump90 default (256): seq335 rendered23400, 335 dumps
pink_px=0 todos, melhor latch.259 nz=921536/921600 mean71,61,63
pink0 (`vm-test/frame-r49b-latch259.png`).

Suites: backend_gates_test com fontes r49b PASS default e rollback
`F1_R49_VK_SSBO_ENTRIES=32` PASS.

## Recomendacao / proximo

Promover cap 256 (integrador aplica patches; rollback env=32).
Restantes nomeados p/ proxima rodada: ssbo_lazy ~760-900ms/1,4k/
~480MB (conteudo volatil, distinct_lazy ~102, repeat 1291 — buffer
persistente por endereco atualizado in-place cortaria alloc+desc
bypass, nao a copia); pipecreate ~1,5-2,8s/150 pipelines lavapipe
(one-off; no G57 e compile do driver, cache de pipeline persistente
e a alavanca); tex_stash prepare 845ms (sync/put lazy r48);
desc_write residual 109-160ms (lazy volatil).
Logs: `vm-test/run-r49b-*.log`, saidas `vm-test/r49b/*.out`,
scripts `vm-test/r49b/{build.py,run.sh,ab.sh,parse.py}`.
Binario isolado SHA-256
`eb1d076051c596f4cb059ce5081088ee0418512fa33ed0864109182c2c6b7323`.
