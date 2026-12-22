package com.f1recomp;

import android.content.Context;
import android.graphics.Canvas;
import android.graphics.Paint;
import android.graphics.Path;
import android.graphics.RectF;
import android.graphics.Typeface;
import android.view.MotionEvent;
import android.view.View;

/**
 * Overlay de controles touch estilo Ultra Minimal (ghost translucido,
 * sem gradiente/blur/emoji, Canvas leve sem alocacao em onDraw/onTouch)
 * que publica o estado XInput via {@link InputStateWriter}.
 *
 * <p>Layout (pensado p/ paisagem, ancorado nas bordas; escala pela menor
 * dimensao da tela, area central livre):</p>
 * <ul>
 *   <li>Esquerda: analogico esquerdo grande embaixo (direcao; so thumb,
 *       nao gera D-pad), D-pad pequeno acima dele (menu).</li>
 *   <li>Direita: pedais grandes LT (freio) e RT (acelerador) lado a lado
 *       embaixo; A/B/X/Y em losango acima dos pedais.</li>
 *   <li>Topo: LB/RB nos cantos, BACK/START no centro e pill pequeno
 *       OCULTAR logo abaixo deles.</li>
 *   <li>Analogico direito pequeno (camera) entre o centro e o pedal LT,
 *       so em tela larga (largura &gt;= 1.2x altura); em retrato ele some
 *       em vez de poluir/sobrepor.</li>
 * </ul>
 *
 * <p>Pedais analogicos por posicao vertical: topo do pedal = 255, base =
 * piso de {@link TouchMath#TRIGGER_MIN_PRESSED}; deslizar o dedo p/ cima
 * aumenta, p/ baixo alivia, soltar zera. O preenchimento desenhado no
 * pedal mostra o valor atual. Sem rampa/timer: valor e funcao pura da
 * posicao do dedo, previsivel e testavel (TouchMath).</p>
 *
 * <p>Multi-touch real: cada controle captura o pointerId que o tocou e o
 * segue ate UP/CANCEL (botao continua pressionado se o dedo deslizar p/
 * fora; analogico/pedal seguem o dedo com clamp). Um segundo dedo no
 * mesmo controle e ignorado. Toque em area vazia sem nenhum dedo ativo
 * retorna false, entao botoes do painel por baixo do overlay continuam
 * clicaveis; com dedo ativo o overlay consome o gesto inteiro.</p>
 *
 * <p>LTHUMB/RTHUMB nao sao mapeados (sem gesto de clique do analogico).
 * O toggle de visibilidade e de quem integra (botao externo chamando
 * {@link #setControlsVisible}); o pill OCULTAR esconde e avisa o
 * {@link OnVisibilityToggleListener} opcional, se registrado.</p>
 */
public final class TouchControlsView extends View {

    /** Aviso opcional quando o jogador toca em OCULTAR. */
    public interface OnVisibilityToggleListener {
        /** A view ja se escondeu e zerou o estado quando isto e chamado. */
        void onVisibilityToggleRequested(TouchControlsView view);
    }

    // IDs dos controles (indices nos arrays).
    private static final int C_LSTICK = 0;
    private static final int C_RSTICK = 1;
    private static final int C_DPAD_UP = 2;
    private static final int C_DPAD_DOWN = 3;
    private static final int C_DPAD_LEFT = 4;
    private static final int C_DPAD_RIGHT = 5;
    private static final int C_A = 6;
    private static final int C_B = 7;
    private static final int C_X = 8;
    private static final int C_Y = 9;
    private static final int C_LB = 10;
    private static final int C_RB = 11;
    private static final int C_LT = 12;
    private static final int C_RT = 13;
    private static final int C_BACK = 14;
    private static final int C_START = 15;
    private static final int C_HIDE = 16;
    private static final int CONTROL_COUNT = 17;

    private static final int TYPE_STICK = 0;
    private static final int TYPE_CIRCLE = 1;
    private static final int TYPE_RECT = 2;

    /** Ordem de hit-test: pedais/botoes primeiro, analogicos por ultimo. */
    private static final int[] HIT_ORDER = {
        C_RT, C_LT, C_A, C_B, C_X, C_Y,
        C_DPAD_UP, C_DPAD_DOWN, C_DPAD_LEFT, C_DPAD_RIGHT,
        C_LB, C_RB, C_BACK, C_START, C_HIDE, C_RSTICK, C_LSTICK
    };

