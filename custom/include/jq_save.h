/* Memoria do bichinho: o que vai pra flash e o que passou desligado. */
#pragma once
#include <string.h>
#include "juquinha.h"

#define JQ_SAVE_MAGIC 0x4A513101u /* "JQ1" + versao */

typedef struct {
    uint32_t magic;
    int64_t saved_at; /* epoch em segundos; 0 = relogio nao sincronizado */
    jq_needs_t needs;
    uint8_t sleeping;
} jq_save_t;

static inline jq_save_t jq_save_pack(const jq_state_t *st, int64_t now) {
    jq_save_t s;
    memset(&s, 0, sizeof s);
    s.magic = JQ_SAVE_MAGIC;
    s.saved_at = now;
    s.needs = st->needs;
    s.sleeping = st->sleeping;
    return s;
}

static inline int jq_save_unpack(jq_state_t *st, const jq_save_t *s) {
    if (s->magic != JQ_SAVE_MAGIC) return 0;
    st->needs = s->needs;
    st->sleeping = s->sleeping != 0;
    return 1;
}

static inline int jq_save_clamp(int v) { return v < 0 ? 0 : v > 100 ? 100 : v; }

/* Desconta o tempo desligado, mais devagar que ligado (1 ponto / 10 min)
 * e no maximo 1 dia, pra ninguem voltar de viagem com o bicho acabado. */
static inline void jq_save_catch_up(jq_state_t *st, int64_t saved_at, int64_t now) {
    if (saved_at <= 0 || now <= saved_at) return;
    int64_t sec = now - saved_at;
    if (sec > 86400) sec = 86400;
    int p = (int)(sec / 600);
    jq_needs_t *n = &st->needs;
    n->satiety = jq_save_clamp(n->satiety - p);
    n->hygiene = jq_save_clamp(n->hygiene - p / 2);
    n->affection = jq_save_clamp(n->affection - p / 2);
    n->energy = jq_save_clamp(n->energy + (st->sleeping ? p : -p / 3));
}
