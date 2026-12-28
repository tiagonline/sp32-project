/* Fidgets V1 — ver include/fidget.h. */
#include "fidget.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>

#define JQ_PI 3.14159265f
static int spinner_tick(jq_fidgets_t *f, uint32_t dt_ms);
static void guitar_tick(jq_fidgets_t *f, uint32_t dt_ms);
static int ratchet_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms);
static int ball_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms);
static int maze_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms);
static void zipper_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms);
static int newton_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms);
static void freebubbles_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms);
static int dino_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms);
static uint32_t fg_rng(uint32_t *state);

void jq_swipe_back_reset(jq_swipe_back_t *s) {
    s->active = false; s->fired = false; s->x0 = s->y0 = 0; s->t0_ms = 0;
}
bool jq_swipe_back_touch(jq_swipe_back_t *s, jq_touch_phase_t ph,
                         int x, int y, uint32_t now_ms) {
    if (ph == JQ_TOUCH_DOWN) {
        s->active = x <= JQ_SWIPE_BACK_EDGE_X;
        s->fired = false; s->x0 = x; s->y0 = y; s->t0_ms = now_ms;
        return false;
    }
    if (!s->active || s->fired) {
        if (ph == JQ_TOUCH_UP) s->active = false;
        return false;
    }
    int dx = x - s->x0, dy = y - s->y0;
    if (dy < 0) dy = -dy;
    bool ok = dx >= JQ_SWIPE_BACK_MIN_DX && dy * 5 <= dx * 3
           && now_ms - s->t0_ms <= 1200;
    if (ph == JQ_TOUCH_UP) s->active = false;
    if (!ok) return false;
    s->fired = true;
    return true;
}

static int dist2(int x, int y, int cx, int cy) {
    int dx = x - cx, dy = y - cy;
    return dx * dx + dy * dy;
}

void jq_fidgets_init(jq_fidgets_t *f) {
    memset(f, 0, sizeof(*f));
    f->bubble.last_pop = -1;
    f->guitar.last_note = -1;
    f->spinner.angle = -JQ_PI / 2.0f; /* lobulo pra cima, igual mockup */
    f->ball.x = JQ_BALL_CX - 34.0f;   /* cai e rola pro fundo */
    f->ball.y = JQ_BALL_CY - 44.0f;
    f->ball.gy = JQ_BALL_GRAVITY;
    for (int i = 0; i < JQ_BALL_TRAIL; i++) {
        f->ball.trail_x[i] = f->ball.x; f->ball.trail_y[i] = f->ball.y;
    }
    jq_bubble_reset(f, 0, 0);
    jq_maze_reset(f, 0x4C414249u); /* "LABI": labirinto inicial fixo */
    f->face.expr = JQ_FACE_HAPPY;
    f->newton.dragging = -1;
    jq_newton_reset(f);
    f->freebubbles.rng = 0xB011A5u;
    for (int i = 0; i < JQ_FREEBUBBLE_MAX; i++) {
        jq_freebubble_t *b = &f->freebubbles.bubbles[i];
        uint32_t r1 = fg_rng(&f->freebubbles.rng);
        uint32_t r2 = fg_rng(&f->freebubbles.rng);
        b->r = 9.0f + (float)(r1 % 17);            /* 9..25 */
        b->x = 26.0f + (float)(r2 % 181);          /* 26..206 */
        b->y = 20.0f + (float)((r1 >> 8) % 210);   /* espalhadas */
        b->vy = 14.0f + (float)((r2 >> 8) % 16);   /* subida lenta */
        b->wobble_phase = (float)(r1 % 628) / 100.0f;
        b->state = 0; b->since_ms = 0;
    }
}

void jq_bubble_reset(jq_fidgets_t *f, int seed_popped, uint32_t now_ms) {
    jq_bubble_fidget_t *b = &f->bubble;
    b->count = 0; b->popped_total = 0; b->last_pop = -1; b->calm_mark = 0;
    /* Hexagonal preenchendo o circulo, igual ao mockup: linhas alternadas
     * deslocadas, bolhas cortadas na borda do circulo tambem entram. */
    const int step_x = 37, step_y = 32;
    int row = 0;
    for (int y = 14; y < JQ_FIDGET_W && b->count < JQ_BUBBLE_MAX; y += step_y, row++) {
        int off = (row % 2) ? step_x / 2 : 0;
        for (int x = 12 + off; x < JQ_FIDGET_W && b->count < JQ_BUBBLE_MAX; x += step_x) {
            /* so bolhas que aparecem no circulo inscrito */
            if (dist2(x, y, 116, 116) > 128 * 128) continue;
            jq_bubble_t *bb = &b->bubbles[b->count++];
            bb->x = (int16_t)x; bb->y = (int16_t)y;
            bb->state = 0; bb->since_ms = now_ms;
        }
    }
    if (seed_popped > 0) {
        /* padrao deterministico ~1/3 estouradas, centro recem-estourado */
        for (int i = 0; i < b->count; i++) {
            if ((i * 7 + 3) % 3 == 0) {
                b->bubbles[i].state = 1;
                b->bubbles[i].since_ms = now_ms - 1200;
            }
        }
        int best = -1, bd = 1 << 30;
        for (int i = 0; i < b->count; i++) {
            int d = dist2(b->bubbles[i].x, b->bubbles[i].y, 116, 118);
            if (d < bd) { bd = d; best = i; }
        }
        if (best >= 0) {
            b->bubbles[best].state = 1;
            b->bubbles[best].since_ms = now_ms - 140; /* meio do estouro (screenshot) */
            b->last_pop = best; b->last_pop_ms = now_ms - 140;
        }
    }
}

static int bubble_pop_at(jq_fidgets_t *f, int x, int y, uint32_t now_ms) {
    jq_bubble_fidget_t *b = &f->bubble;
    int best = -1, bd = (JQ_BUBBLE_R + 3) * (JQ_BUBBLE_R + 3);
    for (int i = 0; i < b->count; i++) {
        if (b->bubbles[i].state != 0) continue;
        int d = dist2(x, y, b->bubbles[i].x, b->bubbles[i].y);
        if (d < bd) { bd = d; best = i; }
    }
    if (best < 0) return JQ_FG_NONE;
    b->bubbles[best].state = 1;
    b->bubbles[best].since_ms = now_ms;
    b->last_pop = best; b->last_pop_ms = now_ms;
    b->popped_total++;
    int ev = JQ_FG_POP;
    if (b->popped_total - (int)b->calm_mark >= 25) {
        b->calm_mark = (uint32_t)b->popped_total;
        ev |= JQ_FG_CALM; /* sessao longa acalma, sem interromper */
    }
    return ev;
}

int jq_bubble_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms) {
    f->last_touch_ms = now_ms;
    if (ph == JQ_TOUCH_DOWN) {
        f->bubble.touching = true;
        return bubble_pop_at(f, x, y, now_ms);
    }
    if (ph == JQ_TOUCH_MOVE && f->bubble.touching)
        return bubble_pop_at(f, x, y, now_ms); /* arrastar estoura em sequencia */
    if (ph == JQ_TOUCH_UP) f->bubble.touching = false;
    return JQ_FG_NONE;
}

/* Zonas da face (logico 233): bochechas nos lados, testa = carinho. */
static int squeeze_zone(int x, int y) {
    if (dist2(x, y, 168, 122) < 42 * 42) return 1;   /* bochecha direita */
    if (dist2(x, y, 64, 122) < 42 * 42) return -1;   /* bochecha esquerda */
    if (y < 76 && dist2(x, y, 116, 104) < 78 * 78) return 2; /* testa/cabeca */
    if (dist2(x, y, 116, 104) < 84 * 84) return 3;   /* resto da face */
    return 0;
}

