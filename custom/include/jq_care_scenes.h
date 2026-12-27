/* Cenas proprias de cuidado: Comer, Banho, Saude e Dormir.
 * Logica pura da interacao; o renderer desenha e aplica o evento no
 * nucleo quando a cena devolve JQ_CARE_ACT_REWARD. A recompensa sai
 * uma unica vez por entrada na cena (sem farm tocando repetido).
 *
 * Comer tem cardapio variado (pedido do Ti, 27/12/2026): cada
 * entrada sorteia uma comida diferente da anterior e cada toque e
 * uma bocada (JQ_CARE_ACT_BITE dispara a animacao/som no renderer). */
#pragma once
#include <stdint.h>

typedef enum {
    JQ_CARE_SCENE_COMER = 0,
    JQ_CARE_SCENE_BANHO,
    JQ_CARE_SCENE_SAUDE,
    JQ_CARE_SCENE_DORMIR
} jq_care_scene_kind_t;

enum {
    JQ_CARE_ACT_NONE = 0,
    JQ_CARE_ACT_REWARD = 1 << 0, /* aplicar evento da acao + salvar */
    JQ_CARE_ACT_RETURN = 1 << 1, /* voltar pra tela Cuidar */
    JQ_CARE_ACT_WAKE = 1 << 2,   /* acordar (so Dormir) */
    JQ_CARE_ACT_BITE = 1 << 3    /* bocada: animacao + som de nhac */
};

#define JQ_CARE_COMER_BOCADAS 4
#define JQ_CARE_BANHO_META 100
#define JQ_CARE_BITE_MS 850 /* duracao da animacao de uma bocada */

typedef enum {
    JQ_FOOD_TORTA = 0,   /* fatia com recheio e cereja (a estrela) */
    JQ_FOOD_JABUTICABA,  /* tigela de jabuticabas */
    JQ_FOOD_BOLO,        /* bolo de cenoura com cobertura */
    JQ_FOOD_MELANCIA,    /* fatia de melancia */
    JQ_FOOD_SANDUICHE,
    JQ_FOOD_COXINHA,
    JQ_FOOD_COUNT
} jq_food_t;

static inline const char *jq_food_name(jq_food_t f) {
    static const char *const NAME[JQ_FOOD_COUNT] = {
        "TORTA", "JABUTICABA", "BOLO DE CENOURA",
        "MELANCIA", "SANDUICHE", "COXINHA"
    };
    return NAME[f >= 0 && f < JQ_FOOD_COUNT ? f : JQ_FOOD_TORTA];
}

/* Sorteia a comida da proxima entrada: deterministico pela seed e
 * nunca igual a anterior (last < 0 = nenhuma ainda, vale qualquer). */
static inline jq_food_t jq_food_pick(uint32_t seed, int last) {
    uint32_t x = seed ? seed : 0x9E3779B9u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5; /* xorshift32 */
    int n = (int)(x % (uint32_t)JQ_FOOD_COUNT);
    if (n == last) n = (n + 1 + (int)((x >> 8) % (JQ_FOOD_COUNT - 1)))
                        % JQ_FOOD_COUNT;
    return (jq_food_t)n;
}

/* Banho: grade de espuma que a escova pinta onde passa, bolhas que
 * nascem da espuma, sobem e estouram (ploc), e enxague no fim. */
#define JQ_BATH_FOAM_COLS 8
#define JQ_BATH_FOAM_ROWS 5
#define JQ_BATH_BUBBLES 12
#define JQ_BATH_RINSE_MS 1400

typedef struct {
    int x, y, r;
    int state;  /* 0 livre, 1 subindo, 2 estourando (anelzinho) */
    int age_ms;
} jq_bath_bubble_t;

typedef struct {
    jq_care_scene_kind_t kind;
    int progress; /* bocadas (comer) ou 0..100 (banho/saude) */
    int done;
    int rewarded;
    jq_food_t food; /* cardapio da cena Comer */
    int bite_ms;    /* ms desde a ultima bocada; <0 = parado */
    /* estado do Banho */
    int brush_x, brush_y, brush_on; /* escovinha seguindo o dedo */
    uint8_t foam[JQ_BATH_FOAM_ROWS][JQ_BATH_FOAM_COLS]; /* 0..3 */
    jq_bath_bubble_t bubbles[JQ_BATH_BUBBLES];
    int bubble_spawn_ms;
    int rinse_ms;   /* <0 sem enxague; conta apos concluir */
    uint32_t rng;
} jq_care_scene_t;

