/* Etiqueta de atividade, popup de dado e sono de bateria (28/12/2026,
 * ideias aprovadas dos mockups inspirados no Pana Jarvis).
 * Logica pura, sem desenho: o renderer so pinta o que sai daqui.
 * Honesto: o SDK expoe escutando/pensando/falando/erro, sem nome de
 * ferramenta — a etiqueta mostra o estado generico e o cronometro. */
#pragma once
#include <string.h>
#include "jq_caption.h" /* jq_caption_fold */
#include "jq_configs.h" /* sono reconciliado + Configs */

/* ---------- etiqueta de atividade ---------- */
typedef enum {
    JQ_ACT_NONE = 0, JQ_ACT_OUVINDO, JQ_ACT_PENSANDO,
    JQ_ACT_FALANDO, JQ_ACT_ERRO
} jq_activity_t;

static inline const char *jq_activity_label(jq_activity_t a) {
    switch (a) {
    case JQ_ACT_OUVINDO:  return "OUVINDO";
    case JQ_ACT_PENSANDO: return "PENSANDO";
    case JQ_ACT_FALANDO:  return "FALANDO";
    case JQ_ACT_ERRO:     return "ERRO";
    default:              return "";
    }
}

/* Cor do cartel (0xRRGGBB): roxo pensando, como no mockup aprovado. */
static inline unsigned jq_activity_color(jq_activity_t a) {
    switch (a) {
    case JQ_ACT_OUVINDO:  return 0x5CB8FFu;
    case JQ_ACT_PENSANDO: return 0xB45CFFu;
    case JQ_ACT_FALANDO:  return 0x6FF0BFu;
    case JQ_ACT_ERRO:     return 0xFF5C5Cu;
    default:              return 0xF0A848u;
    }
}

/* "PENSANDO - 14S"; passou de um minuto vira "PENSANDO - 1M15S".
 * Retorna 0 (texto vazio) sem atividade. */
static inline int jq_activity_format(jq_activity_t a, float secs,
                                     char *out, size_t cap) {
    if (a == JQ_ACT_NONE || cap < 16) { if (cap) out[0] = 0; return 0; }
    int s = secs < 0 ? 0 : (int)secs;
    const char *lab = jq_activity_label(a);
    size_t k = 0;
    for (const char *p = lab; *p && k + 1 < cap; p++) out[k++] = *p;
    const char *sep = " - ";
    for (const char *p = sep; *p && k + 1 < cap; p++) out[k++] = *p;
    char num[12] = {0}; int n = 0;
    if (s >= 60) {
        int m = s / 60, r = s % 60;
        if (m >= 10) num[n++] = (char)('0' + m / 10 % 10);
        num[n++] = (char)('0' + m % 10);
        num[n++] = 'M';
        num[n++] = (char)('0' + r / 10);
        num[n++] = (char)('0' + r % 10);
        num[n++] = 'S';
    } else {
        if (s >= 10) num[n++] = (char)('0' + s / 10);
        num[n++] = (char)('0' + s % 10);
        num[n++] = 'S'; /* fonte 3x5 so tem maiuscula */
    }
    num[n] = 0;
    for (int i = 0; num[i] && k + 1 < cap; i++) out[k++] = num[i];
    out[k] = 0;
    return 1;
}

/* ---------- toque pra calar (parceiro Claude, 28/12/2026) ---------- */
typedef enum {
    JQ_HUSH_NONE = 0,  /* fora da tela de resposta: toque normal */
    JQ_HUSH_CLOSE,     /* resposta ja acabou: so fecha e volta pra Home */
    JQ_HUSH_STOP       /* falando/pensando: interrompe de verdade */
} jq_hush_action_t;

/* Toque na tela de resposta: falando ou pensando interrompe; nos
 * outros estados (leitura do balao, erro) so fecha, sem mandar nada. */
static inline jq_hush_action_t jq_hush_decide(int na_resposta,
                                              jq_activity_t act) {
    if (!na_resposta) return JQ_HUSH_NONE;
    return (act == JQ_ACT_FALANDO || act == JQ_ACT_PENSANDO)
         ? JQ_HUSH_STOP : JQ_HUSH_CLOSE;
}

