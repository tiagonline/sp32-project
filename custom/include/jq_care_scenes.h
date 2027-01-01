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
 * voltar. O toque simples antigo continua valendo como compat.
 *
 * Dormir interativo (31/12/2026, mockup do Antigravity aprovado
 * pelo Ti em 30/12): cordinha do abajur liga/apaga, cobertor
 * arrastavel cobre/descobre (dormindo = coberto + luz apagada),
 * sonho sorteado sem repetir, 1o/2o toque resmungam sem acordar
 * e o 3o acorda puto (evento separado JQ_EV_WAKE_ANGRY no nucleo;
 * -10 de humor so com energia < 50). Sessao fora da cena preserva
 * luz/cobertor/resmungos ao sair e reentrar (anti-farm, sem bonus
 * de entrada: energia so vem do relogio, +2 a cada 2 min).
 *
 * Banho interativo (31/12/2026, mockup do Antigravity aprovado
 * pelo Ti em 30/12): 3 etapas com as ferramentas do cenario
 * (escovinha esfrega e pinta espuma ate 3 niveis, chuveirinho da
 * parede enxagua derretendo a espuma, toalha do varal seca), fim
 * com sacudida e selo CHEIROSO. Limpeza sobe conforme o gesto
 * (evento separado JQ_EV_SCRUB; JQ_EV_BATH=100 intacto), ja limpo
 * (>90) foge da espuma e insistir custa -5 de humor
 * (JQ_EV_BATH_REFUSE), sujo demais (<25) so mostra o estado (a
 * regra -2 saude/2 min ja existe no nucleo) e agua fria no calor
 * vem de jq_temp_heat() no renderer. Sessao fora da cena guarda
 * etapa/espuma/conclusao (anti-farm igual ao Comer). */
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
    JQ_CARE_ACT_RETURN_FOOD = 1 << 9, /* soltou longe: comida volta */
    JQ_CARE_ACT_GRUMBLE = 1 << 10, /* resmungo: dormindo, sem acordar */
    JQ_CARE_ACT_WAKE_ANGRY = 1 << 11, /* 3o toque: acorda puto */
    JQ_CARE_ACT_LIGHT = 1 << 12,   /* cordinha: luz ligou/apagou */
    JQ_CARE_ACT_BLANKET = 1 << 13, /* cobertor cobriu/descobriu */
    JQ_CARE_ACT_SLEEP = 1 << 14,   /* entrou no sono (coberto+escuro) */
    JQ_CARE_ACT_WASH = 1 << 15,   /* gesto rendeu limpeza (banho_gain) */
    JQ_CARE_ACT_STAGE = 1 << 16,  /* banho avancou de etapa */
    JQ_CARE_ACT_SHAKE = 1 << 17,  /* secou: comecou a sacudida */
    JQ_CARE_ACT_FLEE = 1 << 18,   /* ja limpo: fugiu da espuma */
    JQ_CARE_ACT_BATH_REFUSE = 1 << 19 /* insistiu ja limpo: -5 humor */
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

/* ---- Dormir interativo: cordinha, cobertor, resmungo, sonho ---- */
/* Geometria logica 233x233 (abajur real de jq_bg_luzes a direita,
 * cupula x=179..213 y=96..121; cama x=36..170 nao briga com ele). */
#define JQ_DORMIR_CORD_X 186
#define JQ_DORMIR_CORD_TOP_Y 121
#define JQ_DORMIR_CORD_BALL_Y 149
#define JQ_DORMIR_CORD_R 18 /* hitbox generosa da cordinha */
#define JQ_DORMIR_BED_X0 36
#define JQ_DORMIR_BED_X1 170
#define JQ_DORMIR_BLANKET_COVERED_Y 144 /* topo do cobertor cobrindo */
#define JQ_DORMIR_BLANKET_OPEN_Y 184    /* dobrado no pe da cama */
#define JQ_DORMIR_GRUMBLE_MS 1400  /* duracao do balao de resmungo */
#define JQ_DORMIR_GRUMBLE_DECAY_MS 4000 /* sem tocar: -1 a cada isto */
#define JQ_DORMIR_DREAM_CYCLE_MS 9000   /* Zzz, depois sonho, repete */
#define JQ_DORMIR_DREAM_SHOW_MS 3500    /* sonho aparece apos isto */
#define JQ_DORMIR_WAKE_PENALTY_BELOW 50 /* acordar puto: -10 humor */
#define JQ_DORMIR_TIRED_BELOW 20        /* bocejo + recusa brincar */

typedef enum {
    JQ_DREAM_OSSO = 0,
    JQ_DREAM_BOLA,
    JQ_DREAM_JABUTICABA,
    JQ_DREAM_COUNT
} jq_dream_t;

static inline const char *jq_dream_name(jq_dream_t d) {
    static const char *const NAME[JQ_DREAM_COUNT] = {
        "OSSO", "BOLA", "JABUTICABA"
    };
    return NAME[d >= 0 && d < JQ_DREAM_COUNT ? d : JQ_DREAM_OSSO];
}

/* Sorteia o sonho: deterministico pela seed, nunca igual ao
 * anterior (mesmo molde do jq_food_pick). */
static inline jq_dream_t jq_dream_pick(uint32_t seed, int last) {
    uint32_t x = seed ? seed : 0x9E3779B9u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5; /* xorshift32 */
    int n = (int)(x % (uint32_t)JQ_DREAM_COUNT);
    if (n == last) n = (n + 1 + (int)((x >> 8) % (JQ_DREAM_COUNT - 1)))
                        % JQ_DREAM_COUNT;
    return (jq_dream_t)n;
}

static inline int jq_dormir_wake_penalty(int energy) {
    return energy < JQ_DORMIR_WAKE_PENALTY_BELOW;
}
static inline int jq_dormir_too_tired(int energy) {
    return energy < JQ_DORMIR_TIRED_BELOW;
}

/* Anti-farm do Dormir, fora da cena (sobrevive sair/reentrar na
 * sessao, igual a refeicao do Comer): luz, cobertor, contador de
 * resmungos e sonho continuam de onde pararam; entrar nao paga
 * nada, energia so sobe pelo relogio dormindo. */