    private final InputStateWriter writer; // pode ser null (so desenha)
    private OnVisibilityToggleListener toggleListener;

    // Geometria/estado por controle (pre-alocado, sem alocacao no desenho).
    private final int[] type = new int[CONTROL_COUNT];
    private final int[] bit = new int[CONTROL_COUNT];
    private final String[] label = new String[CONTROL_COUNT];
    private final float[] cx = new float[CONTROL_COUNT];
    private final float[] cy = new float[CONTROL_COUNT];
    private final float[] radius = new float[CONTROL_COUNT];
    private final float[] left = new float[CONTROL_COUNT];
    private final float[] top = new float[CONTROL_COUNT];
    private final float[] right = new float[CONTROL_COUNT];
    private final float[] bottom = new float[CONTROL_COUNT];
    private final int[] pointerId = new int[CONTROL_COUNT];
    private final boolean[] enabled = new boolean[CONTROL_COUNT];

    // Estado analogico atual.
    private float lx, ly, rx, ry;          // -1..1, ly/ry positivo = cima
    private float knobLx, knobLy;          // posicao visual do knob (-1..1)
    private float knobRx, knobRy;
    private int ltValue, rtValue;          // 0..255
    private float unit;                    // menor dimensao da tela (px)

    // Ultimo estado publicado (dedupe: nao reescrever mmap a toa).
    private boolean hasPushed;
    private int lastButtons, lastLt, lastRt, lastLx, lastLy, lastRx, lastRy;

    private final Paint fillPaint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint strokePaint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint levelPaint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final Paint textPaint = new Paint(Paint.ANTI_ALIAS_FLAG);
    private final RectF tmpRect = new RectF();
    private final Path tmpPath = new Path();
    private final float[] tmpVec = new float[2];

    public TouchControlsView(Context context, InputStateWriter writer) {
        super(context);
        this.writer = writer;
        setFocusable(false);
        setClickable(false);
        setContentDescription("Controles touch");
        for (int i = 0; i < CONTROL_COUNT; i++) {
            pointerId[i] = -1;
            enabled[i] = true;
        }
        type[C_LSTICK] = TYPE_STICK;  label[C_LSTICK] = "L";
        type[C_RSTICK] = TYPE_STICK;  label[C_RSTICK] = "R";
        type[C_DPAD_UP] = TYPE_CIRCLE;    bit[C_DPAD_UP] = InputStateWriter.BUTTON_DPAD_UP;
        type[C_DPAD_DOWN] = TYPE_CIRCLE;  bit[C_DPAD_DOWN] = InputStateWriter.BUTTON_DPAD_DOWN;
        type[C_DPAD_LEFT] = TYPE_CIRCLE;  bit[C_DPAD_LEFT] = InputStateWriter.BUTTON_DPAD_LEFT;
        type[C_DPAD_RIGHT] = TYPE_CIRCLE; bit[C_DPAD_RIGHT] = InputStateWriter.BUTTON_DPAD_RIGHT;
        type[C_A] = TYPE_CIRCLE; bit[C_A] = InputStateWriter.BUTTON_A; label[C_A] = "A";
        type[C_B] = TYPE_CIRCLE; bit[C_B] = InputStateWriter.BUTTON_B; label[C_B] = "B";
        type[C_X] = TYPE_CIRCLE; bit[C_X] = InputStateWriter.BUTTON_X; label[C_X] = "X";
        type[C_Y] = TYPE_CIRCLE; bit[C_Y] = InputStateWriter.BUTTON_Y; label[C_Y] = "Y";
        type[C_LB] = TYPE_RECT; bit[C_LB] = InputStateWriter.BUTTON_LB; label[C_LB] = "LB";
        type[C_RB] = TYPE_RECT; bit[C_RB] = InputStateWriter.BUTTON_RB; label[C_RB] = "RB";
        type[C_LT] = TYPE_RECT; label[C_LT] = "LT";
        type[C_RT] = TYPE_RECT; label[C_RT] = "RT";
        type[C_BACK] = TYPE_RECT; bit[C_BACK] = InputStateWriter.BUTTON_BACK; label[C_BACK] = "BACK";
        type[C_START] = TYPE_RECT; bit[C_START] = InputStateWriter.BUTTON_START; label[C_START] = "START";
        type[C_HIDE] = TYPE_RECT; label[C_HIDE] = "OCULTAR";

        fillPaint.setStyle(Paint.Style.FILL);
        fillPaint.setColor(0xFFFFFFFF);
        levelPaint.setStyle(Paint.Style.FILL);
        levelPaint.setColor(0xFFFFFFFF);
        strokePaint.setStyle(Paint.Style.STROKE);
        strokePaint.setColor(0xFFFFFFFF);
        textPaint.setStyle(Paint.Style.FILL);
        textPaint.setColor(0xFFFFFFFF);
        textPaint.setTextAlign(Paint.Align.CENTER);
        textPaint.setTypeface(Typeface.DEFAULT_BOLD);
    }

