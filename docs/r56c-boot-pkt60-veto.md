# r56 frente C — boot/pkt60 + veto campo (concl-large refutado, concl-fence candidato)

VM only. Sem Drive/celular/APK. Fontes compartilhadas NÃO alteradas por esta frente (base no início:
diag-runner `a87adffc…c82`, TU230 override `09dd85a1…fd53`; zero
`R56C` no diag-runner compartilhado no fim, SHA mudou por outras frentes); candidato isolado em `vm-test/r56c/`
(diag-runner-r56c.cpp + ppc_recomp.230-r56c.cpp +
runner-host-r56c.cpp + draw_integration isolado c/ fuse r57 +
patch.py/build.sh/run.sh/ab.sh/veto.sh/parse.py), binário final
`vm-test/r56c/f1runner-host-r56c` SHA-256
`cc91feb83959a75a36391c3afafdf9b3d7f4cd499bd46983950f7394710cc059`
(reusa vm-test/obj compartilhado exceto runner/TU230/draw_integration).
Rollback = env ausente/0 (mesmo binário, OFF por padrão).

## Hipótese inicial e refutação em campo (fato)

Veto histórico (118 linhas em run-*.log): ib_chunks=88/96 dominante.
Candidato v1 `F1_R56C_CONCL_LARGE=1`: hook TU230 `sub_82B30D98`
(end marker real, antes de consumed++/drain, via r55c) + pre-walk
de headers contando refs IB; prepare completo só refs>=
`F1_R56C_IB_MIN` (20) e fingerprint chunk0 != guardado (dedupe).

- probe90 (IB_MIN=0): refs_hist 0/79/3/1/0 max34 (boot/vídeo);
  dedupe 83/83. Menu: refs_hist 0/87/22/2/60 max116 (on1) — refs
  grande é fase menu, ib88 do veto é closure aninhada, não refs.
- ABBA nodump90 mesmo binário v1 (load largada <2, contenção forte
  das frentes A/B/perf durante: cpu 36–46%, seq absoluto NÃO
  comparável): off seq170/169, on235/167. **on2: veto×2 ib88
  snap5821 cur7683 `r56c_origin=0 r56c_store=0`**, fence_timeout=6,
  partial_hdr0=1. Concl-large NÃO capturou a geração perdida:
  large_prepare=0 store=0 nas 4 pernas on/dump. Chunk0 é template
  idêntico entre gerações (dedupe por hash pula justamente a
  geração nova; quem muda é o IB/fence).
- v2 dedupe fence-aware (hash igual + snap stale>512 não dedupe) +
  veto.sh hogs=3 off/on/on/off: veto=0 em todas, stale_bypass=0
  store=0 (hogs atrasam uniforme, não reproduzem a corrida).
- Ablação `F1_R56C_NO_DEDUPE=1` dump90: store=104/105 prepares,
  218 dumps pink_total=0 — mas **veto ib_chunks=22** snap453
  cur2675 r56c_origin=0: classe também é segmento pequeno no boot;
  limiar de tamanho perde. Concl-large está refutado como correção.

## Candidato v3 concl-fence (o que sobra de pé)

`F1_R56C_CONCL_LARGE=1 F1_R56C_CONCL_FENCE=1`: sem limiar de
tamanho, sem hash; dedupe só por frescor do fence guardado
(slot com snap_fence_max dentro de 512 do fence atual = skip;
ausente/snap=0/stale = prepare completo closure/IB, origin=2).
Só guarda walk_complete com closure/IB completos; parcial/
incompleto/keep contam skip e não substituem snapshot bom.
Contadores `R56C_STATS` (concl/small/dedupe/incomplete_walk/
large_prepare/store/partial/incomplete/keep/ib_refs_max/
stale_bypass/refs_hist) + `r56c_origin`/`r56c_store` no
`R50C_STALE_VETO`/`SEG_RESTORE`. Veto r50c intacto.

- fence90 dump: concl=165 fresh_skip=165 large_prepare=0 store=0
  veto=0, 202 dumps **pink_total=0**, seq201 cpu54 (contenção).
  fence-hog1/2 (hogs=3): concl=82/82 fresh_skip=82/82 veto=0.
  fence-clean90 nodump: concl=170 fresh_skip=170 veto=0 seq241
  cpu58, swap176 32,3s swap250 62,0s pkt60 final 12,24s steady
  t55-85 1,767 swap/s (ainda contended, cpu<120).
  Custo limpo = pre-walk+lookup por conclusão, zero prepare extra
  (vs concl-all r55c que dobrava prepares 400 vs 200).
- Limite honesto: caminho stale (stale_bypass/store origin=2)
  ainda NÃO exercido em campo; veto não reproduziu nas pernas
  fence/hogs. Não é correção provada do stale veto — é o filtro
  barato correto pelos dois contraexemplos (ib88 template-hash,
  ib22 tamanho), aguardando janela com veto no off e
  store/r56c_origin=2 (ou ausência) no on discriminar.

## Boot / pkt60 (contenção; absoluto não comparável)

Parse novo `vm-test/r56c/parse.py` (R51C_BOOT + pkt60 por marco +
steady t55–85 + veto/pink). Pernas r56c cpu26–54%: swap176
27,3–50,7s, swap250 57,6–86,9s, swap300 não alcançado em 90s sob
contenção (referência limpa r55int nodump: swap176 18,5/19,2s,
swap250 29,2/32,6s, swap300 36,8/39,4s, steady 1,87–1,90 swap/s).
pkt60: W4000 6,5–11,5s, final 7,9–12,7s nas pernas contended;
r55int limpo pkt60 final 15,1/17,6s com incremento steady pequeno
(W12000→final +0,2/+0,7s) — confirma r46/r47/r49/r53: pkt60 é
boot/loading, não teto steady do menu; nada novo a promover aqui
(drain-trailing segue sem critério). Steady VM ~1,9 swap/s limpo
= ~31x p/ 60 (teto llvmpipe, não prova device).

## Frame

dump90 v1: 194 dumps pink_total=0, melhor latch158 nz921534/921600
mean64,63,61 (`vm-test/frame-r56c-latch158.png` SHA
`ed48ee68…6a64`). nodupe90: 218 dumps pink0. fence90: 202 dumps
pink0. Rollback off: zero linhas R56C (stats só com env ON).

## Recomendação ao integrador

NÃO promover concl-large/dedupe-hash (refutados em campo acima).
Promover, se quiser vigia barata: contadores `R56C_STATS` + campo
`r56c_origin` no veto/restore (como r53c/r54c/r55c). Concl-fence
fica candidato isolado OFF/opt-in até discriminar em janela com
veto; se promover depois, é hook TU230 + prepare no caminho do
parser só quando stale (custo limpo medido ~zero prepare extra).
Veto r50c NÃO remover. Device quando liberar: campo
R56C_STATS/stale_bypass/r56c_origin no veto + boot swap300/pkt60
no G57 (VM contended não é tempo device).
