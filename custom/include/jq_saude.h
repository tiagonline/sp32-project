/* Cena Saude e vacina interativa (mockup aprovado 31/12/2026):
 * logica pura. Consultorio com 3 ferramentas (termometro, colher,
 * carimbo de vacina sem agulha), doencas que nunca matam (piso 30),
 * vacina de 30 dias e anti-farm persistente em chave propria
 * (juquinha/saude), sem tocar no jq_save_t de 48 bytes.
 * O renderer desenha, aplica JQ_EV_MEDICINE (+40, intacto),
 * JQ_EV_MED_REFUSE (-5 humor), JQ_EV_ILL_DRAIN (-1 ate o piso),
 * JQ_EV_VACCINE e JQ_EV_PET (premio do consolo) e grava a chave. */
#ifndef JQ_SAUDE_H
#define JQ_SAUDE_H

#include <stdint.h>
#include <string.h>

#define JQ_SAUDE_MAGIC 0x4A515331u /* "JQS1" */
#define JQ_SAUDE_VAC_DAYS 30
#define JQ_SAUDE_CHANCE_DIA 3     /* % dodoi/dia, vacina em dia */
#define JQ_SAUDE_CHANCE_VENCIDA 20 /* % dodoi/dia, vacina vencida */
#define JQ_SAUDE_PISO 30          /* ele nunca morre */
#define JQ_SAUDE_DRAIN_MS 1800000u /* -1 saude a cada 30 min dodoi */
#define JQ_SAUDE_MED_ACEITA_ABAIXO 60
#define JQ_SAUDE_MEDIR_MS 2000
#define JQ_SAUDE_GLUP_MS 1000
#define JQ_SAUDE_RECUSA_MS 700
#define JQ_SAUDE_PIC_MS 800
#define JQ_SAUDE_CONSOLO_MS 900   /* dedo se movendo por coracao */
#define JQ_SAUDE_CARD_X0 40
#define JQ_SAUDE_CARD_DX 53
#define JQ_SAUDE_CARD_Y 164
#define JQ_SAUDE_CARD_W 46
#define JQ_SAUDE_CARD_H 36
#define JQ_SAUDE_MOUTH_X 116
#define JQ_SAUDE_MOUTH_Y 124
#define JQ_SAUDE_MOUTH_R 38

typedef enum {
    JQ_ILL_NONE = 0, JQ_ILL_RESFRIADO, JQ_ILL_PULGA, JQ_ILL_BARRIGA,
    JQ_ILL_COUNT
} jq_illness_t;

typedef enum {
    JQ_SAUDE_TOOL_TERMOMETRO = 0, JQ_SAUDE_TOOL_COLHER,
    JQ_SAUDE_TOOL_CARIMBO, JQ_SAUDE_TOOL_COUNT
} jq_saude_tool_t;

typedef enum {
    JQ_SAUDE_NORMAL = 0, /* cartas na tela */
    JQ_SAUDE_MEDINDO,    /* termometro na boca, coluna subindo */
    JQ_SAUDE_RESULTADO,  /* selo febre/sem febre */
    JQ_SAUDE_GLUP,       /* tomando remedio, cartas travadas */
    JQ_SAUDE_CURADO,     /* pulinhos, coracoes, +40 */
    JQ_SAUDE_RECUSA,     /* virou a cara, sem custo */
    JQ_SAUDE_INSISTIU,   /* bico, -5 humor, colher apagada */
    JQ_SAUDE_PIC,        /* carimbo: olho fechado, estrelinhas */
    JQ_SAUDE_CONSOLO,    /* carinho enche 3 coracoes */
    JQ_SAUDE_SELO,       /* medalha de coragem */
    JQ_SAUDE_EM_DIA      /* tocou no carimbo em dia */
} jq_saude_mode_t;