    public void setOnVisibilityToggleListener(OnVisibilityToggleListener l) {
        toggleListener = l;
    }

    /** Mostra/esconde os controles. Esconder zera o estado publicado. */
    public void setControlsVisible(boolean visible) {
        if (visible) {
            setVisibility(VISIBLE);
            invalidate();
        } else {
            releaseAll();
            setVisibility(GONE);
        }
    }

    public boolean isControlsVisible() {
        return getVisibility() == VISIBLE;
    }

    /** Solta todos os dedos/controles e publica estado neutro. */
    public void releaseAll() {
        for (int i = 0; i < CONTROL_COUNT; i++) releaseControl(i);
        pushState();
        invalidate();
    }

    @Override
    protected void onDetachedFromWindow() {
        releaseAll();
        super.onDetachedFromWindow();
    }

    // ---------------------------------------------------------------- layout

    @Override
    protected void onSizeChanged(int w, int h, int oldw, int oldh) {
        super.onSizeChanged(w, h, oldw, oldh);
        if (w <= 0 || h <= 0) return;
        float u = Math.min(w, h);
        unit = u;

        setCircle(C_LSTICK, 0.27f * u, h - 0.27f * u, 0.17f * u);
        // Analogico direito so em tela larga; em retrato sobreporia o resto.
        enabled[C_RSTICK] = w >= 1.2f * h;
        setCircle(C_RSTICK, w - 0.62f * u, h - 0.24f * u, 0.105f * u);

        float dpadX = 0.20f * u, dpadY = 0.37f * u;
        float dpadOff = 0.072f * u, dpadR = 0.058f * u;
        setCircle(C_DPAD_UP, dpadX, dpadY - dpadOff, dpadR);
        setCircle(C_DPAD_DOWN, dpadX, dpadY + dpadOff, dpadR);
        setCircle(C_DPAD_LEFT, dpadX - dpadOff, dpadY, dpadR);
        setCircle(C_DPAD_RIGHT, dpadX + dpadOff, dpadY, dpadR);

        float abxyX = w - 0.315f * u, abxyY = h - 0.66f * u;
        float abxyOff = 0.085f * u, abxyR = 0.068f * u;
        setCircle(C_Y, abxyX, abxyY - abxyOff, abxyR);
        setCircle(C_A, abxyX, abxyY + abxyOff, abxyR);
        setCircle(C_X, abxyX - abxyOff, abxyY, abxyR);
        setCircle(C_B, abxyX + abxyOff, abxyY, abxyR);

        setRect(C_LT, w - 0.40f * u, h - 0.48f * u, w - 0.23f * u, h - 0.04f * u);
        setRect(C_RT, w - 0.20f * u, h - 0.48f * u, w - 0.03f * u, h - 0.04f * u);

        setRect(C_LB, 0.04f * u, 0.03f * u, 0.26f * u, 0.14f * u);
        setRect(C_RB, w - 0.26f * u, 0.03f * u, w - 0.04f * u, 0.14f * u);
        float midX = w * 0.5f;
        setRect(C_BACK, midX - 0.17f * u, 0.03f * u, midX - 0.02f * u, 0.13f * u);
        setRect(C_START, midX + 0.02f * u, 0.03f * u, midX + 0.17f * u, 0.13f * u);
        setRect(C_HIDE, midX - 0.09f * u, 0.165f * u, midX + 0.09f * u, 0.245f * u);
    }

