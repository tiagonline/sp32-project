#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "jq_estudar.h"
#include "juquinha.h"

/* Fecha a licao atual: erra `erros` perguntas (1x cada) e acerta
 * todas. study sobe +4 por acerto, como o renderer aplica. */
static void fechar(jq_estudar_t *s, int erros, int *study) {
    for (int q = 0; q < JQ_ESTUDAR_PERGUNTAS; q++) {
        assert(s->active && s->question == q);
        if (q < erros && !s->errou) {
            int errada = (s->correct + 1) % 3;
            assert(jq_estudar_answer(s, errada, *study)
                   == JQ_ESTUDAR_ACT_WRONG);
            assert(s->question == q); /* mesma pergunta */
            jq_estudar_tick(s, JQ_ESTUDAR_ERRO_MS);
        }
        int act = jq_estudar_answer(s, s->correct, *study);
        assert(act & JQ_ESTUDAR_ACT_HIT); /* +4 mesmo apos erro */
        assert((act & JQ_ESTUDAR_ACT_LESSON) == (q == 0
                   ? JQ_ESTUDAR_ACT_LESSON : 0)); /* -8 so no 1o */
        *study += 4;
        jq_estudar_tick(s, JQ_ESTUDAR_ACERTO_MS);
    }
    assert(s->done && !s->active);
}

