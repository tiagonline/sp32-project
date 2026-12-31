/* Cenas proprias de cuidado: Comer, Banho, Saude e Dormir.
 * Logica pura da interacao; o renderer desenha e aplica o evento no
 * nucleo quando a cena devolve JQ_CARE_ACT_REWARD. A recompensa sai
 * uma unica vez por entrada na cena (sem farm tocando repetido).
 *
 * Comer tem cardapio variado (pedido do Ti, 27/12/2026): cada
 * entrada sorteia uma comida diferente da anterior e cada toque e
 * uma bocada (JQ_CARE_ACT_BITE dispara a animacao/som no renderer).
 *
 * Comer interativo (30/12/2026, mockup do Antigravity aprovado no
 * conceito): 3 pratos embaixo rodiziando entre as 6 comidas,
 * arrastar ate a boca, +11 de saciedade por bocada (evento separado
 * JQ_EV_BITE no nucleo; JQ_EV_FEED=+45 continua intacto), recusa
 * acima de 90, dor de barriga ao insistir e anti-farm ate a fome
 * voltar. O toque simples antigo continua valendo como compat. */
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
    JQ_CARE_ACT_BITE = 1 << 3,   /* bocada: animacao + som de nhac */
    JQ_CARE_ACT_REFUSE = 1 << 4, /* cheio: vira a cara, patinha barra */
    JQ_CARE_ACT_BELLYACHE = 1 << 5, /* insistiu cheio: saude -10 */
    JQ_CARE_ACT_WIGGLE = 1 << 6, /* toque rapido: prato balanca */
    JQ_CARE_ACT_CHARME = 1 << 7, /* puto fazendo charme, sem bocada */
    JQ_CARE_ACT_FAVORITE = 1 << 8, /* bocada no prato favorito do dia */
    JQ_CARE_ACT_RETURN_FOOD = 1 << 9 /* soltou longe: comida volta */
};

#define JQ_CARE_COMER_BOCADAS 4
#define JQ_CARE_BANHO_META 100
#define JQ_CARE_BITE_MS 850 /* duracao da animacao de uma bocada */
#define JQ_COMER_PLATES 3
#define JQ_COMER_FULL_ABOVE 90 /* recusa com saciedade acima disto */
#define JQ_COMER_HUNGRY_DROP 20 /* anti-farm libera apos cair isto */
#define JQ_COMER_REFUSE_MS 1500
#define JQ_COMER_WIGGLE_MS 450
/* Geometria logica 233x233 compartilhada logica/renderer/toque. */
#define JQ_COMER_PLATE_Y 190
#define JQ_COMER_PLATE_R 32
#define JQ_COMER_MOUTH_X 116
#define JQ_COMER_MOUTH_Y 124
#define JQ_COMER_MOUTH_R 38
static inline int jq_comer_plate_x(int slot) {
    return slot <= 0 ? 52 : slot == 1 ? 116 : 180;
}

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

/* Trio de pratos da cena Comer: 3 comidas distintas sorteadas pela
 * seed, nunca a mesma sequencia da entrada anterior (prev invalido
 * = primeira entrada, vale qualquer trio). */
static inline void jq_food_trio_pick(uint32_t seed, const int prev[3],
                                     jq_food_t out[3]) {
    int perm[JQ_FOOD_COUNT];
    for (int i = 0; i < JQ_FOOD_COUNT; i++) perm[i] = i;
    uint32_t x = seed ? seed : 0x9E3779B9u;
    for (int i = JQ_FOOD_COUNT - 1; i > 0; i--) { /* Fisher-Yates */
        x ^= x << 13; x ^= x >> 17; x ^= x << 5;
        int j = (int)(x % (uint32_t)(i + 1));
        int t = perm[i]; perm[i] = perm[j]; perm[j] = t;
    }
    int base = 0;
    if (prev && perm[0] == prev[0] && perm[1] == prev[1]
        && perm[2] == prev[2])
        base = 3; /* outra metade: sequencia necessariamente difere */
    for (int i = 0; i < 3; i++) out[i] = (jq_food_t)perm[base + i];
}

/* Prato favorito do dia: deterministico pela data (seed do dia). */
static inline jq_food_t jq_food_favorite(uint32_t day_seed) {
    return (jq_food_t)(day_seed % (uint32_t)JQ_FOOD_COUNT);
}

typedef enum {
    JQ_COMER_NORMAL = 0,
    JQ_COMER_CAFE,  /* manha: luz dourada + canequinha */
    JQ_COMER_JANTA  /* noite: paleta noturna */
} jq_comer_period_t;