/* Depois de calar, o balao nao reabre sozinho: a trava so solta quando
 * um turno novo comeca (ouvindo). Legenda atrasada da resposta calada
 * e ignorada enquanto a trava estiver de pe. */
static inline int jq_hush_next(int hushed, jq_activity_t act) {
    if (act == JQ_ACT_OUVINDO) return 0;
    return hushed;
}

/* Dica "TOQUE PRA CALAR": aparece no comeco de cada turno de
 * resposta (pensando/falando) e some sozinha, pra nao poluir a tela
 * durante resposta longa. O gesto continua valendo sem a dica.
 * turn_secs e o tempo desde o inicio do turno (pensando e falando
 * contam juntos; turno novo zera). Alpha 0..100, com fade no fim. */
#define JQ_HUSH_HINT_S 4.0f
#define JQ_HUSH_HINT_FADE_S 0.5f
static inline int jq_hush_hint_alpha(jq_activity_t act, float turn_secs) {
    if (act != JQ_ACT_FALANDO && act != JQ_ACT_PENSANDO) return 0;
    if (turn_secs < 0.0f || turn_secs >= JQ_HUSH_HINT_S) return 0;
    if (turn_secs <= JQ_HUSH_HINT_S - JQ_HUSH_HINT_FADE_S) return 100;
    return (int)((JQ_HUSH_HINT_S - turn_secs)
                 / JQ_HUSH_HINT_FADE_S * 100.0f);
}
static inline int jq_hush_hint_visible(jq_activity_t act, float turn_secs) {
    return jq_hush_hint_alpha(act, turn_secs) > 0;
}

/* ---------- popup de dado grande ---------- */
typedef struct {
    char label[24]; /* rotulo curto: "MONITOR S5", "HORARIO", "PRECO" */
    char value[20]; /* o dado gigante: "R$ 1.250", "14:32", "3 E-MAILS" */
    char sub[28];   /* linha de apoio, pode ser vazia */
} jq_popup_t;

static inline int jq_is_digit(char c) { return c >= '0' && c <= '9'; }

static inline void jq_popup_copy(char *dst, size_t cap, const char *src, int len) {
    size_t k = 0;
    while (k + 1 < cap && k < (size_t)len && src[k]) { dst[k] = src[k]; k++; }
    dst[k] = 0;
}

/* Extrai UM dado destacado da resposta, com regra conservadora:
 * preco em R$, horario HH:MM valido, percentual, ou numero colado numa
 * unidade conhecida (e-mails, mensagens, graus, km, min, horas, dias).
 * Numero solto ambiguo ("3 cachorros", "capitulo 12", ano) nao vira popup.
 * Retorna 1 e preenche *out; 0 = sem dado, sem popup. */
