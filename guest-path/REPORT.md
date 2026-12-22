# Guest-path v194 — HLE/VFS/threads até o menu (offline, 2026-12-21)

Runner novo: `integration/runner/diag-runner-v194.cpp` (cópia evoluída do
v193, que **não foi apagado nem editado**). Lógica pura testável em
`guest-path/guest-hle-pure.h` (incluída pelo runner via caminho relativo
`../../guest-path/guest-hle-pure.h`). Nada em `extracted/`,
`renderer-draw/`, `integration/src|host` foi tocado. Sem aparelho, sem APK.

## ⚠️ Coordenador: build precisa de 3 ajustes (build.py fora da minha frente)

1. `RUNNER_SRC = INTEGRATION / "runner/diag-runner-v194.cpp"` e objeto
   `runner-v194.o` nos modos `sample`/`link` (hoje apontam p/ v193).
2. Traps filtrados, senão o link falha com 205 símbolos duplicados:
   rodar `python3 guest-path/filter-traps.py` (gera
   `build/patched/traps-v194.cpp` a partir do traps-v100 sem editar
   `extracted/`) e apontar `TRAPS_SRC` p/ ele.
3. O runner inclui `guest-path/guest-hle-pure.h` — manter o arquivo no repo.

## Auditoria HLE (evidência: `guest-path/audit_hle.py`)

Universo: imports referenciados pelo código gerado
(`arm64-labels.rMqvQ6/generated/ppc_recomp.*.cpp`) = **274**.

| Estado | v193 | v194 |
|---|---|---|
| Implementado no runner | 49 | 49 + 205 novos (abaixo) |
| Stub retorno fixo/noop/erro | 10 | ver "parciais" |
| Parcial (subconjunto, erro/exit fora) | 16 | reduzido (abaixo) |
| **Ausente = trap noreturn `_Exit(78)`** (`traps-v100.cpp`) | **200** | **2** |
| Definidos no runner (total) | 75 | 281 |

Ausentes restantes (SEH, sem semântica determinável offline):
`RtlCaptureContext`, `RtlUnwind` (+ `__C_specific_handler`, nem
referenciado). Se o guest chamar, morre com log nomeado do trap.

Stubs v193: `VdRetrainEDRAM{,Worker}`, `VdIsHSIOTrainingSucceeded`,
`VdSetSystemCommandBufferGpuIdentifierAddress`, `KiApcNormalRoutineNop`,
`XGetAVPack`, `XamUserGetSigninState`, `XamInputGetState`,
`NtQueryFullAttributesFile`, `VdCallGraphicsNotificationRoutines`.
Parciais v193: `XexLoadImage/GetModuleHandle/GetProcedureAddress/
UnloadImage`, `ObReferenceObjectByHandle`, `ExGetXConfigSetting`,
`RtlImageXexHeaderField`, `MmGetPhysicalAddress`, `Ke/NtWait*` (alertable
→ NOT_IMPLEMENTED), `ExCreateThread` (flags>1), `RtlRaiseException`,
`KeEnableFpuExceptions(1)` (exit), `XamNotifyCreateListener`,
`VdInitialize/ShutdownEngines`.

### O que o log antigo prova (runner-v191-captured.log, 1741 linhas)

Startup observado chama: alocação/eventos/threads, `XexLoadImage xam.xex`
+ ordinais XAM `0xAFF/0xB00/0xB0B` (party), `0xB10/0x305/0x30B/0x1BA/0x208`
(trap, nunca chamados), ordinais xboxkrnl `0x282–0x289` via
`XexGetProcedureAddress` com módulo 0 (erro, guest continuou),
`XamUserGetSigninState`×4 → 0 (l.167–170), `XamInputGetState`×4 → 1167
(l.171–174), `XamNotifyCreateListener`, `VdInitializeEngines` (l.216),
`ExGetXConfigSetting` vídeo (l.219), ring buffer, `VdQueryVideoMode`
1280×720, e **uma única** query de arquivo:
`NtQueryFullAttributesFile "ShaderDumpxe:\CompareBackEnds"` → miss (l.390).
**Nenhum** `NtCreateFile`/áudio/`VdSwap` foi alcançado antes do crash da
jump table — o caminho até o menu é inferido do conjunto referenciado,
não observado. Probabilidade de travar, em ordem: (1) file IO de assets
(200 traps incluíam todo o IO), (2) `VdSwap` no 1º present, (3) input/
sign-in presos em tela de espera, (4) áudio bloqueando, (5) timing
congelado, (6) UI/content/ rede no startup do menu.

