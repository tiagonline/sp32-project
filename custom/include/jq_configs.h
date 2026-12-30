/* Configs (29/12/2026, desenho aprovado pelo Ti): logica pura da
 * lista rolavel e dos controles. O renderer so traduz toque/desenho
 * e chama muse_settings_*; nenhum valor e inventado aqui. */
#pragma once

typedef enum {
    JQ_CFG_NONE = -1,
    JQ_CFG_TEMPO = 0,       /* tempo de tela (stepper oficial) */
    JQ_CFG_DORMIR_CARREGADO,/* dormir quando carregado (toggle) */
    JQ_CFG_BRILHO,          /* slider 10..100 */
    JQ_CFG_VOLUME,          /* slider 0..100 */
    JQ_CFG_ALTOFALANTE,     /* toggle */
    JQ_CFG_WIFI,            /* status + toggle; linha abre redes */
    JQ_CFG_VIBRACAO,        /* toggle (haptics do SDK) */
    JQ_CFG_SONS,            /* sons dos fidgets (toggle proprio) */
    JQ_CFG_BLUETOOTH,       /* status + toggle phone setup */
    JQ_CFG_BATERIA,         /* so status */
    JQ_CFG_SOBRE,           /* so status */
    JQ_CFG_COUNT
} jq_cfg_item_t;

typedef enum {
    JQ_CFG_HIT_NONE = 0,
    JQ_CFG_HIT_ROW,      /* corpo da linha (Wi-Fi abre a lista) */
    JQ_CFG_HIT_MINUS,    /* stepper: < */
    JQ_CFG_HIT_PLUS,     /* stepper: > */
    JQ_CFG_HIT_SLIDER,   /* slider: valor em slider_pct */
    JQ_CFG_HIT_TOGGLE    /* interruptor */
} jq_cfg_hit_kind_t;

typedef struct {
    jq_cfg_item_t item;
    jq_cfg_hit_kind_t kind;
    int slider_pct;      /* 0..100 quando kind == JQ_CFG_HIT_SLIDER */
} jq_cfg_hit_t;

/* Geometria logica 233x233, compartilhada desenho/toque.
 * Lista entre o titulo e a bolinha voltar; linhas de 34 com 6 de
 * respiro, como no mockup aprovado. */
#define JQ_CFG_LIST_X0 26
#define JQ_CFG_LIST_X1 207
#define JQ_CFG_LIST_Y0 42
#define JQ_CFG_LIST_Y1 198
#define JQ_CFG_ROW_H 34
#define JQ_CFG_ROW_GAP 6
#define JQ_CFG_ROW_PITCH (JQ_CFG_ROW_H + JQ_CFG_ROW_GAP)
#define JQ_CFG_ICON_CX 45
#define JQ_CFG_LABEL_X 62
#define JQ_CFG_CTRL_X0 118   /* comeco da area de controle */
#define JQ_CFG_SLIDER_X0 124
#define JQ_CFG_SLIDER_X1 172
#define JQ_CFG_TOGGLE_X0 164
#define JQ_CFG_TOGGLE_X1 198
#define JQ_CFG_STEPPER_MINUS_CX 132
#define JQ_CFG_STEPPER_PLUS_CX 190
#define JQ_CFG_STEPPER_HIT_R 14

static inline int jq_cfg_clamp(int v, int lo, int hi) {
    return v < lo ? lo : v > hi ? hi : v;
}

/* Rolagem maxima: conteudo total menos a janela visivel. */
static inline int jq_cfg_scroll_max(void) {
    int total = JQ_CFG_COUNT * JQ_CFG_ROW_PITCH - JQ_CFG_ROW_GAP;
    int janela = JQ_CFG_LIST_Y1 - JQ_CFG_LIST_Y0;
    return total > janela ? total - janela : 0;
}
static inline int jq_cfg_scroll_clamp(int scroll) {
    return jq_cfg_clamp(scroll, 0, jq_cfg_scroll_max());
}
/* Arrastar o dedo pra cima (dy negativo) rola a lista pra baixo. */
static inline int jq_cfg_scroll_drag(int scroll, int dy) {
    return jq_cfg_scroll_clamp(scroll - dy);
}
/* Topo (y logico) da linha i com a rolagem dada. */
static inline int jq_cfg_row_y(int item, int scroll) {
    return JQ_CFG_LIST_Y0 + item * JQ_CFG_ROW_PITCH - scroll;
}