    private void setCircle(int id, float x, float y, float r) {
        cx[id] = x; cy[id] = y; radius[id] = r;
        left[id] = x - r; top[id] = y - r; right[id] = x + r; bottom[id] = y + r;
    }

    private void setRect(int id, float l, float t, float r, float b) {
        left[id] = l; top[id] = t; right[id] = r; bottom[id] = b;
        cx[id] = (l + r) * 0.5f; cy[id] = (t + b) * 0.5f;
        radius[id] = Math.min(r - l, b - t) * 0.5f;
    }

    // ----------------------------------------------------------------- touch

    @Override
    public boolean onTouchEvent(MotionEvent event) {
        if (!isControlsVisible()) return false;
        int action = event.getActionMasked();
        switch (action) {
            case MotionEvent.ACTION_DOWN:
            case MotionEvent.ACTION_POINTER_DOWN: {
                int idx = event.getActionIndex();
                int pid = event.getPointerId(idx);
                float x = event.getX(idx), y = event.getY(idx);
                int hit = hitTest(x, y);
                if (hit >= 0 && pointerId[hit] == -1) {
                    if (hit == C_HIDE) {
                        setControlsVisible(false);
                        if (toggleListener != null) {
                            toggleListener.onVisibilityToggleRequested(this);
                        }
                        return true;
                    }
                    pointerId[hit] = pid;
                    updateControlPosition(hit, x, y);
                    pushState();
                    invalidate();
                    return true;
                }
                // Area vazia (ou controle ocupado): sem dedo ativo, nao
                // consome: o painel por baixo recebe o toque.
                return hasActivePointer();
            }
            case MotionEvent.ACTION_MOVE: {
                boolean changed = false;
                for (int i = 0; i < event.getPointerCount(); i++) {
                    int id = controlForPointer(event.getPointerId(i));
                    if (id >= 0) {
                        updateControlPosition(id, event.getX(i), event.getY(i));
                        changed = true;
                    }
                }
                if (changed) {
                    pushState();
                    invalidate();
                }
                return changed || hasActivePointer();
            }
            case MotionEvent.ACTION_UP:
            case MotionEvent.ACTION_POINTER_UP: {
                int pid = event.getPointerId(event.getActionIndex());
                int id = controlForPointer(pid);
                if (id >= 0) {
                    releaseControl(id);
                    pushState();
                    invalidate();
                    return true;
                }
                return hasActivePointer();
            }
            case MotionEvent.ACTION_CANCEL:
                releaseAll();
                return true;
            default:
                return hasActivePointer();
        }
    }

    private int hitTest(float x, float y) {
        for (int n = 0; n < HIT_ORDER.length; n++) {
            int id = HIT_ORDER[n];
            if (!enabled[id]) continue;
            if (type[id] == TYPE_RECT) {
                if (x >= left[id] && x <= right[id]
                        && y >= top[id] && y <= bottom[id]) return id;
            } else {
                // Analogico captura um pouco alem do desenho (dedo grande);
                // botoes redondos, exatamente no circulo.
                float r = type[id] == TYPE_STICK ? radius[id] * 1.4f : radius[id];
                float dx = x - cx[id], dy = y - cy[id];
                if (dx * dx + dy * dy <= r * r) return id;
            }
        }
        return -1;
    }

    private int controlForPointer(int pid) {
        for (int i = 0; i < CONTROL_COUNT; i++) {
            if (pointerId[i] == pid) return i;
        }
        return -1;
    }

    private boolean hasActivePointer() {
        for (int i = 0; i < CONTROL_COUNT; i++) {
            if (pointerId[i] != -1) return true;
        }
        return false;
    }

