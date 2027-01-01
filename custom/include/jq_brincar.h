/* Cena Brincar interativa (mockup aprovado 01/01/2027): logica pura.
 * Ultima das 6 cenas do Cuidar. Tres brincadeiras em carta (bola pra
 * buscar no pomar, cabo de guerra e o Pega a Jabuticaba que ja
 * existia), gesto que nao da pra errar (pensado pra 4 anos), recusa
 * deitado com energia < 20 e anti-farm de sessao: paga so no fim da
 * jogada (JQ_EV_PLAY_TURN, evento novo; JQ_EV_PLAY intacto) e sair/
 * voltar mantem etapa, contador e partida sem pagar de novo.
 * Chuva vira dentro de casa (bola de meia, escorregao no tapete);
 * o tempo mudando no meio so troca depois da jogada. Sessao em RAM,
 * o save nao muda. O renderer desenha (corpo novo sem sprite novo:
 * costas sem rosto, galope estica-e-achata, deitado achatado) e
 * aplica o pagamento. */
#ifndef JQ_BRINCAR_H
#define JQ_BRINCAR_H

#include <stdint.h>
#include <string.h>
#include "jq_games.h"

#define JQ_BRINCAR_CARD_X0 40
#define JQ_BRINCAR_CARD_DX 53
#define JQ_BRINCAR_CARD_Y 164
#define JQ_BRINCAR_CARD_W 46
#define JQ_BRINCAR_CARD_H 36
#define JQ_BRINCAR_LIMITE 10        /* 10a jogada: festa e deita */
#define JQ_BRINCAR_RESET_MS 1800000u /* 30 min sem brincar zera */
#define JQ_BRINCAR_CABO_MS 3000      /* puxada somada pras 3 estrelas */
#define JQ_BRINCAR_LANCAR_MS 500
#define JQ_BRINCAR_CORRER_MS 1600
#define JQ_BRINCAR_CORRER_FRACO_MS 1100
#define JQ_BRINCAR_PEGOU_MS 700
#define JQ_BRINCAR_ENTREGOU_MS 1400
#define JQ_BRINCAR_CABO_FIM_MS 1400
#define JQ_BRINCAR_FESTA_MS 2200
#define JQ_BRINCAR_NHAC_MS 450       /* fruta voando ate a boca */

typedef enum {
    JQ_BRINCAR_BOLA = 0, JQ_BRINCAR_CORDA, JQ_BRINCAR_FRUTA,
    JQ_BRINCAR_TOOL_COUNT
} jq_brincar_tool_t;

typedef enum {
    JQ_BRINCAR_ESPERANDO = 0, /* cartas na tela, quica olhando */
    JQ_BRINCAR_LANCANDO,      /* bola voando pra longe */
    JQ_BRINCAR_CORRENDO,      /* de costas, encolhendo, poeira */
    JQ_BRINCAR_PEGOU,         /* vira de frente la longe, bola na boca */
    JQ_BRINCAR_VOLTANDO,      /* cresce e quica (chuva: escorrega) */
    JQ_BRINCAR_ENTREGOU,      /* pulo, coracoes, +2/-2 */
    JQ_BRINCAR_CABO,          /* segurar o punho e puxar */
    JQ_BRINCAR_CABO_FIM,      /* corda escapa, quase cai e ri */
    JQ_BRINCAR_FRUTA_JOGO,    /* Pega a Jabuticaba (jq_catch_*) */
    JQ_BRINCAR_FRUTA_FIM,     /* placar da partida */
    JQ_BRINCAR_FESTA,         /* 10a jogada: que farra! */
    JQ_BRINCAR_CANSADO        /* deitado: festa ou energia < 20 */
} jq_brincar_mode_t;

/* Acoes pro renderer aplicar (flags). */
enum {
    JQ_BRINCAR_ACT_NONE = 0,
    JQ_BRINCAR_ACT_PAY = 1,    /* JQ_EV_PLAY_TURN x pay_turns */
    JQ_BRINCAR_ACT_LAUNCH = 2, /* bola lancada (peteleco/toque) */
    JQ_BRINCAR_ACT_STAR = 4,   /* estrela do cabo encheu */
    JQ_BRINCAR_ACT_NHAC = 8,   /* fruta tocada, voando pra boca */
    JQ_BRINCAR_ACT_FESTA = 16  /* entrou na festa da 10a jogada */
};

