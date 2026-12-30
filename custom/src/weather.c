/* Juquinha weather — parser minimo do Open-Meteo + cache. Ver weather.h. */
#include "weather.h"
#include <string.h>
#include <stdlib.h>

/* Acha "key": dentro de [p,end) e devolve ponteiro pro valor. */
static const char *find_key(const char *p, const char *end, const char *key) {
    size_t klen = strlen(key);
    for (; p + klen + 2 < end; p++) {
        if (p[0] == '"' && !memcmp(p + 1, key, klen) && p[klen + 1] == '"') {
            const char *q = p + klen + 2;
            while (q < end && (*q == ' ' || *q == ':')) q++;
            return q < end ? q : NULL;
        }
    }
    return NULL;
}
static int get_float(const char *p, const char *end, const char *key, float *out) {
    const char *v = find_key(p, end, key);
    if (!v || v >= end) return 0;
    char buf[24];
    size_t n = 0;
    while (v + n < end && n < sizeof(buf) - 1 &&
           ((v[n] >= '0' && v[n] <= '9') || v[n] == '-' || v[n] == '.' ||
            v[n] == 'e' || v[n] == 'E' || v[n] == '+'))
        buf[n] = v[n], n++;
    if (!n) return 0;
    buf[n] = 0;
    *out = strtof(buf, NULL);
    return 1;
}
static int get_int(const char *p, const char *end, const char *key, int *out) {
    float f;
    if (!get_float(p, end, key, &f)) return 0;
    *out = (int)(f < 0 ? f - 0.5f : f + 0.5f);
    return 1;
}

jq_wx_cond_t jq_weather_cond_from_wmo(int code) {
    switch (code) {
    case 0: case 1: return JQ_WX_CLEAR;                    /* limpo / quase */
    case 2: case 3: case 45: case 48: return JQ_WX_CLOUDY; /* nublado / nevoa */
    case 51: case 53: case 55: case 56: case 57:           /* garoa */
    case 61: case 63: case 65: case 66: case 67:           /* chuva */
    case 71: case 73: case 75: case 77:                    /* neve (raro aqui) */
    case 80: case 81: case 82: case 85: case 86:           /* pancadas */
        return JQ_WX_RAIN;
    case 95: case 96: case 99: return JQ_WX_STORM;         /* tempestade */
    default: return JQ_WX_UNKNOWN;
    }
}
int jq_weather_is_raining(int code, float precip_mm) {
    jq_wx_cond_t c = jq_weather_cond_from_wmo(code);
    return precip_mm > 0.0f || c == JQ_WX_RAIN || c == JQ_WX_STORM;
}
/* Tabela WMO (Open-Meteo) -> PT. ASCII pra fonte pixel; acento pra voz. */
static const struct { int code; const char *ascii; const char *utf8; } TEXTS[] = {
    { 0,  "ENSOLARADO",     "Ensolarado" },
    { 1,  "QUASE LIMPO",    "Quase limpo" },
    { 2,  "PARC. NUBLADO",  "Parcialmente nublado" },
    { 3,  "NUBLADO",        "Nublado" },
    { 45, "NEVOA",          "Névoa" },
    { 48, "NEVOA",          "Névoa" },
    { 51, "GAROA LEVE",     "Garoa leve" },
    { 53, "GAROA",          "Garoa" },
    { 55, "GAROA FORTE",    "Garoa forte" },
    { 56, "GAROA GELADA",   "Garoa gelada" },
    { 57, "GAROA GELADA",   "Garoa gelada" },
    { 61, "CHUVA LEVE",     "Chuva leve" },
    { 63, "CHUVA",          "Chuva" },
    { 65, "CHUVA FORTE",    "Chuva forte" },
    { 66, "CHUVA GELADA",   "Chuva gelada" },
    { 67, "CHUVA GELADA",   "Chuva gelada" },
    { 71, "NEVE LEVE",      "Neve leve" },
    { 73, "NEVE",           "Neve" },
    { 75, "NEVE FORTE",     "Neve forte" },
    { 77, "NEVE",           "Neve" },
    { 80, "PANCADA LEVE",   "Pancada leve" },
    { 81, "PANCADAS",       "Pancadas de chuva" },
    { 82, "PANCADA FORTE",  "Pancada forte" },
    { 85, "NEVE",           "Neve" },
    { 86, "NEVE FORTE",     "Neve forte" },
    { 95, "TEMPESTADE",     "Tempestade" },
    { 96, "TEMPESTADE",     "Tempestade com granizo" },
    { 99, "TEMPESTADE",     "Tempestade com granizo" },
};
const char *jq_weather_text_pt(int code, int is_day) {
    if (code == 0 && is_day == 0) return "CEU LIMPO";
    for (size_t i = 0; i < sizeof(TEXTS) / sizeof(TEXTS[0]); i++)
        if (TEXTS[i].code == code) return TEXTS[i].ascii;
    return "TEMPO FIRME";
}
const char *jq_weather_text_pt_accent(int code, int is_day) {
    if (code == 0 && is_day == 0) return "Céu limpo";
    for (size_t i = 0; i < sizeof(TEXTS) / sizeof(TEXTS[0]); i++)
        if (TEXTS[i].code == code) return TEXTS[i].utf8;
    return "Tempo firme";
}