int jq_squeeze_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms) {
    jq_squeeze_fidget_t *s = &f->squeeze;
    f->last_touch_ms = now_ms;
    if (ph == JQ_TOUCH_DOWN) {
        s->touching = true; s->down_ms = now_ms;
        s->last_x = x; s->last_y = y; s->angry_fired = false;
        int z = squeeze_zone(x, y);
        if (z == 1 || z == -1) {
            s->side = z; s->target = 1.0f;
            s->irritation += 0.22f;
            if (s->irritation > 1.0f) s->irritation = 1.0f;
            s->mood = s->irritation > 0.75f ? JQ_SQ_ANGRY : JQ_SQ_SQUEEZED;
            s->mood_until_ms = now_ms + 1600;
            int ev = JQ_FG_SQUEEZE;
            if (s->mood == JQ_SQ_ANGRY && !s->angry_fired) {
                s->angry_fired = true; ev |= JQ_FG_ANGRY;
            }
            return ev;
        }
        if (z == 2 || z == 3) {
            s->side = 0; s->target = 0.25f;
            s->mood = JQ_SQ_HAPPY; s->mood_until_ms = now_ms + 1400;
            s->irritation *= 0.6f;
            return JQ_FG_PET;
        }
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_MOVE && s->touching) {
        int dx = x - s->last_x, dy = y - s->last_y;
        s->last_x = x; s->last_y = y;
        int z = squeeze_zone(x, y);
        if ((z == 2 || z == 3) && dx * dx + dy * dy >= 9) {
            /* carinho deslizando devagar */
            s->mood = JQ_SQ_HAPPY; s->mood_until_ms = now_ms + 1400;
            s->irritation *= 0.85f;
            return JQ_FG_PET;
        }
        if ((z == 1 || z == -1) && s->side == 0) {
            s->side = z; s->target = 1.0f;
            s->mood = JQ_SQ_SQUEEZED; s->mood_until_ms = now_ms + 1600;
            return JQ_FG_SQUEEZE;
        }
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_UP) {
        s->touching = false; s->target = 0.0f; /* spring volta no tick */
    }
    return JQ_FG_NONE;
}

void jq_fidgets_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms) {
    jq_bubble_fidget_t *b = &f->bubble;
    for (int i = 0; i < b->count; i++) {
        jq_bubble_t *bb = &b->bubbles[i];
        if (bb->state == 1 && now_ms - bb->since_ms > JQ_BUBBLE_REINFLATE_MS)
            bb->state = 2, bb->since_ms = now_ms;
        else if (bb->state == 2 && now_ms - bb->since_ms > JQ_BUBBLE_INFLATE_MS)
            bb->state = 0; /* inflou de novo, sempre tem bolha */
    }
    jq_squeeze_fidget_t *s = &f->squeeze;
    /* spring simples: sobe rapido apertando, volta elastico soltando */
    float rate = s->target > s->amount ? 0.012f : 0.007f;
    float step = rate * (float)(dt_ms ? dt_ms : 33);
    if (s->amount < s->target) {
        s->amount += step;
        if (s->amount > s->target) s->amount = s->target;
    } else if (s->amount > s->target) {
        s->amount -= step;
        if (s->amount < s->target) s->amount = s->target;
        if (s->amount < 0.02f) s->side = 0;
    }
    if (!s->touching && s->irritation > 0.0f) {
        s->irritation -= 0.00004f * (float)(dt_ms ? dt_ms : 33);
        if (s->irritation < 0.0f) s->irritation = 0.0f;
    }
    if (s->mood != JQ_SQ_NEUTRAL && now_ms > s->mood_until_ms && !s->touching)
        s->mood = JQ_SQ_NEUTRAL;
    f->pending_events |= spinner_tick(f, dt_ms);
    guitar_tick(f, dt_ms);
    f->pending_events |= ratchet_tick(f, now_ms, dt_ms);
    f->pending_events |= ball_tick(f, now_ms, dt_ms);
    f->pending_events |= maze_tick(f, now_ms, dt_ms);
    zipper_tick(f, now_ms, dt_ms);
    f->pending_events |= newton_tick(f, now_ms, dt_ms);
    freebubbles_tick(f, now_ms, dt_ms);
    f->pending_events |= dino_tick(f, now_ms, dt_ms);
}

bool jq_fidgets_timed_out(const jq_fidgets_t *f, uint32_t now_ms) {
    return f->last_touch_ms != 0 && now_ms >= f->last_touch_ms
        && now_ms - f->last_touch_ms > JQ_FIDGET_TIMEOUT_MS;
}

/* ================= V2: spinner / violao / catraca =================
 * Requisitos do Ti (25/12/2026): spinner com inercia igual ao real
 * (inclusive frear com o dedo em cima), corda vibrando de verdade,
 * catraca fluida com sensacao ao passar pelo pino. */

static float wrap_pi(float a) {
    while (a > JQ_PI) a -= 2.0f * JQ_PI;
    while (a < -JQ_PI) a += 2.0f * JQ_PI;
    return a;
}
static float clampf(float v, float lo, float hi) {
    return v < lo ? lo : v > hi ? hi : v;
}
/* angulo do toque em volta do centro; -1 se perto demais do centro */
static int touch_angle(int x, int y, int cx, int cy, float *ang) {
    float dx = (float)(x - cx), dy = (float)(y - cy);
    if (dx * dx + dy * dy < 22.0f * 22.0f) return 0;
    *ang = atan2f(dy, dx);
    return 1;
}

/* --- spinner: inercia, atrito lento, freio do dedo --- */
int jq_spinner_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y,
                     uint32_t now_ms) {
    jq_spinner_fidget_t *s = &f->spinner;
    f->last_touch_ms = now_ms;
    float ang;
    if (ph == JQ_TOUCH_DOWN) {
        if (!touch_angle(x, y, JQ_SPINNER_CX, JQ_SPINNER_CY, &ang))
            return JQ_FG_NONE;
        /* dedo em cima de spinner girando NAO para seco: entra o freio
         * no tick (atrito forte), a velocidade cai rapido mas continua. */
        s->dragging = true;
        s->last_touch_angle = ang;
        s->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_MOVE && s->dragging) {
        if (!touch_angle(x, y, JQ_SPINNER_CX, JQ_SPINNER_CY, &ang))
            return JQ_FG_NONE;
        float delta = wrap_pi(ang - s->last_touch_angle);
        uint32_t dt = now_ms - s->last_move_ms;
        s->angle += delta;                 /* acompanha o dedo */
        if (dt > 0) {
            float finger_vel = delta * 1000.0f / (float)dt;
            /* EMA: arrastar junto impoe a velocidade do dedo (retoma);
             * dedo parado puxa a velocidade pra zero (freio). */
            float k = dt > 60 ? 0.65f : 0.4f;
            s->vel += (clampf(finger_vel, -JQ_SPINNER_MAX_VEL,
                              JQ_SPINNER_MAX_VEL) - s->vel) * k;
        }
        s->last_touch_angle = ang;
        s->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_UP && s->dragging) {
        s->dragging = false;
        /* soltou depois de segurar parado: sem inercia fantasma */
        if (now_ms - s->last_move_ms > 180) s->vel *= 0.25f;
        s->vel = clampf(s->vel, -JQ_SPINNER_MAX_VEL, JQ_SPINNER_MAX_VEL);
    }
    return JQ_FG_NONE;
}

static int spinner_tick(jq_fidgets_t *f, uint32_t dt_ms) {
    jq_spinner_fidget_t *s = &f->spinner;
    float dt = (float)(dt_ms ? dt_ms : 33) / 1000.0f;
    if (s->dragging) {
        /* Freio do dedo: atrito forte (tau ~150 ms). Girando a 20 rad/s,
         * em meio segundo ta praticamente parado, mas sem tranco seco:
         * o angulo ainda avanca um pouco enquanto freia. Se o dedo
         * arrastar junto, o MOVE impoe a velocidade de novo. */
        s->vel *= expf(-dt / 0.15f);
        s->angle += s->vel * dt;
    } else if (s->vel != 0.0f) {
        /* Inercia real: rolamento bom, atrito viscoso lento (tau 14 s)
         * + atrito seco pequeno. Um flick forte gira por muitos segundos
         * e vai morrendo aos poucos, igual ao spinner de verdade. */
        s->angle += s->vel * dt;
        s->vel *= expf(-dt / 14.0f);
        float dry = 0.22f * dt;
        if (s->vel > dry) s->vel -= dry;
        else if (s->vel < -dry) s->vel += dry;
        else s->vel = 0.0f;
        if (fabsf(s->vel) < 0.04f) s->vel = 0.0f;
    }
    s->angle = wrap_pi(s->angle);
    int ev = JQ_FG_NONE;
    if (fabsf(s->vel) > JQ_SPINNER_DIZZY_VEL && !s->dizzy_fired) {
        s->dizzy_fired = true; ev |= JQ_FG_DIZZY;
    }
    if (fabsf(s->vel) < JQ_SPINNER_DIZZY_VEL * 0.6f) s->dizzy_fired = false;
    return ev;
}