static inline jq_comer_period_t jq_comer_period(int hour) {
    if (hour >= 5 && hour <= 10) return JQ_COMER_CAFE;
    if (hour >= 18 && hour <= 23) return JQ_COMER_JANTA;
    return JQ_COMER_NORMAL;
}

/* Anti-farm da refeicao, fora da cena (sobrevive sair/reentrar na
 * sessao): bocadas parciais retomam de onde pararam e, depois das
 * 4, so libera outra refeicao quando a saciedade cair
 * JQ_COMER_HUNGRY_DROP pontos do nivel em que a refeicao fechou
 * (sem cooldown por relogio: e a fome que manda). */
typedef struct {
    int bites;        /* bocadas ja pagas nesta refeicao (0..4) */
    int paid;         /* refeicao fechada, aguardando a fome voltar */
    int paid_satiety; /* saciedade ao fechar a refeicao */
} jq_comer_meal_t;

static inline void jq_comer_meal_update(jq_comer_meal_t *m, int satiety) {
    if (m->paid && satiety <= m->paid_satiety - JQ_COMER_HUNGRY_DROP) {
        m->paid = 0;
        m->bites = 0;
        m->paid_satiety = 0;
    }
}
static inline int jq_comer_meal_blocked(const jq_comer_meal_t *m,
                                        int satiety) {
    return m->paid && satiety > m->paid_satiety - JQ_COMER_HUNGRY_DROP;
}
/* Registra uma bocada paga (+11 ja aplicado no nucleo). */
static inline void jq_comer_meal_bite(jq_comer_meal_t *m, int satiety) {
    if (m->bites < JQ_CARE_COMER_BOCADAS) m->bites++;
    if (m->bites >= JQ_CARE_COMER_BOCADAS) {
        m->paid = 1;
        m->paid_satiety = satiety;
    }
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
    jq_food_t food; /* ultima comida atacada (migalhas/nome) */
    int bite_ms;    /* ms desde a ultima bocada; <0 = parado */
    /* estado do Comer interativo */
    jq_food_t plates[JQ_COMER_PLATES]; /* os 3 pratos embaixo */
    jq_food_t favorite;                /* prato favorito do dia */
    jq_comer_period_t period;          /* cafe / normal / janta */
    int angry_charme;   /* entrou puto: faz charme antes de comer */
    int charme_done;    /* ja fez o charme nesta entrada */
    int meal_blocked;   /* anti-farm: refeicao paga, fome nao voltou */
    int drag_slot;      /* prato sendo arrastado; -1 = nenhum */
    int drag_x, drag_y;         /* posicao atual do dedo/comida */
    int drag_from_x, drag_from_y; /* onde o arrasto comecou */
    int wiggle_slot, wiggle_ms; /* prato balancando (toque rapido) */
    int refuse_ms;      /* ms desde a recusa; <0 = sem recusa */
    int refused_once;   /* ja recusou nesta entrada (insistir = dor) */
    int belly_ms;       /* ms desde a dor de barriga; <0 = sem dor */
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
    for (int i = 0; i < JQ_COMER_PLATES; i++)
        s->plates[i] = (jq_food_t)((s->food + i) % JQ_FOOD_COUNT);
    s->favorite = s->food;
    s->period = JQ_COMER_NORMAL;
    s->angry_charme = 0;
    s->charme_done = 0;
    s->meal_blocked = 0;
    s->drag_slot = -1;
    s->drag_x = s->drag_y = s->drag_from_x = s->drag_from_y = 0;
    s->wiggle_slot = -1;
    s->wiggle_ms = -1;
    s->refuse_ms = -1;
    s->refused_once = 0;
    s->belly_ms = -1;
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

/* Entrada na cena Comer interativa: trio, favorito, periodo, humor
 * e retomada da refeicao (progress = bocadas ja pagas; bloqueada
 * pelo anti-farm entra satisfeita, sem arrastar). */
static inline void jq_care_scene_start_comer(
        jq_care_scene_t *s, const jq_food_t plates[3], jq_food_t favorite,
        jq_comer_period_t period, int angry_charme, int resume_bites,
        int meal_blocked) {
    jq_care_scene_start_food(s, JQ_CARE_SCENE_COMER, plates[0]);
    for (int i = 0; i < JQ_COMER_PLATES; i++)
        s->plates[i] = plates[i] >= 0 && plates[i] < JQ_FOOD_COUNT
                           ? plates[i] : JQ_FOOD_TORTA;
    s->food = s->plates[1];
    s->favorite = favorite >= 0 && favorite < JQ_FOOD_COUNT
                      ? favorite : JQ_FOOD_TORTA;
    s->period = period;
    s->angry_charme = angry_charme != 0;
    s->meal_blocked = meal_blocked != 0;
    s->progress = resume_bites < 0 ? 0
                : resume_bites > JQ_CARE_COMER_BOCADAS
                      ? JQ_CARE_COMER_BOCADAS : resume_bites;
    if (s->meal_blocked || s->progress >= JQ_CARE_COMER_BOCADAS) {
        s->done = 1;
        s->rewarded = 1; /* nada a pagar de novo */
    }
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
    if (s->refuse_ms >= 0) {
        s->refuse_ms += (int)dt_ms;
        if (s->refuse_ms >= JQ_COMER_REFUSE_MS) s->refuse_ms = -1;
    }
    if (s->wiggle_ms >= 0) {
        s->wiggle_ms += (int)dt_ms;
        if (s->wiggle_ms >= JQ_COMER_WIGGLE_MS) {
            s->wiggle_ms = -1;
            s->wiggle_slot = -1;
        }
    }
    if (s->belly_ms >= 0) s->belly_ms += (int)dt_ms;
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

/* ---- Comer interativo: arrastar o prato ate a boca ---- */
/* Pressionar num prato comeca o arrasto. Retorna o slot ou -1. */
static inline int jq_care_comer_press(jq_care_scene_t *s, int x, int y) {
    if (s->kind != JQ_CARE_SCENE_COMER || s->done || s->belly_ms >= 0)
        return -1;
    for (int i = 0; i < JQ_COMER_PLATES; i++) {
        int dx = x - jq_comer_plate_x(i), dy = y - JQ_COMER_PLATE_Y;
        if (dx * dx + dy * dy <= JQ_COMER_PLATE_R * JQ_COMER_PLATE_R) {
            s->drag_slot = i;
            s->drag_x = s->drag_from_x = x;
            s->drag_y = s->drag_from_y = y;
            s->food = s->plates[i];
            return i;
        }
    }
    return -1;
}
static inline void jq_care_comer_move(jq_care_scene_t *s, int x, int y) {
    if (s->drag_slot < 0) return;
    s->drag_x = x;
    s->drag_y = y;
}
/* Soltar: toque rapido balanca o prato; longe da boca a comida
 * volta sem gastar bocada; na boca, recusa/charme/bocada conforme
 * a saciedade. BITE = aplicar JQ_EV_BITE (+11) no nucleo;
 * BELLYACHE = JQ_EV_BELLYACHE (-10 saude), uma vez por entrada. */
static inline int jq_care_comer_release(jq_care_scene_t *s, int x, int y,
                                        int satiety) {
    if (s->kind != JQ_CARE_SCENE_COMER || s->drag_slot < 0)
        return JQ_CARE_ACT_NONE;
    int slot = s->drag_slot;
    s->drag_slot = -1;
    int mdx = x - s->drag_from_x, mdy = y - s->drag_from_y;
    if (mdx * mdx + mdy * mdy < 8 * 8) { /* toque rapido: ensina */
        s->wiggle_slot = slot;
        s->wiggle_ms = 0;
        return JQ_CARE_ACT_WIGGLE;
    }
    int dx = x - JQ_COMER_MOUTH_X, dy = y - JQ_COMER_MOUTH_Y;
    if (dx * dx + dy * dy > JQ_COMER_MOUTH_R * JQ_COMER_MOUTH_R)
        return JQ_CARE_ACT_RETURN_FOOD;
    s->food = s->plates[slot];
    if (satiety > JQ_COMER_FULL_ABOVE || s->meal_blocked) {
        if (s->refused_once && satiety > JQ_COMER_FULL_ABOVE
            && s->belly_ms < 0) { /* insistiu depois da recusa */
            s->belly_ms = 0;
            s->done = 1;
            return JQ_CARE_ACT_BELLYACHE;
        }
        s->refused_once = 1;
        s->refuse_ms = 0;
        return JQ_CARE_ACT_REFUSE;
    }
    if (s->angry_charme && !s->charme_done
        && s->food != s->favorite) { /* puto: charme antes de ceder */
        s->charme_done = 1;
        s->refuse_ms = 0;
        return JQ_CARE_ACT_CHARME;
    }
    s->charme_done = 1;
    s->bite_ms = 0;
    int act = JQ_CARE_ACT_BITE;
    if (s->food == s->favorite) act |= JQ_CARE_ACT_FAVORITE;
    if (++s->progress >= JQ_CARE_COMER_BOCADAS) {
        s->done = 1;
        s->rewarded = 1;
        act |= JQ_CARE_ACT_REWARD; /* refeicao fechada (sem +45) */
    }
    return act;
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
