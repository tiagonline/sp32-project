/* Fidgets em branco sobre preto AMOLED, na resolucao real (466).
 * A cada quadro monta uma lista de formas a partir do estado da fisica
 * (fidget.h) e pinta com borda suave. Coordenadas logicas 233x233. */
#pragma once
#include <math.h>
#include <string.h>
#include "fidget.h"
#include "jq_ui.h"

typedef enum { FGP_DISC, FGP_RING, FGP_SEG, FGP_BOX, FGP_BOXLINE } fgp_type_t;
typedef struct {
    uint8_t type, erase, alpha;     /* alpha 0..255; erase recorta em preto */
    float x, y, a, b, r, w;         /* centro; a,b = meia-caixa ou ponta 2 */
    short x0, y0, x1, y1;           /* caixa envolvente */
} fgp_t;

#define FGP_MAX 900
#define FGD_SOFT 28                  /* pontos do contorno mole (Apertar) */
typedef struct {
    fgp_t p[FGP_MAX];
    int n;
    /* molas: corpo mole, orelhas e puxador */
    float soft[FGD_SOFT], softv[FGD_SOFT];
    float ear[2], earv[2];
    float tab, tabv, last_zip;
    float spin_acc;
    int was_touching;
} jq_fgd_t;

static inline void fgd_add(jq_fgd_t *s, fgp_type_t t, float x, float y, float a, float b,
                           float r, float w, float alpha, int erase) {
    if (s->n >= FGP_MAX || alpha <= 0.02f) return;
    fgp_t *p = &s->p[s->n++];
    p->type = (uint8_t)t; p->erase = (uint8_t)erase;
    p->alpha = (uint8_t)(alpha >= 1 ? 255 : alpha * 255);
    p->x = x; p->y = y; p->a = a; p->b = b; p->r = r; p->w = w;
    float x0, y0, x1, y1;
    if (t == FGP_SEG) {
        x0 = ui_min(x, a) - w; x1 = ui_max(x, a) + w;
        y0 = ui_min(y, b) - w; y1 = ui_max(y, b) + w;
    } else {
        float hw = t == FGP_DISC ? r : t == FGP_RING ? r + w : a + w;
        float hh = t == FGP_DISC ? r : t == FGP_RING ? r + w : b + w;
        x0 = x - hw; x1 = x + hw; y0 = y - hh; y1 = y + hh;
    }
    p->x0 = (short)(x0 - 1); p->y0 = (short)(y0 - 1);
    p->x1 = (short)(x1 + 2); p->y1 = (short)(y1 + 2);
}
static inline void fgd_disc(jq_fgd_t *s, float x, float y, float r, float al) {
    fgd_add(s, FGP_DISC, x, y, 0, 0, r, 0, al, 0);
}
static inline void fgd_hole(jq_fgd_t *s, float x, float y, float r) {
    fgd_add(s, FGP_DISC, x, y, 0, 0, r, 0, 1, 1);
}
static inline void fgd_ring(jq_fgd_t *s, float x, float y, float r, float w, float al) {
    fgd_add(s, FGP_RING, x, y, 0, 0, r, w, al, 0);
}
static inline void fgd_seg(jq_fgd_t *s, float x, float y, float bx, float by, float w, float al) {
    fgd_add(s, FGP_SEG, x, y, bx, by, 0, w, al, 0);
}
static inline void fgd_arc(jq_fgd_t *s, float cx, float cy, float r, float a0, float a1,
                           float w, float al) {
    int n = (int)(fabsf(a1 - a0) * r / 7.0f) + 1;
    float px = cx + cosf(a0) * r, py = cy + sinf(a0) * r;
    for (int i = 1; i <= n; i++) {
        float a = a0 + (a1 - a0) * i / n, qx = cx + cosf(a) * r, qy = cy + sinf(a) * r;
        fgd_seg(s, px, py, qx, qy, w, al);
        px = qx; py = qy;
    }
}

/* Mola amortecida: aproxima *x de alvo. */
static inline void fgd_spring(float *x, float *v, float alvo, float k, float c, float dt) {
    *v += ((alvo - *x) * k - *v * c) * dt;
    *x += *v * dt;
}

