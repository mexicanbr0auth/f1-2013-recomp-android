# Gates conhecidos (rodada 39, 2026-12-22)

Estado medido; "aberto" = sem causa fechada ou sem prova no aparelho.

## Fluidez — meta 60 FPS no menu

- Steady VM (lavapipe) ~1,5–1,63 seq/s; aparelho 1,07 seq/s no trecho
  loading/legal (v225). Distância ~37–40× (VM). Gargalo steady atual:
  prepare vertex/texture + record/submit + guest PPC/sincronização.
  Resolve/writeback, que era 54,9% dos ciclos no aparelho (v224), caiu
  com stash linear (v225, ~4,6× no trecho comparável).
- v226–v231 (defer de resolve, hash/fingerprint de textura, SSBO cache,
  snapshot/restore de segmento, renderpass merge, drain-event) só têm
  prova em VM. **Nada disso foi medido em GPU Mali real ainda** —
  renderpass merge em TBDR é o teste que mais importa.
- Quantização por vblank 60 Hz no handshake guest: drain orientado a
  evento reduziu espera na VM; cadência maior (240 Hz) foi rejeitada
  sem prova no aparelho.

## Correção / estabilidade

- **Plateau de fence intermitente** pré-menu: causa fechada na VM
  (produtor limpa/reusa segmento antes do consumo; snapshot/restore de
  segmento é a rede de segurança), mas restore ainda pode executar
  pacote stale — guarda anti-stale entrou na v231 sem restore real
  disparado nas runs dela. Não fechado no aparelho.
- **Freeze no aparelho** pós-vídeo (v221, seq 417): produtor guest
  parado; classe aparentada ao plateau, sem log discriminante final.
- **Morte de run no aparelho** (v225, entre 30–45 s): processo sumiu do
  foreground sem log puxado — crash/OOM vs fechamento manual não
  discriminado.
- Cena pós-menu escura/espelhada em tiles (VM): gamma modo inverso é o
  melhor candidato (mean ~7,2 vs 3,8 sem gamma; outro modo estoura
  branco), promoção exige referência/aparelho. Segue desligado.
- Menu no aparelho só como fade fraco (v221); geometria/present já
  corrigidos depois, sem run completa nova no aparelho até o menu.

## Cobertura

- Gameplay/corrida não alcançado; gates de shader/textura restantes
  viram skip nomeado no log (não matam o guest), lista viva no log.
- SEH (`RtlCaptureContext`/`RtlUnwind`) segue trap fatal se chamado.
- Áudio: som real no aparelho confirmado; sincronia fina com vídeo
  Bink ainda frágil (clock de áudio já corrigido uma vez).
- Input touch existe (analógicos, pedais, botões) e navegação por
  START/A injetados provada na VM; navegação touch no menu do aparelho
  não provada.

## Repositório / build

- Código-fonte fora deste commit inicial (ver `INCLUDE-EXCLUDE.md`):
  build não reproduzível a partir do repo ainda.
- Licença do código original não escolhida.
- Sem release/APK publicado; builds são locais e assinados com chave de
  debug local.
