package com.f1recomp;

import java.io.File;
import java.io.IOException;
import java.io.RandomAccessFile;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.nio.MappedByteBuffer;
import java.nio.channels.FileChannel;

/**
 * Escritor do estado de entrada compartilhado com o processo :runner.
 *
 * <p>Contrato IPC (fixo): arquivo {@code filesDir/input.state}, 64 bytes
 * little-endian, mmap compartilhado com seqlock:</p>
 * <pre>
 * offset  0  u32  magic 0x4E493146 ("F1IN")
 * offset  4  u32  seq (impar = escrevendo, par = estavel)
 * offset  8  u16  buttons (bits XInput, constantes BUTTON_* abaixo)
 * offset 10  u8   lt  (0..255)
 * offset 11  u8   rt  (0..255)
 * offset 12  i16  lx  (-32768..32767)
 * offset 14  i16  ly  (positivo = cima, convencao XInput)
 * offset 16  i16  rx
 * offset 18  i16  ry  (positivo = cima)
 * offset 20  u32  reservado (zero)
 * offset 24  u64  timestamp_ms (System.currentTimeMillis da escrita)
 * offset 32..63   zero
 * </pre>
 *
 * <p>Protocolo do leitor (runner): ler seq; se impar, repetir; ler os
 * campos; reler seq; se mudou, repetir. O escritor incrementa seq para
 * impar, escreve os campos e incrementa para par.</p>
 *
 * <p>Sem fsync/force por update: os dois processos mapeiam a mesma pagina
 * do page cache, entao a escrita ja e visivel ao leitor sem flush para
 * disco. {@code force()} (msync) so seria necessario para durabilidade apos
 * crash do sistema, que nao importa para estado de controle. As barreiras
 * de ordenacao entre a escrita do seq e a dos campos sao feitas com
 * escritas volatile (release) entre as etapas, que em ARM emitem a barreira
 * store-store necessaria para o leitor nao ver campos novos com seq velho
 * (ou vice-versa).</p>
 *
 * <p>Se o mmap falhar (arquivo impossivel de mapear, FS exotico etc.), cai
 * para escrita direta no arquivo na mesma ordem seqlock (seq impar, campos,
 * seq par) em vez de crashar; nesse modo cada update faz 3 writes pequenos.
 * Se nem o arquivo puder ser aberto, o writer vira no-op silencioso
 * ({@link #isActive()} == false) e o jogo simplesmente nao recebe entrada.</p>
 *
 * <p>Thread-safe: {@link #update} e {@link #close} sao synchronized.
 * Sem dependencia de android.* de proposito: compila e testa em JVM puro.</p>
 */
public final class InputStateWriter {

    public static final int MAGIC = 0x4E493146; // "F1IN"
    public static final int STATE_SIZE = 64;
    public static final String FILE_NAME = "input.state";

    // Bits XInput (XINPUT_GAMEPAD.wButtons).
    public static final int BUTTON_DPAD_UP    = 0x0001;
    public static final int BUTTON_DPAD_DOWN  = 0x0002;
    public static final int BUTTON_DPAD_LEFT  = 0x0004;
    public static final int BUTTON_DPAD_RIGHT = 0x0008;
    public static final int BUTTON_START      = 0x0010;
    public static final int BUTTON_BACK       = 0x0020;
    public static final int BUTTON_LTHUMB     = 0x0040;
    public static final int BUTTON_RTHUMB     = 0x0080;
    public static final int BUTTON_LB         = 0x0100;
    public static final int BUTTON_RB         = 0x0200;
    public static final int BUTTON_A          = 0x1000;
    public static final int BUTTON_B          = 0x2000;
    public static final int BUTTON_X          = 0x4000;
    public static final int BUTTON_Y          = 0x8000;

    private final RandomAccessFile raf;
    private final FileChannel channel;
    private final MappedByteBuffer mapped; // null no fallback / no-op
    private final ByteBuffer scratch;      // so usado no fallback
    private int seq;                       // ultimo seq par publicado
    private boolean closed;
    @SuppressWarnings("unused")
    private volatile int fence;            // barreira release entre etapas

    /**
     * Abre (cria se preciso) {@code filesDir/input.state} com 64 bytes e
     * publica o estado neutro inicial. Nunca lanca excecao.
     */
    public InputStateWriter(File filesDir) {
        this(filesDir, false);
    }