int jq_weather_parse(const char *json, size_t len, uint32_t now_s,
                     jq_weather_t *out) {
    if (!json || !out) return 0;
    if (!len) len = strlen(json);
    const char *end = json + len;
    /* So o objeto "current": current_units tem as mesmas chaves com
     * valores string ("°C") e nao pode ser confundido com dado. */
    const char *cur = find_key(json, end, "current");
    if (!cur) return 0;
    memset(out, 0, sizeof(*out));
    out->is_day = -1;
    out->wmo_code = -1;
    if (!get_float(cur, end, "temperature_2m", &out->temp_c)) return 0;
    if (!get_int(cur, end, "weather_code", &out->wmo_code)) return 0;
    get_float(cur, end, "apparent_temperature", &out->feels_c);
    get_int(cur, end, "relative_humidity_2m", &out->humidity_pct);
    get_float(cur, end, "precipitation", &out->precip_mm);
    get_float(cur, end, "rain", &out->rain_mm);
    get_float(cur, end, "wind_speed_10m", &out->wind_kmh);
    get_int(cur, end, "is_day", &out->is_day);
    out->cond = jq_weather_cond_from_wmo(out->wmo_code);
    out->raining = jq_weather_is_raining(out->wmo_code, out->precip_mm);
    const char *t = jq_weather_text_pt(out->wmo_code, out->is_day);
    strncpy(out->text_pt, t, sizeof(out->text_pt) - 1);
    out->fetched_at_s = now_s;
    out->valid = 1;
    return 1;
}

void jq_weather_cache_init(jq_weather_cache_t *c) {
    if (c) memset(c, 0, sizeof(*c));
}
void jq_weather_cache_store(jq_weather_cache_t *c, const jq_weather_t *w) {
    if (c && w && w->valid) {
        c->last = *w; c->has = 1; c->fails = 0; c->retry_after_s = 0;
    }
}
void jq_weather_cache_fail(jq_weather_cache_t *c, uint32_t now_s) {
    if (!c) return;
    uint32_t wait = 60u << (c->fails < 4 ? c->fails : 4); /* 60..960 */
    if (wait > JQ_WEATHER_TTL_S) wait = JQ_WEATHER_TTL_S;
    c->fails++;
    c->retry_after_s = now_s + wait;
}
static uint32_t age_s(const jq_weather_cache_t *c, uint32_t now_s) {
    return now_s >= c->last.fetched_at_s ? now_s - c->last.fetched_at_s : 0;
}
int jq_weather_cache_get(const jq_weather_cache_t *c, uint32_t now_s,
                         jq_weather_t *out, int *stale) {
    if (stale) *stale = 0;
    if (!c || !c->has || !out) return 0;
    uint32_t age = age_s(c, now_s);
    if (age > JQ_WEATHER_STALE_MAX_S) return 0; /* velho demais: invalida */
    *out = c->last;
    if (stale) *stale = age > JQ_WEATHER_TTL_S;
    return 1;
}
int jq_weather_cache_due(const jq_weather_cache_t *c, uint32_t now_s) {
    if (!c) return 1;
    if (now_s < c->retry_after_s) return 0; /* backoff da falha */
    if (!c->has) return 1;
    return age_s(c, now_s) > JQ_WEATHER_TTL_S;
}
