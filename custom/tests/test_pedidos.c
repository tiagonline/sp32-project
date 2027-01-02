/* Testes dos pedidos do Juquinha.
 *   gcc -std=c11 -Wall -Wextra -Werror -Iinclude \
 *       tests/test_pedidos.c -o /tmp/test_pedidos && /tmp/test_pedidos
 */
#include "jq_pedidos.h"

#include <stdio.h>
#include <string.h>

static int fails, checks;
#define CHECK(cond, msg) do { checks++; \
    if (!(cond)) { fails++; printf("FALHOU: %s (linha %d)\n", msg, __LINE__); } \
} while (0)

static jq_ped_in_t bem(void) {
    jq_ped_in_t in;
    memset(&in, 0, sizeof in);
    in.satiety = in.energy = in.hygiene = in.affection = in.health = 80;
    return in;
}
/* primeiro passo de um estado novo: o que ele pede */
static jq_pedido_t pede(jq_ped_in_t in) {
    jq_pedidos_t p = {0};
    jq_pedidos_step(&p, &in, 100, 1, 0);
    return jq_pedidos_visivel(&p);
}

int main(void) {
    jq_ped_in_t in = bem();
    CHECK(pede(in) == JQ_PED_NADA, "tudo verde nao pede");
    in.satiety = 60;
    CHECK(pede(in) == JQ_PED_NADA, "60 ainda e verde");
    in.satiety = 59;
    CHECK(pede(in) == JQ_PED_FOME, "59 pede comida");

    in = bem(); in.energy = 40;
    CHECK(pede(in) == JQ_PED_SONO, "sono");
    in = bem(); in.hygiene = 40;
    CHECK(pede(in) == JQ_PED_SUJEIRA, "sujeira");
    in = bem(); in.health = 40;
    CHECK(pede(in) == JQ_PED_DODOI, "dodoi por saude");
    in = bem(); in.doente = 1;
    CHECK(pede(in) == JQ_PED_DODOI, "doente com saude alta tambem pede");
    CHECK(jq_ped_valor(&(jq_pedidos_t){0}, &in, JQ_PED_DODOI, 0) == 59,
          "doente conta como 59");

    in = bem(); in.affection = 29;
    CHECK(pede(in) == JQ_PED_CARINHO, "29 pede coracao");
    in.affection = 30;
    CHECK(pede(in) == JQ_PED_TEDIO, "30 traz a bola");
    in.brincar_recusa = 1;
    CHECK(pede(in) == JQ_PED_NADA, "sem bola se a cena recusaria");

    in = bem(); in.satiety = 50; in.comer_recusa = 1;
    CHECK(pede(in) == JQ_PED_NADA, "refeicao fechada nao pede comida");
    in.energy = 55;
    CHECK(pede(in) == JQ_PED_SONO, "passa pro proximo");
    in = bem(); in.hygiene = 10; in.banho_recusa = 1;
    CHECK(pede(in) == JQ_PED_NADA, "banho recusado nao pede");

    in = bem(); in.satiety = 40; in.hygiene = 25;
    CHECK(pede(in) == JQ_PED_SUJEIRA, "menor valor vence");
    in.hygiene = 40;
    CHECK(pede(in) == JQ_PED_FOME, "empate: fome antes de sujeira");
    in.health = 40;
    CHECK(pede(in) == JQ_PED_DODOI, "empate: dodoi primeiro");

    { /* folga de 10 pra trocar */
        jq_pedidos_t p = {0};
        in = bem(); in.satiety = 50;
        jq_pedidos_step(&p, &in, 100, 1, 0);
        in.hygiene = 41;
        jq_pedidos_step(&p, &in, 101, 1, 0);
        CHECK(p.atual == JQ_PED_FOME, "9 abaixo nao troca");
        in.hygiene = 40;
        jq_pedidos_step(&p, &in, 102, 1, 0);
        CHECK(p.atual == JQ_PED_SUJEIRA, "10 abaixo troca");
    }
    { /* tela, lembrete e som */
        jq_pedidos_t p = {0};
        in = bem(); in.satiety = 50;
        CHECK(jq_pedidos_step(&p, &in, 100, 1, 0) == JQ_PED_FOME, "soa ao nascer");
        CHECK(jq_pedidos_step(&p, &in, 101, 1, 0) == JQ_PED_NADA, "soa uma vez");
        jq_pedidos_step(&p, &in, 159, 1, 0);
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_FOME, "59 s ainda na tela");
        jq_pedidos_step(&p, &in, 160, 1, 0);
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_NADA, "60 s recolhe");
        CHECK(p.atual == JQ_PED_FOME, "e espera quieto");
        jq_pedidos_step(&p, &in, 1899, 1, 0);
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_NADA, "antes de 30 min nada");
        CHECK(jq_pedidos_step(&p, &in, 1900, 1, 0) == JQ_PED_NADA, "lembrete mudo");
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_FOME, "lembrete aparece");
    }
    { /* 10 min entre sons */
        jq_pedidos_t p = {0};
        in = bem(); in.satiety = 50;
        jq_pedidos_step(&p, &in, 100, 1, 0);
        in.satiety = 80; in.hygiene = 50;
        CHECK(jq_pedidos_step(&p, &in, 200, 1, 0) == JQ_PED_NADA, "som recente");
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_SUJEIRA, "mas o balao vem");
        in.hygiene = 80; in.energy = 50;
        CHECK(jq_pedidos_step(&p, &in, 700, 1, 0) == JQ_PED_SONO, "10 min depois soa");
    }
    { /* noite, dormindo e fora da Home */
        jq_pedidos_t p = {0};
        in = bem(); in.satiety = 50;
        CHECK(jq_pedidos_step(&p, &in, 100, 1, 1) == JQ_PED_NADA, "noite sem som");
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_FOME, "noite com balao");
        in.dormindo = 1;
        jq_pedidos_step(&p, &in, 101, 1, 1);
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_NADA, "dormindo nao pede");
        jq_pedidos_t q = {0};
        in.dormindo = 0;
        CHECK(jq_pedidos_step(&q, &in, 100, 0, 0) == JQ_PED_NADA, "fora da Home");
        CHECK(q.atual == JQ_PED_NADA, "nao nasce fora da Home");
        CHECK(jq_pedidos_step(&q, &in, 500, 1, 0) == JQ_PED_FOME, "nasce na volta");
        in.satiety = 90;
        jq_pedidos_step(&q, &in, 501, 0, 0);
        CHECK(q.atual == JQ_PED_NADA, "atendido fora da Home some");
    }
    { /* carinho atendido segura a bola 10 min */
        jq_pedidos_t p = {0};
        in = bem(); in.affection = 20;
        jq_pedidos_step(&p, &in, 100, 1, 0);
        CHECK(jq_pedidos_tocar(&p, 105) == JQ_PED_CARINHO, "toque no coracao");
        in.affection = 32;
        jq_pedidos_step(&p, &in, 106, 1, 0);
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_NADA, "bola nao emenda");
        jq_pedidos_step(&p, &in, 704, 1, 0);
        CHECK(p.atual == JQ_PED_NADA, "ainda segurando");
        jq_pedidos_step(&p, &in, 706, 1, 0);
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_TEDIO, "10 min depois, bola");
    }
    { /* toque no balao */
        jq_pedidos_t p = {0};
        in = bem(); in.satiety = 50;
        CHECK(!jq_pedidos_hit(&p, JQ_PED_CX, JQ_PED_CY), "sem balao sem toque");
        jq_pedidos_step(&p, &in, 100, 1, 0);
        CHECK(jq_pedidos_hit(&p, JQ_PED_CX, JQ_PED_CY), "centro");
        CHECK(jq_pedidos_hit(&p, JQ_PED_CX - 32, JQ_PED_CY), "borda de 32");
        CHECK(!jq_pedidos_hit(&p, JQ_PED_CX - 33, JQ_PED_CY), "fora");
        CHECK(!jq_pedidos_hit(&p, 116, 122), "o cachorro continua carinho");
        CHECK(jq_pedidos_tocar(&p, 110) == JQ_PED_FOME, "devolve o pedido");
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_NADA, "recolhe");
        jq_pedidos_step(&p, &in, 111, 1, 0);
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_NADA, "fica quieto");
        jq_pedidos_step(&p, &in, 1910, 1, 0);
        CHECK(jq_pedidos_visivel(&p) == JQ_PED_FOME, "lembra em 30 min");
    }

    printf("%d checks, %d falhas\n", checks, fails);
    return fails != 0;
}
