/* Fidgets V1+V2 (25/12/2026, aprovado pelo Ti) — nucleo portatil testavel.
 * V1: bolha pra estourar + apertar o Juquinha. V2 (requisitos do Ti):
 * spinner com inercia de verdade, corda de violao vibrando, catraca fluida
 * com sensacao ao passar pelo pino/lingueta. Bolinha solta (pedido do Ti):
 * fisica 2D com gravidade/inclinacao, quique na borda circular perdendo
 * velocidade ate repousar no fundo. Ziper (27/12/2026): puxar o cursor
 * pra baixo abre, pra cima fecha, tec por dente cruzado. Branco sobre
 * preto AMOLED.
 * Coordenadas logicas 233x233 (metade da tela 466, igual a arte v3).
 * Sem alocacao dinamica; renderer desenha, SDK entrega o toque. */
#ifndef FIDGET_H
#define FIDGET_H
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define JQ_FIDGET_W 233
#define JQ_BUBBLE_MAX 64
#define JQ_BUBBLE_R 17          /* raio logico (~60px na tela) */
#define JQ_BUBBLE_REINFLATE_MS 2600
#define JQ_BUBBLE_POP_FX_MS 460   /* estouro animado: afunda, anel, particulas */
#define JQ_BUBBLE_INFLATE_MS 520  /* reinfla elastico (overshoot) */
#define JQ_FIDGET_TIMEOUT_MS 120000  /* 2 min sem tocar -> AOD */

typedef enum { JQ_TOUCH_DOWN = 0, JQ_TOUCH_MOVE, JQ_TOUCH_UP } jq_touch_phase_t;

/* Retorno bitmask dos toques: o que aconteceu pra personalidade/som. */
enum {
    JQ_FG_NONE = 0,
    JQ_FG_POP = 1 << 0,      /* bolha estourou (pop baixinho) */
    JQ_FG_PET = 1 << 1,      /* carinho: afeto sobe */
    JQ_FG_SQUEEZE = 1 << 2,  /* aperto na bochecha (careta) */
    JQ_FG_ANGRY = 1 << 3,    /* exagerou: puto, reclama */
    JQ_FG_CALM = 1 << 4,     /* sessao de bolha acalmou */
    JQ_FG_NOTE = 1 << 5,     /* corda tocou (ver guitar.notes_mask) */
    JQ_FG_TEC = 1 << 6,      /* dente da catraca passou pela lingueta */
    JQ_FG_BUZZ = 1 << 7,     /* catraca rapida: tec vira zumbido */
    JQ_FG_DIZZY = 1 << 8,    /* giro forte: Juquinha tonto */
    JQ_FG_BOUNCE = 1 << 9,   /* bolinha bateu na borda (tec seco) */
    JQ_FG_WIN = 1 << 10,     /* labirinto: chegou ao centro */
    JQ_FG_ZIP = 1 << 11,     /* ziper: dente(s) cruzado(s), ver zipper */
    JQ_FG_CLICK = 1 << 12    /* clique seco: toque/troca/carinha/newton */
};

typedef struct {
    int16_t x, y;
    uint8_t state;        /* 0 cheia, 1 estourada, 2 inflando */
    uint32_t since_ms;    /* quando estourou */
} jq_bubble_t;

typedef struct {
    jq_bubble_t bubbles[JQ_BUBBLE_MAX];
    int count;
    int popped_total;     /* sessao, discreto, sem recorde */
    int last_pop;         /* indice do ultimo estouro (-1 nenhum) */
    uint32_t last_pop_ms;
    bool touching;
    uint32_t calm_mark;   /* popped_total no ultimo evento de calma */
} jq_bubble_fidget_t;

typedef enum {
    JQ_SQ_NEUTRAL = 0, JQ_SQ_SQUEEZED, JQ_SQ_ANGRY, JQ_SQ_HAPPY
} jq_squeeze_mood_t;

