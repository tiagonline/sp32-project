/* Ele pedindo as coisas (mockup aprovado 01/01/2027): logica pura.
 * Na Home, com uma necessidade abaixo de 60, o Juquinha mostra um
 * balaozinho com o que quer. Um pedido por vez, sem culpa: 60 s na
 * tela, lembrete mudo a cada 30 min, sem som das 22h as 6h e nada
 * enquanto dorme. Carinho e tedio dividem o affection (30..59 traz a
 * bola, < 30 pede coracao). Nao entra no save: tudo em RAM.
 * Tempos em segundos de um relogio monotonico. */
#ifndef JQ_PEDIDOS_H
#define JQ_PEDIDOS_H

#include <stdint.h>

#define JQ_PED_ABAIXO 60        /* so pede do amarelo pra baixo */
#define JQ_PED_CARINHO_ABAIXO 30
#define JQ_PED_FOLGA 10         /* outro so toma a vez 10 abaixo */
#define JQ_PED_TELA_S 60u
#define JQ_PED_LEMBRETE_S 1800u
#define JQ_PED_SOM_GAP_S 600u
#define JQ_PED_BOLA_ESPERA_S 600u /* depois do carinho atendido */
#define JQ_PED_CX 188           /* balao, na grade 233 */
#define JQ_PED_CY 70
#define JQ_PED_R 27
#define JQ_PED_TOQUE_R 32

/* a ordem e o desempate */
typedef enum {
    JQ_PED_NADA = 0, JQ_PED_DODOI, JQ_PED_FOME, JQ_PED_SONO,
    JQ_PED_SUJEIRA, JQ_PED_CARINHO, JQ_PED_TEDIO, JQ_PED_COUNT
} jq_pedido_t;

typedef struct {
    int satiety, energy, hygiene, affection, health;
    int doente, dormindo;
    int comer_recusa, banho_recusa, brincar_recusa;
} jq_ped_in_t;

typedef struct {
    jq_pedido_t atual;
    uint32_t desde;       /* inicio da exibicao em curso */
    uint32_t lembrete;    /* proxima volta do balao */
    uint32_t som_em;      /* ultimo som */
    uint32_t bola_depois; /* nao pede bola antes disso */
    int visivel, ja_soou, segura_bola;
} jq_pedidos_t;

/* valor que disputa a vez; -1 = nao pede */
static inline int jq_ped_valor(const jq_pedidos_t *p, const jq_ped_in_t *in,
                               jq_pedido_t k, uint32_t now) {
    int v = -1;
    switch (k) {
    case JQ_PED_DODOI:
        v = in->health;
        if (in->doente && v >= JQ_PED_ABAIXO) v = JQ_PED_ABAIXO - 1;
        break;
    case JQ_PED_FOME: v = in->comer_recusa ? -1 : in->satiety; break;
    case JQ_PED_SONO: v = in->energy; break;
    case JQ_PED_SUJEIRA: v = in->banho_recusa ? -1 : in->hygiene; break;
    case JQ_PED_CARINHO:
        v = in->affection < JQ_PED_CARINHO_ABAIXO ? in->affection : -1;
        break;
    case JQ_PED_TEDIO:
        v = in->affection >= JQ_PED_CARINHO_ABAIXO && !in->brincar_recusa
            ? in->affection : -1;
        if (p->segura_bola && now < p->bola_depois) v = -1;
        break;
    default: break;
    }
    return v >= 0 && v < JQ_PED_ABAIXO ? v : -1;
}

static inline void jq_ped_segura_bola(jq_pedidos_t *p, uint32_t now) {
    p->segura_bola = 1;
    p->bola_depois = now + JQ_PED_BOLA_ESPERA_S;
}

/* Um passo. na_home = a Home esta na tela (so nela nasce pedido; fora
 * dela a tela nao acende). noite = 22h..6h. Devolve o pedido que deve
 * tocar o som agora, ou JQ_PED_NADA. */
static inline jq_pedido_t jq_pedidos_step(jq_pedidos_t *p,
                                          const jq_ped_in_t *in,
                                          uint32_t now, int na_home,
                                          int noite) {
    if (p->segura_bola && now >= p->bola_depois) p->segura_bola = 0;
    if (in->dormindo) {
        p->atual = JQ_PED_NADA;
        p->visivel = 0;
        return JQ_PED_NADA;
    }
    int cur = p->atual ? jq_ped_valor(p, in, p->atual, now) : -1;
    if (p->atual && cur < 0) { /* atendido (ou a cena recusaria) */
        if (p->atual == JQ_PED_CARINHO) jq_ped_segura_bola(p, now);
        p->atual = JQ_PED_NADA;
        p->visivel = 0;
    }
    if (p->visivel && now - p->desde >= JQ_PED_TELA_S) p->visivel = 0;
    if (!na_home) return JQ_PED_NADA;

    jq_pedido_t best = JQ_PED_NADA;
    int bv = JQ_PED_ABAIXO;
    for (int k = JQ_PED_DODOI; k < JQ_PED_COUNT; k++) {
        int v = jq_ped_valor(p, in, (jq_pedido_t)k, now);
        if (v >= 0 && v < bv) { bv = v; best = (jq_pedido_t)k; }
    }
    if (p->atual && best != p->atual && bv > cur - JQ_PED_FOLGA)
        best = p->atual;

    if (best != p->atual) { /* pedido novo */
        p->atual = best;
        if (!best) { p->visivel = 0; return JQ_PED_NADA; }
        p->visivel = 1;
        p->desde = now;
        p->lembrete = now + JQ_PED_LEMBRETE_S;
        if (!noite && (!p->ja_soou || now - p->som_em >= JQ_PED_SOM_GAP_S)) {
            p->ja_soou = 1;
            p->som_em = now;
            return best;
        }
    } else if (p->atual && !p->visivel && now >= p->lembrete) {
        p->visivel = 1; /* lembrete mudo */
        p->desde = now;
        p->lembrete = now + JQ_PED_LEMBRETE_S;
    }
    return JQ_PED_NADA;
}

/* Pedido com balao na tela agora. */
static inline jq_pedido_t jq_pedidos_visivel(const jq_pedidos_t *p) {
    return p->visivel ? p->atual : JQ_PED_NADA;
}

static inline int jq_pedidos_hit(const jq_pedidos_t *p, int lx, int ly) {
    int dx = lx - JQ_PED_CX, dy = ly - JQ_PED_CY;
    return p->visivel && dx * dx + dy * dy <= JQ_PED_TOQUE_R * JQ_PED_TOQUE_R;
}

/* Tocou no balao: recolhe (volta no lembrete) e devolve o pedido. */
static inline jq_pedido_t jq_pedidos_tocar(jq_pedidos_t *p, uint32_t now) {
    jq_pedido_t k = jq_pedidos_visivel(p);
    if (!k) return k;
    p->visivel = 0;
    p->lembrete = now + JQ_PED_LEMBRETE_S;
    if (k == JQ_PED_CARINHO) jq_ped_segura_bola(p, now);
    return k;
}

#endif
