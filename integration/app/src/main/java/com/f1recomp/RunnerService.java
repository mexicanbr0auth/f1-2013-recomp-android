package com.f1recomp;

import android.app.Service;
import android.content.Intent;
import android.os.IBinder;
import android.os.Process;
import android.view.Surface;
import java.io.File;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;

/** Runs PPC in an isolated Android process while sharing its own Vulkan device
 * with the ANativeWindow presenter in that same process. A guest SIGSEGV must
 * not terminate the Activity process. */
public final class RunnerService extends Service {
    public static final String ACTION_FINISHED = "com.f1recomp.RUNNER_FINISHED";
    public static final String EXTRA_SURFACE = "surface";
    public static final String EXTRA_MAPPED = "mapped";
    public static final String EXTRA_XEX = "xex";
    private static final String EXTRA_START_ID = "start_id";
    static { System.loadLibrary("f1host"); }

    private final ExecutorService worker = Executors.newSingleThreadExecutor();
    private native int nativeRun(Surface surface, String mappedPath, String xexPath,
                                 String runnerPath, String logPath);

    @Override public int onStartCommand(Intent intent, int flags, int startId) {
        if (intent == null) return START_NOT_STICKY;
        Surface surface = intent.getParcelableExtra(EXTRA_SURFACE);
        String mapped = intent.getStringExtra(EXTRA_MAPPED);
        String xex = intent.getStringExtra(EXTRA_XEX);
        final File runner = new File(getApplicationInfo().nativeLibraryDir, "libf1runner.so");
        final File log = new File(getFilesDir(), "runner.log");
        if (surface == null || mapped == null || xex == null || !runner.isFile()) {
            finishRun(startId, 78, "RunnerService input missing");
            return START_NOT_STICKY;
        }
        worker.execute(() -> {
            int status = 78;
            try {
                status = nativeRun(surface, mapped, xex, runner.getAbsolutePath(),
                                   log.getAbsolutePath());
            } catch (Throwable error) {
                android.util.Log.e("F1Recomp", "native runner failed", error);
            }
            // status 2 = surface Vulkan do runner não criou (motivo real
            // no runner.log, linha RUNNER_SURFACE_ERROR).
            finishRun(startId, status, status == 2
                ? "Surface Vulkan do runner não criou — veja o Log (RUNNER_SURFACE_ERROR)"
                : null);
            // Rodada 9: matar o próprio processo :runner após o broadcast
            // (já entregue ao system server). stopSelfResult sozinho mantém
            // o processo vivo em cache segurando a conexão do produtor
            // Vulkan; a morte do processo é o que garante o disconnect da
            // ANativeWindow e um processo limpo na próxima execução. A
            // Activity aguarda essa morte antes de recriar a diagnóstica.
            Process.killProcess(Process.myPid());
        });
        return START_NOT_STICKY;
    }

    private void finishRun(int startId, int status, String error) {
        Intent result = new Intent(ACTION_FINISHED).setPackage(getPackageName());
        result.putExtra(EXTRA_START_ID, startId);
        result.putExtra("status", status);
        if (error != null) result.putExtra("error", error);
        sendBroadcast(result);
        stopSelfResult(startId);
    }

    @Override public IBinder onBind(Intent intent) { return null; }

    @Override public void onDestroy() {
        worker.shutdownNow();
        super.onDestroy();
    }
}