typedef struct {
    int initialized;
    int light_on;
    int covered;
    int messy;          /* cobertor baguncado (acordou puto) */
    int grumbles;       /* 0..2 resmungos (3 acorda puto) */
    int grumble_idle_ms;
    jq_dream_t dream;
    int last_dream;     /* sonho anterior; -1 = nenhum */
    int dream_ms;
} jq_dormir_session_t;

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

/* ---- Banho interativo: 3 etapas, ferramentas do cenario ---- */
#define JQ_BANHO_CLEAN_ABOVE 90  /* recusa com limpeza acima disto */
#define JQ_BANHO_DIRTY_BELOW 25  /* sujo demais: -2 saude/2 min (nucleo) */
#define JQ_BANHO_DIRTY_DROP 20   /* anti-farm libera apos cair isto */
#define JQ_BANHO_SCRUB_WORK 180  /* px arrastados esfregando */
#define JQ_BANHO_SCRUB_FOAM_MIN 18 /* espuma minima pra enxaguar */
#define JQ_BANHO_DRY_WORK 120    /* px arrastados secando */
#define JQ_BANHO_SHAKE_MS 1400   /* duracao da sacudida final */
#define JQ_BANHO_FLEE_MS 1200    /* fuga da espuma (ja limpo) */
#define JQ_BANHO_REFUSE_MS 1800  /* cara DE NOVO? + vinheta */
#define JQ_BANHO_WIGGLE_MS 450
/* Casas das ferramentas (geometria logica 233x233, elementos reais
 * do banheiro: toalha no varal a esquerda, chuveirinho na parede a
 * direita, escovinha apoiada a direita da banheira). */
#define JQ_BANHO_BRUSH_X 188
#define JQ_BANHO_BRUSH_Y 156
#define JQ_BANHO_SHOWER_X 191
#define JQ_BANHO_SHOWER_Y 90
#define JQ_BANHO_TOWEL_X 34
#define JQ_BANHO_TOWEL_Y 128

typedef enum {
    JQ_BANHO_ESFREGAR = 0,
    JQ_BANHO_ENXAGUAR,
    JQ_BANHO_SECAR,
    JQ_BANHO_SACUDIR,
    JQ_BANHO_PRONTO /* cheiroso */
} jq_banho_stage_t;

typedef enum {
    JQ_BANHO_TOOL_ESCOVA = 0,
    JQ_BANHO_TOOL_CHUVEIRO,
    JQ_BANHO_TOOL_TOALHA,
    JQ_BANHO_TOOL_COUNT
} jq_banho_tool_t;

/* Anti-farm do Banho, fora da cena (sobrevive sair/reentrar na
 * sessao, igual a refeicao do Comer): etapa, espuma e trabalho
 * parciais retomam de onde pararam; banho concluido nao paga de
 * novo ate a higiene cair JQ_BANHO_DIRTY_DROP do nivel de
 * fechamento (sem relogio: e a sujeira que manda). */
typedef struct {
    int initialized;
    int active;         /* banho em andamento (etapa/espuma valem) */
    int completed;      /* concluiu: aguardando sujar de novo */
    jq_banho_stage_t stage;
    uint8_t foam[JQ_BATH_FOAM_ROWS][JQ_BATH_FOAM_COLS];
    int scrub_work, dry_work, wet;
    int foam_start;     /* espuma ao entrar no enxague (progresso) */
    int start_hygiene;  /* higiene ao comecar (orcamento do ganho) */
    int paid_hygiene;   /* higiene ao concluir (anti-farm) */
    int paid;           /* pontos de limpeza ja pagos neste banho */
    int gain_acc;       /* resto do ganho, em milesimos de ponto */
} jq_banho_session_t;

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
    int rinse_ms;   /* ms na etapa enxaguar; <0 fora dela */
    /* estado do Banho interativo */
    jq_banho_stage_t banho_stage;
    int banho_tool;         /* ferramenta arrastada; -1 nenhuma */
    int banho_tool_x, banho_tool_y;     /* posicao atual do dedo */
    int banho_from_x, banho_from_y;     /* onde o arrasto comecou */
    int banho_scrub_work, banho_dry_work;
    int banho_rinse_acc;    /* px acumulados pro proximo derretimento */
    int banho_foam_start;   /* espuma ao entrar no enxague */
    int banho_wet;          /* 0..100 molhado (gotinhas ao secar) */
    int banho_start_hygiene;
    int banho_paid;         /* pontos de limpeza ja pagos */
    int banho_gain;         /* ganho deste gesto (JQ_CARE_ACT_WASH) */
    int banho_gain_acc;     /* resto do ganho, milesimos de ponto */
    int banho_clean_blocked; /* entrou ja limpo (>90), sem sessao */
    int banho_refused_once; /* ja fugiu nesta entrada */
    int banho_penalized;    /* -5 ja aplicado nesta entrada */
    int banho_flee_ms;      /* ms desde a fuga; <0 parado */
    int banho_refuse_ms;    /* ms desde o DE NOVO?; <0 parado */
    int banho_shake_ms;     /* ms da sacudida; <0 fora dela */
    int banho_wiggle_tool, banho_wiggle_ms; /* ferramenta errada */
    int banho_cold;         /* agua fria no calor (jq_temp_heat) */
    /* estado do Dormir interativo */
    int light_on;       /* abajur aceso */
    int covered;        /* cobertor cobrindo (dormindo = coberto+escuro) */
    int messy;          /* cobertor baguncado apos acordar puto */
    int blanket_y;      /* topo atual do cobertor (arrasto) */
    int dormir_drag;    /* 0 nada, 1 cordinha, 2 cobertor, 3 Juquinha */
    int dormir_from_x, dormir_from_y; /* onde o gesto comecou */
    int dormir_from_blanket_y;
    int cord_pull;      /* quanto puxou a cordinha (px) */
    int cord_ms;        /* ms desde puxar; <0 parado (balanco) */
    int dormir_wiggle_ms; /* toque rapido no cobertor; <0 parado */
    int grumbles;       /* 0..3 (3 = acordou puto) */
    int grumble_ms;     /* ms desde o resmungo; <0 sem resmungo */
    int grumble_idle_ms; /* sem tocar: contador zera devagar */
    int wake_ms;        /* ms desde acordar puto; <0 nao acordou */
    int wake_penalty;   /* selo -10 HUMOR (so energia < 50) */
    jq_dream_t dream;
    int last_dream;
    int dream_ms;       /* relogio do ciclo Zzz/sonho */
    int yawn_ms;        /* relogio do bocejo (acordado, energia < 20) */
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
    s->banho_stage = JQ_BANHO_ESFREGAR;
    s->banho_tool = -1;
    s->banho_tool_x = s->banho_tool_y = 0;
    s->banho_from_x = s->banho_from_y = 0;
    s->banho_scrub_work = s->banho_dry_work = 0;
    s->banho_rinse_acc = 0;
    s->banho_foam_start = 0;
    s->banho_wet = 60; /* ja esta na banheira */
    s->banho_start_hygiene = 10;
    s->banho_paid = 0;
    s->banho_gain = 0;
    s->banho_gain_acc = 0;
    s->banho_clean_blocked = 0;
    s->banho_refused_once = 0;
    s->banho_penalized = 0;
    s->banho_flee_ms = -1;
    s->banho_refuse_ms = -1;
    s->banho_shake_ms = -1;
    s->banho_wiggle_tool = -1;
    s->banho_wiggle_ms = -1;
    s->banho_cold = 0;
    s->light_on = 1;
    s->covered = 0;
    s->messy = 0;
    s->blanket_y = JQ_DORMIR_BLANKET_OPEN_Y;
    s->dormir_drag = 0;
    s->dormir_from_x = s->dormir_from_y = 0;
    s->dormir_from_blanket_y = JQ_DORMIR_BLANKET_OPEN_Y;
    s->cord_pull = 0;
    s->cord_ms = -1;
    s->dormir_wiggle_ms = -1;
    s->grumbles = 0;
    s->grumble_ms = -1;
    s->grumble_idle_ms = 0;
    s->wake_ms = -1;
    s->wake_penalty = 0;
    s->dream = JQ_DREAM_OSSO;
    s->last_dream = -1;
    s->dream_ms = 0;
    s->yawn_ms = 0;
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

