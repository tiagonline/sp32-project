/* Minijogos: pegar jabuticaba (Brincar) e continhas (Estudar). Logica pura. */
#pragma once
#include <stdint.h>

static inline uint32_t jq_rand(uint32_t *s) { *s = *s * 1103515245u + 12345u; return *s >> 16; }

/* ---- pegar jabuticaba: 8 frutas caem, uma por vez; toque nela ---- */
#define JQ_CATCH_TOTAL 8
typedef struct { uint32_t seed; int x, round, caught; float y, speed; } jq_catch_t;

static inline void jq_catch_drop(jq_catch_t *g) {
    g->x = 52 + (int)(jq_rand(&g->seed) % 130);
    g->y = 40.0f;
    g->speed = 45.0f + 6.0f * g->round;
}
static inline void jq_catch_start(jq_catch_t *g, uint32_t seed) {
    g->seed = seed; g->round = 0; g->caught = 0; jq_catch_drop(g);
}
static inline int jq_catch_done(const jq_catch_t *g) { return g->round >= JQ_CATCH_TOTAL; }
static inline void jq_catch_tick(jq_catch_t *g, uint32_t dt_ms) {
    if (jq_catch_done(g)) return;
    g->y += g->speed * dt_ms / 1000.0f;
    if (g->y > 196.0f) { g->round++; if (!jq_catch_done(g)) jq_catch_drop(g); }
}
static inline int jq_catch_tap(jq_catch_t *g, int x, int y) {
    int dx = x - g->x, dy = y - (int)g->y;
    if (jq_catch_done(g) || dx * dx + dy * dy > 22 * 22) return 0;
    g->caught++; g->round++;
    if (!jq_catch_done(g)) jq_catch_drop(g);
    return 1;
}

/* ---- continhas: 5 somas/subtracoes com 3 opcoes ---- */
#define JQ_QUIZ_TOTAL 5
typedef struct { uint32_t seed; int a, b, minus, opt[3], right, round, score, last; } jq_quiz_t;

static inline void jq_quiz_next(jq_quiz_t *q) {
    q->a = 2 + (int)(jq_rand(&q->seed) % 11);
    q->b = 1 + (int)(jq_rand(&q->seed) % 9);
    q->minus = jq_rand(&q->seed) & 1;
    if (q->minus && q->b > q->a) { int t = q->a; q->a = q->b; q->b = t; }
    int r = q->minus ? q->a - q->b : q->a + q->b;
    q->right = (int)(jq_rand(&q->seed) % 3);
    int base = r - q->right; /* opcoes consecutivas, sem negativo */
    if (base < 0) { q->right = r; base = 0; }
    for (int i = 0; i < 3; i++) q->opt[i] = base + i;
}
static inline void jq_quiz_start(jq_quiz_t *q, uint32_t seed) {
    q->seed = seed; q->round = 0; q->score = 0; q->last = -1; jq_quiz_next(q);
}
static inline int jq_quiz_done(const jq_quiz_t *q) { return q->round >= JQ_QUIZ_TOTAL; }
static inline void jq_quiz_answer(jq_quiz_t *q, int i) {
    if (jq_quiz_done(q) || i < 0 || i > 2) return;
    q->last = i == q->right;
    q->score += q->last;
    if (++q->round < JQ_QUIZ_TOTAL) jq_quiz_next(q);
}
