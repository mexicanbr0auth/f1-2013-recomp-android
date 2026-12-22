# Contribuindo

Projeto experimental, um mantenedor, ritmo por rodadas medidas. Antes de
propor código, leia `README.md` (estado real) e `ISSUES.md` (gates).

## Regras duras

1. **Zero arquivo do jogo.** Nada de XEX, assets, vídeos, imagens
   mapeadas, dumps de memória, screenshots do título ou derivados
   binários em issue, PR, commit ou anexo. Teste com a sua cópia, relate
   números e logs sanitizados.
2. **Zero dado pessoal.** Nome, aparelho pessoal, IDs, IPs, caminhos da
   sua máquina, tokens e chaves não entram em código, doc, log colado ou
   mensagem de commit. Alvo técnico genérico (Mali-G57/G99, Vulkan 1.1)
   pode e deve ser citado.
3. **Evidência antes de hipótese.** Separe fato medido, hipótese e não
   testado. Frame de fixture lavapipe não é frame do jogo; screenshot
   isolado não prova fluidez; seq/s, FPS apresentado e refresh são
   números diferentes.
4. **Uma variável por vez** em A/B de performance/render, mesma cena e
   mesmo build; rollback por variável de ambiente quando o caminho novo
   for arriscado (padrão atual do projeto).
5. **Licença de terceiro** só com crédito e texto em `LICENSES/` no
   mesmo PR. Layout de hardware consultado como especificação também é
   creditado (ver Xenia BSD-3).

## O que ajuda agora (ordem de impacto)

- Fluidez do menu rumo a 60 FPS: custo por frame em prepare
  vertex/texture, record/submit, sincronização guest (WAIT/handshake),
  sem quebrar o plateau de fence (ver `ISSUES.md`).
- Prova em GPU real TBDR (Mali) dos caminhos só medidos em lavapipe:
  renderpass merge, drain-event, gamma.
- Cena pós-menu: viewport/banda/resolve e gamma corretos com referência
  visual da própria cópia (descrever, não anexar imagem do jogo).
- Checkers/testes que peguem classe inteira de bug (dispatchers,
  defaults mid-function), não só o site que crashou.

## Formato de relato de bug

Build (versão + hash), GPU/SoC genérico, Vulkan, cena/trecho, seq/s e
intervalo medido, último gate/linha de log relevante sanitizada, e se
reproduz. Sem log completo com caminhos pessoais.