    /** Hook de teste: forceFallback pula o mmap de proposito. */
    InputStateWriter(File filesDir, boolean forceFallback) {
        RandomAccessFile r = null;
        FileChannel ch = null;
        MappedByteBuffer map = null;
        try {
            if (filesDir != null) {
                if (!filesDir.exists()) filesDir.mkdirs();
                File f = new File(filesDir, FILE_NAME);
                r = new RandomAccessFile(f, "rw");
                if (r.length() != STATE_SIZE) r.setLength(STATE_SIZE);
                ch = r.getChannel();
                if (!forceFallback) {
                    map = ch.map(FileChannel.MapMode.READ_WRITE, 0, STATE_SIZE);
                    map.order(ByteOrder.LITTLE_ENDIAN);
                }
            }
        } catch (Throwable t) {
            // mmap indisponivel: tenta manter o arquivo p/ fallback; se nem
            // isso deu, segue no-op. Nunca crashar o app por causa de input.
            map = null;
            if (r == null) ch = null;
        }
        this.raf = r;
        this.channel = ch;
        this.mapped = map;
        this.scratch = ByteBuffer.allocate(STATE_SIZE).order(ByteOrder.LITTLE_ENDIAN);
        this.seq = 0;
        update(0, 0, 0, 0, 0, 0, 0);
    }

    /** true se ha arquivo (mmap ou fallback); false = writer no-op. */
    public boolean isActive() { return raf != null; }

    /** true se o caminho mmap esta em uso (false = fallback de arquivo). */
    public boolean isMmapActive() { return mapped != null; }

    /**
     * Publica um novo estado. Valores fora da faixa sao clampados
     * (buttons mascarado p/ 16 bits, triggers 0..255, thumbs
     * -32768..32767). Barato: 1 pagina mmap, sem alocacao, sem fsync.
     */
    public synchronized void update(int buttons, int lt, int rt,
                                    int lx, int ly, int rx, int ry) {
        if (closed || raf == null) return;
        buttons &= 0xFFFF;
        lt = clamp(lt, 0, 255);
        rt = clamp(rt, 0, 255);
        lx = clamp(lx, -32768, 32767);
        ly = clamp(ly, -32768, 32767);
        rx = clamp(rx, -32768, 32767);
        ry = clamp(ry, -32768, 32767);
        long now = System.currentTimeMillis();
        int odd = seq + 1;
        int even = seq + 2;
        try {
            if (mapped != null) {
                mapped.putInt(0, MAGIC);
                mapped.putInt(4, odd);
                fence = odd; // release: seq impar visivel antes dos campos
                writeFields(mapped, buttons, lt, rt, lx, ly, rx, ry, now);
                fence = even; // release: campos visiveis antes do seq par
                mapped.putInt(4, even);
                fence = even;
            } else {
                // Fallback: mesma ordem seqlock via writes posicionados.
                scratch.clear();
                scratch.putInt(0, MAGIC);
                scratch.putInt(4, odd);
                writeFields(scratch, buttons, lt, rt, lx, ly, rx, ry, now);
                raf.seek(0);
                raf.write(scratch.array(), 0, 8);       // magic + seq impar
                raf.write(scratch.array(), 8, STATE_SIZE - 8); // campos
                scratch.putInt(4, even);
                raf.seek(4);
                raf.write(scratch.array(), 4, 4);       // seq par
            }
            seq = even;
        } catch (IOException e) {
            // Disco cheio / arquivo removido: ignora este update, o proximo
            // tenta de novo. seq nao avanca; o leitor segue no estado velho.
        }
    }

    private static void writeFields(ByteBuffer b, int buttons, int lt, int rt,
                                    int lx, int ly, int rx, int ry, long now) {
        b.putShort(8, (short) buttons);
        b.put(10, (byte) lt);
        b.put(11, (byte) rt);
        b.putShort(12, (short) lx);
        b.putShort(14, (short) ly);
        b.putShort(16, (short) rx);
        b.putShort(18, (short) ry);
        b.putInt(20, 0);
        b.putLong(24, now);
        for (int i = 32; i < STATE_SIZE; i++) b.put(i, (byte) 0);
    }

    /**
     * Publica estado neutro (nada pressionado, p/ nao deixar acelerador
     * travado no runner) e fecha o arquivo. Idempotente.
     */
    public synchronized void close() {
        if (closed) return;
        update(0, 0, 0, 0, 0, 0, 0);
        closed = true;
        try { if (channel != null) channel.close(); } catch (IOException ignored) {}
        try { if (raf != null) raf.close(); } catch (IOException ignored) {}
    }

    private static int clamp(int v, int lo, int hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }
}