static inline int jq_popup_extract(const char *utf8, jq_popup_t *out) {
    static char t[512];
    if (!utf8 || !out) return 0;
    jq_caption_fold(t, sizeof t, utf8);
    out->label[0] = out->value[0] = out->sub[0] = 0;

    /* preco: R$ 1.250 / R$1.250,90 */
    const char *rs = strstr(t, "R$");
    if (rs) {
        const char *p = rs + 2;
        while (*p == ' ') p++;
        if (jq_is_digit(*p)) {
            const char *e = p;
            while (jq_is_digit(*e) || *e == '.' || *e == ',') e++;
            while (e > p && (e[-1] == '.' || e[-1] == ',')) e--;
            /* monta "R$ <numero>" */
            out->value[0] = 'R'; out->value[1] = '$'; out->value[2] = ' ';
            jq_popup_copy(out->value + 3, sizeof out->value - 3, p, (int)(e - p));
            const char *mon = strstr(t, "MONITOR");
            if (mon && strstr(mon, "S5")) jq_popup_copy(out->label, sizeof out->label, "MONITOR S5", 10);
            else if (mon) jq_popup_copy(out->label, sizeof out->label, "MONITOR", 7);
            else jq_popup_copy(out->label, sizeof out->label, "PRECO", 5);
            if (strstr(t, "TETO")) jq_popup_copy(out->sub, sizeof out->sub, "BATEU NO SEU TETO!", 19);
            return 1;
        }
    }

    /* horario HH:MM valido */
    for (const char *p = t; *p; p++) {
        if (!jq_is_digit(p[0]) || !jq_is_digit(p[1]) || p[2] != ':'
            || !jq_is_digit(p[3]) || !jq_is_digit(p[4])) continue;
        int hh = (p[0] - '0') * 10 + (p[1] - '0');
        int mm = (p[3] - '0') * 10 + (p[4] - '0');
        if (hh > 23 || mm > 59) continue;
        if (p > t && jq_is_digit(p[-1])) continue;
        jq_popup_copy(out->value, sizeof out->value, p, 5);
        jq_popup_copy(out->label, sizeof out->label, "HORARIO", 7);
        return 1;
    }

    /* numero + unidade conhecida / percentual */
    static const struct { const char *unit; const char *label; } UNITS[] = {
        { "E-MAILS", "E-MAILS" }, { "E-MAIL", "E-MAILS" },
        { "EMAILS", "E-MAILS" },  { "EMAIL", "E-MAILS" },
        { "MENSAGENS", "MENSAGENS" }, { "MENSAGEM", "MENSAGENS" },
        { "GRAUS", "TEMPERATURA" }, { "KM", "DISTANCIA" },
        { "MIN", "TEMPO" }, { "HORAS", "TEMPO" }, { "HORA", "TEMPO" },
        { "DIAS", "PRAZO" }, { "DIA", "PRAZO" },
    };
    for (const char *p = t; *p; p++) {
        if (!jq_is_digit(*p)) continue;
        if (p > t && (jq_is_digit(p[-1]) || p[-1] == '.' || p[-1] == ',')) continue;
        const char *e = p;
        while (jq_is_digit(*e)) e++;
        if (e - p > 4) { p = e - 1; continue; } /* ano/numero longo: fora */
        if (*e == '%') {
            jq_popup_copy(out->value, sizeof out->value, p, (int)(e - p) + 1);
            jq_popup_copy(out->label, sizeof out->label,
                          strstr(t, "BATERIA") ? "BATERIA" : "PORCENTO", 8);
            return 1;
        }
        const char *u = e;
        while (*u == ' ') u++;
        for (size_t i = 0; i < sizeof UNITS / sizeof UNITS[0]; i++) {
            size_t ul = strlen(UNITS[i].unit);
            if (!strncmp(u, UNITS[i].unit, ul)
                && !(u[ul] >= 'A' && u[ul] <= 'Z')) {
                /* valor = numero + espaco + unidade (como veio) */
                int vlen = (int)((u + ul) - p);
                if (vlen < (int)sizeof out->value) {
                    jq_popup_copy(out->value, sizeof out->value, p, vlen);
                    jq_popup_copy(out->label, sizeof out->label,
                                  UNITS[i].label, (int)strlen(UNITS[i].label));
                    return 1;
                }
            }
        }
        p = e - 1;
    }
    return 0;
}

/* Override do simulador: "ROTULO|VALOR|SUB" (sub opcional). */
static inline int jq_popup_parse_override(const char *s, jq_popup_t *out) {
    if (!s || !out) return 0;
    static char t[96];
    jq_caption_fold(t, sizeof t, s);
    char *bar1 = strchr(t, '|');
    if (!bar1) return 0;
    *bar1 = 0;
    char *bar2 = strchr(bar1 + 1, '|');
    if (bar2) *bar2 = 0;
    if (!t[0] || !bar1[1]) return 0;
    jq_popup_copy(out->label, sizeof out->label, t, (int)strlen(t));
    jq_popup_copy(out->value, sizeof out->value, bar1 + 1, (int)strlen(bar1 + 1));
    jq_popup_copy(out->sub, sizeof out->sub, bar2 ? bar2 + 1 : "",
                  bar2 ? (int)strlen(bar2 + 1) : 0);
    return 1;
}

