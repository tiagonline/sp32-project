/* Juquinha na Pokebola — nucleo portatil (Fase 0)
 *
 * Logica pura em C11, sem dependencia de ESP-IDF/LVGL: roda no simulador
 * desktop, nos testes com gcc e, depois, no firmware da placa (s3n).
 * A camada de desenho (sprite/cenario) consome este estado; aqui so mora
 * a "cabeca" do bichinho: humor, emocao, tela atual e boca.
 */
#ifndef JUQUINHA_H
#define JUQUINHA_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---------- Telas aprovadas (24/12/2026) ---------- */
typedef enum {
    JQ_SCREEN_HOME = 0,   /* Home/Pet — pomar, jabuticabeira */
    JQ_SCREEN_LISTEN,     /* Escuta — escritorio, orelha em pe */
    JQ_SCREEN_NAV,        /* Navegacao — noite, atalhos vaga-lume */
    JQ_SCREEN_AGENDA,     /* Agenda — calendario na parede */
    JQ_SCREEN_LIGHTS,     /* Luzes/Casa — sala a noite */
    JQ_SCREEN_WEATHER,    /* Clima — plaquinha no pomar */
    JQ_SCREEN_SPEAKING,   /* Respondendo/Falando — lip-sync */
    JQ_SCREEN_AOD,        /* Always On Display — preto AMOLED, so a face */
    JQ_SCREEN_COUNT
} jq_screen_t;

/* ---------- Emocoes / personalidade ---------- */
typedef enum {
    JQ_EMO_NEUTRAL = 0,
    JQ_EMO_HAPPY,      /* feliz, rabo abanando */
    JQ_EMO_SARCASTIC,  /* olho meio fechado, resposta atravessada */
    JQ_EMO_ANGRY,      /* puto, orelha pra tras */
    JQ_EMO_CRYING,     /* abandonado / bronca pesada */
    JQ_EMO_SLEEPY,     /* sono, bocejo */
    JQ_EMO_HUNGRY,     /* fome, barriga roncando */
    JQ_EMO_LISTENING,  /* orelha em pe, atento */
    JQ_EMO_THINKING,   /* cabecinha inclinada */
    JQ_EMO_SPEAKING,   /* falando (boca no lip-sync) */
    JQ_EMO_COUNT
} jq_emotion_t;

/* Eventos que mexem com o bichinho (touch, voz, relogio, Muse). */
typedef enum {
    JQ_EV_TICK = 0,      /* passagem de tempo (dt no tick) */
    JQ_EV_PET,           /* carinho deslizando */
    JQ_EV_FEED,          /* comida */
    JQ_EV_PLAY,          /* brincar */
    JQ_EV_SCOLD,         /* bronca */
    JQ_EV_WAKE_WORD,     /* "Juquinha" / apertar pra falar */
    JQ_EV_USER_SPOKE,    /* usuario terminou de falar */
    JQ_EV_REPLY_START,   /* comecou a responder (TTS) */
    JQ_EV_REPLY_END,     /* terminou de responder */
    JQ_EV_SILLY,         /* usuario falou bobagem (sarcasmo) */
    JQ_EV_LEFT_ALONE,    /* ficou abandonado por muito tempo */
    JQ_EV_BATH,          /* banho */
    JQ_EV_STUDY,         /* estudar junto */
    JQ_EV_MEDICINE,      /* cuidar da saude */
    JQ_EV_SLEEP,         /* apaga/acende a luz pra dormir */
    JQ_EV_BITE,          /* uma bocada da cena Comer: satiety +11 */
    JQ_EV_BELLYACHE,     /* insistiu cheio: saude -10 */
    JQ_EV_WAKE_ANGRY,    /* 3o toque dormindo: acorda puto; energia
                            < 50 tira 10 de humor (JQ_EV_SLEEP intacto) */
    JQ_EV_SCRUB,         /* esfregar/enxaguar/secar: higiene sobe os
                            pontos de dt_ms (gradual; JQ_EV_BATH intacto) */
    JQ_EV_BATH_REFUSE,   /* insistiu ja limpo (>90): humor -5 */
    JQ_EV_STUDY_HIT,     /* acerto na cena Estudar: saber +4
                            (JQ_EV_STUDY intacto pra compat) */
    JQ_EV_LESSON,        /* 1o acerto da licao: energia -8 */
    JQ_EV_MED_REFUSE,    /* insistiu remedio sem precisar: humor -5 */
    JQ_EV_ILL_DRAIN,     /* doenca: saude -dt ate o piso 30 */
    JQ_EV_VACCINE,       /* carimbo de vacina: coragem, humor +5 */
    JQ_EV_PLAY_TURN      /* uma jogada do Brincar: carinho +2,
                            energia -2, humor +4 (JQ_EV_PLAY intacto) */
} jq_event_t;

