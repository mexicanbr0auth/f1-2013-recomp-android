# R54 Frente B — record ssbo_lazy copy restante/desc (VM only)

Sem Drive/celular/APK. Fontes compartilhadas intocadas (sha256
`36ab0505...` conferido antes/depois); isolado em `vm-test/r54b/`
(copia pristina r53int + `vulkan_backend-r54b.patch` 325 linhas,
`instrument.py` reproduz com assert por troca). Binario isolado
`vm-test/r54b/f1runner-host-r54b` 87.121.744 B SHA-256
`c0a10b5424d59cd0f5714f79042bebe6b89dd7b1fc842cd9237f68aefe562bd5`
(so a TU vulkan_backend recompila, resto reusa `vm-test/obj` r53int;
sem mudanca de ABI).

## Alvo (r53int @36k record)

ssbo_lazy 537ms/1851 usos/630MB (maior item fora tex_upload e
pipecreate one-off), desc_write 111ms (miss 5966+bypass 211,
hit 29823), desc_key 28ms, slots SSBO 83315 (2,3/draw).
Lazy = miss grande volatil (backend r40): conteudo muta, skip de
copia por fingerprint nao e seguro (ja decidido no prepare).
Legado: guest->staging 256KB + swap RMW no staging + memcpy
staging->mapped = 3 passadas; kNone no fallback scratch = 2 copias;
dedup de slots = `std::map` com alloc de no por slot unico/draw;
desc key = vector thread_local push_back + hash FNV + unordered_map.

## Correcoes (default ON no isolado, rollback =0 cada)

- **Swap-copy fundido** (`F1_R54_LAZY_FUSED=0` rollback):
  guest->staging + swap-copy 4-wide (4x uint64/iter, ILP) direto
  staging->mapped, write-only sequencial (sem RMW no mapped
  WC/uncached do Mali, sem passada extra no staging). Semantica
  identica a `r50_swap_dwords`+memcpy nos 3 endians. Chunk
  `F1_R54_LAZY_CHUNK_KB` default 256 (= mesmo n. de chamadas ao
  reader guest do legado; 32KB mediu pior in situ, abaixo).
  kNone: reader direto no dst tambem no fallback scratch (1 copia;
  census none_direct=0 nas runs — endian sempre presente aqui).
- **Desc memo+key pilha** (`F1_R54_DESC_MEMO=0` rollback): chave em
  array de pilha (3+tex*3+ssbo*4) sem push_back; memo de 1 entrada
  (ultima tupla->set, array fixo) pula hash+map no hit; invalida
  junto do desc_cache (mesma guarda ABA).
- **SSBO smallmap** (`F1_R54_SSBO_SMALLMAP=0` rollback): dedup por
  array de 16 linear, map legado so p/ >16 unicos/draw.
- Census `r54[...]` no R49_RECORD_SUB.

## Microbench (VM, 340KB = media lazy, -O1 x86-64-v2, 3 reps)

memcpy 20GB/s; direto swap_copy4 guest->dst 4,4GB/s (exigiria ABI
de ponteiro guest, fora do escopo); legado chunk256 2,7GB/s;
fused4 chunk256 3,3GB/s, chunk64/32 3,4GB/s (+20-25% sobre legado).

## A/B in situ — contencao severa das outras frentes

ABBA nodump90 + pernas extras: cpu 30-52% em 8/9 pernas (load de
largada <2 nao segurou; picos load 13-28 durante), seq 248-306.
Unica perna limpa: on2 cpu121% seq409 steady1,800 (chunk32KB,
antes do default 256): @36k lazy 578ms/1885/642MB (0,90ms/MB),
desc_key 29, desc_write 138, memo_hit 8405/35783 cacheaveis (23%),
dedup_hit 50667. Referencia r53int @36k: on1 lazy 537/630MB
(0,85), off1 lazy 392/635MB (0,62), desc_key 28/29 — variancia
entre pernas limpas ja e maior que o efeito esperado; **ganho
in situ NAO provado nesta rodada** (chunk32 ainda paga 8x lookup
fisico->guest do reader, por isso default voltou p/ 256KB).
desc_key flat (memo 23% + memcmp/assign compensa o hash pulado).
Sinal que fica: microbench + semantica identica + menos alloc
(smallmap) + write-only no mapped (Mali).

## Frame/pink + suites

Dump90 on (cpu42%, contendido): seq215, 221 dumps **pink_px=0 em
todos**, melhor latch135 nz921600/921600 mean116,40,69 pink0
(`vm-test/frame-r54b-latch135.png` SHA `c71c674a...21ba`).
Dump90 rollback (cpu99%): seq333, 335 dumps **pink_px=0 em todos**.
backend_gates com fonte r54b: PASS default e PASS rollback
(3 envs =0) (`vm-test/r54b/gates.sh`).

## Recomendacao / proximo

Promover fused (chunk256) + smallmap default ON — risco baixo,
semantica identica, ganho de microbench e de escrita WC no device;
memo desc e neutro medido: promover junto (sem custo) ou deixar
opt-in, decisao do integrador com o A/B integrado limpo (exigir
cpu>100% nas pernas; aqui so 1/9). Rollbacks:
`F1_R54_LAZY_FUSED=0`, `F1_R54_DESC_MEMO=0`,
`F1_R54_SSBO_SMALLMAP=0`, chunk via `F1_R54_LAZY_CHUNK_KB`.
Integrador: aplicar `vulkan_backend-r54b.patch` (so
vulkan_backend.cpp, sem ABI). Device quando liberar: lazy_ms/MB
no G57 (mapped uncached: fused write-only deve valer mais que no
lavapipe), desc_key/write, RSS inalterado (staging thread_local
<=256KB). Restantes record: tex_upload (frente A), desc_write
miss/inval (5966 miss/73 inval @36k — inval limpa ~348 entradas),
ssbo_cache_ms, pipecreate one-off.
Logs: `vm-test/run-r54b-*.log`, saidas `vm-test/r54b/*.out`,
scripts `vm-test/r54b/{instrument.py,build.py,run.sh,ab.sh,parse.py,gates.sh}`.