/* Acoes pro renderer aplicar (flags). */
enum {
    JQ_SAUDE_ACT_NONE = 0,
    JQ_SAUDE_ACT_MEDICINE = 1,  /* JQ_EV_MEDICINE +40, doenca some */
    JQ_SAUDE_ACT_MED_REFUSE = 2, /* JQ_EV_MED_REFUSE -5 humor */
    JQ_SAUDE_ACT_VACCINE = 4,   /* JQ_EV_VACCINE + gravar chave */
    JQ_SAUDE_ACT_PET = 8,       /* JQ_EV_PET premio do consolo */
    JQ_SAUDE_ACT_WIGGLE = 16,   /* toque rapido: carta balanca */
    JQ_SAUDE_ACT_RETURN_FOOD = 32, /* soltou longe: volta sem gastar */
    JQ_SAUDE_ACT_DRAIN = 64,    /* JQ_EV_ILL_DRAIN (dt = pontos) */
    JQ_SAUDE_ACT_SAVE = 128,    /* gravar a chave juquinha/saude */
    JQ_SAUDE_ACT_RESULT = 256   /* termometro terminou de medir */
};

/* Chave propria (juquinha/saude). Nao tocar no jq_save_t: o leitor
 * dele exige 48 bytes exatos e descartaria save antigo. */
typedef struct {
    uint32_t magic;     /* "JQS1" */
    int32_t vac_day;    /* dia local da vacina; 0 = sem data ainda,
                           -1 = tomou sem relogio (datar quando der) */
    int32_t roll_day;   /* ultimo sorteio de dodoi */
    int32_t refuse_day; /* dia das recusas do remedio */
    uint8_t illness;    /* jq_illness_t */
    uint8_t consolo;    /* 0..3 coracoes; 0xFF = nada pendente */
    uint8_t refusals;   /* recusas de hoje (2a custa -5, 1x/dia) */
    uint8_t reserved;
} jq_saude_save_t;

typedef struct {
    int initialized;
    jq_saude_save_t sv;
    int mode;           /* jq_saude_mode_t */
    int mode_ms;        /* tempo no modo animado */
    int drag_tool;      /* ferramenta arrastada; -1 nenhuma */
    int drag_x, drag_y, from_x, from_y;
    int wiggle_tool, wiggle_ms;
    int fever;          /* resultado do termometro */
    int consolo_ms;     /* carinho acumulado pro coracao atual */
    int finger_down, finger_x, finger_y, finger_moved_ms;
    uint32_t drain_ms;  /* acumula o dano da doenca */
    uint32_t rng;
} jq_saude_t;

static inline uint32_t jq_saude_rand(jq_saude_t *s) {
    uint32_t x = s->rng ? s->rng : 0x9e3779b9u;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    s->rng = x;
    return x;
}

/* Dia local a partir da data civil (algoritmo days-from-civil);
 * 0 quando nao ha data (relogio nao sincronizado). */
static inline int32_t jq_saude_day(int year, int month, int day) {
    if (year < 2025 || month < 1 || month > 12 || day < 1 || day > 31)
        return 0;
    int y = year - (month <= 2);
    int era = y / 400;
    unsigned yoe = (unsigned)(y - era * 400);
    unsigned mp = (unsigned)((month + 9) % 12);
    unsigned doy = (153 * mp + 2) / 5 + (unsigned)day - 1;
    unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return (int32_t)(era * 146097 + (int)doe - 719468);
}
/* Inverso: dia -> data civil (pro quadro da vacina). */
static inline void jq_saude_civil(int32_t z, int *year, int *month,
                                  int *day) {
    z += 719468;
    int era = (z >= 0 ? z : z - 146096) / 146097;
    unsigned doe = (unsigned)(z - era * 146097);
    unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    int y = (int)yoe + era * 400;
    unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    unsigned mp = (5 * doy + 2) / 153;
    *day = (int)(doy - (153 * mp + 2) / 5 + 1);
    *month = (int)(mp < 10 ? mp + 3 : mp - 9);
    *year = y + (*month <= 2);
}