/* --- violao: pluck com vibracao amortecida --- */
const float jq_string_freq_hz[JQ_STRING_COUNT] = {
    82.41f, 110.00f, 146.83f, 196.00f, 246.94f, 329.63f /* mi la re sol si mi */
};
/* frequencia visual da onda (a real seria aliasing puro na tela) */
static const float string_visual_hz[JQ_STRING_COUNT] = {
    6.5f, 7.5f, 8.5f, 10.0f, 11.5f, 13.0f
};
static int string_x(int i) { return JQ_STRING_X0 + i * JQ_STRING_DX; }

static int guitar_pluck(jq_fidgets_t *f, int i, float strength, uint32_t now_ms) {
    jq_guitar_fidget_t *g = &f->guitar;
    if (now_ms - g->strings[i].last_pluck_ms < 70 && g->strings[i].amp > 1.0f)
        return JQ_FG_NONE; /* nao metralha a mesma corda */
    g->strings[i].amp = clampf(2.5f + strength, 2.5f, 7.5f);
    g->strings[i].phase = 0.0f;
    g->strings[i].last_pluck_ms = now_ms;
    g->notes_mask |= 1 << i;
    g->last_note = i;
    g->notes_total++;
    g->last_note_ms = now_ms;
    return JQ_FG_NOTE;
}

int jq_guitar_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y,
                    uint32_t now_ms) {
    jq_guitar_fidget_t *g = &f->guitar;
    f->last_touch_ms = now_ms;
    g->notes_mask = 0;
    if (ph == JQ_TOUCH_DOWN) {
        g->touching = true; g->last_x = x; g->last_y = y;
        g->last_move_ms = now_ms;
        int ev = JQ_FG_NONE;
        if (y >= JQ_STRING_Y0 - 8 && y <= JQ_STRING_Y1 + 8)
            for (int i = 0; i < JQ_STRING_COUNT; i++)
                if (abs(x - string_x(i)) <= 7)
                    ev |= guitar_pluck(f, i, 2.0f, now_ms);
        return ev;
    }
    if (ph == JQ_TOUCH_MOVE && g->touching) {
        int ev = JQ_FG_NONE;
        uint32_t dt = now_ms - g->last_move_ms;
        float speed = dt > 0 ? fabsf((float)(x - g->last_x)) * 1000.0f / (float)dt
                             : 0.0f; /* px logicos/s */
        if (y >= JQ_STRING_Y0 - 8 && y <= JQ_STRING_Y1 + 8) {
            /* cruzou a corda = pluck; atravessar todas = rasqueado */
            for (int i = 0; i < JQ_STRING_COUNT; i++) {
                int sx = string_x(i);
                if ((g->last_x < sx && x >= sx) || (g->last_x > sx && x <= sx))
                    ev |= guitar_pluck(f, i, speed / 90.0f, now_ms);
            }
        }
        g->last_x = x; g->last_y = y; g->last_move_ms = now_ms;
        return ev;
    }
    if (ph == JQ_TOUCH_UP) g->touching = false;
    return JQ_FG_NONE;
}

float jq_string_offset(const jq_fidgets_t *f, int i, int y) {
    if (i < 0 || i >= JQ_STRING_COUNT) return 0.0f;
    const jq_string_t *s = &f->guitar.strings[i];
    if (s->amp < 0.03f) return 0.0f;
    float t = (float)(y - JQ_STRING_Y0) / (float)(JQ_STRING_Y1 - JQ_STRING_Y0);
    if (t < 0.0f || t > 1.0f) return 0.0f;
    /* fundamental + harmonico: barriga no meio, pontas presas */
    return s->amp * (sinf(JQ_PI * t) * sinf(s->phase)
                     + 0.35f * sinf(2.0f * JQ_PI * t) * sinf(2.0f * s->phase));
}

static void guitar_tick(jq_fidgets_t *f, uint32_t dt_ms) {
    float dt = (float)(dt_ms ? dt_ms : 33) / 1000.0f;
    for (int i = 0; i < JQ_STRING_COUNT; i++) {
        jq_string_t *s = &f->guitar.strings[i];
        if (s->amp < 0.03f) { s->amp = 0.0f; continue; }
        s->phase += 2.0f * JQ_PI * string_visual_hz[i] * dt;
        if (s->phase > 2.0f * JQ_PI) s->phase -= 2.0f * JQ_PI;
        s->amp *= expf(-dt / 0.85f); /* amortecimento ~0,85 s */
    }
}

/* --- catraca: giro fluido, lingueta com mola, tec por dente --- */
static float ratchet_tooth_phase(float angle) {
    return angle * (float)JQ_RATCHET_TEETH / (2.0f * JQ_PI);
}
int jq_ratchet_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y,
                     uint32_t now_ms) {
    jq_ratchet_fidget_t *r = &f->ratchet;
    f->last_touch_ms = now_ms;
    float ang;
    if (ph == JQ_TOUCH_DOWN) {
        if (!touch_angle(x, y, JQ_RATCHET_CX, JQ_RATCHET_CY, &ang))
            return JQ_FG_NONE;
        r->dragging = true;
        r->last_touch_angle = ang;
        r->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_MOVE && r->dragging) {
        if (!touch_angle(x, y, JQ_RATCHET_CX, JQ_RATCHET_CY, &ang))
            return JQ_FG_NONE;
        float delta = wrap_pi(ang - r->last_touch_angle);
        uint32_t dt = now_ms - r->last_move_ms;
        r->angle += delta; /* fluido: segue o dedo sem degrau */
        if (dt > 0) {
            float finger_vel = delta * 1000.0f / (float)dt;
            r->vel += (clampf(finger_vel, -30.0f, 30.0f) - r->vel) * 0.5f;
        }
        r->last_touch_angle = ang;
        r->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_UP && r->dragging) {
        r->dragging = false;
        if (now_ms - r->last_move_ms > 180) r->vel *= 0.25f;
    }
    return JQ_FG_NONE;
}

static int ratchet_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms) {
    jq_ratchet_fidget_t *r = &f->ratchet;
    float dt = (float)(dt_ms ? dt_ms : 33) / 1000.0f;
    if (!r->dragging && r->vel != 0.0f) {
        /* inercia curta: a lingueta freia bem mais que o spinner */
        r->angle += r->vel * dt;
        r->vel *= expf(-dt / 1.6f);
        float dry = 1.4f * dt; /* atrito dos dentes na lingueta */
        if (r->vel > dry) r->vel -= dry;
        else if (r->vel < -dry) r->vel += dry;
        else r->vel = 0.0f;
        if (fabsf(r->vel) < 0.05f) r->vel = 0.0f;
    }
    /* dentes passando pela lingueta */
    int ev = JQ_FG_NONE;
    float phase = ratchet_tooth_phase(r->angle);
    int tooth = (int)floorf(phase);
    if (tooth != r->tooth_index) {
        int crossed = tooth - r->tooth_index;
        if (crossed < 0) crossed = -crossed;
        r->tooth_index = tooth;
        r->tec_total += crossed;
        r->tec_window += crossed;
        r->last_tec_ms = now_ms;
        r->pawl_vel = -9.0f; /* snap: lingueta cai no vale do dente */
        ev |= JQ_FG_TEC;
        if (r->tec_window >= 6) ev |= JQ_FG_BUZZ; /* giro rapido = zumbido */
    }
    if (now_ms - r->last_tec_ms > 350) r->tec_window = 0;
    /* lingueta: sobe rampa do dente (sensacao), cai com mola e overshoot */
    float frac = phase - floorf(phase);
    float target = r->vel >= 0 ? frac : 1.0f - frac;
    if (fabsf(r->vel) < 0.05f && !r->dragging) target = r->pawl_lift;
    float spring_k = 260.0f, damping = 16.0f;
    r->pawl_vel += ((target - r->pawl_lift) * spring_k
                    - r->pawl_vel * damping) * dt;
    r->pawl_lift = clampf(r->pawl_lift + r->pawl_vel * dt, -0.18f, 1.0f);
    if (fabsf(r->vel) > JQ_RATCHET_DIZZY_VEL && !r->dizzy_fired) {
        r->dizzy_fired = true; ev |= JQ_FG_DIZZY;
    }
    if (fabsf(r->vel) < JQ_RATCHET_DIZZY_VEL * 0.6f) r->dizzy_fired = false;
    return ev;
}

