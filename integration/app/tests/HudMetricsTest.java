package com.f1recomp;

/**
 * Teste offline da lógica pura do HUD (sem Android).
 * Compilar/rodar:
 *   javac --release 8 -d /tmp/hudtest \
 *     integration/app/src/main/java/com/f1recomp/HudMetrics.java \
 *     integration/app/tests/HudMetricsTest.java
 *   java -cp /tmp/hudtest com.f1recomp.HudMetricsTest
 */
public final class HudMetricsTest {
    private static int failures;

    private static void check(String name, boolean condition) {
        System.out.println((condition ? "PASS " : "FAIL ") + name);
        if (!condition) failures++;
    }

    private static boolean near(double a, double b, double tolerance) {
        return Math.abs(a - b) <= tolerance;
    }

    public static void main(String[] args) {
        // FPS: 30 presents espaçados de 33ms dentro da janela de 1s.
        HudMetrics m = new HudMetrics();
        m.reset(0);
        for (int i = 0; i < 30; i++) m.onFrame(i * 33L);
        check("fps 30 na janela", near(m.fps(957), 30, 0.01));
        check("frame avg ~33ms", near(m.frameMsAvg(957), 33, 0.01));
        check("frame pior 33ms", near(m.frameMsWorst(957), 33, 0.01));
        check("total frames 30", m.frameTotal == 30);
        // 2s depois, sem presents novos: FPS volta a 0 (nunca inventa).
        check("fps 0 apos janela expirar", m.fps(3000) == 0);
        check("frame avg -1 sem presents na janela", m.frameMsAvg(3000) == -1);

        // Agrupamento por poll (3 frames a cada 100ms = 30fps reais):
        // média telescópica continua ~33ms; pior reflete o agrupamento.
        HudMetrics batched = new HudMetrics();
        batched.reset(0);
        for (int batch = 0; batch < 10; batch++)
            for (int i = 0; i < 3; i++) batched.onFrame(batch * 100L);
        check("fps agrupado 30", near(batched.fps(900), 30, 0.01));
        check("frame avg agrupado ~31ms", near(batched.frameMsAvg(900), 900.0 / 29, 0.5));
        check("frame pior agrupado 100ms (granularidade do poll)",
              near(batched.frameMsWorst(900), 100, 0.01));

        // Taxas de draws/PM4 e expiração da janela.
        HudMetrics rates = new HudMetrics();
        rates.reset(0);
        for (int i = 0; i < 120; i++) rates.onDraw(500);
        for (int i = 0; i < 850; i++) rates.onPm4(500);
        check("draws/s 120", near(rates.drawsPerSec(500), 120, 0.01));
        check("PM4/s 850", near(rates.pm4PerSec(500), 850, 0.01));
        check("draws/s expira", rates.drawsPerSec(1600) == 0);
        check("totais", rates.drawTotal == 120 && rates.pm4Total == 850);

        // Watchdog: progresso em t=500; estacionado só depois de 3s.
        check("sem stall em 3.0s", !rates.stalled(3500));
        check("stall em 3.1s", rates.stalled(3601));
        check("segundos sem progresso", near(rates.secondsSinceProgress(3601), 3.101, 0.001));
        rates.onPm4(3601);
        check("progresso limpa stall", !rates.stalled(3601));

        // Cenário v196: PM4=81, draws=0, frames=0, depois silêncio.
        HudMetrics v196 = new HudMetrics();
        v196.reset(1000);
        for (int i = 0; i < 81; i++) v196.onPm4(1000 + i);
        check("v196 fps 0", v196.fps(1080) == 0);
        check("v196 stall apos 3s", v196.stalled(1080 + 3001));

        // Histórico circular: 130 amostras guardam as últimas 120.
        HudMetrics hist = new HudMetrics();
        hist.reset(0);
        for (int i = 0; i < 130; i++) {
            hist.onFrame(i * 250L);
            hist.sampleHistory(i * 250L);
        }
        check("historico teto 120", hist.historySize() == 120);
        check("historico fps amostrado > 0", hist.historyFpsAt(119) > 0);

        // Parsing de linhas reais do runner.
        String presented = "PM4_DRAW_PRESENTED path=blit sequence=42 "
            + "guest=1280x720@0,0 -> dst_rect=1920x1080@0,0 "
            + "swapchain=1920x1080 transfer_dst=1";
        check("parse present",
              "guest 1280x720 -> swap 1920x1080 · blit"
                  .equals(HudMetrics.parsePresentInfo(presented)));
        check("parse present invalido", HudMetrics.parsePresentInfo("outra linha") == null);
        check("parse VD_SWAP",
              HudMetrics.parseVdSwapCount("VD_SWAP count=1234 (pacing 60Hz)") == 1234);
        check("parse VD_SWAP invalido", HudMetrics.parseVdSwapCount("VD_SWAP x") == -1);

        // Falso erro do v196 vs arquivo faltando de verdade.
        check("ShaderDump benigno", HudMetrics.isBenignShaderDump(
            "GUEST_FILE_MISSING ShaderDumpxe:\\CompareBackEnds"));
        check("arquivo real nao benigno", !HudMetrics.isBenignShaderDump(
            "GUEST_FILE_MISSING game:\\tracks\\spa.bff"));
        check("summarize trunca",
              HudMetrics.summarize("  abcdefghij  ", 5).equals("abcd…"));

        System.out.println(failures == 0 ? "ALL PASS" : failures + " FAILURES");
        if (failures > 0) System.exit(1);
    }
}