static inline void jq_saude_init(jq_saude_t *s) {
    memset(s, 0, sizeof *s);
    s->initialized = 1;
    s->sv.magic = JQ_SAUDE_MAGIC;
    s->sv.consolo = 0xFF;
    s->mode = JQ_SAUDE_NORMAL;
    s->drag_tool = -1;
    s->wiggle_tool = -1;
    s->wiggle_ms = -1;
}
/* Carrega a chave salva; invalida/ausente = comeca limpo (save
 * antigo sem a chave: sem doenca, vacina contando de hoje). */
static inline int jq_saude_load(jq_saude_t *s, const jq_saude_save_t *sv) {
    jq_saude_init(s);
    if (!sv || sv->magic != JQ_SAUDE_MAGIC) return 0;
    s->sv = *sv;
    if (s->sv.illness >= JQ_ILL_COUNT) s->sv.illness = JQ_ILL_NONE;
    if (s->sv.consolo > 3 && s->sv.consolo != 0xFF) s->sv.consolo = 0xFF;
    if (s->sv.consolo != 0xFF) s->mode = JQ_SAUDE_CONSOLO;
    return 1;
}

static inline int jq_saude_expired(const jq_saude_t *s, int32_t today) {
    if (today <= 0) return 0;          /* sem relogio: nao vence */
    if (s->sv.vac_day == 0) return 1;  /* nunca tomou (com relogio) */
    if (s->sv.vac_day < 0) return 0;   /* tomou sem relogio: em dia */
    return today > s->sv.vac_day + JQ_SAUDE_VAC_DAYS;
}
static inline int jq_saude_fever(int illness) {
    return illness == JQ_ILL_RESFRIADO || illness == JQ_ILL_BARRIGA;
}
static inline int jq_saude_med_accepted(const jq_saude_t *s, int health) {
    return s->sv.illness != JQ_ILL_NONE
        || health < JQ_SAUDE_MED_ACEITA_ABAIXO;
}

/* Virada de dia / relogio chegando. Devolve flags: DRAIN com os
 * pontos em *drain_pts (no maximo 1 dia de dano na volta) e SAVE
 * quando algo mudou. Sorteio 1x/dia, uma doenca por vez. */
static inline int jq_saude_day_tick(jq_saude_t *s, int32_t today,
                                    uint32_t seed, int health,
                                    int *drain_pts) {
    int act = JQ_SAUDE_ACT_NONE;
    if (drain_pts) *drain_pts = 0;
    if (!s->initialized) jq_saude_init(s);
    if (today <= 0) return act; /* sem relogio: nao vence nem sorteia */
    if (seed) s->rng ^= seed;
    if (s->sv.vac_day == -1) { /* vacina sem relogio ganha data */
        s->sv.vac_day = today;
        act |= JQ_SAUDE_ACT_SAVE;
    } else if (s->sv.vac_day == 0 && s->sv.roll_day == 0
               && s->sv.illness == JQ_ILL_NONE
               && s->sv.consolo == 0xFF) {
        /* save antigo sem a chave: 30 dias de folga a partir de hoje */
        s->sv.vac_day = today;
        act |= JQ_SAUDE_ACT_SAVE;
    }
    if (s->sv.vac_day > today) { /* relogio voltou pra tras */
        s->sv.vac_day = today;
        act |= JQ_SAUDE_ACT_SAVE;
    }
    if (s->sv.refuse_day != today) {
        s->sv.refuse_day = today;
        s->sv.refusals = 0;
        act |= JQ_SAUDE_ACT_SAVE;
    }
    if (s->sv.roll_day != today) {
        int first = s->sv.roll_day == 0;
        /* dano do tempo fora: no maximo 1 dia (48 pontos, piso 30) */
        if (!first && s->sv.illness != JQ_ILL_NONE && health > JQ_SAUDE_PISO) {
            int pts = health - JQ_SAUDE_PISO;
            if (pts > 48) pts = 48;
            if (drain_pts) *drain_pts = pts;
            act |= JQ_SAUDE_ACT_DRAIN;
        }
        s->sv.roll_day = today;
        act |= JQ_SAUDE_ACT_SAVE;
        if (s->sv.illness == JQ_ILL_NONE) {
            int chance = jq_saude_expired(s, today)
                             ? JQ_SAUDE_CHANCE_VENCIDA
                             : JQ_SAUDE_CHANCE_DIA;
            if ((int)(jq_saude_rand(s) % 100u) < chance) {
                s->sv.illness = (uint8_t)(1 + jq_saude_rand(s) % 3u);
            }
        }
    }
    return act;
}