/* Centro da celula de espuma (grade sobre Juquinha/banheira). */
static inline int jq_bath_foam_cx(int col) { return 56 + col * 17; }
static inline int jq_bath_foam_cy(int row) { return 86 + row * 20; }

static inline void jq_care_scene_start_food(jq_care_scene_t *s,
                                            jq_care_scene_kind_t kind,
                                            jq_food_t food) {
    s->kind = kind;
    s->progress = 0;
    s->done = 0;
    s->rewarded = 0;
    s->food = food >= 0 && food < JQ_FOOD_COUNT ? food : JQ_FOOD_TORTA;
    s->bite_ms = -1;
    s->brush_x = 116; s->brush_y = 120; s->brush_on = 0;
    for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
        for (int c = 0; c < JQ_BATH_FOAM_COLS; c++) s->foam[r][c] = 0;
    for (int i = 0; i < JQ_BATH_BUBBLES; i++) s->bubbles[i].state = 0;
    s->bubble_spawn_ms = 0;
    s->rinse_ms = -1;
    s->rng = 0xB17A0u ^ (uint32_t)(kind + 1) * 2654435761u;
}

static inline void jq_care_scene_start(jq_care_scene_t *s,
                                       jq_care_scene_kind_t kind) {
    jq_care_scene_start_food(s, kind, JQ_FOOD_TORTA);
}

static inline uint32_t jq_care_rand(jq_care_scene_t *s) {
    uint32_t x = s->rng ? s->rng : 0x9E3779B9u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    s->rng = x;
    return x;
}

/* Avanca as animacoes da cena (renderer chama por frame): bocada do
 * Comer; bolhas e enxague do Banho. */
static inline void jq_care_scene_tick(jq_care_scene_t *s, uint32_t dt_ms) {
    if (s->bite_ms >= 0) {
        s->bite_ms += (int)dt_ms;
        if (s->bite_ms >= JQ_CARE_BITE_MS) s->bite_ms = -1;
    }
    if (s->kind != JQ_CARE_SCENE_BANHO) return;
    if (s->rinse_ms >= 0 && s->rinse_ms < JQ_BATH_RINSE_MS + 2000)
        s->rinse_ms += (int)dt_ms;
    /* bolhas nascem da espuma (ou da agua) e sobem */
    s->bubble_spawn_ms -= (int)dt_ms;
    int foam_total = 0;
    for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
        for (int c = 0; c < JQ_BATH_FOAM_COLS; c++) foam_total += s->foam[r][c];
    if (s->bubble_spawn_ms <= 0 && (foam_total > 0 || s->progress > 10)) {
        s->bubble_spawn_ms = 380 + (int)(jq_care_rand(s) % 320);
        for (int i = 0; i < JQ_BATH_BUBBLES; i++) {
            if (s->bubbles[i].state) continue;
            int col = (int)(jq_care_rand(s) % JQ_BATH_FOAM_COLS);
            int row = (int)(jq_care_rand(s) % JQ_BATH_FOAM_ROWS);
            s->bubbles[i].x = jq_bath_foam_cx(col)
                            + (int)(jq_care_rand(s) % 13) - 6;
            s->bubbles[i].y = jq_bath_foam_cy(row);
            s->bubbles[i].r = 3 + (int)(jq_care_rand(s) % 4);
            s->bubbles[i].state = 1;
            s->bubbles[i].age_ms = 0;
            break;
        }
    }
    for (int i = 0; i < JQ_BATH_BUBBLES; i++) {
        jq_bath_bubble_t *b = &s->bubbles[i];
        if (!b->state) continue;
        b->age_ms += (int)dt_ms;
        if (b->state == 1) {
            b->y -= (int)((22 + b->r * 5) * (int)dt_ms / 1000);
            if (b->y <= 58) { b->state = 2; b->age_ms = 0; } /* ploc */
        } else if (b->age_ms >= 240) {
            b->state = 0; /* anelzinho some depois de estourar */
        }
    }
}