/* Dormindo de verdade: coberto e luz apagada (e nao acordou puto). */
static inline int jq_dormir_sleeping(const jq_care_scene_t *s) {
    return s->kind == JQ_CARE_SCENE_DORMIR && s->covered && !s->light_on
        && s->wake_ms < 0;
}
static inline int jq_dormir_dream_visible(const jq_care_scene_t *s) {
    return jq_dormir_sleeping(s) && s->grumble_ms < 0
        && s->dream_ms >= JQ_DORMIR_DREAM_SHOW_MS;
}

/* Entrada na cena Dormir retomando a sessao (anti-farm: sair e
 * reentrar preserva luz, cobertor, resmungos e sonho, sem bonus).
 * core_sleeping reconcilia com o nucleo: dormindo de verdade entra
 * coberto no escuro; acordado fora da cena (wake word) volta com a
 * luz acesa e paciencia zerada. */
static inline void jq_care_scene_start_dormir(jq_care_scene_t *s,
                                              jq_dormir_session_t *ses,
                                              int core_sleeping) {
    jq_care_scene_start(s, JQ_CARE_SCENE_DORMIR);
    if (!ses->initialized) {
        ses->initialized = 1;
        ses->light_on = 1;
        ses->covered = 0;
        ses->messy = 0;
        ses->grumbles = 0;
        ses->grumble_idle_ms = 0;
        ses->dream = JQ_DREAM_OSSO;
        ses->last_dream = -1;
        ses->dream_ms = 0;
    }
    s->light_on = ses->light_on;
    s->covered = ses->covered;
    s->messy = ses->messy;
    s->grumbles = ses->grumbles;
    s->grumble_idle_ms = ses->grumble_idle_ms;
    s->dream = ses->dream;
    s->last_dream = ses->last_dream;
    s->dream_ms = ses->dream_ms;
    if (core_sleeping) { /* ja dormia: coberto, escuro, sem bagunca */
        s->light_on = 0;
        s->covered = 1;
        s->messy = 0;
    } else if (s->covered && !s->light_on) {
        s->light_on = 1; /* acordou fora da cena */
        s->grumbles = 0;
        s->grumble_idle_ms = 0;
    }
    if (!jq_dormir_sleeping(s)) { /* resmungo so existe dormindo */
        s->grumbles = 0;
        s->grumble_idle_ms = 0;
    }
    s->blanket_y = s->covered ? JQ_DORMIR_BLANKET_COVERED_Y
                   : s->messy ? JQ_DORMIR_BLANKET_OPEN_Y - 6
                              : JQ_DORMIR_BLANKET_OPEN_Y;
}

/* Guarda o estado da cena na sessao (renderer chama ao sair e a
 * cada gesto/frame relevante). */
static inline void jq_dormir_session_save(const jq_care_scene_t *s,
                                          jq_dormir_session_t *ses) {
    if (s->kind != JQ_CARE_SCENE_DORMIR) return;
    ses->initialized = 1;
    ses->light_on = s->light_on;
    ses->covered = s->covered;
    ses->messy = s->messy;
    ses->grumbles = jq_dormir_sleeping(s) ? s->grumbles : 0;
    ses->grumble_idle_ms = s->grumble_idle_ms;
    ses->dream = s->dream;
    ses->last_dream = s->last_dream;
    ses->dream_ms = s->dream_ms;
}


/* ---- Banho interativo: entrada, sessao e ganho gradual ---- */
static inline int jq_banho_foam_total(const jq_care_scene_t *s) {
    int total = 0;
    for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
        for (int c = 0; c < JQ_BATH_FOAM_COLS; c++) total += s->foam[r][c];
    return total;
}
static inline int jq_banho_too_clean(int hygiene) {
    return hygiene > JQ_BANHO_CLEAN_ABOVE;
}
static inline int jq_banho_dirty(int hygiene) {
    return hygiene < JQ_BANHO_DIRTY_BELOW;
}
/* Ferramenta destacada da etapa (as outras esmaecem no desenho);
 * -1 na sacudida/pronto, quando nenhuma ferramenta responde. */