/* ---------- cenas ---------- */
static inline void fgd_bubbles(jq_fgd_t *s, const jq_fidgets_t *f, uint32_t now) {
    for (int i = 0; i < f->bubble.count; i++) {
        const jq_bubble_t *b = &f->bubble.bubbles[i];
        float x = b->x, y = b->y, r = JQ_BUBBLE_R - 1.5f;
        uint32_t age = now - b->since_ms;
        if (b->state == 1) {
            fgd_ring(s, x, y, r * 0.62f, 0.5f, 0.35f);      /* murcha */
            fgd_arc(s, x, y, r * 0.35f, 0.4f, 2.0f, 0.5f, 0.45f);
            if (age < JQ_BUBBLE_POP_FX_MS) {
                float k = (float)age / JQ_BUBBLE_POP_FX_MS;
                fgd_ring(s, x, y, r + 9 * k, 1.2f * (1 - k), 1 - k);
                for (int j = 0; j < 7; j++) {
                    float a = j * 0.898f + i, d = r * 0.6f + 20 * k;
                    fgd_disc(s, x + cosf(a) * d, y + sinf(a) * d + 14 * k * k,
                             1.6f * (1 - k), 1 - k);
                }
            }
            continue;
        }
        if (b->state == 2 && age < JQ_BUBBLE_INFLATE_MS) {
            float k = (float)age / JQ_BUBBLE_INFLATE_MS;    /* volta elastica */
            r *= 1.0f - 0.4f * (1 - k) + 0.16f * sinf(k * 9.4f) * (1 - k);
        }
        fgd_ring(s, x, y, r, 0.8f, 1.0f);
        fgd_disc(s, x, y, r - 0.8f, 0.07f);
        fgd_arc(s, x, y, r * 0.68f, 3.55f, 4.55f, 1.2f, 0.95f);  /* reflexo */
        fgd_disc(s, x - r * 0.26f, y - r * 0.64f, 1.1f, 0.9f);
        fgd_arc(s, x, y, r * 0.72f, 0.5f, 1.2f, 0.5f, 0.35f);
    }
}

static inline void fgd_freebubbles(jq_fgd_t *s, const jq_fidgets_t *f, uint32_t now, float t) {
    for (int i = 0; i < JQ_FREEBUBBLE_MAX; i++) {
        const jq_freebubble_t *b = &f->freebubbles.bubbles[i];
        if (b->r <= 0) continue;
        if (b->state == 1) {
            float k = ui_min(1, (float)(now - b->since_ms) / JQ_FREEBUBBLE_POP_MS);
            fgd_ring(s, b->x, b->y, b->r + 12 * k, 0.9f * (1 - k), 1 - k);
            for (int j = 0; j < 8; j++) {
                float a = j * 0.785f, d = b->r + 16 * k;
                fgd_disc(s, b->x + cosf(a) * d, b->y + sinf(a) * d + 10 * k * k,
                         1.5f * (1 - k), 1 - k);
            }
            continue;
        }
        /* a pelicula ondula: contorno com 20 lados que respira */
        float fase = b->wobble_phase + t * 3.0f, px = 0, py = 0;
        for (int j = 0; j <= 20; j++) {
            float a = j * 0.31416f, r = b->r * (1 + 0.045f * sinf(2 * a + fase));
            float qx = b->x + cosf(a) * r, qy = b->y + sinf(a) * r;
            if (j) fgd_seg(s, px, py, qx, qy, 0.65f, 0.95f);
            px = qx; py = qy;
        }
        fgd_arc(s, b->x, b->y, b->r * 0.70f, 3.5f, 4.5f, 1.0f, 0.9f);
        fgd_disc(s, b->x + b->r * 0.34f, b->y + b->r * 0.55f, 0.9f, 0.7f);
    }
}

static inline void fgd_spinner(jq_fgd_t *s, const jq_fidgets_t *f) {
    float a = f->spinner.angle, v = f->spinner.vel, cx = JQ_SPINNER_CX, cy = JQ_SPINNER_CY;
    float rapido = ui_max(0, ui_min(1, (fabsf(v) - 4.0f) / 26.0f));
    if (rapido > 0) { /* rastro de movimento */
        float len = 0.5f + 1.3f * rapido, dir = v > 0 ? -1.0f : 1.0f;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                fgd_arc(s, cx, cy, 52 + 16 * j, a + i * 2.0944f,
                        a + i * 2.0944f + dir * len, 0.7f, (0.45f - 0.1f * j) * rapido);
    }
    for (int i = 0; i < 3; i++) {
        float la = a + i * 2.0944f, x = cx + cosf(la) * 68, y = cy + sinf(la) * 68;
        fgd_seg(s, cx, cy, x, y, 17, 1);
        fgd_disc(s, x, y, 31, 1);
    }
    fgd_disc(s, cx, cy, 38, 1);
    for (int i = 0; i < 3; i++) { /* rolamentos */
        float la = a + i * 2.0944f, x = cx + cosf(la) * 68, y = cy + sinf(la) * 68;
        fgd_hole(s, x, y, 22);
        fgd_ring(s, x, y, 18.5f, 0.7f, 1);
        fgd_ring(s, x, y, 9.5f, 1.6f, 1);
        for (int b = 0; b < 8; b++) {
            float ba = a * 1.6f + b * 0.7854f;
            fgd_disc(s, x + cosf(ba) * 14, y + sinf(ba) * 14, 3.1f, 1);
        }
    }
    fgd_hole(s, cx, cy, 25);
    fgd_disc(s, cx, cy, 21, 1);
    fgd_hole(s, cx, cy, 7);
    for (int b = 0; b < 3; b++) {
        float ba = a + b * 2.0944f + 1.047f;
        fgd_hole(s, cx + cosf(ba) * 14, cy + sinf(ba) * 14, 2.2f);
    }
    fgd_disc(s, cx, cy, 3, 1);
}