/* Escova na posicao do dedo: pinta espuma nas celulas por onde passa
 * (montinho cresce ate 3). Retorna quantas celulas cresceram. */
static inline int jq_care_bath_brush(jq_care_scene_t *s, int x, int y,
                                     int down) {
    if (s->kind != JQ_CARE_SCENE_BANHO) return 0;
    s->brush_x = x; s->brush_y = y; s->brush_on = down;
    if (!down || s->done) return 0;
    int grew = 0;
    for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
        for (int c = 0; c < JQ_BATH_FOAM_COLS; c++) {
            int dx = x - jq_bath_foam_cx(c), dy = y - jq_bath_foam_cy(r);
            if (dx * dx + dy * dy <= 20 * 20 && s->foam[r][c] < 3) {
                s->foam[r][c]++;
                grew++;
            }
        }
    return grew;
}

/* Toque numa bolha subindo: estoura (anelzinho). 1 se estourou. */
static inline int jq_care_bath_pop_at(jq_care_scene_t *s, int x, int y) {
    if (s->kind != JQ_CARE_SCENE_BANHO) return 0;
    for (int i = 0; i < JQ_BATH_BUBBLES; i++) {
        jq_bath_bubble_t *b = &s->bubbles[i];
        if (b->state != 1) continue;
        int dx = x - b->x, dy = y - b->y, rr = b->r + 7;
        if (dx * dx + dy * dy <= rr * rr) {
            b->state = 2; b->age_ms = 0;
            return 1;
        }
    }
    return 0;
}

/* Fase da bocada 0..1, ou -1 se nao esta comendo agora. */
static inline float jq_care_bite_phase(const jq_care_scene_t *s) {
    if (s->bite_ms < 0) return -1.0f;
    return (float)s->bite_ms / (float)JQ_CARE_BITE_MS;
}

static inline int jq_care_scene_finish(jq_care_scene_t *s) {
    s->done = 1;
    if (s->kind == JQ_CARE_SCENE_BANHO) s->rinse_ms = 0; /* enxague */
    if (s->rewarded) return JQ_CARE_ACT_NONE;
    s->rewarded = 1;
    return JQ_CARE_ACT_REWARD;
}

/* Toque na cena. Depois de concluida, o proximo toque volta pra Cuidar
 * (sem recompensar de novo). Dormir: toque acorda e volta. */
static inline int jq_care_scene_tap(jq_care_scene_t *s) {
    if (s->kind == JQ_CARE_SCENE_DORMIR)
        return JQ_CARE_ACT_WAKE | JQ_CARE_ACT_RETURN;
    if (s->done) return JQ_CARE_ACT_RETURN;
    switch (s->kind) {
    case JQ_CARE_SCENE_COMER:
        s->bite_ms = 0; /* dispara a animacao da bocada */
        if (++s->progress >= JQ_CARE_COMER_BOCADAS)
            return JQ_CARE_ACT_BITE | jq_care_scene_finish(s);
        return JQ_CARE_ACT_BITE;
    case JQ_CARE_SCENE_BANHO:
        s->progress += 12;
        if (s->progress >= JQ_CARE_BANHO_META) {
            s->progress = JQ_CARE_BANHO_META;
            return jq_care_scene_finish(s);
        }
        return JQ_CARE_ACT_NONE;
    case JQ_CARE_SCENE_SAUDE:
        s->progress = 100;
        return jq_care_scene_finish(s);
    default:
        return JQ_CARE_ACT_NONE;
    }
}

/* Esfregar no Banho: distancia arrastada (px logicos) vira espuma.
 * Nas outras cenas nao faz nada. */
static inline int jq_care_scene_scrub(jq_care_scene_t *s, int dist_px) {
    if (s->kind != JQ_CARE_SCENE_BANHO || s->done || dist_px <= 0)
        return JQ_CARE_ACT_NONE;
    s->progress += dist_px / 3 + 1;
    if (s->progress >= JQ_CARE_BANHO_META) {
        s->progress = JQ_CARE_BANHO_META;
        return jq_care_scene_finish(s);
    }
    return JQ_CARE_ACT_NONE;
}