int main(void) {
    jq_estudar_t s;
    memset(&s, 0, sizeof s);
    int study = 40;

    /* abre licao nova; opcoes distintas com a certa presente */
    assert(jq_estudar_open(&s, 12345, 80, study)
           == JQ_ESTUDAR_ABRE_LICAO);
    assert(s.active && s.question == 0);
    for (int seed = 1; seed <= 4000; seed++) {
        jq_estudar_t t;
        memset(&t, 0, sizeof t);
        jq_estudar_open(&t, (uint32_t)seed * 7919u, 80, 40);
        for (int q = 0; q < JQ_ESTUDAR_PERGUNTAS; q++) {
            assert(t.opt[t.correct] == t.target);
            assert(t.opt[0] != t.opt[1] && t.opt[1] != t.opt[2]
                   && t.opt[0] != t.opt[2]);
            if (t.materia == JQ_MATERIA_CONTAS) {
                assert(t.a >= 1 && t.b >= 1 && t.a + t.b <= 5);
                assert(t.target == t.a + t.b);
            } else {
                assert(t.target >= 0 && t.target < 5);
            }
            jq_estudar_answer(&t, t.correct, 40);
            jq_estudar_tick(&t, JQ_ESTUDAR_ACERTO_MS);
        }
        assert(t.done && t.nota == 10);
    }

    /* nota 10 sem erro, 3 estrelas; selo nao repaga (anti-farm) */
    int materia1 = s.materia;
    fechar(&s, 0, &study);
    assert(s.nota == 10 && jq_estudar_stars(s.nota) == 3);
    assert(!strcmp(jq_estudar_praise(s.nota), "PARABENS!"));
    assert(s.licoes == 1);
    assert(jq_estudar_open(&s, 999, 80, study) == JQ_ESTUDAR_ABRE_SELO);
    assert(s.nota == 10 && !s.active);
    /* saber caiu 3: ainda selo; caiu 4: licao nova, outra materia */
    assert(jq_estudar_open(&s, 999, 80, study - 3)
           == JQ_ESTUDAR_ABRE_SELO);
    study -= 4;
    assert(jq_estudar_open(&s, 999, 80, study) == JQ_ESTUDAR_ABRE_LICAO);
    assert(s.materia != materia1); /* rodizio nunca repete */

    /* anti-farm no meio: sair e voltar retoma pergunta e erro */
    int errada = (s.correct + 1) % 3;
    assert(jq_estudar_answer(&s, errada, study) == JQ_ESTUDAR_ACT_WRONG);
    jq_estudar_tick(&s, JQ_ESTUDAR_ERRO_MS);
    int alvo = s.target, opcoes[3] = { s.opt[0], s.opt[1], s.opt[2] };
    assert(jq_estudar_open(&s, 555, 80, study) == JQ_ESTUDAR_ABRE_LICAO);
    assert(s.question == 0 && s.target == alvo);
    assert(!memcmp(opcoes, s.opt, sizeof opcoes));
    assert(s.disabled_mask & (1 << errada)); /* carta apagada fica */
    assert(jq_estudar_answer(&s, errada, study) == JQ_ESTUDAR_ACT_NONE);

    /* nota 8: 3 de primeira + 2 depois de erro (pergunta 0 ja errou,
     * entao erra mais uma); 2 estrelas */
    fechar(&s, 2, &study);
    assert(s.nota == 8 && jq_estudar_stars(s.nota) == 2);
    assert(!strcmp(jq_estudar_praise(s.nota), "MUITO BEM!"));
    assert(s.licoes == 2);

    /* nota 5: errou todas antes de acertar; 1 estrela, APRENDI! */
    study -= 4;
    assert(jq_estudar_open(&s, 777, 80, study) == JQ_ESTUDAR_ABRE_LICAO);
    fechar(&s, 5, &study);
    assert(s.nota == 5 && jq_estudar_stars(s.nota) == 1);
    assert(!strcmp(jq_estudar_praise(s.nota), "APRENDI!"));
    assert(s.licoes == 3);

    /* cabeca cheia: 3 licoes sem descanso recusam a proxima */
    study -= 4;
    assert(jq_estudar_open(&s, 777, 80, study) == JQ_ESTUDAR_ABRE_CHEIA);
    assert(!s.active);
    /* 30 min descansando acordado: cai pra 2 e libera */
    jq_estudar_tick(&s, JQ_ESTUDAR_DECAY_MS);
    assert(s.licoes == 2);
    assert(jq_estudar_open(&s, 777, 80, study) == JQ_ESTUDAR_ABRE_LICAO);
    /* dormir zera o contador */
    jq_estudar_sleep_reset(&s);
    assert(s.licoes == 0);

    /* cansado: energia < 20 recusa abrindo, progresso guardado;
     * no limite exato 20 estuda; cair durante a cena nao expulsa */
    int pergunta = s.question;
    assert(jq_estudar_open(&s, 1, 19, study) == JQ_ESTUDAR_ABRE_CANSADO);
    assert(s.active && s.question == pergunta);
    assert(jq_estudar_open(&s, 1, 20, study) == JQ_ESTUDAR_ABRE_LICAO);
    assert(jq_estudar_answer(&s, s.correct, study)
           & JQ_ESTUDAR_ACT_HIT);

    /* toque durante a comemoracao nao responde nem repaga */
    assert(jq_estudar_answer(&s, s.correct, study)
           == JQ_ESTUDAR_ACT_NONE);
    jq_estudar_tick(&s, JQ_ESTUDAR_ACERTO_MS);
    assert(s.question == pergunta + 1);

    /* eventos separados; JQ_EV_STUDY intacto */
    jq_state_t st;
    jq_init(&st, 12);
    int saber = st.needs.study, energia = st.needs.energy;
    jq_event(&st, JQ_EV_STUDY_HIT, 0);
    assert(st.needs.study == saber + 4);
    assert(st.needs.energy == energia);
    jq_event(&st, JQ_EV_LESSON, 0);
    assert(st.needs.energy == energia - 8);
    assert(st.needs.study == saber + 4);
    jq_event(&st, JQ_EV_STUDY, 0);
    assert(st.needs.study == saber + 24);
    assert(st.needs.energy == energia - 16);

    /* geometria das cartas */
    assert(jq_estudar_card_at(jq_estudar_card_cx(0), 180) == 0);
    assert(jq_estudar_card_at(jq_estudar_card_cx(1), 180) == 1);
    assert(jq_estudar_card_at(jq_estudar_card_cx(2), 180) == 2);
    assert(jq_estudar_card_at(116, 100) == -1);

    puts("test_estudar: OK");
    return 0;
}
