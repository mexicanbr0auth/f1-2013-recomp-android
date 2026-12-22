package com.f1recomp;

import java.io.File;
import java.io.RandomAccessFile;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.MappedByteBuffer;
import java.nio.channels.FileChannel;
import java.nio.file.Files;

/**
 * Teste offline (JVM puro, sem android.jar) da matematica dos controles
 * touch e do formato IPC de 64 bytes do InputStateWriter.
 *
 * Rodar:
 *   javac --release 8 -d /tmp/touch-test \
 *     integration/app/src/main/java/com/f1recomp/InputStateWriter.java \
 *     integration/app/src/main/java/com/f1recomp/TouchMath.java \
 *     integration/app/tests/TouchControlsTest.java
 *   java -cp /tmp/touch-test com.f1recomp.TouchControlsTest
 */
public final class TouchControlsTest {

    private static int checks;

    private static void check(boolean cond, String what) {
        checks++;
        if (!cond) throw new AssertionError("FALHOU: " + what);
    }

    private static void checkNear(float actual, float expected, float eps,
                                  String what) {
        check(Math.abs(actual - expected) <= eps,
                what + " (esperado " + expected + ", veio " + actual + ")");
    }

    public static void main(String[] args) throws Exception {
        testTouchMath();
        testIpcFormat(false); // mmap
        testIpcFormat(true);  // fallback escrita de arquivo
        testSeqlockConcurrency();
        testWriterNoop();
        System.out.println("PASS TouchControlsTest (" + checks + " checks)");
    }

    // ------------------------------------------------------------ TouchMath

    private static void testTouchMath() {
        float[] out = new float[2];
        float dz = TouchMath.STICK_DEADZONE;

        // Centro e dentro da deadzone = zero.
        TouchMath.stickVector(0, 0, 100, dz, out);
        check(out[0] == 0f && out[1] == 0f, "stick centro zero");
        TouchMath.stickVector(10, 0, 100, dz, out); // mag 0.10 < dz 0.14
        check(out[0] == 0f && out[1] == 0f, "stick dentro da deadzone zero");

        // Borda direita = 1; alem da borda clampa em 1 (direcao mantida).
        TouchMath.stickVector(100, 0, 100, dz, out);
        checkNear(out[0], 1f, 0.001f, "stick borda direita");
        checkNear(out[1], 0f, 0.001f, "stick borda direita y");
        TouchMath.stickVector(300, 0, 100, dz, out);
        checkNear(out[0], 1f, 0.001f, "stick alem da borda clampa");

        // Logo fora da deadzone: valor pequeno, sem salto.
        TouchMath.stickVector(15, 0, 100, dz, out); // mag 0.15
        check(out[0] > 0f && out[0] < 0.05f,
                "stick logo fora da deadzone sem salto: " + out[0]);

        // Diagonal normalizada: magnitude final 1, componentes iguais.
        TouchMath.stickVector(100, 100, 100, dz, out);
        checkNear(out[0], out[1], 0.001f, "stick diagonal simetrica");
        checkNear((float) Math.hypot(out[0], out[1]), 1f, 0.001f,
                "stick diagonal magnitude 1");

        // Raio invalido nao crasha.
        TouchMath.stickVector(50, 50, 0, dz, out);
        check(out[0] == 0f && out[1] == 0f, "stick raio zero");

        // thumb: bordas simetricas, centro, clamp.
        check(TouchMath.thumb(0f) == 0, "thumb centro");
        check(TouchMath.thumb(1f) == 32767, "thumb max");
        check(TouchMath.thumb(-1f) == -32768, "thumb min");
        check(TouchMath.thumb(2f) == 32767, "thumb clamp cima");
        check(TouchMath.thumb(-2f) == -32768, "thumb clamp baixo");
        check(TouchMath.thumb(0.5f) == 16384, "thumb meio: " + TouchMath.thumb(0.5f));
        check(TouchMath.thumb(Float.NaN) == 0, "thumb NaN zero");

        // Pedal: topo 255, base piso, meio ~128, fora clampa, solto zero.
        check(TouchMath.triggerFromPedalY(0, 0, 200, true) == 255, "pedal topo 255");
        check(TouchMath.triggerFromPedalY(200, 0, 200, true)
                == TouchMath.TRIGGER_MIN_PRESSED, "pedal base piso");
        check(TouchMath.triggerFromPedalY(100, 0, 200, true) == 128,
                "pedal meio 128: " + TouchMath.triggerFromPedalY(100, 0, 200, true));
        check(TouchMath.triggerFromPedalY(-50, 0, 200, true) == 255,
                "pedal acima do topo clampa 255");
        check(TouchMath.triggerFromPedalY(500, 0, 200, true)
                == TouchMath.TRIGGER_MIN_PRESSED, "pedal abaixo da base piso");
        check(TouchMath.triggerFromPedalY(0, 0, 200, false) == 0, "pedal solto zero");
        check(TouchMath.triggerFromPedalY(50, 100, 100, true) == 0,
                "pedal altura zero nao crasha");
        checkNear(TouchMath.pedalFillFraction(255), 1f, 0.001f, "fill 255");
        checkNear(TouchMath.pedalFillFraction(0), 0f, 0.001f, "fill 0");
        checkNear(TouchMath.pedalFillFraction(999), 1f, 0.001f, "fill clamp");
    }

