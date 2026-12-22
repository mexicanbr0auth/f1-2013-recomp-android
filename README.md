# F1 2013 Recomp — Android

Recompilação estática experimental do título de Xbox 360 **F1 2013** para
Android ARM64: código PPC recompilado para ARM64, HLE de kernel/XAM,
tradução PM4/Xenos → Vulkan 1.1 e controles touch. Alvo técnico genérico:
GPU Mali-G57 / SoC classe Helio G99, Vulkan 1.1, SPIR-V 1.3.

> **Sem arquivos do jogo.** Este repositório não contém e nunca conterá
> XEX, assets, vídeos, imagens mapeadas do guest nem qualquer arquivo do
> título. Quem testar precisa fornecer os arquivos da própria cópia; o app
> gera a imagem mapeada a partir do XEX selecionado pelo usuário.
> F1 2013 é marca dos respectivos detentores; projeto sem afiliação.

*Experimental static recompilation of the Xbox 360 title for Android
ARM64 (PPC→ARM64, kernel/XAM HLE, PM4/Xenos→Vulkan 1.1). No game files
are included or distributed; bring your own copy.*

## Estado real (rodada 39, 2026-12-22)

Números medidos, sem maquiagem. `seq/s` = sequências guest apresentadas
por segundo (não é FPS de gameplay).

| Marco | Estado | Evidência |
|---|---|---|
| Boot + loading reconhecível | ✅ VM (lavapipe) e aparelho | frame de loading com logo/spinner legíveis |
| Vídeo de abertura (sting) | ✅ aparelho | sting animando com som (v221); menu no aparelho só apareceu como fade fraco e a run congelou depois (seq 417 em 1471 s) |
| Menu renderizando + navegando | ✅ **VM** | GAME MODE / F1 2013 / YOUNG DRIVER TEST em tela cheia; START/A injetados selecionam e avançam |
| Menu no aparelho | ❌ ainda não | última run completa no aparelho não chegou ao menu navegável |
| Pace no aparelho | ⚠️ **1,07 seq/s** | trecho loading/legal da v225 (intervalo de 30 s), ~4,6× os 0,228 seq/s da v224 no mesmo trecho |
| Pace steady na VM | ⚠️ **~1,5–1,63 seq/s** | menu em lavapipe (software), rodada 39 |
| Meta | 🎯 **60 FPS no menu** | distância atual ~37–40× no steady da VM; meta não é prazo nem promessa |
| Cena pós-menu (Young Driver Test) | ⚠️ parcial | renderiza escura/espelhada em tiles na VM; gamma ainda em discriminação |
| Gameplay/corrida | ❌ não alcançado | nenhum frame de corrida ainda |

Build mais recente: **v231** (versionCode 231), apenas local — **não
instalada no aparelho** (aparelho segue na v225), portanto drain-event e
renderpass-merge ainda sem prova em GPU real (TBDR). Suítes offline da
rodada 39: todas PASS (fixture lavapipe ≠ frame do jogo).

## O que este commit inicial contém

Somente o pacote de documentação auditado: este README, `BUILD.md`,
`CONTRIBUTING.md`, `ISSUES.md`, `INCLUDE-EXCLUDE.md`,
`SCRUB-AUDIT.md`, `CHECKLIST-PUBLICACAO.md`, `LICENSES/` e `.gitignore`.

O código-fonte **ainda não** foi incluído: a árvore atual depende de
código PPC recompilado gerado a partir do binário do título (~283 MB de
TUs geradas + overrides), cuja publicação é decisão separada do mantenedor
(ver `INCLUDE-EXCLUDE.md`). Publicar docs primeiro evita vazar qualquer
arquivo do jogo ou dado pessoal por acidente.

## Arquitetura (resumo)

- **Guest PPC → ARM64**: TUs geradas por recompilador estático da família
  XenonRecomp (MIT, usado como especificação/ferramenta — ver `LICENSES/`),
  com dispatchers de jump table corrigidos por geradores próprios +
  checkers (0 sites crus nos checkers atuais).
- **HLE**: runner próprio implementa imports de kernel/XAM/XAudio/XInput,
  VFS `game:/save:/cache:`, threads/eventos/APC, áudio XAudio→AAudio,
  input touch via IPC mmap.
- **GPU**: parser PM4 próprio, tradutor de microcode Xenos → SPIR-V 1.3
  próprio (layouts de hardware conforme definições públicas do Xenia,
  BSD-3, como especificação — nenhum código do Xenia copiado), backend
  Vulkan 1.1 com host render target, resolve/EDRAM emulado, present com
  latch por fronteira de frame.
- **App Android**: Java nativo (sem WebView), seleção de pasta/XEX via
  SAF, geração da imagem mapeada no próprio app (xexgen: AES + LZX),
  HUD de depuração, controles touch, log exportável.

## Licenças

Terceiros creditados em `LICENSES/`. A licença do código/documentação
original deste projeto **ainda não foi escolhida** pelo mantenedor; até
lá, nenhum direito de redistribuição é concedido além do que as licenças
de terceiros já permitem sobre as partes deles.