static inline int jq_banho_highlight_tool(const jq_care_scene_t *s) {
    return s->kind == JQ_CARE_SCENE_BANHO
               && s->banho_stage <= JQ_BANHO_SECAR
               ? (int)s->banho_stage : -1;
}
static inline int jq_banho_tool_highlighted(const jq_care_scene_t *s,
                                            int tool) {
    return jq_banho_highlight_tool(s) == tool;
}
static inline void jq_banho_tool_home(int tool, int *x, int *y) {
    *x = tool == JQ_BANHO_TOOL_TOALHA ? JQ_BANHO_TOWEL_X
         : tool == JQ_BANHO_TOOL_CHUVEIRO ? JQ_BANHO_SHOWER_X
                                          : JQ_BANHO_BRUSH_X;
    *y = tool == JQ_BANHO_TOOL_TOALHA ? JQ_BANHO_TOWEL_Y
         : tool == JQ_BANHO_TOOL_CHUVEIRO ? JQ_BANHO_SHOWER_Y
                                          : JQ_BANHO_BRUSH_Y;
}
static inline void jq_banho_update_progress(jq_care_scene_t *s) {
    switch (s->banho_stage) {
    case JQ_BANHO_ESFREGAR: {
        int w = s->banho_scrub_work > JQ_BANHO_SCRUB_WORK
                    ? JQ_BANHO_SCRUB_WORK : s->banho_scrub_work;
        s->progress = 40 * w / JQ_BANHO_SCRUB_WORK;
        break;
    }
    case JQ_BANHO_ENXAGUAR: {
        int melted = s->banho_foam_start - jq_banho_foam_total(s);
        s->progress = 40 + (s->banho_foam_start > 0
                                ? 30 * melted / s->banho_foam_start : 30);
        break;
    }
    case JQ_BANHO_SECAR: {
        int w = s->banho_dry_work > JQ_BANHO_DRY_WORK
                    ? JQ_BANHO_DRY_WORK : s->banho_dry_work;
        s->progress = 70 + 20 * w / JQ_BANHO_DRY_WORK;
        break;
    }
    case JQ_BANHO_SACUDIR:
        s->progress = 90 + (s->banho_shake_ms > 0
                                ? 10 * s->banho_shake_ms / JQ_BANHO_SHAKE_MS
                                : 0);
        if (s->progress > 100) s->progress = 100;
        break;
    default:
        s->progress = 100;
        break;
    }
}
/* Ganho gradual: o orcamento (100 - higiene ao comecar) e pago
 * 50% esfregando, 30% enxaguando e 20% secando, aos pouquinhos
 * conforme o gesto (resto em milesimos, sem salto). Devolve os
 * pontos inteiros deste gesto pra aplicar com JQ_EV_SCRUB. */
static inline int jq_banho_gain_accrue(jq_care_scene_t *s, int share_pct,
                                       int delta, int total, int hygiene) {
    int budget = 100 - s->banho_start_hygiene;
    if (budget <= 0 || delta <= 0 || total <= 0) return 0;
    s->banho_gain_acc += budget * share_pct * 10 * delta / total;
    int gain = s->banho_gain_acc / 1000;
    s->banho_gain_acc %= 1000;
    if (gain > 100 - hygiene) gain = 100 - hygiene;
    if (gain < 0) gain = 0;
    s->banho_paid += gain;
    s->banho_gain += gain;
    return gain;
}
/* Ao fechar uma etapa, acerta o acumulado da fatia (sem passar do
 * orcamento): esfregar fecha em 50%, enxaguar em 80%, secar 100%. */
static inline int jq_banho_gain_topup(jq_care_scene_t *s, int cum_pct,
                                      int hygiene) {
    int budget = 100 - s->banho_start_hygiene;
    int target = budget > 0 ? budget * cum_pct / 100 : 0;
    int gain = target - s->banho_paid;
    if (gain <= 0) return 0;
    if (gain > 100 - hygiene) gain = 100 - hygiene;
    if (gain < 0) gain = 0;
    s->banho_paid += gain;
    s->banho_gain += gain;
    s->banho_gain_acc = 0;
    return gain;
}

/* Anti-farm: banho concluido so libera outro quando a higiene
 * cair JQ_BANHO_DIRTY_DROP do nivel em que fechou. */
static inline void jq_banho_session_update(jq_banho_session_t *ses,
                                           int hygiene) {
    if (ses->completed
        && hygiene <= ses->paid_hygiene - JQ_BANHO_DIRTY_DROP) {
        ses->active = 0;
        ses->completed = 0;
        ses->stage = JQ_BANHO_ESFREGAR;
        ses->scrub_work = ses->dry_work = 0;
        ses->paid = 0;
        ses->gain_acc = 0;
        for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
            for (int c = 0; c < JQ_BATH_FOAM_COLS; c++)
                ses->foam[r][c] = 0;
    }
}
static inline int jq_banho_session_blocked(const jq_banho_session_t *ses,
                                           int hygiene) {
    return ses->completed
        && hygiene > ses->paid_hygiene - JQ_BANHO_DIRTY_DROP;
}

/* Entrada na cena Banho retomando a sessao: banho em andamento
 * continua na etapa/espuma em que parou (mesmo que a higiene ja
 * tenha passado de 90 esfregando); concluido entra cheiroso, sem
 * pagar de novo; entrada nova ja limpa (>90) marca a recusa.
 * cold = agua fria no calor (renderer: jq_temp_heat() > 0 com
 * dado de clima; sem dado, 0 = agua normal). */
static inline void jq_care_scene_start_banho(jq_care_scene_t *s,
                                             jq_banho_session_t *ses,
                                             int hygiene, int cold) {
    if (hygiene < 0) hygiene = 0;
    if (hygiene > 100) hygiene = 100;
    jq_banho_session_update(ses, hygiene);
    jq_care_scene_start(s, JQ_CARE_SCENE_BANHO);
    s->banho_cold = cold != 0;
    s->banho_start_hygiene = hygiene;
    if (!ses->initialized) {
        ses->initialized = 1;
        ses->active = 0;
        ses->completed = 0;
        ses->stage = JQ_BANHO_ESFREGAR;
    }
    if (ses->active || ses->completed) {
        s->banho_stage = ses->stage;
        for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
            for (int c = 0; c < JQ_BATH_FOAM_COLS; c++)
                s->foam[r][c] = ses->foam[r][c];
        s->banho_scrub_work = ses->scrub_work;
        s->banho_dry_work = ses->dry_work;
        s->banho_wet = ses->wet;
        s->banho_foam_start = ses->foam_start;
        s->banho_start_hygiene = ses->start_hygiene;
        s->banho_paid = ses->paid;
        s->banho_gain_acc = ses->gain_acc;
        if (ses->completed || s->banho_stage == JQ_BANHO_PRONTO) {
            s->banho_stage = JQ_BANHO_PRONTO;
            s->done = 1;
            s->rewarded = 1; /* nada a pagar de novo */
            s->banho_wet = 0;
        } else if (s->banho_stage == JQ_BANHO_SACUDIR) {
            s->banho_shake_ms = 0; /* retoma a sacudida */
        } else if (s->banho_stage == JQ_BANHO_ENXAGUAR) {
            s->rinse_ms = 0;
        }
        jq_banho_update_progress(s);
    } else if (jq_banho_too_clean(hygiene)) {
        s->banho_clean_blocked = 1;
        s->progress = hygiene;
    }
}