/* --- bolinha solta: fisica 2D na arena circular ---
 * Pedido do Ti (25/12/2026): bolinha que se movimenta com o sensor de
 * movimento, bate nos cantos da tela rebatendo e vai perdendo velocidade.
 * Na placa a gravidade vem do IMU da Waveshare 1.75 (confirmar com a
 * placa na mao); no simulador, arrastar inclina a "mesa" e chacoalhar
 * (arrastar rapido) da impulso. Sem doguinho: so a bolinha. */
#define JQ_BALL_MAX_VEL 620.0f
#define JQ_BALL_RESTITUTION 0.82f  /* quique perde ~18% da normal */
#define JQ_BALL_WALL_FRICTION 0.92f

void jq_ball_set_tilt(jq_fidgets_t *f, float gx, float gy) {
    jq_ball_fidget_t *b = &f->ball;
    b->gx = clampf(gx, -620.0f, 620.0f);
    b->gy = clampf(gy, -620.0f, 620.0f);
    if (fabsf(b->gx) > 30.0f || b->gy < JQ_BALL_GRAVITY * 0.55f)
        b->resting = false; /* inclinou: acorda do fundo */
}

void jq_ball_shake(jq_fidgets_t *f, float vx, float vy) {
    jq_ball_fidget_t *b = &f->ball;
    b->vx = clampf(b->vx + vx, -JQ_BALL_MAX_VEL, JQ_BALL_MAX_VEL);
    b->vy = clampf(b->vy + vy, -JQ_BALL_MAX_VEL, JQ_BALL_MAX_VEL);
    b->resting = false;
}

/* mantem o centro da bolinha dentro da arena circular */
static void ball_clamp_arena(jq_ball_fidget_t *b) {
    float dx = b->x - JQ_BALL_CX, dy = b->y - JQ_BALL_CY;
    float max_d = (float)(JQ_BALL_ARENA_R - JQ_BALL_R);
    float d = sqrtf(dx * dx + dy * dy);
    if (d > max_d && d > 0.001f) {
        b->x = JQ_BALL_CX + dx / d * max_d;
        b->y = JQ_BALL_CY + dy / d * max_d;
    }
}

int jq_ball_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y,
                  uint32_t now_ms) {
    jq_ball_fidget_t *b = &f->ball;
    f->last_touch_ms = now_ms;
    if (ph == JQ_TOUCH_DOWN) {
        /* tocar na bolinha (raio generoso) pega ela pra arrastar e
         * arremessar; tocar longe inclina a "mesa" (simula o IMU).
         * A faixa da borda esquerda fica pro swipe voltar. */
        float dx = (float)x - b->x, dy = (float)y - b->y;
        b->grabbing = x > JQ_SWIPE_BACK_EDGE_X
                   && dx * dx + dy * dy <= (float)(JQ_BALL_GRAB_R * JQ_BALL_GRAB_R);
        b->dragging = !b->grabbing;
        if (b->grabbing) {
            b->grab_dx = b->x - (float)x;
            b->grab_dy = b->y - (float)y;
            b->finger_vx = b->finger_vy = 0.0f;
            b->vx = b->vy = 0.0f; /* segura: fisica pausa na mao */
            b->resting = false;
        }
        b->drag_x0 = x; b->drag_y0 = y;
        b->last_x = x; b->last_y = y;
        b->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_MOVE && b->grabbing) {
        uint32_t dt = now_ms - b->last_move_ms;
        if (dt > 0 && dt < 160) {
            float vx = (float)(x - b->last_x) * 1000.0f / (float)dt;
            float vy = (float)(y - b->last_y) * 1000.0f / (float)dt;
            /* media movel: arremesso segue o gesto, sem tranco */
            b->finger_vx = b->finger_vx * 0.45f + vx * 0.55f;
            b->finger_vy = b->finger_vy * 0.45f + vy * 0.55f;
        } else if (dt >= 160) {
            b->finger_vx *= 0.35f; /* segurou parado: perde o embalo */
            b->finger_vy *= 0.35f;
        }
        b->x = (float)x + b->grab_dx;
        b->y = (float)y + b->grab_dy;
        ball_clamp_arena(b);
        b->vx = b->finger_vx; /* rastro acompanha a velocidade da mao */
        b->vy = b->finger_vy;
        b->last_x = x; b->last_y = y; b->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_MOVE && b->dragging) {
        uint32_t dt = now_ms - b->last_move_ms;
        /* arrastar inclina a mesa: gravidade segue o deslocamento */
        float tx = clampf((float)(x - b->drag_x0) / 55.0f, -1.6f, 1.6f);
        float ty = clampf((float)(y - b->drag_y0) / 55.0f, -1.6f, 1.6f);
        jq_ball_set_tilt(f, tx * JQ_BALL_GRAVITY,
                         JQ_BALL_GRAVITY * (0.35f + 0.65f * (ty + 1.0f) / 2.0f)
                         + ty * JQ_BALL_GRAVITY * 0.8f);
        /* chacoalhar: arrastar rapido empurra a bolinha junto */
        if (dt > 0 && dt < 120) {
            float vx = (float)(x - b->last_x) * 1000.0f / (float)dt;
            float vy = (float)(y - b->last_y) * 1000.0f / (float)dt;
            float sp = sqrtf(vx * vx + vy * vy);
            if (sp > 420.0f) /* so gesto rapido vira impulso */
                jq_ball_shake(f, vx * 0.55f, vy * 0.55f);
        }
        b->last_x = x; b->last_y = y; b->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_UP && b->grabbing) {
        /* soltou: arremessa com a velocidade do dedo (inercia).
         * Se segurou parado antes de soltar, o embalo ja morreu. */
        uint32_t age = now_ms - b->last_move_ms;
        float keep = age < 160 ? 1.0f : expf(-(float)(age - 160) / 90.0f);
        b->grabbing = false;
        b->vx = clampf(b->finger_vx * keep, -JQ_BALL_MAX_VEL, JQ_BALL_MAX_VEL);
        b->vy = clampf(b->finger_vy * keep, -JQ_BALL_MAX_VEL, JQ_BALL_MAX_VEL);
        b->resting = false;
        /* gravidade fica como estava: na placa quem manda e o IMU */
    }
    if (ph == JQ_TOUCH_UP && b->dragging) {
        b->dragging = false;
        jq_ball_set_tilt(f, 0.0f, JQ_BALL_GRAVITY); /* mesa volta ao normal */
    }
    return JQ_FG_NONE;
}

