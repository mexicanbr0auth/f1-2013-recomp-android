# Include / Exclude — auditoria da árvore de desenvolvimento

Tamanhos medidos em 2026-12-22 na árvore local. **Publicado: seções A+B**
(docs + código do port, 2026-12-22). Seção C segue fora até decisão do
mantenedor; seção D é exclusão permanente.

## A. Incluído no commit inicial (pacote limpo)

| Item | Motivo |
|---|---|
| `README.md`, `BUILD.md`, `CONTRIBUTING.md`, `ISSUES.md` | estado real, build, regras, gates |
| `INCLUDE-EXCLUDE.md`, `SCRUB-AUDIT.md`, `CHECKLIST-PUBLICACAO.md` | transparência do que ficou fora e por quê |
| `LICENSES/` | crédito/texto de terceiros já usados ou consultados |
| `.gitignore` | trava contra jogo/chave/build entrarem por acidente |

## B. Código próprio publicado (scrub feito)

| Caminho | Tamanho | Observação |
|---|---:|---|
| `integration/` (app Java, host, runner HLE, PM4, present) | 4,5 MB | `build-host/` (binários de teste) excluído; headers Vulkan vendorizados (Apache-2.0, ver LICENSES) mantidos |
| `renderer-draw/` (tradutor Xenos→SPIR-V + backend) | 632 KB | caminho local em comentário sanitizado |
| `xexgen/` (gera imagem mapeada do XEX do usuário) | 788 KB | fixtures binárias sintéticas (492 KB) **não** entram; regenerar por script |
| `guest-path/`, `tests-crash/`, `validation/` (fontes) | ~2,3 MB | `validation/build/` e `validation/out/` excluídos |
| `build/build.py` | 16 KB | sanitizado: toolchain por env, senha da chave de debug por env/arquivo local gerado |
| `xenos-vulkan/` (base PM4/guest/Vulkan do host) | 224 KB | árvore própria; resto da árvore de backup fora |

## C. Derivado do binário do título — decisão separada do mantenedor

| Caminho | Tamanho | Motivo de segurar |
|---|---:|---|
| TUs PPC recompiladas geradas (403 + mapping + headers) | 283 MB | código gerado a partir do executável do título; publicar é decisão jurídica/projeto separada, não entra por inércia |
| Overrides de jump table/vetor (`round7/8/10/15/16/20/22`, `dispatchers/fixes`) | ~150 MB | cópias modificadas das TUs geradas; mesma decisão |
| Patches/overrides antigos em `extracted/` usados pelo build | ~2 MB | idem; diffs pequenos poderiam ir como patch se o mantenedor decidir |

Sem a seção C o APK completo não builda a partir do repo (quem tem a
própria cópia regenera as TUs e usa `F1_GENERATED_DIR`); com ela o repo
passa de ~400 MB. É a decisão central pendente do mantenedor.

## D. Excluído sempre

| Item | Tamanho local | Motivo |
|---|---:|---|
| Arquivos do jogo (XEX/assets/vídeos) e imagem mapeada do guest | GBs | direitos do título; usuário fornece a própria cópia |
| `vm-test/` (logs, frames, cópia privada de teste, mesa) | 181 GB | contém arquivos do jogo, logs e frames; nunca publicar |
| `build/` (objetos, APKs v192–v231, chave de debug) | 2,0 GB | saída de build + **chave de assinatura**; regenerável |
| `extracted/` restante (backups, duplicatas, ferramentas) | 2,2 GB | duplicata/backup; só os poucos fontes da seção B/C são autoritativos |
| Backup zip do projeto | 403 MB | backup privado, conteúdo não auditado p/ publicação |
| `CHECKPOINT.md` e relatórios de rodada crus | ~300 KB | contêm nome pessoal, aparelho pessoal, rotas de acesso e caminhos locais (ver SCRUB-AUDIT) — só versão sanitizada pode ir |
| `assets/f1-port.jpg` | 592 KB | arte/imagem do título; direito de imagem não verificado |
| Binários soltos (`.so`, `.o`, `.spv`, runner compilado, APK) | vários | regeneráveis; `.spv` de fixture idem |
| Logs/JSON de checker com caminhos locais | ~1 MB | caminho da máquina; regenerar sanitizado |

## Histórico

Repositório novo, sem histórico importado: commit inicial só com a
seção A; seção B entrou em commit próprio auditado. Nenhum commit
anterior (local ou de backup) foi aproveitado, portanto não há
histórico p/ reescrever nem dado pessoal em commit antigo deste repo.
