/* Testes do weather (parser/cache/mapeamento) + opcional ao vivo:
 *   ./test_weather            -> so exemplos
 *   ./test_weather --live     -> busca Open-Meteo via curl (coordenadas de weather_local.h)
 */
#define _POSIX_C_SOURCE 200809L
#include "weather.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int fails, checks;
#define CHECK(cond, msg) do { checks++; \
    if (!(cond)) { fails++; printf("FALHOU: %s (linha %d)\n", msg, __LINE__); } \
} while (0)
static int feq(float a, float b) { float d = a - b; return d < 0.05f && d > -0.05f; }

/* Fixture no formato da resposta Open-Meteo (noite, ceu limpo). */
static const char *JSON_REAL =
    "{\"latitude\":0.0,\"longitude\":0.0,"
    "\"current_units\":{\"temperature_2m\":\"°C\",\"weather_code\":\"wmo code\"},"
    "\"current\":{\"time\":\"2026-12-25T02:30\",\"interval\":900,"
    "\"temperature_2m\":24.6,\"relative_humidity_2m\":57,"
    "\"apparent_temperature\":24.8,\"is_day\":0,\"precipitation\":0.00,"
    "\"rain\":0.00,\"weather_code\":0,\"wind_speed_10m\":11.0}}";
static const char *JSON_CHUVA =
    "{\"current\":{\"temperature_2m\":21.3,\"relative_humidity_2m\":89,"
    "\"apparent_temperature\":21.0,\"is_day\":1,\"precipitation\":1.40,"
    "\"rain\":1.40,\"weather_code\":63,\"wind_speed_10m\":8.2}}";
static const char *JSON_TEMPESTADE =
    "{\"current\":{\"temperature_2m\":26.0,\"relative_humidity_2m\":78,"
    "\"is_day\":1,\"precipitation\":4.2,\"weather_code\":95,"
    "\"wind_speed_10m\":32.5}}";

int main(int argc, char **argv) {
    jq_weather_t w;
    CHECK(jq_weather_parse(JSON_REAL, 0, 1000, &w), "parse real");
    CHECK(w.valid && feq(w.temp_c, 24.6f), "temp 24.6 (nao current_units)");
    CHECK(w.humidity_pct == 57 && w.wmo_code == 0 && w.is_day == 0, "umidade/codigo/noite");
    CHECK(feq(w.wind_kmh, 11.0f) && !w.raining, "vento/sem chuva");
    CHECK(w.cond == JQ_WX_CLEAR && !strcmp(w.text_pt, "CEU LIMPO"), "ceu limpo a noite");

    CHECK(jq_weather_parse(JSON_CHUVA, 0, 1000, &w), "parse chuva");
    CHECK(w.raining && w.cond == JQ_WX_RAIN, "chuva liga cenario chuva");
    CHECK(!strcmp(w.text_pt, "CHUVA") && feq(w.precip_mm, 1.4f), "texto/precip chuva");

    CHECK(jq_weather_parse(JSON_TEMPESTADE, 0, 1000, &w), "parse tempestade");
    CHECK(w.cond == JQ_WX_STORM && w.raining, "tempestade");
    CHECK(!strcmp(jq_weather_text_pt_accent(95, 1), "Tempestade"), "texto acento");

    CHECK(!jq_weather_parse("{\"erro\":true}", 0, 0, &w), "sem current rejeita");
    CHECK(!jq_weather_parse(NULL, 0, 0, &w), "NULL rejeita");
    CHECK(jq_weather_cond_from_wmo(3) == JQ_WX_CLOUDY, "nublado");
    CHECK(jq_weather_cond_from_wmo(45) == JQ_WX_CLOUDY, "nevoa nublado");
    CHECK(!strcmp(jq_weather_text_pt(61, 1), "CHUVA LEVE"), "chuva leve");
    CHECK(!strcmp(jq_weather_text_pt(0, 1), "ENSOLARADO"), "ensolarado dia");

    /* cache: TTL, stale utilizavel, expiracao total */
    jq_weather_cache_t c; jq_weather_cache_init(&c);
    CHECK(jq_weather_cache_due(&c, 0), "sem dado: due");
    CHECK(!jq_weather_cache_get(&c, 0, &w, NULL), "sem dado: get vazio");
    jq_weather_parse(JSON_REAL, 0, 1000, &w);
    jq_weather_cache_store(&c, &w);
    int stale = -1;
    CHECK(jq_weather_cache_get(&c, 1000 + 60, &w, &stale) && stale == 0, "fresco");
    CHECK(!jq_weather_cache_due(&c, 1000 + 60), "fresco nao due");
    CHECK(jq_weather_cache_get(&c, 1000 + JQ_WEATHER_TTL_S + 1, &w, &stale)
          && stale == 1, "stale utilizavel (offline)");
    CHECK(jq_weather_cache_due(&c, 1000 + JQ_WEATHER_TTL_S + 1), "stale due");
    CHECK(!jq_weather_cache_get(&c, 1000 + JQ_WEATHER_STALE_MAX_S + 1, &w, NULL),
          "velho demais invalida");
    /* backoff: falha nao tenta a cada frame (auditoria 30/12/2026) */
    jq_weather_cache_t c2; jq_weather_cache_init(&c2);
    jq_weather_cache_fail(&c2, 5000);
    CHECK(!jq_weather_cache_due(&c2, 5000), "falha: backoff segura");
    CHECK(!jq_weather_cache_due(&c2, 5059), "falha: 60 s nao venceu");
    CHECK(jq_weather_cache_due(&c2, 5060), "falha: 60 s venceu");
    jq_weather_cache_fail(&c2, 5060);
    CHECK(!jq_weather_cache_due(&c2, 5060 + 119), "2a falha: 120 s");
    CHECK(jq_weather_cache_due(&c2, 5060 + 120), "2a falha venceu");
    jq_weather_parse(JSON_REAL, 0, 6000, &w);
    jq_weather_cache_store(&c2, &w);         /* sucesso zera o backoff */
    CHECK(!jq_weather_cache_due(&c2, 6000 + 60), "sucesso zera backoff");
    jq_weather_cache_fail(&c2, 6000 + JQ_WEATHER_TTL_S + 1);
    CHECK(!jq_weather_cache_due(&c2, 6000 + JQ_WEATHER_TTL_S + 30),
          "stale com backoff nao busca");

    if (argc > 1 && !strcmp(argv[1], "--live")) {
        char cmd[512], buf[4096];
        snprintf(cmd, sizeof(cmd), "curl -s --max-time 20 '%s'", JQ_WEATHER_URL);
        FILE *f = popen(cmd, "r");
        CHECK(f != NULL, "curl abre");
        size_t n = f ? fread(buf, 1, sizeof(buf) - 1, f) : 0;
        if (f) pclose(f);
        buf[n] = 0;
        printf("live: %zu bytes\n", n);
        CHECK(jq_weather_parse(buf, n, 2000, &w), "parse live");
        if (w.valid)
            printf("live: %.1fC sensacao %.1fC umidade %d%% vento %.0f km/h "
                   "codigo %d (%s) dia=%d chuva=%d\n",
                   w.temp_c, w.feels_c, w.humidity_pct, w.wind_kmh,
                   w.wmo_code, jq_weather_text_pt_accent(w.wmo_code, w.is_day),
                   w.is_day, w.raining);
    }
    printf("%d verificacoes, %d falhas\n", checks, fails);
    if (!fails) printf("TODOS OS TESTES PASSARAM\n");
    return fails ? 1 : 0;
}
