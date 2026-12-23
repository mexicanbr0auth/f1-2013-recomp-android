# r54e flicker: 1 latch completo/swap + present so em latch novo

## Causa (log device v234, vm-test/device-v234-runner.log)
- Present host re-blita o mesmo latch a ~90,8/s (453 presents/5s,
  FIFO 90Hz; BLASTBufferQueue max frames 4 saturado ~88/s).
- Fase video: seq ~8,9/s com swap ~4,5/s = 2 latches/swap
  alternando estagios: video-quad incondicional
  (draw_integration sink, quad YUV) + ui-resolve (resolve front
  apos UI). Present a 90Hz mostra a alternancia a ~8,9Hz =
  tela piscando a 8-15 FPS percebidos.
- Gate do ui-resolve (swap_count > last_latched_swap_) usa o
  contador da thread guest (VdSwap), que corre a frente da
  worker PM4: nao garante 1 latch/swap na ordem do stream.
  Pre-video era 1:1 (10,2 seq/swap/s), video vira 2:1.
- Present async sem fence / resolve stale / acquire: sem
  evidencia; submits na mesma queue sob queue_mutex, latch
  async anel 3 com barreira TRANSFER|FRAGMENT no reuso,
  acquire FIFO com fence por imagem. O defeito provado e
  publicacao duplicada + re-present saturado.

## Correcao (isolado vm-test/r54e/, patches p/ integrador)
1. draw_integration-r54e.cpp — F1_R54E_LATCH_DEFER default ON,
   rollback =0 (legado imediato):
   - ui-resolve vira candidato diferido: 1o candidato so marca
     pending (sem publicar, sem resetar ui_draws).
   - Quem publica: video-quad/boundary/swap (latch completo ja
     existente limpa pending) ou o 2o candidato ui-resolve
     (estagio final com 2 resolves front/frame).
   - Latch "swap" suprimido enquanto pending e swap<=pending+1
     (nao publicar estagio intermediario); cap 2000 draws
     publica se candidatos param (troca de fase).
   - Contadores R54E_STATS sob F1_DIAG_TIMING: cand/defer/
     publish_cand/publish_cap/cleared_other/front_resolve(_ui8).
2. android_host-r54e.cpp — F1_R54E_PRESENT_ON_LATCH default ON,
   rollback =0 (legado re-blit 90Hz):
   - render_loop so adquire/submete/presenta com sequence nova;
     sem latch novo dorme 1ms e segura ultimo frame na tela.
   - Clear diagnostico (seq=0) apresenta 1x e espera 1o latch.
   - Compile-check aarch64-linux-android35 OK (host nao roda
     na VM; prova device pendente integrador).

## Prova VM
(preencher apos A/B off/on dump90 + gates)

## Tecnica presenter (auditoria luisxl15, clean-room, sem copiar codigo)
- Frame proprio via render pass: ja era assim (present shader
  fullscreen amostrado, compute_present_plan sempre shader desde
  r15; blit direto swapchain nao e usado). Mantido.
- Present so em latch novo = recorder max 1 frame (host nao
  enfileira presents; sem sequence nova nao adquire/submete).
- android_surface-r54e.cpp/.h: present mode
  MAILBOX->FIFO_RELAXED->FIFO (query surface modes; rollback
  F1_R54E_PRESENT_MODE=fifo), minImageCount max(3,min+1) clamp
  max (rollback F1_R54E_SWAPCHAIN_IMAGES=2). Log status host:
  presentMode/images/present_on_latch p/ prova device.
- Pre-rotacao: NAO aplicada default. IDENTITY provado desde r13
  (preTransform=currentTransform sem rotacionar conteudo foi o
  bug LOADING deitado/espremido). Pre-rotacao correta exige
  extent trocado + rotacao UV no shader present + prova device;
  sem isso e regressao de geometria. Fica p/ rodada com device,
  nao e causa do flicker (causa = 2 latches/swap + re-present).
- Compile-check aarch64-linux-android35: android_host +
  android_surface OK (-Wall -Wextra).

## Prova VM (dump90, F1_DIAG_PINK=1 nas on4/on5; contencao outras
## frentes cpu 31-84%, fases nao identicas entre pernas)
- off1 (defer=0): seq200 swap196, cand=107 latch imediato,
  dumps alternam 0/75,4/16,3 na janela video/fade.
- on4 (defer+suprime ui em video): janela video seq141-157 so
  video-quad, mean constante 16,3, 1 latch/swap; tail40
  alternacoes |dmean|>5 = 0, 1 latch/swap, mean suave 1,0->5,2.
  suppressed_video=99 publish_cand=146 cap=0 pink=0.
- on5 (+ ponto unico de latch: swap suprimido com candidatos ui
  ativos <=2000 draws): alternacoes totais |dmean|>5 27->6 vs
  on4, swap latches 72->44, suppressed_video=105
  publish_cand=118 cap=0 pink=0, seq186 swap231.
- backend_gates_test (draw_integration isolado): PASS default
  e rollback F1_R54E_LATCH_DEFER=0.
- Nao provado: device (present mode/mailbox, present-on-latch,
  flicker sumir no G57) — integrador aplica patches nas fontes
  compartilhadas + APK + teste dele. Patches em vm-test/r54e/*.patch
  (draw_integration, android_host, android_surface cpp/h).
