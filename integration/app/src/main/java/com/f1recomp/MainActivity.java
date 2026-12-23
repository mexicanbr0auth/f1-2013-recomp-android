package com.f1recomp;

import android.app.Activity;
import android.app.ActivityManager;
import android.content.BroadcastReceiver;
import android.content.ClipData;
import android.content.ClipboardManager;
import android.content.Context;
import android.content.Intent;
import android.content.IntentFilter;
import android.content.pm.ActivityInfo;
import android.database.Cursor;
import android.graphics.Typeface;
import android.graphics.drawable.GradientDrawable;
import android.net.Uri;
import android.os.Bundle;
import android.os.Handler;
import android.os.Looper;
import android.os.StatFs;
import android.provider.DocumentsContract;
import android.view.Gravity;
import android.view.Surface;
import android.view.SurfaceHolder;
import android.view.SurfaceView;
import android.view.View;
import android.widget.Button;
import android.widget.FrameLayout;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;
import android.widget.Toast;
import java.io.File;
import java.io.FileInputStream;
import java.io.FileOutputStream;
import java.io.InputStream;
import java.io.RandomAccessFile;
import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;
import java.util.concurrent.ExecutorService;
import java.util.function.Consumer;
import java.util.function.Supplier;
import java.util.concurrent.Executors;

/**
 * F1 Recomp — v236: launcher portrait (amostra C Racing Minimal) fora do
 * viewer; configurar/importar antes, viewer landscape só ao tocar JOGAR.
 * Fluxo de importação (v196, sem mapped_guest.bin manual):
 *  1) "Selecionar pasta do jogo": copia os arquivos do título p/ filesDir/game/
 *     (se houver default.xex na raiz, ele já vira o XEX selecionado);
 *  2) ou "Selecionar XEX": escolhe só o default.xex;
 *  3) o app gera o mapped_guest.bin sozinho a partir do XEX (cache por hash);
 *  4) "JOGAR" habilita quando XEX + imagem gerada estão prontos.
 *
 * Viewer: barra [Launcher][HUD][Log][Controles][Exportar] (sem hub/setup
 * dentro do viewer); HUD tempo real
 * (FPS real do jogo medido dos PM4_DRAW_PRESENTED no runner.log, ver
 * HudMetrics), visualizador de log com copiar/compartilhar e watchdog de
 * stall ("SEM PROGRESSO há Xs") pra print diagnosticar travamento.
 * Sondagem benigna GUEST_FILE_MISSING ShaderDumpxe: não vira erro.
 */
public final class MainActivity extends Activity implements SurfaceHolder.Callback {
    private static final int PICK_XEX = 2;
    private static final int PICK_TREE = 3;
    private static final String EXTRA_AUTO_START = "f1recomp_auto_start";
    private static final long EXPECTED_MAPPED_SIZE = 21692416L;
    private static final int LOG_RING_CAPACITY = 600;   // linhas guardadas
    private static final int LOG_VIEW_LINES = 300;      // linhas no visualizador
    private static final int LOG_SHARE_LINES = 500;     // linhas copiar/exportar
    private static final int LOG_SHARE_MAX_CHARS = 250000;
    private static final String NO_ERROR = "Nenhum erro registrado";
    static { System.loadLibrary("f1host"); }

    private final Handler ui = new Handler(Looper.getMainLooper());
    private final ExecutorService io = Executors.newSingleThreadExecutor();
    private FrameLayout rootLayout;
    private FrameLayout viewerRoot;
    private LinearLayout launcherRoot;
    private LinearLayout launcherConfig;
    private Button playButton;
    private TextView telemetryPresent;
    private TextView telemetryRes;
    private TextView launcherStatus;
    private boolean viewerVisible;
    private boolean pendingPlay;
    private int pendingPlayAttempts;
    private SurfaceView surfaceView;
    // Rodada 9: ciclo estrutural da surface (fila nova por transição,
    // morte do :runner aguardada) — ver SurfaceCycle.
    private final SurfaceCycle surfaceCycle = new SurfaceCycle();
    private TextView diagnostics;
    private TextView banner;
    private Button folderButton;
    private Button xexButton;
    private Button launcherChip;
    private Button hudChip;
    private Button logChip;
    private Button controlsChip;
    private HubConfig hub = new HubConfig();
    private InputStateWriter inputWriter;
    private TouchControlsView touchControls;
    private boolean controlsVisible;
    private LinearLayout hudPanel;
    private TextView hudText;
    private TextView watchdogText;
    private HudView hudView;
    private LinearLayout logPanel;
    private TextView logHeader;
    private ScrollView logScroll;
    private TextView logText;
    private Button logFollowButton;

    private volatile boolean runnerActive;
    private volatile boolean busy;
    private volatile boolean destroyed;
    private volatile long runnerLogOffset;
    private volatile int logGeneration;   // invalida lotes de poll antigos
    private volatile boolean pollQueued;
    private final HudMetrics metrics = new HudMetrics();
    private boolean metricsActive;        // contando linhas da execução atual
    private boolean hudVisible = true;    // persiste durante a sessão
    private boolean logVisible;
    private boolean logFollow = true;
    private boolean suppressScrollListener;
    private volatile String statusLine = "Selecione a pasta do jogo ou o default.xex";
    private volatile String lastError = NO_ERROR;
    private volatile boolean surfaceReady;
    private int restoreGeneration;  // invalida ações async de surface antigas
    private int cachedGameFiles = -1;
    private long cachedGameFilesAtMs;
    private String lastDiagnosticsText;
    private String lastHudText;
    private String lastWatchdogText;
    private final StringBuilder hudBuilder = new StringBuilder(512);

    /** Linha do runner.log no ring buffer, com sequência p/ append incremental. */
    private static final class LogLine {
        final long seq;
        final String text;
        LogLine(long seq, String text) { this.seq = seq; this.text = text; }
    }
    private final ArrayDeque<LogLine> logRing = new ArrayDeque<>();
    private long logSeqTotal;
    private long logShownSeq;

    private native String nativeCreateSurface(Surface surface);
    private native void nativeDestroySurface();
    private native float nativePresentedFps();
    private native long nativeGamePresentedTotal();
    private native float nativeGameFps();
    private native String nativePrepareMappedImage(String xexPath, String mappedPath);

    private File xexFile() { return new File(getFilesDir(), "selected_title.xex"); }
    private File mappedFile() { return new File(getFilesDir(), "mapped_guest.bin"); }
    private File metaFile() { return new File(getFilesDir(), "mapped_guest.meta"); }
    private File gameDir() { return new File(getFilesDir(), "game"); }

    @Override public void onCreate(Bundle state) {
        super.onCreate(state);
        hub = loadHubConfig();
        hudVisible = hub.hudOnStart;
        getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY |
            View.SYSTEM_UI_FLAG_FULLSCREEN |
            View.SYSTEM_UI_FLAG_HIDE_NAVIGATION |
            View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN |
            View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION |
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE);

        setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_PORTRAIT);
        FrameLayout root = new FrameLayout(this);
        rootLayout = root;
        root.setBackgroundColor(0xFF0B0B0D);

        // Viewer (landscape): só existe na tela depois do JOGAR. Nenhuma
        // SurfaceView é criada no launcher — a fila nasce no startRunner.
        viewerRoot = new FrameLayout(this);
        viewerRoot.setVisibility(View.GONE);
        root.addView(viewerRoot, new FrameLayout.LayoutParams(-1, -1));

        // Controles touch: overlay sobre o jogo, abaixo de log/HUD/barra.
        // Writer criado já no onCreate publica estado neutro em
        // filesDir/input.state antes do runner iniciar.
        inputWriter = new InputStateWriter(getFilesDir());
        touchControls = new TouchControlsView(this, inputWriter);
        touchControls.setControlsVisible(false);
        touchControls.setOnVisibilityToggleListener(view -> {
            controlsVisible = false;
            touchControls.setControlsVisible(false);
            updateOverlay();
        });
        viewerRoot.addView(touchControls, new FrameLayout.LayoutParams(-1, -1));

        // Coluna superior do viewer: barra de chips + HUD. Sem setup/hub aqui.
        LinearLayout topColumn = new LinearLayout(this);
        topColumn.setOrientation(LinearLayout.VERTICAL);
        viewerRoot.addView(topColumn,
            new FrameLayout.LayoutParams(-1, -2, Gravity.TOP));

        LinearLayout toolbar = new LinearLayout(this);
        toolbar.setOrientation(LinearLayout.HORIZONTAL);
        toolbar.setGravity(Gravity.CENTER_VERTICAL);
        toolbar.setPadding(dp(10), dp(6), dp(10), dp(6));
        toolbar.setBackgroundColor(0xB30B0B0D);
        TextView title = new TextView(this);
        title.setText("F1 2013 RECOMP");
        title.setTextColor(0xFFFFFFFF);
        title.setTextSize(13);
        title.setTypeface(Typeface.MONOSPACE, Typeface.BOLD);
        toolbar.addView(title, new LinearLayout.LayoutParams(0, -2, 1));
        launcherChip = chipButton("Launcher", v -> {
            if (!runnerActive) returnToLauncher();
        });
        hudChip = chipButton("HUD", v -> { hudVisible = !hudVisible; updateOverlay(); });
        logChip = chipButton("Log", v -> setLogVisible(!logVisible));
        controlsChip = chipButton("Controles", v -> {
            controlsVisible = !controlsVisible;
            touchControls.setControlsVisible(controlsVisible);
            if (!controlsVisible) touchControls.releaseAll();
            updateOverlay();
        });
        Button exportChip = chipButton("Exportar", v -> shareLog());
        toolbar.addView(launcherChip);
        toolbar.addView(hudChip);
        toolbar.addView(logChip);
        toolbar.addView(controlsChip);
        toolbar.addView(exportChip);
        topColumn.addView(toolbar);

        hudPanel = buildHudPanel();
        int hudWidth = Math.min(dp(400),
            (int) (getResources().getDisplayMetrics().widthPixels * 0.58f));
        LinearLayout.LayoutParams hudParams =
            new LinearLayout.LayoutParams(hudWidth, -2);
        hudParams.setMargins(dp(8), dp(8), 0, 0);
        topColumn.addView(hudPanel, hudParams);

        // Launcher portrait (C Racing Minimal) por cima, fora do viewer.
        launcherRoot = buildLauncher();
        root.addView(launcherRoot, new FrameLayout.LayoutParams(-1, -1));

        // Log no root: acessível do launcher e do viewer.
        logPanel = buildLogPanel();
        FrameLayout.LayoutParams logParams = new FrameLayout.LayoutParams(
            -1, (int) (Math.min(getResources().getDisplayMetrics().widthPixels,
                getResources().getDisplayMetrics().heightPixels) * 0.55f),
            Gravity.BOTTOM);
        logPanel.setVisibility(View.GONE);
        root.addView(logPanel, logParams);

        setContentView(root);
        updateOverlay();
        ui.post(hudUpdater);
        ui.post(runnerLogPoller);
        registerReceiver(runnerFinishedReceiver,
                         new IntentFilter(RunnerService.ACTION_FINISHED));
        // Arquivos de instalação anterior: se já há XEX, garante a imagem.
        io.execute(this::prepareExistingFiles);
        if (getIntent().getBooleanExtra(EXTRA_AUTO_START, false))
            ui.postDelayed(() -> autoStart(0), 1500);
    }

    /** Refresh de UI a ~4 Hz: setup, HUD (com amostra p/ gráfico) e log. */
    private final Runnable hudUpdater = new Runnable() {
        @Override public void run() {
            if (destroyed) return;
            long now = System.currentTimeMillis();
            if (metricsActive) metrics.sampleHistory(now);
            updateOverlay();
            if (viewerVisible) refreshHud(now);
            if (logVisible) refreshLogView();
            ui.postDelayed(this, 250);
        }
    };

    // ---------- construção da UI de depuração ----------

    private int dp(float value) {
        return (int) (value * getResources().getDisplayMetrics().density + 0.5f);
    }

    /** Chip pequeno da barra superior: sólido, sem gradiente/emoji. */
    private Button chipButton(String text, View.OnClickListener listener) {
        Button button = new Button(this);
        button.setText(text);
        button.setTextSize(12);
        button.setTextColor(0xFFFFFFFF);
        button.setAllCaps(false);
        button.setMinHeight(0);
        button.setMinimumHeight(0);
        button.setPadding(dp(12), dp(5), dp(12), dp(5));
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(0xFF1B2432);
        bg.setCornerRadius(dp(8));
        bg.setStroke(1, 0x33FFFFFF);
        button.setBackground(bg);
        button.setOnClickListener(listener);
        LinearLayout.LayoutParams params =
            new LinearLayout.LayoutParams(-2, -2);
        params.setMargins(dp(6), 0, 0, 0);
        button.setLayoutParams(params);
        return button;
    }

    private LinearLayout buildHudPanel() {
        LinearLayout panel = new LinearLayout(this);
        panel.setOrientation(LinearLayout.VERTICAL);
        panel.setPadding(dp(10), dp(8), dp(10), dp(8));
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(0xB310151D);
        bg.setCornerRadius(dp(10));
        bg.setStroke(1, 0x26FFFFFF);
        panel.setBackground(bg);

        hudText = new TextView(this);
        hudText.setTextColor(0xFFE4EBF5);
        hudText.setTextSize(12);
        hudText.setTypeface(Typeface.MONOSPACE);
        panel.addView(hudText);

        watchdogText = new TextView(this);
        watchdogText.setTextColor(0xFFFFD166);
        watchdogText.setTextSize(12);
        watchdogText.setTypeface(Typeface.MONOSPACE, Typeface.BOLD);
        watchdogText.setBackgroundColor(0x66B3261E);
        watchdogText.setPadding(dp(6), dp(4), dp(6), dp(4));
        watchdogText.setVisibility(View.GONE);
        LinearLayout.LayoutParams watchdogParams =
            new LinearLayout.LayoutParams(-1, -2);
        watchdogParams.setMargins(0, dp(6), 0, 0);
        panel.addView(watchdogText, watchdogParams);

        hudView = new HudView(this);
        hudView.setMetrics(metrics);
        LinearLayout.LayoutParams graphParams =
            new LinearLayout.LayoutParams(-1, dp(64));
        graphParams.setMargins(0, dp(6), 0, 0);
        panel.addView(hudView, graphParams);
        return panel;
    }

    private LinearLayout buildLogPanel() {
        LinearLayout panel = new LinearLayout(this);
        panel.setOrientation(LinearLayout.VERTICAL);
        panel.setPadding(dp(10), dp(6), dp(10), dp(8));
        panel.setBackgroundColor(0xE610151D);

        LinearLayout header = new LinearLayout(this);
        header.setOrientation(LinearLayout.HORIZONTAL);
        header.setGravity(Gravity.CENTER_VERTICAL);
        logHeader = new TextView(this);
        logHeader.setTextColor(0xFFFFFFFF);
        logHeader.setTextSize(12);
        logHeader.setTypeface(Typeface.MONOSPACE, Typeface.BOLD);
        logHeader.setText("runner.log");
        header.addView(logHeader, new LinearLayout.LayoutParams(0, -2, 1));
        logFollowButton = chipButton("Seguindo", v -> {
            logFollow = !logFollow;
            if (logFollow) scrollLogToBottom();
            refreshLogView();
        });
        header.addView(logFollowButton);
        header.addView(chipButton("Copiar", v -> copyLog()));
        header.addView(chipButton("Compartilhar", v -> shareLog()));
        header.addView(chipButton("Fechar", v -> setLogVisible(false)));
        panel.addView(header);

        logScroll = new ScrollView(this);
        logScroll.setFillViewport(true);
        logText = new TextView(this);
        logText.setTextColor(0xFFE4EBF5);
        logText.setTextSize(10);
        logText.setTypeface(Typeface.MONOSPACE);
        logText.setTextIsSelectable(true);
        logText.setPadding(0, dp(4), 0, dp(4));
        logScroll.addView(logText, new ScrollView.LayoutParams(-1, -2));
        // Rolar pra cima pausa o auto-scroll; voltar ao fim retoma.
        logScroll.setOnScrollChangeListener((v, x, y, oldX, oldY) -> {
            if (suppressScrollListener) return;
            View child = logScroll.getChildAt(0);
            if (child == null) return;
            boolean atBottom = y + logScroll.getHeight()
                >= child.getHeight() - dp(24);
            if (atBottom != logFollow) {
                logFollow = atBottom;
                refreshLogView();
            }
        });
        panel.addView(logScroll, new LinearLayout.LayoutParams(-1, 0, 1));
        return panel;
    }

    private void setLogVisible(boolean visible) {
        logVisible = visible;
        if (logPanel != null) {
            logPanel.setVisibility(visible ? View.VISIBLE : View.GONE);
            if (visible) {
                logFollow = true;
                refreshLogView();
                scrollLogToBottom();
            }
        }
        updateOverlay();
    }


    // ---------- Launcher + configuração (v236, C Racing Minimal) ----------
    // Tela inicial portrait fora do viewer, sólido preto/vermelho (sem
    // blur/backdrop/gradiente: custo no G57), lista label+descrição+valor.
    // Toda mudança persiste na hora em hub.cfg (+audio.cfg); valores
    // nativos aplicam na próxima execução (host lê antes da surface e do
    // runner, log HUB_CONFIG), HUD/controles aplicam imediatamente.

    private File hubFile() { return new File(getFilesDir(), "hub.cfg"); }

    private HubConfig loadHubConfig() {
        try {
            if (hubFile().isFile())
                return HubConfig.parse(
                    new String(readAll(hubFile()), StandardCharsets.UTF_8));
        } catch (Exception ignored) { }
        return new HubConfig();
    }

    private void saveHubConfig() {
        try {
            writeAll(hubFile(), hub.serialize().getBytes(StandardCharsets.UTF_8));
            writeAll(new File(getFilesDir(), "audio.cfg"),
                     hub.audioCfg().getBytes(StandardCharsets.UTF_8));
        } catch (Exception e) {
            lastError = "Falha salvando hub.cfg: " + e.getMessage();
        }
    }

    // C Racing Minimal: preto/vermelho sólido, sem blur/gradiente/emoji.
    private static final int LAUNCHER_BG = 0xFF0B0B0D;
    private static final int LAUNCHER_CARD = 0xFF1A1A1E;
    private static final int LAUNCHER_RED = 0xFFE10600;
    private static final int LAUNCHER_TEXT = 0xFFFFFFFF;
    private static final int LAUNCHER_MUTED = 0xFF9AA0A6;
    private static final int LAUNCHER_DIVIDER = 0xFF26262B;

    private TextView launcherText(String text, float size, int color,
                                  boolean bold) {
        TextView t = new TextView(this);
        t.setText(text);
        t.setTextSize(size);
        t.setTextColor(color);
        if (bold) t.setTypeface(Typeface.DEFAULT, Typeface.BOLD);
        return t;
    }

    private GradientDrawable solidCard(int color, float radiusDp) {
        GradientDrawable bg = new GradientDrawable();
        bg.setColor(color);
        bg.setCornerRadius(dp(radiusDp));
        return bg;
    }

    private LinearLayout telemetryCard(String label, String value) {
        LinearLayout card = new LinearLayout(this);
        card.setOrientation(LinearLayout.VERTICAL);
        card.setPadding(dp(14), dp(10), dp(14), dp(12));
        card.setBackground(solidCard(LAUNCHER_CARD, 12));
        TextView l = launcherText(label, 10, LAUNCHER_MUTED, true);
        l.setLetterSpacing(0.12f);
        card.addView(l);
        TextView v = launcherText(value, 19, LAUNCHER_TEXT, true);
        v.setPadding(0, dp(4), 0, 0);
        card.addView(v);
        card.setTag(v);
        return card;
    }

    private Button launcherButton(String text, View.OnClickListener listener) {
        Button b = new Button(this);
        b.setText(text);
        b.setTextSize(13);
        b.setAllCaps(false);
        b.setTextColor(LAUNCHER_TEXT);
        b.setMinHeight(0);
        b.setMinimumHeight(0);
        b.setPadding(dp(12), dp(10), dp(12), dp(10));
        b.setBackground(solidCard(LAUNCHER_CARD, 10));
        b.setOnClickListener(listener);
        return b;
    }

    /** Tela inicial portrait: importar/configurar antes; JOGAR abre o viewer. */
    private LinearLayout buildLauncher() {
        LinearLayout launcher = new LinearLayout(this);
        launcher.setOrientation(LinearLayout.VERTICAL);
        launcher.setBackgroundColor(LAUNCHER_BG);

        View redBar = new View(this);
        redBar.setBackgroundColor(LAUNCHER_RED);
        launcher.addView(redBar, new LinearLayout.LayoutParams(-1, dp(6)));

        ScrollView scroll = new ScrollView(this);
        scroll.setFillViewport(true);
        LinearLayout content = new LinearLayout(this);
        content.setOrientation(LinearLayout.VERTICAL);
        content.setPadding(dp(20), dp(22), dp(20), dp(16));
        scroll.addView(content, new ScrollView.LayoutParams(-1, -2));
        launcher.addView(scroll, new LinearLayout.LayoutParams(-1, 0, 1));

        LinearLayout titleRow = new LinearLayout(this);
        titleRow.setOrientation(LinearLayout.HORIZONTAL);
        titleRow.setGravity(Gravity.BOTTOM);
        titleRow.addView(launcherText("F1", 46, LAUNCHER_TEXT, true));
        TextView year = launcherText(" 2013", 34, LAUNCHER_RED, true);
        year.setPadding(dp(4), 0, 0, dp(4));
        titleRow.addView(year);
        content.addView(titleRow);
        TextView subtitle = launcherText("RECOMP · ANDROID · MALI", 12,
                                         LAUNCHER_MUTED, true);
        subtitle.setLetterSpacing(0.14f);
        subtitle.setPadding(0, dp(2), 0, dp(18));
        content.addView(subtitle);

        // Telemetria (valores ativos da configuração).
        LinearLayout telemetry = new LinearLayout(this);
        telemetry.setOrientation(LinearLayout.HORIZONTAL);
        LinearLayout fpsCard = telemetryCard("FPS ALVO", "60");
        LinearLayout presentCard = telemetryCard("PRESENT", "AUTO");
        LinearLayout resCard = telemetryCard("RES", "NATIVA");
        telemetryPresent = (TextView) presentCard.getTag();
        telemetryRes = (TextView) resCard.getTag();
        LinearLayout.LayoutParams cardParams =
            new LinearLayout.LayoutParams(0, -2, 1);
        telemetry.addView(fpsCard, cardParams);
        LinearLayout.LayoutParams midParams =
            new LinearLayout.LayoutParams(0, -2, 1);
        midParams.setMargins(dp(10), 0, dp(10), 0);
        telemetry.addView(presentCard, midParams);
        telemetry.addView(resCard, new LinearLayout.LayoutParams(0, -2, 1));
        content.addView(telemetry);

        // Setup do jogo: pasta/XEX/imagem continuam aqui, fora do viewer.
        banner = launcherText("Selecione a pasta do jogo", 16, LAUNCHER_TEXT, true);
        banner.setPadding(0, dp(20), 0, 0);
        content.addView(banner);
        diagnostics = launcherText("", 12, LAUNCHER_MUTED, false);
        diagnostics.setPadding(0, dp(6), 0, dp(12));
        content.addView(diagnostics);

        LinearLayout setupButtons = new LinearLayout(this);
        setupButtons.setOrientation(LinearLayout.HORIZONTAL);
        folderButton = launcherButton("Pasta do jogo", v -> chooseTree());
        xexButton = launcherButton("Selecionar XEX", v -> chooseXex());
        setupButtons.addView(folderButton, new LinearLayout.LayoutParams(0, -2, 1));
        LinearLayout.LayoutParams xexParams =
            new LinearLayout.LayoutParams(0, -2, 1);
        xexParams.setMargins(dp(10), 0, 0, 0);
        setupButtons.addView(xexButton, xexParams);
        content.addView(setupButtons);

        LinearLayout logButtons = new LinearLayout(this);
        logButtons.setOrientation(LinearLayout.HORIZONTAL);
        logButtons.setPadding(0, dp(10), 0, 0);
        logButtons.addView(launcherButton("Log", v -> setLogVisible(!logVisible)),
            new LinearLayout.LayoutParams(0, -2, 1));
        LinearLayout.LayoutParams exportParams =
            new LinearLayout.LayoutParams(0, -2, 1);
        exportParams.setMargins(dp(10), 0, 0, 0);
        logButtons.addView(launcherButton("Exportar log", v -> shareLog()),
            exportParams);
        content.addView(logButtons);

        TextView note = launcherText(
            "Valores salvos na hora. Vídeo/performance/textura/áudio aplicam "
            + "ao JOGAR (log HUB_CONFIG); HUD e controles, imediatamente. "
            + "Render interno do guest: 1280x720.", 11, LAUNCHER_MUTED, false);
        note.setPadding(0, dp(16), 0, 0);
        content.addView(note);

        launcherConfig = new LinearLayout(this);
        launcherConfig.setOrientation(LinearLayout.VERTICAL);
        content.addView(launcherConfig);
        refreshLauncherConfig();

        // Rodapé fixo: JOGAR grande + estado do jogo.
        LinearLayout footer = new LinearLayout(this);
        footer.setOrientation(LinearLayout.VERTICAL);
        footer.setPadding(dp(20), dp(10), dp(20), dp(18));
        footer.setBackgroundColor(LAUNCHER_BG);
        playButton = new Button(this);
        playButton.setText("JOGAR  ›");
        playButton.setTextSize(20);
        playButton.setTypeface(Typeface.DEFAULT, Typeface.BOLD);
        playButton.setAllCaps(false);
        playButton.setTextColor(LAUNCHER_TEXT);
        playButton.setMinHeight(0);
        playButton.setMinimumHeight(0);
        playButton.setPadding(0, dp(16), 0, dp(16));
        playButton.setBackground(solidCard(LAUNCHER_RED, 14));
        playButton.setEnabled(false);
        playButton.setOnClickListener(v -> onPlayClicked());
        footer.addView(playButton, new LinearLayout.LayoutParams(-1, -2));
        launcherStatus = launcherText("", 12, LAUNCHER_MUTED, false);
        launcherStatus.setGravity(Gravity.CENTER_HORIZONTAL);
        launcherStatus.setPadding(0, dp(10), 0, 0);
        footer.addView(launcherStatus);
        launcher.addView(footer);
        return launcher;
    }

    /** Auto-start (extra de teste): espera preparar/importar e toca JOGAR. */
    private void autoStart(int attempt) {
        if (destroyed || runnerActive || pendingPlay || viewerVisible) return;
        if (busy || !readyToRun()) {
            if (attempt < 40) ui.postDelayed(() -> autoStart(attempt + 1), 500);
            return;
        }
        onPlayClicked();
    }

    /** JOGAR: gira p/ landscape, mostra o viewer e só então inicia o runner. */
    private void onPlayClicked() {
        if (busy || runnerActive || pendingPlay || !readyToRun()) return;
        saveHubConfig();
        pendingPlay = true;
        pendingPlayAttempts = 0;
        viewerVisible = true;
        launcherRoot.setVisibility(View.GONE);
        viewerRoot.setVisibility(View.VISIBLE);
        setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_LANDSCAPE);
        updateOverlay();
        ui.postDelayed(this::tryStartAfterRotate, 150);
    }

    /** Espera a janela ficar landscape p/ a surface nascer no tamanho certo. */
    private void tryStartAfterRotate() {
        if (destroyed || !pendingPlay) return;
        if (viewerRoot.getWidth() <= viewerRoot.getHeight()
                && pendingPlayAttempts++ < 20) {
            ui.postDelayed(this::tryStartAfterRotate, 100);
            return;
        }
        pendingPlay = false;
        if (!startRunner()) returnToLauncher();
    }

    /** Volta ao launcher portrait e abandona a fila da surface do viewer. */
    private void returnToLauncher() {
        pendingPlay = false;
        viewerVisible = false;
        controlsVisible = false;
        if (touchControls != null) {
            touchControls.releaseAll();
            touchControls.setControlsVisible(false);
        }
        if (surfaceView != null) {
            surfaceView.getHolder().removeCallback(this);
            viewerRoot.removeView(surfaceView);
            surfaceView = null;
        }
        surfaceReady = false;
        viewerRoot.setVisibility(View.GONE);
        launcherRoot.setVisibility(View.VISIBLE);
        setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_PORTRAIT);
        refreshLauncherConfig();
        updateOverlay();
    }

    private TextView hubSection(String text) {
        TextView t = launcherText(text, 12, LAUNCHER_RED, true);
        t.setLetterSpacing(0.12f);
        t.setPadding(0, dp(22), 0, dp(2));
        return t;
    }

    /** Linha da lista: label + descrição à esquerda, valor ativo à direita. */
    private void hubRow(String label, String desc, Supplier<String> value,
                        Runnable onTap) {
        LinearLayout row = new LinearLayout(this);
        row.setOrientation(LinearLayout.HORIZONTAL);
        row.setGravity(Gravity.CENTER_VERTICAL);
        row.setPadding(0, dp(11), 0, dp(11));
        LinearLayout texts = new LinearLayout(this);
        texts.setOrientation(LinearLayout.VERTICAL);
        texts.addView(launcherText(label, 15, LAUNCHER_TEXT, false));
        if (desc != null) {
            TextView d = launcherText(desc, 11, LAUNCHER_MUTED, false);
            d.setPadding(0, dp(2), 0, 0);
            texts.addView(d);
        }
        row.addView(texts, new LinearLayout.LayoutParams(0, -2, 1));
        TextView v = launcherText(value.get(), 14, LAUNCHER_MUTED, false);
        v.setPadding(dp(12), dp(6), 0, dp(6));
        row.addView(v);
        row.setOnClickListener(view -> onTap.run());
        launcherConfig.addView(row);
        View divider = new View(this);
        divider.setBackgroundColor(LAUNCHER_DIVIDER);
        launcherConfig.addView(divider, new LinearLayout.LayoutParams(-1, 1));
    }

    private void hubToggle(String label, String desc, Supplier<Boolean> get,
                           Consumer<Boolean> set) {
        hubRow(label, desc, () -> get.get() ? "Ligado" : "Desligado", () -> {
            set.accept(!get.get());
            hub.markCustom();
            saveHubConfig();
            refreshLauncherConfig();
            updateOverlay();
        });
    }

    private void hubCycle(String label, String desc, String[] values,
                          String[] labels, Supplier<String> get,
                          Consumer<String> set) {
        hubCycle(label, desc, values, labels, get, set, true);
    }

    private void hubCycle(String label, String desc, String[] values,
                          String[] labels, Supplier<String> get,
                          Consumer<String> set, boolean markCustom) {
        hubRow(label, desc,
            () -> {
                for (int i = 0; i < values.length; i++)
                    if (values[i].equals(get.get())) return labels[i];
                return get.get();
            },
            () -> {
                int cur = 0;
                for (int i = 0; i < values.length; i++)
                    if (values[i].equals(get.get())) cur = i;
                set.accept(values[(cur + 1) % values.length]);
                if (markCustom) hub.markCustom();
                saveHubConfig();
                refreshLauncherConfig();
                updateOverlay();
            });
    }

    private void refreshTelemetry() {
        if (telemetryPresent != null)
            telemetryPresent.setText("fifo_relaxed".equals(hub.presentMode)
                ? "FIFO RELAX" : hub.presentMode.toUpperCase(Locale.US));
        if (telemetryRes != null)
            telemetryRes.setText("native".equals(hub.presentRes) ? "NATIVA"
                : "1920x1080".equals(hub.presentRes) ? "1080p"
                : "1280x720".equals(hub.presentRes) ? "720p" : "540p");
    }

    private void refreshLauncherConfig() {
        if (launcherConfig == null) return;
        refreshTelemetry();
        launcherConfig.removeAllViews();

        launcherConfig.addView(hubSection("PERFORMANCE"));
        hubCycle("Preset", "Aplica um conjunto às opções abaixo",
            new String[]{"equilibrado", "maximo", "compatibilidade", "personalizado"},
            new String[]{"Equilibrado", "Máximo", "Compatibilidade", "Personalizado"},
            () -> hub.preset,
            v -> { if (!"personalizado".equals(v)) hub.applyPreset(v);
                   else hub.preset = v; },
            false);
        hubToggle("Cache de pipelines (disco)",
            "Blob VkPipelineCache entre execuções (opt-in)",
            () -> hub.pipeCache, v -> hub.pipeCache = v);
        hubToggle("Cache de tradução de shaders (disco)",
            "SPIR-V traduzido entre execuções (opt-in)",
            () -> hub.translateCache, v -> hub.translateCache = v);
        hubToggle("Descriptor memo", "Reuso do último descriptor set (opt-in, neutro medido)",
            () -> hub.descMemo, v -> hub.descMemo = v);

        launcherConfig.addView(hubSection("VÍDEO / PRESENT"));
        hubCycle("Present mode", "Auto = MAILBOX, depois FIFO_RELAXED, depois FIFO",
            new String[]{"auto", "fifo_relaxed", "fifo"},
            new String[]{"Auto", "FIFO relaxado", "FIFO"},
            () -> hub.presentMode, v -> hub.presentMode = v);
        hubToggle("Present só em frame novo",
            "Sem re-blit do mesmo frame (correção do flicker r54e)",
            () -> hub.presentOnLatch, v -> hub.presentOnLatch = v);
        hubToggle("1 latch completo por swap",
            "Não publica estágio intermediário vídeo/UI (flicker r54e)",
            () -> hub.latchDefer, v -> hub.latchDefer = v);
        hubCycle("Imagens da swapchain", "3 = triple buffer",
            new String[]{"2", "3", "4"}, new String[]{"2", "3", "4"},
            () -> String.valueOf(hub.swapchainImages),
            v -> hub.swapchainImages = Integer.parseInt(v));
        hubCycle("Resolução de apresentação",
            "Swapchain/compositor; render interno segue 1280x720",
            new String[]{"native", "1920x1080", "1280x720", "960x540"},
            new String[]{"Nativa", "1920x1080", "1280x720", "960x540"},
            () -> hub.presentRes, v -> hub.presentRes = v);

        launcherConfig.addView(hubSection("TEXTURA / PREPARE"));
        hubToggle("Upload de textura via GPU copy", "Sem memcpy p/ staging (r53)",
            () -> hub.texGpuCopy, v -> hub.texGpuCopy = v);
        hubToggle("Cache rápido de textura", "TF cache por fetch constant (r52)",
            () -> hub.texFast, v -> hub.texFast = v);
        hubToggle("Cache de atributos pequenos", "Rects/UI sem re-decode (r54)",
            () -> hub.attrSmall, v -> hub.attrSmall = v);
        hubToggle("Fingerprint 1 amostra", "Opt-in: medido pior no device, manter desligado (r54)",
            () -> hub.fpOne, v -> hub.fpOne = v);
        hubToggle("Dedup de hook de resolve", "Sync sem re-hookar região (r54)",
            () -> hub.hookDedup, v -> hub.hookDedup = v);
        hubToggle("SSBO lazy fundido", "Swap-copy direto, write-only (r54)",
            () -> hub.lazyFused, v -> hub.lazyFused = v);
        hubToggle("SSBO dedup pequeno", "Array linear em vez de map (r54)",
            () -> hub.ssboSmallmap, v -> hub.ssboSmallmap = v);
        hubToggle("TF cache estável 16 vias", "Memo-populate + janela estável (r54d)",
            () -> hub.tfCache, v -> hub.tfCache = v);

        launcherConfig.addView(hubSection("CONTROLES"));
        hubToggle("Mostrar ao executar", "Overlay touch ao iniciar o jogo",
            () -> hub.controlsOnStart, v -> {
                hub.controlsOnStart = v;
                controlsVisible = v && runnerActive;
                touchControls.setControlsVisible(controlsVisible);
            });
        hubCycle("Opacidade dos controles", null,
            new String[]{"40", "60", "80", "100"},
            new String[]{"40%", "60%", "80%", "100%"},
            () -> String.valueOf(hub.controlsOpacity),
            v -> {
                hub.controlsOpacity = Integer.parseInt(v);
                touchControls.setAlpha(hub.controlsOpacity / 100f);
            });

        launcherConfig.addView(hubSection("ÁUDIO"));
        hubCycle("Volume", "audio.cfg lido pelo runner ao registrar o áudio",
            new String[]{"0", "25", "50", "75", "100"},
            new String[]{"Mudo", "25%", "50%", "75%", "100%"},
            () -> String.valueOf(hub.volume),
            v -> hub.volume = Integer.parseInt(v));

        launcherConfig.addView(hubSection("HUD / LOG"));
        hubToggle("HUD ao executar", "FPS/frame/draws em tempo real",
            () -> hub.hudOnStart, v -> { hub.hudOnStart = v; hudVisible = v; });
        hubToggle("Log ao executar", "Abre o visualizador de runner.log",
            () -> hub.logOnStart, v -> hub.logOnStart = v);
        hubToggle("Diagnóstico de timing", "Contadores por etapa no log (custo extra)",
            () -> hub.diagTiming, v -> hub.diagTiming = v);

        launcherConfig.addView(hubSection("RESTAURAR"));
        hubRow("Padrões seguros", "Equilibrado + nativa + volume 100%",
            () -> "Restaurar", () -> {
                hub = new HubConfig();
                hudVisible = hub.hudOnStart;
                touchControls.setAlpha(1f);
                saveHubConfig();
                refreshLauncherConfig();
                updateOverlay();
            });
    }

    // ---------- seleção ----------

    private void chooseXex() {
        if (busy || runnerActive) return;
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT);
        intent.addCategory(Intent.CATEGORY_OPENABLE);
        intent.setType("*/*");
        intent.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION);
        startActivityForResult(intent, PICK_XEX);
    }

    private void chooseTree() {
        if (busy || runnerActive) return;
        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
        intent.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION |
                        Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION);
        startActivityForResult(intent, PICK_TREE);
    }

    @Override protected void onActivityResult(int request, int result, Intent data) {
        super.onActivityResult(request, result, data);
        if (result != RESULT_OK || data == null || data.getData() == null) return;
        Uri uri = data.getData();
        if (request == PICK_TREE) {
            try {
                getContentResolver().takePersistableUriPermission(
                    uri, Intent.FLAG_GRANT_READ_URI_PERMISSION);
            } catch (SecurityException ignored) { }
            io.execute(() -> importGameFolder(uri));
        } else if (request == PICK_XEX) {
            io.execute(() -> importXex(uri));
        }
    }

    // ---------- importação / geração (thread io) ----------

    private void setBusy(boolean value, String status) {
        busy = value;
        if (status != null) statusLine = status;
        ui.post(this::updateOverlay);
    }

    private void prepareExistingFiles() {
        if (!xexFile().isFile()) { ui.post(this::updateOverlay); return; }
        setBusy(true, "Preparando imagem do jogo a partir do XEX já salvo…");
        String error = ensureMappedImage();
        setBusy(false, error == null
            ? "Pronto: XEX e imagem gerada. Selecione a pasta do jogo (assets) ou execute."
            : null);
        if (error != null) lastError = error;
        ui.post(this::updateOverlay);
    }

    private void importXex(Uri uri) {
        setBusy(true, "Copiando default.xex…");
        try {
            copyUriToFile(uri, xexFile());
        } catch (Exception e) {
            lastError = "Falha copiando o XEX: " + e.getMessage();
            setBusy(false, "Não consegui copiar o XEX selecionado.");
            return;
        }
        setBusy(true, "Gerando imagem do jogo a partir do XEX…");
        String error = ensureMappedImage();
        if (error != null) {
            lastError = error;
            setBusy(false, "XEX inválido para este port — veja o erro abaixo.");
        } else {
            setBusy(false, "XEX pronto e imagem gerada. Falta a pasta do jogo (assets) "
                           + "se ainda não selecionou; depois Execute.");
        }
        ui.post(this::updateOverlay);
    }

    /** Gera mapped_guest.bin se faltar ou se o XEX mudou (cache por SHA-256). */
    private String ensureMappedImage() {
        try {
            String hash = sha256Hex(xexFile());
            File mapped = mappedFile();
            if (mapped.isFile() && mapped.length() == EXPECTED_MAPPED_SIZE
                    && metaFile().isFile()) {
                String meta = new String(readAll(metaFile()), StandardCharsets.UTF_8).trim();
                if (meta.equals(hash)) return null;  // cache válido
            }
            String result = nativePrepareMappedImage(
                xexFile().getAbsolutePath(), mapped.getAbsolutePath());
            if (result == null || !result.startsWith("OK"))
                return result == null ? "Falha gerando a imagem do jogo."
                                      : result.replaceFirst("^ERRO ", "");
            writeAll(metaFile(), hash.getBytes(StandardCharsets.UTF_8));
            return null;
        } catch (Exception e) {
            return "Falha gerando a imagem do jogo: " + e.getMessage();
        }
    }

    private static final class TreeEntry {
        final String relativePath;
        final Uri uri;
        final long size;
        TreeEntry(String p, Uri u, long s) { relativePath = p; uri = u; size = s; }
    }

    private void importGameFolder(Uri treeUri) {
        setBusy(true, "Lendo a pasta do jogo…");
        try {
            List<TreeEntry> entries = enumerateTree(treeUri);
            if (entries.isEmpty()) {
                lastError = "Pasta selecionada está vazia ou sem acesso.";
                setBusy(false, "Pasta vazia — selecione a pasta com os arquivos do F1 2013.");
                return;
            }
            long total = 0;
            for (TreeEntry e : entries) if (e.size > 0) total += e.size;
            StatFs stat = new StatFs(getFilesDir().getAbsolutePath());
            if (total > 0 && stat.getAvailableBytes() < total + 64L * 1024 * 1024) {
                lastError = "Espaço insuficiente: precisa de ~" + mb(total)
                    + " MB livres no aparelho.";
                setBusy(false, "Sem espaço para copiar a pasta do jogo.");
                return;
            }
            File tmpDir = new File(getFilesDir(), "game.tmp");
            deleteRecursive(tmpDir);
            if (!tmpDir.mkdirs()) throw new Exception("não criei pasta temporária");
            long copied = 0;
            long lastReport = 0;
            for (TreeEntry e : entries) {
                File dest = new File(tmpDir, e.relativePath);
                File parent = dest.getParentFile();
                if (parent != null && !parent.exists()) parent.mkdirs();
                copied += copyUriToFile(e.uri, dest);
                long now = System.currentTimeMillis();
                if (now - lastReport > 500) {
                    lastReport = now;
                    statusLine = "Copiando arquivos do jogo… " + mb(copied)
                        + (total > 0 ? " / " + mb(total) + " MB" : " MB");
                    ui.post(this::updateOverlay);
                }
            }
            // Troca atômica-ish: game.tmp vira game/ só com a cópia completa.
            File oldDir = new File(getFilesDir(), "game.old");
            deleteRecursive(oldDir);
            if (gameDir().exists() && !gameDir().renameTo(oldDir))
                throw new Exception("não consegui substituir a pasta antiga");
            if (!tmpDir.renameTo(gameDir()))
                throw new Exception("não consegui finalizar a pasta do jogo");
            deleteRecursive(oldDir);

            File xexInFolder = new File(gameDir(), "default.xex");
            if (xexInFolder.isFile()) {
                copyFile(xexInFolder, xexFile());
                setBusy(true, "Pasta copiada. Gerando imagem do jogo a partir do XEX…");
                String error = ensureMappedImage();
                if (error != null) {
                    lastError = error;
                    setBusy(false, "Arquivos copiados, mas o default.xex da pasta "
                                   + "não serve para este port — veja o erro.");
                } else {
                    setBusy(false, "Tudo pronto: pasta do jogo copiada e imagem gerada. "
                                   + "Toque JOGAR.");
                }
            } else {
                setBusy(false, "Pasta copiada (" + entries.size() + " arquivos), mas sem "
                               + "default.xex na raiz — selecione o XEX no botão 2.");
            }
        } catch (Exception e) {
            lastError = "Falha importando a pasta: " + e.getMessage();
            setBusy(false, "Falha ao importar a pasta do jogo — veja o erro abaixo.");
        }
        ui.post(this::updateOverlay);
    }

    private List<TreeEntry> enumerateTree(Uri treeUri) throws Exception {
        String rootId = DocumentsContract.getTreeDocumentId(treeUri);
        List<TreeEntry> out = new ArrayList<>();
        ArrayDeque<String[]> stack = new ArrayDeque<>();  // {docId, prefixo}
        stack.push(new String[]{rootId, ""});
        while (!stack.isEmpty()) {
            String[] cur = stack.pop();
            Uri children = DocumentsContract.buildChildDocumentsUriUsingTree(treeUri, cur[0]);
            try (Cursor c = getContentResolver().query(children, new String[]{
                    DocumentsContract.Document.COLUMN_DOCUMENT_ID,
                    DocumentsContract.Document.COLUMN_DISPLAY_NAME,
                    DocumentsContract.Document.COLUMN_MIME_TYPE,
                    DocumentsContract.Document.COLUMN_SIZE}, null, null, null)) {
                if (c == null) continue;
                while (c.moveToNext()) {
                    String id = c.getString(0);
                    String name = c.getString(1);
                    String mime = c.getString(2);
                    long size = c.isNull(3) ? -1 : c.getLong(3);
                    if (name == null || name.contains("/") || name.equals("..")) continue;
                    String rel = cur[1].isEmpty() ? name : cur[1] + "/" + name;
                    if (DocumentsContract.Document.MIME_TYPE_DIR.equals(mime)) {
                        stack.push(new String[]{id, rel});
                    } else {
                        Uri doc = DocumentsContract.buildDocumentUriUsingTree(treeUri, id);
                        out.add(new TreeEntry(rel, doc, size));
                    }
                }
            }
        }
        return out;
    }

    // ---------- helpers de arquivo ----------

    private long copyUriToFile(Uri uri, File dest) throws Exception {
        File tmp = new File(dest.getAbsolutePath() + ".part");
        long total = 0;
        try (InputStream in = getContentResolver().openInputStream(uri);
             FileOutputStream out = new FileOutputStream(tmp)) {
            if (in == null) throw new Exception("provedor não abriu " + dest.getName());
            byte[] buffer = new byte[1024 * 1024];
            int n;
            while ((n = in.read(buffer)) != -1) { out.write(buffer, 0, n); total += n; }
            out.getFD().sync();
        }
        if (!tmp.renameTo(dest)) {
            // rename pode falhar se destino existe em alguns FS: apaga e tenta.
            dest.delete();
            if (!tmp.renameTo(dest)) throw new Exception("não finalizei " + dest.getName());
        }
        return total;
    }

    private void copyFile(File src, File dest) throws Exception {
        File tmp = new File(dest.getAbsolutePath() + ".part");
        try (InputStream in = new FileInputStream(src);
             FileOutputStream out = new FileOutputStream(tmp)) {
            byte[] buffer = new byte[1024 * 1024];
            int n;
            while ((n = in.read(buffer)) != -1) out.write(buffer, 0, n);
            out.getFD().sync();
        }
        if (!tmp.renameTo(dest)) {
            dest.delete();
            if (!tmp.renameTo(dest)) throw new Exception("não finalizei " + dest.getName());
        }
    }

    private static byte[] readAll(File f) throws Exception {
        try (InputStream in = new FileInputStream(f)) {
            byte[] data = new byte[(int) f.length()];
            int off = 0;
            while (off < data.length) {
                int n = in.read(data, off, data.length - off);
                if (n < 0) break;
                off += n;
            }
            return data;
        }
    }

    private static void writeAll(File f, byte[] data) throws Exception {
        try (FileOutputStream out = new FileOutputStream(f)) {
            out.write(data);
            out.getFD().sync();
        }
    }

    private static String sha256Hex(File f) throws Exception {
        MessageDigest digest = MessageDigest.getInstance("SHA-256");
        try (InputStream in = new FileInputStream(f)) {
            byte[] buffer = new byte[1024 * 1024];
            int n;
            while ((n = in.read(buffer)) != -1) digest.update(buffer, 0, n);
        }
        StringBuilder sb = new StringBuilder();
        for (byte b : digest.digest()) sb.append(String.format("%02x", b));
        return sb.toString();
    }

    private static void deleteRecursive(File f) {
        if (f == null || !f.exists()) return;
        File[] children = f.listFiles();
        if (children != null) for (File c : children) deleteRecursive(c);
        f.delete();
    }

    private static long mb(long bytes) { return bytes / (1024 * 1024); }

    private int countFiles(File dir) {
        File[] children = dir.listFiles();
        if (children == null) return 0;
        int n = 0;
        for (File c : children) n += c.isDirectory() ? countFiles(c) : 1;
        return n;
    }

    // ---------- execução ----------

    private boolean readyToRun() {
        return xexFile().isFile() && mappedFile().isFile()
            && mappedFile().length() == EXPECTED_MAPPED_SIZE;
    }

    private boolean startRunner() {
        if (busy || !readyToRun()) return false;
        // Rodada 9: JOGAR NÃO exige tela diagnóstica PRESENT (era o
        // travamento da v199: restore falhava IN_USE e o JOGAR morria
        // junto). Cada execução recebe uma SurfaceView NOVA (BufferQueue
        // novo): a conexão do produtor anterior — diagnóstica ou runner
        // morto por _Exit sem teardown — fica na fila antiga e não pode
        // recusar o vkCreateAndroidSurfaceKHR do runner com
        // VK_ERROR_NATIVE_WINDOW_IN_USE_KHR.
        if (!surfaceCycle.beginStart()) return false;
        restoreGeneration++;  // cancela restore/retry pendente
        runnerActive = true;
        statusLine = "Executando o jogo…";
        lastError = NO_ERROR;
        // Nova sessão de depuração: zera métricas/HUD/log e invalida
        // qualquer lote de poll da execução anterior ainda em voo.
        logGeneration++;
        metrics.reset(System.currentTimeMillis());
        metricsActive = true;
        logRing.clear();
        logSeqTotal = 0;
        logShownSeq = 0;
        if (logText != null) logText.setText("");
        lastHudText = null;
        lastWatchdogText = null;
        saveHubConfig();  // hub.cfg/audio.cfg frescos p/ o processo :runner
        controlsVisible = hub.controlsOnStart;
        touchControls.setControlsVisible(controlsVisible);
        touchControls.setAlpha(hub.controlsOpacity / 100f);
        hudVisible = hub.hudOnStart;
        if (hub.logOnStart) setLogVisible(true);
        runnerLogOffset = 0;
        updateOverlay();
        new File(getFilesDir(), "present.stats").delete();
        File runnerLog = new File(getFilesDir(), "runner.log");
        try (FileOutputStream clear = new FileOutputStream(runnerLog, false)) {
            clear.getFD().sync();
        } catch (Exception e) {
            surfaceCycle.abortStart();
            runnerActive = false;
            metricsActive = false;
            lastError = "Não foi possível iniciar runner.log: " + e.getMessage();
            updateOverlay();
            return false;
        }
        // Teardown completo da diagnóstica (swapchain -> surface ->
        // device -> instance -> ANativeWindow_release, no host) ANTES de
        // trocar a fila; o launch acontece no surfaceCreated da view nova.
        nativeDestroySurface();
        surfaceReady = false;
        addToLogRing("[app] JOGAR: viewer landscape, tela nova p/ o runner");
        recreateSurfaceView();
        return true;
    }

    /** surfaceCreated em STARTING: entrega a surface fresca ao :runner. */
    private void launchRunner(Surface window) {
        if (window == null || !window.isValid()) {
            endRunnerSession("Runner não executou",
                "Tela (Surface) nova inválida — toque JOGAR de novo");
            return;
        }
        Intent request = new Intent(this, RunnerService.class);
        request.putExtra(RunnerService.EXTRA_SURFACE, window);
        request.putExtra(RunnerService.EXTRA_MAPPED, mappedFile().getAbsolutePath());
        request.putExtra(RunnerService.EXTRA_XEX, xexFile().getAbsolutePath());
        try {
            startService(request);
            surfaceCycle.markRunnerLaunched();
            // runnerLogPoller já roda desde o onCreate (100 ms executando).
        } catch (Exception e) {
            endRunnerSession("Runner não executou",
                "Falha ao iniciar o runner: " + e.getMessage());
        }
        updateOverlay();
    }

    /**
     * Troca a SurfaceView por uma nova (BufferQueue novo). A fila antiga —
     * possivelmente ainda conectada ao produtor da execução anterior — é
     * abandonada com a layer removida; o SurfaceFlinger a recolhe. O
     * surfaceCreated da view nova despacha pelo SurfaceCycle.
     */
    private void recreateSurfaceView() {
        SurfaceView old = surfaceView;
        if (old != null) {
            old.getHolder().removeCallback(this);
            viewerRoot.removeView(old);
        }
        surfaceView = new SurfaceView(this);
        surfaceView.getHolder().addCallback(this);
        viewerRoot.addView(surfaceView, 0, new FrameLayout.LayoutParams(-1, -1));
    }

    /** Mata o processo :runner (mesmo pacote) se ele ainda estiver vivo. */
    private void killRunnerProcess() {
        try {
            ActivityManager am =
                (ActivityManager) getSystemService(Context.ACTIVITY_SERVICE);
            if (am != null) am.killBackgroundProcesses(getPackageName());
        } catch (Exception ignored) { }
    }

    private boolean runnerProcessAlive() {
        try {
            ActivityManager am =
                (ActivityManager) getSystemService(Context.ACTIVITY_SERVICE);
            if (am == null) return false;
            List<ActivityManager.RunningAppProcessInfo> procs =
                am.getRunningAppProcesses();
            if (procs == null) return false;
            for (ActivityManager.RunningAppProcessInfo proc : procs) {
                if (proc.processName != null
                        && proc.processName.endsWith(":runner")) return true;
            }
        } catch (Exception ignored) { }
        return false;
    }

    /**
     * Fim da execução (broadcast, fatal no log ou falha de launch), uma
     * única vez pelo SurfaceCycle: mata o :runner, AGUARDA a morte dele
     * (é a morte que desconecta o produtor Vulkan da fila antiga quando o
     * guest sai via _Exit sem teardown) e só então recria a diagnóstica —
     * numa SurfaceView nova, nunca na ANativeWindow da execução anterior.
     */
    private void endRunnerSession(String status, String error) {
        if (!surfaceCycle.beginRestore()) return;
        runnerActive = false;
        statusLine = status;
        if (error != null) lastError = error;
        controlsVisible = false;
        touchControls.releaseAll();
        touchControls.setControlsVisible(false);
        // Drena as últimas linhas do log ainda contando métricas;
        // depois disso, linhas novas são só do visualizador.
        final int generation = logGeneration;
        ui.postDelayed(() -> {
            if (generation == logGeneration) metricsActive = false;
        }, 1500);
        updateOverlay();
        // stopService derruba a importância do :runner p/ o
        // killBackgroundProcesses conseguir matá-lo de fato.
        try { stopService(new Intent(this, RunnerService.class)); }
        catch (Exception ignored) { }
        killRunnerProcess();
        final int restoreGen = ++restoreGeneration;
        final long startedMs = System.currentTimeMillis();
        waitRunnerDeathThenRestore(restoreGen, startedMs);
    }

    private void waitRunnerDeathThenRestore(int generation, long startedMs) {
        if (destroyed || generation != restoreGeneration) return;
        long waitedMs = System.currentTimeMillis() - startedMs;
        if (!runnerProcessAlive()) {
            addToLogRing("[app] processo :runner encerrado (espera "
                + waitedMs + "ms); voltando ao launcher");
            surfaceCycle.diagnosticSettled();
            returnToLauncher();
            return;
        }
        if (waitedMs >= SurfaceCycle.RUNNER_DEATH_TIMEOUT_MS) {
            // Fila nova torna a diagnóstica independente da fila presa;
            // o timeout fica logado em vez de virar loop de tentativas.
            addToLogRing("[app] :runner ainda vivo após " + waitedMs
                + "ms; voltando ao launcher mesmo assim (fila abandonada)");
            surfaceCycle.diagnosticSettled();
            returnToLauncher();
            return;
        }
        ui.postDelayed(() -> waitRunnerDeathThenRestore(generation, startedMs),
                       SurfaceCycle.RUNNER_DEATH_POLL_MS);
    }

    private final BroadcastReceiver runnerFinishedReceiver = new BroadcastReceiver() {
        @Override public void onReceive(Context context, Intent intent) {
            int status = intent.getIntExtra("status", 78);
            endRunnerSession("Jogo encerrou (status " + status + "). "
                    + "Frames apresentados: " + metrics.frameTotal,
                intent.getStringExtra("error"));
        }
    };

    /**
     * Poll do runner.log: 100 ms executando (granularidade do FPS/frame
     * time), 500 ms parado (log da execução anterior continua visível/
     * exportável). Lê só os bytes novos a partir do offset, em lote único
     * pra UI thread — sem reler o arquivo inteiro e sem post por linha.
     */
    private final Runnable runnerLogPoller = new Runnable() {
        @Override public void run() {
            if (destroyed) return;
            if (!pollQueued) {
                pollQueued = true;
                final int generation = logGeneration;
                io.execute(() -> {
                    List<String> batch = readNewLogLines();
                    pollQueued = false;
                    if (!batch.isEmpty()) {
                        long readMs = System.currentTimeMillis();
                        ui.post(() -> {
                            if (!destroyed && generation == logGeneration)
                                processLogBatch(batch, readMs);
                        });
                    }
                });
            }
            ui.postDelayed(this, runnerActive ? 100 : 500);
        }
    };

    /** Thread io: devolve as linhas completas novas do runner.log. */
    private List<String> readNewLogLines() {
        List<String> lines = new ArrayList<>();
        File log = new File(getFilesDir(), "runner.log");
        if (!log.isFile()) return lines;
        try (RandomAccessFile input = new RandomAccessFile(log, "r")) {
            long length = input.length();
            if (length < runnerLogOffset) runnerLogOffset = 0;
            // Log antigo grande na abertura: lê só a cauda (512 KB).
            if (runnerLogOffset == 0 && !runnerActive && length > 512 * 1024) {
                runnerLogOffset = length - 512 * 1024;
                input.seek(runnerLogOffset);
                int b;
                int skipped = 0;
                while ((b = input.read()) != -1 && b != '\n' && skipped++ < 8192) { }
                runnerLogOffset = input.getFilePointer();
                lines.add("[app] mostrando a cauda do runner.log anterior");
            }
            long available = length - runnerLogOffset;
            if (available <= 0) return lines;
            int toRead = (int) Math.min(available, 1024 * 1024);
            byte[] buffer = new byte[toRead];
            input.seek(runnerLogOffset);
            input.readFully(buffer);
            // Só consome até o último '\n': linha parcial fica pro próximo
            // poll (o readLine antigo a entregava quebrada em duas).
            int lastNewline = -1;
            for (int i = toRead - 1; i >= 0; i--) {
                if (buffer[i] == '\n') { lastNewline = i; break; }
            }
            if (lastNewline < 0 && toRead < 1024 * 1024) return lines;
            int consumed = lastNewline >= 0 ? lastNewline + 1 : toRead;
            runnerLogOffset += consumed;
            String chunk = new String(buffer, 0, consumed, StandardCharsets.UTF_8);
            int start = 0;
            for (int i = 0; i < chunk.length(); i++) {
                if (chunk.charAt(i) == '\n') {
                    String line = chunk.substring(start, i);
                    if (line.endsWith("\r")) line = line.substring(0, line.length() - 1);
                    lines.add(line);
                    start = i + 1;
                }
            }
            if (start < chunk.length()) lines.add(chunk.substring(start));
        } catch (Exception ignored) { }
        return lines;
    }

    private void processLogBatch(List<String> batch, long readMs) {
        for (String line : batch) observeRunnerLine(line, readMs);
        if (logVisible) refreshLogView();
    }

    private void addToLogRing(String line) {
        String stored = line.length() > 512 ? line.substring(0, 512) + "…" : line;
        logRing.addLast(new LogLine(++logSeqTotal, stored));
        while (logRing.size() > LOG_RING_CAPACITY) logRing.pollFirst();
    }

    private void observeRunnerLine(String line, long nowMs) {
        addToLogRing(line);
        if (!metricsActive) return;  // log antigo: só visualizador/exportar

        if (line.startsWith("UNMAPPED PPC CALL") || line.startsWith("INVALID PPC TARGET")) {
            // Runner morre (_Exit 79/80) sem broadcast e sem teardown
            // Vulkan: endRunnerSession mata/aguarda o :runner e recria a
            // diagnóstica em fila nova (nunca na janela desta execução).
            metrics.lastEvent = HudMetrics.summarize(line, 90);
            endRunnerSession("Parou: chamada PPC nao mapeada — veja o Log/Exportar",
                line.trim());
            return;
        }
        if (line.startsWith("guest fault signal=")) {
            metrics.lastEvent = HudMetrics.summarize(line, 90);
            endRunnerSession("O jogo crashou (fault guest) — veja o Log/Exportar",
                line.trim());
            return;
        }
        if (line.startsWith("RUNNER_SURFACE_ERROR")) {
            lastError = "Surface Vulkan do runner: "
                + line.substring("RUNNER_SURFACE_ERROR".length()).trim();
            metrics.lastEvent = HudMetrics.summarize(line, 90);
            updateOverlay();
            return;
        }
        // Sondagem benigna conhecida (v196): não é erro, não vira lastError.
        if (HudMetrics.isBenignShaderDump(line)) {
            metrics.shaderDumpIgnored++;
            if (metrics.shaderDumpIgnored == 1)
                addToLogRing("[app] sondagem ShaderDumpxe: ignorada (benigna)");
            return;
        }
        if (line.contains("CP_RB_WPTR") || line.contains("PM4_IB_PACKET"))
            metrics.onPm4(nowMs);
        if (line.contains("PM4_DRAW_RENDERED")) metrics.onDraw(nowMs);
        if (line.contains("PM4_DRAW_PRESENTED")) {
            metrics.onFrame(nowMs);
            String info = HudMetrics.parsePresentInfo(line);
            if (info != null && !info.equals(metrics.presentInfo))
                metrics.presentInfo = info;
            if (metrics.frameTotal == 1) {
                statusLine = "Frame real do jogo apresentado na tela";
                updateOverlay();
            }
        }
        if (line.contains("VD_SWAP")) {
            long count = HudMetrics.parseVdSwapCount(line);
            if (count >= 0) metrics.vdSwapCount = count;
        }
        if (line.contains("GUEST_FILE_MISSING")) {
            lastError = "Arquivo do jogo faltando: " + line.trim();
            metrics.lastEvent = HudMetrics.summarize(line, 90);
        } else if (line.contains("PM4_DRAW_SKIPPED")
                || line.contains("PM4_WAIT_REG_MEM_PENDING")
                || line.contains("STALL_DIAG")) {
            metrics.lastGate = HudMetrics.summarize(line, 90);
            metrics.lastEvent = metrics.lastGate;
        } else if (line.contains("XAUDIO_")) {
            metrics.lastAudioEvent = HudMetrics.summarize(line, 70);
            metrics.lastEvent = metrics.lastAudioEvent;
            if (line.contains("FAIL") || line.contains("ERROR")
                    || line.contains("fail") || line.contains("error"))
                lastError = metrics.lastAudioEvent;
        } else if (line.contains("INPUT_IPC")) {
            metrics.lastInputEvent = HudMetrics.summarize(line, 70);
            metrics.lastEvent = metrics.lastInputEvent;
        }
    }

    private void updateOverlay() {
        if (diagnostics == null) return;
        hudPanel.setVisibility(viewerVisible && hudVisible
            ? View.VISIBLE : View.GONE);
        if (launcherChip != null) {
            launcherChip.setEnabled(!runnerActive && !pendingPlay);
            launcherChip.setAlpha(runnerActive ? 0.4f : 1f);
        }
        hudChip.setAlpha(hudVisible ? 1f : 0.55f);
        logChip.setAlpha(logVisible ? 1f : 0.55f);
        controlsChip.setAlpha(controlsVisible ? 1f : 0.55f);

        boolean hasXex = xexFile().isFile();
        boolean hasMapped = mappedFile().isFile()
            && mappedFile().length() == EXPECTED_MAPPED_SIZE;
        // Contar arquivos da pasta a cada refresh é caro: cache de 2 s,
        // e nunca durante a execução.
        long now = System.currentTimeMillis();
        if (!runnerActive && (cachedGameFiles < 0
                || now - cachedGameFilesAtMs > 2000)) {
            cachedGameFiles = gameDir().isDirectory() ? countFiles(gameDir()) : 0;
            cachedGameFilesAtMs = now;
        }
        String text = statusLine + "\n"
            + (cachedGameFiles > 0
                ? "[ok] Pasta do jogo: " + cachedGameFiles + " arquivos"
                : "[ ] Pasta do jogo: não selecionada (assets)") + "\n"
            + (hasXex ? "[ok] XEX selecionado" : "[ ] XEX: não selecionado") + " | "
            + (hasMapped ? "[ok] Imagem gerada pelo app"
                         : "[ ] Imagem: será gerada do XEX") + "\n"
            + "PM4: " + metrics.pm4Total + " | draws: " + metrics.drawTotal
            + " | frames apresentados: " + metrics.frameTotal + "\n"
            + (metrics.lastGate != null ? "Último gate: " + metrics.lastGate + "\n" : "")
            + "Config: " + hub.summary() + "\n"
            + "Último erro: " + lastError;
        if (!text.equals(lastDiagnosticsText)) {
            lastDiagnosticsText = text;
            diagnostics.setText(text);
        }
        boolean canSelect = !busy && !runnerActive && !pendingPlay;
        folderButton.setEnabled(canSelect);
        xexButton.setEnabled(canSelect);
        boolean ready = readyToRun();
        playButton.setEnabled(canSelect && ready);
        playButton.setAlpha(canSelect && ready ? 1f : 0.45f);
        if (banner != null)
            banner.setText(busy ? "Preparando o jogo…"
                : ready && cachedGameFiles > 0 ? "Jogo pronto"
                : ready ? "XEX pronto — falta a pasta do jogo"
                : "Selecione a pasta do jogo");
        if (launcherStatus != null)
            launcherStatus.setText(busy ? statusLine
                : ready && cachedGameFiles > 0
                    ? "Jogo pronto · pasta detectada · imagem gerada"
                : ready ? "Imagem gerada · selecione a pasta do jogo"
                : "Selecione a pasta do jogo ou o XEX para habilitar o JOGAR");
    }

    /** present.stats do processo :runner: {game_total, fps*100, swap_count} ou null. */
    private long[] readPresentStats() {
        try {
            File f = new File(getFilesDir(), "present.stats");
            if (!f.isFile()) return null;
            byte[] buf = new byte[512];
            int n;
            try (FileInputStream in = new FileInputStream(f)) {
                n = in.read(buf);
            }
            if (n <= 0) return null;
            String text = new String(buf, 0, n, StandardCharsets.UTF_8);
            long total = -1, fps100 = 0, swaps = -1;
            for (String tok : text.trim().split("\\s+")) {
                int eq = tok.indexOf('=');
                if (eq < 0) continue;
                String k = tok.substring(0, eq), v = tok.substring(eq + 1);
                try {
                    if (k.equals("game_total")) total = Long.parseLong(v);
                    else if (k.equals("game_fps"))
                        fps100 = Math.round(Double.parseDouble(v) * 100);
                    else if (k.equals("swap_count")) swaps = Long.parseLong(v);
                } catch (NumberFormatException ignored) { }
            }
            return total >= 0 ? new long[]{total, fps100, swaps} : null;
        } catch (Exception e) {
            return null;
        }
    }

    /** HUD tempo real + watchdog. Chamado a ~4 Hz pelo hudUpdater. */
    private void refreshHud(long nowMs) {
        if (hudText == null || !hudVisible) return;
        StringBuilder sb = hudBuilder;
        sb.setLength(0);
        String state;
        if (runnerActive) state = "EXECUTANDO";
        else if (metricsActive) state = "ENCERRANDO";
        else if (metrics.pm4Total > 0 || metrics.frameTotal > 0) state = "ENCERRADO";
        else state = "AGUARDANDO";
        sb.append("F1 RECOMP · ").append(state);
        double sinceProgress = metrics.secondsSinceProgress(nowMs);
        if (runnerActive && sinceProgress >= 0)
            sb.append(String.format(Locale.US, " · progresso há %.1fs", sinceProgress));
        sb.append('\n');

        // Rodada19: FPS/frames do jogo vêm do host (sequences latched
        // distintas blitadas), não do parse de PM4_DRAW_PRESENTED no
        // runner.log (logcat + só 1ª vez = frames=0 eterno no HUD).
        double fps = nativeGameFps();
        long gameFrames = nativeGamePresentedTotal();
        // Rodada20: present roda no processo :runner; contador nativo
        // deste processo fica 0. Fonte real = present.stats (1x/s).
        long[] stats = readPresentStats();
        if (stats != null) {
            gameFrames = stats[0];
            fps = stats[1] / 100.0;
            if (stats[2] >= 0) metrics.vdSwapCount = stats[2];
        }
        double frameAvg = metrics.frameMsAvg(nowMs);
        double frameWorst = metrics.frameMsWorst(nowMs);
        sb.append(String.format(Locale.US, "FPS jogo %.1f", fps));
        if (gameFrames == 0) {
            sb.append(" · sem frame apresentado ainda");
        } else if (frameAvg >= 0) {
            sb.append(String.format(Locale.US, " · frame %.1fms pior %.0fms",
                                    frameAvg, frameWorst));
        } else {
            sb.append(" · frame —");
        }
        sb.append('\n');
        sb.append(String.format(Locale.US, "draws/s %.0f · PM4/s %.0f\n",
                                metrics.drawsPerSec(nowMs),
                                metrics.pm4PerSec(nowMs)));
        sb.append("total PM4=").append(metrics.pm4Total)
          .append(" draws=").append(metrics.drawTotal)
          .append(" frames=").append(gameFrames).append('\n');
        sb.append(metrics.presentInfo != null
            ? metrics.presentInfo : "guest — (sem present ainda)").append('\n');
        if (metrics.vdSwapCount >= 0)
            sb.append("VD_SWAP ").append(metrics.vdSwapCount).append('\n');
        if (metrics.lastGate != null)
            sb.append("gate: ").append(metrics.lastGate).append('\n');
        if (!NO_ERROR.equals(lastError))
            sb.append("erro: ").append(HudMetrics.summarize(lastError, 90)).append('\n');
        if (metrics.lastAudioEvent != null)
            sb.append("áudio: ").append(metrics.lastAudioEvent).append('\n');
        if (metrics.lastInputEvent != null)
            sb.append("input: ").append(metrics.lastInputEvent).append('\n');
        if (metrics.shaderDumpIgnored > 0)
            sb.append("ShaderDump ignorado ×").append(metrics.shaderDumpIgnored)
              .append(" (benigno)\n");
        // Remove a quebra final p/ não sobrar linha vazia no painel.
        if (sb.length() > 0 && sb.charAt(sb.length() - 1) == '\n')
            sb.setLength(sb.length() - 1);
        String text = sb.toString();
        if (!text.equals(lastHudText)) {
            lastHudText = text;
            hudText.setText(text);
        }

        // Watchdog: linha clara pro print diagnosticar o stall.
        if (runnerActive && metrics.stalled(nowMs)) {
            String watchdog = String.format(Locale.US,
                "SEM PROGRESSO há %.0fs\nPM4=%d draws=%d frames=%d%s\núltimo evento: %s",
                sinceProgress, metrics.pm4Total, metrics.drawTotal,
                metrics.frameTotal,
                metrics.vdSwapCount >= 0 ? " VD_SWAP=" + metrics.vdSwapCount : "",
                metrics.lastEvent != null ? metrics.lastEvent : "(nenhum)");
            if (!watchdog.equals(lastWatchdogText)) {
                lastWatchdogText = watchdog;
                watchdogText.setText(watchdog);
            }
            watchdogText.setVisibility(View.VISIBLE);
        } else {
            lastWatchdogText = null;
            watchdogText.setVisibility(View.GONE);
        }
        hudView.invalidate();
    }

    // ---------- visualizador de log / copiar / exportar ----------

    /** Acrescenta só as linhas novas; reconstrói se ficou pra trás. */
    private void refreshLogView() {
        if (logText == null) return;
        logHeader.setText("runner.log · " + logRing.size() + " linhas"
            + (logFollow ? " · seguindo" : " · pausado (role até o fim)"));
        logFollowButton.setText(logFollow ? "Seguindo" : "Seguir");
        logFollowButton.setAlpha(logFollow ? 1f : 0.55f);
        if (logRing.isEmpty()) return;
        long oldestSeq = logRing.peekFirst().seq;
        boolean rebuild = logShownSeq < oldestSeq - 1
            || logText.length() > 150000;
        if (rebuild) {
            StringBuilder sb = new StringBuilder(32768);
            int skip = Math.max(0, logRing.size() - LOG_VIEW_LINES);
            int index = 0;
            for (LogLine line : logRing) {
                if (index++ < skip) continue;
                sb.append(line.text).append('\n');
            }
            logText.setText(sb.toString());
            logShownSeq = logSeqTotal;
        } else if (logShownSeq < logSeqTotal) {
            StringBuilder sb = new StringBuilder(4096);
            for (LogLine line : logRing) {
                if (line.seq > logShownSeq) sb.append(line.text).append('\n');
            }
            logText.append(sb.toString());
            logShownSeq = logSeqTotal;
        } else {
            return;  // nada novo
        }
        if (logFollow) scrollLogToBottom();
    }

    private void scrollLogToBottom() {
        if (logScroll == null) return;
        suppressScrollListener = true;
        logScroll.post(() -> {
            logScroll.fullScroll(View.FOCUS_DOWN);
            suppressScrollListener = false;
        });
    }

    /** Últimas até 500 linhas do ring, com teto de caracteres p/ intent. */
    private String logTextForShare() {
        if (logRing.isEmpty()) return null;
        StringBuilder sb = new StringBuilder(65536);
        int skip = Math.max(0, logRing.size() - LOG_SHARE_LINES);
        int index = 0;
        for (LogLine line : logRing) {
            if (index++ < skip) continue;
            sb.append(line.text).append('\n');
        }
        if (sb.length() > LOG_SHARE_MAX_CHARS)
            return sb.substring(sb.length() - LOG_SHARE_MAX_CHARS);
        return sb.toString();
    }

    private void copyLog() {
        String text = logTextForShare();
        if (text == null) {
            Toast.makeText(this, "Log vazio ainda", Toast.LENGTH_SHORT).show();
            return;
        }
        ClipboardManager clipboard =
            (ClipboardManager) getSystemService(Context.CLIPBOARD_SERVICE);
        if (clipboard != null)
            clipboard.setPrimaryClip(ClipData.newPlainText("runner.log", text));
        Toast.makeText(this, "Log copiado (últimas até " + LOG_SHARE_LINES
            + " linhas)", Toast.LENGTH_SHORT).show();
    }

    /**
     * Exportar/compartilhar: texto no ACTION_SEND (últimas até 500 linhas,
     * teto de 250 mil caracteres). Sem AndroidX/FileProvider configurado no
     * manifest, compartilhar o arquivo em si exigiria mexer no manifest —
     * texto no intent cobre WhatsApp/Telegram/Drive/arquivos.
     */
    private void shareLog() {
        String text = logTextForShare();
        if (text == null) {
            Toast.makeText(this, "Log vazio ainda", Toast.LENGTH_SHORT).show();
            return;
        }
        Intent send = new Intent(Intent.ACTION_SEND);
        send.setType("text/plain");
        send.putExtra(Intent.EXTRA_SUBJECT, "F1 Recomp runner.log");
        send.putExtra(Intent.EXTRA_TEXT, text);
        try {
            startActivity(Intent.createChooser(send, "Exportar runner.log"));
        } catch (Exception e) {
            Toast.makeText(this, "Nenhum app p/ compartilhar: " + e.getMessage(),
                           Toast.LENGTH_SHORT).show();
        }
    }

    @Override public void surfaceCreated(SurfaceHolder holder) {
        if (surfaceView == null || holder != surfaceView.getHolder()) return;  // view antiga trocada
        switch (surfaceCycle.onSurfaceCreated()) {
            case LAUNCH_RUNNER:
                launchRunner(holder.getSurface());
                break;
            case CREATE_DIAGNOSTIC:
                createDiagnosticSurface(restoreGeneration, 1);
                break;
            default:  // RUNNING: quem é dono da janela é o :runner
                updateOverlay();
                break;
        }
    }

    /**
     * Cria a diagnóstica na fila atual (legado; launcher não cria surface). Retry
     * curto e justificado: só VK_ERROR_NATIVE_WINDOW_IN_USE_KHR
     * (disconnect ainda propagando no SurfaceFlinger), no máximo
     * SurfaceCycle.MAX_DIAGNOSTIC_ATTEMPTS, motivo logado a cada falha.
     * Falha definitiva não trava o JOGAR, que usa fila nova própria.
     */
    private void createDiagnosticSurface(int generation, int attempt) {
        if (destroyed || generation != restoreGeneration) return;
        Surface window = surfaceView.getHolder().getSurface();
        if (window == null || !window.isValid()) {
            surfaceReady = false;
            surfaceCycle.diagnosticSettled();
            updateOverlay();
            return;
        }
        String result = nativeCreateSurface(window);
        surfaceReady = result != null && result.startsWith("PRESENT");
        if (surfaceReady) {
            surfaceCycle.diagnosticSettled();
            if (lastError.startsWith("Surface Vulkan:")) lastError = NO_ERROR;
            updateOverlay();
            return;
        }
        addToLogRing("[app] tela diagnóstica tentativa " + attempt + "/"
            + SurfaceCycle.MAX_DIAGNOSTIC_ATTEMPTS + " falhou: " + result);
        if (SurfaceCycle.shouldRetryDiagnostic(attempt, result)) {
            statusLine = "Recriando a tela Vulkan (tentativa " + attempt
                + "/" + SurfaceCycle.MAX_DIAGNOSTIC_ATTEMPTS + ")…";
            updateOverlay();
            ui.postDelayed(
                () -> createDiagnosticSurface(generation, attempt + 1),
                250L * attempt);
        } else {
            surfaceCycle.diagnosticSettled();
            lastError = "Surface Vulkan: " + result
                + " (tela diagnóstica indisponível; JOGAR continua"
                + " disponível e usa uma tela nova)";
            updateOverlay();
        }
    }

    @Override public void surfaceChanged(SurfaceHolder holder, int format,
                                         int width, int height) {
        if (surfaceView == null || holder != surfaceView.getHolder()) return;
        if (surfaceReady && (width <= 0 || height <= 0)) {
            lastError = "Tela com tamanho inválido";
            updateOverlay();
        }
    }

    @Override public void surfaceDestroyed(SurfaceHolder holder) {
        if (surfaceView == null || holder != surfaceView.getHolder()) return;  // view antiga trocada
        surfaceReady = false;
        if (surfaceCycle.destroyDiagnosticOnSurfaceDestroyed()) {
            restoreGeneration++;  // cancela retry contra surface morta
            nativeDestroySurface();
        }
        // STARTING/RUNNING/RESTORING: a janela é do runner ou da fila
        // nova a caminho; destruir a diagnóstica aqui competiria com ele.
        updateOverlay();
    }

    @Override public void onBackPressed() {
        // No viewer sem jogo rodando, voltar = launcher; rodando, não
        // derruba a sessão por toque acidental (encerre pelo jogo/log).
        if (viewerVisible && !runnerActive && !pendingPlay) {
            returnToLauncher();
            return;
        }
        if (runnerActive || pendingPlay) return;
        super.onBackPressed();
    }

    @Override protected void onResume() {
        super.onResume();
        getWindow().getDecorView().setSystemUiVisibility(
            View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY |
            View.SYSTEM_UI_FLAG_FULLSCREEN |
            View.SYSTEM_UI_FLAG_HIDE_NAVIGATION |
            View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN |
            View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION |
            View.SYSTEM_UI_FLAG_LAYOUT_STABLE);
    }

    @Override protected void onPause() {
        super.onPause();
        if (touchControls != null) touchControls.releaseAll();
    }

    @Override protected void onDestroy() {
        destroyed = true;
        ui.removeCallbacks(hudUpdater);
        ui.removeCallbacks(runnerLogPoller);
        unregisterReceiver(runnerFinishedReceiver);
        if (touchControls != null) touchControls.releaseAll();
        if (inputWriter != null) inputWriter.close();
        killRunnerProcess();  // não deixar produtor Vulkan órfão no :runner
        nativeDestroySurface();
        io.shutdownNow();
        super.onDestroy();
    }
}