static int ball_step(jq_fidgets_t *f, uint32_t now_ms, float dt) {
    jq_ball_fidget_t *b = &f->ball;
    int ev = JQ_FG_NONE;
    if (b->resting) return ev;
    b->vx += b->gx * dt;
    b->vy += b->gy * dt;
    /* atrito de rolamento/arrasto: perde velocidade aos poucos */
    float damp = expf(-dt / 2.8f);
    b->vx *= damp; b->vy *= damp;
    b->vx = clampf(b->vx, -JQ_BALL_MAX_VEL, JQ_BALL_MAX_VEL);
    b->vy = clampf(b->vy, -JQ_BALL_MAX_VEL, JQ_BALL_MAX_VEL);
    b->x += b->vx * dt;
    b->y += b->vy * dt;
    /* colisao com a parede circular */
    float dx = b->x - JQ_BALL_CX, dy = b->y - JQ_BALL_CY;
    float max_d = (float)(JQ_BALL_ARENA_R - JQ_BALL_R);
    float d = sqrtf(dx * dx + dy * dy);
    if (d > max_d && d > 0.001f) {
        float nx = dx / d, ny = dy / d;      /* normal pra fora */
        b->x = JQ_BALL_CX + nx * max_d;
        b->y = JQ_BALL_CY + ny * max_d;
        float vn = b->vx * nx + b->vy * ny; /* componente normal */
        if (vn > 0.0f) {
            float txv = b->vx - vn * nx, tyv = b->vy - vn * ny;
            float vn_out = -vn * JQ_BALL_RESTITUTION;
            if (vn > 55.0f) { /* quique de verdade: evento + faisca */
                b->bounce_total++;
                b->last_bounce_ms = now_ms;
                b->last_impact = clampf(vn / 480.0f, 0.15f, 1.0f);
                b->impact_nx = nx; b->impact_ny = ny; /* efeito no contato */
                ev |= JQ_FG_BOUNCE;
            } else {
                vn_out = 0.0f; /* encostou devagar: rola, nao quica */
            }
            /* atrito forte so no quique; rolando encostada, quase livre
             * (senao ela para na rampa em vez de rolar pro fundo) */
            float wf = vn > 55.0f ? JQ_BALL_WALL_FRICTION : 0.995f;
            b->vx = txv * wf + vn_out * nx;
            b->vy = tyv * wf + vn_out * ny;
        }
        /* repouso: devagar encostada onde a gravidade empurra */
        float sp = sqrtf(b->vx * b->vx + b->vy * b->vy);
        float g_into = b->gx * nx + b->gy * ny;
        float gtx = b->gx - g_into * nx, gty = b->gy - g_into * ny;
        float g_tan = sqrtf(gtx * gtx + gty * gty);
        /* so repousa perto do ponto mais baixo (gravidade tangencial
         * pequena); na rampa, continua rolando pro fundo */
        if (sp < 16.0f && g_into > 60.0f && g_tan < 50.0f) {
            b->vx = 0.0f; b->vy = 0.0f; b->resting = true;
        }
    }
    return ev;
}

static int ball_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms) {
    jq_ball_fidget_t *b = &f->ball;
    float dt = (float)(dt_ms ? dt_ms : 33) / 1000.0f;
    if (dt > 0.1f) dt = 0.1f;
    int ev = JQ_FG_NONE;
    /* pegada na mao: fisica pausa, so o rastro acompanha o arrastar */
    if (!b->grabbing) {
        /* subpassos: bolinha rapida nao atravessa a parede */
        int steps = (int)(dt / 0.008f) + 1;
        for (int i = 0; i < steps; i++)
            ev |= ball_step(f, now_ms, dt / (float)steps);
    }
    /* rastro fantasma (mockup 09): amostra a posicao a cada ~24 ms */
    if (now_ms - b->trail_ms >= 24) {
        b->trail_ms = now_ms;
        b->trail_head = (b->trail_head + 1) % JQ_BALL_TRAIL;
        b->trail_x[b->trail_head] = b->x;
        b->trail_y[b->trail_head] = b->y;
    }
    return ev;
}

/* --- labirinto circular: bolinha nos aneis ate o centro ---
 * Pedido do Ti (25/12/2026), ideia da foto de referência: labirinto de aneis
 * concentricos luminosos sobre preto, bolinha pequena rolando pelos
 * corredores, inclinar o aparelho move a bolinha (giroscopio/IMU).
 * Na placa a inclinacao vem do IMU da Waveshare 1.75 (confirmar com a
 * placa na mao); no simulador, arrastar inclina a "mesa". Sem doguinho. */
const float jq_maze_ring_r[JQ_MAZE_RINGS] = { 112.0f, 90.0f, 68.0f, 46.0f, 24.0f }; /* tela toda, sem moldura */
#define JQ_MAZE_MAX_VEL 340.0f
#define JQ_MAZE_RESTITUTION 0.32f  /* parede de labirinto: quique curto */
#define JQ_MAZE_WALL_HALF 1.0f     /* meia-espessura da parede desenhada */

float jq_maze_gap_half(int ring) {
    if (ring <= 0 || ring >= JQ_MAZE_RINGS) return 0.0f; /* externa fechada */
    /* abertura com ~19px de arco: bolinha (11px) passa com folga */
    return 9.5f / jq_maze_ring_r[ring];
}

static uint32_t maze_rand(jq_maze_fidget_t *m) {
    uint32_t x = m->rng ? m->rng : 0x9E3779B9u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    m->rng = x;
    return x;
}

void jq_maze_reset(jq_fidgets_t *f, uint32_t seed) {
    jq_maze_fidget_t *m = &f->maze;
    int level = m->level;
    memset(m, 0, sizeof(*m));
    m->level = level;
    m->rng = seed ? seed : 0x9E3779B9u;
    /* aberturas em angulos variados; vizinhas nao alinham (tem que rodar
     * pelo corredor pra achar a proxima, igual ao brinquedo da foto) */
    float prev = 0.0f;
    for (int i = 1; i < JQ_MAZE_RINGS; i++) {
        float a = (float)(maze_rand(m) % 6283u) / 1000.0f - JQ_PI;
        if (i > 1 && fabsf(wrap_pi(a - prev)) < 1.15f)
            a = wrap_pi(a + (a >= prev ? 1.9f : -1.9f));
        m->gap_angle[i] = a;
        prev = a;
    }
    /* nasce no corredor externo embaixo, igual a foto de referência */
    float a0 = 1.25f;
    float r0 = (jq_maze_ring_r[0] + jq_maze_ring_r[1]) / 2.0f;
    m->x = JQ_MAZE_CX + cosf(a0) * r0;
    m->y = JQ_MAZE_CY + sinf(a0) * r0;
    m->gy = JQ_MAZE_GRAVITY;
}

void jq_maze_set_tilt(jq_fidgets_t *f, float gx, float gy) {
    jq_maze_fidget_t *m = &f->maze;
    m->gx = clampf(gx, -560.0f, 560.0f);
    m->gy = clampf(gy, -560.0f, 560.0f);
}

int jq_maze_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y,
                  uint32_t now_ms) {
    jq_maze_fidget_t *m = &f->maze;
    f->last_touch_ms = now_ms;
    if (ph == JQ_TOUCH_DOWN) {
        m->dragging = true;
        m->drag_x0 = x; m->drag_y0 = y;
        m->last_x = x; m->last_y = y;
        m->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_MOVE && m->dragging) {
        /* arrastar inclina a mesa: gravidade segue o deslocamento */
        float tx = clampf((float)(x - m->drag_x0) / 48.0f, -1.7f, 1.7f);
        float ty = clampf((float)(y - m->drag_y0) / 48.0f, -1.7f, 1.7f);
        jq_maze_set_tilt(f, tx * JQ_MAZE_GRAVITY,
                         JQ_MAZE_GRAVITY * (0.3f + 0.7f * (ty + 1.0f) / 2.0f)
                         + ty * JQ_MAZE_GRAVITY * 0.85f);
        m->last_x = x; m->last_y = y; m->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_UP && m->dragging) {
        m->dragging = false;
        jq_maze_set_tilt(f, 0.0f, JQ_MAZE_GRAVITY); /* mesa volta ao normal */
    }
    return JQ_FG_NONE;
}

/* bateu na parede: reflete a componente normal curta, atrito no resto */
static int maze_wall_hit(jq_maze_fidget_t *m, uint32_t now_ms, float nx,
                         float ny, float vn) {
    float txv = m->vx - vn * nx, tyv = m->vy - vn * ny;
    float vn_out = vn > 28.0f ? -vn * JQ_MAZE_RESTITUTION : 0.0f;
    float wf = vn > 28.0f ? 0.9f : 0.995f; /* rolando encostada, quase livre */
    m->vx = txv * wf + vn_out * nx;
    m->vy = tyv * wf + vn_out * ny;
    if (vn > 70.0f) {
        m->wall_hits++;
        m->last_hit_ms = now_ms;
        m->last_impact = clampf(vn / 320.0f, 0.15f, 1.0f);
        return JQ_FG_BOUNCE; /* tec seco na parede, igual bolinha */
    }
    return JQ_FG_NONE;
}

