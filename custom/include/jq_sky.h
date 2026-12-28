/* Ceu continuo: hora -> noite/alvorada/posicao do sol; chuva com comeco e fim. */
#pragma once

static inline float jq_clamp01(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
static inline float jq_smooth(float a, float b, float x) {
    float t = jq_clamp01((x - a) / (b - a));
    return t * t * (3.0f - 2.0f * t);
}

/* min = minutos desde a meia-noite. 0 = dia claro, 1 = noite fechada. */
static inline float jq_sky_night(float min) {
    if (min < 720) return 1.0f - jq_smooth(330, 390, min);   /* 05:30 -> 06:30 */
    return jq_smooth(1050, 1140, min);                       /* 17:30 -> 19:00 */
}

/* Alaranjado em volta das 06:00 e das 18:00. */
static inline float jq_sky_warm(float min) {
    float alvo = min < 720 ? 360.0f : 1080.0f;
    float d = min > alvo ? min - alvo : alvo - min;
    return 1.0f - jq_smooth(0, 75, d);
}

/* Arco do astro: sol das 06h as 18h, lua das 18h as 06h. 1 = lua. */
static inline int jq_sky_body(float min, int *x, int *y) {
    int lua = min < 360 || min >= 1080;
    float t = lua ? (min >= 1080 ? min - 1080 : min + 360) / 720.0f : (min - 360) / 720.0f;
    float u = 2.0f * t - 1.0f;                /* -1..1 */
    *x = 28 + (int)(176.0f * t + 0.5f);
    *y = 112 - (int)(66.0f * (1.0f - u * u) + 0.5f);
    return lua;
}

/* wet anda devagar rumo ao alvo: 30 s pra armar ou pra limpar. */
static inline float jq_sky_step_wet(float wet, int raining, unsigned dt_ms) {
    float passo = dt_ms / 30000.0f;
    return jq_clamp01(wet + (raining ? passo : -passo));
}
/* Na chegada as nuvens vem primeiro; na saida a chuva para primeiro. */
static inline float jq_sky_clouds(float wet) { return jq_smooth(0.0f, 0.5f, wet); }
static inline float jq_sky_rain(float wet) { return jq_smooth(0.4f, 1.0f, wet); }