    // --------------------------------------------------------- formato IPC

    private static ByteBuffer readState(File dir) throws Exception {
        byte[] raw = Files.readAllBytes(new File(dir, "input.state").toPath());
        check(raw.length == 64, "input.state tem 64 bytes: " + raw.length);
        return ByteBuffer.wrap(raw).order(ByteOrder.LITTLE_ENDIAN);
    }

    private static void testIpcFormat(boolean forceFallback) throws Exception {
        String mode = forceFallback ? "fallback" : "mmap";
        File dir = Files.createTempDirectory("f1-input-test").toFile();
        InputStateWriter w = new InputStateWriter(dir, forceFallback);
        check(w.isActive(), mode + ": writer ativo");
        check(w.isMmapActive() == !forceFallback, mode + ": caminho esperado");

        // Estado inicial neutro publicado no construtor.
        ByteBuffer b = readState(dir);
        check(b.getInt(0) == 0x4E493146, mode + ": magic F1IN");
        check((b.getInt(4) & 1) == 0, mode + ": seq inicial par");
        check(b.getShort(8) == 0 && b.get(10) == 0 && b.get(11) == 0,
                mode + ": estado inicial neutro");
        int seq0 = b.getInt(4);

        long before = System.currentTimeMillis();
        int buttons = InputStateWriter.BUTTON_A | InputStateWriter.BUTTON_RB
                | InputStateWriter.BUTTON_DPAD_UP;
        w.update(buttons, 90, 255, -32768, 32767, 12345, -12345);
        b = readState(dir);
        check(b.getInt(0) == 0x4E493146, mode + ": magic apos update");
        check(b.getInt(4) == seq0 + 2, mode + ": seq avanca de 2 em 2 ("
                + seq0 + " -> " + b.getInt(4) + ")");
        check((b.getShort(8) & 0xFFFF) == buttons,
                mode + ": buttons offset 8: " + Integer.toHexString(b.getShort(8) & 0xFFFF));
        check((b.get(10) & 0xFF) == 90, mode + ": lt offset 10");
        check((b.get(11) & 0xFF) == 255, mode + ": rt offset 11");
        check(b.getShort(12) == -32768, mode + ": lx offset 12");
        check(b.getShort(14) == 32767, mode + ": ly offset 14");
        check(b.getShort(16) == 12345, mode + ": rx offset 16");
        check(b.getShort(18) == -12345, mode + ": ry offset 18");
        check(b.getInt(20) == 0, mode + ": reservado offset 20 zero");
        long ts = b.getLong(24);
        check(ts >= before && ts <= System.currentTimeMillis(),
                mode + ": timestamp_ms offset 24 plausivel: " + ts);
        for (int i = 32; i < 64; i++) {
            check(b.get(i) == 0, mode + ": cauda zero offset " + i);
        }
        // Bytes crus little-endian do magic: 46 31 49 4E ("F1IN").
        check(b.get(0) == 0x46 && b.get(1) == 0x31
                && b.get(2) == 0x49 && b.get(3) == 0x4E,
                mode + ": magic bytes LE F1IN");

        // Clamp de valores fora da faixa.
        w.update(0x1FFFF, -5, 999, -99999, 99999, 0, 0);
        b = readState(dir);
        check((b.getShort(8) & 0xFFFF) == 0xFFFF, mode + ": buttons mascara 16 bits");
        check((b.get(10) & 0xFF) == 0, mode + ": lt clamp 0");
        check((b.get(11) & 0xFF) == 255, mode + ": rt clamp 255");
        check(b.getShort(12) == -32768, mode + ": lx clamp min");
        check(b.getShort(14) == 32767, mode + ": ly clamp max");

        // close() zera o estado (sem acelerador travado) e e idempotente.
        int seqBeforeClose = b.getInt(4);
        w.close();
        w.close();
        b = readState(dir);
        check(b.getShort(8) == 0 && b.get(10) == 0 && b.get(11) == 0
                && b.getShort(12) == 0 && b.getShort(14) == 0,
                mode + ": close zera estado");
        check(b.getInt(4) == seqBeforeClose + 2 && (b.getInt(4) & 1) == 0,
                mode + ": close publica seq par novo");
        // Update apos close e ignorado, sem crash.
        w.update(buttons, 255, 255, 1, 1, 1, 1);
        b = readState(dir);
        check(b.getShort(8) == 0, mode + ": update apos close ignorado");
    }