## O que foi implementado na v194 (205 imports novos + correções)

- **File IO/VFS completo**: `NtCreateFile/OpenFile/ReadFile/WriteFile/
  QueryInformationFile/SetInformationFile/QueryVolumeInformationFile/
  QueryDirectoryFile/FlushBuffersFile/CancelIoFile/DeviceIoControlFile/
  DuplicateObject`, `ObCreate/DeleteSymbolicLink`, `IoDismount*` e
  share-access. `NtQueryFullAttributesFile` agora consulta o VFS de
  verdade (antes: miss sempre). IO síncrono, evento sinalizado,
  `IO_STATUS_BLOCK` preenchido, classes de info 4/5/6/9/14/16/17/34/35,
  set 4/10(rename)/13/14/19/20, volume 1/3/5, diretório 1/2/3/12.
  Paths: `game:`/`d:`/`\Device\Cdrom0`/`Harddisk0\Partition1` → raiz do
  jogo; `cache:`/`syscache:` → cache gravável; `save:`/`content:`/
  device com "Content" → save gravável; symbolic links do guest
  resolvidos; separadores `\`/`/`, componentes case-insensitive,
  `..` sem escapar da raiz. `ShaderDumpxe:` continua miss (debug).
  Logs: `GUEST_VFS_ROOT`, `GUEST_FILE_OPEN` (cap 500),
  `GUEST_FILE_MISSING <path>` 1× por path, `GUEST_SYMLINK`.
- **Present/pacing**: `VdSwap` (era trap = morte no 1º frame) vira
  fronteira com pacing ~60 Hz + log `VD_SWAP count=`; stubs nomeados
  `VdPersistDisplay/SetDisplayMode{,Override}/GetCurrentDisplayInformation/
  GetSystemCommandBuffer/InitializeScalerCommandBuffer/
  EnableDisableClockGating`.
- **Input/perfil local**: `XamInputGetState` user 0 = controle conectado
  neutro (packet monotônico, sem flood de log); `XamInputGetCapabilities/
  SetState/KeystrokeEx`; `XamUserGetSigninState` user 0 =
  SignedInLocally; `GetName` ("Player 1"), `GetXUID` (local fixo,
  `HLE_STUB`), `GetSigninInfo`, `CheckPrivilege`, `GetAgeGroup`,
  `AreUsersFriends`, `GetMembershipTier/OnlineCountry/DeviceContext`,
  `ReadProfileSettings`, `XamGetLanguage` (1=EN, consistente com o
  XConfig atual), `XamGetSystemVersion`, `XamGetExecutionId` (lê o
  optional header 0x40006 do XEX real).
- **Áudio que consome sem bloquear**: `XAudioSubmitRenderDriverFrame`
  com pacing de frame (5,33 ms), `Register/UnregisterRenderDriverClient`
  (callback **não** invocado — `HLE_STUB`; exigiria thread guest a
  187 Hz), speaker config, ducker, voice category volume; `XMA*` →
  E_FAIL nomeado; `XamVoice*` offline.
- **Timing/sync**: `KeDelayExecutionThread` (sleep real 100 ns),
  `NtYieldExecution`, `Ke/NtWaitForMultipleObjects{,Ex}` (any/all,
  timeout real), timers `NtCreateTimer/SetTimerEx/CancelTimer`
  (periódico, thread com lifetime seguro), spinlocks
  `Kf/KeAcquire/ReleaseSpinLock*` (recursão não trava), `KeInsertQueueDpc`
  (thread guest r3=dpc/r4=contexto; arg1/arg2 = `HLE_STUB`),
  `RtlTryEnterCriticalSection`, `KeQueryPerformanceCounter` (não
  importado hoje; consistente com a frequência já reportada) e
  **KeTimeStampBundle vivo**: antes 24 bytes zerados p/ sempre — espera
  baseada em tick nunca avançava. Thread atualiza
  interrupt/system/tick (u64 BE, tick em ns) a cada 1 ms, com flag de
  parada no fim do runner. Layout é hipótese da semântica pública Xenia.
- **Memória**: `ExAllocatePoolTypeWithTag/ExFreePool/XamAlloc/XamFree`
  (páginas guest zeradas), `MmQueryAllocationSize/AddressProtect/
  Statistics/MapIoSpace/SetAddressProtect`, `NtQueryVirtualMemory`
  (NOT_SUPPORTED nomeado).
- **Conteúdo/UI/overlapped**: enumerators vazios (`XamEnumerate` →
  259 NO_MORE_ITEMS), `XamContentCreateEx` cria `save/<root>`,
  `ContentClose/Delete/GetDeviceState` sucesso, thumbnail/device-data
  erro nomeado; `XamShow*UI` cancela na hora (1223) completando o
  overlapped p/ não esperar evento fantasma; `XamGetOverlappedResult`,
  `XMsg*`, `XamTask*`, `XamLoader*` (TerminateTitle encerra limpo),
  `XamSession*` erro nomeado.
- **Rede offline graciosa**: `NetDll_WSA*`/sockets → erro sem travar,
  `XNet*` sem link/não logado, QoS stub. Menu offline não pode depender
  de rede.
- **RTL/debug/crypto**: `DbgPrint` formatado, `DbgBreakPoint` ignorado
  com log, `sprintf/_snprintf` (args em r3–r10; stack args = `HLE_STUB`),
  `_vsnprintf` parcial, `RtlCompare/FillMemoryUlong`, `CompareStringN`,
  conversões Unicode ASCII, `UpcaseUnicodeChar`,
  `RtlTime{To,FieldsTo}Time`, SHA-1/256/384/512 completos
  (`XeCryptSha*`, contexto host-side por endereço), `XeKeys*` E_FAIL.
- **Correções em existentes**: traps XAM party/desconhecido retornam 0
  com `HLE_STUB` (antes `_Exit(78)`); `XexGetModuleHandle("xboxkrnl.exe")`
  conhecido + ordinal desconhecido → trap que retorna 0 logando;
  `RtlImageXexHeaderField` formato não-inline = header+offset;
  `VdCallGraphicsNotificationRoutines` seletor≠1 sem exit;
  `KeEnableFpuExceptions(1)` sem exit; `NtClose` cancela timer.
- Todo stub parcial loga `HLE_STUB <nome>` **uma vez** em vez de silêncio.

## Layout esperado no aparelho (p/ o teste dele)

Hoje o app só entrega `mapped_guest.bin` + `selected_title.xex` no
`filesDir` (`com.f1recomp`) — **nenhum asset chega ao runner**. A v194
deriva as raízes do diretório do XEX, sem precisar mudar Java/host:

```
filesDir/
  mapped_guest.bin        (já existe)
  selected_title.xex      (já existe)
  runner.log
  game/                   <- assets: estrutura original do título aqui
    default.xex           (cópia; o runner usa o selected_title.xex)
    <demais arquivos/pastas do jogo, nomes originais>
  save/                   (criado sob demanda, gravável)
  cache/                  (criado sob demanda, gravável)
  f1recomp.cfg            (opcional: game_dir=/save_dir=/cache_dir=)
