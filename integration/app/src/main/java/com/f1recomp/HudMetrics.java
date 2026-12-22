package com.f1recomp;

/**
 * Métricas do HUD de depuração — lógica pura, sem Android (testável offline
 * em integration/app/tests/HudMetricsTest.java).
 *
 * Fonte dos números: linhas do runner.log observadas pelo poller do app.
 * Os timestamps são o instante em que o app LEU a linha no log (poll de
 * 100 ms durante a execução), não o instante exato do present no runner.
 * Consequências honestas:
 *  - FPS/draws/s/PM4/s = contagem de eventos na janela móvel de 1 s:
 *    correto em agregado, com quantização de até ~100 ms nas bordas.
 *  - Frame time médio = (último - primeiro present da janela)/(n-1):
 *    o agrupamento por poll se cancela na soma, então a média é real.
 *  - Frame time "pior" = maior intervalo observado entre presents
 *    consecutivos: tem piso de granularidade do poll (~100 ms quando os
 *    presents chegam agrupados), serve para enxergar stall, não jitter fino.
 *
 * Thread: só a UI thread chama (o poller entrega lotes prontos).
 */
final class HudMetrics {
    static final long WINDOW_MS = 1000;
    static final long STALL_MS = 3000;
    static final int HISTORY_CAPACITY = 120;  // amostras a 4 Hz = 30 s

    // Totais da sessão de execução atual.
    long pm4Total;
    long drawTotal;
    long frameTotal;
    long vdSwapCount = -1;        // -1 = VD_SWAP ainda não logado
    int shaderDumpIgnored;        // sondagens benignas ShaderDumpxe:
    String presentInfo;           // "guest 1280x720 -> swap 1920x1080 · path"
    String lastGate;              // último PM4_DRAW_SKIPPED/WAIT/STALL_DIAG
    String lastEvent;             // última linha relevante resumida
    String lastAudioEvent;        // última linha XAUDIO_* (se existir)
    String lastInputEvent;        // última linha INPUT_IPC* (se existir)

    private long runStartMs = -1;
    private long lastProgressMs = -1;  // último PM4/draw/frame novo

    // Timestamps circulares p/ taxas na janela de 1 s. Se a taxa real passar
    // da capacidade dentro de 1 s, a taxa exibida satura na capacidade
    // (PM4 8192/s, draws 4096/s, frames 512/s — acima do plausível aqui).
    private final long[] pm4Times = new long[8192];
    private final long[] drawTimes = new long[4096];
    private final long[] frameTimes = new long[512];
    private int pm4Head, drawHead, frameHead;      // próximo índice a gravar
    private int pm4Count, drawCount, frameCount;   // válidos (<= capacidade)

    // Histórico p/ gráfico: FPS e frame time médio por amostra (4 Hz).
    private final float[] historyFps = new float[HISTORY_CAPACITY];
    private final float[] historyFrameMs = new float[HISTORY_CAPACITY];
    private int historyHead;
    private int historyCount;

    void reset(long nowMs) {
        pm4Total = drawTotal = frameTotal = 0;
        vdSwapCount = -1;
        shaderDumpIgnored = 0;
        presentInfo = null;
        lastGate = null;
        lastEvent = null;
        lastAudioEvent = null;
        lastInputEvent = null;
        runStartMs = nowMs;
        lastProgressMs = nowMs;
        pm4Head = drawHead = frameHead = 0;
        pm4Count = drawCount = frameCount = 0;
        historyHead = 0;
        historyCount = 0;
    }

    void onPm4(long nowMs) {
        pm4Total++;
        pm4Times[pm4Head] = nowMs;
        pm4Head = (pm4Head + 1) % pm4Times.length;
        if (pm4Count < pm4Times.length) pm4Count++;
        lastProgressMs = nowMs;
    }

    void onDraw(long nowMs) {
        drawTotal++;
        drawTimes[drawHead] = nowMs;
        drawHead = (drawHead + 1) % drawTimes.length;
        if (drawCount < drawTimes.length) drawCount++;
        lastProgressMs = nowMs;
    }

    void onFrame(long nowMs) {
        frameTotal++;
        frameTimes[frameHead] = nowMs;
        frameHead = (frameHead + 1) % frameTimes.length;
        if (frameCount < frameTimes.length) frameCount++;
        lastProgressMs = nowMs;
    }

    /** Eventos com timestamp em (now-WINDOW, now]. */
    private static int countInWindow(long[] times, int head, int count, long nowMs) {
        long cutoff = nowMs - WINDOW_MS;
        int n = 0;
        for (int i = 1; i <= count; i++) {
            long t = times[(head - i + times.length) % times.length];
            if (t <= cutoff) break;  // timestamps chegam em ordem crescente
            n++;
        }
        return n;
    }

    /** FPS real do jogo: presents na janela de 1 s. 0 sem present recente. */
    double fps(long nowMs) {
        return countInWindow(frameTimes, frameHead, frameCount, nowMs)
                * (1000.0 / WINDOW_MS);
    }

    double drawsPerSec(long nowMs) {
        return countInWindow(drawTimes, drawHead, drawCount, nowMs)
                * (1000.0 / WINDOW_MS);
    }