    /**
     * Leitor seqlock concorrente (como o runner fara): enquanto o escritor
     * publica estados consistentes (lx == buttons & 0x3FFF, rt == lt),
     * nenhuma leitura estavel pode vir rasgada.
     */
    private static void testSeqlockConcurrency() throws Exception {
        File dir = Files.createTempDirectory("f1-input-race").toFile();
        final InputStateWriter w = new InputStateWriter(dir);
        check(w.isMmapActive(), "race: mmap ativo");
        final int iterations = 20000;
        final Throwable[] failure = new Throwable[1];

        Thread reader = new Thread(new Runnable() {
            @Override public void run() {
                try {
                    RandomAccessFile raf = new RandomAccessFile(
                            new File(dir, "input.state"), "r");
                    MappedByteBuffer map = raf.getChannel().map(
                            FileChannel.MapMode.READ_ONLY, 0, 64);
                    map.order(ByteOrder.LITTLE_ENDIAN);
                    int stableReads = 0;
                    long deadline = System.currentTimeMillis() + 10000;
                    while (stableReads < 500
                            && System.currentTimeMillis() < deadline) {
                        int seq1 = map.getInt(4);
                        if ((seq1 & 1) != 0) continue;
                        int buttons = map.getShort(8) & 0xFFFF;
                        int lt = map.get(10) & 0xFF;
                        int rt = map.get(11) & 0xFF;
                        int lx = map.getShort(12);
                        int seq2 = map.getInt(4);
                        if (seq1 != seq2) continue; // rasgou: tenta de novo
                        stableReads++;
                        if (buttons != 0) { // 0 = estado inicial/final neutro
                            if (lx != (buttons & 0x3FFF) || lt != rt) {
                                throw new AssertionError(
                                        "leitura rasgada: buttons=" + buttons
                                        + " lx=" + lx + " lt=" + lt + " rt=" + rt);
                            }
                        }
                    }
                    raf.close();
                    if (stableReads < 500) {
                        throw new AssertionError("poucas leituras estaveis: "
                                + stableReads);
                    }
                } catch (Throwable t) {
                    failure[0] = t;
                }
            }
        });
        reader.start();
        for (int i = 1; i <= iterations; i++) {
            int v = i & 0x3FFF;
            if (v == 0) v = 1;
            w.update(v, i & 0xFF, i & 0xFF, v, 0, 0, 0);
        }
        reader.join(15000);
        check(!reader.isAlive(), "race: leitor terminou");
        if (failure[0] != null) throw new AssertionError("race: " + failure[0]);
        check(true, "race: nenhuma leitura estavel rasgada em "
                + iterations + " updates");
        w.close();
    }

    private static void testWriterNoop() {
        // filesDir nulo / impossivel: no-op sem crash.
        InputStateWriter w = new InputStateWriter(null);
        check(!w.isActive(), "noop: inativo com filesDir null");
        w.update(0xFFFF, 255, 255, 1, 1, 1, 1);
        w.close();
        check(true, "noop: update/close sem crash");
    }
}