/* ---------- sono de bateria ---------- */
#define JQ_SLEEP_AFTER_S 30.0f   /* sem interacao -> tela de sono economico */
#define JQ_POWEROFF_AFTER_S 150.0f /* na bateria: desliga de verdade (placa) */

typedef enum {
    JQ_SLEEP_NONE = 0, JQ_SLEEP_ENTER, JQ_SLEEP_POWEROFF
} jq_sleep_action_t;

/* busy = escuta/fala/fidget ativo/jogo/cena: nunca dorme por cima.
 * sleeping = ja esta na tela de sono; o corte de energia so na bateria.
 * Compatibilidade: o padrao historico (30 s) delega pra regra com o
 * ajuste do usuario (jq_configs.h), que e quem manda no renderer. */
static inline jq_sleep_action_t jq_sleep_decide(float idle_s, int busy,
                                                int sleeping, int on_battery) {
    jq_cfg_sleep_action_t a = jq_cfg_sleep_decide(
        idle_s, busy, sleeping, on_battery, (int)JQ_SLEEP_AFTER_S, 0);
    return a == JQ_CFG_SLEEP_ENTER ? JQ_SLEEP_ENTER
         : a == JQ_CFG_SLEEP_POWEROFF ? JQ_SLEEP_POWEROFF : JQ_SLEEP_NONE;
}

/* ---------- toque leve no BOOT apaga/acorda (Ti, 29/12/2026) ----------
 * Igual celular, sem quebrar o push-to-talk: segurar >=250 ms e
 * fala (limiar HOLD_MS do SDK, que descarta o toque curto como
 * gravacao); soltar antes disso alterna a tela. So em tela calma
 * apaga; conversa/fidget/jogo/cena/carregamento nao apagam por
 * toque acidental. Dormindo (sono/AOD do renderer ou painel
 * apagado pelo SDK) o toque curto acorda pra Home. Os valores de
 * pagina espelham o enum PAGE_* do renderer (asserts la). */
#define JQ_BOOT_TAP_MAX_MS 250
typedef enum {
    JQ_PAGE_HOME = 0, JQ_PAGE_ESCUTA, JQ_PAGE_RESPONDENDO,
    JQ_PAGE_AGENDA, JQ_PAGE_LUZES, JQ_PAGE_CLIMA, JQ_PAGE_BOLHA,
    JQ_PAGE_APERTAR, JQ_PAGE_SPINNER, JQ_PAGE_VIOLAO,
    JQ_PAGE_CATRACA, JQ_PAGE_BOLINHA, JQ_PAGE_LABIRINTO,
    JQ_PAGE_ZIPER, JQ_PAGE_MENU, JQ_PAGE_NEWTON, JQ_PAGE_BOLHAS,
    JQ_PAGE_DINO, JQ_PAGE_CUIDAR, JQ_PAGE_BRINCAR, JQ_PAGE_ESTUDAR,
    JQ_PAGE_COMER, JQ_PAGE_BANHO, JQ_PAGE_SAUDE, JQ_PAGE_DORMIR,
    JQ_PAGE_SONO, JQ_PAGE_AOD, JQ_PAGE_CARREGANDO,
    JQ_PAGE_NAVEGACAO, JQ_PAGE_CONFIGS, JQ_PAGE_WIFI, JQ_PAGE_COUNT
} jq_page_t;
typedef enum {
    JQ_BOOT_NONE = 0, JQ_BOOT_SLEEP, JQ_BOOT_WAKE
} jq_boot_action_t;

static inline int jq_boot_page_sleeping(int page) {
    return page == JQ_PAGE_SONO || page == JQ_PAGE_AOD;
}
static inline int jq_boot_page_calm(int page) {
    return page == JQ_PAGE_HOME || page == JQ_PAGE_AGENDA
        || page == JQ_PAGE_LUZES || page == JQ_PAGE_CLIMA
        || page == JQ_PAGE_MENU || page == JQ_PAGE_CUIDAR
        || page == JQ_PAGE_NAVEGACAO || page == JQ_PAGE_CONFIGS
        || page == JQ_PAGE_WIFI;
}
/* duration_ms: tempo apertado. sdk_asleep: painel apagado pelo SDK
 * no aperto. blocked: pareamento/menu/senha/app/video tomam o
 * botao. conversa: ouvindo/pensando/falando no aperto. */