static int maze_step(jq_fidgets_t *f, uint32_t now_ms, float dt) {
    jq_maze_fidget_t *m = &f->maze;
    int ev = JQ_FG_NONE;
    if (m->celebrating) {
        /* comemorando no centro: bolinha gira/orbita devagar no alvo */
        float a = (float)(now_ms - m->won_ms) / 1000.0f * 5.2f;
        float r = 4.5f * (1.0f - (float)(now_ms - m->won_ms)
                          / (float)JQ_MAZE_CELEBRATE_MS);
        if (r < 0.0f) r = 0.0f;
        m->x = JQ_MAZE_CX + cosf(a) * r;
        m->y = JQ_MAZE_CY + sinf(a) * r;
        m->vx = m->vy = 0.0f;
        return ev;
    }
    m->vx += m->gx * dt;
    m->vy += m->gy * dt;
    float damp = expf(-dt / 1.9f); /* rolamento no corredor */
    m->vx *= damp; m->vy *= damp;
    m->vx = clampf(m->vx, -JQ_MAZE_MAX_VEL, JQ_MAZE_MAX_VEL);
    m->vy = clampf(m->vy, -JQ_MAZE_MAX_VEL, JQ_MAZE_MAX_VEL);
    m->x += m->vx * dt;
    m->y += m->vy * dt;
    float dx = m->x - JQ_MAZE_CX, dy = m->y - JQ_MAZE_CY;
    float d = sqrtf(dx * dx + dy * dy);
    float ang = atan2f(dy, dx);
    /* chegou ao centro: comemora e depois nasce labirinto novo */
    if (d < JQ_MAZE_GOAL_R) {
        m->celebrating = true;
        m->won_ms = now_ms;
        m->celebrate_until_ms = now_ms + JQ_MAZE_CELEBRATE_MS;
        m->level++;
        return JQ_FG_WIN;
    }
    for (int i = 0; i < JQ_MAZE_RINGS; i++) {
        float rw = jq_maze_ring_r[i];
        float gap_half = jq_maze_gap_half(i);
        float dang = fabsf(wrap_pi(ang - m->gap_angle[i]));
        /* passagem livre: centro da bolinha dentro da abertura com folga */
        float pass_half = gap_half - (JQ_MAZE_BALL_R + 0.5f) / rw;
        if (gap_half > 0.0f && dang < pass_half) continue;
        /* parede do anel: colisao radial (dos dois lados do corredor) */
        float pen = (JQ_MAZE_BALL_R + JQ_MAZE_WALL_HALF) - fabsf(d - rw);
        if (pen > 0.0f && d > 0.001f) {
            float side = d >= rw ? 1.0f : -1.0f;
            float nx = dx / d * side, ny = dy / d * side;
            float target_d = rw + side * (JQ_MAZE_BALL_R + JQ_MAZE_WALL_HALF);
            m->x = JQ_MAZE_CX + dx / d * target_d;
            m->y = JQ_MAZE_CY + dy / d * target_d;
            /* nx,ny = normal da parede pro lado da bolinha; aproxima
             * quando a velocidade aponta contra ela (vn < 0) */
            float vn = m->vx * nx + m->vy * ny;
            if (vn < 0.0f) ev |= maze_wall_hit(m, now_ms, -nx, -ny, -vn);
            dx = m->x - JQ_MAZE_CX; dy = m->y - JQ_MAZE_CY;
            d = sqrtf(dx * dx + dy * dy);
            ang = atan2f(dy, dx);
            continue;
        }
        /* pontas da abertura: quina redonda, nao atravessa o canto */
        if (gap_half > 0.0f) {
            for (int s = -1; s <= 1; s += 2) {
                float ea = m->gap_angle[i] + s * gap_half;
                float ex = JQ_MAZE_CX + cosf(ea) * rw;
                float ey = JQ_MAZE_CY + sinf(ea) * rw;
                float pdx = m->x - ex, pdy = m->y - ey;
                float pd = sqrtf(pdx * pdx + pdy * pdy);
                float min_d = JQ_MAZE_BALL_R + JQ_MAZE_WALL_HALF;
                if (pd < min_d && pd > 0.001f) {
                    float nx = pdx / pd, ny = pdy / pd;
                    m->x = ex + nx * min_d;
                    m->y = ey + ny * min_d;
                    float vn = m->vx * nx + m->vy * ny;
                    if (vn < 0.0f)
                        ev |= maze_wall_hit(m, now_ms, -nx, -ny, -vn);
                    dx = m->x - JQ_MAZE_CX; dy = m->y - JQ_MAZE_CY;
                    d = sqrtf(dx * dx + dy * dy);
                    ang = atan2f(dy, dx);
                }
            }
        }
    }
    return ev;
}

static int maze_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms) {
    jq_maze_fidget_t *m = &f->maze;
    if (m->celebrating && now_ms >= m->celebrate_until_ms) {
        /* variacao nova a cada vitoria, nivel guardado */
        uint32_t seed = maze_rand(m) ^ (uint32_t)(m->level * 2654435761u);
        int level = m->level;
        jq_maze_reset(f, seed);
        m->level = level;
        return JQ_FG_NONE;
    }
    float dt = (float)(dt_ms ? dt_ms : 33) / 1000.0f;
    if (dt > 0.1f) dt = 0.1f;
    int ev = JQ_FG_NONE;
    /* subpassos: bolinha rapida nao atravessa parede nem abertura */
    int steps = (int)(dt / 0.006f) + 1;
    for (int i = 0; i < steps; i++)
        ev |= maze_step(f, now_ms, dt / (float)steps);
    return ev;
}

/* --- ziper que se puxa com o dedo ---
 * Puxar pra baixo abre, pra cima fecha (acima do cursor abre em V,
 * abaixo os dentes seguem intercalados, igual ziper de verdade).
 * Pegar no cursor/puxador ou no trilho: o offset do toque e guardado,
 * entao arrastar move o cursor o mesmo tanto que o dedo, sem
 * teletransporte. Toque longe do trilho nao pega nada — e a borda
 * esquerda (x <= JQ_SWIPE_BACK_EDGE_X) fica livre pro swipe voltar,
 * que no renderer tem prioridade. Soltar mantem a posicao, so com um
 * assentamento curtinho (<= meio dente) pro dente mais proximo. */