```

Alternativas aceitas sem cfg: assets em `filesDir/F1 2013/` ou soltos no
próprio `filesDir` (raiz do jogo = filesDir). Env `F1_GAME_DIR/
F1_SAVE_DIR/F1_CACHE_DIR` sobrescreve (host/teste). Não invento nomes de
asset: o que faltar aparece como `GUEST_FILE_MISSING <path guest>` no
`runner.log` — é esse log que diz o próximo arquivo a colocar.

## Threads/vsync (conferido, sem editar integration/src)

- `WAIT_REG_MEM` (pm4.cpp): polling com deadline de **30 s** e depois
  erro que derruba o packet/worker. Se o guest espera fence que o
  renderer não sinaliza, são 30 s de ring parado + erro — risco do
  lado renderer, fora desta frente; registrar p/ o coordenador.
- `EVENT_WRITE_SHD` presentation counter: escreve contador monotônico
  no guest (fronteira de frame, sem vsync real) — guest não trava
  esperando apresentação; `VdSwap` da v194 adiciona o pacing do lado
  guest. Interrupt gráfico só via packet PM4 (sem vsync periódico):
  se o título espera interrupt de vblank p/ avançar, nada o gera hoje.
- Waits do guest têm timeout real e checkpoint de suspend; delay/yield/
  timers reais. `alertable` (APC) continua NOT_IMPLEMENTED (pré-existente).

## Validação (fato medido na VM)

- Compile-check NDK r27d, mesmos flags/includes do `build.py`:
  `diag-runner-v194.cpp` → objeto OK (788 KB), sem warnings novos
  (`-Wall -Wextra`: só 1 pré-existente na linha 543).
- Traps filtrados compilam; `llvm-nm`: **0 símbolos duplicados**
  runner × traps-filtrado.
- `guest-path/tests/test_guest_hle_pure.cpp` (host g++): **ALL PASS** —
  paths/devices/symlink/`..`, tempo NT ida-e-volta + weekday, SHA-1/256/
  384/512 vetores FIPS incl. update em pedaços e 1 MB.
- **Não** buildei APK nem link completo (coordenador), não toquei no
  aparelho. Frame de menu continua não provado: depende de assets no
  layout acima + guest passar do drain + draw do renderer.

## Riscos ordenados até o menu

1. **Assets ausentes no aparelho** no layout esperado → menu não carrega;
   `GUEST_FILE_MISSING` nomeia cada um.
2. **Fence/vsync**: WAIT_REG_MEM 30 s→erro; sem interrupt de vblank
   periódico; present sem vsync real (contador + pacing aproximam).
3. **Assinaturas incertas** (sem log p/ confirmar): `NtCreateFile`
   create_options fica na stack guest (diretório detectado por stat);
   `XamContentCreateEx`/enumerators; layout `XUSER_SIGNIN_INFO`;
   heurística de overlapped; callback XAudio nunca invocado (áudio
   pode ficar mudo/estagnado, menu não deve travar).
4. **SEH**: `RtlCaptureContext/RtlUnwind` ainda trap fatal se chamados.
5. **Input neutro sem botões reais**: menu pode renderizar mas não
   navegar (bridge Android é do host, fora desta frente).
6. WaitMultiple consome parcial em wait-all (semaphore/mutant sem peek);
   APC alertable não implementado.
7. KeTimeStampBundle: layout/tick em ns é hipótese (console usa outra
   frequência); se o guest misturar com constante própria, timing erra.
8. Idioma EN (consistente com startup provado); título PTBR pode pedir
   assets PT se um dia trocar p/ 9 — decisão dele, não mudei.
9. `sprintf` além de r10 e `_vsnprintf` va_list parciais; pool
   page-rounded desperdiça memória; `MmQueryStatistics` zerado.

## Arquivos

- `integration/runner/diag-runner-v194.cpp` (novo; v193 intacto)
- `guest-path/guest-hle-pure.h`, `guest-path/REPORT.md`
- `guest-path/audit_hle.py`, `guest-path/filter-traps.py`
- `guest-path/tests/test_guest_hle_pure.cpp`