/* Abre a cena: consolo pendente retoma de onde parou; o resto e
 * estado salvo (doenca/vacina/recusa), sem bonus de entrada. */
static inline void jq_saude_open(jq_saude_t *s) {
    if (!s->initialized) jq_saude_init(s);
    s->drag_tool = -1;
    s->mode_ms = 0;
    s->mode = s->sv.consolo != 0xFF ? JQ_SAUDE_CONSOLO
                                    : JQ_SAUDE_NORMAL;
}
static inline int jq_saude_card_at(int lx, int ly) {
    if (ly < JQ_SAUDE_CARD_Y || ly >= JQ_SAUDE_CARD_Y + JQ_SAUDE_CARD_H)
        return -1;
    for (int i = 0; i < JQ_SAUDE_TOOL_COUNT; i++) {
        int x = JQ_SAUDE_CARD_X0 + i * JQ_SAUDE_CARD_DX;
        if (lx >= x && lx < x + JQ_SAUDE_CARD_W) return i;
    }
    return -1;
}
static inline int jq_saude_card_cx(int i) {
    return JQ_SAUDE_CARD_X0 + i * JQ_SAUDE_CARD_DX + JQ_SAUDE_CARD_W / 2;
}

/* Pressionar: pega a ferramenta da carta (consolo/selo nao tem
 * cartas). Carimbo em dia nao arrasta: mostra VACINA EM DIA. */
static inline int jq_saude_press(jq_saude_t *s, int x, int y,
                                 int32_t today) {
    if (s->mode == JQ_SAUDE_CONSOLO) {
        s->finger_down = 1;
        s->finger_x = x; s->finger_y = y;
        s->finger_moved_ms = 0;
        return JQ_SAUDE_ACT_NONE;
    }
    if (s->mode != JQ_SAUDE_NORMAL && s->mode != JQ_SAUDE_RESULTADO
        && s->mode != JQ_SAUDE_EM_DIA)
        return JQ_SAUDE_ACT_NONE;
    int tool = jq_saude_card_at(x, y);
    if (tool < 0) return JQ_SAUDE_ACT_NONE;
    if (tool == JQ_SAUDE_TOOL_CARIMBO && !jq_saude_expired(s, today)
        && today > 0) {
        s->mode = JQ_SAUDE_EM_DIA;
        s->mode_ms = 0;
        return JQ_SAUDE_ACT_NONE;
    }
    if (tool == JQ_SAUDE_TOOL_COLHER && s->sv.refusals >= 2) {
        s->wiggle_tool = tool; /* colher apagada hoje */
        s->wiggle_ms = 0;
        return JQ_SAUDE_ACT_WIGGLE;
    }
    s->mode = JQ_SAUDE_NORMAL;
    s->drag_tool = tool;
    s->drag_x = s->from_x = x;
    s->drag_y = s->from_y = y;
    return JQ_SAUDE_ACT_NONE;
}
static inline void jq_saude_move(jq_saude_t *s, int x, int y) {
    if (s->mode == JQ_SAUDE_CONSOLO) {
        if (!s->finger_down) return;
        int dx = x - s->finger_x, dy = y - s->finger_y;
        if (dx * dx + dy * dy >= 4) s->finger_moved_ms = 200;
        s->finger_x = x; s->finger_y = y;
        return;
    }
    if (s->drag_tool < 0) return;
    s->drag_x = x;
    s->drag_y = y;
}
/* Medinho: carimbo arrastado perto do corpo, ele treme olhando. */
static inline int jq_saude_medinho(const jq_saude_t *s) {
    if (s->drag_tool != JQ_SAUDE_TOOL_CARIMBO) return 0;
    int dx = s->drag_x - 150, dy = s->drag_y - 116;
    return dx * dx + dy * dy <= 70 * 70;
}