static inline void fgd_guitar(jq_fgd_t *s, const jq_fidgets_t *f) {
    fgd_ring(s, 116, 116, 106, 1.2f, 1);
    fgd_ring(s, 116, 116, 99, 0.5f, 0.5f);
    fgd_ring(s, 116, 116, 38, 1.0f, 0.7f);       /* boca */
    for (int k = 0; k < 24; k++) {
        float a = k * 0.2618f;
        fgd_disc(s, 116 + cosf(a) * 43, 116 + sinf(a) * 43, 1.0f, 0.55f);
    }
    fgd_seg(s, 46, JQ_STRING_Y0 + 4, 186, JQ_STRING_Y0 + 4, 2.2f, 1);   /* pestana */
    fgd_seg(s, 46, JQ_STRING_Y1 - 4, 186, JQ_STRING_Y1 - 4, 3.2f, 1);   /* cavalete */
    for (int i = 0; i < JQ_STRING_COUNT; i++) {
        float x = JQ_STRING_X0 + i * JQ_STRING_DX, w = 1.35f - i * 0.16f;
        float amp = f->guitar.strings[i].amp;
        float px = x, py = JQ_STRING_Y0;
        for (int y = JQ_STRING_Y0 + 8; y <= JQ_STRING_Y1; y += 8) {
            float qx = x + jq_string_offset(f, i, y);
            fgd_seg(s, px, py, qx, y, w, 1);
            if (amp > 0.3f) { /* leque da vibracao */
                float t = (float)(y - JQ_STRING_Y0) / (JQ_STRING_Y1 - JQ_STRING_Y0);
                float e = amp * sinf(3.14159f * t);
                fgd_disc(s, x - e, y, 0.8f, 0.45f);
                fgd_disc(s, x + e, y, 0.8f, 0.45f);
            }
            px = qx; py = y;
        }
        fgd_disc(s, x, JQ_STRING_Y1 - 4, 3.0f, 1);
    }
}

static inline void fgd_ratchet(jq_fgd_t *s, const jq_fidgets_t *f) {
    float a = f->ratchet.angle, lift = f->ratchet.pawl_lift;
    float cx = JQ_RATCHET_CX, cy = JQ_RATCHET_CY, passo = 6.2831853f / JQ_RATCHET_TEETH;
    for (int i = 0; i < JQ_RATCHET_TEETH; i++) {
        float a0 = a + i * passo, a1 = a0 + passo * 0.82f, a2 = a0 + passo;
        float x0 = cx + cosf(a0) * 92, y0 = cy + sinf(a0) * 92;
        float x1 = cx + cosf(a1) * 106, y1 = cy + sinf(a1) * 106;
        fgd_seg(s, x0, y0, x1, y1, 1.4f, 1);
        fgd_seg(s, x1, y1, cx + cosf(a2) * 92, cy + sinf(a2) * 92, 1.4f, 1);
    }
    fgd_ring(s, cx, cy, 82, 0.8f, 0.8f);
    for (int i = 0; i < 6; i++) { /* raios e alivios */
        float r = a + i * 1.0472f;
        fgd_seg(s, cx + cosf(r) * 22, cy + sinf(r) * 22, cx + cosf(r) * 74,
                cy + sinf(r) * 74, 3.2f, 1);
        fgd_ring(s, cx + cosf(r + 0.524f) * 52, cy + sinf(r + 0.524f) * 52, 12, 0.6f, 0.55f);
    }
    fgd_disc(s, cx, cy, 22, 1);
    fgd_hole(s, cx, cy, 12);
    fgd_ring(s, cx, cy, 5, 1.2f, 1);
    float pvx = 196, pvy = 44, tx = 156 - lift * 3, ty = 18 - lift * 7;
    fgd_seg(s, pvx, pvy, (pvx + tx) / 2, (pvy + ty) / 2 - 2, 5.5f, 1);
    fgd_seg(s, (pvx + tx) / 2, (pvy + ty) / 2 - 2, tx, ty, 3.2f, 1);
    fgd_disc(s, pvx, pvy, 9, 1);
    fgd_hole(s, pvx, pvy, 3.5f);
    float mx = 181 - lift * 2, my = 56 - lift * 3;       /* mola da lingueta */
    float px = 196, py = 66;
    for (int i = 1; i <= 8; i++) {
        float k = i / 8.0f, z = (i & 1) ? 4.0f : -4.0f;
        float qx = 196 + (mx - 196) * k + z * 0.6f, qy = 66 + (my - 66) * k + z * 0.6f;
        fgd_seg(s, px, py, qx, qy, 0.7f, 0.8f);
        px = qx; py = qy;
    }
}