typedef struct {
    float amount;         /* 0..1 deformacao atual da bochecha */
    float target;         /* alvo enquanto aperta */
    int side;             /* -1 esquerda, +1 direita, 0 nenhuma */
    bool touching;
    int last_x, last_y;
    uint32_t down_ms;
    float irritation;     /* 0..1, sobe apertando forte/repetido, cai com tempo */
    jq_squeeze_mood_t mood;
    uint32_t mood_until_ms;
    bool angry_fired;     /* evento puto ja disparado neste aperto */
} jq_squeeze_fidget_t;

/* --- V2: spinner com inercia (centro logico 116,116 = aro) --- */
#define JQ_SPINNER_CX 116
#define JQ_SPINNER_CY 116
#define JQ_SPINNER_MAX_VEL 42.0f   /* rad/s, ~6,7 voltas/s */
#define JQ_SPINNER_DIZZY_VEL 12.0f
typedef struct {
    float angle;          /* rad */
    float vel;            /* rad/s, sinal = sentido */
    bool dragging;
    float last_touch_angle;
    uint32_t last_move_ms;
    bool dizzy_fired;
} jq_spinner_fidget_t;

/* --- V2: corda de violao (6 cordas verticais, mi la re sol si mi) --- */
#define JQ_STRING_COUNT 6
#define JQ_STRING_X0 56  /* centradas: 56..176, centro 116 (boca) */
#define JQ_STRING_DX 24
#define JQ_STRING_Y0 24
#define JQ_STRING_Y1 208
typedef struct {
    float amp;            /* amplitude atual da vibracao (px logicos) */
    float phase;          /* fase da onda */
    uint32_t last_pluck_ms;
} jq_string_t;
typedef struct {
    jq_string_t strings[JQ_STRING_COUNT];
    bool touching;
    int last_x, last_y;
    uint32_t last_move_ms;
    int notes_mask;       /* cordas tocadas no ultimo toque/arrastar */
    int last_note;        /* 0..5, -1 nenhuma */
    int notes_total;
    uint32_t last_note_ms;
} jq_guitar_fidget_t;
/* frequencias reais das cordas soltas (Hz), pra som quando ligar */
extern const float jq_string_freq_hz[JQ_STRING_COUNT];

/* --- V2: catraca (roda dentada + lingueta/pino, centro 116,116) --- */
#define JQ_RATCHET_CX 116
#define JQ_RATCHET_CY 116
#define JQ_RATCHET_TEETH 24
#define JQ_RATCHET_DIZZY_VEL 10.0f
typedef struct {
    float angle;          /* rad */
    float vel;            /* rad/s */
    bool dragging;
    float last_touch_angle;
    uint32_t last_move_ms;
    float pawl_lift;      /* 0..1 lingueta levantada pelo dente */
    float pawl_vel;       /* mola da lingueta (snap ao cair no dente) */
    int tooth_index;      /* ultimo dente que passou */
    int tec_total;
    uint32_t last_tec_ms;
    int tec_window;       /* tecs recentes (zumbido) */
    bool dizzy_fired;
} jq_ratchet_fidget_t;

/* --- bolinha solta: arena circular, gravidade/inclinacao, quique --- */
#define JQ_BALL_CX 116
#define JQ_BALL_CY 116
#define JQ_BALL_ARENA_R 114    /* parede = borda da tela redonda (Ti: sem borda mediando) */
#define JQ_BALL_R 15           /* raio da bolinha */
#define JQ_BALL_GRAVITY 260.0f /* px logicos/s^2, repouso no fundo */
#define JQ_BALL_TRAIL 14
#define JQ_BALL_GRAB_R 32      /* raio generoso pra pegar com o dedo */
typedef struct {
    float x, y;           /* centro da bolinha (logico 233) */
    float vx, vy;         /* px logicos/s */
    float gx, gy;         /* gravidade/inclinacao atual (IMU na placa;
                             arrastar simula no simulador) */
    bool dragging;        /* dedo inclinando a "mesa" */
    int drag_x0, drag_y0, last_x, last_y;
    uint32_t last_move_ms;
    bool grabbing;        /* dedo pegou a bolinha: arrastar e arremessar */
    float grab_dx, grab_dy; /* centro da bolinha - dedo ao pegar */
    float finger_vx, finger_vy; /* velocidade do dedo (arremesso) */
    bool resting;         /* parada no fundo, esperando inclinacao */
    int bounce_total;
    uint32_t last_bounce_ms;
    float last_impact;    /* 0..1 forca do ultimo quique */
    float impact_nx, impact_ny; /* normal da parede no ultimo quique (efeito) */
    float trail_x[JQ_BALL_TRAIL], trail_y[JQ_BALL_TRAIL];
    int trail_head;
    uint32_t trail_ms;
} jq_ball_fidget_t;

