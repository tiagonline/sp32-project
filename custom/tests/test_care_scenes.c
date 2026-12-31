#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "jq_care_scenes.h"
#include "juquinha.h"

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

    /* ---- Comer interativo (30/12/2026) ---- */
    /* Trio: 3 distintas, alcanca as 6 e nunca repete a sequencia. */
    {
        int seen_food[JQ_FOOD_COUNT] = { 0 };
        int prev[3] = { -1, -1, -1 };
        for (uint32_t seed = 1; seed <= 4000; seed++) {
            jq_food_t trio[3];
            jq_food_trio_pick(seed * 2654435761u, prev, trio);
            assert(trio[0] != trio[1] && trio[0] != trio[2]
                   && trio[1] != trio[2]);
            assert(!((int)trio[0] == prev[0] && (int)trio[1] == prev[1]
                     && (int)trio[2] == prev[2]));
            for (int i = 0; i < 3; i++) {
                assert(trio[i] >= 0 && trio[i] < JQ_FOOD_COUNT);
                seen_food[trio[i]] = 1;
                prev[i] = (int)trio[i];
            }
        }
        for (int i = 0; i < JQ_FOOD_COUNT; i++) assert(seen_food[i]);
        /* Deterministico e favorito/periodo puros. */
        jq_food_t a[3], b[3];
        int p0[3] = { JQ_FOOD_TORTA, JQ_FOOD_BOLO, JQ_FOOD_COXINHA };
        jq_food_trio_pick(777u, p0, a);
        jq_food_trio_pick(777u, p0, b);
        assert(a[0] == b[0] && a[1] == b[1] && a[2] == b[2]);
        assert(jq_food_favorite(0) == JQ_FOOD_TORTA);
        assert(jq_food_favorite(7) == JQ_FOOD_JABUTICABA);
        assert(jq_comer_period(7) == JQ_COMER_CAFE);
        assert(jq_comer_period(12) == JQ_COMER_NORMAL);
        assert(jq_comer_period(19) == JQ_COMER_JANTA);
    }

    /* Arrastar ate a boca: +11 por bocada (evento separado, o
     * JQ_EV_FEED=+45 segue intacto), 4 bocadas fecham a refeicao. */
    {
        jq_state_t st;
        jq_init(&st, 12);
        st.needs.satiety = 40;
        jq_food_t trio[3] = { JQ_FOOD_TORTA, JQ_FOOD_BOLO,
                              JQ_FOOD_COXINHA };
        jq_care_scene_start_comer(&s, trio, JQ_FOOD_BOLO,
                                  JQ_COMER_NORMAL, 0, 0, 0);
        assert(s.plates[0] == JQ_FOOD_TORTA && !s.done);
        /* Toque rapido balanca o prato, sem bocada. */
        assert(jq_care_comer_press(&s, jq_comer_plate_x(0),
                                   JQ_COMER_PLATE_Y) == 0);
        assert(jq_care_comer_release(&s, jq_comer_plate_x(0) + 2,
                                     JQ_COMER_PLATE_Y - 2,
                                     st.needs.satiety)
               == JQ_CARE_ACT_WIGGLE);
        assert(s.progress == 0 && s.wiggle_slot == 0);
        jq_care_scene_tick(&s, JQ_COMER_WIGGLE_MS);
        assert(s.wiggle_ms < 0 && s.wiggle_slot < 0);
        /* Soltar longe devolve a comida, sem gastar bocada. */
        assert(jq_care_comer_press(&s, jq_comer_plate_x(2),
                                   JQ_COMER_PLATE_Y) == 2);
        jq_care_comer_move(&s, 30, 90);
        assert(jq_care_comer_release(&s, 30, 90, st.needs.satiety)
               == JQ_CARE_ACT_RETURN_FOOD);
        assert(s.progress == 0 && s.bite_ms < 0);
        /* Pressionar fora dos pratos nao pega nada. */
        assert(jq_care_comer_press(&s, 116, 60) == -1);
        /* 4 bocadas: +11 cada; favorito sinaliza; ultima fecha. */
        for (int i = 1; i <= JQ_CARE_COMER_BOCADAS; i++) {
            int slot = i == 2 ? 1 : 0; /* 2a bocada: bolo favorito */
            assert(jq_care_comer_press(&s, jq_comer_plate_x(slot),
                                       JQ_COMER_PLATE_Y) == slot);
            jq_care_comer_move(&s, JQ_COMER_MOUTH_X, JQ_COMER_MOUTH_Y);
            int act = jq_care_comer_release(&s, JQ_COMER_MOUTH_X,
                                            JQ_COMER_MOUTH_Y,
                                            st.needs.satiety);
            assert(act & JQ_CARE_ACT_BITE);
            assert(((act & JQ_CARE_ACT_FAVORITE) != 0) == (i == 2));
            assert(((act & JQ_CARE_ACT_REWARD) != 0)
                   == (i == JQ_CARE_COMER_BOCADAS));
            jq_event(&st, JQ_EV_BITE, 0);
            assert(st.needs.satiety == 40 + 11 * i);
            assert(s.progress == i && s.bite_ms == 0);
        }
        assert(s.done && st.needs.satiety == 84);
        /* JQ_EV_FEED continua +45 (compatibilidade). */
        st.needs.satiety = 10;
        jq_event(&st, JQ_EV_FEED, 0);
        assert(st.needs.satiety == 55);
    }

    /* Recusa acima de 90 e dor de barriga ao insistir (-10 saude,
     * uma vez; depois so volta). */
    {
        jq_state_t st;
        jq_init(&st, 12);
        st.needs.satiety = 95;
        st.needs.health = 90;
        jq_food_t trio[3] = { JQ_FOOD_TORTA, JQ_FOOD_BOLO,
                              JQ_FOOD_COXINHA };
        jq_care_scene_start_comer(&s, trio, JQ_FOOD_TORTA,
                                  JQ_COMER_JANTA, 0, 0, 0);
        assert(s.period == JQ_COMER_JANTA);
        for (int vez = 0; vez < 2; vez++) {
            assert(jq_care_comer_press(&s, jq_comer_plate_x(1),
                                       JQ_COMER_PLATE_Y) == 1);
            int act = jq_care_comer_release(&s, JQ_COMER_MOUTH_X,
                                            JQ_COMER_MOUTH_Y,
                                            st.needs.satiety);
            if (vez == 0) {
                assert(act == JQ_CARE_ACT_REFUSE);
                assert(s.refuse_ms == 0 && s.progress == 0 && !s.done);
            } else {
                assert(act == JQ_CARE_ACT_BELLYACHE);
                jq_event(&st, JQ_EV_BELLYACHE, 0);
                assert(st.needs.health == 80);
                assert(s.done && s.belly_ms == 0);
            }
        }
        assert(jq_care_comer_press(&s, jq_comer_plate_x(1),
                                   JQ_COMER_PLATE_Y) == -1);
        assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_RETURN);
        /* No limite exato (90) ainda come: recusa e acima de 90. */
        jq_care_scene_start_comer(&s, trio, JQ_FOOD_TORTA,
                                  JQ_COMER_NORMAL, 0, 0, 0);
        assert(jq_care_comer_press(&s, jq_comer_plate_x(0),
                                   JQ_COMER_PLATE_Y) == 0);
        assert(jq_care_comer_release(&s, JQ_COMER_MOUTH_X,
                                     JQ_COMER_MOUTH_Y, 90)
               & JQ_CARE_ACT_BITE);
    }

    /* Puto fazendo charme: 1a oferta sem favorito nao vira bocada,
     * a 2a cede; favorito de cara cede na hora. */
    {
        jq_food_t trio[3] = { JQ_FOOD_TORTA, JQ_FOOD_BOLO,
                              JQ_FOOD_COXINHA };
        jq_care_scene_start_comer(&s, trio, JQ_FOOD_BOLO,
                                  JQ_COMER_CAFE, 1, 0, 0);
        assert(s.period == JQ_COMER_CAFE && s.angry_charme);
        assert(jq_care_comer_press(&s, jq_comer_plate_x(0),
                                   JQ_COMER_PLATE_Y) == 0);
        assert(jq_care_comer_release(&s, JQ_COMER_MOUTH_X,
                                     JQ_COMER_MOUTH_Y, 50)
               == JQ_CARE_ACT_CHARME);
        assert(s.progress == 0);
        assert(jq_care_comer_press(&s, jq_comer_plate_x(0),
                                   JQ_COMER_PLATE_Y) == 0);
        assert(jq_care_comer_release(&s, JQ_COMER_MOUTH_X,
                                     JQ_COMER_MOUTH_Y, 50)
               & JQ_CARE_ACT_BITE);
        jq_care_scene_start_comer(&s, trio, JQ_FOOD_BOLO,
                                  JQ_COMER_CAFE, 1, 0, 0);
        assert(jq_care_comer_press(&s, jq_comer_plate_x(1),
                                   JQ_COMER_PLATE_Y) == 1);
        int act = jq_care_comer_release(&s, JQ_COMER_MOUTH_X,
                                        JQ_COMER_MOUTH_Y, 50);
        assert((act & JQ_CARE_ACT_BITE) && (act & JQ_CARE_ACT_FAVORITE));
    }

    /* Anti-farm: bocadas parciais retomam; refeicao paga bloqueia
     * sair/reentrar ate a saciedade cair 20 do nivel de fechamento
     * (sem relogio). */
    {
        jq_comer_meal_t meal = { 0, 0, 0 };
        jq_comer_meal_bite(&meal, 51);
        jq_comer_meal_bite(&meal, 62);
        assert(meal.bites == 2 && !meal.paid);
        jq_food_t trio[3] = { JQ_FOOD_TORTA, JQ_FOOD_BOLO,
                              JQ_FOOD_COXINHA };
        jq_care_scene_start_comer(&s, trio, JQ_FOOD_TORTA,
                                  JQ_COMER_NORMAL, 0, meal.bites,
                                  jq_comer_meal_blocked(&meal, 62));
        assert(s.progress == 2 && !s.done); /* retomou, nao zerou */
        jq_comer_meal_bite(&meal, 73);
        jq_comer_meal_bite(&meal, 84);
        assert(meal.paid && meal.paid_satiety == 84);
        assert(jq_comer_meal_blocked(&meal, 84));
        assert(jq_comer_meal_blocked(&meal, 65)); /* caiu 19: nao */
        jq_comer_meal_update(&meal, 65);
        assert(meal.paid);
        assert(!jq_comer_meal_blocked(&meal, 64)); /* caiu 20: fome */
        jq_comer_meal_update(&meal, 64);
        assert(!meal.paid && meal.bites == 0);
        /* Entrada bloqueada: satisfeita, sem arrastar nem pagar. */
        jq_care_scene_start_comer(&s, trio, JQ_FOOD_TORTA,
                                  JQ_COMER_NORMAL, 0, 4, 1);
        assert(s.done && s.meal_blocked && s.progress == 4);
        assert(jq_care_comer_press(&s, jq_comer_plate_x(0),
                                   JQ_COMER_PLATE_Y) == -1);
        assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_RETURN);
    }


    puts("test_care_scenes: OK");
    return 0;
}
