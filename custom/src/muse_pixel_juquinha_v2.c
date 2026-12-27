/* Juquinha v2 — UI fullscreen redonda (25/12/2026).
 * Renderer do hook muse_pixel do SDK desenhando a tela inteira 466x466:
 * cena 233x233 indexada (x2) + sprite caramelo 140x140 escalado, composto
 * por pixel em muse_pixel_scale (sem framebuffer proprio).
 * Telas: Home (pomar), Escuta (escritorio), Respondendo (lip-sync).
 * Swipe vertical troca de tela (juquinha_ui_swipe, chamado pelo patch em
 * muse_ui.c); modo do SDK (listening/speaking) manda na tela durante o
 * turno. Personalidade do nucleo escolhe a expressao. */
#include "muse_pixel.h"
#include "juquinha.h"
#include "juquinha_art_v2.h"
#include <string.h>

enum { PAGE_HOME = 0, PAGE_ESCUTA, PAGE_RESPONDENDO, PAGE_COUNT };

static jq_state_t s_jq;
static jq_lipsync_t s_ls;
static int s_init;
static int s_size = 466;
static int s_page = PAGE_HOME;
static int s_dog;          /* indice do frame atual */
static int s_bob;          /* respiro: deslocamento y em px logicos */
static muse_mode_t s_last_mode = MUSE_MODE_BOOT;
static float s_last_t;

enum { D_NEUTRO, D_FELIZ, D_PISCANDO, D_OUVINDO, D_FALA0, D_FALA1, D_FALA2,
       D_FALA3, D_PUTO, D_SARCASTICO, D_CHORO, D_SONO, D_COUNT };
static const uint8_t *const DOG_PIX[D_COUNT] = {
    jq_dog_neutro, jq_dog_feliz, jq_dog_piscando, jq_dog_ouvindo,
    jq_dog_fala0, jq_dog_fala1, jq_dog_fala2, jq_dog_fala3,
    jq_dog_puto, jq_dog_sarcastico, jq_dog_choro, jq_dog_sono };
static const uint16_t *const DOG_PAL[D_COUNT] = {
    jq_dog_neutro_pal, jq_dog_feliz_pal, jq_dog_piscando_pal, jq_dog_ouvindo_pal,
    jq_dog_fala0_pal, jq_dog_fala1_pal, jq_dog_fala2_pal, jq_dog_fala3_pal,
    jq_dog_puto_pal, jq_dog_sarcastico_pal, jq_dog_choro_pal, jq_dog_sono_pal };

/* posicao/escala do sprite por tela (px logicos 233; escala em %) */
static const struct { int x, y, scale_pct; } PLACE[PAGE_COUNT] = {
    { 59, 80, 82 },   /* home */
    { 36, 76, 88 },   /* escuta */
    { 20, 78, 92 },   /* respondendo */
};

static int dog_for_emotion(jq_emotion_t e) {
    switch (e) {
    case JQ_EMO_HAPPY: return D_FELIZ;
    case JQ_EMO_LISTENING: return D_OUVINDO;
    case JQ_EMO_ANGRY: return D_PUTO;
    case JQ_EMO_SARCASTIC: case JQ_EMO_THINKING: return D_SARCASTICO;
    case JQ_EMO_CRYING: return D_CHORO;
    case JQ_EMO_SLEEPY: return D_SONO;
    default: return D_NEUTRO;
    }
}

uint32_t muse_pixel_accent(muse_mode_t mode) {
    switch (mode) {
    case MUSE_MODE_LISTENING: return 0x5cb8ff;
    case MUSE_MODE_SPEAKING: return 0x6ff0bf;
    case MUSE_MODE_THINKING: return 0xe07bff; /* padrao SDK: sem turn dot sobre a cena */
    case MUSE_MODE_ERROR: return 0xff5c5c;
    default: return 0xf0a848;
    }
}
uint32_t muse_pixel_working_accent(void) { return 0xffb54d; }
void muse_pixel_set_background(uint32_t rgb) { (void)rgb; }
void muse_pixel_set_size(int px) { s_size = px > MUSE_PIXEL_MAX_PX ? MUSE_PIXEL_MAX_PX : px; }

/* Swipe vertical na face (patch em muse_ui.c): circula Home/Escuta/
 * Respondendo e sincroniza a tela do nucleo. */
void juquinha_ui_swipe(int dir) {
    if (!s_init) { jq_init(&s_jq, 10); jq_lipsync_init(&s_ls); s_init = 1; }
    s_page = (s_page + dir + PAGE_COUNT) % PAGE_COUNT;
    jq_goto(&s_jq, s_page == PAGE_HOME ? JQ_SCREEN_HOME
                 : s_page == PAGE_ESCUTA ? JQ_SCREEN_LISTEN : JQ_SCREEN_SPEAKING);
}