/* --- labirinto circular: aneis concentricos com abertura, bolinha
 * pequena rolando pelos corredores ate o centro (ideia da foto de referência que o
 * Ti mandou). Inclinacao = gravidade (IMU na placa; arrastar simula). */
#define JQ_MAZE_CX 116
#define JQ_MAZE_CY 116
#define JQ_MAZE_RINGS 5        /* paredes: 112 fechada + 90/68/46/24 c/ abertura (tela toda) */
#define JQ_MAZE_BALL_R 5.5f
#define JQ_MAZE_GRAVITY 230.0f
#define JQ_MAZE_GOAL_R 8.0f    /* chegou: centro a menos disso */
#define JQ_MAZE_CELEBRATE_MS 1800
extern const float jq_maze_ring_r[JQ_MAZE_RINGS];
typedef struct {
    float x, y, vx, vy;
    float gx, gy;              /* inclinacao atual (IMU/arrastar) */
    float gap_angle[JQ_MAZE_RINGS]; /* abertura de cada anel (0 = fechado) */
    uint32_t rng;
    int level;                 /* labirintos vencidos na sessao */
    bool dragging;
    int drag_x0, drag_y0, last_x, last_y;
    uint32_t last_move_ms;
    bool celebrating;
    uint32_t celebrate_until_ms;
    uint32_t won_ms;
    int wall_hits;
    uint32_t last_hit_ms;
    float last_impact;         /* 0..1 forca da ultima batida na parede */
} jq_maze_fidget_t;

/* --- ziper que se puxa com o dedo (27/12/2026) ---
 * Trilho vertical centrado no aro. Cursor no topo = fechado; puxar
 * pra BAIXO abre (acima do cursor os dentes se separam em V, abaixo
 * continuam intercalados), puxar pra CIMA fecha. Pegar perto do
 * cursor/puxador ou no trilho arrasta RELATIVO (offset guardado no
 * toque: nunca teleporta). Soltar mantem a posicao, com assentamento
 * curtinho pro dente mais proximo. So toque: sem IMU. */
#define JQ_ZIPPER_CX 116
#define JQ_ZIPPER_TOP_Y 14     /* cursor fechado (topo da tela) */
#define JQ_ZIPPER_BOTTOM_Y 182 /* cursor todo aberto (puxador cabe embaixo) */
#define JQ_ZIPPER_TEETH 24     /* dentes cruzados de fechado a aberto */
#define JQ_ZIPPER_GRAB_HALF_W 38 /* meia-largura da zona de pegar */
typedef struct {
    float pos;            /* 0 fechado .. 1 aberto (= fracao de abertura) */
    bool dragging;
    float grab_offset;    /* cursor_y - toque_y ao pegar (sem teleporte) */
    int last_x, last_y;
    uint32_t last_move_ms;
    int tooth_index;      /* dente atual: floor(pos * JQ_ZIPPER_TEETH) */
    int tec_total;        /* dentes cruzados na sessao */
    int last_tec_count;   /* dentes cruzados no ultimo movimento */
    int last_dir;         /* +1 abrindo, -1 fechando, 0 parado */
    uint32_t last_tec_ms;
    bool settling;        /* assentando pro dente mais proximo ao soltar */
    float settle_target;
    uint32_t calm_mark;   /* tec_total no ultimo evento de calma */
} jq_zipper_fidget_t;


