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

## C. Derivado do binário do título — PUBLICADO em 2026-12-22

Decisão do mantenedor: enviar o que faltava. Publicado em `generated/`:

| Caminho no repo | Conteúdo |
|---|---|
| `generated/ppc_recomp.0..402.cpp` + `ppc_func_mapping.cpp` + 3 headers | 403 TUs PPC geradas + mapping (~295 MB) |
| `generated/overrides/round8,10,15,16,20,22/` | 132 overrides efetivos do `OVERRIDE_SRC` + mapping/fragmentos rodada 20 + headers VMX128 (~133 MB) |
| `generated/patches/`, `generated/audit/` | override 336, diffs TU 330, override 339 |
| `generated/smoke/` | headers de runtime guest usados pelo runner |
| `generated/simde/` | SIMDe (MIT) vendorizado, com COPYING |

Scrub conferido na árvore publicada: zero dado pessoal, zero arquivo
do jogo/XEX/assets, zero chave/token, zero caminho local/rota de
acesso. Overrides antigos não referenciados pelo build atual e
duplicatas da árvore de backup continuam fora.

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