typedef struct {
    int initialized;
    int mode;           /* jq_brincar_mode_t */
    int mode_ms;        /* tempo no modo animado */
    int turns;          /* jogadas seguidas (festa na 10a) */
    uint32_t idle_ms;   /* sem brincar: 30 min zera o contador */
    int raining;        /* cenario travado da jogada atual */
    int recusa;         /* cansado por energia < 20 (vs pos-festa) */
    int pay_turns;      /* jogadas do ultimo ACT_PAY (1 ou 3) */
    /* bola */
    int drag_ball;      /* dedo empurrando a bola (peteleco) */
    int drag_x, drag_y, from_x, from_y;
    int fraco;          /* lance fraco: vai mais perto, busca igual */
    /* cabo de guerra */
    int cabo_ms;        /* puxada somada (soltar nao perde) */
    int cabo_hold;      /* dedo segurando o punho */
    int cabo_x, cabo_y; /* onde o dedo puxa */
    int cabo_stars;     /* estrelas ja cheias (som do renderer) */
    /* jabuticaba */
    jq_catch_t catch_game;
    int catch_active;   /* partida em andamento (retoma ao voltar) */
    int nhac_ms;        /* -1 = nenhuma fruta voando */
    int nhac_x, nhac_y; /* de onde a fruta voa */
    uint32_t seed;
} jq_brincar_t;

static inline void jq_brincar_init(jq_brincar_t *b) {
    memset(b, 0, sizeof *b);
    b->initialized = 1;
    b->mode = JQ_BRINCAR_ESPERANDO;
    b->nhac_ms = -1;
    b->seed = 7;
}
static inline int jq_brincar_card_at(int lx, int ly) {
    if (ly < JQ_BRINCAR_CARD_Y
        || ly >= JQ_BRINCAR_CARD_Y + JQ_BRINCAR_CARD_H)
        return -1;
    for (int i = 0; i < JQ_BRINCAR_TOOL_COUNT; i++) {
        int x = JQ_BRINCAR_CARD_X0 + i * JQ_BRINCAR_CARD_DX;
        if (lx >= x && lx < x + JQ_BRINCAR_CARD_W) return i;
    }
    return -1;
}
static inline int jq_brincar_card_cx(int i) {
    return JQ_BRINCAR_CARD_X0 + i * JQ_BRINCAR_CARD_DX
         + JQ_BRINCAR_CARD_W / 2;
}
/* Jogada em andamento: sair/voltar retoma, tempo nao troca o cenario. */
static inline int jq_brincar_busy(const jq_brincar_t *b) {
    return b->mode != JQ_BRINCAR_ESPERANDO
        && b->mode != JQ_BRINCAR_CANSADO;
}
static inline int jq_brincar_too_tired(int energy) { return energy < 20; }

/* Abre a cena: jogada no meio retoma de onde parou (anti-farm);
 * energia < 20 ou pos-festa abre deitado, sem custo nem punicao. */
static inline void jq_brincar_open(jq_brincar_t *b, int energy,
                                   int raining, uint32_t seed) {
    if (!b->initialized) jq_brincar_init(b);
    if (seed) b->seed ^= seed;
    b->drag_ball = 0;
    b->cabo_hold = 0;
    if (jq_brincar_busy(b)) return; /* mesma jogada continua */
    b->raining = raining;
    if (b->turns >= JQ_BRINCAR_LIMITE) {
        b->mode = JQ_BRINCAR_CANSADO;
        b->recusa = 0;
    } else if (jq_brincar_too_tired(energy)) {
        b->mode = JQ_BRINCAR_CANSADO;
        b->recusa = 1;
    } else {
        b->mode = JQ_BRINCAR_ESPERANDO;
        b->recusa = 0;
    }
    b->mode_ms = 0;
}
/* Dormir zera o contador das 10 jogadas. */
static inline void jq_brincar_sleep_reset(jq_brincar_t *b) {
    if (!b->initialized) return;
    b->turns = 0;
    b->idle_ms = 0;
    if (b->mode == JQ_BRINCAR_CANSADO && !b->recusa)
        b->mode = JQ_BRINCAR_ESPERANDO;
}

/* Fim de uma comemoracao: festa se bateu o limite, deitado se a
 * energia acabou, senao cartas de novo (cenario pode trocar). */
static inline int jq_brincar_next(jq_brincar_t *b, int energy,
                                  int raining) {
    b->mode_ms = 0;
    b->raining = raining;
    if (b->turns >= JQ_BRINCAR_LIMITE) {
        b->mode = JQ_BRINCAR_FESTA;
        return JQ_BRINCAR_ACT_FESTA;
    }
    if (jq_brincar_too_tired(energy)) {
        b->mode = JQ_BRINCAR_CANSADO;
        b->recusa = 1;
    } else {
        b->mode = JQ_BRINCAR_ESPERANDO;
        b->recusa = 0;
    }
    return JQ_BRINCAR_ACT_NONE;
}
/* Paga a jogada uma vez so, na transicao pro fim dela. */
static inline int jq_brincar_pay(jq_brincar_t *b, int turns) {
    b->turns += turns;
    b->idle_ms = 0;
    b->pay_turns = turns;
    return JQ_BRINCAR_ACT_PAY;
}