/* --- carinha branca (27/12/2026): idle/menu.
 * Dois olhos ovais grandes brancos preenchidos + boquinha curva no
 * preto; expressoes feliz/surpresa/brava/estrela/coracao; olhos
 * seguem o dedo; toque curto troca a expressao. --- */
typedef enum {
    JQ_FACE_HAPPY = 0, JQ_FACE_SURPRISED, JQ_FACE_ANGRY,
    JQ_FACE_STAR, JQ_FACE_HEART, JQ_FACE_COUNT
} jq_face_expr_t;
typedef struct {
    jq_face_expr_t expr;
    float gaze_x, gaze_y;   /* -1..1, olhos seguem o dedo */
    bool touching;
    int down_x, down_y;
    uint32_t down_ms;
    uint32_t expr_since_ms;
    int taps_total;
} jq_face_fidget_t;

/* --- pendulo de Newton: 5 bolinhas penduradas por linhas
 * finas; as das pontas balancam e batem nas do meio com tec seco;
 * arrastar uma bolinha e soltar relanca. --- */
#define JQ_NEWTON_BALLS 5
#define JQ_NEWTON_PIVOT_Y 8
#define JQ_NEWTON_LEN 140.0f
#define JQ_NEWTON_R 13.0f
#define JQ_NEWTON_X0 64.0f
#define JQ_NEWTON_DX 26.0f
typedef struct {
    float theta[JQ_NEWTON_BALLS]; /* rad, 0 = pendurada */
    float vel[JQ_NEWTON_BALLS];   /* rad/s */
    int dragging;                 /* indice da bolinha no dedo, -1 nenhuma */
    uint32_t last_move_ms;
    int tec_total;
    uint32_t last_tec_ms;
    float last_impact;            /* 0..1 forca da ultima batida */
} jq_newton_fidget_t;

/* --- bolhas livres flutuantes: circulos de contorno fino
 * subindo e balancando pela tela; tocar estoura (anel+particulas)
 * e outra nasce embaixo. Diferente do pop-it em grade. --- */
#define JQ_FREEBUBBLE_MAX 14
#define JQ_FREEBUBBLE_POP_MS 380
typedef struct {
    float x, y, r;
    float vy;             /* subida px/s */
    float wobble_phase;
    uint8_t state;        /* 0 subindo, 1 estourando */
    uint32_t since_ms;
} jq_freebubble_t;
typedef struct {
    jq_freebubble_t bubbles[JQ_FREEBUBBLE_MAX];
    uint32_t rng;
    int popped_total;
    uint32_t last_pop_ms;
} jq_freebubbles_fidget_t;

/* --- figurinha sobre o disco (reel DhWTjRmhsWq, frame conferido):
 * tela preta com pontinhos de estrela; disco preenchido azul-
 * acinzentado escuro na metade inferior (diametro ~48% da tela),
 * contorno branco fino, pontinhos/ticks regulares por dentro da
 * borda girando junto, saliencia branca no topo do disco e
 * dinossaurinho branco preenchido andando sobre a circunferencia.
 * Girar com o dedo roda o disco (catraca): tec a cada tick. --- */
#define JQ_DINO_CX 116
#define JQ_DINO_CY 152
#define JQ_DINO_R 56.0f
#define JQ_DINO_TICKS 24
typedef struct {
    float angle;          /* rotacao do disco, rad */
    float vel;            /* rad/s */
    bool dragging;
    float last_touch_angle;
    uint32_t last_move_ms;
    float walk_phase;     /* passinhos do dinossauro */
    int tick_index;
    int tec_total;
    uint32_t last_tec_ms;
} jq_dino_fidget_t;

typedef struct {
    jq_bubble_fidget_t bubble;
    jq_squeeze_fidget_t squeeze;
    jq_spinner_fidget_t spinner;
    jq_guitar_fidget_t guitar;
    jq_ratchet_fidget_t ratchet;
    jq_ball_fidget_t ball;
    jq_maze_fidget_t maze;
    jq_zipper_fidget_t zipper;
    jq_face_fidget_t face;
    jq_newton_fidget_t newton;
    jq_freebubbles_fidget_t freebubbles;
    jq_dino_fidget_t dino;
    int pending_events;   /* eventos do tick (som), drenar no renderer */
    uint32_t last_touch_ms;
} jq_fidgets_t;