/* Soltar a ferramenta: toque rapido balanca; longe devolve sem
 * gastar; no alvo, termometro mede, colher cura/recusa e carimbo
 * vacina. health = saude atual (aceite do remedio). */
static inline int jq_saude_release(jq_saude_t *s, int x, int y,
                                   int32_t today, int health) {
    if (s->mode == JQ_SAUDE_CONSOLO) {
        s->finger_down = 0;
        return JQ_SAUDE_ACT_NONE;
    }
    if (s->drag_tool < 0) return JQ_SAUDE_ACT_NONE;
    int tool = s->drag_tool;
    s->drag_tool = -1;
    int mdx = x - s->from_x, mdy = y - s->from_y;
    if (mdx * mdx + mdy * mdy < 64) {
        s->wiggle_tool = tool;
        s->wiggle_ms = 0;
        return JQ_SAUDE_ACT_WIGGLE;
    }
    int tx = tool == JQ_SAUDE_TOOL_CARIMBO ? 150 : JQ_SAUDE_MOUTH_X;
    int ty = tool == JQ_SAUDE_TOOL_CARIMBO ? 116 : JQ_SAUDE_MOUTH_Y;
    int tr = tool == JQ_SAUDE_TOOL_CARIMBO ? 52 : JQ_SAUDE_MOUTH_R;
    int dx = x - tx, dy = y - ty;
    if (dx * dx + dy * dy > tr * tr) return JQ_SAUDE_ACT_RETURN_FOOD;
    s->mode_ms = 0;
    if (tool == JQ_SAUDE_TOOL_TERMOMETRO) {
        s->mode = JQ_SAUDE_MEDINDO;
        return JQ_SAUDE_ACT_NONE;
    }
    if (tool == JQ_SAUDE_TOOL_COLHER) {
        if (jq_saude_med_accepted(s, health)) {
            s->mode = JQ_SAUDE_GLUP;
            s->sv.illness = JQ_ILL_NONE; /* cura junto do +40 */
            return JQ_SAUDE_ACT_MEDICINE | JQ_SAUDE_ACT_SAVE;
        }
        s->sv.refusals++;
        if (s->sv.refusals >= 2) {
            s->mode = JQ_SAUDE_INSISTIU;
            return JQ_SAUDE_ACT_MED_REFUSE | JQ_SAUDE_ACT_SAVE;
        }
        s->mode = JQ_SAUDE_RECUSA;
        return JQ_SAUDE_ACT_SAVE;
    }
    /* carimbo de vacina (sem agulha) */
    s->mode = JQ_SAUDE_PIC;
    s->sv.vac_day = today > 0 ? today : -1;
    s->sv.consolo = 0;
    s->consolo_ms = 0;
    return JQ_SAUDE_ACT_VACCINE | JQ_SAUDE_ACT_SAVE;
}

/* Toque nos estados de espera: curado/selo voltam pras cartas. */
static inline int jq_saude_tap(jq_saude_t *s) {
    if (s->mode == JQ_SAUDE_CURADO || s->mode == JQ_SAUDE_SELO
        || s->mode == JQ_SAUDE_RESULTADO || s->mode == JQ_SAUDE_EM_DIA) {
        s->mode = JQ_SAUDE_NORMAL;
        s->mode_ms = 0;
        return 1;
    }
    return 0;
}