    private void updateControlPosition(int id, float x, float y) {
        if (id == C_LSTICK || id == C_RSTICK) {
            float dx = x - cx[id], dy = y - cy[id];
            TouchMath.stickVector(dx, dy, radius[id],
                    TouchMath.STICK_DEADZONE, tmpVec);
            // Knob segue o dedo (clamp no raio), mesmo dentro da deadzone.
            float mag = (float) Math.sqrt(dx * dx + dy * dy);
            float k = mag > radius[id] ? 1f / mag : 1f / radius[id];
            if (id == C_LSTICK) {
                lx = tmpVec[0]; ly = -tmpVec[1];
                knobLx = dx * k; knobLy = dy * k;
            } else {
                rx = tmpVec[0]; ry = -tmpVec[1];
                knobRx = dx * k; knobRy = dy * k;
            }
        } else if (id == C_LT) {
            ltValue = TouchMath.triggerFromPedalY(y, top[id], bottom[id], true);
        } else if (id == C_RT) {
            rtValue = TouchMath.triggerFromPedalY(y, top[id], bottom[id], true);
        }
        // Botoes: captura ate o UP, posicao nao importa.
    }

    private void releaseControl(int id) {
        pointerId[id] = -1;
        if (id == C_LSTICK) { lx = 0f; ly = 0f; knobLx = 0f; knobLy = 0f; }
        else if (id == C_RSTICK) { rx = 0f; ry = 0f; knobRx = 0f; knobRy = 0f; }
        else if (id == C_LT) { ltValue = 0; }
        else if (id == C_RT) { rtValue = 0; }
    }

    private void pushState() {
        if (writer == null) return;
        int buttons = 0;
        for (int i = 0; i < CONTROL_COUNT; i++) {
            if (pointerId[i] != -1) buttons |= bit[i];
        }
        int tLx = TouchMath.thumb(lx), tLy = TouchMath.thumb(ly);
        int tRx = TouchMath.thumb(rx), tRy = TouchMath.thumb(ry);
        if (hasPushed && buttons == lastButtons && ltValue == lastLt
                && rtValue == lastRt && tLx == lastLx && tLy == lastLy
                && tRx == lastRx && tRy == lastRy) {
            return;
        }
        hasPushed = true;
        lastButtons = buttons; lastLt = ltValue; lastRt = rtValue;
        lastLx = tLx; lastLy = tLy; lastRx = tRx; lastRy = tRy;
        writer.update(buttons, ltValue, rtValue, tLx, tLy, tRx, tRy);
    }

    // ------------------------------------------------------------------ draw

    @Override
    protected void onDraw(Canvas canvas) {
        super.onDraw(canvas);
        if (unit <= 0f) return;
        float u = unit;
        strokePaint.setStrokeWidth(Math.max(1.5f, u * 0.0045f));

        drawStick(canvas, C_LSTICK, knobLx, knobLy);
        if (enabled[C_RSTICK]) drawStick(canvas, C_RSTICK, knobRx, knobRy);
        drawDpadButton(canvas, C_DPAD_UP, 0);
        drawDpadButton(canvas, C_DPAD_DOWN, 1);
        drawDpadButton(canvas, C_DPAD_LEFT, 2);
        drawDpadButton(canvas, C_DPAD_RIGHT, 3);
        drawCircleButton(canvas, C_A);
        drawCircleButton(canvas, C_B);
        drawCircleButton(canvas, C_X);
        drawCircleButton(canvas, C_Y);
        drawRectButton(canvas, C_LB, 0.04f * u, 1f);
        drawRectButton(canvas, C_RB, 0.04f * u, 1f);
        drawPedal(canvas, C_LT, ltValue);
        drawPedal(canvas, C_RT, rtValue);
        drawRectButton(canvas, C_BACK, 0.035f * u, 1f);
        drawRectButton(canvas, C_START, 0.035f * u, 1f);
        drawRectButton(canvas, C_HIDE, 0.035f * u, 0.55f); // mais discreto
    }

    private boolean pressed(int id) { return pointerId[id] != -1; }

    private void ghostAlphas(boolean isPressed, float scale) {
        fillPaint.setAlpha((int) ((isPressed ? 76 : 30) * scale));
        strokePaint.setAlpha((int) ((isPressed ? 190 : 110) * scale));
        textPaint.setAlpha((int) ((isPressed ? 235 : 185) * scale));
    }

    private void drawLabel(Canvas canvas, int id, float x, float y,
                           float textSize) {
        if (label[id] == null) return;
        textPaint.setTextSize(textSize);
        canvas.drawText(label[id], x, y + textSize * 0.36f, textPaint);
    }