/* Necessidades 0..100 (100 = satisfeito). */
typedef struct {
    int satiety;   /* fome: cai com o tempo, sobe comendo */
    int energy;    /* sono: cai acordado, sobe dormindo (AOD/noite) */
    int affection; /* carinho: cai sozinho, sobe com carinho/brincar */
    int mood;      /* humor geral -100..100 */
    int hygiene;   /* limpeza */
    int health;    /* saude: cai se ficar com fome ou sujo */
    int study;     /* saber: sobe estudando, esquece devagar */
} jq_needs_t;

typedef struct {
    jq_screen_t screen;
    jq_emotion_t emotion;
    jq_needs_t needs;
    int hour;              /* hora local 0..23 (cenario muda com a hora) */
    uint32_t emotion_ms;   /* tempo restante da emocao transitoria */
    bool speaking;
    bool listening;
    bool sleeping;
    uint32_t decay_ms;     /* acumula os ticks curtos */
} jq_state_t;

/* Inicializa com necessidades cheias e humor neutro, tela Home. */
void jq_init(jq_state_t *st, int hour);

/* Aplica evento. dt_ms so importa pro JQ_EV_TICK. */
void jq_event(jq_state_t *st, jq_event_t ev, uint32_t dt_ms);

/* Navegacao por swipe: +1 proxima, -1 anterior (volta nas pontas,
 * sem passar pelo AOD: AOD e estado de repouso, nao pagina). */
void jq_swipe(jq_state_t *st, int dir);
void jq_goto(jq_state_t *st, jq_screen_t screen);

/* Tom que a IA deve usar na resposta, a partir do humor atual.
 * Retorna string curta pra injetar no prompt/contexto do Muse. */
const char *jq_tone_hint(const jq_state_t *st);

const char *jq_emotion_name(jq_emotion_t e);
const char *jq_screen_name(jq_screen_t s);

/* ---------- Lip-sync PT por envelope ---------- */
/* Visemas: boca desenhada por codigo a partir do volume do audio. */
typedef enum {
    JQ_MOUTH_CLOSED = 0,
    JQ_MOUTH_HALF,   /* entreaberta */
    JQ_MOUTH_OPEN,   /* aberta (a/e/o forte) */
    JQ_MOUTH_ROUND,  /* redondinha (o/u) — heuristica por queda suave */
    JQ_MOUTH_COUNT
} jq_mouth_t;

typedef struct {
    float envelope;    /* volume suavizado 0..1 */
    float prev;        /* envelope anterior (pra detectar queda) */
    jq_mouth_t mouth;
    uint32_t hold_ms;  /* tempo minimo por visema (evita tremedeira) */
} jq_lipsync_t;

void jq_lipsync_init(jq_lipsync_t *ls);
/* Alimenta com RMS/amplitude 0..1 do bloco de audio e dt; devolve visema. */
jq_mouth_t jq_lipsync_feed(jq_lipsync_t *ls, float level, uint32_t dt_ms);

/* ---------- AOD anti burn-in ---------- */
/* Deslocamento periodico da face (px) pra nao queimar o AMOLED.
 * Ciclo lento e pequeno; deterministico a partir do tempo. */
void jq_aod_offset(uint32_t now_ms, int *dx, int *dy);

#ifdef __cplusplus
}
#endif
#endif
