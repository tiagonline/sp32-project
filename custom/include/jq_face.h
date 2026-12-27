/* Rosto 8-bit desenhado por codigo, com transicao suave entre humores.
 * Coordenadas na grade de arte 47x47 do corpo (1 celula = 3 px do sprite). */
#pragma once
#include <stdint.h>

typedef struct {
    float open;   /* olho aberto 0..1 */
    float happy;  /* olho "^^" 0..1 */
    float brow;   /* -1 bravo .. 0 sem .. +1 triste */
    float mouth;  /* boca aberta 0..1 */
    float curve;  /* -1 bico triste .. +1 sorriso */
    float tear;   /* lagrima 0..1 */
    float blush;  /* 0..1 */
} jq_face_t;

typedef enum { JQF_NEUTRO, JQF_FELIZ, JQF_OUVINDO, JQF_BRAVO, JQF_SARCASTICO,
               JQF_TRISTE, JQF_SONO, JQF_FOME, JQF_COUNT } jq_mood_face_t;

static inline jq_face_t jq_face_target(jq_mood_face_t m) {
    static const jq_face_t T[JQF_COUNT] = {
        /* open happy brow mouth curve tear blush */
        { 1.00f, 0, 0,  0.0f,  0.6f, 0, 0.7f },  /* neutro */
        { 1.00f, 1, 0,  0.6f,  1.0f, 0, 1.0f },  /* feliz */
        { 1.00f, 0, 0,  0.3f,  0.8f, 0, 1.0f },  /* ouvindo */
        { 0.75f, 0, -1, 0.0f, -0.8f, 0, 0.2f },  /* bravo */
        { 0.50f, 0, 0,  0.0f,  0.2f, 0, 0.3f },  /* sarcastico */
        { 0.90f, 0, 1,  0.0f, -1.0f, 1, 0.5f },  /* triste */
        { 0.00f, 0, 0,  0.2f,  0.0f, 0, 0.6f },  /* sono */
        { 0.70f, 0, 1,  0.4f, -0.3f, 0, 0.3f },  /* fome */
    };
    return T[m < JQF_COUNT ? m : JQF_NEUTRO];
}

static inline float jq_face_lerp(float a, float b, float k) { return a + (b - a) * k; }

/* Aproxima o rosto do alvo; ~90% do caminho em 0,3 s. */
static inline void jq_face_step(jq_face_t *f, const jq_face_t *to, uint32_t dt_ms) {
    float k = dt_ms * 0.008f;
    if (k > 1.0f) k = 1.0f;
    f->open = jq_face_lerp(f->open, to->open, k);
    f->happy = jq_face_lerp(f->happy, to->happy, k);
    f->brow = jq_face_lerp(f->brow, to->brow, k);
    f->mouth = jq_face_lerp(f->mouth, to->mouth, k);
    f->curve = jq_face_lerp(f->curve, to->curve, k);
    f->tear = jq_face_lerp(f->tear, to->tear, k);
    f->blush = jq_face_lerp(f->blush, to->blush, k);
}

static inline int jq_face_round(float v) { return (int)(v < 0 ? v - 0.5f : v + 0.5f); }

/* Cor 0xRRGGBB da celula (x,y), ou -1 se o rosto nao pinta ali.
 * blink: 0..1 fecha o olho por cima do humor; t: segundos (lagrima). */
static inline long jq_face_cell(const jq_face_t *f, float blink, float t, int x, int y) {
    const long EYE = 0x28161A, WHITE = 0xFFFFFF, INK = 0x4A2A22;
    float open = f->open * (1.0f - blink);
    for (int side = 0; side < 2; side++) {
        int cx = side ? 31 : 15, dx = x - cx, ax = dx < 0 ? -dx : dx;
        int inner = side ? -dx : dx; /* >0 = lado do nariz */
        if (ax <= 2) {
            if (f->brow < -0.3f || f->brow > 0.3f) {
                int by = 13 + jq_face_round(-f->brow * inner * 0.6f);
                if (y == by) return INK;
            }
            if (f->happy > 0.5f) {
                if (y == 16 + (ax == 2 ? 2 : ax == 1 ? 0 : 0) && ax < 2) return EYE;
                if (ax == 2 && (y == 17 || y == 18)) return EYE;
            } else if (open < 0.2f) {
                if (y == (ax == 2 ? 18 : 19)) return EYE;
            } else {
                int h = jq_face_round(6 * open);
                if (h < 2) h = 2;
                int top = 21 - h; /* a palpebra desce, a base fica */
                if (y >= top && y < 21) {
                    if (ax == 2 && (y == top || y == 20)) return -1; /* cantos */
                    if (h >= 4 && y <= top + 1 && dx <= -1 && !(y == top && dx == -2)) return WHITE;
                    if (y == top + 1 && dx == -2) return WHITE;
                    if (h >= 5 && y == 19 && dx == 1) return WHITE;
                    return EYE;
                }
            }
        }
        if (f->tear > 0.5f && dx == (side ? 2 : -2)) {
            int drop = 21 + (int)(t * 7.0f + side * 3) % 7;
            if (y >= drop && y < drop + 2) return 0x74C4FC;
        }
        if (f->blush > 0.5f && y >= 22 && y <= 23 && (side ? x >= 33 && x <= 36 : x >= 10 && x <= 13))
            return 0xFF8E88;
    }
    if (x >= 22 && x <= 24 && y >= 21 && y <= 22) return INK; /* focinho */
    if (x == 23 && y == 23) return INK;
    int mx = x - 23, amx = mx < 0 ? -mx : mx, depth = jq_face_round(f->mouth * 5);
    if (depth >= 1) {
        int half = depth >= 3 ? 2 : 1;
        if (amx <= half && y >= 24 && y <= 24 + depth) {
            if (y == 24 || y == 24 + depth) return amx < half ? INK : -1;
            if (amx == half) return INK;
            return y >= 24 + depth - 2 ? 0xF88496 : 0x963A40;
        }
    } else if (amx <= 2) {
        int bend = jq_face_round(f->curve);
        if (y == 25 + (amx == 2 ? -bend : 0)) return INK;
    }
    return -1;
}
