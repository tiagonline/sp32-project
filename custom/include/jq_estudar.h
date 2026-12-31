/* Cena Estudar interativa (mockup aprovado 31/12/2026): logica pura.
 * Licao de 5 perguntas, materia por licao em rodizio (contas, cores,
 * figura igual, ABC), nota 5..10 com estrelas, recusa por cansaco
 * (cochilo) e cabeca cheia (3 licoes), anti-farm com sessao fora da
 * cena. O renderer so desenha e aplica os eventos separados
 * JQ_EV_STUDY_HIT (+4) e JQ_EV_LESSON (-8); JQ_EV_STUDY e jq_quiz_t
 * seguem intactos pra compatibilidade. */
#ifndef JQ_ESTUDAR_H
#define JQ_ESTUDAR_H

#include <stdint.h>
#include <string.h>

#define JQ_ESTUDAR_PERGUNTAS 5
#define JQ_ESTUDAR_CARTAS 3
#define JQ_ESTUDAR_LIMITE_LICOES 3
#define JQ_ESTUDAR_CANSADO_ABAIXO 20
#define JQ_ESTUDAR_ACERTO_MS 1200
#define JQ_ESTUDAR_ERRO_MS 1200
#define JQ_ESTUDAR_NOTA_MS 1200
#define JQ_ESTUDAR_DECAY_MS 1800000u /* -1 licao a cada 30 min */
#define JQ_ESTUDAR_CARD_X0 40
#define JQ_ESTUDAR_CARD_DX 53
#define JQ_ESTUDAR_CARD_Y 164
#define JQ_ESTUDAR_CARD_W 46
#define JQ_ESTUDAR_CARD_H 36

typedef enum {
    JQ_MATERIA_CONTAS = 0, JQ_MATERIA_CORES,
    JQ_MATERIA_FIGURA, JQ_MATERIA_ABC, JQ_MATERIA_COUNT
} jq_materia_t;

/* Como a cena abre (decidido na entrada, com energia/saber reais). */
typedef enum {
    JQ_ESTUDAR_ABRE_LICAO = 0, /* pergunta na lousa */
    JQ_ESTUDAR_ABRE_SELO,      /* nota da licao fechada (anti-farm) */
    JQ_ESTUDAR_ABRE_CANSADO,   /* energia < 20: cochila no caderno */
    JQ_ESTUDAR_ABRE_CHEIA      /* 3 licoes: cabeca cheia */
} jq_estudar_open_t;

/* Resultado de um toque numa carta (flags pro renderer aplicar). */
enum {
    JQ_ESTUDAR_ACT_NONE = 0,
    JQ_ESTUDAR_ACT_HIT = 1,    /* +4 de saber (mesmo apos erro) */
    JQ_ESTUDAR_ACT_LESSON = 2, /* -8 de energia (1o acerto da licao) */
    JQ_ESTUDAR_ACT_WRONG = 4   /* errou: mesma pergunta, sem punicao */
};

typedef struct {
    int initialized;
    uint32_t rng;
    int materia;        /* jq_materia_t da licao atual */
    int last_materia;   /* anterior (-1 = nenhuma): rodizio nao repete */
    int active;         /* licao em andamento (sessao fora da cena) */
    int done;           /* licao fechada, selo aguardando saber cair */
    int question;       /* 0..4 */
    int points;         /* 2 de primeira, 1 depois de errar */
    int hits;
    int errou;          /* ja errou nesta pergunta */
    int disabled_mask;  /* cartas erradas apagadas (persiste ao sair) */
    int correct;        /* indice da carta certa */
    int target;         /* resposta: soma, cor, figura ou letra 0..4 */
    int a, b;           /* contas: parcelas (soma ate 5) */
    int opt[JQ_ESTUDAR_CARTAS];
    int energia_cobrada;
    int nota;           /* 5..10 quando done */
    int saber_fechamento; /* saber ao fechar: nova licao apos cair 4 */
    int licoes;         /* contador cabeca cheia */
    uint32_t decay_ms;
    /* animacao transitoria (nao e progresso) */
    int hit_ms;         /* >=0: comemorando acerto */
    int wrong_ms;       /* >=0: cabeca torta do erro */
    int nota_ms;        /* tempo do selo (numero sobe, estrelas) */
    int selected;       /* carta tocada por ultimo (-1 nenhuma) */
    int touch_x, touch_y, touch_ms; /* anel branco no dedo */
    int open_mode;      /* jq_estudar_open_t da entrada atual */
} jq_estudar_t;

