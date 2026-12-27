#include <assert.h>
#include <stdio.h>
#include "juquinha.h"
#include "jq_face.h"

int main(void) {
    jq_state_t st;
    jq_init(&st, 12);
    int fome = st.needs.satiety;
    for (int i = 0; i < 8000; i++) jq_event(&st, JQ_EV_TICK, 33); /* ~264 s em quadros */
    assert(st.needs.satiety == fome - 2);

    st.needs.hygiene = 10;
    jq_event(&st, JQ_EV_BATH, 0);
    assert(st.needs.hygiene == 100);
    int saber = st.needs.study;
    jq_event(&st, JQ_EV_STUDY, 0);
    assert(st.needs.study > saber);
    st.needs.health = 20;
    jq_event(&st, JQ_EV_MEDICINE, 0);
    assert(st.needs.health > 20);
    jq_event(&st, JQ_EV_SLEEP, 0);
    assert(st.sleeping && st.emotion == JQ_EMO_SLEEPY);
    jq_event(&st, JQ_EV_SLEEP, 0);
    assert(!st.sleeping);

    jq_face_t f = jq_face_target(JQF_NEUTRO), to = jq_face_target(JQF_SONO);
    jq_face_step(&f, &to, 33);
    assert(f.open > 0.5f && f.open < 1.0f); /* transicao, nao salto */
    for (int i = 0; i < 30; i++) jq_face_step(&f, &to, 33);
    assert(f.open < 0.02f);
    puts("test_care: OK");
    return 0;
}