    double pm4PerSec(long nowMs) {
        return countInWindow(pm4Times, pm4Head, pm4Count, nowMs)
                * (1000.0 / WINDOW_MS);
    }

    /**
     * Frame time médio na janela (ms entre presents), ou -1 se menos de
     * 2 presents na janela. Telescópico: (último-primeiro)/(n-1).
     */
    double frameMsAvg(long nowMs) {
        long cutoff = nowMs - WINDOW_MS;
        long newest = -1, oldest = -1;
        int n = 0;
        for (int i = 1; i <= frameCount; i++) {
            long t = frameTimes[(frameHead - i + frameTimes.length) % frameTimes.length];
            if (t <= cutoff) break;
            if (newest < 0) newest = t;
            oldest = t;
            n++;
        }
        if (n < 2 || newest <= oldest) return -1;
        return (double) (newest - oldest) / (n - 1);
    }

    /**
     * Maior intervalo observado entre presents consecutivos dentro da
     * janela (ms), ou -1 se menos de 2 presents. Piso de granularidade
     * do poll — ver cabeçalho da classe.
     */
    double frameMsWorst(long nowMs) {
        long cutoff = nowMs - WINDOW_MS;
        long prev = -1;
        double worst = -1;
        for (int i = 1; i <= frameCount; i++) {
            long t = frameTimes[(frameHead - i + frameTimes.length) % frameTimes.length];
            if (t <= cutoff) break;
            if (prev >= 0) worst = Math.max(worst, (double) (prev - t));
            prev = t;
        }
        return worst;
    }

    /** Segundos desde o último progresso (PM4/draw/frame novo); -1 sem run. */
    double secondsSinceProgress(long nowMs) {
        if (lastProgressMs < 0) return -1;
        return Math.max(0, nowMs - lastProgressMs) / 1000.0;
    }

    /** Estacionado: executando e >3 s sem nenhum progresso. */
    boolean stalled(long nowMs) {
        return runStartMs >= 0 && lastProgressMs >= 0
                && nowMs - lastProgressMs > STALL_MS;
    }

    /** Amostra p/ gráfico (chamar a ~4 Hz durante a execução). */
    void sampleHistory(long nowMs) {
        historyFps[historyHead] = (float) fps(nowMs);
        double avg = frameMsAvg(nowMs);
        historyFrameMs[historyHead] = avg < 0 ? 0f : (float) avg;
        historyHead = (historyHead + 1) % HISTORY_CAPACITY;
        if (historyCount < HISTORY_CAPACITY) historyCount++;
    }

    int historySize() { return historyCount; }

    /** i=0 é a amostra mais antiga. */
    float historyFpsAt(int i) {
        return historyFps[(historyHead - historyCount + i + HISTORY_CAPACITY)
                % HISTORY_CAPACITY];
    }

    float historyFrameMsAt(int i) {
        return historyFrameMs[(historyHead - historyCount + i + HISTORY_CAPACITY)
                % HISTORY_CAPACITY];
    }

    // ---------- parsing puro de linhas do runner.log ----------

    /** Sondagem benigna conhecida: o guest testa ShaderDumpxe: e segue. */
    static boolean isBenignShaderDump(String line) {
        return line.contains("GUEST_FILE_MISSING") && line.contains("ShaderDumpxe:");
    }

    /**
     * "PM4_DRAW_PRESENTED path=%s sequence=%llu guest=%ux%u@%d,%d ->
     *  dst_rect=%ux%u@%d,%d swapchain=%ux%u transfer_dst=%d"
     * -> "guest 1280x720 -> swap 1920x1080 · path" (null se não parsear).
     */
    static String parsePresentInfo(String line) {
        String path = tokenAfter(line, "path=");
        String guest = tokenAfter(line, "guest=");
        String swap = tokenAfter(line, "swapchain=");
        if (guest == null || swap == null) return null;
        int at = guest.indexOf('@');
        if (at > 0) guest = guest.substring(0, at);
        StringBuilder sb = new StringBuilder();
        sb.append("guest ").append(guest).append(" -> swap ").append(swap);
        if (path != null && !path.isEmpty()) sb.append(" · ").append(path);
        return sb.toString();
    }

    /** "VD_SWAP count=%llu ..." -> count, ou -1 se não parsear. */
    static long parseVdSwapCount(String line) {
        String value = tokenAfter(line, "VD_SWAP count=");
        if (value == null) return -1;
        try {
            return Long.parseLong(value);
        } catch (NumberFormatException e) {
            return -1;
        }
    }

    /** Token (sem espaços) logo após a chave, ou null. */
    private static String tokenAfter(String line, String key) {
        int start = line.indexOf(key);
        if (start < 0) return null;
        start += key.length();
        int end = start;
        while (end < line.length()) {
            char c = line.charAt(end);
            if (c == ' ' || c == '\t' || c == '\r' || c == '\n') break;
            end++;
        }
        return end > start ? line.substring(start, end) : null;
    }

    /** Linha resumida p/ HUD/watchdog: trim + teto de caracteres. */
    static String summarize(String line, int maxChars) {
        String s = line.trim();
        if (s.length() <= maxChars) return s;
        return s.substring(0, Math.max(0, maxChars - 1)) + "…";
    }
}