void muse_pixel_render(const muse_pose_t *p) {
    if (!s_init) { jq_init(&s_jq, 10); jq_lipsync_init(&s_ls); s_init = 1; s_last_t = p->t; }
    uint32_t dt_ms = (uint32_t)((p->t - s_last_t) * 1000.0f);
    if (dt_ms > 1000) dt_ms = 1000;
    s_last_t = p->t;
    if (p->mode != s_last_mode) {
        if (p->mode == MUSE_MODE_LISTENING) {
            jq_event(&s_jq, JQ_EV_WAKE_WORD, 0); s_page = PAGE_ESCUTA;
        } else if (p->mode == MUSE_MODE_SPEAKING) {
            jq_event(&s_jq, JQ_EV_REPLY_START, 0); s_page = PAGE_RESPONDENDO;
        } else if (s_last_mode == MUSE_MODE_SPEAKING || s_last_mode == MUSE_MODE_LISTENING) {
            jq_event(&s_jq, JQ_EV_REPLY_END, 0); s_page = PAGE_HOME;
        } else if (p->mode == MUSE_MODE_ERROR) {
            jq_event(&s_jq, JQ_EV_SCOLD, 0);
        }
        s_last_mode = p->mode;
    }
    if (p->happy > 0.5f) jq_event(&s_jq, JQ_EV_PET, 0);
    jq_event(&s_jq, JQ_EV_TICK, dt_ms);
    /* respiro: sobe/desce 1px logico a cada ~0.9s */
    s_bob = ((int)(p->t / 0.9f) % 2) ? 1 : 0;
    if (p->mode == MUSE_MODE_SPEAKING) {
        jq_mouth_t m = jq_lipsync_feed(&s_ls, p->level, dt_ms ? dt_ms : 33);
        s_dog = D_FALA0 + (int)m;
    } else if (s_page == PAGE_ESCUTA || p->mode == MUSE_MODE_LISTENING) {
        s_dog = D_OUVINDO;
    } else if (p->mode == MUSE_MODE_OFF) {
        s_dog = D_SONO;
    } else {
        s_dog = dog_for_emotion(s_jq.emotion);
        if (s_dog == D_NEUTRO && ((int)(p->t * 2) % 9) == 0) s_dog = D_PISCANDO;
        if (s_page == PAGE_HOME && ((int)(p->t * 2) % 14) < 3 && s_dog == D_NEUTRO)
            s_dog = D_FELIZ;
    }
}

/* Pixel logico (233x233): cena + sprite por cima. */
static uint16_t pixel_at(int lx, int ly) {
    if (lx < 0 || lx >= JQ_ART_W || ly < 0 || ly >= JQ_ART_W) return 0;
    const uint8_t *bg = s_page == PAGE_HOME ? jq_bg_home
                      : s_page == PAGE_ESCUTA ? jq_bg_escuta : jq_bg_respondendo;
    const uint16_t *pal = s_page == PAGE_HOME ? jq_bg_home_pal
                        : s_page == PAGE_ESCUTA ? jq_bg_escuta_pal : jq_bg_respondendo_pal;
    int dx = PLACE[s_page].x, dy = PLACE[s_page].y + s_bob;
    int span = JQ_DOG_W * PLACE[s_page].scale_pct / 100;
    if (lx >= dx && lx < dx + span && ly >= dy && ly < dy + span) {
        int sx = (lx - dx) * JQ_DOG_W / span;
        int sy = (ly - dy) * JQ_DOG_W / span;
        uint8_t idx = DOG_PIX[s_dog][sy * JQ_DOG_W + sx];
        if (idx) return DOG_PAL[s_dog][idx];
    }
    return pal[bg[ly * JQ_ART_W + lx]];
}

uint16_t muse_pixel_cell_rgb565(int x, int y) {
    /* grade 64x64 do SDK: amostra o centro da celula (dirty-check) */
    return pixel_at((x * 2 + 1) * JQ_ART_W / 128, (y * 2 + 1) * JQ_ART_W / 128);
}

void muse_pixel_scale(uint16_t *dst, int stride_px, int x0, int x1, int y0, int y1) {
    int size = s_size > 0 ? s_size : 466;
    for (int y = y0; y <= y1; y++, dst += stride_px) {
        int ly = y * JQ_ART_W / size;
        for (int x = x0; x <= x1; x++) {
            dst[x - x0] = pixel_at(x * JQ_ART_W / size, ly);
        }
    }
}