static inline uint32_t jq_estudar_rand(jq_estudar_t *s) {
    uint32_t x = s->rng ? s->rng : 0x9e3779b9u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    s->rng = x;
    return x;
}
static inline int jq_estudar_below(jq_estudar_t *s, int n) {
    return (int)(jq_estudar_rand(s) % (uint32_t)n);
}

static inline void jq_estudar_init(jq_estudar_t *s) {
    memset(s, 0, sizeof *s);
    s->initialized = 1;
    s->last_materia = -1;
    s->selected = -1;
    s->hit_ms = -1;
    s->wrong_ms = -1;
    s->touch_ms = -1;
}

/* Gera a pergunta atual conforme a materia. Opcoes sempre distintas
 * e a certa presente; contas somam ate 5 com jabuticabas pra contar. */
static inline void jq_estudar_question(jq_estudar_t *s) {
    s->errou = 0;
    s->disabled_mask = 0;
    s->selected = -1;
    s->hit_ms = -1;
    s->wrong_ms = -1;
    int pool[8], npool = 0;
    if (s->materia == JQ_MATERIA_CONTAS) {
        s->a = 1 + jq_estudar_below(s, 4);            /* 1..4 */
        s->b = 1 + jq_estudar_below(s, 5 - s->a);     /* soma <= 5 */
        s->target = s->a + s->b;
        for (int v = 1; v <= 6; v++)
            if (v != s->target) pool[npool++] = v;
    } else {
        int total = s->materia == JQ_MATERIA_CORES ? 5
                  : s->materia == JQ_MATERIA_FIGURA ? 5 : 5;
        s->target = jq_estudar_below(s, total);
        for (int v = 0; v < total; v++)
            if (v != s->target) pool[npool++] = v;
    }
    /* duas erradas distintas sorteadas do pool */
    int i1 = jq_estudar_below(s, npool);
    int wrong1 = pool[i1];
    pool[i1] = pool[--npool];
    int wrong2 = pool[jq_estudar_below(s, npool)];
    s->correct = jq_estudar_below(s, JQ_ESTUDAR_CARTAS);
    int w = 0;
    for (int i = 0; i < JQ_ESTUDAR_CARTAS; i++)
        s->opt[i] = i == s->correct ? s->target
                                    : (w++ == 0 ? wrong1 : wrong2);
}

static inline void jq_estudar_new_lesson(jq_estudar_t *s) {
    int m;
    do { m = jq_estudar_below(s, JQ_MATERIA_COUNT); }
    while (m == s->last_materia);
    s->last_materia = s->materia = m;
    s->active = 1;
    s->done = 0;
    s->question = 0;
    s->points = 0;
    s->hits = 0;
    s->nota = 0;
    s->nota_ms = 0;
    s->energia_cobrada = 0;
    jq_estudar_question(s);
}

/* Abre a cena: retoma a sessao, mostra o selo, recusa cansado/cheia
 * ou comeca licao nova. seed so alimenta o sorteio. */
static inline jq_estudar_open_t jq_estudar_open(jq_estudar_t *s,
                                                uint32_t seed,
                                                int energy, int study) {
    if (!s->initialized) jq_estudar_init(s);
    if (seed) s->rng ^= seed;
    s->touch_ms = -1;
    if (s->done && study <= s->saber_fechamento - 4) {
        s->done = 0; /* saber caiu: libera licao nova */
        s->active = 0;
    }
    if (s->done) s->open_mode = JQ_ESTUDAR_ABRE_SELO;
    else if (energy < JQ_ESTUDAR_CANSADO_ABAIXO)
        s->open_mode = JQ_ESTUDAR_ABRE_CANSADO; /* progresso guardado */
    else if (!s->active && s->licoes >= JQ_ESTUDAR_LIMITE_LICOES)
        s->open_mode = JQ_ESTUDAR_ABRE_CHEIA;
    else {
        if (!s->active) jq_estudar_new_lesson(s);
        s->open_mode = JQ_ESTUDAR_ABRE_LICAO;
    }
    return (jq_estudar_open_t)s->open_mode;
}

/* Toque numa carta. study = saber antes do +4 (pro fechamento).
 * Durante comemoracao/erro, toque nao responde (igual mastigacao). */