/* --- swipe voltar (Ti, 25/12): esquerda->direita a partir da borda
 * esquerda volta pro menu em todos os fidgets (sem seta na tela).
 * Comeca na borda pra nao brigar com arrastar do spinner/violao/etc. */
#define JQ_SWIPE_BACK_EDGE_X 40   /* comeco a <=40 do aro esquerdo */
#define JQ_SWIPE_BACK_MIN_DX 64   /* arrasto minimo pra direita */
typedef struct {
    bool active;
    bool fired;
    int x0, y0;
    uint32_t t0_ms;
} jq_swipe_back_t;
void jq_swipe_back_reset(jq_swipe_back_t *s);
/* true uma unica vez quando o gesto completa (move ou up). */
bool jq_swipe_back_touch(jq_swipe_back_t *s, jq_touch_phase_t ph,
                         int x, int y, uint32_t now_ms);

void jq_fidgets_init(jq_fidgets_t *f);
/* Grade hexagonal deterministica; seed_popped>0 pre-estoura um padrao
 * (screenshot de aprovacao / demo). */
void jq_bubble_reset(jq_fidgets_t *f, int seed_popped, uint32_t now_ms);
int jq_bubble_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
int jq_squeeze_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
int jq_spinner_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
int jq_guitar_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
int jq_ratchet_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
int jq_ball_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
/* inclinacao (IMU na placa): vetor de gravidade em px/s^2 */
void jq_ball_set_tilt(jq_fidgets_t *f, float gx, float gy);
/* chacoalhar: impulso direto na bolinha */
void jq_ball_shake(jq_fidgets_t *f, float vx, float vy);
int jq_maze_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
/* inclinacao (IMU na placa): vetor de gravidade em px/s^2 */
void jq_maze_set_tilt(jq_fidgets_t *f, float gx, float gy);
/* novo labirinto (variacao por seed) e bolinha de volta ao anel externo */
void jq_maze_reset(jq_fidgets_t *f, uint32_t seed);
/* meia-largura angular da abertura do anel i (0 = parede fechada) */
float jq_maze_gap_half(int ring);
int jq_zipper_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
int jq_face_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
int jq_newton_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
/* centro logico da bolinha i (renderer/testes) */
void jq_newton_ball_pos(const jq_fidgets_t *f, int i, float *x, float *y);
/* relanca o pendulo (bolinha da ponta levantada) */
void jq_newton_reset(jq_fidgets_t *f);
int jq_freebubbles_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
int jq_dino_touch(jq_fidgets_t *f, jq_touch_phase_t ph, int x, int y, uint32_t now_ms);
/* drena eventos acumulados no tick (tec/pop/clique pra som) */
int jq_fidgets_drain_events(jq_fidgets_t *f);
/* fracao de abertura 0..1 e altura logica do cursor (renderer/testes) */
float jq_zipper_open_fraction(const jq_fidgets_t *f);
float jq_zipper_cursor_y(const jq_fidgets_t *f);
/* posicao direta (screenshot de aprovacao / demo), sem evento */
void jq_zipper_reset(jq_fidgets_t *f, float pos);
/* deslocamento horizontal da corda i na altura y (onda amortecida) */
float jq_string_offset(const jq_fidgets_t *f, int i, int y);
/* Passo de fisica/tempo; chamar a cada frame com o relogio em ms. */
void jq_fidgets_tick(jq_fidgets_t *f, uint32_t now_ms, uint32_t dt_ms);
/* true se passou do timeout de inatividade (renderer cai pro AOD). */
bool jq_fidgets_timed_out(const jq_fidgets_t *f, uint32_t now_ms);

#ifdef __cplusplus
}
#endif
#endif