static inline int jq_cfg_is_slider(jq_cfg_item_t item) {
    return item == JQ_CFG_BRILHO || item == JQ_CFG_VOLUME;
}
static inline int jq_cfg_is_stepper(jq_cfg_item_t item) {
    return item == JQ_CFG_TEMPO;
}
static inline int jq_cfg_is_toggle(jq_cfg_item_t item) {
    return item == JQ_CFG_DORMIR_CARREGADO || item == JQ_CFG_ALTOFALANTE
        || item == JQ_CFG_WIFI || item == JQ_CFG_VIBRACAO
        || item == JQ_CFG_SONS || item == JQ_CFG_BLUETOOTH;
}

/* Valor do slider a partir do x do toque, ja limitado a faixa.
 * Brilho comeca em 10 (minimo do SDK); volume em 0. */
static inline int jq_cfg_slider_value(jq_cfg_item_t item, int x) {
    int lo = item == JQ_CFG_BRILHO ? 10 : 0;
    int pct = (x - JQ_CFG_SLIDER_X0) * 100
            / (JQ_CFG_SLIDER_X1 - JQ_CFG_SLIDER_X0);
    return lo + jq_cfg_clamp(pct, 0, 100) * (100 - lo) / 100;
}
/* X do botaozinho do slider pra um valor (desenho). */
static inline int jq_cfg_slider_x(jq_cfg_item_t item, int value) {
    int lo = item == JQ_CFG_BRILHO ? 10 : 0;
    value = jq_cfg_clamp(value, lo, 100);
    return JQ_CFG_SLIDER_X0
         + (value - lo) * (JQ_CFG_SLIDER_X1 - JQ_CFG_SLIDER_X0) / (100 - lo);
}

/* Opcoes oficiais de tempo de tela (muse_settings_ui.c do SDK). */
#define JQ_CFG_SLEEP_COUNT 6
static inline int jq_cfg_sleep_choice(int idx) {
    static const int CHOICES[JQ_CFG_SLEEP_COUNT] = { 0, 10, 30, 60, 120, 300 };
    return CHOICES[jq_cfg_clamp(idx, 0, JQ_CFG_SLEEP_COUNT - 1)];
}
/* Indice da opcao mais perto do valor salvo (valor fora da lista,
 * ex. vindo do celular, cai na opcao mais proxima sem inventar). */
static inline int jq_cfg_sleep_index(int secs) {
    int best = 0, best_d = 1 << 30;
    for (int i = 0; i < JQ_CFG_SLEEP_COUNT; i++) {
        int d = jq_cfg_sleep_choice(i) - secs;
        if (d < 0) d = -d;
        if (d < best_d) { best_d = d; best = i; }
    }
    return best;
}
/* Stepper de tempo de tela: gira em volta (nunca -> ... -> 5 min -> nunca). */
static inline int jq_cfg_sleep_step(int secs, int dir) {
    int i = jq_cfg_sleep_index(secs) + (dir < 0 ? -1 : 1);
    i %= JQ_CFG_SLEEP_COUNT;
    if (i < 0) i += JQ_CFG_SLEEP_COUNT;
    return jq_cfg_sleep_choice(i);
}
/* Toque na lista: linha, controle ou nada. Fora da janela visivel
 * (titulo/bolinha voltar) nao acerta linha escondida pela rolagem. */
static inline jq_cfg_hit_t jq_cfg_hit(int x, int y, int scroll) {
    jq_cfg_hit_t hit = { JQ_CFG_NONE, JQ_CFG_HIT_NONE, 0 };
    if (x < JQ_CFG_LIST_X0 || x > JQ_CFG_LIST_X1
        || y < JQ_CFG_LIST_Y0 || y > JQ_CFG_LIST_Y1)
        return hit;
    int rel = y - JQ_CFG_LIST_Y0 + jq_cfg_scroll_clamp(scroll);
    int item = rel / JQ_CFG_ROW_PITCH;
    if (item < 0 || item >= JQ_CFG_COUNT) return hit;
    if (rel - item * JQ_CFG_ROW_PITCH >= JQ_CFG_ROW_H) return hit; /* respiro */
    hit.item = (jq_cfg_item_t)item;
    hit.kind = JQ_CFG_HIT_ROW;
    int cy = jq_cfg_row_y(item, scroll) + JQ_CFG_ROW_H / 2;
    if (jq_cfg_is_slider(hit.item) && x >= JQ_CFG_SLIDER_X0 - 8
        && x <= JQ_CFG_SLIDER_X1 + 8
        && y >= cy - 1) { /* so a metade da barra; o resto rola a lista */
        hit.kind = JQ_CFG_HIT_SLIDER;
        hit.slider_pct = jq_cfg_slider_value(hit.item, x);
    } else if (jq_cfg_is_stepper(hit.item)) {
        int dm = x - JQ_CFG_STEPPER_MINUS_CX, dp = x - JQ_CFG_STEPPER_PLUS_CX;
        int dy = y - cy;
        if (dm * dm + dy * dy <= JQ_CFG_STEPPER_HIT_R * JQ_CFG_STEPPER_HIT_R)
            hit.kind = JQ_CFG_HIT_MINUS;
        else if (dp * dp + dy * dy
                 <= JQ_CFG_STEPPER_HIT_R * JQ_CFG_STEPPER_HIT_R)
            hit.kind = JQ_CFG_HIT_PLUS;
    } else if (jq_cfg_is_toggle(hit.item)
               && x >= JQ_CFG_TOGGLE_X0 - 6 && x <= JQ_CFG_TOGGLE_X1 + 4) {
        hit.kind = JQ_CFG_HIT_TOGGLE;
    }
    return hit;
}