static inline int jq_estudar_answer(jq_estudar_t *s, int idx, int study) {
    if (!s->active || s->done || s->hit_ms >= 0 || s->wrong_ms >= 0)
        return JQ_ESTUDAR_ACT_NONE;
    if (idx < 0 || idx >= JQ_ESTUDAR_CARTAS
        || (s->disabled_mask & (1 << idx)))
        return JQ_ESTUDAR_ACT_NONE;
    s->selected = idx;
    if (idx != s->correct) {
        s->errou = 1;
        s->disabled_mask |= 1 << idx;
        s->wrong_ms = 0;
        return JQ_ESTUDAR_ACT_WRONG; /* sem punicao nenhuma */
    }
    int act = JQ_ESTUDAR_ACT_HIT;
    if (!s->energia_cobrada) {
        s->energia_cobrada = 1;
        act |= JQ_ESTUDAR_ACT_LESSON;
    }
    s->points += s->errou ? 1 : 2;
    s->hits++;
    s->hit_ms = 0;
    if (s->question >= JQ_ESTUDAR_PERGUNTAS - 1) {
        int saber = study + 4;
        s->saber_fechamento = saber > 100 ? 100 : saber;
    }
    return act;
}

/* Avanca animacoes e o relogio do contador de licoes. Chamado sempre
 * (dentro e fora da cena): sair no meio da comemoracao nao trava a
 * pergunta nem repaga. */
static inline void jq_estudar_tick(jq_estudar_t *s, uint32_t dt_ms) {
    if (!s->initialized) return;
    if (s->licoes > 0) {
        s->decay_ms += dt_ms;
        while (s->decay_ms >= JQ_ESTUDAR_DECAY_MS && s->licoes > 0) {
            s->decay_ms -= JQ_ESTUDAR_DECAY_MS;
            s->licoes--;
        }
        if (s->licoes == 0) s->decay_ms = 0;
    }
    if (s->touch_ms >= 0) {
        s->touch_ms += (int)dt_ms;
        if (s->touch_ms >= 240) s->touch_ms = -1;
    }
    if (s->wrong_ms >= 0) {
        s->wrong_ms += (int)dt_ms;
        if (s->wrong_ms >= JQ_ESTUDAR_ERRO_MS) s->wrong_ms = -1;
    }
    if (s->done) s->nota_ms += (int)dt_ms;
    if (s->hit_ms >= 0) {
        s->hit_ms += (int)dt_ms;
        if (s->hit_ms >= JQ_ESTUDAR_ACERTO_MS) {
            s->hit_ms = -1;
            if (s->question >= JQ_ESTUDAR_PERGUNTAS - 1) {
                s->done = 1;
                s->active = 0;
                s->nota = s->points; /* 5..10 */
                s->nota_ms = 0;
                s->licoes++;         /* cabeca cheia conta daqui */
                if (s->open_mode == JQ_ESTUDAR_ABRE_LICAO)
                    s->open_mode = JQ_ESTUDAR_ABRE_SELO;
            } else {
                s->question++;
                jq_estudar_question(s);
            }
        }
    }
}

/* Dormiu: contador de licoes zera (descansou de verdade). */
static inline void jq_estudar_sleep_reset(jq_estudar_t *s) {
    if (!s->initialized) return;
    s->licoes = 0;
    s->decay_ms = 0;
}

static inline int jq_estudar_stars(int nota) {
    return nota >= 9 ? 3 : nota >= 7 ? 2 : 1;
}
static inline const char *jq_estudar_praise(int nota) {
    return nota >= 9 ? "PARABENS!" : nota >= 7 ? "MUITO BEM!"
                                               : "APRENDI!";
}
/* Nota exibida subindo de 5 ate a nota em ~1,2 s. */
static inline int jq_estudar_nota_shown(const jq_estudar_t *s) {
    if (s->nota_ms >= JQ_ESTUDAR_NOTA_MS) return s->nota;
    return 5 + (s->nota - 5) * s->nota_ms / JQ_ESTUDAR_NOTA_MS;
}
/* Estrelas acesas uma a uma durante a subida da nota. */
static inline int jq_estudar_stars_lit(const jq_estudar_t *s) {
    int total = jq_estudar_stars(s->nota);
    int lit = s->nota_ms * (total + 1) / JQ_ESTUDAR_NOTA_MS;
    return lit > total ? total : lit;
}
static inline int jq_estudar_card_at(int lx, int ly) {
    if (ly < JQ_ESTUDAR_CARD_Y || ly >= JQ_ESTUDAR_CARD_Y + JQ_ESTUDAR_CARD_H)
        return -1;
    for (int i = 0; i < JQ_ESTUDAR_CARTAS; i++) {
        int x = JQ_ESTUDAR_CARD_X0 + i * JQ_ESTUDAR_CARD_DX;
        if (lx >= x && lx < x + JQ_ESTUDAR_CARD_W) return i;
    }
    return -1;
}
static inline int jq_estudar_card_cx(int i) {
    return JQ_ESTUDAR_CARD_X0 + i * JQ_ESTUDAR_CARD_DX
         + JQ_ESTUDAR_CARD_W / 2;
}

#endif
