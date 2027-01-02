/* Sintese dos sons dos fidgets: clique seco ASMR, sem melodia.
 * Ver include/fidget_sound.h (padrao sonoro).
 * Deterministico (LCG proprio), sem alocacao, sem rand() da libc. */
#include "fidget_sound.h"

#include <math.h>
#include <stddef.h>

#ifndef JQ_PI /* cores sao concatenados no install_v3.sh */
#define JQ_PI 3.14159265358979323846f
#endif
#define JQ_TWO_PI (2.0f * JQ_PI)

typedef struct {
    int duration_ms;
    float peak;        /* pico alvo em forca 1 (fracao do fundo de escala) */
    float attack_ms;   /* rampa inicial anti-clique-de-corte */
    float fade_ms;     /* fade final ate zero */
    float noise_lo_hz; /* banda do transiente de ruido */
    float noise_hi_hz;
} jq_snd_params_t;

/* Ordem = jq_fidget_sound_t (TEC..WIN). */
static const jq_snd_params_t k_params[JQ_SND_COUNT] = {
    /* TEC    */ {  12, 0.80f, 0.20f,  3.0f, 1200.0f, 6500.0f },
    /* ZIP    */ {   8, 0.72f, 0.15f,  2.0f, 1800.0f, 7000.0f },
    /* POP    */ {  45, 0.78f, 0.80f, 10.0f, 1000.0f, 6000.0f },
    /* BOUNCE */ {  20, 0.85f, 0.20f,  5.0f,  500.0f, 3500.0f },
    /* CLICK  */ {   6, 0.50f, 0.15f,  1.5f,  900.0f, 5500.0f },
    /* BUZZ   */ { 120, 0.70f, 0.20f, 12.0f, 1200.0f, 6500.0f },
    /* NOTE   */ { 900, 0.80f, 1.20f, 90.0f, 1500.0f, 6500.0f },
    /* WIN    */ { 140, 0.72f, 0.80f, 14.0f, 1000.0f, 6000.0f },
    /* NHAC   */ { 260, 0.78f, 1.50f, 22.0f,  300.0f, 2400.0f },
    /* TOQUE  */ {  50, 0.62f, 3.00f, 14.0f,  600.0f, 3000.0f },
    /* AU     */ { 260, 0.75f, 4.00f, 20.0f,  400.0f, 2500.0f },
    /* HUMHUM */ { 280, 0.55f, 8.00f, 30.0f,  200.0f, 1200.0f },
    /* BOCEJO */ { 300, 0.50f, 30.0f, 60.0f,  300.0f, 1500.0f },
    /* P_FOME */ { 280, 0.70f,  5.0f, 20.0f,  200.0f, 1200.0f },
    /* P_SUJO */ { 255, 0.55f,  2.0f,  8.0f,  900.0f, 5500.0f },
    /* P_CARIN*/ { 280, 0.62f,  5.0f, 30.0f,  600.0f, 3000.0f },
    /* P_DODOI*/ { 300, 0.62f,  6.0f, 30.0f,  300.0f, 1500.0f },
    /* P_TEDIO*/ { 260, 0.62f,  4.0f, 20.0f,  600.0f, 3000.0f },
};

int jq_fidget_sound_duration_ms(jq_fidget_sound_t snd)
{
    if (snd < 0 || snd >= JQ_SND_COUNT) return 0;
    return k_params[snd].duration_ms;
}

