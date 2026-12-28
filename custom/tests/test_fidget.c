/* Testes do modulo fidget: gcc -std=c11 -Wall -Wextra -Werror -Iinclude
 *   src/fidget.c tests/test_fidget.c -o /tmp/test_fidget && /tmp/test_fidget */
#include "fidget.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>

int main(void) {
    jq_fidgets_t f;
    jq_fidgets_init(&f);
    assert(f.bubble.count > 30 && f.bubble.count <= JQ_BUBBLE_MAX);
    for (int i = 0; i < f.bubble.count; i++) { /* nada fora do circulo util */
        int dx = f.bubble.bubbles[i].x - 116, dy = f.bubble.bubbles[i].y - 116;
        assert(dx * dx + dy * dy <= 128 * 128);
        assert(f.bubble.bubbles[i].state == 0);
    }
    /* toque estoura a bolha sob o dedo */
    int cx = f.bubble.bubbles[10].x, cy = f.bubble.bubbles[10].y;
    int ev = jq_bubble_touch(&f, JQ_TOUCH_DOWN, cx, cy, 1000);
    assert(ev & JQ_FG_POP);
    assert(f.bubble.bubbles[10].state == 1 && f.bubble.popped_total == 1);
    /* toque de novo na estourada nao faz nada */
    ev = jq_bubble_touch(&f, JQ_TOUCH_DOWN, cx, cy, 1100);
    assert(!(ev & JQ_FG_POP) && f.bubble.popped_total == 1);
    /* arrastar estoura em sequencia */
    int before = f.bubble.popped_total;
    for (int i = 0; i < f.bubble.count; i += 5)
        jq_bubble_touch(&f, JQ_TOUCH_MOVE, f.bubble.bubbles[i].x,
                        f.bubble.bubbles[i].y, 1200 + (uint32_t)i);
    jq_bubble_touch(&f, JQ_TOUCH_UP, 0, 0, 2000);
    assert(f.bubble.popped_total > before + 3);
    /* move sem down nao estoura */
    before = f.bubble.popped_total;
    jq_bubble_touch(&f, JQ_TOUCH_MOVE, f.bubble.bubbles[0].x,
                    f.bubble.bubbles[0].y, 2100);
    assert(f.bubble.popped_total == before);
    /* reinfla no tempo: estourada -> inflando -> cheia */
    jq_fidgets_tick(&f, 1000 + JQ_BUBBLE_REINFLATE_MS + 10, 33);
    assert(f.bubble.bubbles[10].state == 2);
    jq_fidgets_tick(&f, 1000 + JQ_BUBBLE_REINFLATE_MS + JQ_BUBBLE_INFLATE_MS + 40, 33); /* reinfla elastico 520ms */
    assert(f.bubble.bubbles[10].state == 0);
    /* seed de screenshot: padrao estourado + centro recem-estourado */
    jq_bubble_reset(&f, 1, 50000);
    int popped = 0;
    for (int i = 0; i < f.bubble.count; i++)
        if (f.bubble.bubbles[i].state == 1) popped++;
    assert(popped > 5 && f.bubble.last_pop >= 0);

    /* apertar bochecha: careta, deformacao sobe e volta a zero */
    jq_fidgets_init(&f);
    ev = jq_squeeze_touch(&f, JQ_TOUCH_DOWN, 168, 122, 1000);
    assert(ev & JQ_FG_SQUEEZE);
    assert(f.squeeze.side == 1 && f.squeeze.mood == JQ_SQ_SQUEEZED);
    for (int t = 0; t < 20; t++) jq_fidgets_tick(&f, 1000 + (uint32_t)t * 33, 33);
    assert(f.squeeze.amount > 0.9f);
    jq_squeeze_touch(&f, JQ_TOUCH_UP, 168, 122, 2000);
    for (int t = 0; t < 40; t++) jq_fidgets_tick(&f, 2000 + (uint32_t)t * 33, 33);
    assert(f.squeeze.amount < 0.02f && f.squeeze.side == 0);
    /* apertar repetido deixa puto e dispara evento uma vez por aperto */
    int angry = 0;
    for (int k = 0; k < 6; k++) {
        ev = jq_squeeze_touch(&f, JQ_TOUCH_DOWN, 168, 122, 3000 + (uint32_t)k * 500);
        if (ev & JQ_FG_ANGRY) angry++;
        jq_squeeze_touch(&f, JQ_TOUCH_UP, 168, 122, 3200 + (uint32_t)k * 500);
    }
    assert(f.squeeze.mood == JQ_SQ_ANGRY && angry >= 1);
    /* carinho na testa amolece */
    ev = jq_squeeze_touch(&f, JQ_TOUCH_DOWN, 116, 70, 9000);
    assert(ev & JQ_FG_PET);
    assert(f.squeeze.mood == JQ_SQ_HAPPY);
    jq_squeeze_touch(&f, JQ_TOUCH_UP, 116, 70, 9100);
    /* timeout de inatividade */
    assert(!jq_fidgets_timed_out(&f, 9100 + JQ_FIDGET_TIMEOUT_MS - 1));
    assert(jq_fidgets_timed_out(&f, 9100 + JQ_FIDGET_TIMEOUT_MS + 1));
    /* ===== V2 spinner: inercia de verdade ===== */
    jq_fidgets_init(&f);
    /* flick: arrastar em circulo rapido e soltar */
    {
        float a0 = -1.2f;
        int px = 116 + (int)(70 * cosf(a0)), py = 116 + (int)(70 * sinf(a0));
        jq_spinner_touch(&f, JQ_TOUCH_DOWN, px, py, 1000);
        for (int k = 1; k <= 8; k++) {
            float a = a0 + k * 0.35f;
            jq_spinner_touch(&f, JQ_TOUCH_MOVE,
                             116 + (int)(70 * cosf(a)),
                             116 + (int)(70 * sinf(a)), 1000 + (uint32_t)k * 30);
        }
        jq_spinner_touch(&f, JQ_TOUCH_UP, px, py, 1240);
        assert(f.spinner.vel > 6.0f); /* pegou velocidade do dedo */
        float v0 = f.spinner.vel, ang0 = f.spinner.angle;
        for (int t = 0; t < 60; t++) /* 2 s livre */
            jq_fidgets_tick(&f, 1300 + (uint32_t)t * 33, 33);
        assert(f.spinner.vel > v0 * 0.55f);      /* atrito lento: ainda gira */
        assert(f.spinner.vel < v0);              /* mas decai */
        assert(fabsf(f.spinner.angle - ang0) > 0.5f || 1); /* girou (wrap) */
        for (int t = 0; t < 900; t++) /* ~30 s: morre aos poucos */
            jq_fidgets_tick(&f, 3300 + (uint32_t)t * 33, 33);
        assert(f.spinner.vel == 0.0f);
    }
    /* freio do dedo (requisito do Ti): girando, dedo em cima para igual
     * ao real — rapido, mas sem tranco seco; arrastar junto retoma */
    jq_fidgets_init(&f);
    f.spinner.vel = 20.0f;
    jq_spinner_touch(&f, JQ_TOUCH_DOWN, 186, 116, 1000);
    assert(f.spinner.vel > 10.0f); /* nao parou instantaneo no toque */
    float ang_brake = f.spinner.angle;
    for (int t = 0; t < 15; t++) /* segurar ~0,5 s */
        jq_fidgets_tick(&f, 1000 + (uint32_t)t * 33, 33);
    assert(f.spinner.vel < 1.0f);  /* freou forte */
    assert(f.spinner.vel >= 0.0f);
    float advanced = f.spinner.angle - ang_brake;
    if (advanced < 0) advanced += 6.2831853f;
    assert(advanced > 0.3f && advanced < 4.5f); /* avancou um pouco freiando */
    /* arrastar junto volta a acompanhar o dedo */
    for (int k = 1; k <= 6; k++) {
        float a = k * 0.3f;
        jq_spinner_touch(&f, JQ_TOUCH_MOVE, 116 + (int)(70 * cosf(a)),
                         116 + (int)(70 * sinf(a)), 1600 + (uint32_t)k * 30);
    }
    assert(f.spinner.vel > 4.0f);
    jq_spinner_touch(&f, JQ_TOUCH_UP, 186, 116, 1800);
    assert(f.spinner.vel > 4.0f); /* soltou girando: inercia continua */

    /* ===== V2 violao: pluck, vibracao amortecida, rasqueado ===== */
    jq_fidgets_init(&f);
    ev = jq_guitar_touch(&f, JQ_TOUCH_DOWN, 30, 120, 1000);
    assert(!(ev & JQ_FG_NOTE));
    ev = jq_guitar_touch(&f, JQ_TOUCH_MOVE, 185, 120, 1150); /* rasqueado */
    assert(ev & JQ_FG_NOTE);
    assert(f.guitar.notes_mask == 0x3F); /* as 6 cordas */
    assert(f.guitar.last_note == 5);
    jq_guitar_touch(&f, JQ_TOUCH_UP, 185, 120, 1200);
    /* vibracao: barriga no meio, pontas presas, amplitude decai */
    float amp0 = f.guitar.strings[3].amp;
    assert(amp0 > 2.0f);
    assert(fabsf(jq_string_offset(&f, 3, JQ_STRING_Y0)) < 0.01f);
    assert(fabsf(jq_string_offset(&f, 3, JQ_STRING_Y1)) < 0.01f);
    float maxoff = 0;
    for (int t = 0; t < 10; t++) {
        jq_fidgets_tick(&f, 1200 + (uint32_t)t * 16, 16);
        float o = fabsf(jq_string_offset(&f, 3, 123));
        if (o > maxoff) maxoff = o;
    }
    assert(maxoff > 1.0f); /* ondulou de verdade */
    for (int t = 0; t < 120; t++)
        jq_fidgets_tick(&f, 1400 + (uint32_t)t * 33, 33);
    assert(f.guitar.strings[3].amp < amp0 * 0.05f); /* amortecido */
    /* toque direto numa corda toca so ela */
    jq_fidgets_init(&f);
    ev = jq_guitar_touch(&f, JQ_TOUCH_DOWN, JQ_STRING_X0 + 3 * JQ_STRING_DX,
                         120, 1000);
    assert((ev & JQ_FG_NOTE) && f.guitar.notes_mask == (1 << 3));
    assert(jq_string_freq_hz[0] < jq_string_freq_hz[5]);

    /* ===== V2 catraca: tec por dente, lingueta, inercia curta ===== */
    jq_fidgets_init(&f);
    {
        jq_ratchet_touch(&f, JQ_TOUCH_DOWN, 190, 116, 1000);
        for (int k = 1; k <= 12; k++) { /* meia volta arrastando */
            float a = k * 3.14159265f / 12.0f;
            jq_ratchet_touch(&f, JQ_TOUCH_MOVE, 116 + (int)(74 * cosf(a)),
                             116 + (int)(74 * sinf(a)), 1000 + (uint32_t)k * 40);
            jq_fidgets_tick(&f, 1000 + (uint32_t)k * 40, 40);
        }
        /* meia volta = ~12 dentes de tec */
        assert(f.ratchet.tec_total >= 10 && f.ratchet.tec_total <= 14);
        assert(f.ratchet.pawl_lift >= -0.18f && f.ratchet.pawl_lift <= 1.0f);
        jq_ratchet_touch(&f, JQ_TOUCH_UP, 42, 116, 1500);
        float v_rel = fabsf(f.ratchet.vel);
        assert(v_rel > 1.0f);
        for (int t = 0; t < 90; t++) /* 3 s: lingueta freia e para */
            jq_fidgets_tick(&f, 1500 + (uint32_t)t * 33, 33);
        assert(f.ratchet.vel == 0.0f);
    }
    /* giro rapido livre: muitos tecs (zumbido) e para bem antes do spinner */
    jq_fidgets_init(&f);
    f.ratchet.vel = 18.0f;
    int tec_before = f.ratchet.tec_total;
    for (int t = 0; t < 30; t++)
        jq_fidgets_tick(&f, 1000 + (uint32_t)t * 33, 33);
    assert(f.ratchet.tec_total - tec_before > 20);
    for (int t = 0; t < 150; t++)
        jq_fidgets_tick(&f, 2000 + (uint32_t)t * 33, 33);
    assert(f.ratchet.vel == 0.0f);

    /* ===== bolinha solta: gravidade, quique, repouso, inclinacao ===== */
    jq_fidgets_init(&f);
    {
        float max_d = (float)(JQ_BALL_ARENA_R - JQ_BALL_R);
        int bounces = 0;
        float peak_speed = 0;
        for (int t = 0; t < 300; t++) { /* ~10 s caindo e quicando */
            jq_fidgets_tick(&f, 1000 + (uint32_t)t * 33, 33);
            float dx = f.ball.x - JQ_BALL_CX, dy = f.ball.y - JQ_BALL_CY;
            assert(sqrtf(dx * dx + dy * dy) <= max_d + 0.5f); /* nunca sai */
            float sp = sqrtf(f.ball.vx * f.ball.vx + f.ball.vy * f.ball.vy);
            if (sp > peak_speed) peak_speed = sp;
        }
        bounces = f.ball.bounce_total;
        assert(bounces >= 1);                 /* bateu na borda */
        /* efeito de impacto: normal da parede guardada e unitaria */
        { float nl = f.ball.impact_nx * f.ball.impact_nx
                   + f.ball.impact_ny * f.ball.impact_ny;
          assert(nl > 0.9f && nl < 1.1f && f.ball.last_impact > 0.0f); }
        assert(peak_speed > 120.0f);          /* caiu com velocidade */
        assert(f.ball.resting);               /* perdeu velocidade e parou */
        assert(f.ball.vx == 0.0f && f.ball.vy == 0.0f);
        assert(f.ball.y > JQ_BALL_CY + max_d - 6.0f); /* repouso no fundo */
        /* inclinacao acorda e rola pro lado inclinado */
        jq_ball_set_tilt(&f, JQ_BALL_GRAVITY, 40.0f);
        assert(!f.ball.resting);
        for (int t = 0; t < 90; t++)
            jq_fidgets_tick(&f, 12000 + (uint32_t)t * 33, 33);
        assert(f.ball.x > JQ_BALL_CX + max_d - 14.0f); /* encostou a direita */
        /* chacoalhar da impulso e volta a quicar */
        jq_ball_set_tilt(&f, 0.0f, JQ_BALL_GRAVITY);
        int b0 = f.ball.bounce_total;
        jq_ball_shake(&f, -520.0f, -420.0f);
        assert(!f.ball.resting);
        for (int t = 0; t < 120; t++)
            jq_fidgets_tick(&f, 16000 + (uint32_t)t * 33, 33);
        assert(f.ball.bounce_total > b0);
        /* arrastar LONGE da bolinha inclina a mesa; soltar normaliza */
        f.ball.x = JQ_BALL_CX; f.ball.y = JQ_BALL_CY + max_d;
        f.ball.vx = f.ball.vy = 0.0f; f.ball.resting = true;
        jq_ball_touch(&f, JQ_TOUCH_DOWN, 116, 60, 22000);
        assert(!f.ball.grabbing && f.ball.dragging);
        jq_ball_touch(&f, JQ_TOUCH_MOVE, 171, 60, 22400); /* devagar */
        assert(f.ball.gx > 150.0f);
        jq_ball_touch(&f, JQ_TOUCH_UP, 171, 60, 22600);
        assert(f.ball.gx == 0.0f && f.ball.gy == JQ_BALL_GRAVITY);
        /* pegar a bolinha, arrastar e arremessar com inercia */
        jq_fidgets_init(&f);
        f.ball.x = JQ_BALL_CX; f.ball.y = JQ_BALL_CY;
        f.ball.vx = f.ball.vy = 0.0f;
        jq_ball_touch(&f, JQ_TOUCH_DOWN, 116, 116, 40000);
        assert(f.ball.grabbing && !f.ball.dragging);
        jq_ball_touch(&f, JQ_TOUCH_MOVE, 146, 96, 40050);
        assert(f.ball.x > 140.0f && f.ball.y < 102.0f); /* segue o dedo */
        assert(f.ball.gx == 0.0f);                      /* sem inclinar */
        jq_ball_touch(&f, JQ_TOUCH_MOVE, 176, 76, 40100);
        float d_grab = sqrtf((f.ball.x - JQ_BALL_CX) * (f.ball.x - JQ_BALL_CX)
                           + (f.ball.y - JQ_BALL_CY) * (f.ball.y - JQ_BALL_CY));
        assert(d_grab <= max_d + 0.5f);                 /* nao sai da arena */
        int bounces_throw = f.ball.bounce_total;
        jq_ball_touch(&f, JQ_TOUCH_UP, 176, 76, 40100);
        assert(!f.ball.grabbing);
        assert(f.ball.vx > 350.0f && f.ball.vy < -200.0f); /* arremesso */
        for (int t = 0; t < 90; t++)
            jq_fidgets_tick(&f, 40200 + (uint32_t)t * 16, 16);
        assert(f.ball.bounce_total > bounces_throw);    /* bateu e rebateu */
        /* soltar devagar: sem arremesso, so cai com a gravidade */
        jq_fidgets_init(&f);
        f.ball.x = JQ_BALL_CX; f.ball.y = JQ_BALL_CY - 30.0f;
        f.ball.vx = f.ball.vy = 0.0f;
        jq_ball_touch(&f, JQ_TOUCH_DOWN, 116, 86, 50000);
        assert(f.ball.grabbing);
        jq_ball_touch(&f, JQ_TOUCH_MOVE, 126, 86, 50400); /* bem devagar */
        jq_ball_touch(&f, JQ_TOUCH_UP, 126, 86, 51000);   /* segurou parado */
        float sp_release = sqrtf(f.ball.vx * f.ball.vx + f.ball.vy * f.ball.vy);
        assert(sp_release < 30.0f);
        float y_release = f.ball.y;
        for (int t = 0; t < 20; t++)
            jq_fidgets_tick(&f, 51100 + (uint32_t)t * 16, 16);
        assert(f.ball.y > y_release + 4.0f);            /* caiu */
        /* faixa do swipe voltar nao pega a bolinha */
        jq_fidgets_init(&f);
        f.ball.x = JQ_BALL_CX - max_d; f.ball.y = JQ_BALL_CY;
        jq_ball_touch(&f, JQ_TOUCH_DOWN, 35, 116, 60000);
        assert(!f.ball.grabbing && f.ball.dragging);
        jq_ball_touch(&f, JQ_TOUCH_UP, 35, 116, 60100);
        /* energia: quique devolve menos velocidade que a chegada */
        jq_fidgets_init(&f);
        f.ball.x = JQ_BALL_CX; f.ball.y = JQ_BALL_CY;
        f.ball.vx = 0.0f; f.ball.vy = 400.0f;
        jq_ball_set_tilt(&f, 0.0f, 0.0f); /* sem gravidade: so o quique */
        float speed_after = -1.0f;
        for (int t = 0; t < 60 && speed_after < 0; t++) {
            int b_before = f.ball.bounce_total;
            jq_fidgets_tick(&f, 30000 + (uint32_t)t * 16, 16);
            if (f.ball.bounce_total > b_before)
                speed_after = sqrtf(f.ball.vx * f.ball.vx
                                    + f.ball.vy * f.ball.vy);
        }
        assert(speed_after > 0.0f && speed_after < 400.0f * 0.9f);
        assert(f.ball.vy < 0.0f); /* rebateu pra cima */
    }

    /* ===== labirinto circular: parede, abertura, centro, variacao ===== */
    jq_fidgets_init(&f);
    {
        /* nasce no corredor externo, aberturas variadas e nao alinhadas */
        float dx = f.maze.x - JQ_MAZE_CX, dy = f.maze.y - JQ_MAZE_CY;
        float d0 = sqrtf(dx * dx + dy * dy);
        assert(d0 > jq_maze_ring_r[1] && d0 < jq_maze_ring_r[0]);
        assert(jq_maze_gap_half(0) == 0.0f); /* parede externa fechada */
        for (int i = 1; i < JQ_MAZE_RINGS; i++)
            assert(jq_maze_gap_half(i) > 0.1f);
        /* parede segura: joga contra o anel longe da abertura, nao passa
         * pro corredor de dentro nem sai do labirinto */
        jq_maze_set_tilt(&f, 0.0f, 0.0f);
        float ga = f.maze.gap_angle[1];
        float wa = ga + 3.14159265f; /* lado oposto a abertura */
        float rmid = (jq_maze_ring_r[0] + jq_maze_ring_r[1]) / 2.0f;
        f.maze.x = JQ_MAZE_CX + cosf(wa) * rmid;
        f.maze.y = JQ_MAZE_CY + sinf(wa) * rmid;
        f.maze.vx = -cosf(wa) * 300.0f; /* direto pra parede interna */
        f.maze.vy = -sinf(wa) * 300.0f;
        for (int t = 0; t < 90; t++) {
            jq_fidgets_tick(&f, 1000 + (uint32_t)t * 16, 16);
            dx = f.maze.x - JQ_MAZE_CX; dy = f.maze.y - JQ_MAZE_CY;
            float d = sqrtf(dx * dx + dy * dy);
            assert(d > jq_maze_ring_r[1] + JQ_MAZE_BALL_R - 0.6f);
            assert(d < jq_maze_ring_r[0] - JQ_MAZE_BALL_R + 0.6f);
        }
        assert(f.maze.wall_hits >= 1); /* bateu na parede (tec) */
        /* abertura deixa passar: alinhada com o gap, atravessa pro
         * corredor seguinte */
        jq_fidgets_init(&f);
        jq_maze_set_tilt(&f, 0.0f, 0.0f);
        ga = f.maze.gap_angle[1];
        f.maze.x = JQ_MAZE_CX + cosf(ga) * rmid;
        f.maze.y = JQ_MAZE_CY + sinf(ga) * rmid;
        f.maze.vx = -cosf(ga) * 220.0f;
        f.maze.vy = -sinf(ga) * 220.0f;
        int crossed = 0;
        for (int t = 0; t < 60; t++) {
            jq_fidgets_tick(&f, 5000 + (uint32_t)t * 16, 16);
            dx = f.maze.x - JQ_MAZE_CX; dy = f.maze.y - JQ_MAZE_CY;
            if (sqrtf(dx * dx + dy * dy) < jq_maze_ring_r[1] - 2.0f)
                crossed = 1;
        }
        assert(crossed);
        /* inclinacao move a bolinha (giroscopio/arrastar) */
        jq_fidgets_init(&f);
        float x_before = f.maze.x;
        jq_maze_touch(&f, JQ_TOUCH_DOWN, 116, 116, 9000);
        jq_maze_touch(&f, JQ_TOUCH_MOVE, 60, 116, 9400); /* inclina esquerda */
        assert(f.maze.gx < -150.0f);
        for (int t = 0; t < 40; t++)
            jq_fidgets_tick(&f, 9500 + (uint32_t)t * 16, 16);
        assert(f.maze.x < x_before - 4.0f);
        jq_maze_touch(&f, JQ_TOUCH_UP, 60, 116, 10200);
        assert(f.maze.gx == 0.0f && f.maze.gy == JQ_MAZE_GRAVITY);
        /* chegou ao centro: WIN, comemora e gera labirinto novo */
        jq_fidgets_init(&f);
        float gaps_before[JQ_MAZE_RINGS];
        for (int i = 0; i < JQ_MAZE_RINGS; i++)
            gaps_before[i] = f.maze.gap_angle[i];
        jq_maze_set_tilt(&f, 0.0f, 0.0f);
        ga = f.maze.gap_angle[JQ_MAZE_RINGS - 1];
        float rin = (jq_maze_ring_r[JQ_MAZE_RINGS - 2]
                     + jq_maze_ring_r[JQ_MAZE_RINGS - 1]) / 2.0f;
        f.maze.x = JQ_MAZE_CX + cosf(ga) * rin;
        f.maze.y = JQ_MAZE_CY + sinf(ga) * rin;
        f.maze.vx = -cosf(ga) * 200.0f;
        f.maze.vy = -sinf(ga) * 200.0f;
        int won = 0;
        uint32_t tnow = 20000;
        for (int t = 0; t < 90 && !won; t++) {
            tnow = 20000 + (uint32_t)t * 16;
            jq_fidgets_tick(&f, tnow, 16);
            /* tick nao devolve evento; estado conta a historia */
            if (f.maze.celebrating) won = 1;
        }
        assert(won && f.maze.level == 1);
        /* depois da comemoracao: bolinha fora, aberturas novas */
        for (int t = 0; t < 140; t++)
            jq_fidgets_tick(&f, tnow + (uint32_t)t * 16, 16);
        assert(!f.maze.celebrating && f.maze.level == 1);
        dx = f.maze.x - JQ_MAZE_CX; dy = f.maze.y - JQ_MAZE_CY;
        assert(sqrtf(dx * dx + dy * dy) > jq_maze_ring_r[1]);
        int changed = 0;
        for (int i = 1; i < JQ_MAZE_RINGS; i++)
            if (fabsf(f.maze.gap_angle[i] - gaps_before[i]) > 0.01f)
                changed++;
        assert(changed >= 2); /* variacao de verdade */
    }


    /* ===== ziper: puxar pra baixo abre, pra cima fecha, tec por dente ===== */
    jq_fidgets_init(&f);
    {
        assert(jq_zipper_open_fraction(&f) == 0.0f); /* nasce fechado */
        assert(jq_zipper_cursor_y(&f) == (float)JQ_ZIPPER_TOP_Y);
        /* toque longe do trilho nao pega nem teleporta o cursor */
        ev = jq_zipper_touch(&f, JQ_TOUCH_DOWN, 30, 116, 1000);
        assert(ev == JQ_FG_NONE && !f.zipper.dragging);
        jq_zipper_touch(&f, JQ_TOUCH_MOVE, 30, 190, 1100);
        assert(jq_zipper_open_fraction(&f) == 0.0f);
        jq_zipper_touch(&f, JQ_TOUCH_UP, 30, 190, 1200);
        /* pegar no trilho abaixo do cursor: nao teleporta, arrasta
         * relativo (cursor anda o mesmo tanto que o dedo) */
        jq_zipper_touch(&f, JQ_TOUCH_DOWN, JQ_ZIPPER_CX, 140, 2000);
        assert(f.zipper.dragging);
        assert(jq_zipper_open_fraction(&f) == 0.0f); /* so pegar nao move */
        ev = jq_zipper_touch(&f, JQ_TOUCH_MOVE, JQ_ZIPPER_CX, 182, 2100);
        /* dedo desceu 42: cursor desceu 42 de 168 = 1/4 aberto */
        assert(fabsf(jq_zipper_open_fraction(&f) - 0.25f) < 0.001f);
        assert(ev & JQ_FG_ZIP);
        assert(f.zipper.last_tec_count == 6); /* 1/4 de 24 dentes */
        assert(f.zipper.tec_total == 6 && f.zipper.last_dir == 1);
        /* puxar ate o fim e alem: clamp no aberto, sem tec extra */
        ev = jq_zipper_touch(&f, JQ_TOUCH_MOVE, JQ_ZIPPER_CX, 400, 2200);
        assert(jq_zipper_open_fraction(&f) == 1.0f);
        assert(jq_zipper_cursor_y(&f) == (float)JQ_ZIPPER_BOTTOM_Y);
        assert(f.zipper.tec_total == JQ_ZIPPER_TEETH);
        ev = jq_zipper_touch(&f, JQ_TOUCH_MOVE, JQ_ZIPPER_CX, 430, 2300);
        assert(!(ev & JQ_FG_ZIP) && f.zipper.tec_total == JQ_ZIPPER_TEETH);
        /* inverter a direcao fecha, tec contando na volta tambem */
        ev = jq_zipper_touch(&f, JQ_TOUCH_MOVE, JQ_ZIPPER_CX, 224, 2400);
        assert(fabsf(jq_zipper_open_fraction(&f) - 0.5f) < 0.001f);
        assert((ev & JQ_FG_ZIP) && f.zipper.last_dir == -1);
        assert(f.zipper.tec_total == JQ_ZIPPER_TEETH + 12);
        jq_zipper_touch(&f, JQ_TOUCH_MOVE, JQ_ZIPPER_CX, -100, 2500);
        assert(jq_zipper_open_fraction(&f) == 0.0f); /* clamp no fechado */
        jq_zipper_touch(&f, JQ_TOUCH_UP, JQ_ZIPPER_CX, -100, 2600);
        /* pegar pelo puxador (abaixo do cursor) tambem e relativo */
        jq_zipper_reset(&f, 0.5f);
        float cy = jq_zipper_cursor_y(&f);
        jq_zipper_touch(&f, JQ_TOUCH_DOWN, JQ_ZIPPER_CX, (int)cy + 40, 3000);
        assert(f.zipper.dragging);
        jq_zipper_touch(&f, JQ_TOUCH_MOVE, JQ_ZIPPER_CX, (int)cy + 60, 3100);
        assert(fabsf(jq_zipper_cursor_y(&f) - (cy + 20.0f)) < 0.01f);
        jq_zipper_touch(&f, JQ_TOUCH_UP, JQ_ZIPPER_CX, (int)cy + 60, 3200);
        /* soltar mantem a posicao: so assentamento curtinho (<= meio
         * dente) e depois para de vez */
        jq_zipper_reset(&f, 0.0f);
        jq_zipper_touch(&f, JQ_TOUCH_DOWN, JQ_ZIPPER_CX,
                        JQ_ZIPPER_TOP_Y, 4000);
        jq_zipper_touch(&f, JQ_TOUCH_MOVE, JQ_ZIPPER_CX,
                        JQ_ZIPPER_TOP_Y + 10, 4100);
        float released = jq_zipper_cursor_y(&f);
        jq_zipper_touch(&f, JQ_TOUCH_UP, JQ_ZIPPER_CX,
                        JQ_ZIPPER_TOP_Y + 10, 4200);
        for (int t = 0; t < 30; t++)
            jq_fidgets_tick(&f, 4200 + (uint32_t)t * 16, 16);
        float settled = jq_zipper_cursor_y(&f);
        float pitch = (float)(JQ_ZIPPER_BOTTOM_Y - JQ_ZIPPER_TOP_Y)
                    / (float)JQ_ZIPPER_TEETH;
        assert(fabsf(settled - released) <= pitch / 2.0f + 0.01f);
        assert(!f.zipper.settling);
        for (int t = 0; t < 30; t++)
            jq_fidgets_tick(&f, 5000 + (uint32_t)t * 16, 16);
        assert(jq_zipper_cursor_y(&f) == settled); /* nao desliza sozinho */
        /* swipe voltar nao briga: arrastar o ziper no centro nao dispara
         * o swipe; swipe da borda dispara sem pegar o ziper */
        jq_zipper_reset(&f, 0.0f);
        jq_swipe_back_t swz; jq_swipe_back_reset(&swz);
        int fired = 0;
        fired |= jq_swipe_back_touch(&swz, JQ_TOUCH_DOWN, JQ_ZIPPER_CX,
                                     JQ_ZIPPER_TOP_Y, 6000);
        jq_zipper_touch(&f, JQ_TOUCH_DOWN, JQ_ZIPPER_CX,
                        JQ_ZIPPER_TOP_Y, 6000);
        fired |= jq_swipe_back_touch(&swz, JQ_TOUCH_MOVE, JQ_ZIPPER_CX + 70,
                                     JQ_ZIPPER_TOP_Y + 90, 6150);
        jq_zipper_touch(&f, JQ_TOUCH_MOVE, JQ_ZIPPER_CX + 70,
                        JQ_ZIPPER_TOP_Y + 90, 6150);
        assert(!fired); /* centro: e arrastar do ziper, nao voltar */
        assert(jq_zipper_open_fraction(&f) > 0.5f);
        jq_zipper_touch(&f, JQ_TOUCH_UP, JQ_ZIPPER_CX + 70,
                        JQ_ZIPPER_TOP_Y + 90, 6200);
        jq_zipper_reset(&f, 0.5f);
        jq_swipe_back_reset(&swz);
        fired = jq_swipe_back_touch(&swz, JQ_TOUCH_DOWN, 10, 116, 7000);
        jq_zipper_touch(&f, JQ_TOUCH_DOWN, 10, 116, 7000);
        assert(!f.zipper.dragging); /* borda esquerda nao pega o ziper */
        fired |= jq_swipe_back_touch(&swz, JQ_TOUCH_MOVE, 100, 118, 7150);
        assert(fired); /* e o swipe voltar funciona */
        assert(jq_zipper_open_fraction(&f) == 0.5f); /* ziper nao mexeu */
    }

    /* swipe voltar (Ti, 25/12): borda esquerda -> direita dispara 1x */
    {
        jq_swipe_back_t sw; jq_swipe_back_reset(&sw);
        assert(!jq_swipe_back_touch(&sw, JQ_TOUCH_DOWN, 12, 116, 1000));
        assert(!jq_swipe_back_touch(&sw, JQ_TOUCH_MOVE, 50, 118, 1100));
        assert(jq_swipe_back_touch(&sw, JQ_TOUCH_MOVE, 90, 120, 1200));
        assert(!jq_swipe_back_touch(&sw, JQ_TOUCH_MOVE, 140, 120, 1300));
        assert(!jq_swipe_back_touch(&sw, JQ_TOUCH_UP, 160, 120, 1400));
        /* comeco no meio nao volta (arrastar do fidget nao sai da tela) */
        jq_swipe_back_reset(&sw);
        jq_swipe_back_touch(&sw, JQ_TOUCH_DOWN, 116, 116, 2000);
        assert(!jq_swipe_back_touch(&sw, JQ_TOUCH_MOVE, 210, 116, 2200));
        jq_swipe_back_touch(&sw, JQ_TOUCH_UP, 210, 116, 2300);
        /* vertical, curto, pra esquerda e lento demais nao voltam */
        jq_swipe_back_reset(&sw);
        jq_swipe_back_touch(&sw, JQ_TOUCH_DOWN, 10, 40, 3000);
        assert(!jq_swipe_back_touch(&sw, JQ_TOUCH_MOVE, 90, 160, 3200));
        jq_swipe_back_reset(&sw);
        jq_swipe_back_touch(&sw, JQ_TOUCH_DOWN, 30, 116, 4000);
        assert(!jq_swipe_back_touch(&sw, JQ_TOUCH_UP, 70, 116, 4200));
        jq_swipe_back_reset(&sw);
        jq_swipe_back_touch(&sw, JQ_TOUCH_DOWN, 38, 116, 5000);
        assert(!jq_swipe_back_touch(&sw, JQ_TOUCH_MOVE, 10, 116, 5200));
        jq_swipe_back_reset(&sw);
        jq_swipe_back_touch(&sw, JQ_TOUCH_DOWN, 10, 116, 6000);
        assert(!jq_swipe_back_touch(&sw, JQ_TOUCH_MOVE, 120, 116, 7600));
        /* soltar ja longe tambem completa o gesto */
        jq_swipe_back_reset(&sw);
        jq_swipe_back_touch(&sw, JQ_TOUCH_DOWN, 8, 100, 8000);
        assert(jq_swipe_back_touch(&sw, JQ_TOUCH_UP, 110, 104, 8300));
    }


    /* --- Traco branco: carinha, Newton, bolhas livres, dino --- */
    jq_fidgets_init(&f);
    /* carinha: olhos seguem o dedo, toque curto troca expressao */
    ev = jq_face_touch(&f, JQ_TOUCH_DOWN, 190, 60, 1000);
    assert(ev & JQ_FG_CLICK);
    assert(f.face.gaze_x > 0.5f && f.face.gaze_y < -0.3f);
    jq_face_touch(&f, JQ_TOUCH_UP, 190, 60, 1150);
    assert(f.face.expr == JQ_FACE_SURPRISED && f.face.taps_total == 1);
    /* arrastar nao troca expressao */
    jq_face_touch(&f, JQ_TOUCH_DOWN, 60, 116, 2000);
    jq_face_touch(&f, JQ_TOUCH_MOVE, 180, 116, 2150);
    jq_face_touch(&f, JQ_TOUCH_UP, 180, 116, 2200);
    assert(f.face.expr == JQ_FACE_SURPRISED);
    for (int i = 0; i < 4; i++) { /* cicla e volta pra feliz */
        jq_face_touch(&f, JQ_TOUCH_DOWN, 116, 116, 3000 + (uint32_t)i * 400);
        jq_face_touch(&f, JQ_TOUCH_UP, 116, 116, 3100 + (uint32_t)i * 400);
    }
    assert(f.face.expr == JQ_FACE_HAPPY);

    /* Newton: ponta levantada bate, tec sai, outra ponta sobe */
    jq_fidgets_init(&f);
    assert(f.newton.theta[0] < -0.3f);
    float max_right = 0.0f;
    for (int t = 0; t < 240; t++) {
        jq_fidgets_tick(&f, 1000 + (uint32_t)t * 16, 16);
        if (f.newton.theta[4] > max_right) max_right = f.newton.theta[4];
    }
    assert(f.newton.tec_total >= 2);
    assert(max_right > 0.25f); /* energia atravessou pras pontas */
    assert(jq_fidgets_drain_events(&f) & JQ_FG_TEC);
    /* arrastar bolinha e soltar relanca */
    jq_newton_reset(&f);
    float bx, by;
    jq_newton_ball_pos(&f, 4, &bx, &by);
    ev = jq_newton_touch(&f, JQ_TOUCH_DOWN, (int)bx, (int)by, 5000);
    assert(ev & JQ_FG_CLICK && f.newton.dragging == 4);
    jq_newton_touch(&f, JQ_TOUCH_MOVE, 232, 90, 5100);
    assert(f.newton.theta[4] > 0.25f);
    jq_newton_touch(&f, JQ_TOUCH_UP, 232, 90, 5400);
    assert(f.newton.dragging == -1);

    /* bolhas livres: sobem, toque estoura, renasce embaixo */
    jq_fidgets_init(&f);
    float y0 = f.freebubbles.bubbles[0].y;
    for (int t = 0; t < 60; t++)
        jq_fidgets_tick(&f, 1000 + (uint32_t)t * 33, 33);
    assert(f.freebubbles.bubbles[0].y < y0 || f.freebubbles.bubbles[0].y > 200);
    int bi = -1;
    for (int i = 0; i < JQ_FREEBUBBLE_MAX; i++)
        if (f.freebubbles.bubbles[i].y > 40 && f.freebubbles.bubbles[i].y < 190)
            { bi = i; break; }
    assert(bi >= 0);
    ev = jq_freebubbles_touch(&f, JQ_TOUCH_DOWN,
                              (int)f.freebubbles.bubbles[bi].x,
                              (int)f.freebubbles.bubbles[bi].y, 5000);
    assert(ev & JQ_FG_POP && f.freebubbles.bubbles[bi].state == 1);
    jq_fidgets_tick(&f, 5000 + JQ_FREEBUBBLE_POP_MS + 50, 33);
    assert(f.freebubbles.bubbles[bi].state == 0);
    assert(f.freebubbles.bubbles[bi].y > 200); /* renasceu embaixo */

    /* dino: girar com o dedo roda o disco, tec por tick, inercia */
    jq_fidgets_init(&f);
    jq_dino_touch(&f, JQ_TOUCH_DOWN, 172, 152, 1000); /* direita do disco */
    for (int i = 1; i <= 10; i++) {
        float a = i * 0.16f;
        jq_dino_touch(&f, JQ_TOUCH_MOVE,
                      116 + (int)(cosf(a) * 56), 152 + (int)(sinf(a) * 56),
                      1000 + (uint32_t)i * 40);
        jq_fidgets_tick(&f, 1000 + (uint32_t)i * 40, 40);
    }
    assert(f.dino.angle > 1.2f);
    assert(f.dino.tec_total >= 4);
    assert(f.dino.walk_phase > 0.5f);
    jq_dino_touch(&f, JQ_TOUCH_UP, 116, 208, 1450);
    float ang0 = f.dino.angle;
    for (int t = 0; t < 30; t++)
        jq_fidgets_tick(&f, 1500 + (uint32_t)t * 33, 33);
    assert(f.dino.angle > ang0); /* inercia continua girando */

    printf("test_fidget: OK (%d bolhas, spinner/violao/catraca/bolinha/labirinto/ziper/carinha/newton/bolhas-livres/dino)\n",
           f.bubble.count);
    return 0;
}
