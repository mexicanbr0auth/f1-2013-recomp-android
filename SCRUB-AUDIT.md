# Scrub audit — 2026-12-22

Varredura de texto nos candidatos a publicação (código próprio, scripts,
docs e overrides; fora: saídas de build, cópia privada de teste e
backups, que são exclusão total — ver `INCLUDE-EXCLUDE.md`).

Escopo varrido: 327 arquivos, ~167 MB de texto, mais conferência
separada das fontes autoritativas fora da árvore principal (TUs geradas,
patches, headers de GPU/SIMDe).

## Achados (e destino de cada um)

| Classe | Achados | Onde | Destino |
|---|---:|---|---|
| Nome pessoal do mantenedor | 1 | diário de checkpoint interno | arquivo excluído; pacote usa só "mantenedor" |
| Usuário GitHub pessoal | 0 | — | — |
| Aparelho pessoal (modelo/código) | 5 | checkpoint, plano do renderer, 1 comentário de código | docs excluídos/sanitizados; comentário a sanitizar antes de o código entrar. Alvo genérico Mali-G57/G99 mantido |
| Rota de acesso ao aparelho (acesso remoto ao aparelho) | 22 | checkpoint e notas internas | excluídos; nada disso no pacote |
| Caminhos locais da máquina | 394 | logs/JSON de checker, checkpoint, relatórios, 1 teste, script de build | logs/relatórios excluídos; código candidato tem 2 ocorrências a sanitizar |
| Token/credencial (padrões genéricos) | 0 | — | — |
| Senha literal | 2 | script de build (senha padrão da chave de debug gerada localmente) | script não incluído; reescrever antes de publicar |
| Chave/keystore (arquivo) | 1 arquivo | saída de build local | excluído e travado no `.gitignore`; nenhuma chave no pacote |
| IP privado | 0 nos candidatos | — | — |
| E-mail | 1 | cabeçalho de terceiro (libmspack, público) | mantido só como crédito de terceiro |
| Arquivos do jogo nos candidatos | 0 do título | fixtures XEX **sintéticas** de teste (492 KB) | fixtures binárias excluídas; regeneráveis por script |
| Binários nos candidatos | 17 | arte do título (592 KB) + fixtures sintéticas | todos excluídos |

## Resultado para este pacote

Os arquivos do commit inicial foram escritos do zero a partir dos
números medidos (sem copiar o diário interno) e revarridos antes do
push: zero nome/aparelho pessoal, zero rota de acesso, zero caminho
local, zero token/senha/chave, zero arquivo do jogo. A conferência
final (comandos e contagens) roda sobre a árvore exata do commit, não
sobre a árvore de desenvolvimento.
