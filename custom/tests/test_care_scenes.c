#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "jq_care_scenes.h"

int main(void) {
    jq_care_scene_t s;

    /* Comer: 4 bocadas com sinal de animacao, recompensa uma vez
     * (na ultima bocada), toque seguinte volta, sem farm. */
    jq_care_scene_start_food(&s, JQ_CARE_SCENE_COMER, JQ_FOOD_TORTA);
    assert(s.food == JQ_FOOD_TORTA && s.bite_ms < 0);
    for (int i = 1; i < JQ_CARE_COMER_BOCADAS; i++) {
        assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_BITE);
        assert(s.progress == i && s.bite_ms == 0 && !s.done);
    }
    assert(jq_care_scene_tap(&s) ==
           (JQ_CARE_ACT_BITE | JQ_CARE_ACT_REWARD));
    assert(s.done && s.progress == JQ_CARE_COMER_BOCADAS);
    assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_RETURN);
    assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_RETURN); /* sem farm */

    /* Animacao da bocada: fase avanca e volta a parado. */
    jq_care_scene_start(&s, JQ_CARE_SCENE_COMER);
    assert(jq_care_bite_phase(&s) < 0.0f);
    jq_care_scene_tap(&s);
    assert(jq_care_bite_phase(&s) == 0.0f);
    jq_care_scene_tick(&s, JQ_CARE_BITE_MS / 2);
    float ph = jq_care_bite_phase(&s);
    assert(ph > 0.4f && ph < 0.6f);
    jq_care_scene_tick(&s, JQ_CARE_BITE_MS);
    assert(jq_care_bite_phase(&s) < 0.0f);

    /* Cardapio: sorteio nunca repete a anterior e alcanca todas. */
    int seen[JQ_FOOD_COUNT] = { 0 };
    int last = -1;
    for (uint32_t seed = 1; seed <= 4000; seed++) {
        jq_food_t f = jq_food_pick(seed * 2654435761u, last);
        assert(f >= 0 && f < JQ_FOOD_COUNT);
        assert((int)f != last);
        seen[f] = 1;
        last = (int)f;
    }
    for (int i = 0; i < JQ_FOOD_COUNT; i++) assert(seen[i]);
    /* Deterministico: mesma seed + anterior = mesma comida. */
    assert(jq_food_pick(12345u, JQ_FOOD_TORTA) ==
           jq_food_pick(12345u, JQ_FOOD_TORTA));
    assert(jq_food_pick(12345u, JQ_FOOD_TORTA) != JQ_FOOD_TORTA);
    assert(strcmp(jq_food_name(JQ_FOOD_TORTA), "TORTA") == 0);
    assert(strcmp(jq_food_name(JQ_FOOD_BOLO), "BOLO DE CENOURA") == 0);
    /* Comida invalida cai na torta, sem quebrar. */
    jq_care_scene_start_food(&s, JQ_CARE_SCENE_COMER, (jq_food_t)99);
    assert(s.food == JQ_FOOD_TORTA);

    /* Banho: esfregar enche a espuma; concluir recompensa uma vez. */
    jq_care_scene_start(&s, JQ_CARE_SCENE_BANHO);
    assert(jq_care_scene_scrub(&s, 30) == JQ_CARE_ACT_NONE);
    assert(s.progress > 0 && s.progress < JQ_CARE_BANHO_META);
    int act = JQ_CARE_ACT_NONE;
    for (int i = 0; i < 40 && !s.done; i++)
        act = jq_care_scene_scrub(&s, 30);
    assert(s.done && act == JQ_CARE_ACT_REWARD);
    assert(jq_care_scene_scrub(&s, 90) == JQ_CARE_ACT_NONE);
    assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_RETURN);

    /* Banho: escova pinta espuma onde passa e o montinho fica. */
    jq_care_scene_start(&s, JQ_CARE_SCENE_BANHO);
    assert(jq_care_bath_brush(&s, 116, 120, 1) > 0);
    assert(s.brush_on && s.brush_x == 116);
    int foam_before = 0;
    for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
        for (int c = 0; c < JQ_BATH_FOAM_COLS; c++) foam_before += s.foam[r][c];
    assert(foam_before > 0);
    jq_care_bath_brush(&s, 116, 120, 0); /* solta: espuma continua */
    assert(!s.brush_on);
    int foam_after = 0;
    for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
        for (int c = 0; c < JQ_BATH_FOAM_COLS; c++) foam_after += s.foam[r][c];
    assert(foam_after == foam_before);

    /* Bolhas nascem da espuma, sobem e estouram com ploc no topo. */
    int born = 0, popped = 0;
    for (int t = 0; t < 300; t++) {
        jq_care_scene_tick(&s, 33);
        for (int i = 0; i < JQ_BATH_BUBBLES; i++) {
            if (s.bubbles[i].state == 1) born = 1;
            if (s.bubbles[i].state == 2) popped = 1;
        }
    }
    assert(born && popped);
    /* Tocar numa bolha estoura ela na hora. */
    jq_care_scene_start(&s, JQ_CARE_SCENE_BANHO);
    jq_care_bath_brush(&s, 116, 140, 1);
    int bx = -1, by = -1;
    for (int t = 0; t < 60 && bx < 0; t++) {
        jq_care_scene_tick(&s, 33);
        for (int i = 0; i < JQ_BATH_BUBBLES; i++)
            if (s.bubbles[i].state == 1) { bx = s.bubbles[i].x; by = s.bubbles[i].y; }
    }
    assert(bx >= 0 && jq_care_bath_pop_at(&s, bx, by) == 1);
    assert(jq_care_bath_pop_at(&s, 4, 4) == 0);

    /* Concluir o banho dispara o enxague. */
    jq_care_scene_start(&s, JQ_CARE_SCENE_BANHO);
    assert(s.rinse_ms < 0);
    for (int i = 0; i < 40 && !s.done; i++) jq_care_scene_scrub(&s, 30);
    assert(s.done && s.rinse_ms == 0);
    jq_care_scene_tick(&s, 500);
    assert(s.rinse_ms == 500);

    /* Banho tambem avanca tocando, mas nao conclui num toque so. */
    jq_care_scene_start(&s, JQ_CARE_SCENE_BANHO);
    assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_NONE && !s.done);

    /* Saude: um toque aplica, o seguinte volta, sem repetir. */
    jq_care_scene_start(&s, JQ_CARE_SCENE_SAUDE);
    assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_REWARD && s.done);
    assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_RETURN);
    assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_RETURN);

    /* Dormir: toque acorda e volta; esfregar nao faz nada. */
    jq_care_scene_start(&s, JQ_CARE_SCENE_DORMIR);
    assert(jq_care_scene_scrub(&s, 90) == JQ_CARE_ACT_NONE);
    assert(jq_care_scene_tap(&s) ==
           (JQ_CARE_ACT_WAKE | JQ_CARE_ACT_RETURN));

    /* Reentrar na cena zera o estado (nova recompensa possivel). */
    jq_care_scene_start(&s, JQ_CARE_SCENE_SAUDE);
    assert(!s.done && !s.rewarded && s.progress == 0);

    puts("test_care_scenes: OK");
    return 0;
}
