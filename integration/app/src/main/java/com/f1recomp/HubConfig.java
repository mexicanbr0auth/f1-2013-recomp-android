package com.f1recomp;

import java.util.Locale;

/**
 * Hub de configurações (v235): modelo puro, sem Android, testável na JVM.
 *
 * Persistência: {@code filesDir/hub.cfg} (key=value), escrito pelo app a
 * cada mudança. Quem lê de verdade é o processo :runner: o host nativo
 * ({@code nativeRun}) lê o hub.cfg ANTES de criar a surface/swapchain e de
 * carregar o runner, traduz cada chave da whitelist para a env flag que o
 * código já usa (setenv/unsetenv) e loga {@code HUB_CONFIG ...} no
 * runner.log. Valores nativos aplicam na próxima execução; HUD/controles
 * aplicam na hora. Defaults = comportamento seguro atual (r54 default ON,
 * desc_memo/pipe/translate opt-in OFF). Volume vai também p/ audio.cfg
 * (formato que o runner já lê).
 */
public final class HubConfig {
    public String preset = "equilibrado";      // equilibrado|maximo|compatibilidade|personalizado
    public String presentMode = "auto";       // auto|fifo_relaxed|fifo
    public boolean presentOnLatch = true;     // F1_R54E_PRESENT_ON_LATCH
    public boolean latchDefer = true;         // F1_R54E_LATCH_DEFER
    public int swapchainImages = 3;           // F1_R54E_SWAPCHAIN_IMAGES (2..4)
    public String presentRes = "native";      // native|1920x1080|1280x720|960x540
    public boolean texGpuCopy = true;         // F1_R53_TEX_GPU_COPY
    public boolean texFast = true;            // F1_R52_TEX_FAST
    public boolean attrSmall = true;          // F1_R54_ATTR_SMALL_CACHE
    public boolean fpOne = false;             // F1_R54_FP_ONE opt-in OFF (r54int: 1 amostra nao paga; device v235 provou regressao)
    public boolean hookDedup = true;          // F1_R54_HOOK_DEDUP
    public boolean lazyFused = true;          // F1_R54_LAZY_FUSED
    public boolean ssboSmallmap = true;       // F1_R54_SSBO_SMALLMAP
    public boolean tfCache = true;            // F1_R54_TF_MEMO_POPULATE+STABLE_WINDOW
    public boolean descMemo = false;          // F1_R54_DESC_MEMO (opt-in, neutro medido)
    public boolean pipeCache = false;         // F1_R50_PIPE_CACHE_PATH (opt-in)
    public boolean translateCache = false;    // F1_R50_TRANSLATE_CACHE_PATH (opt-in)
    public boolean diagTiming = false;        // F1_DIAG_TIMING (presença da env)
    public boolean controlsOnStart = true;
    public int controlsOpacity = 100;         // 40..100 (%)
    public int volume = 100;                  // 0..100 (%) -> audio.cfg
    public boolean hudOnStart = true;
    public boolean logOnStart = false;

    /** Aplica um preset sobre as chaves nativas (visível nas linhas do hub). */
    public void applyPreset(String name) {
        preset = name;
        switch (name) {
            case "maximo":
                presentMode = "auto"; presentOnLatch = true; latchDefer = true;
                swapchainImages = 3;
                texGpuCopy = texFast = attrSmall = hookDedup = true; fpOne = false;
                lazyFused = ssboSmallmap = tfCache = true;
                descMemo = true; pipeCache = true; translateCache = true;
                diagTiming = false;
                break;
            case "compatibilidade":
                // Rollback r54/legado: desfaz presenter novo e caches novos.
                // Pode trazer o flicker de volta — é p/ diagnosticar.
                presentMode = "fifo"; presentOnLatch = false; latchDefer = false;
                swapchainImages = 2;
                texGpuCopy = false; texFast = true; attrSmall = false;
                fpOne = false; hookDedup = false;
                lazyFused = false; ssboSmallmap = false; tfCache = false;
                descMemo = false; pipeCache = false; translateCache = false;
                break;
            default: // equilibrado = defaults seguros atuais
                preset = "equilibrado";
                presentMode = "auto"; presentOnLatch = true; latchDefer = true;
                swapchainImages = 3;
                texGpuCopy = texFast = attrSmall = hookDedup = true; fpOne = false;
                lazyFused = ssboSmallmap = tfCache = true;
                descMemo = false; pipeCache = false; translateCache = false;
                diagTiming = false;
                break;
        }
    }

    public void markCustom() { preset = "personalizado"; }

    private static boolean bool(String v, boolean dflt) {
        if ("1".equals(v) || "true".equals(v)) return true;
        if ("0".equals(v) || "false".equals(v)) return false;
        return dflt;
    }

    private static int clampInt(String v, int lo, int hi, int dflt) {
        try {
            int n = Integer.parseInt(v.trim());
            return Math.max(lo, Math.min(hi, n));
        } catch (Exception e) { return dflt; }
    }

    private static String oneOf(String v, String dflt, String... allowed) {
        for (String a : allowed) if (a.equals(v)) return v;
        return dflt;
    }

