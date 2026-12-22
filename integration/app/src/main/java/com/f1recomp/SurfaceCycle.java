package com.f1recomp;

/**
 * Máquina de estados pura (sem Android) do ciclo de vida da surface —
 * rodada 9, correção estrutural do VK_ERROR_NATIVE_WINDOW_IN_USE_KHR
 * (-1000000001) na reexecução sem fechar o app.
 *
 * <p>Causa-raiz (v199): uma única SurfaceView/BufferQueue era compartilhada
 * entre a tela diagnóstica (processo principal) e o runner (processo
 * :runner). O guest encerra via _Exit (sem teardown Vulkan e sem
 * broadcast) e, quando nativeRun retorna, o stopSelfResult mantém o
 * processo :runner vivo em cache. Ninguém matava/aguardava o :runner nem
 * trocava a fila: o restore reusava a mesma ANativeWindow ainda conectada
 * ao produtor anterior e o vkCreateAndroidSurfaceKHR era recusado; como o
 * Executar exigia a diagnóstica PRESENT, a falha era terminal até fechar
 * o app (loop de 15 tentativas só mascarava).
 *
 * <p>Regra nova: cada transição (Executar, fim do runner) usa uma
 * SurfaceView NOVA (BufferQueue novo — a conexão zumbi da fila antiga não
 * bloqueia a nova), o processo :runner é morto e sua morte é aguardada
 * antes do restore, e o Executar não depende da tela diagnóstica.
 * Retry só curto e só para IN_USE (propagação do disconnect no
 * SurfaceFlinger), com motivo logado por quem chama.
 */
public final class SurfaceCycle {
    public enum State { DIAGNOSTIC, STARTING, RUNNING, RESTORING }
    public enum SurfaceAction { CREATE_DIAGNOSTIC, LAUNCH_RUNNER, IGNORE }

    /** Tentativas da diagnóstica numa fila nova (só IN_USE repete). */
    public static final int MAX_DIAGNOSTIC_ATTEMPTS = 3;
    /** Tentativas do runner numa fila nova (espelho no host C++). */
    public static final int MAX_RUNNER_ATTEMPTS = 3;
    /** Espera máxima pela morte do processo :runner antes do restore. */
    public static final long RUNNER_DEATH_TIMEOUT_MS = 3000L;
    public static final long RUNNER_DEATH_POLL_MS = 100L;

    private State state = State.DIAGNOSTIC;

    public State state() { return state; }

    /**
     * Executar: permitido com a diagnóstica pronta OU falhada, e também
     * durante o restore (cancela o restore; a fila nova do Executar
     * substitui a do restore). Rejeita só com runner já partindo/rodando.
     */
    public boolean beginStart() {
        if (state == State.STARTING || state == State.RUNNING) return false;
        state = State.STARTING;
        return true;
    }

    /** SurfaceView nova criada: o que fazer com a surface fresca. */
    public SurfaceAction onSurfaceCreated() {
        switch (state) {
            case STARTING: return SurfaceAction.LAUNCH_RUNNER;
            case RUNNING: return SurfaceAction.IGNORE; // runner é o dono
            default: return SurfaceAction.CREATE_DIAGNOSTIC; // DIAGNOSTIC/RESTORING
        }
    }

    public void markRunnerLaunched() {
        if (state == State.STARTING) state = State.RUNNING;
    }

    /** Falha antes do launch (log, surface inválida): volta p/ diagnóstica. */
    public void abortStart() {
        if (state == State.STARTING) state = State.DIAGNOSTIC;
    }

    /**
     * Fim do runner (broadcast, fatal no log ou falha de launch): entra em
     * RESTORING uma única vez — broadcast + linha fatal duplicados não
     * disparam dois restores. Retorna false se já restaurando/diagnóstica.
     */
    public boolean beginRestore() {
        if (state != State.RUNNING && state != State.STARTING) return false;
        state = State.RESTORING;
        return true;
    }

    /** Diagnóstica criada ou falhada de vez: ciclo repousa em DIAGNOSTIC. */
    public void diagnosticSettled() {
        if (state == State.RESTORING) state = State.DIAGNOSTIC;
    }

    /** Só a diagnóstica é destruída pelo surfaceDestroyed da Activity. */
    public boolean destroyDiagnosticOnSurfaceDestroyed() {
        return state == State.DIAGNOSTIC;
    }

    /** VK_ERROR_NATIVE_WINDOW_IN_USE_KHR no texto de erro do host. */
    public static boolean isWindowInUse(String nativeResult) {
        return nativeResult != null && nativeResult.contains("-1000000001");
    }

    /**
     * Retry curto justificado: só IN_USE (disconnect ainda propagando no
     * SurfaceFlinger) e no máximo MAX_DIAGNOSTIC_ATTEMPTS; qualquer outro
     * erro é definitivo na hora, sem mascarar com loop.
     */
    public static boolean shouldRetryDiagnostic(int attempt, String nativeResult) {
        return attempt < MAX_DIAGNOSTIC_ATTEMPTS && isWindowInUse(nativeResult);
    }
}