static inline void fgd_ball(jq_fgd_t *s, const jq_fidgets_t *f, uint32_t now) {
    const jq_ball_fidget_t *b = &f->ball;
    fgd_ring(s, JQ_BALL_CX, JQ_BALL_CY, JQ_BALL_ARENA_R + 0.5f, 0.6f, 0.45f);
    for (int i = 1; i < JQ_BALL_TRAIL; i++) { /* mais antigo primeiro */
        int k = (b->trail_head + i) % JQ_BALL_TRAIL;
        float q = (float)i / JQ_BALL_TRAIL;
        fgd_disc(s, b->trail_x[k], b->trail_y[k], JQ_BALL_R * (0.25f + 0.55f * q), 0.22f * q);
    }
    uint32_t age = now - b->last_bounce_ms;
    if (b->bounce_total > 0 && age < 420) {
        float k = age / 420.0f;
        float a = atan2f(b->impact_ny, b->impact_nx), span = 0.25f + 0.6f * k;
        for (int i = 0; i < 2; i++)
            fgd_arc(s, JQ_BALL_CX, JQ_BALL_CY, JQ_BALL_ARENA_R - 3 - i * 7, a - span, a + span,
                    1.4f * (1 - k), (1 - k) * b->last_impact);
    }
    fgd_disc(s, b->x, b->y, JQ_BALL_R, 1);
    fgd_hole(s, b->x + 2.5f, b->y + 3, JQ_BALL_R * 0.55f);
    fgd_disc(s, b->x + 1.8f, b->y + 2.2f, JQ_BALL_R * 0.58f, 0.78f);
    fgd_disc(s, b->x - 5, b->y - 5, 3.2f, 1);
}

static inline void fgd_maze(jq_fgd_t *s, const jq_fidgets_t *f, uint32_t now, float t) {
    const jq_maze_fidget_t *m = &f->maze;
    for (int i = 0; i < JQ_MAZE_RINGS; i++) {
        float r = jq_maze_ring_r[i], g = jq_maze_gap_half(i);
        if (g <= 0) { fgd_ring(s, JQ_MAZE_CX, JQ_MAZE_CY, r, 1.1f, 1); continue; }
        float a0 = m->gap_angle[i] + g, a1 = m->gap_angle[i] + 6.2831853f - g;
        fgd_arc(s, JQ_MAZE_CX, JQ_MAZE_CY, r, a0, a1, 1.1f, 1);
        fgd_disc(s, JQ_MAZE_CX + cosf(a0) * r, JQ_MAZE_CY + sinf(a0) * r, 2.2f, 1);
        fgd_disc(s, JQ_MAZE_CX + cosf(a1) * r, JQ_MAZE_CY + sinf(a1) * r, 2.2f, 1);
    }
    float p = 0.5f + 0.5f * sinf(t * 3.0f);
    fgd_ring(s, JQ_MAZE_CX, JQ_MAZE_CY, 7 + 2 * p, 0.7f, 0.9f);
    fgd_disc(s, JQ_MAZE_CX, JQ_MAZE_CY, 2.4f, 1);
    float vx = m->vx, vy = m->vy, sp = sqrtf(vx * vx + vy * vy);
    if (sp > 25) fgd_seg(s, m->x, m->y, m->x - vx * 0.06f, m->y - vy * 0.06f, 3.5f, 0.3f);
    fgd_disc(s, m->x, m->y, JQ_MAZE_BALL_R, 1);
    fgd_hole(s, m->x - 1.7f, m->y - 1.9f, 1.3f);
    if (m->celebrating) {
        float k = (float)(now - m->won_ms) / JQ_MAZE_CELEBRATE_MS;
        for (int i = 0; i < 3; i++) {
            float r = 10 + k * 100 - i * 18;
            if (r > 4) fgd_ring(s, JQ_MAZE_CX, JQ_MAZE_CY, r, 1.2f, (1 - k) * 0.8f);
        }
    }
}