    private void drawStick(Canvas canvas, int id, float knobX, float knobY) {
        float u = unit;
        ghostAlphas(pressed(id), 1f);
        canvas.drawCircle(cx[id], cy[id], radius[id], fillPaint);
        canvas.drawCircle(cx[id], cy[id], radius[id], strokePaint);
        float knobR = radius[id] * 0.42f;
        float kx = cx[id] + knobX * (radius[id] - knobR);
        float ky = cy[id] + knobY * (radius[id] - knobR);
        fillPaint.setAlpha(pressed(id) ? 110 : 64);
        canvas.drawCircle(kx, ky, knobR, fillPaint);
        canvas.drawCircle(kx, ky, knobR, strokePaint);
        drawLabel(canvas, id, kx, ky, 0.04f * u);
    }

    private void drawCircleButton(Canvas canvas, int id) {
        ghostAlphas(pressed(id), 1f);
        canvas.drawCircle(cx[id], cy[id], radius[id], fillPaint);
        canvas.drawCircle(cx[id], cy[id], radius[id], strokePaint);
        drawLabel(canvas, id, cx[id], cy[id], 0.05f * unit);
    }

    /** dir: 0=cima, 1=baixo, 2=esquerda, 3=direita. */
    private void drawDpadButton(Canvas canvas, int id, int dir) {
        ghostAlphas(pressed(id), 1f);
        canvas.drawCircle(cx[id], cy[id], radius[id], fillPaint);
        canvas.drawCircle(cx[id], cy[id], radius[id], strokePaint);
        float s = radius[id] * 0.42f;
        float x = cx[id], y = cy[id];
        tmpPath.reset();
        if (dir == 0) {
            tmpPath.moveTo(x, y - s); tmpPath.lineTo(x - s, y + s * 0.7f);
            tmpPath.lineTo(x + s, y + s * 0.7f);
        } else if (dir == 1) {
            tmpPath.moveTo(x, y + s); tmpPath.lineTo(x - s, y - s * 0.7f);
            tmpPath.lineTo(x + s, y - s * 0.7f);
        } else if (dir == 2) {
            tmpPath.moveTo(x - s, y); tmpPath.lineTo(x + s * 0.7f, y - s);
            tmpPath.lineTo(x + s * 0.7f, y + s);
        } else {
            tmpPath.moveTo(x + s, y); tmpPath.lineTo(x - s * 0.7f, y - s);
            tmpPath.lineTo(x - s * 0.7f, y + s);
        }
        tmpPath.close();
        textPaint.setAlpha(pressed(id) ? 235 : 185);
        canvas.drawPath(tmpPath, textPaint);
    }

    private void drawRectButton(Canvas canvas, int id, float corner,
                                float alphaScale) {
        ghostAlphas(pressed(id), alphaScale);
        tmpRect.set(left[id], top[id], right[id], bottom[id]);
        canvas.drawRoundRect(tmpRect, corner, corner, fillPaint);
        canvas.drawRoundRect(tmpRect, corner, corner, strokePaint);
        float textSize = (id == C_HIDE ? 0.028f : 0.034f) * unit;
        drawLabel(canvas, id, cx[id], cy[id], textSize);
    }

    private void drawPedal(Canvas canvas, int id, int value) {
        float u = unit;
        float corner = 0.04f * u;
        ghostAlphas(pressed(id), 1f);
        tmpRect.set(left[id], top[id], right[id], bottom[id]);
        canvas.drawRoundRect(tmpRect, corner, corner, fillPaint);
        if (value > 0) {
            float levelTop = bottom[id]
                    - (bottom[id] - top[id]) * TouchMath.pedalFillFraction(value);
            levelPaint.setAlpha(96);
            tmpRect.set(left[id], levelTop, right[id], bottom[id]);
            canvas.drawRoundRect(tmpRect, corner, corner, levelPaint);
            tmpRect.set(left[id], top[id], right[id], bottom[id]);
        }
        canvas.drawRoundRect(tmpRect, corner, corner, strokePaint);
        // Label no topo do pedal, fora do caminho do preenchimento inicial.
        drawLabel(canvas, id, cx[id], top[id] + 0.055f * u, 0.04f * u);
    }
}
