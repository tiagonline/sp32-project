#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "jq_status.h"
#include "jq_face.h"

int main(void) {
    char buf[40];
    /* etiqueta: estado + cronometro, sem ferramenta inventada */
    assert(jq_activity_format(JQ_ACT_PENSANDO, 14.2f, buf, sizeof buf));
    assert(!strcmp(buf, "PENSANDO - 14S"));
    assert(jq_activity_format(JQ_ACT_OUVINDO, 0.0f, buf, sizeof buf));
    assert(!strcmp(buf, "OUVINDO - 0S"));
    assert(jq_activity_format(JQ_ACT_FALANDO, 75.0f, buf, sizeof buf));
    assert(!strcmp(buf, "FALANDO - 1M15S"));
    assert(jq_activity_format(JQ_ACT_ERRO, 3.9f, buf, sizeof buf));
    assert(!strcmp(buf, "ERRO - 3S"));
    assert(!jq_activity_format(JQ_ACT_NONE, 9.0f, buf, sizeof buf));
    assert(buf[0] == 0);
    assert(jq_activity_color(JQ_ACT_PENSANDO) == 0xB45CFFu);

    /* popup: positivos */
    jq_popup_t p;
    assert(jq_popup_extract("O monitor S5 baixou pra R$ 1.250, bateu no seu teto!", &p));
    assert(!strcmp(p.label, "MONITOR S5"));
    assert(!strcmp(p.value, "R$ 1.250"));
    assert(!strcmp(p.sub, "BATEU NO SEU TETO!"));
    assert(jq_popup_extract("sai por R$89,90 na Shopee", &p));
    assert(!strcmp(p.label, "PRECO") && !strcmp(p.value, "R$ 89,90"));
    assert(jq_popup_extract("te lembro as 14:32 em ponto", &p));
    assert(!strcmp(p.label, "HORARIO") && !strcmp(p.value, "14:32"));
    assert(jq_popup_extract("voce tem 3 e-mails sem responder", &p));
    assert(!strcmp(p.value, "3 E-MAILS"));
    assert(jq_popup_extract("bateria em 82% agora", &p));
    assert(!strcmp(p.label, "BATERIA") && !strcmp(p.value, "82%"));
    assert(jq_popup_extract("faz 31 graus la fora", &p));
    assert(!strcmp(p.value, "31 GRAUS"));

    /* popup: negativos (numero solto nao vira cartao) */
    assert(!jq_popup_extract("tenho 3 cachorros em casa", &p));
    assert(!jq_popup_extract("estamos no capitulo 12 da serie", &p));
    assert(!jq_popup_extract("isso foi em 2026, faz tempo", &p));
    assert(!jq_popup_extract("pode deixar comigo, ja resolvo", &p));
    assert(!jq_popup_extract("reuniao as 25:99 nao existe", &p));
    assert(!jq_popup_extract("", &p));

    /* override do simulador */
    assert(jq_popup_parse_override("MONITOR S5|R$ 1.250|bateu no seu teto!", &p));
    assert(!strcmp(p.label, "MONITOR S5") && !strcmp(p.value, "R$ 1.250"));
    assert(!strcmp(p.sub, "BATEU NO SEU TETO!"));
    assert(jq_popup_parse_override("HORARIO|14:32", &p) && p.sub[0] == 0);
    assert(!jq_popup_parse_override("sem barra nenhuma", &p));

    /* sono: 30 s entra, ocupado nunca, corte so na bateria aos 150 s */
    assert(jq_sleep_decide(29.0f, 0, 0, 1) == JQ_SLEEP_NONE);
    assert(jq_sleep_decide(30.0f, 0, 0, 1) == JQ_SLEEP_ENTER);
    assert(jq_sleep_decide(600.0f, 1, 0, 1) == JQ_SLEEP_NONE);
    assert(jq_sleep_decide(149.0f, 0, 1, 1) == JQ_SLEEP_NONE);
    assert(jq_sleep_decide(150.0f, 0, 1, 1) == JQ_SLEEP_POWEROFF);
    assert(jq_sleep_decide(600.0f, 0, 1, 0) == JQ_SLEEP_NONE); /* na tomada fica */
    /* cara por estado: quatro expressoes distinguiveis, so estados
     * que o SDK expoe (nada de ferramenta inventada) */
    jq_face_t fo = jq_face_for_activity(JQ_ACT_OUVINDO);
    jq_face_t fp = jq_face_for_activity(JQ_ACT_PENSANDO);
    jq_face_t ff = jq_face_for_activity(JQ_ACT_FALANDO);
    jq_face_t fe = jq_face_for_activity(JQ_ACT_ERRO);
    assert(fo.open == 1.0f && fo.mouth == 0.0f);        /* atento, boca fechada */
    assert(fp.gaze_x > 0.5f && fp.gaze_y < -0.5f);      /* olho pra cima/lado */
    assert(fp.open < fo.open && fp.mouth > 0.0f);       /* concentracao */
    assert(ff.open == 1.0f && ff.curve > 0.5f);         /* olho vivo falando */
    assert(fe.brow == -1.0f && fe.curve == -1.0f);      /* puto/confuso */
    assert(fe.blush == 0.0f && fo.blush > fe.blush);
    /* transicao suave: meio caminho nao pula direto pro alvo */
    jq_face_t cur = fo;
    jq_face_step(&cur, &fe, 33);
    assert(cur.brow < 0.0f && cur.brow > -1.0f);
    for (int i = 0; i < 60; i++) jq_face_step(&cur, &fe, 33);
    assert(cur.brow < -0.95f && cur.curve < -0.95f);    /* chega no erro */
    /* toque pra calar: interrompe falando/pensando, so fecha no resto */
    assert(jq_hush_decide(1, JQ_ACT_FALANDO) == JQ_HUSH_STOP);
    assert(jq_hush_decide(1, JQ_ACT_PENSANDO) == JQ_HUSH_STOP);
    assert(jq_hush_decide(1, JQ_ACT_NONE) == JQ_HUSH_CLOSE);
    assert(jq_hush_decide(1, JQ_ACT_ERRO) == JQ_HUSH_CLOSE);
    assert(jq_hush_decide(0, JQ_ACT_FALANDO) == JQ_HUSH_NONE);
    assert(jq_hush_next(1, JQ_ACT_FALANDO) == 1);  /* nao reabre */
    assert(jq_hush_next(1, JQ_ACT_NONE) == 1);     /* legenda atrasada fora */
    assert(jq_hush_next(1, JQ_ACT_OUVINDO) == 0);  /* turno novo solta */
    assert(jq_hush_next(0, JQ_ACT_FALANDO) == 0);
    /* dica do toque pra calar: so no comeco do turno, fade no fim;
     * turno novo (tempo zerado) mostra de novo */
    assert(jq_hush_hint_alpha(JQ_ACT_FALANDO, 0.0f) == 100);
    assert(jq_hush_hint_alpha(JQ_ACT_PENSANDO, 2.0f) == 100);
    assert(jq_hush_hint_alpha(JQ_ACT_FALANDO, 3.5f) == 100);
    assert(jq_hush_hint_alpha(JQ_ACT_FALANDO, 3.75f) == 50);
    assert(jq_hush_hint_visible(JQ_ACT_FALANDO, 3.9f));
    assert(jq_hush_hint_alpha(JQ_ACT_FALANDO, 4.0f) == 0);
    assert(!jq_hush_hint_visible(JQ_ACT_FALANDO, 8.0f));
    assert(!jq_hush_hint_visible(JQ_ACT_PENSANDO, 30.0f));
    assert(!jq_hush_hint_visible(JQ_ACT_OUVINDO, 0.0f));
    assert(!jq_hush_hint_visible(JQ_ACT_ERRO, 0.0f));
    assert(!jq_hush_hint_visible(JQ_ACT_NONE, 0.0f));
    assert(!jq_hush_hint_visible(JQ_ACT_FALANDO, -1.0f));
    /* bateria v11: sem leitura nao desenha; azul carregando vence o
     * vermelho de bateria baixa; limiar em 20% */
    assert(jq_battery_state(-1, 0) == JQ_BATT_NONE);
    assert(jq_battery_state(-1, 1) == JQ_BATT_NONE);
    assert(jq_battery_state(0, 0) == JQ_BATT_LOW);
    assert(jq_battery_state(20, 0) == JQ_BATT_LOW);
    assert(jq_battery_state(21, 0) == JQ_BATT_OK);
    assert(jq_battery_state(100, 0) == JQ_BATT_OK);
    assert(jq_battery_state(10, 1) == JQ_BATT_CHARGING);
    assert(jq_battery_state(90, 1) == JQ_BATT_CHARGING);
    assert(jq_battery_fill_px(-1, 18) == 0);
    assert(jq_battery_fill_px(0, 18) == 0);
    assert(jq_battery_fill_px(50, 18) == 9);
    assert(jq_battery_fill_px(100, 18) == 18);
    assert(jq_battery_fill_px(140, 18) == 18);
    /* tela de carregamento: fracao, cor viajando e entrada/saida */
    assert(jq_charge_frac(-1) == -1.0f);          /* sem leitura */
    assert(jq_charge_frac(0) == 0.0f);
    assert(jq_charge_frac(70) > 0.69f && jq_charge_frac(70) < 0.71f);
    assert(jq_charge_frac(140) == 1.0f);
    /* ancoras: vermelho -> laranja -> amarelo -> verde */
    assert(jq_charge_color(0.0f) == 0xFF3E2Du);
    assert(jq_charge_color(0.5f) == 0xFFA100u);
    assert(jq_charge_color(0.7f) == 0xFFC900u);
    assert(jq_charge_color(1.0f) == 0x34E26Eu);
    assert(jq_charge_color(-1.0f) == jq_charge_color(0.0f)); /* clamp */
    assert(jq_charge_color(2.0f) == jq_charge_color(1.0f));
    /* meio do caminho mistura, sem troca seca: verde sobe aos poucos */
    {
        unsigned c15 = jq_charge_color(0.15f), c40 = jq_charge_color(0.40f);
        unsigned c85 = jq_charge_color(0.85f);
        assert(((c15 >> 8) & 255) > 62 && ((c15 >> 8) & 255) < 92);
        assert(((c40 >> 8) & 255) > 92 && ((c40 >> 8) & 255) < 161);
        assert((c85 >> 16) < 255 && ((c85 >> 8) & 255) > 201); /* esverdeando */
    }
    /* plugou entra; ocupado/inelegivel espera; dispensada nao volta;
     * desplugou sai; 100% no cabo (sem charging) fica */
    assert(jq_charge_decide(1, 1, 0, 0, 1, 0) == JQ_CHARGE_ENTER);
    assert(jq_charge_decide(1, 1, 0, 0, 1, 1) == JQ_CHARGE_NONE);
    assert(jq_charge_decide(1, 1, 0, 0, 0, 0) == JQ_CHARGE_NONE);
    assert(jq_charge_decide(1, 1, 0, 1, 1, 0) == JQ_CHARGE_NONE);
    assert(jq_charge_decide(1, 1, 1, 0, 1, 0) == JQ_CHARGE_NONE);
    assert(jq_charge_decide(0, 1, 1, 0, 1, 0) == JQ_CHARGE_NONE); /* cheio no cabo */
    assert(jq_charge_decide(0, 1, 0, 0, 1, 0) == JQ_CHARGE_NONE); /* plugado sem carregar */
    assert(jq_charge_decide(0, 0, 1, 0, 1, 0) == JQ_CHARGE_EXIT);
    assert(jq_charge_decide(0, 0, 0, 0, 1, 0) == JQ_CHARGE_NONE);
    /* cara por carga: sonolento -> acordado -> esbugalhado */
    {
        jq_face_t f15 = jq_face_for_charge(15);
        jq_face_t f40 = jq_face_for_charge(40);
        jq_face_t f70 = jq_face_for_charge(70);
        jq_face_t f100 = jq_face_for_charge(100);
        assert(f15.open < 0.2f);                 /* olho fechado */
        assert(f40.open > f15.open && f40.open < 0.7f);
        assert(f70.open > 0.8f && f70.open < 1.1f); /* acordado */
        assert(f100.open > 1.3f);                /* esbugalhado */
        assert(f100.mouth > f70.mouth && f70.mouth > f15.mouth);
        assert(f100.happy < 0.5f);               /* olho aberto, nao ^^ */
        assert(jq_face_for_charge(-1).open == 0.0f);
        assert(jq_face_for_charge(140).open == f100.open);
    }
    /* navegacao Home/Menu: duas bolinhas embaixo; Menu 5 bolinhas
     * do mesmo tamanho alinhadas 3+2 (desenho do Ti, 29/12) */
    assert(jq_nav_home_hit(88, 192) == JQ_NAV_CUIDAR);  /* coracao */
    assert(jq_nav_home_hit(144, 192) == JQ_NAV_MENU);   /* menu ao lado */
    assert(jq_nav_home_hit(88, 214) == JQ_NAV_CUIDAR);  /* toque generoso */
    assert(jq_nav_home_hit(144, 214) == JQ_NAV_MENU);
    assert(jq_nav_home_hit(88, 222) == JQ_NAV_NONE);    /* sem rotulo */
    assert(jq_nav_home_hit(116, 192) == JQ_NAV_NONE);   /* entre as duas */
    assert(jq_nav_home_hit(116, 116) == JQ_NAV_NONE);   /* carinho livre */
    assert(jq_nav_home_hit(116, 170) == JQ_NAV_NONE);
    assert(jq_nav_menu_hit(52, 76) == JQ_NAV_AGENDA);
    assert(jq_nav_menu_hit(116, 76) == JQ_NAV_LUZES);
    assert(jq_nav_menu_hit(180, 76) == JQ_NAV_CLIMA);
    assert(jq_nav_menu_hit(72, 148) == JQ_NAV_FIDGETS);
    assert(jq_nav_menu_hit(160, 148) == JQ_NAV_CONFIGS);
    assert(jq_nav_menu_hit(52, 112) == JQ_NAV_AGENDA);  /* rotulo toca */
    assert(jq_nav_menu_hit(160, 184) == JQ_NAV_CONFIGS);/* rotulo toca */
    assert(jq_nav_menu_hit(116, 212) == JQ_NAV_HOME);   /* bolinha voltar */
    assert(jq_nav_menu_hit(116, 228) == JQ_NAV_HOME);   /* toque generoso */
    assert(jq_nav_menu_hit(84, 212) == JQ_NAV_NONE);    /* sem pilula larga */
    assert(jq_nav_menu_hit(116, 130) == JQ_NAV_NONE);   /* meio da grade */
    assert(jq_nav_menu_hit(84, 76) == JQ_NAV_NONE);     /* entre bolinhas */
    assert(jq_nav_back(1) == JQ_NAV_MENU);
    assert(jq_nav_back(0) == JQ_NAV_HOME);
    /* toque leve no BOOT: <250 ms alterna, >=250 ms e fala */
    assert(jq_boot_decide(0, JQ_PAGE_HOME, 0, 0, 0) == JQ_BOOT_SLEEP);
    assert(jq_boot_decide(249, JQ_PAGE_HOME, 0, 0, 0) == JQ_BOOT_SLEEP);
    assert(jq_boot_decide(250, JQ_PAGE_HOME, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(2000, JQ_PAGE_HOME, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(-1, JQ_PAGE_HOME, 0, 0, 0) == JQ_BOOT_NONE);
    /* telas calmas apagam: Home/Menu/Configs e subpaginas */
    assert(jq_boot_decide(100, JQ_PAGE_MENU, 0, 0, 0) == JQ_BOOT_SLEEP);
    assert(jq_boot_decide(100, JQ_PAGE_CONFIGS, 0, 0, 0) == JQ_BOOT_SLEEP);
    assert(jq_boot_decide(100, JQ_PAGE_WIFI, 0, 0, 0) == JQ_BOOT_SLEEP);
    assert(jq_boot_decide(100, JQ_PAGE_AGENDA, 0, 0, 0) == JQ_BOOT_SLEEP);
    assert(jq_boot_decide(100, JQ_PAGE_LUZES, 0, 0, 0) == JQ_BOOT_SLEEP);
    assert(jq_boot_decide(100, JQ_PAGE_CLIMA, 0, 0, 0) == JQ_BOOT_SLEEP);
    assert(jq_boot_decide(100, JQ_PAGE_CUIDAR, 0, 0, 0) == JQ_BOOT_SLEEP);
    assert(jq_boot_decide(100, JQ_PAGE_NAVEGACAO, 0, 0, 0) == JQ_BOOT_SLEEP);
    /* dormindo acorda: sono/AOD do renderer ou painel do SDK */
    assert(jq_boot_decide(100, JQ_PAGE_SONO, 0, 0, 0) == JQ_BOOT_WAKE);
    assert(jq_boot_decide(100, JQ_PAGE_AOD, 0, 0, 0) == JQ_BOOT_WAKE);
    assert(jq_boot_decide(100, JQ_PAGE_HOME, 1, 0, 0) == JQ_BOOT_WAKE);
    assert(jq_boot_decide(100, JQ_PAGE_BOLINHA, 1, 0, 0) == JQ_BOOT_WAKE);
    /* segurar dormindo e fala, nao so acorda */
    assert(jq_boot_decide(250, JQ_PAGE_SONO, 1, 0, 0) == JQ_BOOT_NONE);
    /* conversa/fidget/jogo/cena/carregamento nao apagam no toque */
    assert(jq_boot_decide(100, JQ_PAGE_ESCUTA, 0, 0, 1) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_RESPONDENDO, 0, 0, 1) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_HOME, 0, 0, 1) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_BOLHA, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_APERTAR, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_ZIPER, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_DINO, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_BRINCAR, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_ESTUDAR, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_COMER, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_BANHO, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_DORMIR, 0, 0, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_CARREGANDO, 0, 0, 0) == JQ_BOOT_NONE);
    /* pareamento/menu/senha/app/video tomam o botao */
    assert(jq_boot_decide(100, JQ_PAGE_HOME, 0, 1, 0) == JQ_BOOT_NONE);
    assert(jq_boot_decide(100, JQ_PAGE_SONO, 1, 1, 0) == JQ_BOOT_NONE);
    /* SONO/AOD pedem sono de verdade ao SDK (auditoria 30/12/2026):
     * so nessas telas, fora de conversa, e sem repetir ja dormindo */
    assert(jq_sleep_request(JQ_PAGE_SONO, 0, 0) == 1);
    assert(jq_sleep_request(JQ_PAGE_AOD, 0, 0) == 1);
    assert(jq_sleep_request(JQ_PAGE_HOME, 0, 0) == 0);
    assert(jq_sleep_request(JQ_PAGE_BOLINHA, 0, 0) == 0);
    assert(jq_sleep_request(JQ_PAGE_SONO, 1, 0) == 0);
    assert(jq_sleep_request(JQ_PAGE_SONO, 0, 1) == 0);
    /* redesenho sob demanda: estatica por assinatura, animada por
     * balde de 80 ms (12,5 fps), resto parcial do SDK */
    assert(jq_redraw_decide(JQ_REDRAW_KIND_STATIC, 7, 7, 0, 0, 0)
           == JQ_REDRAW_SKIP);
    assert(jq_redraw_decide(JQ_REDRAW_KIND_STATIC, 8, 7, 0, 0, 0)
           == JQ_REDRAW_FULL);
    assert(jq_redraw_decide(JQ_REDRAW_KIND_STATIC, 7, 7, 0, 0, 1)
           == JQ_REDRAW_FULL);
    assert(jq_redraw_decide(JQ_REDRAW_KIND_ANIMATED, 0, 0, 5, 5, 0)
           == JQ_REDRAW_SKIP);
    assert(jq_redraw_decide(JQ_REDRAW_KIND_ANIMATED, 0, 0, 6, 5, 0)
           == JQ_REDRAW_FULL);
    assert(jq_redraw_decide(JQ_REDRAW_KIND_ANIMATED, 0, 0, 5, 5, 1)
           == JQ_REDRAW_FULL);
    assert(jq_redraw_decide(JQ_REDRAW_KIND_PARTIAL, 0, 0, 5, 5, 0)
           == JQ_REDRAW_PARTIAL);
    assert(jq_redraw_decide(JQ_REDRAW_KIND_PARTIAL, 9, 1, 6, 5, 1)
           == JQ_REDRAW_PARTIAL);
    puts("test_status: OK");
    return 0;
}