/* Pressionar: carta da bola pega pra peteleco, corda entra no cabo,
 * fruta entra na partida (nova ou retomada). No cabo, pressionar
 * segura o punho; na fruta, toque nela faz voar pra boca. */
static inline int jq_brincar_press(jq_brincar_t *b, int x, int y) {
    if (!b->initialized) jq_brincar_init(b);
    if (b->mode == JQ_BRINCAR_ESPERANDO) {
        int tool = jq_brincar_card_at(x, y);
        if (tool == JQ_BRINCAR_BOLA) {
            b->drag_ball = 1;
            b->drag_x = b->from_x = x;
            b->drag_y = b->from_y = y;
        } else if (tool == JQ_BRINCAR_CORDA) {
            b->mode = JQ_BRINCAR_CABO;
            b->mode_ms = 0;
            b->cabo_ms = 0;
            b->cabo_stars = 0;
            b->cabo_hold = 1;
            b->cabo_x = x; b->cabo_y = y;
        } else if (tool == JQ_BRINCAR_FRUTA) {
            if (!b->catch_active) {
                b->seed = b->seed * 1103515245u + 12345u;
                jq_catch_start(&b->catch_game, b->seed ^ 0x5eed);
                b->catch_active = 1;
                b->nhac_ms = -1;
            }
            b->mode = JQ_BRINCAR_FRUTA_JOGO;
            b->mode_ms = 0;
        }
        return JQ_BRINCAR_ACT_NONE;
    }
    if (b->mode == JQ_BRINCAR_CABO) {
        b->cabo_hold = 1;
        b->cabo_x = x; b->cabo_y = y;
        return JQ_BRINCAR_ACT_NONE;
    }
    if (b->mode == JQ_BRINCAR_FRUTA_JOGO && b->nhac_ms < 0
        && !jq_catch_done(&b->catch_game)) {
        int dx = x - b->catch_game.x, dy = y - (int)b->catch_game.y;
        if (dx * dx + dy * dy <= 22 * 22) {
            b->nhac_ms = 0;
            b->nhac_x = b->catch_game.x;
            b->nhac_y = (int)b->catch_game.y;
            return JQ_BRINCAR_ACT_NHAC;
        }
    }
    return JQ_BRINCAR_ACT_NONE;
}
static inline void jq_brincar_move(jq_brincar_t *b, int x, int y) {
    if (b->drag_ball) { b->drag_x = x; b->drag_y = y; }
    if (b->mode == JQ_BRINCAR_CABO && b->cabo_hold) {
        b->cabo_x = x; b->cabo_y = y;
    }
}
/* Soltar: bola lanca sempre (toque simples tambem; lance fraco vai
 * mais perto e ele busca igual). Cabo: soltar nao perde o puxado. */
static inline int jq_brincar_release(jq_brincar_t *b, int x, int y) {
    if (b->mode == JQ_BRINCAR_CABO) {
        b->cabo_hold = 0;
        return JQ_BRINCAR_ACT_NONE;
    }
    if (!b->drag_ball) return JQ_BRINCAR_ACT_NONE;
    b->drag_ball = 0;
    int up = b->from_y - y;              /* peteleco pra cima */
    int dx = x - b->from_x;
    if (dx < 0) dx = -dx;
    b->fraco = up < 26 && dx < 26;       /* toque simples = pertinho */
    b->mode = JQ_BRINCAR_LANCANDO;
    b->mode_ms = 0;
    return JQ_BRINCAR_ACT_LAUNCH;
}
/* Toque nos estados de espera: comemoracao/placar/festa avancam.
 * Devolve flags (festa pode nascer do placar). */
static inline int jq_brincar_tap(jq_brincar_t *b, int energy,
                                 int raining) {
    if (b->mode == JQ_BRINCAR_ENTREGOU
        || b->mode == JQ_BRINCAR_CABO_FIM
        || b->mode == JQ_BRINCAR_FRUTA_FIM)
        return jq_brincar_next(b, energy, raining);
    if (b->mode == JQ_BRINCAR_FESTA) {
        b->mode = JQ_BRINCAR_CANSADO;
        b->recusa = 0;
        b->mode_ms = 0;
        b->raining = raining;
    }
    return JQ_BRINCAR_ACT_NONE;
}

static inline int jq_brincar_correr_ms(const jq_brincar_t *b) {
    return b->fraco ? JQ_BRINCAR_CORRER_FRACO_MS : JQ_BRINCAR_CORRER_MS;
}
/* Escorregao: so na chuva, no fim da volta (patina no tapete). */
static inline int jq_brincar_slip(const jq_brincar_t *b) {
    return b->raining && b->mode == JQ_BRINCAR_VOLTANDO
        && b->mode_ms > jq_brincar_correr_ms(b) * 3 / 4;
}

