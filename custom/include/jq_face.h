/* Rosto 8-bit desenhado por codigo, com transicao suave entre humores.
 * Coordenadas na grade de arte 47x47 do corpo (1 celula = 3 px do sprite). */
#pragma once
#include <stdint.h>
#include "jq_status.h" /* jq_activity_t: cara por estado do agente */

typedef struct {
    float open;   /* olho aberto 0..1 */
    float happy;  /* olho "^^" 0..1 */
    float brow;   /* -1 bravo .. 0 sem .. +1 triste */
    float mouth;  /* boca aberta 0..1 */
    float curve;  /* -1 bico triste .. +1 sorriso */
    float tear;   /* lagrima 0..1 */
    float blush;  /* 0..1 */
    float gaze_x; /* olhar -1 esquerda .. +1 direita (brilho do olho) */
    float gaze_y; /* olhar -1 pra cima .. +1 pra baixo */
} jq_face_t;

typedef enum { JQF_NEUTRO, JQF_FELIZ, JQF_OUVINDO, JQF_BRAVO, JQF_SARCASTICO,
               JQF_TRISTE, JQF_SONO, JQF_FOME, JQF_COUNT } jq_mood_face_t;

static inline jq_face_t jq_face_target(jq_mood_face_t m) {
    static const jq_face_t T[JQF_COUNT] = {
        /* open happy brow mouth curve tear blush gaze_x gaze_y */
        { 1.00f, 0, 0,  0.0f,  0.6f, 0, 0.7f, 0, 0 },  /* neutro */
        { 1.00f, 1, 0,  0.6f,  1.0f, 0, 1.0f, 0, 0 },  /* feliz */
        { 1.00f, 0, 0,  0.3f,  0.8f, 0, 1.0f, 0, 0 },  /* ouvindo */
        { 0.75f, 0, -1, 0.0f, -0.8f, 0, 0.2f, 0, 0 },  /* bravo */
        { 0.50f, 0, 0,  0.0f,  0.2f, 0, 0.3f, 0, 0 },  /* sarcastico */
        { 0.90f, 0, 1,  0.0f, -1.0f, 1, 0.5f, 0, 0 },  /* triste */
        { 0.00f, 0, 0,  0.2f,  0.0f, 0, 0.6f, 0, 0 },  /* sono */
        { 0.70f, 0, 1,  0.4f, -0.3f, 0, 0.3f, 0, 0 },  /* fome */
    };
    return T[m < JQF_COUNT ? m : JQF_NEUTRO];
}

/* Cara por estado do agente (28/12/2026, pedido do Ti). So os quatro
 * estados que o SDK expoe — nada de "buscando/lendo" inventado.
 * Ouvindo: olho arregalado atento, boca fechada (orelha em pe vem do
 * corpo). Pensando: olho semicerrado olhando pra cima/lado, boquinha
 * de concentracao. Falando: olho vivo, boca vem do lip-sync. Erro:
 * sobrancelha pra dentro e boca virada, puto/confuso sem ficar feio. */
static inline jq_face_t jq_face_for_activity(jq_activity_t a) {
    /* open happy brow mouth curve tear blush gaze_x gaze_y */
    switch (a) {
    case JQ_ACT_OUVINDO:  { jq_face_t f = { 1.00f,0,0,     0.0f, 0.3f,0,0.8f, 0.0f, 0.0f }; return f; }
    case JQ_ACT_PENSANDO: { jq_face_t f = { 0.62f,0,-0.45f,0.32f,0.0f,0,0.3f, 1.0f,-1.0f }; return f; }
    case JQ_ACT_FALANDO:  { jq_face_t f = { 1.00f,0,0,     0.6f, 0.9f,0,0.9f, 0.0f, 0.0f }; return f; }
    case JQ_ACT_ERRO:     { jq_face_t f = { 0.72f,0,-1.0f, 0.0f,-1.0f,0,0.0f,-0.6f, 0.4f }; return f; }
    default:              return jq_face_target(JQF_NEUTRO);
    }
}

/* Cara da tela de carregamento (28/12/2026, pedido do Ti): o Juca
 * vai ficando mais ativo conforme carrega — pouca carga sonolento
 * de olhos fechados, meio caminho acordando, perto de cheio olho
 * aberto animado e a 100% olho esbugalhado ativao (open > 1 =
 * olho mais alto que o normal no jq_face_cell). Interpolado entre
 * marcos, sem salto; sem leitura (-1) fica sonolento. */
static inline jq_face_t jq_face_for_charge(int pct) {
    static const struct { int pct; float open, happy, mouth, curve, blush; } K[] = {
        {   0, 0.00f, 0.00f, 0.15f, 0.00f, 0.60f },  /* apagado */
        {  15, 0.08f, 0.00f, 0.15f, 0.15f, 0.70f },  /* sonolento */
        {  40, 0.45f, 0.15f, 0.25f, 0.55f, 0.85f },  /* acordando */
        {  70, 0.95f, 0.35f, 0.40f, 0.90f, 1.00f },  /* acordado */
        {  90, 1.15f, 0.35f, 0.60f, 1.00f, 1.00f },  /* animado */
        { 100, 1.45f, 0.30f, 0.85f, 1.00f, 1.00f },  /* esbugalhado */
    };
    if (pct < 0) pct = 0;
    if (pct > 100) pct = 100;
    int i = 0;
    while (i < 4 && pct > K[i + 1].pct) i++;
    float k = (float)(pct - K[i].pct) / (float)(K[i + 1].pct - K[i].pct);
    jq_face_t f = { 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    f.open  = K[i].open  + (K[i + 1].open  - K[i].open)  * k;
    f.happy = K[i].happy + (K[i + 1].happy - K[i].happy) * k;
    f.mouth = K[i].mouth + (K[i + 1].mouth - K[i].mouth) * k;
    f.curve = K[i].curve + (K[i + 1].curve - K[i].curve) * k;
    f.blush = K[i].blush + (K[i + 1].blush - K[i].blush) * k;
    return f;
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
    f->gaze_x = jq_face_lerp(f->gaze_x, to->gaze_x, k);
    f->gaze_y = jq_face_lerp(f->gaze_y, to->gaze_y, k);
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
                    int gx = jq_face_round(f->gaze_x), gy = jq_face_round(f->gaze_y);
                    if (h >= 4 && y <= top + 1 + gy && y >= top + gy
                        && dx <= -1 + gx && dx >= -2 + gx
                        && !(y == top + gy && dx == -2 + gx)) return WHITE;
                    if (h >= 5 && y == 19 + gy && dx == 1 + gx) return WHITE;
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
