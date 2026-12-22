# Controles touch — integração

Arquivos novos (rodada 6), todos em `src/main/java/com/f1recomp/`:

- `InputStateWriter.java` — escritor IPC `filesDir/input.state` (64 B LE, mmap + seqlock). Sem `android.*`.
- `TouchMath.java` — matemática pura (deadzone/clamp/pedal). Sem `android.*`.
- `TouchControlsView.java` — overlay ghost Ultra Minimal, multi-touch real.
- `tests/TouchControlsTest.java` — teste JVM puro (fora do APK).

## ⚠️ build.py

`build/build.py` lista as fontes Java explicitamente (só `MainActivity.java` e
`RunnerService.java`). O integrador precisa adicionar os 3 arquivos novos à
chamada do `javac` (ou trocar por glob de `com/f1recomp/*.java`), senão a
integração não compila.

## Snippet p/ MainActivity

Campos: `private InputStateWriter inputWriter; private TouchControlsView touchControls;`

No `onCreate`, logo antes de `setContentView(root)` (overlay por cima da
SurfaceView e do painel; ordem z = ordem de `addView`):

```java
inputWriter = new InputStateWriter(getFilesDir());
touchControls = new TouchControlsView(this, inputWriter);
touchControls.setControlsVisible(false); // aparece quando o runner iniciar
root.addView(touchControls, new FrameLayout.LayoutParams(-1, -1));
```

Toggle (ex.: ao iniciar/parar o runner, ou botão no painel):

```java
touchControls.setControlsVisible(!touchControls.isControlsVisible());
```

Ciclo de vida: `onPause` → `touchControls.releaseAll();`
`onDestroy` → `inputWriter.close();` (zera o estado, sem acelerador travado).

Notas:

- Começar oculto é importante: com os controles visíveis, LB/RB/BACK/START
  ficam sobre o painel de setup. Mesmo visíveis, toque em área vazia sem dedo
  ativo retorna `false` e o painel por baixo continua clicável.
- O pill **OCULTAR** (topo central) esconde os controles e zera o estado;
  quem integra precisa de um caminho p/ mostrar de novo (toggle acima).
  Callback opcional: `touchControls.setOnVisibilityToggleListener(...)`.
- Criar o writer **antes** de iniciar o runner: o construtor já cria o
  arquivo com 64 B e publica estado neutro, então o runner pode mapear
  `input.state` na inicialização sem corrida de criação.

## Layout (paisagem; escala pela menor dimensão, centro livre)

| Controle | Posição | Saída |
|---|---|---|
| Analógico esquerdo | baixo-esquerda, grande | `lx/ly` (só thumb, não gera D-pad) |
| D-pad | esquerda, acima do analógico | `DPAD_*` (menu) |
| Pedal LT (freio) | baixo-direita, esquerdo dos dois | `lt` analógico |
| Pedal RT (acelerador) | baixo-direita, canto | `rt` analógico |
| A/B/X/Y | losango acima dos pedais | `A/B/X/Y` |
| LB / RB | cantos superiores | `LB/RB` |
| BACK / START | topo central | `BACK/START` |
| Analógico direito | entre centro e pedal LT (só tela larga ≥1,2×) | `rx/ry` |
| OCULTAR | pill pequeno sob BACK/START | esconde overlay |

`LTHUMB/RTHUMB` não mapeados (sem clique de analógico).

## Mapeamento botão → bit XInput

`DPAD_UP 0x0001, DPAD_DOWN 0x0002, DPAD_LEFT 0x0004, DPAD_RIGHT 0x0008,
START 0x0010, BACK 0x0020, LTHUMB 0x0040, RTHUMB 0x0080, LB 0x0100,
RB 0x0200, A 0x1000, B 0x2000, X 0x4000, Y 0x8000`
(constantes `InputStateWriter.BUTTON_*`). Triggers 0..255, thumbs
-32768..32767 com `ly/ry` positivo = cima.

## Decisões

- **Pedal analógico por posição vertical** (não rampa): topo do pedal = 255,
  base = piso 80 (`TouchMath.TRIGGER_MIN_PRESSED`), deslizar p/ cima aumenta,
  p/ baixo alivia, soltar = 0. Preenchimento desenhado no pedal mostra o
  valor. Valor é função pura da posição do dedo: sem timer, previsível,
  testável. Toque no meio do pedal ≈ 128 — p/ acelerador total, tocar na
  metade de cima.
- **Captura por pointerId**: cada controle segue seu dedo até UP/CANCEL;
  botão continua pressionado se o dedo deslizar p/ fora; analógico/pedal
  seguem com clamp. Segundo dedo no mesmo controle é ignorado.
- **Deadzone radial 0,14** com reescala (sem salto ao sair da deadzone);
  magnitude clampada em 1 além da borda.
- **IPC**: mmap compartilhado, seqlock (seq ímpar = escrevendo, par =
  estável, +2 por update), barreiras via escrita volatile entre etapas,
  **sem fsync/force por update** (mesma página do page cache nos dois
  processos; durabilidade não importa p/ estado de controle). Se o mmap
  falhar, fallback p/ escrita de arquivo na mesma ordem seqlock; se nem o
  arquivo abrir, writer vira no-op (não crasha). `update()` clampa tudo.
- **Visual**: círculos/pills brancos translúcidos, borda fina, label texto,
  pressionado mais opaco. Sem gradiente, sem blur, sem emoji, sem alocação
  em `onDraw`/`onTouchEvent` — leve p/ Mali-G57.
- Publicação com dedupe: `update()` só é chamado quando o estado muda.

## Teste offline

```sh
javac --release 8 -d /tmp/touch-test \
  integration/app/src/main/java/com/f1recomp/InputStateWriter.java \
  integration/app/src/main/java/com/f1recomp/TouchMath.java \
  integration/app/tests/TouchControlsTest.java
java -cp /tmp/touch-test com.f1recomp.TouchControlsTest
# PASS TouchControlsTest (155 checks)
```

Cobre: deadzone/clamp/thumb/pedal, formato IPC byte a byte (offsets, magic
`F1IN` LE, seq +2, timestamp, cauda zero, clamp, close zerando) nos modos
mmap e fallback, leitor seqlock concorrente (20k updates sem leitura
rasgada) e writer no-op. `TouchControlsView` compila contra
`android-35/android.jar` com `--release 8` (verificado); comportamento em
aparelho ainda não testado.
