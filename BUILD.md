# Build

> **Limite honesto:** o código do port (app/host/runner/renderer/xexgen)
> está neste repositório, mas o build completo do APK ainda **não é
> reproduzível só a partir dele**: as TUs PPC recompiladas geradas a
> partir do binário do título (seção C, ~283 MB) não foram publicadas —
> decisão pendente do mantenedor, ver `INCLUDE-EXCLUDE.md`. Quem tiver
> a própria cópia pode regenerá-las e apontar `F1_GENERATED_DIR`.

## Toolchain (versões usadas)

- Android NDK r27d (`27.3.13750724`), clang aarch64, ABI `arm64-v8a`,
  plataforma mínima API 24.
- Android SDK build-tools 35.0.0, platform android-35.
- Temurin JDK 17, CMake + Ninja, Python 3.
- Host de build: Linux x86-64. Compilar as ~405 TUs PPC leva ~19 min com
  2 jobs (RAM é o limite; 4 jobs não é seguro em máquina de ~8 GiB) +
  host/link/APK ~1 min. Total do zero ≈ 20 min.

## Etapas (script `build/build.py` deste repositório)

```sh
export ANDROID_NDK_HOME=<ndk r27d> ANDROID_HOME=<sdk> JAVA_HOME=<jdk17>
export F1_GENERATED_DIR=<TUs PPC geradas da sua cópia>   # seção C, fora do repo
python3 guest-path/filter-traps.py   # gera traps filtrado (imports já implementados no runner saem)
python3 build/build.py host          # libf1host.so + libf1lzx.so (CMake/Ninja, NDK)
python3 build/build.py ppc --jobs 2  # 403 TUs PPC + mapping + fragmentos (resumível)
python3 build/build.py link          # libf1runner.so
python3 build/build.py apk --runner build/out/libf1runner.so --apk-name <nome.apk>
```

Armadilhas conhecidas:

- `apk` sem `--runner` empacota runner antigo de backup — sempre passar
  o runner recém-linkado e conferir versão/hash do que entrou no APK.
- Mudança de ABI em header compartilhado exige rebuild limpo do host e
  do runner juntos; objeto velho linka e quebra em runtime.
- Assinatura: chave de debug gerada localmente pelo script quando
  ausente, com senha de `F1_DEBUG_KEYSTORE_PASSWORD` ou gerada e salva
  em arquivo local gitignored. **Nenhuma chave/keystore/senha entra no
  repositório** (ver `.gitignore`); quem buildar gera a própria e perde
  update por cima de APK assinado com outra chave — esperado.

## Testes offline (sem aparelho, sem arquivos do jogo)

- `validation/run-all.sh` — replay PM4 sintético, smokes, SPIR-V
  (`spirv-val --target-env vulkan1.1`), fixture lavapipe. Fixture
  sintética **não** é frame do jogo.
- `integration/run-host-tests.sh` — fixture de integração + wiring
  (bool/loop constants, mips, resolve writeback) em lavapipe.
- Testes do renderer: `backend_gates_test`, `shader_cf_test`,
  `texture_detile_test`, `draw_fixture_test`, `resolve_stash_test`.
- `xexgen/tests/run-tests.sh` — fixtures XEX2 **sintéticas** geradas por
  script (none/basic/LZX × AES/sem AES), bytes conferidos. Nenhum
  arquivo do título envolvido; as fixtures binárias não entram no repo,
  são regeneradas pelo script de teste.
- Checkers de dispatchers (jump tables absolutas e de offset): meta
  0 sites crus/não resolvidos nos padrões cobertos.

## Rodar (quando houver APK)

1. Instalar o APK (arm64, Vulkan 1.1).
2. No app, selecionar a pasta do jogo **da sua cópia** ou só o
   `default.xex`; o app copia para o armazenamento privado dele e gera
   a imagem mapeada sozinho (cache por hash do XEX).
3. Executar. HUD mostra seq/s, draws, PM4, estado do guest e último
   gate; log exportável pelo próprio app.

Nenhum arquivo do jogo é baixado, embutido ou distribuído pelo projeto.