static float snd_clampf(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

/* Frequencia segura pro sample rate (sem aliasing grosseiro). */
static float safe_freq(float f_hz, float sample_rate)
{
    float nyquist = sample_rate * 0.45f;
    if (f_hz > nyquist) return nyquist;
    if (f_hz < 1.0f) return 1.0f;
    return f_hz;
}

/* Ruido deterministico: LCG (Numerical Recipes) com seed fixa por som.
 * Retorna -1..1. Estado vive na pilha de quem renderiza. */
typedef struct {
    uint32_t state;
    float lp_lo; /* passa-baixas do corte inferior da banda */
    float lp_hi; /* passa-baixas do corte superior da banda */
    float a_lo;
    float a_hi;
} jq_noise_t;

static void noise_init(jq_noise_t *n, jq_fidget_sound_t snd,
                       const jq_snd_params_t *p, float sample_rate)
{
    n->state = 0x9E3779B9u ^ (0x85EBCA6Bu * (uint32_t)(snd + 1));
    n->lp_lo = 0.0f;
    n->lp_hi = 0.0f;
    n->a_lo = 1.0f - expf(-JQ_TWO_PI * safe_freq(p->noise_lo_hz, sample_rate)
                          / sample_rate);
    n->a_hi = 1.0f - expf(-JQ_TWO_PI * safe_freq(p->noise_hi_hz, sample_rate)
                          / sample_rate);
}

/* Transiente de ruido em banda (lp_hi - lp_lo), amplificado pra
 * compensar a perda dos filtros. */
static float noise_band(jq_noise_t *n)
{
    float white;
    n->state = n->state * 1664525u + 1013904223u;
    white = (float)((n->state >> 9) & 0x7FFFFFu) / 4194304.0f - 1.0f;
    n->lp_lo += n->a_lo * (white - n->lp_lo);
    n->lp_hi += n->a_hi * (white - n->lp_hi);
    return (n->lp_hi - n->lp_lo) * 1.6f;
}

static float decay(float t_ms, float tau_ms)
{
    return expf(-t_ms / tau_ms);
}

/* Rampa suave 0..1 (smoothstep) pra ataque sem estalo de corte. */
static float attack_ramp(float t_ms, float attack_ms)
{
    float x;
    if (attack_ms <= 0.0f || t_ms >= attack_ms) return 1.0f;
    x = t_ms / attack_ms;
    return x * x * (3.0f - 2.0f * x);
}

/* Voz de "pop": seno com pitch caindo de f0 pra f1 ao longo de dur_ms,
 * envelope de ataque rapido e decaimento. Fase integrada na mao. */
static float pop_voice(float t_ms, float f0_hz, float f1_hz, float dur_ms,
                       float sample_rate, float *phase)
{
    float f_hz, env;
    if (t_ms < 0.0f || t_ms >= dur_ms) return 0.0f;
    f_hz = safe_freq(f0_hz * powf(f1_hz / f0_hz, t_ms / dur_ms), sample_rate);
    env = attack_ramp(t_ms, 0.8f) * decay(t_ms, dur_ms * 0.36f);
    *phase += JQ_TWO_PI * f_hz / sample_rate;
    return sinf(*phase) * env;
}

/* Sons dos pedidos: notas em sequencia (mockup_pedidos.md).
 * Freq 0 = pausa; f0 != f1 = escorrega de uma pra outra. */
typedef struct { float f0, f1; int ms; } jq_nota_t;
static const jq_nota_t k_pedido[5][7] = {
    { {220,175,120}, {0,0,40}, {205,160,120} },
    { {1200,1200,30}, {0,0,45}, {1200,1200,30}, {0,0,45},
      {1200,1200,30}, {0,0,45}, {1200,1200,30} },
    { {659,659,110}, {784,784,170} },
    { {440,440,130}, {0,0,20}, {349,349,150} },
    { {392,392,70}, {523,523,70}, {0,0,30}, {784,784,90} },
};

static float pedido_voice(const jq_nota_t *n, float t_ms, float sr,
                          float *phase)
{
    for (int i = 0; i < 7 && n[i].ms > 0; i++) {
        float d = (float)n[i].ms;
        if (t_ms < d) {
            float env, f;
            if (n[i].f0 <= 0.0f) return 0.0f;
            f = n[i].f0 + (n[i].f1 - n[i].f0) * t_ms / d;
            *phase += JQ_TWO_PI * safe_freq(f, sr) / sr;
            env = snd_clampf(t_ms / 6.0f, 0.0f, 1.0f)
                * snd_clampf((d - t_ms) / 12.0f, 0.0f, 1.0f);
            return (0.85f * sinf(*phase) + 0.15f * sinf(2.0f * *phase)) * env;
        }
        t_ms -= d;
    }
    return 0.0f;
}

int jq_fidget_sound_render(jq_fidget_sound_t snd, float strength,
                           float freq_hz, int sample_rate,
                           int16_t *out, int max_samples)
{
    const jq_snd_params_t *p;
    jq_noise_t noise;
    float sr, strength_eff, volume, note_hz;
    float phase = 0.0f, phase2 = 0.0f;
    float total_ms, fade_ms, fade_start_ms;
    int desired, n, i;

    if (snd < 0 || snd >= JQ_SND_COUNT || out == NULL || max_samples <= 0)
        return 0;
    p = &k_params[snd];

    if (sample_rate <= 0) sample_rate = JQ_FIDGET_SOUND_DEFAULT_SAMPLE_RATE;
    if (sample_rate < 4000) sample_rate = 4000;
    if (sample_rate > 96000) sample_rate = 96000;
    sr = (float)sample_rate;

    /* <= 0 ou NaN = forca padrao (quem nao sabe a forca nao fica mudo). */
    strength_eff = (strength > 0.0f) ? snd_clampf(strength, 0.0f, 1.0f) : 0.75f;
    volume = 0.35f + 0.65f * strength_eff;

    note_hz = (freq_hz > 0.0f) ? snd_clampf(freq_hz, 40.0f, 4000.0f) : 329.63f;
    note_hz = safe_freq(note_hz, sr);

    desired = (p->duration_ms * sample_rate + 999) / 1000;
    n = (desired < max_samples) ? desired : max_samples;
    total_ms = (float)n * 1000.0f / sr;
    /* Fade final: no truncamento, encolhe pra caber no que foi pedido,
     * mas sempre termina em zero (sem clique de corte). */
    fade_ms = p->fade_ms;
    if (fade_ms > total_ms * 0.5f) fade_ms = total_ms * 0.5f;
    fade_start_ms = total_ms - fade_ms;

    noise_init(&noise, snd, p, sr);

    for (i = 0; i < n; i++) {
        float t_ms = (float)i * 1000.0f / sr;
        float band = noise_band(&noise);
        float v = 0.0f;
        float env, scaled;

        switch (snd) {
        case JQ_SND_TEC:
            /* Dente da catraca: transiente seco + ressonancia 2.8kHz. */
            v = 0.70f * band * decay(t_ms, 1.3f)
              + 0.80f * sinf(JQ_TWO_PI * safe_freq(2800.0f, sr) * t_ms / 1000.0f)
                    * decay(t_ms, 3.2f);
            break;
        case JQ_SND_ZIP:
            /* Dente do ziper: mais curto e agudo que o tec. */
            v = 0.65f * band * decay(t_ms, 0.9f)
              + 0.80f * sinf(JQ_TWO_PI * safe_freq(3600.0f, sr) * t_ms / 1000.0f)
                    * decay(t_ms, 2.0f);
            break;
        case JQ_SND_POP:
            /* Bolha estourando: pitch 900->300Hz + clique inicial. */
            v = 0.85f * pop_voice(t_ms, 900.0f, 300.0f, 45.0f, sr, &phase)
              + 0.40f * band * decay(t_ms, 1.5f);
            break;
        case JQ_SND_BOUNCE:
            /* Bolinha na parede: tec grave, amplitude segue a forca. */
            v = 0.40f * band * decay(t_ms, 2.0f)
              + 0.75f * sinf(JQ_TWO_PI * safe_freq(1600.0f, sr) * t_ms / 1000.0f)
                    * decay(t_ms, 5.5f);
            break;
        case JQ_SND_CLICK:
            /* Toque/troca: clique suave e curtinho. */
            v = 0.55f * band * decay(t_ms, 0.9f)
              + 0.65f * sinf(JQ_TWO_PI * safe_freq(2100.0f, sr) * t_ms / 1000.0f)
                    * decay(t_ms, 1.6f);
            break;
        case JQ_SND_BUZZ: {
            /* Catraca rapida: trem de tecs a ~90Hz. */
            float period_ms = 1000.0f / 90.0f;
            float pulse_ms = fmodf(t_ms, period_ms);
            float overall = 1.0f - 0.35f * (t_ms / (float)p->duration_ms);
            v = overall * attack_ramp(pulse_ms, 0.25f)
              * (0.60f * band * decay(pulse_ms, 1.1f)
                 + 0.72f * sinf(JQ_TWO_PI * safe_freq(2800.0f, sr)
                                * t_ms / 1000.0f)
                       * decay(pulse_ms, 2.6f));
            break;
        }
        case JQ_SND_NOTE: {
            /* Corda dedilhada: fundamental + harmonicos decaindo
             * (os agudos morrem antes, igual corda de verdade)
             * + ruisinho da palheta/dedo no ataque. */
            static const float harm_amp[4] = { 0.58f, 0.24f, 0.10f, 0.05f };
            static const float harm_tau[4] = { 340.0f, 180.0f, 110.0f, 70.0f };
            int k;
            v = 0.16f * band * decay(t_ms, 2.0f);
            for (k = 0; k < 4; k++) {
                float f_hz = note_hz * (float)(k + 1);
                if (f_hz >= sr * 0.45f) continue;
                v += harm_amp[k] * sinf((float)(k + 1) * phase)
                   * decay(t_ms, harm_tau[k]);
            }
            phase += JQ_TWO_PI * note_hz / sr;
            if (phase > JQ_TWO_PI * 1024.0f) phase = fmodf(phase, JQ_TWO_PI);
            break;
        }
        case JQ_SND_WIN:
            /* Chegou no centro: dois pops suaves ascendentes, curtos.
             * Sem melodia longa — continua no clima clique/ASMR. */
            v = 0.80f * pop_voice(t_ms, 650.0f, 380.0f, 50.0f, sr, &phase)
              + 0.85f * pop_voice(t_ms - 75.0f, 880.0f, 520.0f, 55.0f,
                                  sr, &phase2)
              + 0.30f * band * decay(t_ms, 1.2f)
              + ((t_ms >= 75.0f)
                     ? 0.30f * band * decay(t_ms - 75.0f, 1.2f) : 0.0f);
            break;
        case JQ_SND_NHAC: {
            /* Bocada: dois "nhac" macios — ruido grave de mastigada
             * (banda baixa) + baquezinho de boca fechando. */
            float t2 = t_ms - 130.0f;
            v = 0.85f * band * decay(t_ms, 34.0f)
              + 0.55f * sinf(JQ_TWO_PI * safe_freq(190.0f, sr)
                             * t_ms / 1000.0f) * decay(t_ms, 26.0f);
            if (t2 >= 0.0f)
                v += 0.80f * band * decay(t2, 30.0f)
                   + 0.50f * sinf(JQ_TWO_PI * safe_freq(160.0f, sr)
                                  * t2 / 1000.0f) * decay(t2, 24.0f);
            break;
        }
        case JQ_SND_TOQUE:
            /* Gota macia: seno subindo, audivel sem ser seco. */
            v = pop_voice(t_ms, 620.0f, 900.0f, 50.0f, sr, &phase)
              + 0.12f * band * decay(t_ms, 1.5f);
            break;
        case JQ_SND_AU: {
            /* Dois latidos curtos: pitch sobe e cai, com harmonicos. */
            float t2 = t_ms < 130.0f ? t_ms : t_ms - 130.0f;
            if (t2 < 110.0f) {
                float u = t2 / 110.0f;
                float f = 380.0f + 260.0f * sinf(JQ_PI * u) - 80.0f * u;
                phase += JQ_TWO_PI * f / sr;
                v = (0.60f * sinf(phase) + 0.28f * sinf(2.0f * phase)
                     + 0.14f * sinf(3.0f * phase) + 0.12f * band)
                  * sinf(JQ_PI * u);
            }
            break;
        }
        case JQ_SND_HUMHUM: {
            /* "Hum-hum" de nao: duas notas graves, a segunda abaixo. */
            float t2 = t_ms < 140.0f ? t_ms : t_ms - 140.0f;
            if (t2 < 120.0f) {
                phase += JQ_TWO_PI * (t_ms < 140.0f ? 300.0f : 235.0f) / sr;
                v = (0.80f * sinf(phase) + 0.20f * sinf(2.0f * phase))
                  * sinf(JQ_PI * t2 / 120.0f);
            }
            break;
        }
        case JQ_SND_BOCEJO: {
            /* "Uaaah": sobe rapido e desce devagar, com um sopro. */
            float u = t_ms / 300.0f;
            float f = u < 0.3f ? 300.0f + 600.0f * u : 480.0f - 340.0f * (u - 0.3f);
            phase += JQ_TWO_PI * f / sr;
            v = (0.65f * sinf(phase) + 0.18f * sinf(2.0f * phase)
                 + 0.22f * band) * sinf(JQ_PI * u);
            break;
        }
        case JQ_SND_PED_FOME:
        case JQ_SND_PED_SUJEIRA:
        case JQ_SND_PED_CARINHO:
        case JQ_SND_PED_DODOI:
        case JQ_SND_PED_TEDIO:
            v = pedido_voice(k_pedido[snd - JQ_SND_PED_FOME], t_ms, sr,
                             &phase);
            break;
        default:
            v = 0.0f;
            break;
        }

        env = attack_ramp(t_ms, p->attack_ms);
        if (fade_ms > 0.0f && t_ms > fade_start_ms) {
            float x = (t_ms - fade_start_ms) / fade_ms; /* 0..1 */
            env *= 0.5f * (1.0f + cosf(JQ_PI * snd_clampf(x, 0.0f, 1.0f)));
        }

        scaled = snd_clampf(v * env * p->peak * volume,
                        -JQ_FIDGET_SOUND_MAX_PEAK, JQ_FIDGET_SOUND_MAX_PEAK);
        out[i] = (int16_t)lrintf(scaled * 32767.0f);
    }
    return n;
}

jq_fidget_sound_t jq_fidget_sound_for_events(int event_mask)
{
    if (event_mask & JQ_FG_WIN) return JQ_SND_WIN;
    if (event_mask & JQ_FG_NOTE) return JQ_SND_NOTE;
    if (event_mask & JQ_FG_POP) return JQ_SND_POP;
    if (event_mask & JQ_FG_BUZZ) return JQ_SND_BUZZ;
    if (event_mask & JQ_FG_ZIP) return JQ_SND_ZIP;
    if (event_mask & JQ_FG_TEC) return JQ_SND_TEC;
    if (event_mask & JQ_FG_BOUNCE) return JQ_SND_BOUNCE;
    if (event_mask & (JQ_FG_ANGRY | JQ_FG_DIZZY)) return JQ_SND_BUZZ;
    if (event_mask & (JQ_FG_CLICK | JQ_FG_PET | JQ_FG_SQUEEZE | JQ_FG_CALM))
        return JQ_SND_CLICK;
    return JQ_SND_NONE;
}

int jq_fidget_sound_from_events(int event_mask, float strength,
                                float freq_hz, int sample_rate,
                                int16_t *out, int max_samples)
{
    jq_fidget_sound_t snd = jq_fidget_sound_for_events(event_mask);
    if (snd == JQ_SND_NONE) return 0;
    return jq_fidget_sound_render(snd, strength, freq_hz, sample_rate,
                                  out, max_samples);
}