static inline void fgd_zipper(jq_fgd_t *s, const jq_fidgets_t *f, float dt) {
    float cy = jq_zipper_cursor_y(f) + 14, cx = JQ_ZIPPER_CX;
    for (int i = 0; i < 29; i++) {
        float y = 30 + i * 6.0f;
        float abre = y < cy - 8 ? ui_min(52, (cy - 8 - y) * 0.55f) : 0;
        int lado = i & 1 ? 1 : -1;
        for (int l = -1; l <= 1; l += 2) {
            float x = cx + l * abre;
            if (abre > 2) { /* fita aberta */
                float yn = y + 6, ab2 = yn < cy - 8 ? ui_min(52, (cy - 8 - yn) * 0.55f) : 0;
                fgd_seg(s, x + l * 10, y, cx + l * (ab2 + 10), yn, 0.8f, 0.55f);
                if (lado != l) continue;
                fgd_add(s, FGP_BOX, x + l * 4, y, 6, 2.1f, 1.8f, 0, 1, 0);
            } else {
                fgd_seg(s, cx + l * 10, y, cx + l * 10, y + 6, 0.8f, 0.55f);
                if (lado != l) continue;
                fgd_add(s, FGP_BOX, cx + l * 2.5f, y, 6.5f, 2.1f, 1.8f, 0, 1, 0);
            }
        }
    }
    /* puxador balanca como um pendulo quando o cursor anda */
    float vel = dt > 0 ? (cy - s->last_zip) / dt : 0;
    s->last_zip = cy;
    s->tabv += ui_max(-6, ui_min(6, vel * 0.02f));
    fgd_spring(&s->tab, &s->tabv, 0, 90, 4.5f, dt);
    fgd_add(s, FGP_BOX, cx, cy, 15, 11, 6, 0, 1, 0);
    fgd_hole(s, cx, cy, 4.5f);
    float a = ui_max(-0.7f, ui_min(0.7f, s->tab));
    float ex = cx + sinf(a) * 24, ey = cy + 6 + cosf(a) * 24;
    fgd_seg(s, cx, cy + 6, ex, ey, 3.2f, 1);
    fgd_ring(s, ex + sinf(a) * 7, ey + cosf(a) * 7, 8, 2.2f, 1);
}

static inline void fgd_newton(jq_fgd_t *s, const jq_fidgets_t *f, uint32_t now) {
    fgd_seg(s, 46, JQ_NEWTON_PIVOT_Y + 14, 186, JQ_NEWTON_PIVOT_Y + 14, 2.6f, 1);
    for (int i = 0; i < JQ_NEWTON_BALLS; i++) {
        float x, y, pv = JQ_NEWTON_X0 + i * JQ_NEWTON_DX;
        jq_newton_ball_pos(f, i, &x, &y);
        fgd_seg(s, pv - 6, JQ_NEWTON_PIVOT_Y + 14, x, y, 0.55f, 0.7f);
        fgd_seg(s, pv + 6, JQ_NEWTON_PIVOT_Y + 14, x, y, 0.55f, 0.7f);
        fgd_disc(s, x, y, JQ_NEWTON_R - 0.3f, 1);
        fgd_hole(s, x + 2, y + 2.5f, JQ_NEWTON_R * 0.6f);
        fgd_disc(s, x + 1.4f, y + 1.8f, JQ_NEWTON_R * 0.63f, 0.7f);
        fgd_disc(s, x - 4.5f, y - 4.5f, 2.8f, 1);
        float sombra = JQ_NEWTON_PIVOT_Y + JQ_NEWTON_LEN + 30;
        fgd_seg(s, x - 8, sombra, x + 8, sombra, 1.3f, 0.25f);
    }
    uint32_t age = now - f->newton.last_tec_ms;
    if (f->newton.tec_total > 0 && age < 220) {
        float k = age / 220.0f, y = JQ_NEWTON_PIVOT_Y + JQ_NEWTON_LEN;
        float x = JQ_NEWTON_X0 + (f->newton.theta[0] < -0.02f ? 13 : 4 * JQ_NEWTON_DX - 13);
        for (int j = 0; j < 4; j++) {
            float a = -2.36f + j * 1.57f, r0 = 9 + 10 * k;
            fgd_seg(s, x + cosf(a) * r0, y + sinf(a) * r0, x + cosf(a) * (r0 + 6),
                    y + sinf(a) * (r0 + 6), 1.0f, (1 - k) * f->newton.last_impact);
        }
    }
}