static inline jq_boot_action_t jq_boot_decide(int duration_ms, int page,
                                              int sdk_asleep, int blocked,
                                              int conversa) {
    if (duration_ms < 0 || duration_ms >= JQ_BOOT_TAP_MAX_MS
        || blocked || conversa)
        return JQ_BOOT_NONE; /* segurar e fala; o resto nao alterna */
    if (sdk_asleep || jq_boot_page_sleeping(page)) return JQ_BOOT_WAKE;
    return jq_boot_page_calm(page) ? JQ_BOOT_SLEEP : JQ_BOOT_NONE;
}
/* SONO/AOD nossos pedem o sono de verdade ao SDK (auditoria
 * 30/12/2026): desenho preto com painel alimentado nao e dormir.
 * Vale pro gesto explicito (toque leve BOOT, luinha) e pro timeout,
 * independente do tempo de tela "nunca" -- "nunca" so veta o
 * automatico. Conversa nao apaga; ja dormindo nao pede de novo. */
static inline int jq_sleep_request(int page, int conversa, int sdk_asleep) {
    return jq_boot_page_sleeping(page) && !conversa && !sdk_asleep;
}

/* ---------- indicador de bateria (parceiro Claude, v11) ---------- */
typedef enum {
    JQ_BATT_NONE = 0,   /* sem leitura: nao desenha, nao inventa */
    JQ_BATT_LOW,        /* <= 20%: vermelho */
    JQ_BATT_OK,         /* verde */
    JQ_BATT_CHARGING    /* carregando: azul, mesmo se baixo */
} jq_battery_state_t;

static inline jq_battery_state_t jq_battery_state(int pct, int charging) {
    if (pct < 0) return JQ_BATT_NONE;
    if (charging) return JQ_BATT_CHARGING;
    return pct <= 20 ? JQ_BATT_LOW : JQ_BATT_OK;
}

/* Preenchimento do icone em pixels de uma faixa de `w` px. */
static inline int jq_battery_fill_px(int pct, int w) {
    if (pct < 0 || w <= 0) return 0;
    if (pct > 100) pct = 100;
    return w * pct / 100;
}

/* ---------- tela de carregamento (28/12/2026, desenho do Ti) ----------
 * Aro grosso preenchido em volta da tela, pontas arredondadas,
 * percentual pequeno embutido na linha do aro no topo, sem texto.
 * A cor viaja AO LONGO da barra conforme a carga: nasce vermelha
 * no 0%, passa laranja e amarelo, e a ponta chega verde no cheio
 * (mockups mockup-carregamento-barra-{15,40,70,100}). */

/* Fracao da volta preenchida; -1 = sem leitura, nao inventa. */
static inline float jq_charge_frac(int pct) {
    if (pct < 0) return -1.0f;
    if (pct > 100) pct = 100;
    return pct / 100.0f;
}

/* Cor 0xRRGGBB no ponto u (0..1) da volta, interpolada entre
 * ancoras — sem troca seca entre vermelho/laranja/amarelo/verde. */
