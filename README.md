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

## O que este repositório contém

Código-fonte do port (seção B), publicado em 2026-12-22:

- `integration/` — app Android Java nativo (SAF, HUD, controles touch),
  host Vulkan, runner HLE (kernel/XAM/XAudio/XInput, VFS, PM4, present).
- `renderer-draw/` — tradutor de microcode Xenos → SPIR-V 1.3 e backend
  Vulkan 1.1 próprios, com testes.
- `xenos-vulkan/` — base PM4/guest ring/memória e primitivas Vulkan.
- `xexgen/` — gera a imagem mapeada a partir do XEX **do usuário**
  (AES + LZX; fixtures de teste são sintéticas e regeneradas por script,
  nenhum arquivo do título).
- `guest-path/`, `tests-crash/`, `validation/` — HLE pura, testes e
  harness offline (fixture sintética não é frame do jogo).
- `tools/` — geradores e checkers de dispatchers de jump table.
- `generated/` — seção C completa (ver abaixo): TUs PPC geradas,
  overrides, mapping/fragmentos, headers smoke e SIMDe (MIT).
- `build/build.py` — build sanitizado: toolchain por variáveis de
  ambiente (`ANDROID_NDK_HOME`, `ANDROID_HOME`, `JAVA_HOME`), chave de
  debug gerada localmente, nenhuma chave/senha no repo.

## Seção C — TUs geradas (publicada em 2026-12-22)

`generated/` traz o conjunto completo e editável que o build usa:

- 403 TUs PPC recompiladas (`ppc_recomp.0.cpp` … `ppc_recomp.402.cpp`)
  + `ppc_func_mapping.cpp` + headers (`ppc_config.h`, `ppc_context.h`,
  `ppc_recomp_shared.h`) — código gerado a partir do executável do
  título por recompilador estático da família XenonRecomp.
- `generated/overrides/` — 132 TUs efetivas com correções de jump
  table/VMX128 (round8/10/15/16/20/22) + mapping e fragmentos da
  rodada 20; `build/build.py` (`OVERRIDE_SRC`) diz qual arquivo vale
  para cada TU. Editar override = editar o arquivo que compila.
- `generated/patches/` + `generated/audit/` — override 336, diffs da
  TU 330 e override 339 usados pelo build.
- `generated/smoke/` (headers de runtime guest) e `generated/simde/`
  (SIMDe, MIT, com `COPYING`).

Nenhum arquivo do jogo (XEX/assets/vídeos/imagem mapeada) está aqui —
o usuário fornece a própria cópia. O pacote `dev-prebuilt` em
Releases continua útil para testar sem compilar as ~405 TUs.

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