float jq_zipper_open_fraction(const jq_fidgets_t *f) {
    return clampf(f->zipper.pos, 0.0f, 1.0f);
}
float jq_zipper_cursor_y(const jq_fidgets_t *f) {
    return (float)JQ_ZIPPER_TOP_Y
         + jq_zipper_open_fraction(f)
         * (float)(JQ_ZIPPER_BOTTOM_Y - JQ_ZIPPER_TOP_Y);
}
void jq_zipper_reset(jq_fidgets_t *f, float pos) {
    jq_zipper_fidget_t *z = &f->zipper;
    memset(z, 0, sizeof(*z));
    z->pos = clampf(pos, 0.0f, 1.0f);
    z->tooth_index = (int)(z->pos * (float)JQ_ZIPPER_TEETH);
    if (z->tooth_index > JQ_ZIPPER_TEETH) z->tooth_index = JQ_ZIPPER_TEETH;
}
/* move o cursor pra pos (clamp) e conta dentes cruzados: tec por dente */
static int zipper_set_pos(jq_fidgets_t *f, float pos, uint32_t now_ms) {
    jq_zipper_fidget_t *z = &f->zipper;
    float old = z->pos;
    z->pos = clampf(pos, 0.0f, 1.0f);
    int tooth = (int)(z->pos * (float)JQ_ZIPPER_TEETH);
    if (tooth > JQ_ZIPPER_TEETH) tooth = JQ_ZIPPER_TEETH;
    int crossed = tooth - z->tooth_index;
    if (crossed < 0) crossed = -crossed;
    z->tooth_index = tooth;
    z->last_tec_count = crossed;
    if (z->pos > old) z->last_dir = 1;
    else if (z->pos < old) z->last_dir = -1;
    if (!crossed) return JQ_FG_NONE;
    z->tec_total += crossed;
    z->last_tec_ms = now_ms;
    int ev = JQ_FG_ZIP;
    if (z->tec_total - (int)z->calm_mark >= 72) { /* ~4 puxadas cheias */
        z->calm_mark = (uint32_t)z->tec_total;
        ev |= JQ_FG_CALM; /* sessao de ziper acalma, sem interromper */
    }
    return ev;
}
int jq_zipper_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y,
                    uint32_t now_ms) {
    jq_zipper_fidget_t *z = &f->zipper;
    f->last_touch_ms = now_ms;
    if (ph == JQ_TOUCH_DOWN) {
        z->last_tec_count = 0;
        /* pega perto do cursor/puxador ou no trilho; longe nao pega
         * (inclusive a borda esquerda, que e do swipe voltar) */
        float cy = jq_zipper_cursor_y(f);
        int near_track = abs(x - JQ_ZIPPER_CX) <= JQ_ZIPPER_GRAB_HALF_W
            && y >= JQ_ZIPPER_TOP_Y - 20 && y <= JQ_ZIPPER_BOTTOM_Y + 56;
        int near_cursor = abs(x - JQ_ZIPPER_CX) <= JQ_ZIPPER_GRAB_HALF_W + 6
            && (float)y >= cy - 24.0f && (float)y <= cy + 58.0f;
        if (!near_track && !near_cursor) {
            z->dragging = false;
            return JQ_FG_NONE;
        }
        z->dragging = true;
        z->settling = false;
        z->grab_offset = cy - (float)y; /* relativo: sem teletransporte */
        z->last_x = x; z->last_y = y;
        z->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_MOVE && z->dragging) {
        float target_y = (float)y + z->grab_offset;
        float pos = (target_y - (float)JQ_ZIPPER_TOP_Y)
                  / (float)(JQ_ZIPPER_BOTTOM_Y - JQ_ZIPPER_TOP_Y);
        z->last_x = x; z->last_y = y;
        z->last_move_ms = now_ms;
        return zipper_set_pos(f, pos, now_ms); /* clamp nos extremos */
    }
    if (ph == JQ_TOUCH_UP && z->dragging) {
        z->dragging = false;
        /* ziper de verdade fica onde soltou: so assenta <= meio dente */
        z->settle_target = (float)((int)(z->pos * (float)JQ_ZIPPER_TEETH
                                         + 0.5f))
                         / (float)JQ_ZIPPER_TEETH;
        z->settling = z->settle_target != z->pos;
    }
    return JQ_FG_NONE;
}
static void zipper_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms) {
    jq_zipper_fidget_t *z = &f->zipper;
    if (!z->settling || z->dragging) return;
    float dt = (float)(dt_ms ? dt_ms : 33) / 1000.0f;
    float step = 0.35f * dt; /* meio dente assenta em ~80 ms */
    float diff = z->settle_target - z->pos;
    if (fabsf(diff) <= step) {
        zipper_set_pos(f, z->settle_target, now_ms);
        z->settling = false;
    } else {
        zipper_set_pos(f, z->pos + (diff > 0 ? step : -step), now_ms);
    }
}

/* ================= Traco branco (27/12/2026): carinha, Newton,
 * bolhas livres, figurinha sobre o disco =================
 * Desenho e efeito em traco branco no preto, traco fino, tela
 * toda, clique seco por evento. */

static uint32_t fg_rng(uint32_t *state) {
    uint32_t x = *state ? *state : 0x9E3779B9u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *state = x;
    return x;
}

int jq_fidgets_drain_events(jq_fidgets_t *f) {
    int ev = f->pending_events;
    f->pending_events = 0;
    return ev;
}

/* --- carinha: olhos seguem o dedo, toque curto troca expressao --- */
int jq_face_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y,
                  uint32_t now_ms) {
    jq_face_fidget_t *fc = &f->face;
    f->last_touch_ms = now_ms;
    fc->gaze_x = clampf(((float)x - 116.0f) / 90.0f, -1.0f, 1.0f);
    fc->gaze_y = clampf(((float)y - 116.0f) / 90.0f, -1.0f, 1.0f);
    if (ph == JQ_TOUCH_DOWN) {
        fc->touching = true;
        fc->down_x = x; fc->down_y = y; fc->down_ms = now_ms;
        return JQ_FG_CLICK;
    }
    if (ph == JQ_TOUCH_UP && fc->touching) {
        fc->touching = false;
        int dx = x - fc->down_x, dy = y - fc->down_y;
        if (now_ms - fc->down_ms < 350 && dx * dx + dy * dy < 24 * 24) {
            fc->expr = (jq_face_expr_t)((fc->expr + 1) % JQ_FACE_COUNT);
            fc->expr_since_ms = now_ms;
            fc->taps_total++;
            return JQ_FG_CLICK;
        }
    }
    return JQ_FG_NONE;
}

/* --- pendulo de Newton: pendulos acoplados por colisao elastica.
 * Bolinhas iguais encostadas trocam velocidade ao bater (o efeito
 * classico: uma entra, uma sai do outro lado), tec seco na batida. */
