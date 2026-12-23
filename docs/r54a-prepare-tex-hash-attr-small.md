# R54 Frente A — prepare restante: attr pequeno, fingerprint/hash, hook stash (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; isolado em
`vm-test/r54a/` (copias + patches `*-r54a.patch` contra as fontes
compartilhadas r53int; `instrument.py` reproduz de copias pristinas).
Binario isolado `vm-test/r54a/f1runner-host-r54a` 87.123.552 B SHA-256
`9bb5af614eca13c7c4596465c9b529cd883a9f37c2fd4af156e516e23a25554c`.
ATENCAO integrador: `xenos_draw.h` muda assinatura
(`ResolveStash::sync_overlapping(base,size,skip_hook=false)`) —
recompilar backend/state/shader/vulkan/draw_integration E o runner.
Sem mudanca de layout/ABI de dados.

## Disseccao (censo limpo cpu125% seq445 + r53int on1)

Prepare @150k draws r53int: texture ~1,59s (tex_key 482 + tex_stash
333 + tex_post 704 one-off), attr 691 (attr_decode 595), hash 335
(hash_calls=116: hash e fingerprint, nao hash completo), state 140,
const 74. Censo r54 (instrumentacao descartavel, run census90):

- **Attr bypass vc<16 = todo o attr_decode steady**: 21.706
  chamadas/150k draws, vc medio 5,9, decode 428ms (~20us/chamada;
  miss grande = 9ms). Nao e o decode float (fmt 37/38/57/16/31/32):
  e 1 `read_guest` bulk/chamada pagando scan de alocacoes fisicas
  no runner. Distintos shape+endereco+footprint = 3.588; repeticao
  18.118, conteudo igual 18.103, mudou 15.
- **Fingerprint = leituras, nao bytes**: 19.668 fingerprints/150k
  draws = 41.652 `read_guest` (2,12/fp; tex base+mip ate 4), 512B
  amostrados cada. hash_ms/attr_fp/ssbo_fp dominados pelo numero de
  leituras (~15-20us cada no scan).
- **Hook stash 2x/tex**: lookup hooka `[base, base+w*h*4+64K)` e
  `sync_overlapping` hooka de novo por regiao (r49 census find +
  scan de pendentes por chamada), mesmo com a regiao dentro do
  intervalo ja hookado.

## Correcoes (default ON no isolado, rollback =0 cada)

- `F1_R54_ATTR_SMALL_CACHE`: vc<16 valido sai do bypass p/ cache
  proprio (cap 8192, limpa no teto; entradas <=240B). Fingerprint
  custaria 2 read_guest (~2x o decode), entao revalidacao = proprio
  re-decode+memcmp na janela do memo (16 serves/4096 draws); serve
  so apos 1 revalidacao igual (stable>=1), copia <=15 float4.
  Mudou = volatil (decode legado sempre). Resolve sobreposto evicta
  (regra conservadora do memo attr). `out_key` fica 0 como no bypass
  (chave por endereco serviria VkBuffer velho se mutar no addr).
  Verify `F1_R54_ATTR_SMALL_VERIFY=1` re-decodifica em todo serve.
- `F1_R54_FP_ONE`: fingerprint 1 amostra/regiao (fim; era inicio+fim
  r39), nos dois caminhos (`fingerprint_regions` tex/ssbo/index e
  `fingerprint_region` attr). Regiao <=512B ja era 1 leitura inteira.
  Rede igual r38/r39: revalidacao periodica (hash completo texfp a
  cada 64 hits, janela memo, volatilidade em mismatch). Chave so
  vive no processo. Censo `fp_reads` no `R54_PREP` (diag).
- `F1_R54_HOOK_DEDUP`: `sync_overlapping(..., skip_hook)` quando a
  regiao esta dentro do intervalo ja hookado pelo lookup do mesmo
  fetch; sync de dirty identico. Censo `hook_skip`.

## A/B (mesmo binario; contencao forte das outras frentes: pernas
cpu32-43%, draws <41k/90s — steady nao decide; discriminador =
sub-timers @36k draws + contagens)

| @36k draws | off1 | on1 | off3 | on3 |
|---|---|---|---|---|
| prepare_ms | 1707 | 1407 | 2465 | 1679 |
| attr_ms / attr_decode_ms | 336/329 | 125/112 | 481/474 | 92/73 |
| texture_ms | 722 | 732 | 1296 | 807 |
| tex_stash_ms / tex_key_ms | 72/25 | 56/96 | 157/82 | 105/23 |
| hash_ms | 16 | 17 | 77 | 18 |
| fp_reads | 8575 | 3880 | 8960 | 3880 |
| small hit/decode/change | 0/0/0 | 2613/2310/2 | 0/0/0 | 2545/2421/6 |
| hook_skip | 0 | 5467 | 0 | 5438 |
| seq / steady55-85 | 269/1,400 | 289/1,933 | 267/1,633 | 290/1,867 |

Leitura honesta: fp_reads -55% exato nas duas comparacoes e
attr_decode -66/-85% @36k sao o sinal estrutural (contagem de
read_guest removidos); prepare/texture misturam fase (tex_post
one-off 515-1051 entre pernas) e contencao, magnitude nao e prova.
Projecao pelo censo limpo @150k: small evita ~13k decodes
(~260ms) e fp_one evita ~20k leituras (~300ms) — conferir na
integracao com pernas limpas @120k/150k. maxrss on/off ~0,91-1,21GB
nas pernas contended (sem regressao visivel; cache pequeno
<=8192 entradas minusculas).

Verify60 (`F1_R54_ATTR_SMALL_VERIFY=1 F1_R45_MEMO_VERIFY=1
F1_R36_VERIFY=1`): small vok=2015 vmis=2 (as 2 chaves que mudam;
viram volateis), memo/texfp sem hit na fase alcancada (draws <36k,
verify de fingerprint em regime steady fica p/ integracao).

## Frame + suites

Dump90 on: 245 dumps **pink_total=0**, melhor latch145
nz921600/921600 mean17,15,17 pink0 (mesma media do frame
r49-r53int). Dump90 rollback (3 envs =0): 224 dumps pink_total=0,
melhor latch144 nz921600/921600 mean21,19,21 (fase anterior).
backend_gates_test com fontes r54a PASS default, rollback
(3 envs =0), BGRA fallback e small-verify (`vm-test/r54a/gates.sh`).

## Recomendacao / proximo

Promover os 3 default ON (integrador aplica patches
backend/xenos_draw.h; recompila dependentes + runner; rollbacks
`F1_R54_ATTR_SMALL_CACHE=0`, `F1_R54_FP_ONE=0`,
`F1_R54_HOOK_DEDUP=0`). Risco principal = fp_one (amostra unica):
se verify em regime steady mostrar mismatch, rollback so dele.
Device quando liberar: prepare/attr/hash no G57 (scan de alocacoes
existe no aparelho tambem), RSS cache pequeno. Restantes nomeados:
tex_post one-off ~600-700ms (decode inicial 238 texturas),
tex_stash residual (lookup+footprint+sync por tex), read_guest
scan em si (cache de intervalo de alocacao no runner = frente
propria, cortaria todas as leituras restantes).
Logs: `vm-test/run-r54a-*.log`, saidas `vm-test/r54a/*.out`,
scripts `vm-test/r54a/{instrument.py,build.py,run.sh,ab.sh,ab2.sh,parse.py,frame.py,gates.sh}`.
