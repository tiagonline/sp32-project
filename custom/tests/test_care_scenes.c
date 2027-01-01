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

    /* Banho interativo (31/12/2026): 3 etapas nas ferramentas do
     * cenario, limpeza gradual (JQ_EV_SCRUB; JQ_EV_BATH intacto),
     * ferramenta destacada por etapa e sacudida no fim. */
    {
        jq_state_t st;
        jq_init(&st, 12);
        st.needs.hygiene = 10;
        jq_banho_session_t ses = { 0 };
        jq_care_scene_start_banho(&s, &ses, st.needs.hygiene, 0);
        assert(s.banho_stage == JQ_BANHO_ESFREGAR && !s.done);
        assert(jq_banho_tool_highlighted(&s, JQ_BANHO_TOOL_ESCOVA));
        assert(!jq_banho_tool_highlighted(&s, JQ_BANHO_TOOL_CHUVEIRO));
        assert(!jq_banho_tool_highlighted(&s, JQ_BANHO_TOOL_TOALHA));
        assert(!s.banho_cold); /* sem calor: agua normal */
        /* Ferramenta errada balanca, nao agarra nem avanca. */
        assert(jq_care_banho_press(&s, JQ_BANHO_TOWEL_X,
                                   JQ_BANHO_TOWEL_Y, st.needs.hygiene)
               == JQ_CARE_ACT_WIGGLE);
        assert(s.banho_tool < 0 && s.banho_stage == JQ_BANHO_ESFREGAR);
        /* Toque sozinho nao avanca etapa (banho e gesto). */
        assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_NONE && !s.done);
        /* Etapa 1: esfregar pinta espuma e a limpeza sobe aos
         * poucos, nunca de uma vez. */
        assert(jq_care_banho_press(&s, JQ_BANHO_BRUSH_X,
                                   JQ_BANHO_BRUSH_Y, st.needs.hygiene)
               == JQ_CARE_ACT_NONE);
        assert(s.banho_tool == JQ_BANHO_TOOL_ESCOVA);
        int first_gain = -1, stage_act = 0;
        for (int i = 0; i < 60 && s.banho_stage == JQ_BANHO_ESFREGAR;
             i++) {
            int x = (i & 1) ? 76 : 156;
            int y = 92 + (i % 4) * 18;
            int act = jq_care_banho_move(&s, x, y, st.needs.hygiene);
            if (act & JQ_CARE_ACT_WASH) {
                if (first_gain < 0) first_gain = s.banho_gain;
                assert(s.banho_gain > 0 && s.banho_gain < 20);
                jq_event(&st, JQ_EV_SCRUB, (uint32_t)s.banho_gain);
                assert(st.needs.hygiene < 100); /* gradual */
            }
            stage_act |= act;
        }
        assert(s.banho_stage == JQ_BANHO_ENXAGUAR);
        assert(stage_act & JQ_CARE_ACT_STAGE);
        assert(first_gain > 0);
        assert(jq_banho_foam_total(&s) >= JQ_BANHO_SCRUB_FOAM_MIN);
        /* 50% do orcamento (90) esfregando: 10 -> ~55. */
        assert(st.needs.hygiene >= 50 && st.needs.hygiene <= 60);
        assert(jq_banho_tool_highlighted(&s, JQ_BANHO_TOOL_CHUVEIRO));
        assert(!jq_banho_tool_highlighted(&s, JQ_BANHO_TOOL_ESCOVA));
        jq_care_banho_release(&s, 156, 146);
        /* Etapa 2: chuveirinho derrete a espuma onde passa. */
        int foam_before_rinse = jq_banho_foam_total(&s);
        assert(jq_care_banho_press(&s, JQ_BANHO_SHOWER_X,
                                   JQ_BANHO_SHOWER_Y, st.needs.hygiene)
               == JQ_CARE_ACT_NONE);
        assert(s.banho_tool == JQ_BANHO_TOOL_CHUVEIRO);
        for (int i = 0; i < 200 && s.banho_stage == JQ_BANHO_ENXAGUAR;
             i++) {
            int col = i % JQ_BATH_FOAM_COLS;
            int row = (i / JQ_BATH_FOAM_COLS) % JQ_BATH_FOAM_ROWS;
            int act = jq_care_banho_move(&s, jq_bath_foam_cx(col),
                                         jq_bath_foam_cy(row),
                                         st.needs.hygiene);
            if (act & JQ_CARE_ACT_WASH)
                jq_event(&st, JQ_EV_SCRUB, (uint32_t)s.banho_gain);
        }
        assert(s.banho_stage == JQ_BANHO_SECAR);
        assert(jq_banho_foam_total(&s) == 0);
        assert(foam_before_rinse > 0 && s.banho_wet == 100);
        /* 80% do orcamento ate enxaguar: 10 -> ~82. */
        assert(st.needs.hygiene >= 78 && st.needs.hygiene <= 86);
        assert(jq_banho_tool_highlighted(&s, JQ_BANHO_TOOL_TOALHA));
        jq_care_banho_release(&s, 116, 120);
        /* Etapa 3: toalha seca; fim com sacudida e CHEIROSO. */
        assert(jq_care_banho_press(&s, JQ_BANHO_TOWEL_X,
                                   JQ_BANHO_TOWEL_Y, st.needs.hygiene)
               == JQ_CARE_ACT_NONE);
        assert(s.banho_tool == JQ_BANHO_TOOL_TOALHA);
        int shake_act = 0;
        for (int i = 0; i < 40 && s.banho_stage == JQ_BANHO_SECAR; i++) {
            int act = jq_care_banho_move(&s, (i & 1) ? 76 : 156, 110,
                                         st.needs.hygiene);
            if (act & JQ_CARE_ACT_WASH)
                jq_event(&st, JQ_EV_SCRUB, (uint32_t)s.banho_gain);
            shake_act |= act;
        }
        assert(s.banho_stage == JQ_BANHO_SACUDIR);
        assert(shake_act & JQ_CARE_ACT_SHAKE);
        assert(st.needs.hygiene == 100);
        assert(jq_banho_highlight_tool(&s) == -1);
        assert(jq_care_scene_tick(&s, JQ_BANHO_SHAKE_MS - 1)
               == JQ_CARE_ACT_NONE);
        assert(jq_care_scene_tick(&s, 1) == JQ_CARE_ACT_REWARD);
        assert(s.banho_stage == JQ_BANHO_PRONTO && s.done);
        assert(s.progress == 100);
        assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_RETURN);
        /* JQ_EV_BATH continua =100 de uma vez (compatibilidade). */
        st.needs.hygiene = 10;
        jq_event(&st, JQ_EV_BATH, 0);
        assert(st.needs.hygiene == 100);
    }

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

    /* Recusa ja limpo (>90): 1a tentativa foge da espuma sem
     * penalidade; insistir custa -5 de humor uma vez, sem mexer
     * na higiene. No limite exato (90) ainda toma banho. */
    {
        jq_state_t st;
        jq_init(&st, 12);
        st.needs.hygiene = 95;
        st.needs.mood = 20;
        jq_banho_session_t ses = { 0 };
        jq_care_scene_start_banho(&s, &ses, st.needs.hygiene, 1);
        assert(s.banho_clean_blocked && s.banho_cold);
        assert(jq_care_banho_press(&s, JQ_BANHO_BRUSH_X,
                                   JQ_BANHO_BRUSH_Y, st.needs.hygiene)
               == JQ_CARE_ACT_FLEE);
        assert(s.banho_flee_ms == 0 && s.banho_tool < 0);
        assert(st.needs.mood == 20 && st.needs.hygiene == 95);
        assert(jq_care_banho_press(&s, JQ_BANHO_BRUSH_X,
                                   JQ_BANHO_BRUSH_Y, st.needs.hygiene)
               == JQ_CARE_ACT_BATH_REFUSE);
        jq_event(&st, JQ_EV_BATH_REFUSE, 0);
        assert(st.needs.mood == 15 && st.needs.hygiene == 95);
        assert(s.banho_refuse_ms == 0);
        /* Terceira tentativa: foge de novo, sem outro -5. */
        assert(jq_care_banho_press(&s, JQ_BANHO_BRUSH_X,
                                   JQ_BANHO_BRUSH_Y, st.needs.hygiene)
               == JQ_CARE_ACT_FLEE);
        assert(st.needs.mood == 15);
        /* Sair e reentrar ja limpo continua recusando (a entrada
         * bloqueada nao vira sessao ativa). */
        jq_banho_session_save(&s, &ses);
        assert(!ses.active && !ses.completed);
        jq_care_scene_start_banho(&s, &ses, 95, 0);
        assert(s.banho_clean_blocked && !s.banho_refused_once);
        /* Limite exato: 90 nao recusa. */
        jq_banho_session_t ses90 = { 0 };
        jq_care_scene_start_banho(&s, &ses90, 90, 0);
        assert(!s.banho_clean_blocked);
        assert(jq_care_banho_press(&s, JQ_BANHO_BRUSH_X,
                                   JQ_BANHO_BRUSH_Y, 90)
               == JQ_CARE_ACT_NONE);
        assert(s.banho_tool == JQ_BANHO_TOOL_ESCOVA);
        assert(jq_banho_too_clean(91) && !jq_banho_too_clean(90));
    }

    /* Sujo demais (<25): so o estado; a regra -2 saude/2 min ja
     * existe no nucleo e nao e duplicada na cena. */
    {
        jq_state_t st;
        jq_init(&st, 12);
        st.needs.satiety = 100;
        st.needs.hygiene = 10;
        st.needs.health = 90;
        assert(jq_banho_dirty(24) && !jq_banho_dirty(25));
        jq_event(&st, JQ_EV_TICK, 120000);
        assert(st.needs.health == 88);
    }

    /* Anti-farm: sair no meio e reentrar preserva etapa, espuma
     * e trabalho; concluido nao paga de novo ate a higiene cair
     * 20 do fechamento. */
    {
        jq_banho_session_t ses = { 0 };
        jq_care_scene_start_banho(&s, &ses, 30, 0);
        jq_care_banho_press(&s, JQ_BANHO_BRUSH_X, JQ_BANHO_BRUSH_Y, 30);
        for (int i = 0; i < 4; i++)
            jq_care_banho_move(&s, (i & 1) ? 80 : 150, 100 + i * 10, 30);
        int foam_mid = jq_banho_foam_total(&s);
        int work_mid = s.banho_scrub_work;
        assert(foam_mid > 0 && work_mid > 0);
        jq_care_banho_release(&s, 150, 130);
        jq_banho_session_save(&s, &ses); /* saiu pelo voltar */
        assert(ses.active && !ses.completed);
        jq_care_scene_start_banho(&s, &ses, 44, 0); /* reentrou */
        assert(s.banho_stage == JQ_BANHO_ESFREGAR);
        assert(jq_banho_foam_total(&s) == foam_mid);
        assert(s.banho_scrub_work == work_mid);
        assert(s.banho_start_hygiene == 30); /* orcamento nao refaz */
        /* Concluido: reentrar entra cheiroso, sem recompensa nova
         * e sem recomecar esfregando. */
        ses.active = 0;
        ses.completed = 1;
        ses.stage = JQ_BANHO_PRONTO;
        ses.paid_hygiene = 100;
        ses.start_hygiene = 30;
        ses.paid = 70;
        assert(jq_banho_session_blocked(&ses, 100));
        assert(jq_banho_session_blocked(&ses, 81)); /* caiu 19: nao */
        assert(!jq_banho_session_blocked(&ses, 80)); /* caiu 20: sim */
        jq_care_scene_start_banho(&s, &ses, 100, 0);
        assert(s.done && s.banho_stage == JQ_BANHO_PRONTO);
        assert(jq_care_scene_tick(&s, 500) == JQ_CARE_ACT_NONE);
        assert(jq_care_banho_press(&s, JQ_BANHO_BRUSH_X,
                                   JQ_BANHO_BRUSH_Y, 100)
               == JQ_CARE_ACT_FLEE); /* nao recomeca: foge */
        /* Higiene caiu 20: banho novo libera. */
        jq_care_scene_start_banho(&s, &ses, 80, 0);
        assert(!s.done && s.banho_stage == JQ_BANHO_ESFREGAR);
        assert(!s.banho_clean_blocked);
    }

    /* Saude interativa (jq_saude.h): toque nao aplica remedio nem
     * paga +40 por entrada; e gesto nas ferramentas. */
    jq_care_scene_start(&s, JQ_CARE_SCENE_SAUDE);
    assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_NONE && !s.done);
    assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_NONE && !s.rewarded);

    /* Dormir: gesto de banho nao faz nada; acordado na cama, toque
     * no Juquinha so balanca (a regra nova e 3 toques dormindo). */
    jq_care_scene_start(&s, JQ_CARE_SCENE_DORMIR);
    assert(jq_care_banho_press(&s, JQ_BANHO_BRUSH_X, JQ_BANHO_BRUSH_Y,
                               50) == JQ_CARE_ACT_NONE);
    assert(s.light_on && !s.covered && !jq_dormir_sleeping(&s));
    assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_WIGGLE);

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


    /* ---- Dormir interativo (31/12/2026) ---- */
    /* Cordinha + cobertor: dormindo so coberto no escuro; soltar
     * antes da metade devolve; toque rapido balanca pra ensinar. */
    {
        jq_dormir_session_t ses = { 0 };
        jq_care_scene_start_dormir(&s, &ses, 0);
        assert(s.light_on && !s.covered && !jq_dormir_sleeping(&s));
        /* Toque rapido no cobertor: balanca, nao cobre. */
        assert(jq_care_dormir_press(&s, 110, 190) == 2);
        assert(jq_care_dormir_release(&s, 111, 189, 80)
               == JQ_CARE_ACT_WIGGLE);
        assert(!s.covered && s.blanket_y == JQ_DORMIR_BLANKET_OPEN_Y);
        /* Arrastar so um pouquinho e soltar: devolve. */
        assert(jq_care_dormir_press(&s, 110, 190) == 2);
        jq_care_dormir_move(&s, 110, 176);
        assert(s.blanket_y == JQ_DORMIR_BLANKET_OPEN_Y - 14);
        assert(jq_care_dormir_release(&s, 110, 176, 80)
               == JQ_CARE_ACT_NONE);
        assert(!s.covered && s.blanket_y == JQ_DORMIR_BLANKET_OPEN_Y);
        /* Cobrir com a luz acesa ainda nao dorme. */
        assert(jq_care_dormir_press(&s, 110, 190) == 2);
        jq_care_dormir_move(&s, 110, 146);
        assert(jq_care_dormir_release(&s, 110, 146, 80)
               == JQ_CARE_ACT_BLANKET);
        assert(s.covered && !jq_dormir_sleeping(&s));
        /* Puxar a cordinha apaga e ai sim dorme (sonho sorteado). */
        assert(jq_care_dormir_press(&s, JQ_DORMIR_CORD_X,
                                     JQ_DORMIR_CORD_BALL_Y) == 1);
        jq_care_dormir_move(&s, JQ_DORMIR_CORD_X,
                            JQ_DORMIR_CORD_BALL_Y + 12);
        assert(s.cord_pull == 12);
        int act = jq_care_dormir_release(&s, JQ_DORMIR_CORD_X,
                                         JQ_DORMIR_CORD_BALL_Y + 12, 80);
        assert(act == (JQ_CARE_ACT_LIGHT | JQ_CARE_ACT_SLEEP));
        assert(!s.light_on && jq_dormir_sleeping(&s));
        /* Hitbox generosa: 17 px da bolinha ainda pega a cordinha. */
        assert(jq_care_dormir_press(&s, JQ_DORMIR_CORD_X - 17,
                                     JQ_DORMIR_CORD_BALL_Y) == 1);
        jq_care_dormir_release(&s, JQ_DORMIR_CORD_X - 17,
                               JQ_DORMIR_CORD_BALL_Y, 80); /* reacende */
        assert(s.light_on && !jq_dormir_sleeping(&s));
    }

    /* Resmungo: 1o/2o toques nao acordam, contador zera devagar
     * sem tocar, 3o acorda puto com luz e cobertor baguncado. */
    {
        jq_dormir_session_t ses = { 0 };
        ses.initialized = 1; ses.light_on = 0; ses.covered = 1;
        jq_care_scene_start_dormir(&s, &ses, 1);
        assert(jq_dormir_sleeping(&s) && s.grumbles == 0);
        assert(jq_care_dormir_tap_dog(&s, 40) == JQ_CARE_ACT_GRUMBLE);
        assert(s.grumbles == 1 && jq_dormir_sleeping(&s));
        jq_care_scene_tick(&s, JQ_DORMIR_GRUMBLE_MS);
        assert(s.grumble_ms < 0 && s.grumbles == 1); /* balao some */
        assert(jq_care_dormir_tap_dog(&s, 40) == JQ_CARE_ACT_GRUMBLE);
        assert(s.grumbles == 2 && jq_dormir_sleeping(&s));
        /* Parou de tocar: zera devagar, 1 a cada 4 s. */
        jq_care_scene_tick(&s, JQ_DORMIR_GRUMBLE_DECAY_MS);
        assert(s.grumbles == 1 && jq_dormir_sleeping(&s));
        jq_care_scene_tick(&s, JQ_DORMIR_GRUMBLE_DECAY_MS);
        assert(s.grumbles == 0);
        /* Tres toques seguidos: o 3o acorda puto. */
        assert(jq_care_dormir_tap_dog(&s, 40) == JQ_CARE_ACT_GRUMBLE);
        assert(jq_care_dormir_tap_dog(&s, 40) == JQ_CARE_ACT_GRUMBLE);
        int act = jq_care_dormir_tap_dog(&s, 40);
        assert(act == (JQ_CARE_ACT_WAKE | JQ_CARE_ACT_WAKE_ANGRY));
        assert(s.grumbles == 3 && s.light_on && !s.covered && s.messy);
        assert(s.wake_ms == 0 && s.wake_penalty); /* energia 40 < 50 */
        assert(!jq_dormir_sleeping(&s) && s.done);
        assert(jq_care_scene_tap(&s) == JQ_CARE_ACT_RETURN);
    }

    /* Penalidade so com energia < 50 (evento separado no nucleo;
     * JQ_EV_SLEEP segue alternando, test_care intacto). */
    {
        jq_state_t st;
        jq_init(&st, 23);
        st.sleeping = true;
        st.needs.energy = 49;
        st.needs.mood = 20;
        jq_event(&st, JQ_EV_WAKE_ANGRY, 0);
        assert(!st.sleeping && st.needs.mood == 10);
        assert(st.emotion == JQ_EMO_ANGRY);
        st.sleeping = true;
        st.needs.energy = 50; /* no limite: sem penalidade */
        jq_event(&st, JQ_EV_WAKE_ANGRY, 0);
        assert(!st.sleeping && st.needs.mood == 10);
        assert(jq_dormir_wake_penalty(49) && !jq_dormir_wake_penalty(50));
        assert(jq_dormir_too_tired(19) && !jq_dormir_too_tired(20));
        /* Energia dormindo: +2 a cada 2 min (ja existia). */
        st.sleeping = true;
        st.needs.energy = 40;
        jq_event(&st, JQ_EV_TICK, 120000);
        assert(st.needs.energy == 42);
    }

    /* Anti-farm: sair no 2/3 e reentrar preserva luz, cobertor e
     * resmungos; sem bonus de entrada. */
    {
        jq_dormir_session_t ses = { 0 };
        ses.initialized = 1; ses.light_on = 0; ses.covered = 1;
        jq_care_scene_start_dormir(&s, &ses, 1);
        jq_care_dormir_tap_dog(&s, 60);
        jq_care_dormir_tap_dog(&s, 60);
        assert(s.grumbles == 2);
        jq_dormir_session_save(&s, &ses); /* saiu pelo voltar */
        jq_care_scene_start_dormir(&s, &ses, 1); /* reentrou */
        assert(!s.light_on && s.covered && jq_dormir_sleeping(&s));
        assert(s.grumbles == 2); /* paciencia nao zerou de graca */
        assert(jq_care_dormir_tap_dog(&s, 60)
               == (JQ_CARE_ACT_WAKE | JQ_CARE_ACT_WAKE_ANGRY));
        assert(!s.wake_penalty); /* energia 60: sem selo -10 */
    }

    /* Sonho: sorteio nunca repete o anterior e alcanca os tres;
     * ciclo Zzz -> sonho troca sem repetir. */
    {
        int seen_dream[JQ_DREAM_COUNT] = { 0 };
        int last = -1;
        for (uint32_t seed = 1; seed <= 4000; seed++) {
            jq_dream_t d = jq_dream_pick(seed * 2654435761u, last);
            assert(d >= 0 && d < JQ_DREAM_COUNT);
            assert((int)d != last);
            seen_dream[d] = 1;
            last = (int)d;
        }
        for (int i = 0; i < JQ_DREAM_COUNT; i++) assert(seen_dream[i]);
        assert(strcmp(jq_dream_name(JQ_DREAM_JABUTICABA),
                      "JABUTICABA") == 0);
        jq_dormir_session_t ses = { 0 };
        ses.initialized = 1; ses.light_on = 0; ses.covered = 1;
        ses.dream = JQ_DREAM_OSSO; ses.last_dream = -1;
        jq_care_scene_start_dormir(&s, &ses, 1);
        assert(!jq_dormir_dream_visible(&s)); /* comeca no Zzz */
        jq_care_scene_tick(&s, JQ_DORMIR_DREAM_SHOW_MS);
        assert(jq_dormir_dream_visible(&s));
        jq_dream_t before = s.dream;
        jq_care_scene_tick(&s, JQ_DORMIR_DREAM_CYCLE_MS);
        assert(s.dream != before && s.last_dream == (int)before);
    }


    puts("test_care_scenes: OK");
    return 0;
}
