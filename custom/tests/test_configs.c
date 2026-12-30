/* Configs (29/12/2026): stepper/slider/scroll/hit + sono reconciliado. */
#include <assert.h>
#include <stdio.h>
#include "jq_configs.h"

int main(void) {
    /* tempo de tela: opcoes oficiais, gira em volta */
    assert(jq_cfg_sleep_step(0, 1) == 10);
    assert(jq_cfg_sleep_step(10, 1) == 30);
    assert(jq_cfg_sleep_step(30, 1) == 60);
    assert(jq_cfg_sleep_step(300, 1) == 0);   /* 5 min -> nunca */
    assert(jq_cfg_sleep_step(0, -1) == 300);  /* nunca -> 5 min */
    assert(jq_cfg_sleep_step(45, 1) == 60);   /* fora da lista: vizinha */
    assert(jq_cfg_sleep_index(120) == 4);

    assert(JQ_CFG_COUNT == 11); /* sem tamanho do texto (Ti 29/12) */

    /* slider: brilho comeca em 10, volume em 0, pontas limitadas */
    assert(jq_cfg_slider_value(JQ_CFG_BRILHO, JQ_CFG_SLIDER_X0) == 10);
    assert(jq_cfg_slider_value(JQ_CFG_BRILHO, JQ_CFG_SLIDER_X1) == 100);
    assert(jq_cfg_slider_value(JQ_CFG_VOLUME, JQ_CFG_SLIDER_X0) == 0);
    assert(jq_cfg_slider_value(JQ_CFG_VOLUME, 0) == 0);
    assert(jq_cfg_slider_value(JQ_CFG_VOLUME, 999) == 100);
    assert(jq_cfg_slider_x(JQ_CFG_VOLUME, 0) == JQ_CFG_SLIDER_X0);
    assert(jq_cfg_slider_x(JQ_CFG_VOLUME, 100) == JQ_CFG_SLIDER_X1);
    assert(jq_cfg_slider_x(JQ_CFG_BRILHO, 10) == JQ_CFG_SLIDER_X0);

    /* rolagem: arrastar pra cima rola pra baixo, com limites */
    assert(jq_cfg_scroll_max() > 0);
    assert(jq_cfg_scroll_clamp(-5) == 0);
    assert(jq_cfg_scroll_clamp(9999) == jq_cfg_scroll_max());
    assert(jq_cfg_scroll_drag(0, -40) == 40);
    assert(jq_cfg_scroll_drag(40, 15) == 25);
    assert(jq_cfg_scroll_drag(0, 40) == 0);
    /* ultima linha alcancavel no fim da rolagem */
    int y_last = jq_cfg_row_y(JQ_CFG_COUNT - 1, jq_cfg_scroll_max());
    assert(y_last + JQ_CFG_ROW_H <= JQ_CFG_LIST_Y1);

    /* hit: stepper, slider, toggle, linha e respiro */
    int cy_tempo = jq_cfg_row_y(JQ_CFG_TEMPO, 0) + JQ_CFG_ROW_H / 2;
    jq_cfg_hit_t h = jq_cfg_hit(JQ_CFG_STEPPER_PLUS_CX, cy_tempo, 0);
    assert(h.item == JQ_CFG_TEMPO && h.kind == JQ_CFG_HIT_PLUS);
    h = jq_cfg_hit(JQ_CFG_STEPPER_MINUS_CX, cy_tempo, 0);
    assert(h.kind == JQ_CFG_HIT_MINUS);
    int cy_brilho = jq_cfg_row_y(JQ_CFG_BRILHO, 0) + JQ_CFG_ROW_H / 2;
    h = jq_cfg_hit(JQ_CFG_SLIDER_X1, cy_brilho, 0);
    assert(h.item == JQ_CFG_BRILHO && h.kind == JQ_CFG_HIT_SLIDER
           && h.slider_pct == 100);
    int cy_wifi = jq_cfg_row_y(JQ_CFG_WIFI, 80) + JQ_CFG_ROW_H / 2;
    h = jq_cfg_hit(180, cy_wifi, 80);
    assert(h.item == JQ_CFG_WIFI && h.kind == JQ_CFG_HIT_TOGGLE);
    h = jq_cfg_hit(80, cy_wifi, 80); /* corpo da linha abre redes */
    assert(h.item == JQ_CFG_WIFI && h.kind == JQ_CFG_HIT_ROW);
    h = jq_cfg_hit(100, JQ_CFG_LIST_Y0 + JQ_CFG_ROW_H + 2, 0);
    assert(h.kind == JQ_CFG_HIT_NONE); /* respiro entre linhas */
    h = jq_cfg_hit(100, 20, 0);        /* titulo nao acerta linha */
    assert(h.kind == JQ_CFG_HIT_NONE);
    /* rolada: o mesmo y acerta outra linha */
    h = jq_cfg_hit(80, cy_wifi, 80 + JQ_CFG_ROW_PITCH);
    assert(h.item == JQ_CFG_VIBRACAO);

    /* sono reconciliado: ajuste do usuario manda */
    assert(jq_cfg_sleep_decide(29, 0, 0, 1, 30, 0) == JQ_CFG_SLEEP_NONE);
    assert(jq_cfg_sleep_decide(30, 0, 0, 1, 30, 0) == JQ_CFG_SLEEP_ENTER);
    assert(jq_cfg_sleep_decide(600, 0, 0, 1, 0, 0) == JQ_CFG_SLEEP_NONE);
    /* "nunca" veta o automatico, nao o corte ja dormindo (30/12/2026) */
    assert(jq_cfg_sleep_decide(149, 0, 1, 1, 0, 0) == JQ_CFG_SLEEP_NONE);
    assert(jq_cfg_sleep_decide(150, 0, 1, 1, 0, 0)
           == JQ_CFG_SLEEP_POWEROFF);
    assert(jq_cfg_sleep_decide(600, 0, 1, 0, 0, 0) == JQ_CFG_SLEEP_NONE);
    assert(jq_cfg_sleep_decide(600, 1, 1, 1, 0, 0) == JQ_CFG_SLEEP_NONE);
    assert(jq_cfg_sleep_decide(9, 0, 0, 1, 10, 0) == JQ_CFG_SLEEP_NONE);
    assert(jq_cfg_sleep_decide(10, 0, 0, 1, 10, 0) == JQ_CFG_SLEEP_ENTER);
    assert(jq_cfg_sleep_decide(300, 1, 0, 1, 30, 0) == JQ_CFG_SLEEP_NONE);
    /* segurado aceso carregado: nao entra; dormindo, corte e seguranca */
    assert(jq_cfg_sleep_decide(300, 0, 0, 0, 30, 1) == JQ_CFG_SLEEP_NONE);
    assert(jq_cfg_sleep_decide(149, 0, 1, 1, 30, 0) == JQ_CFG_SLEEP_NONE);
    assert(jq_cfg_sleep_decide(150, 0, 1, 1, 30, 0)
           == JQ_CFG_SLEEP_POWEROFF);
    assert(jq_cfg_sleep_decide(419, 0, 1, 1, 300, 0) == JQ_CFG_SLEEP_NONE);
    assert(jq_cfg_sleep_decide(420, 0, 1, 1, 300, 0)
           == JQ_CFG_SLEEP_POWEROFF);
    assert(jq_cfg_sleep_decide(600, 0, 1, 0, 30, 0) == JQ_CFG_SLEEP_NONE);
    /* hold_on: so carregado no cabo com o ajuste desligado */
    assert(jq_cfg_hold_on(0, 1, 1, 100) == 1);
    assert(jq_cfg_hold_on(0, 1, 0, 95) == 1);
    assert(jq_cfg_hold_on(0, 1, 0, 50) == 0);
    assert(jq_cfg_hold_on(1, 1, 1, 100) == 0);
    assert(jq_cfg_hold_on(0, 0, 1, 100) == 0);

    /* rolar em cima da barra nao muda valor */
    assert(jq_cfg_gesture(0, 0, 1) == JQ_CFG_G_WAIT);
    assert(jq_cfg_gesture(2, 12, 1) == JQ_CFG_G_SCROLL);
    assert(jq_cfg_gesture(12, 2, 1) == JQ_CFG_G_SLIDE);
    assert(jq_cfg_gesture(12, 2, 0) == JQ_CFG_G_SCROLL);
    jq_cfg_confirm_t c = { 0, 0 };
    assert(!jq_cfg_confirm(&c, 1, 100) && jq_cfg_confirm(&c, 1, 900));
    assert(!jq_cfg_confirm(&c, 1, 1000) && !jq_cfg_confirm(&c, 1, 9000));

    printf("test_configs: OK\n");
    return 0;
}