/* Avanca a cena. Chamado sempre (dentro e fora): o contador das 10
 * zera apos 30 min sem brincar. energy/raining sao os de agora; o
 * cenario so troca fora de jogada. */
static inline int jq_brincar_tick(jq_brincar_t *b, uint32_t dt_ms,
                                  int energy, int raining) {
    int act = JQ_BRINCAR_ACT_NONE;
    if (!b->initialized) return act;
    if (!jq_brincar_busy(b)) {
        b->raining = raining;
        if (b->turns > 0) {
            b->idle_ms += dt_ms;
            if (b->idle_ms >= JQ_BRINCAR_RESET_MS) {
                b->turns = 0;
                b->idle_ms = 0;
                if (b->mode == JQ_BRINCAR_CANSADO && !b->recusa
                    && !jq_brincar_too_tired(energy)) {
                    b->mode = JQ_BRINCAR_ESPERANDO;
                    b->mode_ms = 0;
                }
            }
        }
        /* energia voltou (dormiu comeu?): deitado de recusa levanta */
        if (b->mode == JQ_BRINCAR_CANSADO && b->recusa
            && !jq_brincar_too_tired(energy)
            && b->turns < JQ_BRINCAR_LIMITE) {
            b->mode = JQ_BRINCAR_ESPERANDO;
            b->recusa = 0;
            b->mode_ms = 0;
        }
    }
    b->mode_ms += (int)dt_ms;
    switch (b->mode) {
    case JQ_BRINCAR_LANCANDO:
        if (b->mode_ms >= JQ_BRINCAR_LANCAR_MS) {
            b->mode = JQ_BRINCAR_CORRENDO;
            b->mode_ms = 0;
        }
        break;
    case JQ_BRINCAR_CORRENDO:
        if (b->mode_ms >= jq_brincar_correr_ms(b)) {
            b->mode = JQ_BRINCAR_PEGOU;
            b->mode_ms = 0;
        }
        break;
    case JQ_BRINCAR_PEGOU:
        if (b->mode_ms >= JQ_BRINCAR_PEGOU_MS) {
            b->mode = JQ_BRINCAR_VOLTANDO;
            b->mode_ms = 0;
        }
        break;
    case JQ_BRINCAR_VOLTANDO:
        if (b->mode_ms >= jq_brincar_correr_ms(b)) {
            b->mode = JQ_BRINCAR_ENTREGOU;
            b->mode_ms = 0;
            act |= jq_brincar_pay(b, 1);
        }
        break;
    case JQ_BRINCAR_ENTREGOU:
        if (b->mode_ms >= JQ_BRINCAR_ENTREGOU_MS)
            act |= jq_brincar_next(b, energy, raining);
        break;
    case JQ_BRINCAR_CABO:
        if (b->cabo_hold) {
            b->cabo_ms += (int)dt_ms;
            int stars = b->cabo_ms * 3 / JQ_BRINCAR_CABO_MS;
            if (stars > 3) stars = 3;
            if (stars > b->cabo_stars) {
                b->cabo_stars = stars;
                act |= JQ_BRINCAR_ACT_STAR;
            }
            if (b->cabo_ms >= JQ_BRINCAR_CABO_MS) {
                b->mode = JQ_BRINCAR_CABO_FIM;
                b->mode_ms = 0;
                b->cabo_hold = 0;
                act |= jq_brincar_pay(b, 1);
            }
        }
        break;
    case JQ_BRINCAR_CABO_FIM:
        if (b->mode_ms >= JQ_BRINCAR_CABO_FIM_MS)
            act |= jq_brincar_next(b, energy, raining);
        break;
    case JQ_BRINCAR_FRUTA_JOGO:
        if (b->nhac_ms >= 0) {
            b->nhac_ms += (int)dt_ms;
            if (b->nhac_ms >= JQ_BRINCAR_NHAC_MS) {
                b->nhac_ms = -1;
                jq_catch_tap(&b->catch_game, b->nhac_x, b->nhac_y);
            }
        } else {
            jq_catch_tick(&b->catch_game, dt_ms);
        }
        if (jq_catch_done(&b->catch_game)) {
            b->mode = JQ_BRINCAR_FRUTA_FIM;
            b->mode_ms = 0;
            b->catch_active = 0;
            act |= jq_brincar_pay(b, 3); /* partida vale 3 jogadas */
        }
        break;
    case JQ_BRINCAR_FESTA:
        if (b->mode_ms >= JQ_BRINCAR_FESTA_MS) {
            b->mode = JQ_BRINCAR_CANSADO;
            b->recusa = 0;
            b->mode_ms = 0;
            b->raining = raining;
        }
        break;
    default:
        break;
    }
    return act;
}

#endif
