# Checklist de publicação

## Feito neste pacote

- [x] Nome do repositório definido pelo mantenedor: `f1-2013-recomp-android`, público.
- [x] Scrub auditado (ver `SCRUB-AUDIT.md`); pacote escrito do zero, sem copiar diário interno.
- [x] Zero arquivo do jogo/XEX/assets/imagem mapeada; zero chave/token/senha; zero dado pessoal.
- [x] Histórico limpo: repositório novo, commit inicial só com o pacote de documentação.
- [x] Licenças de terceiros creditadas em `LICENSES/` (Xenia BSD-3 como especificação, XenonRecomp MIT, libmspack LGPL-2.1, tiny-AES-c Unlicense, SIMDe MIT, Vulkan-Headers Apache-2.0).
- [x] Estado real no README (menu VM, vídeo no aparelho, pace medido, meta 60 FPS sem promessa).
- [x] `.gitignore` travando jogo/chave/build/log.

## Pendente do mantenedor

- [ ] Licença do código/documentação original (MIT/Apache-2.0/outra ou manter sem licença).
- [ ] Decisão sobre publicar as TUs PPC recompiladas derivadas do binário do título (~400 MB com overrides) — sem isso não há build a partir do repo.
- [ ] Se o código próprio entrar: sanitizar 1 comentário com aparelho pessoal, 2 caminhos locais e a senha padrão de debug do script de build; decidir headers Vulkan vendorizados vs NDK.
- [ ] Release/APK público: sim/não, e com qual chave de assinatura (a de debug local não deve virar chave de release sem backup fora da máquina).
- [ ] Screenshot/vídeo de divulgação: só material próprio e sem dado pessoal na captura; imagem do título tem direito de imagem a avaliar.
- [ ] Descrição/topics do repositório e eventual canal de apoio (link ainda não definido).
