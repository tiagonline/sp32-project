#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "jq_saude.h"
#include "jq_save.h"
#include "juquinha.h"

/* Arrasta a ferramenta da carta ate o alvo e solta. */
static int arrastar(jq_saude_t *s, int tool, int32_t today, int health) {
    int cx = jq_saude_card_cx(tool), cy = JQ_SAUDE_CARD_Y + 18;
    assert(jq_saude_press(s, cx, cy, today) == JQ_SAUDE_ACT_NONE);
    assert(s->drag_tool == tool);
    int tx = tool == JQ_SAUDE_TOOL_CARIMBO ? 150 : JQ_SAUDE_MOUTH_X;
    int ty = tool == JQ_SAUDE_TOOL_CARIMBO ? 116 : JQ_SAUDE_MOUTH_Y;
    jq_saude_move(s, tx, ty);
    return jq_saude_release(s, tx, ty, today, health);
}

int main(void) {
    jq_saude_t s;
    int pts = -1;
    int32_t d0 = jq_saude_day(2026, 12, 31);
    assert(d0 > 0 && jq_saude_day(1970, 1, 1) == 0);
    int y, m, d;
    jq_saude_civil(d0 + 30, &y, &m, &d);
    assert(y == 2027 && m == 1 && d == 30);

    /* save antigo de 48 bytes: jq_save_t nao muda de tamanho */
    assert(sizeof(jq_save_t) == 48);

    /* sem chave salva: limpo; primeiro dia com relogio da folga */
    assert(jq_saude_load(&s, NULL) == 0);
    assert(s.sv.illness == JQ_ILL_NONE && s.sv.consolo == 0xFF);
    int act = jq_saude_day_tick(&s, d0, 12345, 80, &pts);
    assert(act & JQ_SAUDE_ACT_SAVE);
    assert(s.sv.vac_day == d0 && !jq_saude_expired(&s, d0 + 30));
    assert(jq_saude_expired(&s, d0 + 31)); /* vence apos 30 dias */

    /* sorteio 1x/dia: repetir o mesmo dia nao sorteia de novo */
    uint8_t ill = s.sv.illness;
    jq_saude_day_tick(&s, d0, 999, 80, &pts);
    assert(s.sv.illness == ill && s.sv.roll_day == d0);

    /* sem relogio: nao vence, nao sorteia, nao mexe */
    jq_saude_load(&s, NULL);
    s.sv.vac_day = d0;
    assert(jq_saude_day_tick(&s, 0, 7, 80, &pts) == JQ_SAUDE_ACT_NONE);
    assert(!jq_saude_expired(&s, 0) && s.sv.roll_day == 0);

    /* relogio voltou: vac_day ajusta pra hoje */
    s.sv.vac_day = d0 + 10;
    jq_saude_day_tick(&s, d0, 7, 80, &pts);
    assert(s.sv.vac_day == d0);

    /* chance: vencida adoece bem mais que em dia (estatistica) */
    {
        int em_dia = 0, vencida = 0;
        for (int i = 0; i < 4000; i++) {
            jq_saude_t t;
            jq_saude_load(&t, NULL);
            t.sv.vac_day = d0; t.sv.roll_day = d0 - 1;
            jq_saude_day_tick(&t, d0, (uint32_t)(i * 2654435761u + 1),
                              80, &pts);
            if (t.sv.illness) em_dia++;
            jq_saude_load(&t, NULL);
            t.sv.vac_day = d0 - 40; t.sv.roll_day = d0 - 1;
            jq_saude_day_tick(&t, d0, (uint32_t)(i * 2654435761u + 1),
                              80, &pts);
            if (t.sv.illness) vencida++;
            assert(t.sv.illness < JQ_ILL_COUNT);
        }
        assert(em_dia > 40 && em_dia < 220);       /* ~3% */
        assert(vencida > 600 && vencida < 1000);   /* ~20% */
    }

    /* dano da doenca: -1/30 min, piso 30, nunca morre */
    jq_saude_load(&s, NULL);
    s.sv.illness = JQ_ILL_RESFRIADO;
    act = jq_saude_tick(&s, JQ_SAUDE_DRAIN_MS * 3, 80, &pts);
    assert((act & JQ_SAUDE_ACT_DRAIN) && pts == 3);
    act = jq_saude_tick(&s, JQ_SAUDE_DRAIN_MS * 10, 32, &pts);
    assert(pts == 2); /* para no piso */
    act = jq_saude_tick(&s, JQ_SAUDE_DRAIN_MS * 10, 30, &pts);
    assert(!(act & JQ_SAUDE_ACT_DRAIN) && pts == 0);
    /* nucleo: ILL_DRAIN respeita o piso */
    {
        jq_state_t st; jq_init(&st, 10);
        st.needs.health = 35;
        jq_event(&st, JQ_EV_ILL_DRAIN, 48);
        assert(st.needs.health == 30);
        int mood0 = st.needs.mood;
        jq_event(&st, JQ_EV_MED_REFUSE, 0);
        assert(st.needs.mood == mood0 - 5 && st.needs.health == 30);
    }
    /* volta de dias fora: no maximo 1 dia de dano */
    s.sv.roll_day = d0 - 9;
    act = jq_saude_day_tick(&s, d0, 5, 90, &pts);
    assert((act & JQ_SAUDE_ACT_DRAIN) && pts == 48);

    /* termometro: febre so resfriado/barriga */
    assert(jq_saude_fever(JQ_ILL_RESFRIADO));
    assert(jq_saude_fever(JQ_ILL_BARRIGA));
    assert(!jq_saude_fever(JQ_ILL_PULGA) && !jq_saude_fever(JQ_ILL_NONE));
    jq_saude_load(&s, NULL);
    s.sv.vac_day = d0; s.sv.roll_day = d0; s.sv.refuse_day = d0;
    s.sv.illness = JQ_ILL_PULGA;
    jq_saude_open(&s);
    assert(arrastar(&s, JQ_SAUDE_TOOL_TERMOMETRO, d0, 80)
           == JQ_SAUDE_ACT_NONE);
    assert(s.mode == JQ_SAUDE_MEDINDO);
    act = jq_saude_tick(&s, JQ_SAUDE_MEDIR_MS, 80, &pts);
    assert((act & JQ_SAUDE_ACT_RESULT) && s.mode == JQ_SAUDE_RESULTADO
           && !s.fever);

    /* colher cura dodoi (+40 no nucleo, doenca some) */
    act = arrastar(&s, JQ_SAUDE_TOOL_COLHER, d0, 80);
    assert(act & JQ_SAUDE_ACT_MEDICINE);
    assert(s.sv.illness == JQ_ILL_NONE && s.mode == JQ_SAUDE_GLUP);
    jq_saude_tick(&s, JQ_SAUDE_GLUP_MS, 80, &pts);
    assert(s.mode == JQ_SAUDE_CURADO);
    assert(jq_saude_tap(&s) && s.mode == JQ_SAUDE_NORMAL);

    /* remedio aceito com saude < 60 mesmo sem doenca */
    assert(jq_saude_med_accepted(&s, 59));
    assert(!jq_saude_med_accepted(&s, 60));

    /* recusa sem precisar: 1a sem custo, 2a -5 uma vez por dia */
    act = arrastar(&s, JQ_SAUDE_TOOL_COLHER, d0, 90);
    assert(!(act & JQ_SAUDE_ACT_MED_REFUSE) && s.mode == JQ_SAUDE_RECUSA);
    jq_saude_tick(&s, JQ_SAUDE_RECUSA_MS, 90, &pts);
    act = arrastar(&s, JQ_SAUDE_TOOL_COLHER, d0, 90);
    assert((act & JQ_SAUDE_ACT_MED_REFUSE) && s.mode == JQ_SAUDE_INSISTIU);
    jq_saude_tick(&s, 1400, 90, &pts);
    /* colher apagada: nao arrasta mais hoje */
    assert(jq_saude_press(&s, jq_saude_card_cx(JQ_SAUDE_TOOL_COLHER),
                          JQ_SAUDE_CARD_Y + 18, d0) == JQ_SAUDE_ACT_WIGGLE);
    assert(s.drag_tool < 0);
    /* dia novo zera as recusas */
    jq_saude_day_tick(&s, d0 + 1, 5, 90, &pts);
    assert(s.sv.refusals == 0);

    /* toque rapido balanca; soltar longe devolve sem gastar */
    jq_saude_load(&s, NULL);
    s.sv.vac_day = d0; s.sv.roll_day = d0; s.sv.refuse_day = d0;
    jq_saude_open(&s);
    int cx = jq_saude_card_cx(JQ_SAUDE_TOOL_COLHER);
    jq_saude_press(&s, cx, JQ_SAUDE_CARD_Y + 18, d0);
    assert(jq_saude_release(&s, cx, JQ_SAUDE_CARD_Y + 18, d0, 90)
           == JQ_SAUDE_ACT_WIGGLE);
    jq_saude_press(&s, cx, JQ_SAUDE_CARD_Y + 18, d0);
    jq_saude_move(&s, 30, 60);
    assert(jq_saude_release(&s, 30, 60, d0, 90)
           == JQ_SAUDE_ACT_RETURN_FOOD);
    assert(s.sv.refusals == 0 && s.mode == JQ_SAUDE_NORMAL);

    /* carimbo em dia nao arrasta; vencida vacina e pede consolo */
    assert(jq_saude_press(&s, jq_saude_card_cx(JQ_SAUDE_TOOL_CARIMBO),
                          JQ_SAUDE_CARD_Y + 18, d0) == JQ_SAUDE_ACT_NONE);
    assert(s.mode == JQ_SAUDE_EM_DIA && s.drag_tool < 0);
    s.sv.vac_day = d0 - 31;
    jq_saude_open(&s);
    assert(jq_saude_expired(&s, d0));
    act = arrastar(&s, JQ_SAUDE_TOOL_CARIMBO, d0, 90);
    assert((act & JQ_SAUDE_ACT_VACCINE) && s.mode == JQ_SAUDE_PIC);
    assert(s.sv.vac_day == d0 && s.sv.consolo == 0);
    jq_saude_tick(&s, JQ_SAUDE_PIC_MS, 90, &pts);
    assert(s.mode == JQ_SAUDE_CONSOLO);

    /* consolo: carinho se movendo enche 3 coracoes e paga 1 PET */
    jq_saude_press(&s, 100, 100, d0);
    int pets = 0;
    for (int i = 0; i < 40 && s.mode == JQ_SAUDE_CONSOLO; i++) {
        jq_saude_move(&s, 100 + (i & 1) * 12, 100);
        act = jq_saude_tick(&s, 100, 90, &pts);
        if (act & JQ_SAUDE_ACT_PET) pets++;
    }
    assert(s.mode == JQ_SAUDE_SELO && pets == 1);
    assert(s.sv.consolo == 0xFF);
    assert(jq_saude_tap(&s) && s.mode == JQ_SAUDE_NORMAL);

    /* anti-farm persistente: salvar e recarregar mantem tudo */
    {
        jq_saude_t t;
        s.sv.illness = JQ_ILL_BARRIGA;
        s.sv.consolo = 2;
        jq_saude_save_t saved = s.sv;
        assert(jq_saude_load(&t, &saved) == 1);
        assert(t.sv.illness == JQ_ILL_BARRIGA && t.sv.consolo == 2);
        assert(t.mode == JQ_SAUDE_CONSOLO); /* retoma o consolo */
        jq_saude_open(&t);
        assert(t.mode == JQ_SAUDE_CONSOLO);
        /* magic errado = comeca limpo, sem quebrar */
        saved.magic = 0;
        assert(jq_saude_load(&t, &saved) == 0);
        assert(t.sv.illness == JQ_ILL_NONE);
    }

    /* vacina sem relogio: data quando a hora chegar */
    jq_saude_load(&s, NULL);
    jq_saude_open(&s);
    act = arrastar(&s, JQ_SAUDE_TOOL_CARIMBO, 0, 90);
    assert((act & JQ_SAUDE_ACT_VACCINE) && s.sv.vac_day == -1);
    assert(!jq_saude_expired(&s, 0));
    jq_saude_day_tick(&s, d0, 5, 90, &pts);
    assert(s.sv.vac_day == d0);

    printf("test_saude OK\n");
    return 0;
}
