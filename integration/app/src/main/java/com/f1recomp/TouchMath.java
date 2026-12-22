package com.f1recomp;

/**
 * Matematica pura dos controles touch: clamp, deadzone radial do analogico
 * e mapeamento do pedal (LT/RT) por posicao vertical.
 *
 * <p>Sem dependencia de android.* e sem alocacao (resultados em array
 * fornecido pelo chamador), para compilar/testar em JVM puro e poder ser
 * chamada no caminho de touch sem gerar lixo.</p>
 */
public final class TouchMath {

    /** Deadzone radial padrao dos analogicos (fracao do raio, 0..1). */
    public static final float STICK_DEADZONE = 0.14f;

    /**
     * Piso do pedal quando pressionado: tocar em qualquer ponto do pedal
     * ja aplica pelo menos este valor; deslizar p/ cima sobe ate 255,
     * deslizar p/ baixo alivia ate o piso. Soltar = 0.
     */
    public static final int TRIGGER_MIN_PRESSED = 80;

    private TouchMath() {}

    public static float clampFloat(float v, float lo, float hi) {
        if (Float.isNaN(v)) return 0f;
        return v < lo ? lo : (v > hi ? hi : v);
    }

    public static int clampInt(int v, int lo, int hi) {
        return v < lo ? lo : (v > hi ? hi : v);
    }

    /**
     * Vetor do analogico a partir do deslocamento do dedo em pixels.
     * Normaliza pelo raio, clampa a magnitude em 1 (dedo alem da borda
     * mantem direcao, nao estoura) e aplica deadzone radial com reescala:
     * logo fora da deadzone o valor comeca perto de 0 e chega a 1 na borda,
     * sem salto.
     *
     * @param dx deslocamento horizontal em px (direita positivo)
     * @param dy deslocamento vertical em px (baixo positivo, coords de tela)
     * @param radius raio util do analogico em px (&gt; 0)
     * @param deadzone fracao 0..&lt;1
     * @param out array de 2 floats: out[0]=x, out[1]=y (baixo positivo),
     *            cada um em -1..1
     */
    public static void stickVector(float dx, float dy, float radius,
                                   float deadzone, float[] out) {
        out[0] = 0f;
        out[1] = 0f;
        if (radius <= 0f) return;
        float x = dx / radius;
        float y = dy / radius;
        float mag = (float) Math.sqrt(x * x + y * y);
        if (mag <= deadzone || mag == 0f) return;
        float clamped = mag > 1f ? 1f : mag;
        float scaled = (clamped - deadzone) / (1f - deadzone);
        float k = scaled / mag;
        out[0] = clampFloat(x * k, -1f, 1f);
        out[1] = clampFloat(y * k, -1f, 1f);
    }

    /** Fracao -1..1 -> thumb XInput -32768..32767 (simetrico nas bordas). */
    public static int thumb(float v) {
        v = clampFloat(v, -1f, 1f);
        if (v <= -1f) return -32768;
        if (v >= 1f) return 32767;
        return Math.round(v * 32767f);
    }

    /**
     * Valor do pedal LT/RT pela posicao vertical do dedo dentro do pedal:
     * topo = 255 (fundo), base = {@link #TRIGGER_MIN_PRESSED}. Dedo acima
     * do topo clampa em 255; abaixo da base clampa no piso. Nao pressionado
     * = 0. A View desenha o nivel de preenchimento do pedal com este valor,
     * entao o jogador ve exatamente quanto esta aplicando.
     *
     * @param y posicao vertical do dedo (coords de tela)
     * @param top topo do pedal
     * @param bottom base do pedal (&gt; top)
     * @param pressed dedo atualmente sobre o pedal (capturado)
     */
    public static int triggerFromPedalY(float y, float top, float bottom,
                                        boolean pressed) {
        if (!pressed || bottom <= top) return 0;
        float fracFromTop = clampFloat((y - top) / (bottom - top), 0f, 1f);
        int value = Math.round(255f * (1f - fracFromTop));
        return value < TRIGGER_MIN_PRESSED ? TRIGGER_MIN_PRESSED : value;
    }

    /** Fracao 0..1 de preenchimento visual do pedal p/ um valor 0..255. */
    public static float pedalFillFraction(int triggerValue) {
        return clampInt(triggerValue, 0, 255) / 255f;
    }
}