/* Avanca animacoes, consolo e o dano da doenca. Chamado sempre
 * (dentro e fora da cena): dodoi perde -1/30 min ate o piso 30,
 * nunca abaixo por doenca. health = saude atual. */
static inline int jq_saude_tick(jq_saude_t *s, uint32_t dt_ms,
                                int health, int *drain_pts) {
    int act = JQ_SAUDE_ACT_NONE;
    if (drain_pts) *drain_pts = 0;
    if (!s->initialized) return act;
    if (s->wiggle_ms >= 0) {
        s->wiggle_ms += (int)dt_ms;
        if (s->wiggle_ms >= 450) { s->wiggle_ms = -1; s->wiggle_tool = -1; }
    }
    if (s->sv.illness != JQ_ILL_NONE) {
        s->drain_ms += dt_ms;
        int pts = 0;
        while (s->drain_ms >= JQ_SAUDE_DRAIN_MS) {
            s->drain_ms -= JQ_SAUDE_DRAIN_MS;
            if (health - pts > JQ_SAUDE_PISO) pts++;
        }
        if (pts > 0) {
            if (drain_pts) *drain_pts = pts;
            act |= JQ_SAUDE_ACT_DRAIN;
        }
    } else {
        s->drain_ms = 0;
    }
    s->mode_ms += (int)dt_ms;
    switch (s->mode) {
    case JQ_SAUDE_MEDINDO:
        if (s->mode_ms >= JQ_SAUDE_MEDIR_MS) {
            s->fever = jq_saude_fever(s->sv.illness);
            s->mode = JQ_SAUDE_RESULTADO;
            s->mode_ms = 0;
            act |= JQ_SAUDE_ACT_RESULT;
        }
        break;
    case JQ_SAUDE_GLUP:
        if (s->mode_ms >= JQ_SAUDE_GLUP_MS) {
            s->mode = JQ_SAUDE_CURADO;
            s->mode_ms = 0;
        }
        break;
    case JQ_SAUDE_RECUSA:
        if (s->mode_ms >= JQ_SAUDE_RECUSA_MS) {
            s->mode = JQ_SAUDE_NORMAL;
            s->mode_ms = 0;
        }
        break;
    case JQ_SAUDE_INSISTIU:
        if (s->mode_ms >= 1400) {
            s->mode = JQ_SAUDE_NORMAL;
            s->mode_ms = 0;
        }
        break;
    case JQ_SAUDE_PIC:
        if (s->mode_ms >= JQ_SAUDE_PIC_MS) {
            s->mode = JQ_SAUDE_CONSOLO;
            s->mode_ms = 0;
        }
        break;
    case JQ_SAUDE_CONSOLO: {
        /* carinho: dedo se movendo sobre ele enche os coracoes;
         * parar nao apaga o que ja encheu (anti-farm salvo) */
        if (s->finger_moved_ms > 0)
            s->finger_moved_ms -= (int)dt_ms;
        int over = s->finger_x >= 56 && s->finger_x <= 176
                && s->finger_y >= 52 && s->finger_y <= 164;
        if (s->finger_down && over && s->finger_moved_ms > 0
            && s->sv.consolo != 0xFF) {
            s->consolo_ms += (int)dt_ms;
            while (s->consolo_ms >= JQ_SAUDE_CONSOLO_MS
                   && s->sv.consolo < 3) {
                s->consolo_ms -= JQ_SAUDE_CONSOLO_MS;
                s->sv.consolo++;
                act |= JQ_SAUDE_ACT_SAVE;
            }
            if (s->sv.consolo >= 3) {
                s->sv.consolo = 0xFF;
                s->mode = JQ_SAUDE_SELO;
                s->mode_ms = 0;
                s->finger_down = 0;
                act |= JQ_SAUDE_ACT_PET | JQ_SAUDE_ACT_SAVE;
            }
        }
        break;
    }
    default:
        break;
    }
    return act;
}

#endif