/* ---------- gesto: rolar, deslizar a barra ou ainda nao sei ----------
 * Nada muda de valor no primeiro toque: so depois de ver pra onde o
 * dedo foi (ou quando solta parado, que vale como toque). */
typedef enum { JQ_CFG_G_WAIT = 0, JQ_CFG_G_SCROLL, JQ_CFG_G_SLIDE } jq_cfg_gesture_t;
static inline jq_cfg_gesture_t jq_cfg_gesture(int dx, int dy, int on_slider) {
    int ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy;
    if (on_slider && ax > 6 && ax > ay) return JQ_CFG_G_SLIDE;
    if (ay > 6 || ax > 10) return JQ_CFG_G_SCROLL;
    return JQ_CFG_G_WAIT;
}

/* ---------- toque duplo pra acao que derruba a rede ---------- */
#define JQ_CFG_CONFIRM_MS 3000u
typedef struct { int key; unsigned at; } jq_cfg_confirm_t;
/* 1 = confirmado (segundo toque na mesma coisa dentro do prazo). */
static inline int jq_cfg_confirm(jq_cfg_confirm_t *c, int key, unsigned now) {
    if (c->key == key && now - c->at < JQ_CFG_CONFIRM_MS) { c->key = 0; return 1; }
    c->key = key;
    c->at = now;
    return 0;
}
static inline int jq_cfg_confirming(const jq_cfg_confirm_t *c, int key, unsigned now) {
    return c->key == key && now - c->at < JQ_CFG_CONFIRM_MS;
}

/* ---------- sono reconciliado com o ajuste do usuario ----------
 * O ajuste manda no automatico: timeout 0 (nunca) nao dorme sozinho;
 * timeout > 0 entra no sono economico dele. Ja dormindo (inclusive
 * pelo gesto explicito com "nunca"), o corte de energia na bateria
 * continua sendo seguranca e NAO e vetado pelo "nunca":
 * max(150 s, timeout + 120 s) de inatividade, so na bateria.
 * hold_on = tela segurada acesa por estar carregada com "dormir
 * quando carregado" desligado: nao entra no sono enquanto segurar
 * (mas gesto explicito apaga mesmo assim, no renderer). */
typedef enum {
    JQ_CFG_SLEEP_NONE = 0, JQ_CFG_SLEEP_ENTER, JQ_CFG_SLEEP_POWEROFF
} jq_cfg_sleep_action_t;

static inline float jq_cfg_poweroff_after_s(int timeout_s) {
    float t = (float)timeout_s + 120.0f;
    return t < 150.0f ? 150.0f : t;
}
static inline jq_cfg_sleep_action_t jq_cfg_sleep_decide(
        float idle_s, int busy, int sleeping, int on_battery,
        int timeout_s, int hold_on) {
    if (busy) return JQ_CFG_SLEEP_NONE;
    if (sleeping) /* corte nao e vetado pelo "nunca" (auditoria 30/12) */
        return (on_battery && idle_s >= jq_cfg_poweroff_after_s(timeout_s))
             ? JQ_CFG_SLEEP_POWEROFF : JQ_CFG_SLEEP_NONE;
    if (timeout_s <= 0 || hold_on) return JQ_CFG_SLEEP_NONE;
    return idle_s >= (float)timeout_s ? JQ_CFG_SLEEP_ENTER
                                       : JQ_CFG_SLEEP_NONE;
}
/* Tela segurada acesa: "dormir quando carregado" desligado e o
 * aparelho carregado no cabo (carga terminou ou >= 90%, como o SDK). */
static inline int jq_cfg_hold_on(int sleep_when_charged, int usb,
                                 int charge_done, int battery_pct) {
    if (sleep_when_charged || !usb) return 0;
    return charge_done || battery_pct >= 90;
}