static inline void fgd_dino(jq_fgd_t *s, const jq_fidgets_t *f, float t) {
    const jq_dino_fidget_t *d = &f->dino;
    for (int i = 0; i < 46; i++) { /* estrelas que piscam */
        unsigned h = (unsigned)(i + 3) * 2654435761u;
        float x = (h >> 8) % 233, y = (h >> 18) % 130;
        fgd_disc(s, x, y, 0.5f + (h & 3) * 0.22f, 0.35f + 0.55f * fabsf(sinf(t * 1.3f + i)));
    }
    float cx = JQ_DINO_CX, cy = JQ_DINO_CY;
    fgd_ring(s, cx, cy, JQ_DINO_R, 1.2f, 1);
    fgd_disc(s, cx, cy, JQ_DINO_R - 1, 0.08f);
    for (int i = 0; i < JQ_DINO_TICKS; i++) {
        float a = d->angle + i * 6.2831853f / JQ_DINO_TICKS, r0 = JQ_DINO_R - (i % 3 ? 6 : 11);
        fgd_seg(s, cx + cosf(a) * r0, cy + sinf(a) * r0, cx + cosf(a) * (JQ_DINO_R - 3),
                cy + sinf(a) * (JQ_DINO_R - 3), 0.9f, 0.9f);
    }
    for (int i = 0; i < 3; i++) { /* crateras rodando junto */
        float a = d->angle + 1.3f + i * 2.2f, r = 18 + i * 8;
        fgd_ring(s, cx + cosf(a) * r, cy + sinf(a) * r, 5 + i * 2, 0.6f, 0.6f);
    }
    /* dinossauro articulado: pernas, cauda e cabeca no ritmo do passo */
    float p = d->walk_phase * 2.2f, bob = fabsf(sinf(p)) * 2.2f;
    float bx = cx - 2, by = cy - JQ_DINO_R - 20 - bob;
    fgd_seg(s, bx - 6, by + 3, bx + 5, by - 1, 7.5f, 1);                     /* tronco */
    fgd_seg(s, bx - 8, by + 2, bx - 19, by - 2 + sinf(p) * 3, 3.6f, 1);      /* cauda */
    fgd_seg(s, bx - 19, by - 2 + sinf(p) * 3, bx - 27, by - 7 + sinf(p - 1) * 4, 1.8f, 1);
    fgd_seg(s, bx + 6, by - 3, bx + 10, by - 13, 4.2f, 1);                   /* pescoco */
    fgd_add(s, FGP_BOX, bx + 15, by - 17 + sinf(p) * 0.8f, 9, 6, 3.5f, 0, 1, 0);
    fgd_hole(s, bx + 14, by - 19, 1.5f);
    fgd_add(s, FGP_BOX, bx + 20, by - 13.5f, 5, 0.6f, 0.5f, 0, 1, 1);        /* boca */
    fgd_seg(s, bx + 7, by + 1, bx + 13, by + 4 + sinf(p) * 1.5f, 1.4f, 1);   /* bracinho */
    for (int l = 0; l < 2; l++) {
        float fase = p + l * 3.14159f;
        float jx = bx - 4 + l * 7 + cosf(fase) * 3, jy = by + 12 - ui_max(0, sinf(fase)) * 2;
        float px = bx - 4 + l * 7 + cosf(fase) * 7;
        float py = cy - JQ_DINO_R - 1 - ui_max(0, sinf(fase)) * 6;
        fgd_seg(s, bx - 3 + l * 6, by + 6, jx, jy, 3.0f, 1);
        fgd_seg(s, jx, jy, px, py, 2.0f, 1);
        fgd_seg(s, px, py, px + 4, py, 1.6f, 1);
    }
}

