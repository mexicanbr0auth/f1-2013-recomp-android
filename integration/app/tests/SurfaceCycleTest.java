package com.f1recomp;

/**
 * Teste offline da máquina de estados da surface (sem Android).
 * Compilar/rodar:
 *   javac --release 8 -encoding UTF-8 -d /tmp/surfacetest \
 *     integration/app/src/main/java/com/f1recomp/SurfaceCycle.java \
 *     integration/app/tests/SurfaceCycleTest.java
 *   java -cp /tmp/surfacetest com.f1recomp.SurfaceCycleTest
 */
public final class SurfaceCycleTest {
    private static int failures;

    private static void check(String name, boolean condition) {
        System.out.println((condition ? "PASS " : "FAIL ") + name);
        if (!condition) failures++;
    }

    public static void main(String[] args) {
        // Ciclo completo Executar -> encerrar -> Executar (sem fechar o app),
        // repetido: cada volta exige fila nova (LAUNCH_RUNNER) e restore.
        SurfaceCycle c = new SurfaceCycle();
        check("inicio DIAGNOSTIC cria diagnostica",
            c.onSurfaceCreated() == SurfaceCycle.SurfaceAction.CREATE_DIAGNOSTIC);
        for (int run = 1; run <= 3; run++) {
            check("run" + run + " Executar aceito", c.beginStart());
            check("run" + run + " surface fresca lanca runner",
                c.onSurfaceCreated() == SurfaceCycle.SurfaceAction.LAUNCH_RUNNER);
            check("run" + run + " Executar duplicado rejeitado", !c.beginStart());
            c.markRunnerLaunched();
            check("run" + run + " surface durante execucao ignorada",
                c.onSurfaceCreated() == SurfaceCycle.SurfaceAction.IGNORE);
            check("run" + run + " surfaceDestroyed nao destroi diagnostica",
                !c.destroyDiagnosticOnSurfaceDestroyed());
            check("run" + run + " fim entra em restore", c.beginRestore());
            check("run" + run + " fim duplicado (broadcast+fatal) ignorado",
                !c.beginRestore());
            check("run" + run + " restore cria diagnostica em fila nova",
                c.onSurfaceCreated() == SurfaceCycle.SurfaceAction.CREATE_DIAGNOSTIC);
            c.diagnosticSettled();
            check("run" + run + " repousa em DIAGNOSTIC",
                c.state() == SurfaceCycle.State.DIAGNOSTIC);
        }

        // Diagnóstica falhada (IN_USE terminal) NÃO trava o Executar:
        // beginStart a partir de DIAGNOSTIC continua aceito (bug v199).
        SurfaceCycle failed = new SurfaceCycle();
        failed.diagnosticSettled();
        check("Executar apos diagnostica falhada", failed.beginStart());

        // Executar durante o restore cancela o restore.
        SurfaceCycle during = new SurfaceCycle();
        during.beginStart();
        during.markRunnerLaunched();
        during.beginRestore();
        check("Executar durante restore aceito", during.beginStart());
        check("apos cancelar restore, surface lanca runner",
            during.onSurfaceCreated() == SurfaceCycle.SurfaceAction.LAUNCH_RUNNER);

        // Falha de launch volta p/ diagnóstica e permite tentar de novo.
        SurfaceCycle abort = new SurfaceCycle();
        abort.beginStart();
        abort.abortStart();
        check("abort volta DIAGNOSTIC",
            abort.state() == SurfaceCycle.State.DIAGNOSTIC);
        check("Executar apos abort", abort.beginStart());

        // Retry: só IN_USE, no máximo 3 tentativas; outro erro não repete.
        String inUse = "ERROR dispositivo Vulkan existe, mas a surface/present "
            + "foi recusada nesta ANativeWindow (vkCreateAndroidSurfaceKHR "
            + "failed: -1000000001); janela provavelmente ainda conectada";
        check("detecta IN_USE", SurfaceCycle.isWindowInUse(inUse));
        check("nao detecta IN_USE em outro erro",
            !SurfaceCycle.isWindowInUse("ERROR vkCreateInstance falhou: VkResult=-3"));
        check("null nao e IN_USE", !SurfaceCycle.isWindowInUse(null));
        check("retry IN_USE tentativa 1", SurfaceCycle.shouldRetryDiagnostic(1, inUse));
        check("retry IN_USE tentativa 2", SurfaceCycle.shouldRetryDiagnostic(2, inUse));
        check("sem retry apos 3 tentativas", !SurfaceCycle.shouldRetryDiagnostic(3, inUse));
        check("sem retry p/ erro definitivo",
            !SurfaceCycle.shouldRetryDiagnostic(1, "ERROR vkCreateDevice falhou"));
        check("limites curtos (sem loop de 15)",
            SurfaceCycle.MAX_DIAGNOSTIC_ATTEMPTS == 3
                && SurfaceCycle.MAX_RUNNER_ATTEMPTS == 3);

        if (failures > 0) {
            System.out.println("SurfaceCycleTest FAILURES=" + failures);
            System.exit(1);
        }
        System.out.println("SurfaceCycleTest ALL PASS");
    }
}
