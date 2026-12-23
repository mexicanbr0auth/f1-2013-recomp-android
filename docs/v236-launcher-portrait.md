# v236 — Launcher portrait (C Racing Minimal)

Tela inicial em pé (portrait), fora do viewer, no estilo C Racing
Minimal escolhido: preto/vermelho sólido, sem blur/gradiente/emoji
(custo baixo em GPU Mali de entrada), faixa vermelha no topo, título
F1 2013, telemetria (FPS alvo / present / resolução ativos) e lista
de configuração enxuta com valor ativo por linha.

- Configurar antes de jogar: preset, present mode, present em frame
  novo, latch por swap, imagens da swapchain, resolução de
  apresentação, textura/prepare, controles + opacidade, volume,
  HUD/log, diagnóstico e restaurar padrões — mesmo modelo
  `HubConfig`/`hub.cfg` (+ `audio.cfg`) da v235, lido pelo host antes
  da surface/runner (log `HUB_CONFIG`).
- Setup do jogo continua no launcher: selecionar pasta do jogo,
  selecionar XEX, geração da imagem, estado (pasta/XEX/imagem/erro),
  Log e Exportar log. Fluxo de importação inalterado.
- Botão JOGAR grande (rodapé fixo, habilita com XEX + imagem):
  só então gira para landscape, mostra o viewer e inicia o runner
  (espera a janela ficar landscape para a surface nascer no tamanho
  certo; fila nova por execução, como antes).
- Viewer sem chip/painel de configuração e sem setup: barra
  Launcher / HUD / Log / Controles / Exportar. Fim da sessão volta
  ao launcher portrait (fila da surface abandonada); voltar no
  viewer sem jogo rodando também retorna ao launcher.
- Nenhuma SurfaceView é criada no launcher.

Limites: launcher/build validados offline (javac, suítes, APK
assinado); fluidez/performance no aparelho NÃO declarada — segue
pendente de medição no device, assim como flicker/present real.

Correção fp_one (diagnóstico device v235): o default/presets
Equilibrado/Máximo ligavam `fp_one=1`, contra o r54int (fingerprint
1 amostra é opt-in OFF — não paga). v236: `fpOne=false` no default e
nos presets; hub.cfg antigo da v235 (sem `cfg_version`) com
`fp_one=1` migra p/ OFF uma vez (`cfg_version=2` passa a respeitar
toggle manual). Device v235 mediu 12,8 seq/s pré-vídeo e stall
pós-vídeo (regressão em investigação) — fluidez NÃO declarada.
