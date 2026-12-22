package com.f1recomp;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Path;
import android.view.View;

/**
 * Gráfico leve do histórico do HUD (últimas ~120 amostras a 4 Hz = 30 s):
 * linha fina de FPS do jogo e linha fina de frame time médio.
 * Sem gradiente, sem blur, sem alocação no onDraw — Ultra Minimal,
 * barato pro Mali-G57 (duas polylines de até 120 pontos).
 */
final class HudView extends View {
    private static final int COLOR_FPS = 0xFF7EE2A8;    // verde
    private static final int COLOR_FRAME = 0xFFFFC46B;  // âmbar
    private static final int COLOR_GRID = 0x33FFFFFF;
    private static final int COLOR_LABEL = 0xFFB9C6D8;

    private final Paint fpsPaint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint framePaint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint gridPaint = new Paint();
    private final Paint labelPaint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Path path = new Path();
    private HudMetrics metrics;

    HudView(Context context) {
        super(context);
        float density = context.getResources().getDisplayMetrics().density;
        fpsPaint.setColor(COLOR_FPS);
        fpsPaint.setStyle(Paint.Style.STROKE);
        fpsPaint.setStrokeWidth(Math.max(1.5f, density));
        framePaint.setColor(COLOR_FRAME);
        framePaint.setStyle(Paint.Style.STROKE);
        framePaint.setStrokeWidth(Math.max(1.5f, density));
        gridPaint.setColor(COLOR_GRID);
        gridPaint.setStrokeWidth(1f);
        labelPaint.setColor(COLOR_LABEL);
        labelPaint.setTextSize(10f * density);
        setWillNotDraw(false);
    }

    void setMetrics(HudMetrics metrics) { this.metrics = metrics; }

    @Override protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        int w = getWidth();
        int h = getHeight();
        if (w <= 0 || h <= 0 || metrics == null) return;
        int n = metrics.historySize();

        // Escalas: FPS até max(60, pico); frame time até max(50ms, pico).
        float fpsMax = 60f;
        float frameMax = 50f;
        for (int i = 0; i < n; i++) {
            fpsMax = Math.max(fpsMax, metrics.historyFpsAt(i));
            frameMax = Math.max(frameMax, metrics.historyFrameMsAt(i));
        }

        // Grades de referência: 30 e 60 FPS.
        for (int ref = 30; ref <= 60; ref += 30) {
            float y = h - (ref / fpsMax) * h;
            if (y > 0 && y < h) canvas.drawLine(0, y, w, y, gridPaint);
        }

        if (n >= 2) {
            drawSeries(canvas, w, h, n, fpsMax, true, fpsPaint);
            drawSeries(canvas, w, h, n, frameMax, false, framePaint);
        }

        float density = getResources().getDisplayMetrics().density;
        labelPaint.setColor(COLOR_FPS);
        canvas.drawText("FPS jogo (máx " + (int) fpsMax + ")", 2f * density,
                        11f * density, labelPaint);
        labelPaint.setColor(COLOR_FRAME);
        String frameLabel = "frame ms (máx " + (int) frameMax + ")";
        canvas.drawText(frameLabel,
                        w - labelPaint.measureText(frameLabel) - 2f * density,
                        11f * density, labelPaint);
    }

    private void drawSeries(Canvas canvas, int w, int h, int n, float max,
                            boolean fps, Paint paint) {
        path.reset();
        for (int i = 0; i < n; i++) {
            float value = fps ? metrics.historyFpsAt(i) : metrics.historyFrameMsAt(i);
            float x = (float) i / (HudMetrics.HISTORY_CAPACITY - 1) * w;
            float y = h - Math.min(1f, value / max) * (h - 2f) - 1f;
            if (i == 0) path.moveTo(x, y); else path.lineTo(x, y);
        }
        canvas.drawPath(path, paint);
    }
}