static inline unsigned jq_charge_color(float u) {
    static const struct { float u; int r, g, b; } A[] = {
        { 0.00f, 255,  62,  45 },  /* vermelho */
        { 0.25f, 255,  92,  28 },  /* laranja avermelhado */
        { 0.50f, 255, 161,   0 },  /* laranja */
        { 0.70f, 255, 201,   0 },  /* amarelo */
        { 0.85f, 150, 216,  52 },  /* amarelo esverdeado */
        { 1.00f,  52, 226, 110 },  /* verde cheio */
    };
    if (u <= 0.0f) u = 0.0f;
    if (u >= 1.0f) u = 1.0f;
    int i = 0;
    while (i < 4 && u > A[i + 1].u) i++;
    float k = (u - A[i].u) / (A[i + 1].u - A[i].u);
    int r = A[i].r + (int)((A[i + 1].r - A[i].r) * k
                           + (A[i + 1].r >= A[i].r ? 0.5f : -0.5f));
    int g = A[i].g + (int)((A[i + 1].g - A[i].g) * k
                           + (A[i + 1].g >= A[i].g ? 0.5f : -0.5f));
    int b = A[i].b + (int)((A[i + 1].b - A[i].b) * k
                           + (A[i + 1].b >= A[i].b ? 0.5f : -0.5f));
    return ((unsigned)r << 16) | ((unsigned)g << 8) | (unsigned)b;
}

typedef enum {
    JQ_CHARGE_NONE = 0, JQ_CHARGE_ENTER, JQ_CHARGE_EXIT
} jq_charge_action_t;

/* Plugou/carregando -> entra, sem interromper conversa, fidget,
 * jogo ou cena (busy/nao elegivel: espera voltar pra uma tela
 * calma). Toque dispensa (dismissed) e nao reentra sozinha ate
 * desplugar e replugar. Desplugou -> sai pra Home. Aos 100% o
 * carregador pode parar de reportar "charging" com o cabo ainda
 * plugado: plugged (USB) segura a tela ate toque/desplugar. */
static inline jq_charge_action_t jq_charge_decide(int active, int plugged,
                                                  int on_page, int dismissed,
                                                  int eligible, int busy) {
    if (!plugged) return on_page ? JQ_CHARGE_EXIT : JQ_CHARGE_NONE;
    if (on_page || dismissed || busy || !eligible || !active)
        return JQ_CHARGE_NONE;
    return JQ_CHARGE_ENTER;
}

/* ---------- navegacao Home/Menu (28/12/2026, desenho do Ti) ----------
 * Home limpa: duas bolinhas embaixo — coracao 8-bit (Cuidar)
 * e Menu ao lado, mesmo estilo vaga-lume dos icones.
 * Menu: 5 bolinhas do mesmo tamanho alinhadas 3+2 (Agenda, Luzes,
 * Clima, Fidgets, Configs), icones sem mudar (29/12, desenho do Ti).
 * Coordenadas logicas 233x233; areas tocaveis
 * generosas (maiores que o desenho). Logica pura: o renderer
 * desenha nas mesmas coordenadas e so traduz o destino. */
typedef enum {
    JQ_NAV_NONE = 0, JQ_NAV_CUIDAR, JQ_NAV_MENU, JQ_NAV_AGENDA,
    JQ_NAV_LUZES, JQ_NAV_CLIMA, JQ_NAV_FIDGETS, JQ_NAV_CONFIGS,
    JQ_NAV_HOME
} jq_nav_t;

/* geometria compartilhada desenho/toque */
#define JQ_NAV_CUIDAR_CX 88
#define JQ_NAV_CUIDAR_CY 192
#define JQ_NAV_BALL_R 14
#define JQ_NAV_BALL_HIT_R 26
#define JQ_NAV_MENU_CX 144
#define JQ_NAV_MENU_CY 192
#define JQ_NAV_ITEM_R 27
#define JQ_NAV_ITEM_X0 52
#define JQ_NAV_ITEM_X1 116
#define JQ_NAV_ITEM_X2 180
#define JQ_NAV_ITEM_X3 72
#define JQ_NAV_ITEM_X4 160
#define JQ_NAV_ITEM_Y0 76
#define JQ_NAV_ITEM_Y1 148
/* Voltar do Menu: bolinha suave igual a do Cuidar (centro embaixo,
 * so a setinha pra esquerda, sem escrito; pedido do Ti 29/12). */
#define JQ_NAV_VOLTAR_CX 116
#define JQ_NAV_VOLTAR_CY 212
#define JQ_NAV_VOLTAR_R 12
#define JQ_NAV_VOLTAR_HIT_R 18