/* Guarda o estado da cena na sessao (renderer chama ao sair e a
 * cada gesto/frame relevante). Entrada ja limpa sem trabalho nao
 * vira sessao ativa: reentrar continua recusando. */
static inline void jq_banho_session_save(const jq_care_scene_t *s,
                                         jq_banho_session_t *ses) {
    if (s->kind != JQ_CARE_SCENE_BANHO) return;
    ses->initialized = 1;
    ses->stage = s->banho_stage;
    for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
        for (int c = 0; c < JQ_BATH_FOAM_COLS; c++)
            ses->foam[r][c] = s->foam[r][c];
    ses->scrub_work = s->banho_scrub_work;
    ses->dry_work = s->banho_dry_work;
    ses->wet = s->banho_wet;
    ses->foam_start = s->banho_foam_start;
    ses->start_hygiene = s->banho_start_hygiene;
    ses->paid = s->banho_paid;
    ses->gain_acc = s->banho_gain_acc;
    ses->completed = s->banho_stage == JQ_BANHO_PRONTO;
    if (ses->completed) {
        int paid_hygiene = s->banho_start_hygiene + s->banho_paid;
        ses->paid_hygiene = paid_hygiene > 100 ? 100 : paid_hygiene;
    }
    ses->active = !ses->completed
        && (s->banho_stage > JQ_BANHO_ESFREGAR
            || s->banho_scrub_work > 0 || jq_banho_foam_total(s) > 0);
}

static inline uint32_t jq_care_rand(jq_care_scene_t *s) {
    uint32_t x = s->rng ? s->rng : 0x9E3779B9u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    s->rng = x;
    return x;
}

/* Avanca as animacoes da cena (renderer chama por frame): bocada do
 * Comer; bolhas, fuga/recusa e sacudida do Banho. Devolve acao
 * quando a sacudida termina (REWARD: fechar o banho e salvar). */
static inline int jq_care_scene_tick(jq_care_scene_t *s, uint32_t dt_ms) {
    int act = JQ_CARE_ACT_NONE;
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
    if (s->kind == JQ_CARE_SCENE_DORMIR) {
        if (s->cord_ms >= 0) {
            s->cord_ms += (int)dt_ms;
            if (s->cord_ms >= 900) s->cord_ms = -1; /* balanco assenta */
        }
        if (s->dormir_wiggle_ms >= 0) {
            s->dormir_wiggle_ms += (int)dt_ms;
            if (s->dormir_wiggle_ms >= JQ_COMER_WIGGLE_MS)
                s->dormir_wiggle_ms = -1;
        }
        if (s->grumble_ms >= 0) {
            s->grumble_ms += (int)dt_ms;
            if (s->grumble_ms >= JQ_DORMIR_GRUMBLE_MS) s->grumble_ms = -1;
        }
        if (s->wake_ms >= 0 && s->wake_ms < 60000)
            s->wake_ms += (int)dt_ms;
        s->yawn_ms = (s->yawn_ms + (int)dt_ms) % 3600;
        if (jq_dormir_sleeping(s)) {
            /* sem tocar, a paciencia volta: -1 a cada 4 s */
            if (s->grumbles > 0) {
                s->grumble_idle_ms += (int)dt_ms;
                while (s->grumbles > 0
                       && s->grumble_idle_ms >= JQ_DORMIR_GRUMBLE_DECAY_MS) {
                    s->grumble_idle_ms -= JQ_DORMIR_GRUMBLE_DECAY_MS;
                    s->grumbles--;
                }
                if (!s->grumbles) s->grumble_idle_ms = 0;
            }
            /* ciclo Zzz -> sonho; sonho novo sem repetir o anterior */
            s->dream_ms += (int)dt_ms;
            if (s->dream_ms >= JQ_DORMIR_DREAM_CYCLE_MS) {
                s->dream_ms %= JQ_DORMIR_DREAM_CYCLE_MS;
                s->last_dream = (int)s->dream;
                s->dream = jq_dream_pick(jq_care_rand(s), s->last_dream);
            }
        }
    }
    if (s->kind != JQ_CARE_SCENE_BANHO) return act;
    if (s->banho_flee_ms >= 0) {
        s->banho_flee_ms += (int)dt_ms;
        if (s->banho_flee_ms >= JQ_BANHO_FLEE_MS) s->banho_flee_ms = -1;
    }
    if (s->banho_refuse_ms >= 0) {
        s->banho_refuse_ms += (int)dt_ms;
        if (s->banho_refuse_ms >= JQ_BANHO_REFUSE_MS)
            s->banho_refuse_ms = -1;
    }
    if (s->banho_wiggle_ms >= 0) {
        s->banho_wiggle_ms += (int)dt_ms;
        if (s->banho_wiggle_ms >= JQ_BANHO_WIGGLE_MS) {
            s->banho_wiggle_ms = -1;
            s->banho_wiggle_tool = -1;
        }
    }
    if (s->banho_stage == JQ_BANHO_ENXAGUAR && s->rinse_ms >= 0)
        s->rinse_ms += (int)dt_ms;
    if (s->banho_stage == JQ_BANHO_SACUDIR && s->banho_shake_ms >= 0) {
        s->banho_shake_ms += (int)dt_ms;
        jq_banho_update_progress(s);
        if (s->banho_shake_ms >= JQ_BANHO_SHAKE_MS) {
            s->banho_stage = JQ_BANHO_PRONTO;
            s->banho_shake_ms = -1;
            s->banho_wet = 0;
            s->done = 1;
            if (!s->rewarded) {
                s->rewarded = 1;
                act |= JQ_CARE_ACT_REWARD;
            }
            jq_banho_update_progress(s);
        }
    }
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
    return act;
}