    /** Parse tolerante: chave desconhecida/valor inválido = ignora (default). */
    public static HubConfig parse(String text) {
        HubConfig c = new HubConfig();
        if (text == null) return c;
        int cfgVersion = 1;
        for (String line : text.split("\n")) {
            int eq = line.indexOf('=');
            if (eq <= 0) continue;
            String k = line.substring(0, eq).trim();
            String v = line.substring(eq + 1).trim();
            switch (k) {
                case "cfg_version": cfgVersion = clampInt(v, 1, 99, 1); break;
                case "preset": c.preset = oneOf(v, c.preset,
                    "equilibrado", "maximo", "compatibilidade", "personalizado"); break;
                case "present_mode": c.presentMode = oneOf(v, c.presentMode,
                    "auto", "fifo_relaxed", "fifo"); break;
                case "present_on_latch": c.presentOnLatch = bool(v, c.presentOnLatch); break;
                case "latch_defer": c.latchDefer = bool(v, c.latchDefer); break;
                case "swapchain_images": c.swapchainImages = clampInt(v, 2, 4, 3); break;
                case "present_res": c.presentRes = oneOf(v, c.presentRes,
                    "native", "1920x1080", "1280x720", "960x540"); break;
                case "tex_gpu_copy": c.texGpuCopy = bool(v, c.texGpuCopy); break;
                case "tex_fast": c.texFast = bool(v, c.texFast); break;
                case "attr_small": c.attrSmall = bool(v, c.attrSmall); break;
                case "fp_one": c.fpOne = bool(v, c.fpOne); break;
                case "hook_dedup": c.hookDedup = bool(v, c.hookDedup); break;
                case "lazy_fused": c.lazyFused = bool(v, c.lazyFused); break;
                case "ssbo_smallmap": c.ssboSmallmap = bool(v, c.ssboSmallmap); break;
                case "tf_cache": c.tfCache = bool(v, c.tfCache); break;
                case "desc_memo": c.descMemo = bool(v, c.descMemo); break;
                case "pipe_cache": c.pipeCache = bool(v, c.pipeCache); break;
                case "translate_cache": c.translateCache = bool(v, c.translateCache); break;
                case "diag_timing": c.diagTiming = bool(v, c.diagTiming); break;
                case "controls_on_start": c.controlsOnStart = bool(v, c.controlsOnStart); break;
                case "controls_opacity": c.controlsOpacity = clampInt(v, 40, 100, 100); break;
                case "volume": c.volume = clampInt(v, 0, 100, 100); break;
                case "hud_on_start": c.hudOnStart = bool(v, c.hudOnStart); break;
                case "log_on_start": c.logOnStart = bool(v, c.logOnStart); break;
                default: break; // desconhecida: ignora
            }
        }
        // v235 gravava fp_one=1 pelo default errado (sem cfg_version):
        // migra p/ OFF uma vez; toggle manual posterior (cfg_version=2)
        // volta a ser respeitado.
        if (cfgVersion < 2) c.fpOne = false;
        return c;
    }

    private static String b(boolean v) { return v ? "1" : "0"; }

    public String serialize() {
        StringBuilder s = new StringBuilder(512);
        s.append("# hub.cfg v236 - escrito pelo app; lido pelo host/runner na inicializacao\n");
        s.append("cfg_version=2\n");
        s.append("preset=").append(preset).append('\n');
        s.append("present_mode=").append(presentMode).append('\n');
        s.append("present_on_latch=").append(b(presentOnLatch)).append('\n');
        s.append("latch_defer=").append(b(latchDefer)).append('\n');
        s.append("swapchain_images=").append(swapchainImages).append('\n');
        s.append("present_res=").append(presentRes).append('\n');
        s.append("tex_gpu_copy=").append(b(texGpuCopy)).append('\n');
        s.append("tex_fast=").append(b(texFast)).append('\n');
        s.append("attr_small=").append(b(attrSmall)).append('\n');
        s.append("fp_one=").append(b(fpOne)).append('\n');
        s.append("hook_dedup=").append(b(hookDedup)).append('\n');
        s.append("lazy_fused=").append(b(lazyFused)).append('\n');
        s.append("ssbo_smallmap=").append(b(ssboSmallmap)).append('\n');
        s.append("tf_cache=").append(b(tfCache)).append('\n');
        s.append("desc_memo=").append(b(descMemo)).append('\n');
        s.append("pipe_cache=").append(b(pipeCache)).append('\n');
        s.append("translate_cache=").append(b(translateCache)).append('\n');
        s.append("diag_timing=").append(b(diagTiming)).append('\n');
        s.append("controls_on_start=").append(b(controlsOnStart)).append('\n');
        s.append("controls_opacity=").append(controlsOpacity).append('\n');
        s.append("volume=").append(volume).append('\n');
        s.append("hud_on_start=").append(b(hudOnStart)).append('\n');
        s.append("log_on_start=").append(b(logOnStart)).append('\n');
        return s.toString();
    }

    /** audio.cfg no formato que o runner já lê (volume 0..1). */
    public String audioCfg() {
        return String.format(Locale.US, "volume=%.3f\n", volume / 100.0f);
    }

    /** Resumo de uma linha p/ mostrar valores ativos no hub/setup. */
    public String summary() {
        return "preset=" + preset + " present=" + presentMode
            + (presentOnLatch ? "+latch" : "") + " imagens=" + swapchainImages
            + " res=" + presentRes + " volume=" + volume + "%";
    }
}
