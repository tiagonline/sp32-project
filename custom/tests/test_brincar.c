#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "jq_brincar.h"
#include "juquinha.h"

/* Lanca a bola com peteleco e avanca ate entregar; devolve as flags
 * somadas (pagamento tem que vir uma vez so, no fim). */
static int jogar_bola(jq_brincar_t *b, int energy) {
    int cx = jq_brincar_card_cx(JQ_BRINCAR_BOLA);
    int cy = JQ_BRINCAR_CARD_Y + 18;
    assert(jq_brincar_press(b, cx, cy) == JQ_BRINCAR_ACT_NONE);
    assert(b->drag_ball);
    jq_brincar_move(b, cx, cy - 60); /* peteleco pra cima */
    int act = jq_brincar_release(b, cx, cy - 60);
    assert(act & JQ_BRINCAR_ACT_LAUNCH);
    assert(b->mode == JQ_BRINCAR_LANCANDO && !b->fraco);
    int total = 0;
    for (int i = 0; i < 200 && b->mode != JQ_BRINCAR_ENTREGOU; i++)
        total += jq_brincar_tick(b, 80, energy, 0);
    assert(b->mode == JQ_BRINCAR_ENTREGOU);
    return total;
}

int main(void) {
    jq_brincar_t b;
    memset(&b, 0, sizeof b);

    /* abre esperando, cartas no lugar certo */
    jq_brincar_open(&b, 80, 0, 42);
    assert(b.mode == JQ_BRINCAR_ESPERANDO && b.turns == 0);
    assert(jq_brincar_card_at(jq_brincar_card_cx(0),
                              JQ_BRINCAR_CARD_Y + 18) == JQ_BRINCAR_BOLA);
    assert(jq_brincar_card_at(jq_brincar_card_cx(2),
                              JQ_BRINCAR_CARD_Y + 18) == JQ_BRINCAR_FRUTA);
    assert(jq_brincar_card_at(116, 60) == -1);

    /* bola: etapas na ordem e pagamento unico no fim */
    int act = jogar_bola(&b, 80);
    assert(act == JQ_BRINCAR_ACT_PAY && b.pay_turns == 1);
    assert(b.turns == 1);
    /* sair e voltar na comemoracao nao paga de novo */
    jq_brincar_open(&b, 80, 0, 1);
    assert(b.mode == JQ_BRINCAR_ENTREGOU && b.turns == 1);
    assert(jq_brincar_tick(&b, 80, 80, 0) == JQ_BRINCAR_ACT_NONE);
    /* comemoracao acaba: cartas de novo */
    for (int i = 0; i < 40 && b.mode == JQ_BRINCAR_ENTREGOU; i++)
        assert(jq_brincar_tick(&b, 80, 80, 0) == JQ_BRINCAR_ACT_NONE);
    assert(b.mode == JQ_BRINCAR_ESPERANDO && b.turns == 1);

    /* toque simples tambem lanca, lance fraco busca igual */
    {
        int cx = jq_brincar_card_cx(JQ_BRINCAR_BOLA);
        int cy = JQ_BRINCAR_CARD_Y + 18;
        jq_brincar_press(&b, cx, cy);
        assert(jq_brincar_release(&b, cx, cy) & JQ_BRINCAR_ACT_LAUNCH);
        assert(b.fraco && b.mode == JQ_BRINCAR_LANCANDO);
        int total = 0;
        for (int i = 0; i < 200 && b.mode != JQ_BRINCAR_ENTREGOU; i++)
            total += jq_brincar_tick(&b, 80, 80, 0);
        assert(total == JQ_BRINCAR_ACT_PAY && b.turns == 2);
        jq_brincar_tap(&b, 80, 0);
        assert(b.mode == JQ_BRINCAR_ESPERANDO);
    }

    /* sair no meio da corrida e voltar: mesma jogada continua */
    {
        int cx = jq_brincar_card_cx(JQ_BRINCAR_BOLA);
        int cy = JQ_BRINCAR_CARD_Y + 18;
        jq_brincar_press(&b, cx, cy);
        jq_brincar_move(&b, cx, cy - 70);
        jq_brincar_release(&b, cx, cy - 70);
        jq_brincar_tick(&b, JQ_BRINCAR_LANCAR_MS + 400, 80, 0);
        assert(b.mode == JQ_BRINCAR_CORRENDO);
        jq_brincar_open(&b, 80, 1, 9); /* voltou, e choveu la fora */
        assert(b.mode == JQ_BRINCAR_CORRENDO);
        assert(!b.raining); /* cenario so troca depois da jogada */
        int total = 0;
        for (int i = 0; i < 200 && b.mode != JQ_BRINCAR_ENTREGOU; i++)
            total += jq_brincar_tick(&b, 80, 80, 1);
        assert(total == JQ_BRINCAR_ACT_PAY && b.turns == 3);
        jq_brincar_tap(&b, 80, 1);
        assert(b.mode == JQ_BRINCAR_ESPERANDO && b.raining);
    }

    /* cabo de guerra: 3 s somados, soltar nao perde, estrela a 1 s */
    {
        memset(&b, 0, sizeof b);
        jq_brincar_open(&b, 80, 0, 3);
        int cx = jq_brincar_card_cx(JQ_BRINCAR_CORDA);
        int cy = JQ_BRINCAR_CARD_Y + 18;
        jq_brincar_press(&b, cx, cy);
        assert(b.mode == JQ_BRINCAR_CABO && b.cabo_hold);
        int stars = 0;
        for (int i = 0; i < 13; i++)
            if (jq_brincar_tick(&b, 80, 80, 0) & JQ_BRINCAR_ACT_STAR)
                stars++;
        assert(stars == 1 && b.cabo_stars == 1);
        jq_brincar_release(&b, cx, cy + 30); /* soltou: nao perde */
        assert(!b.cabo_hold && b.cabo_ms > 1000);
        assert(jq_brincar_tick(&b, 5000, 80, 0) == JQ_BRINCAR_ACT_NONE);
        assert(b.mode == JQ_BRINCAR_CABO);
        jq_brincar_press(&b, cx, cy + 30); /* segura de novo */
        int total = 0;
        for (int i = 0; i < 100 && b.mode == JQ_BRINCAR_CABO; i++)
            total += jq_brincar_tick(&b, 80, 80, 0);
        assert(b.mode == JQ_BRINCAR_CABO_FIM);
        assert(total & JQ_BRINCAR_ACT_PAY);
        assert(b.pay_turns == 1 && b.turns == 1);
    }

    /* jabuticaba: partida vale 3 jogadas, paga uma vez no placar;
     * sair no meio retoma a mesma partida */
    {
        memset(&b, 0, sizeof b);
        jq_brincar_open(&b, 80, 0, 5);
        int cx = jq_brincar_card_cx(JQ_BRINCAR_FRUTA);
        int cy = JQ_BRINCAR_CARD_Y + 18;
        jq_brincar_press(&b, cx, cy);
        assert(b.mode == JQ_BRINCAR_FRUTA_JOGO && b.catch_active);
        /* toca na fruta: voa pra boca (nhac) e conta ao pousar */
        int act2 = jq_brincar_press(&b, b.catch_game.x,
                                    (int)b.catch_game.y);
        assert(act2 & JQ_BRINCAR_ACT_NHAC);
        jq_brincar_tick(&b, JQ_BRINCAR_NHAC_MS, 80, 0);
        assert(b.catch_game.caught == 1 && b.catch_game.round == 1);
        int round = b.catch_game.round;
        jq_brincar_open(&b, 80, 0, 5); /* saiu e voltou */
        assert(b.mode == JQ_BRINCAR_FRUTA_JOGO);
        assert(b.catch_game.round == round && b.turns == 0);
        /* deixa o resto cair: placar paga 3 de uma vez */
        int total = 0;
        for (int i = 0; i < 4000 && b.mode == JQ_BRINCAR_FRUTA_JOGO; i++)
            total += jq_brincar_tick(&b, 80, 80, 0);
        assert(b.mode == JQ_BRINCAR_FRUTA_FIM && !b.catch_active);
        assert(total == JQ_BRINCAR_ACT_PAY && b.pay_turns == 3);
        assert(b.turns == 3);
        jq_brincar_open(&b, 80, 0, 5); /* placar nao paga de novo */
        assert(b.mode == JQ_BRINCAR_FRUTA_FIM && b.turns == 3);
        jq_brincar_tap(&b, 80, 0);
        assert(b.mode == JQ_BRINCAR_ESPERANDO);
        /* partida nova comeca do zero */
        jq_brincar_press(&b, cx, cy);
        assert(b.mode == JQ_BRINCAR_FRUTA_JOGO);
        assert(b.catch_game.round == 0 && b.catch_game.caught == 0);
    }

    /* 10a jogada: festa, deita cansado e nao brinca ate zerar */
    {
        memset(&b, 0, sizeof b);
        jq_brincar_open(&b, 90, 0, 7);
        b.turns = 9;
        jogar_bola(&b, 90);
        assert(b.turns == 10);
        int act3 = jq_brincar_tap(&b, 90, 0);
        assert(b.mode == JQ_BRINCAR_FESTA);
        assert(act3 & JQ_BRINCAR_ACT_FESTA);
        for (int i = 0; i < 60 && b.mode == JQ_BRINCAR_FESTA; i++)
            jq_brincar_tick(&b, 80, 90, 0);
        assert(b.mode == JQ_BRINCAR_CANSADO && !b.recusa);
        jq_brincar_open(&b, 90, 0, 7); /* reabrir nao libera */
        assert(b.mode == JQ_BRINCAR_CANSADO);
        /* 30 min sem brincar zera e levanta */
        jq_brincar_tick(&b, JQ_BRINCAR_RESET_MS, 90, 0);
        assert(b.turns == 0 && b.mode == JQ_BRINCAR_ESPERANDO);
        /* dormir tambem zera */
        b.turns = 10;
        b.mode = JQ_BRINCAR_CANSADO; b.recusa = 0;
        jq_brincar_sleep_reset(&b);
        assert(b.turns == 0 && b.mode == JQ_BRINCAR_ESPERANDO);
    }

    /* contador zera apos 30 min parado, nao antes */
    {
        memset(&b, 0, sizeof b);
        jq_brincar_open(&b, 80, 0, 11);
        b.turns = 4;
        jq_brincar_tick(&b, JQ_BRINCAR_RESET_MS - 1000, 80, 0);
        assert(b.turns == 4);
        jq_brincar_tick(&b, 1000, 80, 0);
        assert(b.turns == 0);
    }

    /* energia < 20: abre deitado (recusa), sem custo; energia
     * voltando levanta; no meio da jogada nao expulsa */
    {
        memset(&b, 0, sizeof b);
        jq_brincar_open(&b, 12, 0, 13);
        assert(b.mode == JQ_BRINCAR_CANSADO && b.recusa);
        assert(b.turns == 0);
        jq_brincar_tick(&b, 80, 60, 0); /* descansou */
        assert(b.mode == JQ_BRINCAR_ESPERANDO && !b.recusa);
        jogar_bola(&b, 60);
        jq_brincar_tap(&b, 18, 0); /* energia acabou no fim */
        assert(b.mode == JQ_BRINCAR_CANSADO && b.recusa);
    }

    /* chuva: cenario travado na jogada, escorregao so na volta */
    {
        memset(&b, 0, sizeof b);
        jq_brincar_open(&b, 80, 1, 17);
        assert(b.raining);
        int cx = jq_brincar_card_cx(JQ_BRINCAR_BOLA);
        int cy = JQ_BRINCAR_CARD_Y + 18;
        jq_brincar_press(&b, cx, cy);
        jq_brincar_move(&b, cx, cy - 60);
        jq_brincar_release(&b, cx, cy - 60);
        assert(!jq_brincar_slip(&b));
        for (int i = 0; i < 200 && b.mode != JQ_BRINCAR_VOLTANDO; i++)
            jq_brincar_tick(&b, 80, 80, 0); /* parou de chover fora */
        assert(b.mode == JQ_BRINCAR_VOLTANDO && b.raining);
        assert(!jq_brincar_slip(&b)); /* comeco da volta: sem patinar */
        b.mode_ms = jq_brincar_correr_ms(&b) - 100;
        assert(jq_brincar_slip(&b)); /* fim da volta: escorrega */
    }

    /* evento novo paga +2/-2/+4; JQ_EV_PLAY segue +8/-6/+12 */
    {
        jq_state_t st;
        jq_init(&st, 10);
        st.needs.affection = 50; st.needs.energy = 50; st.needs.mood = 0;
        jq_event(&st, JQ_EV_PLAY_TURN, 0);
        assert(st.needs.affection == 52 && st.needs.energy == 48);
        assert(st.needs.mood == 4);
        jq_event(&st, JQ_EV_PLAY, 0);
        assert(st.needs.affection == 60 && st.needs.energy == 42);
        assert(st.needs.mood == 16);
    }

    printf("test_brincar: tudo certo\n");
    return 0;
}
