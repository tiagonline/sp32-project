/* Testes do nucleo Juquinha — gcc puro, sem placa nem simulador. */
#include "juquinha.h"
#include <stdio.h>
#include <string.h>

static int failures = 0;
#define CHECK(cond, msg) do { \
    if (!(cond)) { printf("FALHOU: %s (linha %d)\n", msg, __LINE__); failures++; } \
    else printf("ok: %s\n", msg); \
} while (0)

int main(void) {
    jq_state_t st;
    jq_init(&st, 10);
    CHECK(st.screen == JQ_SCREEN_HOME, "comeca na Home");
    CHECK(st.emotion == JQ_EMO_NEUTRAL, "comeca neutro de manha");

    jq_event(&st, JQ_EV_PET, 0);
    CHECK(st.emotion == JQ_EMO_HAPPY, "carinho deixa feliz");
    CHECK(st.needs.affection > 70, "carinho sobe afeto");

    jq_event(&st, JQ_EV_SILLY, 0);
    CHECK(st.emotion == JQ_EMO_SARCASTIC, "bobagem gera sarcasmo");
    CHECK(strstr(jq_tone_hint(&st), "sarcastico") != NULL,
          "tom da IA acompanha sarcasmo");

    jq_event(&st, JQ_EV_SCOLD, 0);
    jq_event(&st, JQ_EV_SCOLD, 0);
    CHECK(st.emotion == JQ_EMO_CRYING || st.emotion == JQ_EMO_ANGRY,
          "bronca repetida: puto ou chorando");

    jq_init(&st, 23);
    jq_event(&st, JQ_EV_TICK, 1000);
    CHECK(st.emotion == JQ_EMO_SLEEPY, "23h da sono");

    jq_init(&st, 12);
    st.needs.satiety = 10;
    jq_event(&st, JQ_EV_TICK, 1000);
    CHECK(st.emotion == JQ_EMO_HUNGRY, "barriga vazia da fome");
    jq_event(&st, JQ_EV_FEED, 0);
    CHECK(st.needs.satiety > 50 && st.emotion == JQ_EMO_HAPPY,
          "comer resolve e alegra");

    /* fluxo de voz */
    jq_event(&st, JQ_EV_WAKE_WORD, 0);
    CHECK(st.screen == JQ_SCREEN_LISTEN && st.emotion == JQ_EMO_LISTENING,
          "wake word: tela Escuta, orelha em pe");
    jq_event(&st, JQ_EV_USER_SPOKE, 0);
    CHECK(st.emotion == JQ_EMO_THINKING, "depois de ouvir, pensa");
    jq_event(&st, JQ_EV_REPLY_START, 0);
    CHECK(st.screen == JQ_SCREEN_SPEAKING && st.speaking,
          "respondendo na tela certa");
    jq_event(&st, JQ_EV_REPLY_END, 0);
    CHECK(st.screen == JQ_SCREEN_HOME && !st.speaking, "volta pra Home");

    /* swipe circula pelas 7 paginas, nunca cai no AOD */
    jq_init(&st, 10);
    for (int i = 0; i < 20; i++) {
        jq_swipe(&st, +1);
        CHECK(st.screen != JQ_SCREEN_AOD, "swipe nao cai no AOD");
        if (failures) break;
    }
    jq_goto(&st, JQ_SCREEN_AOD);
    int e0 = st.needs.energy;
    jq_event(&st, JQ_EV_TICK, 600000); /* 10 min dormindo */
    CHECK(st.needs.energy > e0, "AOD dormindo recarrega energia");

    /* decaimento com o tempo */
    jq_init(&st, 10);
    int s0 = st.needs.satiety;
    jq_event(&st, JQ_EV_TICK, 3600000); /* 1h */
    CHECK(st.needs.satiety < s0, "fome cresce com o tempo");

    /* lip-sync: silencio fecha, voz forte abre, pausa fecha */
    jq_lipsync_t ls;
    jq_lipsync_init(&ls);
    jq_mouth_t m = jq_lipsync_feed(&ls, 0.0f, 50);
    CHECK(m == JQ_MOUTH_CLOSED, "silencio: boca fechada");
    for (int i = 0; i < 6; i++) m = jq_lipsync_feed(&ls, 0.9f, 50);
    CHECK(m == JQ_MOUTH_OPEN, "voz forte: boca aberta");
    for (int i = 0; i < 10; i++) m = jq_lipsync_feed(&ls, 0.0f, 50);
    CHECK(m == JQ_MOUTH_CLOSED, "pausa: boca fecha");

    /* AOD anti burn-in muda de posicao */
    int dx1, dy1, dx2, dy2;
    jq_aod_offset(0, &dx1, &dy1);
    jq_aod_offset(120000, &dx2, &dy2);
    CHECK(dx1 != dx2 || dy1 != dy2, "AOD desloca a face");

    printf(failures ? "\n%d FALHA(S)\n" : "\nTODOS OS TESTES PASSARAM\n",
           failures);
    return failures ? 1 : 0;
}