/* Juquinha em traco: cabeca de gelatina (molas radiais) e orelhas soltas. */
static inline void fgd_squeeze(jq_fgd_t *s, const jq_fidgets_t *f, float t, float dt) {
    const jq_squeeze_fidget_t *q = &f->squeeze;
    float dedo = 0, forca = 0;
    if (q->touching) {
        dedo = atan2f((float)q->last_y - 122, (float)q->last_x - 116);
        forca = 8 + 26 * q->amount;
    }
    for (int passo = 0; passo < 2; passo++) {
        float h = dt * 0.5f;
        for (int i = 0; i < FGD_SOFT; i++) {
            float a = i * 6.2831853f / FGD_SOFT, alvo = 0;
            if (forca > 0) {
                float c = cosf(a - dedo);
                alvo = c > 0.55f ? -forca * (c - 0.55f) / 0.45f : forca * 0.16f;
            }
            float viz = (s->soft[(i + 1) % FGD_SOFT] + s->soft[(i + FGD_SOFT - 1) % FGD_SOFT]) / 2;
            s->softv[i] += ((alvo - s->soft[i]) * 190 + (viz - s->soft[i]) * 260
                            - s->softv[i] * 7.5f) * h;
        }
        for (int i = 0; i < FGD_SOFT; i++) {
            s->soft[i] += s->softv[i] * h;
            s->soft[i] = ui_max(-34, ui_min(20, s->soft[i]));
        }
    }
    float px = 0, py = 0, x0 = 0, y0 = 0, dx = 0, dy = 0;
    for (int i = 0; i < FGD_SOFT; i++) {
        dx += s->soft[i] * cosf(i * 6.2831853f / FGD_SOFT);
        dy += s->soft[i] * sinf(i * 6.2831853f / FGD_SOFT);
    }
    dx *= -0.05f; dy *= -0.05f; /* a cara foge um pouco do dedo */
    for (int i = 0; i <= FGD_SOFT; i++) {
        float a = i * 6.2831853f / FGD_SOFT, d = s->soft[i % FGD_SOFT];
        float x = 116 + cosf(a) * (76 + d), y = 122 + sinf(a) * (66 + d);
        if (i == 0) { x0 = x; y0 = y; } else fgd_seg(s, px, py, x, y, 2.4f, 1);
        px = x; py = y;
    }
    (void)x0; (void)y0;
    for (int e = 0; e < 2; e++) {
        float l = e ? 1.0f : -1.0f;
        float raiz = s->soft[e ? FGD_SOFT - 4 : FGD_SOFT / 2 + 4];
        float bx = 116 + l * (56 + raiz * 0.4f) + dx, by = 74 + dy - raiz * 0.3f;
        float alvo = q->mood == JQ_SQ_ANGRY ? 0.9f : q->mood == JQ_SQ_HAPPY ? 0.85f : 0.55f;
        s->earv[e] += -raiz * 0.02f;
        fgd_spring(&s->ear[e], &s->earv[e], alvo, 70, 4.0f, dt);
        float a = s->ear[e];
        float mx = bx + l * sinf(a) * 30, my = by + cosf(a) * 30;
        float fx = bx + l * sinf(a * 0.7f) * 58, fy = by + cosf(a * 0.7f) * 56;
        fgd_add(s, FGP_SEG, bx, by, mx, my, 0, 18, 1, 0);
        fgd_add(s, FGP_SEG, mx, my, fx, fy, 0, 16, 1, 0);
        fgd_add(s, FGP_SEG, bx, by, mx, my, 0, 13.5f, 1, 1);
        fgd_add(s, FGP_SEG, mx, my, fx, fy, 0, 11.5f, 1, 1);
    }
    float fx = 116 + dx, fy = 116 + dy;
    int pisca = fmodf(t, 3.6f) < 0.14f;
    for (int e = -1; e <= 1; e += 2) {
        float x = fx + e * 27, y = fy - 8;
        if (q->mood == JQ_SQ_HAPPY) fgd_arc(s, x, y + 5, 11, 3.5f, 5.9f, 2.6f, 1);
        else if (q->mood == JQ_SQ_SQUEEZED) {       /* > < */
            fgd_seg(s, x + e * 9, y - 7, x - e * 7, y, 2.6f, 1);
            fgd_seg(s, x - e * 7, y, x + e * 9, y + 7, 2.6f, 1);
        } else if (pisca) fgd_seg(s, x - 9, y, x + 9, y, 2.4f, 1);
        else {
            fgd_disc(s, x, y, 11, 1);
            fgd_hole(s, x - 3.5f, y - 4, 3.6f);
            fgd_hole(s, x + 3.5f, y + 4, 1.8f);
        }
        if (q->mood == JQ_SQ_ANGRY) fgd_seg(s, x + e * 13, y - 22, x - e * 11, y - 13, 2.8f, 1);
    }
    fgd_add(s, FGP_BOX, fx, fy + 16, 11, 7.5f, 7.5f, 0, 1, 0);       /* focinho */
    fgd_hole(s, fx - 3.5f, fy + 13, 2.0f);
    float my = fy + 33;
    if (q->mood == JQ_SQ_ANGRY) {
        for (int i = 0; i < 4; i++)
            fgd_seg(s, fx - 18 + i * 9, my + (i & 1 ? -4 : 3), fx - 9 + i * 9,
                    my + (i & 1 ? 3 : -4), 2.2f, 1);
    } else if (q->mood == JQ_SQ_HAPPY) {
        fgd_arc(s, fx, my - 7, 17, 0.45f, 2.69f, 2.6f, 1);
        fgd_add(s, FGP_BOX, fx, my + 13, 7, 8, 7, 0, 1, 0);
    } else if (q->mood == JQ_SQ_SQUEEZED) {
        fgd_ring(s, fx, my, 6, 2.0f, 1);
    } else {
        fgd_arc(s, fx - 8, my - 5, 8, 0.3f, 2.84f, 2.2f, 1);
        fgd_arc(s, fx + 8, my - 5, 8, 0.3f, 2.84f, 2.2f, 1);
    }
}

