/* Juquinha — renderer customizado do avatar (hook muse_pixel do SDK).
 * Instalado em sdk/esp32/components/muse/avatar/muse_pixel.c pelo
 * custom/install_avatar.sh, junto de juquinha.h/.c (nucleo) e
 * juquinha_frames.h (assets gerados por assets/gen_sprite.py).
 * O estado do nucleo (personalidade) decide o frame; o modo do SDK
 * (idle/listening/speaking...) vira eventos do nucleo. */
#include "muse_pixel.h"
#include "juquinha.h"
#include "juquinha_frames.h"
#include <string.h>

static jq_state_t s_jq;
static jq_lipsync_t s_ls;
static int s_init;
static int s_frame = JQ_F_NEUTRO;
static int s_size;
static muse_mode_t s_last_mode = MUSE_MODE_BOOT;
static float s_last_t;

static int frame_for_emotion(jq_emotion_t e) {
    switch (e) {
    case JQ_EMO_HAPPY: return JQ_F_FELIZ;
    case JQ_EMO_LISTENING: return JQ_F_OUVINDO;
    case JQ_EMO_ANGRY: return JQ_F_PUTO;
    case JQ_EMO_SARCASTIC: case JQ_EMO_THINKING: return JQ_F_SARCASTICO;
    case JQ_EMO_CRYING: return JQ_F_CHORO;
    case JQ_EMO_SLEEPY: return JQ_F_SONO;
    default: return JQ_F_NEUTRO;
    }
}

uint32_t muse_pixel_accent(muse_mode_t mode) {
    switch (mode) {
    case MUSE_MODE_LISTENING: return 0x5cb8ff;
    case MUSE_MODE_SPEAKING: return 0x6ff0bf;
    case MUSE_MODE_ERROR: return 0xff5c5c;
    default: return 0xf0a848; /* caramelo */
    }
}
uint32_t muse_pixel_working_accent(void) { return 0xffb54d; }
void muse_pixel_set_background(uint32_t rgb) { (void)rgb; }
void muse_pixel_set_size(int px) { s_size = px > MUSE_PIXEL_MAX_PX ? MUSE_PIXEL_MAX_PX : px; }

void muse_pixel_render(const muse_pose_t *p) {
    if (!s_init) { jq_init(&s_jq, 10); jq_lipsync_init(&s_ls); s_init = 1; s_last_t = p->t; }
    uint32_t dt_ms = (uint32_t)((p->t - s_last_t) * 1000.0f);
    if (dt_ms > 1000) dt_ms = 1000;
    s_last_t = p->t;
    if (p->mode != s_last_mode) {
        if (p->mode == MUSE_MODE_LISTENING) jq_event(&s_jq, JQ_EV_WAKE_WORD, 0);
        else if (p->mode == MUSE_MODE_SPEAKING) jq_event(&s_jq, JQ_EV_REPLY_START, 0);
        else if (s_last_mode == MUSE_MODE_SPEAKING) jq_event(&s_jq, JQ_EV_REPLY_END, 0);
        else if (p->mode == MUSE_MODE_ERROR) jq_event(&s_jq, JQ_EV_SCOLD, 0);
        s_last_mode = p->mode;
    }
    if (p->happy > 0.5f) jq_event(&s_jq, JQ_EV_PET, 0);
    jq_event(&s_jq, JQ_EV_TICK, dt_ms);
    if (p->mode == MUSE_MODE_SPEAKING) {
        jq_mouth_t m = jq_lipsync_feed(&s_ls, p->level, dt_ms ? dt_ms : 33);
        s_frame = JQ_F_FALA0 + (int)m;
    } else if (p->mode == MUSE_MODE_LISTENING) {
        s_frame = JQ_F_OUVINDO;
    } else if (p->mode == MUSE_MODE_OFF) {
        s_frame = JQ_F_SONO;
    } else {
        s_frame = frame_for_emotion(s_jq.emotion);
        /* respira/pisca: feliz alterna com neutro devagar no idle */
        if (p->mode == MUSE_MODE_IDLE && ((int)(p->t * 2) % 8) == 0)
            s_frame = JQ_F_FELIZ;
    }
}

uint16_t muse_pixel_cell_rgb565(int x, int y) {
    if (x < 0 || x >= 64 || y < 0 || y >= 64) return 0;
    return jq_frames[s_frame][y * 64 + x];
}

void muse_pixel_scale(uint16_t *dst, int stride_px, int x0, int x1, int y0, int y1) {
    int size = s_size > 0 ? s_size : 64;
    for (int y = y0; y <= y1; y++, dst += stride_px) {
        int cy = y * 64 / size; if (cy > 63) cy = 63; if (cy < 0) cy = 0;
        for (int x = x0; x <= x1; x++) {
            int cx = x * 64 / size; if (cx > 63) cx = 63; if (cx < 0) cx = 0;
            dst[x - x0] = jq_frames[s_frame][cy * 64 + cx];
        }
    }
}
