/* Demo: um dia na vida do Juquinha, no terminal. */
#include "juquinha.h"
#include <stdio.h>

static void show(const char *what, const jq_state_t *st) {
    printf("%-28s tela=%-12s emocao=%-10s humor=%4d fome=%3d energia=%3d afeto=%3d | tom: %s\n",
           what, jq_screen_name(st->screen), jq_emotion_name(st->emotion),
           st->needs.mood, st->needs.satiety, st->needs.energy,
           st->needs.affection, jq_tone_hint(st));
}

int main(void) {
    jq_state_t st;
    jq_init(&st, 8);
    show("acorda as 8h", &st);
    jq_event(&st, JQ_EV_PET, 0);        show("Ti faz carinho", &st);
    jq_event(&st, JQ_EV_WAKE_WORD, 0);  show("'Juquinha!'", &st);
    jq_event(&st, JQ_EV_USER_SPOKE, 0); show("Ti perguntou", &st);
    jq_event(&st, JQ_EV_REPLY_START, 0);show("respondendo", &st);
    jq_event(&st, JQ_EV_REPLY_END, 0);  show("terminou", &st);
    jq_event(&st, JQ_EV_SILLY, 0);      show("Ti falou bobagem", &st);
    jq_event(&st, JQ_EV_SCOLD, 0);      show("bronca", &st);
    jq_event(&st, JQ_EV_FEED, 0);       show("ganhou comida", &st);
    st.hour = 23;
    jq_goto(&st, JQ_SCREEN_AOD);
    jq_event(&st, JQ_EV_TICK, 1800000); show("23h, AOD dormindo", &st);
    return 0;
}
