package com.f1recomp;

/** Teste JVM puro do HubConfig: defaults seguros, roundtrip, clamp,
 *  valor inválido ignorado, presets e audio.cfg. */
public final class HubConfigTest {
    private static int checks;
    private static void check(boolean ok, String msg) {
        checks++;
        if (!ok) throw new AssertionError("FAIL: " + msg);
    }

    public static void main(String[] args) {
        HubConfig d = new HubConfig();
        check(d.presentOnLatch && d.latchDefer && d.swapchainImages == 3,
              "defaults presenter r54e ON");
        check(!d.descMemo && !d.pipeCache && !d.translateCache && !d.diagTiming,
              "opt-ins OFF por default");
        check(d.texGpuCopy && d.attrSmall && !d.fpOne && d.lazyFused,
              "fast paths ON por default");
        check("native".equals(d.presentRes) && d.volume == 100, "res/volume default");

        // Roundtrip completo
        HubConfig c = new HubConfig();
        c.applyPreset("maximo");
        c.presentRes = "1280x720"; c.volume = 55; c.controlsOpacity = 70;
        c.hudOnStart = false; c.logOnStart = true;
        HubConfig r = HubConfig.parse(c.serialize());
        check("maximo".equals(r.preset) && r.descMemo && r.pipeCache
              && r.translateCache, "preset maximo roundtrip");
        check("1280x720".equals(r.presentRes) && r.volume == 55
              && r.controlsOpacity == 70 && !r.hudOnStart && r.logOnStart,
              "valores roundtrip");

        // Compatibilidade = rollback r54
        HubConfig k = new HubConfig();
        k.applyPreset("compatibilidade");
        check("fifo".equals(k.presentMode) && !k.presentOnLatch && !k.latchDefer
              && k.swapchainImages == 2 && !k.fpOne && !k.attrSmall,
              "compatibilidade desfaz r54");
        k.applyPreset("equilibrado");
        check(k.presentOnLatch && k.latchDefer && k.swapchainImages == 3
              && "auto".equals(k.presentMode), "equilibrado restaura defaults");
        k.applyPreset("lixo");
        check("equilibrado".equals(k.preset), "preset invalido cai p/ equilibrado");

        // Parse tolerante + clamp
        HubConfig p = HubConfig.parse(
            "volume=999\ncontrols_opacity=1\nswapchain_images=99\n"
            + "present_mode=banana\npresent_res=9999x9999\nchave_nova=1\n"
            + "linha sem igual\nfp_one=0\ndesc_memo=true\n");
        check(p.volume == 100 && p.controlsOpacity == 40
              && p.swapchainImages == 4, "clamp volume/opacidade/imagens");
        check("auto".equals(p.presentMode) && "native".equals(p.presentRes),
              "enum invalido = default");
        check(!p.fpOne && p.descMemo, "bool 0/true parseados");
        check(HubConfig.parse(null).volume == 100, "null = defaults");
        check(HubConfig.parse("").presentOnLatch, "vazio = defaults");

        // audio.cfg formato do runner
        HubConfig a = new HubConfig();
        a.volume = 55;
        check("volume=0.550\n".equals(a.audioCfg()), "audio.cfg 0.550");
        a.volume = 0;
        check("volume=0.000\n".equals(a.audioCfg()), "audio.cfg mute");

        HubConfig mig = HubConfig.parse("preset=equilibrado\nfp_one=1\n");
        check(!mig.fpOne, "migracao fp_one v235 sem cfg_version -> OFF");
        HubConfig keep = HubConfig.parse("cfg_version=2\nfp_one=1\n");
        check(keep.fpOne, "cfg_version=2 respeita toggle manual fp_one=1");
        HubConfig mx = new HubConfig(); mx.applyPreset("maximo");
        check(!mx.fpOne, "preset maximo fpOne OFF (opt-in)");
        System.out.println("HubConfigTest PASS " + checks + " checks");
    }
}
