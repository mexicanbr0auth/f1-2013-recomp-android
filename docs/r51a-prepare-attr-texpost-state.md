# R51 Frente A — prepare attr/tex_post/state restantes (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas; isolado em
`vm-test/r51a/` (`backend-r51a.cpp`/`state-r51a.cpp`, patches
`*-r51a.patch`, binario `f1runner-host-r51a` 87.045.720 B SHA-256
`aa32009e7f401216716a909acb6949cadeae810506d9c01931105bc48f848e73`).

## Disseccao r50 (prepare 3290ms/156k draws)

- tex_post 915ms = decode one-off (flat de 54k a 156k; salto
  225->913 entre 48-54k, texturas do menu), nao steady.
- attr 671ms (decode 445 + copy 121 + fp 59), steady
  ~+22ms/6k draws.
- state 252ms (~40 reg_read/draw). Censo novo r51
  (`r51[reg_flat/reg_legacy]` no R49_PREP_SUB): reg_flat=7.062 vs
  legacy=3,13M @60k draws — state/fetch leem do CP (type-0), o
  overlay quase nunca tem o reg; o custo era o
  `unordered_map::find` por leitura, nao o CP (array).

## Correcoes (default ON no isolado, rollback =0 cada)

- `F1_R51_STATE_FAST` (backend+state): espelho denso do overlay
  p/ indice <64K (array+bitmap; toda escrita via reg_write,
  clear limpa os dois = espelho exato do map). Miss no bitmap =
  CP direto sem find (CP nunca cacheado: r44c verify rejeitou).
  state.cpp: dedup das releituras de scissor/offset (4+3 regs
  reliam por draw; sempre-on, exato) e getenv
  F1_NO_R26_RESOLVE static (era por draw).
- `F1_R51_TEX_FAST` (state): storage do nivel reusado
  thread_local (alloc+zero do extent por textura/mip/face);
  8_8_8_8 linear endian-none com storage = memcpy por linha;
  bloco 4x4 inteiro = 4 memcpy de 16B (era 16x4B com bounds).
  Fora do storage cai no caminho por elemento (erro nomeado).
- `F1_R51_ATTR_FAST` (state): bulk direto p/ formatos que caiam
  no generico por vertice (6/7/16/17/25/26/33/34/35, semantica
  identica: swap por dword, norm_u, exp em tudo) + float
  contiguo endian-none sem exp = memcpy do bulk (comp ausente
  corrigido; fmt38 exato inteiro).

## A/B (ABBA nodump90 mesmo binario, flock, wait_load<2)

1a tentativa descartada: contencao (load ate 28, cpu 48-62%) +
crash guest on1 rc139 lr=0x82b2fe08 (logs *-v1). 2a ABBA:
off1 cpu83% contendido (fora da mediana); comparavel limpo
off2 cpu128 vs on1/on2 cpu126/126, seq 451/444/451, steady
t55-85 2,00 vs 1,93/1,83 swap/s (teto llvmpipe, nao decide).
Custo @draws comuns de prepare:

| @150k | off2 | on1 | on2 |
|---|---|---|---|
| state_ms | 222 | 170 | 178 |
| tex_post_ms | 877 | 760 | 835 |
| attr_ms (decode final) | 667 (452) | 744 (435) | 621 (335) |
| prepare_ms | 3234 | 3200 | 3075 |

@60k: state 86 vs 73/71 (-16%), tex_post 877 vs 760/835,
attr 223 vs 270/188, prepare 1612 vs 1500/1601.
Leitura honesta: state -16..-21% consistente (find removido de
~8,2M leituras @150k, reg_flat so 48k); tex_post -5..-13%
one-off (tempo ate menu, nao steady); attr misto entre pernas
(attr_copy on1 225 vs 118/121 = outlier; decode final
452 vs 435/335) — ganho attr nao provado isolado, sem regressao
consistente. Prepare total -1..-5% @150k.

## Frame + suites

Dump90 default: seq373 rendered36000, 373 dumps pink_total=0,
latch132 nz921600/921600 mean17,15,17 pink0
(`vm-test/frame-r51a-latch132.png`, pixels identicos ao frame
r50int latch132: uniforme 17,15,17).
backend_gates_test com fontes r51a PASS default e rollback
`F1_R51_STATE_FAST=0 F1_R51_ATTR_FAST=0 F1_R51_TEX_FAST=0` PASS.

## Recomendacao / proximo

Promover os 3 (integrador aplica patches; rollbacks =0).
Custo device: +256KB array flat no Impl, storage thread_local
retido (maior extent visto, teto 128MB ja existente no decode).
Restantes nomeados: attr_copy ~120ms + attr_fp ~60ms @150k
(memo hit 47-49k, copia ABI float4), tex_key 401-527ms e
tex_stash 408-440ms @150k (steady, maiores que tex_post agora),
state residual = std::function read_reg x52/draw (bulk reader
exigiria ABI nova backend/integration).
Logs: `vm-test/run-r51a-*.log`, saidas `vm-test/r51a/*.out`,
scripts `vm-test/r51a/{build.py,run.sh,ab.sh,parse.py}`.
