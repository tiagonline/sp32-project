/* Juquinha weather — Open-Meteo (gratis, sem chave), JSON leve.
 * Modulo portatil C11, sem alocacao dinamica: mesmo codigo no simulador
 * (desktop busca via curl) e na placa (ESP-IDF esp_http_client HTTPS,
 * ver docs/weather.md). Parser minimo procura as chaves dentro do objeto
 * "current" — nao e um parser JSON geral, e propositalmente pequeno.
 */
#pragma once
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Condicao do cenario (Home) derivada do codigo WMO. */
typedef enum {
    JQ_WX_CLEAR = 0,   /* sol / ceu limpo */
    JQ_WX_CLOUDY,      /* nublado / nevoa */
    JQ_WX_RAIN,        /* garoa / chuva */
    JQ_WX_STORM,       /* tempestade */
    JQ_WX_UNKNOWN
} jq_wx_cond_t;

typedef struct {
    int valid;              /* 1 = dado utilizavel */
    float temp_c;           /* temperature_2m */
    float feels_c;          /* apparent_temperature */
    int humidity_pct;       /* relative_humidity_2m */
    float precip_mm;        /* precipitation (ultima hora) */
    float rain_mm;          /* rain */
    float wind_kmh;         /* wind_speed_10m */
    int wmo_code;           /* weather_code */
    int is_day;             /* is_day (1/0), -1 se ausente */
    jq_wx_cond_t cond;
    int raining;            /* precip>0 ou codigo de chuva/tempestade */
    char text_pt[24];       /* "Ensolarado", "Chuva leve"... (ASCII p/ fonte pixel) */
    uint32_t fetched_at_s;  /* relogio monotonico de quem chamou */
} jq_weather_t;

/* Coordenadas configuraveis: crie custom/include/weather_local.h
 * (gitignorado, nao sobe pro repo) definindo JQ_WEATHER_LAT e
 * JQ_WEATHER_LON como strings, ex.: #define JQ_WEATHER_LAT "-00.00".
 * Sem o arquivo local, usa placeholder 0.0 (clima nao representa
 * lugar nenhum ate configurar). */
#if defined(__has_include)
#  if __has_include("weather_local.h")
#    include "weather_local.h"
#  endif
#endif
#ifndef JQ_WEATHER_LAT
#define JQ_WEATHER_LAT "0.0"
#endif
#ifndef JQ_WEATHER_LON
#define JQ_WEATHER_LON "0.0"
#endif
#define JQ_WEATHER_URL \
    "https://api.open-meteo.com/v1/forecast?latitude=" JQ_WEATHER_LAT \
    "&longitude=" JQ_WEATHER_LON \
    "&current=temperature_2m,relative_humidity_2m,apparent_temperature," \
    "is_day,precipitation,rain,weather_code,wind_speed_10m" \
    "&timezone=America%2FSao_Paulo"

/* TTL do cache: Open-Meteo atualiza "current" a cada 15 min (interval=900). */
#define JQ_WEATHER_TTL_S 900u
/* Sem rede: usa o ultimo dado bom ate este limite, depois invalida. */
#define JQ_WEATHER_STALE_MAX_S (6u * 3600u)

/* Parseia o JSON do Open-Meteo. Retorna 1 se achou temp+codigo.
 * Nao aloca; json nao precisa estar NUL-terminado se len for dado
 * (len==0 => usa strlen). */
int jq_weather_parse(const char *json, size_t len, uint32_t now_s,
                     jq_weather_t *out);

/* Mapeamento WMO -> condicao/texto. Texto ASCII maiusculo (fonte pixel
 * do renderer nao tem acento); versao com acento p/ voz/log. */
jq_wx_cond_t jq_weather_cond_from_wmo(int code);
const char *jq_weather_text_pt(int code, int is_day);        /* ASCII */
const char *jq_weather_text_pt_accent(int code, int is_day); /* UTF-8 */
int jq_weather_is_raining(int code, float precip_mm);

/* Cache com TTL + fallback offline. Quem busca (curl no desktop,
 * esp_http_client na placa) chama jq_weather_cache_store em sucesso,
 * jq_weather_cache_fail em falha e jq_weather_cache_get pra ler; se
 * a busca falhar, o get devolve o ultimo dado bom enquanto estiver
 * dentro de STALE_MAX, e o due respeita o backoff (60 s dobrando
 * ate o TTL) em vez de tentar a cada frame (auditoria 30/12/2026). */
typedef struct {
    jq_weather_t last;
    int has;
    int fails;              /* falhas seguidas (backoff) */
    uint32_t retry_after_s; /* nao buscar antes disto */
} jq_weather_cache_t;

void jq_weather_cache_init(jq_weather_cache_t *c);
void jq_weather_cache_store(jq_weather_cache_t *c, const jq_weather_t *w);
void jq_weather_cache_fail(jq_weather_cache_t *c, uint32_t now_s);
/* 1 = tem dado (fresco ou stale utilizavel); *stale=1 se passou do TTL. */
int jq_weather_cache_get(const jq_weather_cache_t *c, uint32_t now_s,
                         jq_weather_t *out, int *stale);
/* 1 = hora de buscar de novo (sem dado ou TTL vencido). */
int jq_weather_cache_due(const jq_weather_cache_t *c, uint32_t now_s);

#ifdef __cplusplus
}
#endif