static inline int jq_nav_in_circle(int x, int y, int cx, int cy, int r) {
    int dx = x - cx, dy = y - cy;
    return dx * dx + dy * dy <= r * r;
}
/* Toque na Home: bolinha pequena, area tocavel generosa em volta
 * (sem rotulo escrito embaixo, pedido do Ti). */
static inline jq_nav_t jq_nav_home_hit(int x, int y) {
    if (jq_nav_in_circle(x, y, JQ_NAV_CUIDAR_CX, JQ_NAV_CUIDAR_CY,
                         JQ_NAV_BALL_HIT_R))
        return JQ_NAV_CUIDAR;
    if (jq_nav_in_circle(x, y, JQ_NAV_MENU_CX, JQ_NAV_MENU_CY,
                         JQ_NAV_BALL_HIT_R))
        return JQ_NAV_MENU;
    return JQ_NAV_NONE;
}

/* Toque no Menu: icone ou rotulo (faixa logo abaixo) abre o item. */
static inline jq_nav_t jq_nav_menu_hit(int x, int y) {
    static const jq_nav_t ITEM[5] = {
        JQ_NAV_AGENDA, JQ_NAV_LUZES, JQ_NAV_CLIMA, JQ_NAV_FIDGETS,
        JQ_NAV_CONFIGS
    };
    static const int CX[5] = { JQ_NAV_ITEM_X0, JQ_NAV_ITEM_X1,
                               JQ_NAV_ITEM_X2, JQ_NAV_ITEM_X3,
                               JQ_NAV_ITEM_X4 };
    static const int CY[5] = { JQ_NAV_ITEM_Y0, JQ_NAV_ITEM_Y0,
                               JQ_NAV_ITEM_Y0, JQ_NAV_ITEM_Y1,
                               JQ_NAV_ITEM_Y1 };
    for (int i = 0; i < 5; i++) {
        int dx = x - CX[i], dy = y - CY[i];
        if (dx * dx + dy * dy <= 31 * 31) return ITEM[i];
        if (dx >= -31 && dx <= 31 && dy >= 26 && dy <= 42)
            return ITEM[i]; /* rotulo tambem toca */
    }
    if (jq_nav_in_circle(x, y, JQ_NAV_VOLTAR_CX, JQ_NAV_VOLTAR_CY,
                         JQ_NAV_VOLTAR_HIT_R))
        return JQ_NAV_HOME;
    return JQ_NAV_NONE;
}

/* Voltar de subpagina: quem veio do Menu volta pro Menu. */
static inline jq_nav_t jq_nav_back(int veio_do_menu) {
    return veio_do_menu ? JQ_NAV_MENU : JQ_NAV_HOME;
}

/* Redesenho sob demanda (perf 29/12/2026): tela estatica (Configs/
 * Wi-Fi) so repinta inteira quando a assinatura do conteudo muda;
 * tela animada com texto fino (Home/Menu/Cuidar) repinta inteira no
 * teto de 12,5 fps (balde de 80 ms); o resto segue o parcial do SDK.
 * SKIP = nao invalida nada neste frame. */
typedef enum { JQ_REDRAW_SKIP = 0, JQ_REDRAW_PARTIAL, JQ_REDRAW_FULL }
    jq_redraw_t;
typedef enum { JQ_REDRAW_KIND_PARTIAL = 0, JQ_REDRAW_KIND_ANIMATED,
               JQ_REDRAW_KIND_STATIC } jq_redraw_kind_t;
static inline jq_redraw_t jq_redraw_decide(jq_redraw_kind_t kind,
        unsigned sig, unsigned last_sig, int bucket, int last_bucket,
        int page_changed) {
    if (kind == JQ_REDRAW_KIND_PARTIAL) return JQ_REDRAW_PARTIAL;
    if (page_changed) return JQ_REDRAW_FULL;
    if (kind == JQ_REDRAW_KIND_STATIC)
        return sig != last_sig ? JQ_REDRAW_FULL : JQ_REDRAW_SKIP;
    return bucket != last_bucket ? JQ_REDRAW_FULL : JQ_REDRAW_SKIP;
}