void jq_newton_reset(jq_fidgets_t *f) {
    jq_newton_fidget_t *n = &f->newton;
    for (int i = 0; i < JQ_NEWTON_BALLS; i++) {
        n->theta[i] = 0.0f; n->vel[i] = 0.0f;
    }
    n->theta[0] = -0.33f; /* ponta esquerda levantada, igual ao reel */
    n->dragging = -1;
}
void jq_newton_ball_pos(const jq_fidgets_t *f, int i, float *x, float *y) {
    float px = JQ_NEWTON_X0 + (float)i * JQ_NEWTON_DX;
    *x = px + sinf(f->newton.theta[i]) * JQ_NEWTON_LEN;
    *y = (float)JQ_NEWTON_PIVOT_Y + cosf(f->newton.theta[i]) * JQ_NEWTON_LEN;
}
int jq_newton_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y,
                    uint32_t now_ms) {
    jq_newton_fidget_t *n = &f->newton;
    f->last_touch_ms = now_ms;
    if (ph == JQ_TOUCH_DOWN) {
        int best = -1;
        float bd = 30.0f * 30.0f;
        for (int i = 0; i < JQ_NEWTON_BALLS; i++) {
            float bx, by;
            jq_newton_ball_pos(f, i, &bx, &by);
            float dx = (float)x - bx, dy = (float)y - by;
            float d2 = dx * dx + dy * dy;
            if (d2 < bd) { bd = d2; best = i; }
        }
        if (best < 0) return JQ_FG_NONE;
        n->dragging = best;
        n->vel[best] = 0.0f;
        n->last_move_ms = now_ms;
        return JQ_FG_CLICK;
    }
    if (ph == JQ_TOUCH_MOVE && n->dragging >= 0) {
        int i = n->dragging;
        float px = JQ_NEWTON_X0 + (float)i * JQ_NEWTON_DX;
        float ang = atan2f((float)x - px, (float)y - (float)JQ_NEWTON_PIVOT_Y);
        uint32_t dt = now_ms - n->last_move_ms;
        if (dt > 0)
            n->vel[i] = clampf((ang - n->theta[i]) * 1000.0f / (float)dt,
                               -6.0f, 6.0f);
        n->theta[i] = clampf(ang, -0.33f, 0.33f);
        n->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_UP && n->dragging >= 0) {
        if (now_ms - n->last_move_ms > 180) n->vel[n->dragging] = 0.0f;
        n->dragging = -1;
    }
    return JQ_FG_NONE;
}
static int newton_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms) {
    jq_newton_fidget_t *n = &f->newton;
    float dt = (float)(dt_ms ? dt_ms : 33) / 1000.0f;
    if (dt > 0.05f) dt = 0.05f;
    const float g_over_l = 9.8f / 1.05f; /* periodo ~2s, ritmo do reel */
    int steps = 4;
    float h = dt / (float)steps;
    int ev = JQ_FG_NONE;
    for (int s = 0; s < steps; s++) {
        for (int i = 0; i < JQ_NEWTON_BALLS; i++) {
            if (i == n->dragging) continue;
            n->vel[i] += -g_over_l * sinf(n->theta[i]) * h;
            n->vel[i] *= expf(-h / 25.0f); /* atrito bem leve */
            n->theta[i] += n->vel[i] * h;
        }
        /* colisoes entre vizinhas: troca de velocidade (elastica) */
        for (int i = 0; i + 1 < JQ_NEWTON_BALLS; i++) {
            float ax, ay, bx, by;
            jq_newton_ball_pos(f, i, &ax, &ay);
            jq_newton_ball_pos(f, i + 1, &bx, &by);
            float dx = bx - ax, dy = by - ay;
            float d2 = dx * dx + dy * dy;
            float min_d = 2.0f * JQ_NEWTON_R - 0.5f;
            if (d2 >= min_d * min_d) continue;
            /* velocidade tangencial projetada na linha dos centros */
            float d = sqrtf(d2 > 0.01f ? d2 : 0.01f);
            float ux = dx / d, uy = dy / d;
            float vax = cosf(n->theta[i]) * n->vel[i] * JQ_NEWTON_LEN;
            float vay = -sinf(n->theta[i]) * n->vel[i] * JQ_NEWTON_LEN;
            float vbx = cosf(n->theta[i + 1]) * n->vel[i + 1] * JQ_NEWTON_LEN;
            float vby = -sinf(n->theta[i + 1]) * n->vel[i + 1] * JQ_NEWTON_LEN;
            float rel = (vax - vbx) * ux + (vay - vby) * uy;
            if (rel <= 4.0f) continue; /* nao estao se aproximando */
            if (i != n->dragging && i + 1 != n->dragging) {
                float tmp = n->vel[i];
                n->vel[i] = n->vel[i + 1];
                n->vel[i + 1] = tmp;
            }
            /* separa o encosto pra nao grudar */
            float push = (min_d - d) / JQ_NEWTON_LEN * 0.5f;
            if (i != n->dragging) n->theta[i] -= push;
            if (i + 1 != n->dragging) n->theta[i + 1] += push;
            if (rel > 55.0f && now_ms - n->last_tec_ms > 90) {
                n->tec_total++;
                n->last_tec_ms = now_ms;
                n->last_impact = clampf(rel / 420.0f, 0.15f, 1.0f);
                ev |= JQ_FG_TEC | JQ_FG_CLICK;
            }
        }
    }
    return ev;
}

/* --- bolhas livres: sobem balancando, toque estoura, nasce outra --- */
static void freebubble_respawn(jq_fidgets_t *f, jq_freebubble_t *b) {
    uint32_t r1 = fg_rng(&f->freebubbles.rng);
    uint32_t r2 = fg_rng(&f->freebubbles.rng);
    b->r = 9.0f + (float)(r1 % 17);
    b->x = 26.0f + (float)(r2 % 181);
    b->y = 233.0f + b->r + (float)(r1 % 30);
    b->vy = 14.0f + (float)((r2 >> 8) % 16);
    b->wobble_phase = (float)(r1 % 628) / 100.0f;
    b->state = 0;
}
int jq_freebubbles_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y,
                         uint32_t now_ms) {
    jq_freebubbles_fidget_t *fb = &f->freebubbles;
    f->last_touch_ms = now_ms;
    if (ph == JQ_TOUCH_UP) return JQ_FG_NONE;
    int ev = JQ_FG_NONE;
    for (int i = 0; i < JQ_FREEBUBBLE_MAX; i++) {
        jq_freebubble_t *b = &fb->bubbles[i];
        if (b->state != 0) continue;
        float dx = (float)x - b->x, dy = (float)y - b->y;
        float rr = b->r + 6.0f;
        if (dx * dx + dy * dy <= rr * rr) {
            b->state = 1;
            b->since_ms = now_ms;
            fb->popped_total++;
            fb->last_pop_ms = now_ms;
            ev |= JQ_FG_POP;
        }
    }
    return ev;
}
static void freebubbles_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms) {
    jq_freebubbles_fidget_t *fb = &f->freebubbles;
    float dt = (float)(dt_ms ? dt_ms : 33) / 1000.0f;
    for (int i = 0; i < JQ_FREEBUBBLE_MAX; i++) {
        jq_freebubble_t *b = &fb->bubbles[i];
        if (b->state == 1) {
            if (now_ms - b->since_ms > JQ_FREEBUBBLE_POP_MS)
                freebubble_respawn(f, b);
            continue;
        }
        b->y -= b->vy * dt;
        b->wobble_phase += dt * 1.7f;
        b->x += sinf(b->wobble_phase) * 7.0f * dt; /* balanco lateral */
        if (b->x < 14.0f) b->x = 14.0f;
        if (b->x > 219.0f) b->x = 219.0f;
        if (b->y < -b->r - 4.0f) freebubble_respawn(f, b);
    }
}

/* --- figurinha sobre o disco: girar com o dedo roda o disco,
 * ticks giram junto, tec a cada tick, dino anda sobre a borda --- */
int jq_dino_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y,
                  uint32_t now_ms) {
    jq_dino_fidget_t *dn = &f->dino;
    f->last_touch_ms = now_ms;
    float ang;
    if (ph == JQ_TOUCH_DOWN) {
        if (!touch_angle(x, y, JQ_DINO_CX, JQ_DINO_CY, &ang))
            return JQ_FG_NONE;
        dn->dragging = true;
        dn->last_touch_angle = ang;
        dn->last_move_ms = now_ms;
        return JQ_FG_CLICK;
    }
    if (ph == JQ_TOUCH_MOVE && dn->dragging) {
        if (!touch_angle(x, y, JQ_DINO_CX, JQ_DINO_CY, &ang))
            return JQ_FG_NONE;
        float delta = wrap_pi(ang - dn->last_touch_angle);
        uint32_t dt = now_ms - dn->last_move_ms;
        dn->angle += delta;
        dn->walk_phase += fabsf(delta) * 6.0f;
        if (dt > 0) {
            float fv = delta * 1000.0f / (float)dt;
            dn->vel += (clampf(fv, -18.0f, 18.0f) - dn->vel) * 0.5f;
        }
        dn->last_touch_angle = ang;
        dn->last_move_ms = now_ms;
        return JQ_FG_NONE;
    }
    if (ph == JQ_TOUCH_UP && dn->dragging) {
        dn->dragging = false;
        if (now_ms - dn->last_move_ms > 180) dn->vel *= 0.25f;
    }
    return JQ_FG_NONE;
}
static int dino_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms) {
    jq_dino_fidget_t *dn = &f->dino;
    float dt = (float)(dt_ms ? dt_ms : 33) / 1000.0f;
    if (!dn->dragging && dn->vel != 0.0f) {
        dn->angle += dn->vel * dt;
        dn->walk_phase += fabsf(dn->vel) * dt * 6.0f;
        dn->vel *= expf(-dt / 1.8f); /* inercia curta, igual catraca */
        float dry = 1.1f * dt;
        if (dn->vel > dry) dn->vel -= dry;
        else if (dn->vel < -dry) dn->vel += dry;
        else dn->vel = 0.0f;
        if (fabsf(dn->vel) < 0.04f) dn->vel = 0.0f;
    }
    int ev = JQ_FG_NONE;
    int tick = (int)floorf(dn->angle * (float)JQ_DINO_TICKS / (2.0f * JQ_PI));
    if (tick != dn->tick_index) {
        int crossed = tick - dn->tick_index;
        if (crossed < 0) crossed = -crossed;
        dn->tick_index = tick;
        dn->tec_total += crossed;
        dn->last_tec_ms = now_ms;
        ev |= JQ_FG_TEC;
        if (crossed >= 3) ev |= JQ_FG_BUZZ;
    }
    return ev;
}
