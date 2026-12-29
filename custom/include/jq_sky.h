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

/* Temperatura no cenario (Home/Menu): fator frio/calor 0..1 gradual.
 * Frio cheio a 8 C ou menos, some aos 18 C; calor nasce depois dos
 * 28 C e fica cheio aos 35 C. Entre 18 e 28 C nenhum efeito. */
static inline float jq_temp_cold(float temp_c) {
    return 1.0f - jq_smooth(8.0f, 18.0f, temp_c);
}
static inline float jq_temp_heat(float temp_c) {
    return jq_smooth(28.0f, 35.0f, temp_c);
}
/* Efeito ja combinado com hora/chuva: chuva atenua os dois, noite
 * atenua o calor e reforca um pouco o frio. Sem dado valido, zero. */
static inline void jq_temp_effect(int valid, float temp_c, float night,
                                  float wet, float *cold, float *heat) {
    if (!valid) { *cold = 0.0f; *heat = 0.0f; return; }
    float chuva = jq_sky_rain(jq_clamp01(wet));
    *cold = jq_temp_cold(temp_c) * (0.78f + 0.22f * jq_clamp01(night))
          * (1.0f - 0.35f * chuva);
    *heat = jq_temp_heat(temp_c) * (1.0f - 0.75f * jq_clamp01(night))
          * (1.0f - 0.65f * chuva);
}

/* Variantes da tela Clima. A selecao e pura pra ser testavel sem rede:
 * cond usa os valores de jq_wx_cond_t (weather.h): 0 limpo, 1 nublado,
 * 2 chuva, 3 tempestade, 4 desconhecido. Chuva manda mesmo a noite;
 * depois noite (is_day=0, ou relogio quando is_day falta); nublado so
 * de dia; o resto e sol. Sem dado valido devolve -1: a tela mantem o
 * comportamento atual (arte base + SEM REDE na plaquinha). */
typedef enum {
    JQ_CLIMA_SOL = 0,
    JQ_CLIMA_NUBLADO,
    JQ_CLIMA_CHUVA,
    JQ_CLIMA_NOITE
} jq_clima_scene_t;

static inline int jq_clima_scene(int valid, int raining, int cond,
                                 int is_day, float night) {
    if (!valid) return -1;
    if (raining || cond == 2 || cond == 3) return JQ_CLIMA_CHUVA;
    if (is_day == 0 || (is_day < 0 && night > 0.5f)) return JQ_CLIMA_NOITE;
    if (cond == 1) return JQ_CLIMA_NUBLADO;
    return JQ_CLIMA_SOL;
}