/* Escova na posicao do dedo: pinta espuma nas celulas por onde passa
 * (montinho cresce ate 3). Retorna quantas celulas cresceram. */
static inline int jq_care_bath_brush(jq_care_scene_t *s, int x, int y,
                                     int down) {
    if (s->kind != JQ_CARE_SCENE_BANHO) return 0;
    s->brush_x = x; s->brush_y = y;
    s->brush_on = down && s->banho_stage == JQ_BANHO_ESFREGAR
               && !s->banho_clean_blocked;
    if (!down || s->done || s->banho_stage != JQ_BANHO_ESFREGAR
        || s->banho_clean_blocked)
        return 0;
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

/* ---- Dormir interativo: gestos (maximo 3 opcoes + voltar) ---- */
/* Reconcilia a transicao de sono apos mexer em luz/cobertor:
 * entrou no sono sorteia o sonho; acordou de leve zera o resmungo. */
static inline int jq_dormir_sleep_transition(jq_care_scene_t *s,
                                             int was_sleeping) {
    int now = jq_dormir_sleeping(s);
    if (now && !was_sleeping) {
        s->last_dream = (int)s->dream;
        s->dream = jq_dream_pick(jq_care_rand(s), s->last_dream);
        s->dream_ms = 0;
        return JQ_CARE_ACT_SLEEP;
    }
    if (!now && was_sleeping) {
        s->grumbles = 0;
        s->grumble_ms = -1;
        s->grumble_idle_ms = 0;
        return JQ_CARE_ACT_WAKE; /* acordou de leve, sem penalidade */
    }
    return JQ_CARE_ACT_NONE;
}

/* Toque no Juquinha dormindo: 1o/2o resmungam sem acordar, o 3o
 * acorda puto (luz volta, cobertor baguncado, selo -10 so com
 * energia < 50; a penalidade em si e do JQ_EV_WAKE_ANGRY). */
static inline int jq_care_dormir_tap_dog(jq_care_scene_t *s, int energy) {
    if (s->kind != JQ_CARE_SCENE_DORMIR) return JQ_CARE_ACT_NONE;
    if (s->wake_ms >= 0) return JQ_CARE_ACT_RETURN;
    if (!jq_dormir_sleeping(s)) { /* acordado: balanca pra ensinar */
        s->dormir_wiggle_ms = 0;
        return JQ_CARE_ACT_WIGGLE;
    }
    s->grumbles++;
    s->grumble_idle_ms = 0;
    if (s->grumbles < 3) {
        s->grumble_ms = 0;
        return JQ_CARE_ACT_GRUMBLE;
    }
    s->grumble_ms = -1;
    s->wake_ms = 0;
    s->wake_penalty = jq_dormir_wake_penalty(energy);
    s->light_on = 1;
    s->covered = 0;
    s->messy = 1;
    s->blanket_y = JQ_DORMIR_BLANKET_OPEN_Y - 6;
    s->done = 1; /* proximo toque volta pra Cuidar */
    return JQ_CARE_ACT_WAKE | JQ_CARE_ACT_WAKE_ANGRY;
}

/* Pressionar: cordinha (hitbox r=18), cobertor ou Juquinha.
 * Retorna 1/2/3, ou 0 se nao pegou nada. */
static inline int jq_care_dormir_press(jq_care_scene_t *s, int x, int y) {
    if (s->kind != JQ_CARE_SCENE_DORMIR || s->wake_ms >= 0) return 0;
    s->dormir_from_x = x;
    s->dormir_from_y = y;
    s->dormir_from_blanket_y = s->blanket_y;
    int dx = x - JQ_DORMIR_CORD_X, dy = y - JQ_DORMIR_CORD_BALL_Y;
    if (dx * dx + dy * dy <= JQ_DORMIR_CORD_R * JQ_DORMIR_CORD_R) {
        s->dormir_drag = 1;
        s->cord_pull = 0;
        return 1;
    }
    if (x >= JQ_DORMIR_BED_X0 && x <= JQ_DORMIR_BED_X1
        && y >= s->blanket_y - 8 && y <= 204) {
        s->dormir_drag = 2;
        return 2;
    }
    if (x >= 64 && x <= 160 && y >= 62 && y <= 150) {
        s->dormir_drag = 3;
        return 3;
    }
    s->dormir_drag = 0;
    return 0;
}
static inline void jq_care_dormir_move(jq_care_scene_t *s, int x, int y) {
    (void)x;
    if (s->dormir_drag == 1) { /* cordinha estica pra baixo */
        int pull = y - s->dormir_from_y;
        s->cord_pull = pull < 0 ? 0 : pull > 14 ? 14 : pull;
    } else if (s->dormir_drag == 2) { /* cobertor segue o dedo */
        int top = s->dormir_from_blanket_y + (y - s->dormir_from_y);
        s->blanket_y = top < JQ_DORMIR_BLANKET_COVERED_Y
                           ? JQ_DORMIR_BLANKET_COVERED_Y
                       : top > JQ_DORMIR_BLANKET_OPEN_Y
                           ? JQ_DORMIR_BLANKET_OPEN_Y : top;
    }
}
/* Soltar: cordinha tocada/puxada alterna a luz; cobertor soltado
 * alem da metade assenta (antes devolve); toque rapido balanca
 * pra ensinar; toque no Juquinha resmunga/acorda puto. */
static inline int jq_care_dormir_release(jq_care_scene_t *s, int x, int y,
                                         int energy) {
    if (s->kind != JQ_CARE_SCENE_DORMIR || !s->dormir_drag)
        return JQ_CARE_ACT_NONE;
    int drag = s->dormir_drag;
    s->dormir_drag = 0;
    int mdx = x - s->dormir_from_x, mdy = y - s->dormir_from_y;
    int quick = mdx * mdx + mdy * mdy < 8 * 8;
    if (drag == 3) {
        if (quick) return jq_care_dormir_tap_dog(s, energy);
        return JQ_CARE_ACT_NONE; /* arrastar no corpo nao faz nada */
    }
    if (drag == 1) {
        s->cord_pull = 0;
        if (!quick && mdy < 6) return JQ_CARE_ACT_NONE; /* desistiu */
        int was = jq_dormir_sleeping(s);
        s->light_on = !s->light_on;
        s->cord_ms = 0; /* cordinha balanca */
        return JQ_CARE_ACT_LIGHT | jq_dormir_sleep_transition(s, was);
    }
    /* cobertor */
    if (quick) { /* toque rapido: balanca pra ensinar o arrasto */
        s->blanket_y = s->dormir_from_blanket_y;
        s->dormir_wiggle_ms = 0;
        return JQ_CARE_ACT_WIGGLE;
    }
    int mid = (JQ_DORMIR_BLANKET_COVERED_Y + JQ_DORMIR_BLANKET_OPEN_Y) / 2;
    int was = jq_dormir_sleeping(s);
    int covered = s->blanket_y <= mid;
    int changed = covered != s->covered;
    s->covered = covered;
    if (covered) s->messy = 0;
    s->blanket_y = covered ? JQ_DORMIR_BLANKET_COVERED_Y
                   : s->messy ? JQ_DORMIR_BLANKET_OPEN_Y - 6
                              : JQ_DORMIR_BLANKET_OPEN_Y;
    if (!changed) return JQ_CARE_ACT_NONE; /* soltou antes: devolveu */
    return JQ_CARE_ACT_BLANKET | jq_dormir_sleep_transition(s, was);
}


/* ---- Banho interativo: gestos (3 ferramentas + voltar) ---- */
static inline int jq_banho_dist(int dx, int dy) {
    int d2 = dx * dx + dy * dy, d = 0;
    while ((d + 1) * (d + 1) <= d2) d++;
    return d;
}
/* Ferramenta sob o dedo (hitboxes generosas nas casas reais). */
static inline int jq_banho_tool_at(int x, int y) {
    static const int HOME[JQ_BANHO_TOOL_COUNT][3] = {
        { JQ_BANHO_BRUSH_X, JQ_BANHO_BRUSH_Y, 26 },
        { JQ_BANHO_SHOWER_X, JQ_BANHO_SHOWER_Y, 28 },
        { JQ_BANHO_TOWEL_X, JQ_BANHO_TOWEL_Y, 30 }
    };
    for (int i = 0; i < JQ_BANHO_TOOL_COUNT; i++) {
        int dx = x - HOME[i][0], dy = y - HOME[i][1];
        if (dx * dx + dy * dy <= HOME[i][2] * HOME[i][2]) return i;
    }
    return -1;
}
/* Tentativa de banho ja limpo: 1a foge da espuma (SAI ESPUMA!),
 * insistir barra com a patinha (DE NOVO?) e custa -5 de humor
 * uma vez por entrada, sem mexer na higiene. */
static inline int jq_banho_clean_attempt(jq_care_scene_t *s) {
    if (!s->banho_refused_once) {
        s->banho_refused_once = 1;
        s->banho_flee_ms = 0;
        return JQ_CARE_ACT_FLEE;
    }
    if (!s->banho_penalized) {
        s->banho_penalized = 1;
        s->banho_refuse_ms = 0;
        s->banho_flee_ms = -1;
        return JQ_CARE_ACT_BATH_REFUSE;
    }
    s->banho_flee_ms = 0; /* depois do -5, so foge de novo */
    return JQ_CARE_ACT_FLEE;
}
/* Pressionar: pega a ferramenta da etapa; ferramenta errada
 * balanca pra ensinar a ordem; ja limpo, pegar a escova e a
 * tentativa que faz ele fugir. Devolve a acao (ferramenta
 * agarrada fica em banho_tool). */
static inline int jq_care_banho_press(jq_care_scene_t *s, int x, int y,
                                      int hygiene) {
    if (s->kind != JQ_CARE_SCENE_BANHO) return JQ_CARE_ACT_NONE;
    if (s->banho_stage == JQ_BANHO_SACUDIR) return JQ_CARE_ACT_NONE;
    int tool = jq_banho_tool_at(x, y);
    if (s->banho_clean_blocked || s->banho_stage == JQ_BANHO_PRONTO) {
        if (tool == JQ_BANHO_TOOL_ESCOVA
            && jq_banho_too_clean(hygiene))
            return jq_banho_clean_attempt(s);
        return JQ_CARE_ACT_NONE;
    }
    if (tool < 0) return JQ_CARE_ACT_NONE;
    if (tool != jq_banho_highlight_tool(s)) {
        s->banho_wiggle_tool = tool;
        s->banho_wiggle_ms = 0;
        return JQ_CARE_ACT_WIGGLE;
    }
    s->banho_tool = tool;
    s->banho_tool_x = s->banho_from_x = x;
    s->banho_tool_y = s->banho_from_y = y;
    if (tool == JQ_BANHO_TOOL_ESCOVA) jq_care_bath_brush(s, x, y, 1);
    return JQ_CARE_ACT_NONE;
}
/* Arrastar a ferramenta sobre o Juquinha faz o trabalho da etapa:
 * escova pinta espuma e esfrega, chuveirinho derrete a espuma
 * onde passa, toalha seca as gotinhas. Limpeza sobe aos poucos
 * (banho_gain deste gesto, JQ_CARE_ACT_WASH). */
static inline int jq_care_banho_move(jq_care_scene_t *s, int x, int y,
                                     int hygiene) {
    if (s->kind != JQ_CARE_SCENE_BANHO || s->banho_tool < 0)
        return JQ_CARE_ACT_NONE;
    int dist = jq_banho_dist(x - s->banho_tool_x, y - s->banho_tool_y);
    s->banho_tool_x = x;
    s->banho_tool_y = y;
    s->banho_gain = 0;
    if (s->banho_tool == JQ_BANHO_TOOL_ESCOVA)
        jq_care_bath_brush(s, x, y, 1);
    int over_dog = x >= 52 && x <= 180 && y >= 58 && y <= 166;
    if (!over_dog || dist <= 0) return JQ_CARE_ACT_NONE;
    if (dist > 24) dist = 24; /* dedo nao teleporta: ganho gradual */
    int act = JQ_CARE_ACT_NONE;
    if (s->banho_stage == JQ_BANHO_ESFREGAR) {
        int delta = dist;
        if (s->banho_scrub_work + delta > JQ_BANHO_SCRUB_WORK)
            delta = JQ_BANHO_SCRUB_WORK - s->banho_scrub_work;
        if (delta < 0) delta = 0;
        s->banho_scrub_work += delta;
        if (jq_banho_gain_accrue(s, 50, delta, JQ_BANHO_SCRUB_WORK,
                                 hygiene) > 0)
            act |= JQ_CARE_ACT_WASH;
        if (s->banho_scrub_work >= JQ_BANHO_SCRUB_WORK
            && jq_banho_foam_total(s) >= JQ_BANHO_SCRUB_FOAM_MIN) {
            s->banho_stage = JQ_BANHO_ENXAGUAR;
            s->banho_foam_start = jq_banho_foam_total(s);
            s->rinse_ms = 0;
            s->brush_on = 0;
            if (jq_banho_gain_topup(s, 50, hygiene) > 0)
                act |= JQ_CARE_ACT_WASH;
            act |= JQ_CARE_ACT_STAGE;
        }
    } else if (s->banho_stage == JQ_BANHO_ENXAGUAR) {
        s->banho_rinse_acc += dist;
        int melted = 0;
        while (s->banho_rinse_acc >= 8 && jq_banho_foam_total(s) > 0) {
            /* derrete ate 3 montinhos sob o chuveirinho */
            int hit = 0;
            for (int n = 0; n < 3; n++) {
                int best_r = -1, best_c = -1, best_lvl = 0;
                for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
                    for (int c = 0; c < JQ_BATH_FOAM_COLS; c++) {
                        if (!s->foam[r][c]) continue;
                        int dx = x - jq_bath_foam_cx(c);
                        int dy = y - jq_bath_foam_cy(r);
                        if (dx * dx + dy * dy <= 26 * 26
                            && s->foam[r][c] > best_lvl) {
                            best_lvl = s->foam[r][c];
                            best_r = r; best_c = c;
                        }
                    }
                if (best_r < 0) break;
                s->foam[best_r][best_c]--;
                melted++;
                hit = 1;
            }
            if (!hit) { s->banho_rinse_acc = 7; break; }
            s->banho_rinse_acc -= 8;
        }
        if (melted > 0
            && jq_banho_gain_accrue(s, 30, melted, s->banho_foam_start,
                                    hygiene) > 0)
            act |= JQ_CARE_ACT_WASH;
        if (jq_banho_foam_total(s) <= 0) {
            s->banho_stage = JQ_BANHO_SECAR;
            s->banho_wet = 100;
            s->rinse_ms = -1;
            if (jq_banho_gain_topup(s, 80, hygiene) > 0)
                act |= JQ_CARE_ACT_WASH;
            act |= JQ_CARE_ACT_STAGE;
        }
    } else if (s->banho_stage == JQ_BANHO_SECAR) {
        int delta = dist;
        if (s->banho_dry_work + delta > JQ_BANHO_DRY_WORK)
            delta = JQ_BANHO_DRY_WORK - s->banho_dry_work;
        if (delta < 0) delta = 0;
        s->banho_dry_work += delta;
        s->banho_wet = 100 - 100 * s->banho_dry_work / JQ_BANHO_DRY_WORK;
        if (jq_banho_gain_accrue(s, 20, delta, JQ_BANHO_DRY_WORK,
                                 hygiene) > 0)
            act |= JQ_CARE_ACT_WASH;
        if (s->banho_dry_work >= JQ_BANHO_DRY_WORK) {
            s->banho_stage = JQ_BANHO_SACUDIR;
            s->banho_shake_ms = 0;
            s->banho_wet = 0;
            s->banho_tool = -1; /* toalha volta pro varal */
            if (jq_banho_gain_topup(s, 100, hygiene) > 0)
                act |= JQ_CARE_ACT_WASH;
            act |= JQ_CARE_ACT_STAGE | JQ_CARE_ACT_SHAKE;
        }
    }
    jq_banho_update_progress(s);
    return act;
}
/* Soltar: a ferramenta volta pra casa dela no cenario; toque
 * rapido nela balanca pra ensinar o arrasto. */
static inline int jq_care_banho_release(jq_care_scene_t *s, int x, int y) {
    if (s->kind != JQ_CARE_SCENE_BANHO || s->banho_tool < 0)
        return JQ_CARE_ACT_NONE;
    int tool = s->banho_tool;
    s->banho_tool = -1;
    s->brush_on = 0;
    if (jq_banho_dist(x - s->banho_from_x, y - s->banho_from_y) < 8) {
        s->banho_wiggle_tool = tool;
        s->banho_wiggle_ms = 0;
        return JQ_CARE_ACT_WIGGLE;
    }
    return JQ_CARE_ACT_NONE;
}

static inline int jq_care_scene_finish(jq_care_scene_t *s) {
    s->done = 1;
    if (s->kind == JQ_CARE_SCENE_BANHO) {
        s->banho_stage = JQ_BANHO_PRONTO;
        s->banho_shake_ms = -1;
        s->progress = 100;
    }
    if (s->rewarded) return JQ_CARE_ACT_NONE;
    s->rewarded = 1;
    return JQ_CARE_ACT_REWARD;
}

/* Toque na cena. Depois de concluida, o proximo toque volta pra Cuidar
 * (sem recompensar de novo). Dormir: toque no Juquinha resmunga
 * (1o/2o) e o 3o acorda puto; acordado puto, o toque volta. */
static inline int jq_care_scene_tap(jq_care_scene_t *s) {
    if (s->kind == JQ_CARE_SCENE_DORMIR)
        return jq_care_dormir_tap_dog(s, 100);
    if (s->done) return JQ_CARE_ACT_RETURN;
    switch (s->kind) {
    case JQ_CARE_SCENE_COMER:
        s->bite_ms = 0; /* dispara a animacao da bocada */
        if (++s->progress >= JQ_CARE_COMER_BOCADAS)
            return JQ_CARE_ACT_BITE | jq_care_scene_finish(s);
        return JQ_CARE_ACT_BITE;
    case JQ_CARE_SCENE_BANHO:
        /* Banho e gesto nas ferramentas; toque so volta no fim
         * (tratado acima pelo done) e nao avanca etapa. */
        return JQ_CARE_ACT_NONE;
    case JQ_CARE_SCENE_SAUDE:
        /* Saude e gesto nas ferramentas (jq_saude.h); toque nao
         * aplica remedio nem paga +40 por entrada. */
        return JQ_CARE_ACT_NONE;
    default:
        return JQ_CARE_ACT_NONE;
    }
}