/* Monta o quadro. pagina: 0 bolha, 1 apertar, 2 spinner, 3 violao, 4 catraca,
 * 5 bolinha, 6 labirinto, 7 ziper, 8 newton, 9 bolhas livres, 10 dino.
 * Devolve eventos novos (som/vibracao) criados pelo movimento articulado. */
static inline int jq_fgd_build(jq_fgd_t *s, int pagina, const jq_fidgets_t *f,
                               uint32_t now, float t, float dt) {
    int ev = 0;
    if (dt > 0.05f) dt = 0.05f;
    s->n = 0;
    switch (pagina) {
    case 0: fgd_bubbles(s, f, now); break;
    case 1:
        fgd_squeeze(s, f, t, dt);
        if (s->was_touching && !f->squeeze.touching) ev |= JQ_FG_BOUNCE; /* boing */
        s->was_touching = f->squeeze.touching;
        break;
    case 2:
        fgd_spinner(s, f);
        s->spin_acc += fabsf(f->spinner.vel) * dt;
        if (s->spin_acc > 2.0944f) { /* um tec a cada terco de volta */
            s->spin_acc = fmodf(s->spin_acc, 2.0944f);
            ev |= JQ_FG_TEC;
        }
        break;
    case 3: fgd_guitar(s, f); break;
    case 4: fgd_ratchet(s, f); break;
    case 5: fgd_ball(s, f, now); break;
    case 6: fgd_maze(s, f, now, t); break;
    case 7: fgd_zipper(s, f, dt); break;
    case 8: fgd_newton(s, f, now); break;
    case 9: fgd_freebubbles(s, f, now, t); break;
    default: fgd_dino(s, f, t); break;
    }
    /* alca de voltar na borda esquerda */
    fgd_seg(s, 5, 104, 5, 128, 1.6f, 0.7f);
    return ev;
}

/* Cache de linha de quem chama: as 2 draw units do LVGL desenham
 * faixas em paralelo, entao nada de cache compartilhado no estado
 * (correcao na integracao, 30/12/2026). Um cache por faixa. */
typedef struct {
    short on[FGP_MAX];               /* formas que cruzam a linha atual */
    int on_n, row;
} jq_fgd_row_t;
static inline void jq_fgd_row_init(jq_fgd_row_t *c) { c->on_n = 0; c->row = -1; }

/* Brilho 0..1 no ponto (x,y). Chamar varrendo linha a linha. */
static inline float jq_fgd_sample(const jq_fgd_t *s, jq_fgd_row_t *c,
                                  float x, float y, int row) {
    if (row != c->row) {
        c->row = row;
        c->on_n = 0;
        for (int i = 0; i < s->n; i++)
            if (y >= s->p[i].y0 && y <= s->p[i].y1) c->on[c->on_n++] = (short)i;
    }
    float v = 0;
    for (int i = 0; i < c->on_n; i++) {
        const fgp_t *p = &s->p[c->on[i]];
        if (x < p->x0 || x > p->x1) continue;
        float d, dx = x - p->x, dy = y - p->y;
        switch (p->type) {
        case FGP_DISC: d = sqrtf(dx * dx + dy * dy) - p->r; break;
        case FGP_RING: d = fabsf(sqrtf(dx * dx + dy * dy) - p->r) - p->w; break;
        case FGP_SEG: d = ui_seg(x, y, p->x, p->y, p->a + 0.001f, p->b, p->w); break;
        case FGP_BOX: d = ui_box(dx, dy, p->a, p->b, p->r); break;
        default: d = fabsf(ui_box(dx, dy, p->a, p->b, p->r)) - p->w; break;
        }
        float c = ui_cov(d) * p->alpha / 255.0f;
        if (c <= 0) continue;
        if (p->erase) v *= 1 - c;
        else if (c > v) v = c;
    }
    return v;
}
