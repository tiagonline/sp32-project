/* Botoes e icones suaves: distancia com sinal, borda com cobertura na
 * resolucao real (466). Unidades = pixels logicos (233). Sem plataforma. */
#pragma once
#include <math.h>

typedef enum { JQI_AGENDA, JQI_LUZ, JQI_SOL, JQI_BOLHAS, JQI_CORACAO, JQI_MENU,
               JQI_COMIDA, JQI_GOTA, JQI_BOLA, JQI_LIVRO, JQI_CRUZ, JQI_LUA,
               JQI_VOLTAR, JQI_ENGRENAGEM, JQI_RELOGIO, JQI_ALTOFALANTE,
               JQI_WIFI, JQI_VIBRACAO, JQI_NOTA, JQI_BLUETOOTH,
               JQI_BATERIA, JQI_INFO, JQI_NADA } jq_icon_t;

static inline float ui_min(float a, float b) { return a < b ? a : b; }
static inline float ui_max(float a, float b) { return a > b ? a : b; }
static inline float ui_cov(float d) { float a = 0.5f - d * 2.0f; return a < 0 ? 0 : a > 1 ? 1 : a; }
static inline float ui_circle(float x, float y, float r) { return sqrtf(x * x + y * y) - r; }
static inline float ui_box(float x, float y, float hw, float hh, float r) {
    float qx = fabsf(x) - hw + r, qy = fabsf(y) - hh + r;
    float ox = ui_max(qx, 0), oy = ui_max(qy, 0);
    return sqrtf(ox * ox + oy * oy) + ui_min(ui_max(qx, qy), 0) - r;
}
static inline float ui_seg(float x, float y, float ax, float ay, float bx, float by, float w) {
    float px = x - ax, py = y - ay, dx = bx - ax, dy = by - ay;
    float t = (px * dx + py * dy) / (dx * dx + dy * dy);
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    px -= dx * t; py -= dy * t;
    return sqrtf(px * px + py * py) - w;
}

/* Icone num quadrado de -10..10. */
static inline float ui_icon(jq_icon_t k, float x, float y) {
    float d = 99.0f;
    switch (k) {
    case JQI_AGENDA:
        d = ui_max(ui_box(x, y - 1, 8.5f, 8, 2.5f), -ui_box(x, y + 2.5f, 8.5f, 0.8f, 0));
        d = ui_max(d, -ui_box(x + 3.5f, y - 2, 1.4f, 1.4f, .4f));
        d = ui_max(d, -ui_box(x - 1, y - 2, 1.4f, 1.4f, .4f));
        d = ui_max(d, -ui_box(x + 3.5f, y - 6, 1.4f, 1.4f, .4f));
        d = ui_min(d, ui_seg(x, y, -4, -9, -4, -6, 1.1f));
        return ui_min(d, ui_seg(x, y, 4, -9, 4, -6, 1.1f));
    case JQI_LUZ:
        d = ui_min(ui_circle(x, y + 2.5f, 6.5f), ui_box(x, y - 3.5f, 3.2f, 2.5f, 1));
        d = ui_min(d, ui_box(x, y - 7.5f, 3, 0.9f, .9f));
        return ui_min(d, ui_box(x, y - 10, 1.6f, 0.8f, .8f));
    case JQI_SOL:
        d = ui_circle(x, y, 4.2f);
        for (int i = 0; i < 8; i++) {
            static const float C[8] = { 1, .707f, 0, -.707f, -1, -.707f, 0, .707f };
            float c = C[i], s = C[(i + 6) & 7];
            d = ui_min(d, ui_seg(x, y, c * 6.6f, s * 6.6f, c * 9.0f, s * 9.0f, 1.1f));
        }
        return d;
    case JQI_BOLHAS:
        d = fabsf(ui_circle(x + 3.5f, y - 2, 5)) - 1.1f;
        d = ui_min(d, fabsf(ui_circle(x - 4.5f, y + 3, 3.6f)) - 1.0f);
        return ui_min(d, fabsf(ui_circle(x - 4, y - 5.5f, 2.2f)) - 0.9f);
    case JQI_CORACAO:
        d = ui_min(ui_circle(x + 3.6f, y + 2.2f, 4.6f), ui_circle(x - 3.6f, y + 2.2f, 4.6f));
        return ui_min(d, ui_max(ui_max((x * 0.72f + y * 0.70f) - 5.6f,
                                       (-x * 0.72f + y * 0.70f) - 5.6f), -y - 1.5f));
    case JQI_MENU:
        for (int i = -1; i <= 1; i++) d = ui_min(d, ui_seg(x, y, -6, i * 5.0f, 6, i * 5.0f, 1.5f));
        return d;
    case JQI_COMIDA: /* tigela com racao */
        d = ui_max(ui_circle(x, y - 0.5f, 8.5f), -y + 0.5f);
        d = ui_min(d, ui_box(x, y - 0.5f, 9.5f, 1.2f, 1.2f));
        d = ui_min(d, ui_circle(x + 4, y + 2.5f, 2.6f));
        d = ui_min(d, ui_circle(x, y + 4, 3));
        return ui_min(d, ui_circle(x - 4, y + 2.5f, 2.6f));
    case JQI_GOTA:
        d = ui_circle(x, y - 2.5f, 6);
        return ui_min(d, ui_max(ui_max((x * 0.84f - y * 0.54f) - 4.7f,
                                       (-x * 0.84f - y * 0.54f) - 4.7f), y - 1.0f));
    case JQI_BOLA:
        d = ui_circle(x, y, 8.5f);
        d = ui_max(d, -(fabsf(ui_circle(x + 9, y, 8)) - 0.8f));
        return ui_max(d, -(fabsf(ui_circle(x - 9, y, 8)) - 0.8f));
    case JQI_LIVRO: /* lapis: le melhor que o livro (parecia "pausa") */
        d = ui_seg(x, y, -2.5f, 2.5f, 5.0f, -5.0f, 3.0f);
        d = ui_min(d, ui_seg(x, y, -7.0f, 7.0f, -4.5f, 4.5f, 0.9f));
        return ui_min(d, ui_seg(x, y, -6.0f, 6.0f, -3.6f, 3.6f, 1.6f));
    case JQI_CRUZ:
        return ui_min(ui_box(x, y, 2.8f, 8, 1.2f), ui_box(x, y, 8, 2.8f, 1.2f));
    case JQI_LUA:
        return ui_max(ui_circle(x, y, 8), -ui_circle(x - 4.5f, y + 3.5f, 6.8f));
    case JQI_VOLTAR:
        d = ui_seg(x, y, -6, 0, 7, 0, 1.6f);
        d = ui_min(d, ui_seg(x, y, -6, 0, -0.5f, -5.5f, 1.6f));
        return ui_min(d, ui_seg(x, y, -6, 0, -0.5f, 5.5f, 1.6f));
    case JQI_ENGRENAGEM: { /* aro com dentes e furo no meio */
        d = ui_circle(x, y, 6.2f);
        for (int i = 0; i < 8; i++) {
            static const float C[8] = { 1, .707f, 0, -.707f, -1, -.707f, 0, .707f };
            float c = C[i], sn = C[(i + 6) & 7];
            d = ui_min(d, ui_seg(x, y, c * 6.0f, sn * 6.0f,
                                 c * 9.2f, sn * 9.2f, 1.7f));
        }
        return ui_max(d, -ui_circle(x, y, 2.8f));
    }
    case JQI_RELOGIO:
        d = fabsf(ui_circle(x, y, 8.2f)) - 1.5f;
        d = ui_min(d, ui_seg(x, y, 0, 0, 0, -5.5f, 1.4f));
        return ui_min(d, ui_seg(x, y, 0, 0, 4.2f, 2.2f, 1.4f));
    case JQI_ALTOFALANTE:
        d = ui_box(x + 5.5f, y, 2.2f, 3.2f, 0.8f);
        d = ui_min(d, ui_max(ui_max(-(x + 3.5f), x - 2.0f),
                             (fabsf(y) - (5.2f + 0.65f * x)) * 0.83f));
        d = ui_min(d, ui_max(fabsf(ui_circle(x + 1, y, 6.5f)) - 1.1f,
                             -(x - 1.0f))); /* so o arco da direita */
        return ui_min(d, ui_max(fabsf(ui_circle(x + 1, y, 9.3f)) - 1.1f,
                                -(x - 3.0f)));
    case JQI_WIFI:
        d = ui_circle(x, y - 6.5f, 1.9f); /* pontinho embaixo */
        for (int i = 0; i < 3; i++) {
            float r = 4.6f + i * 3.1f;
            float arco = ui_max(fabsf(ui_circle(x, y - 6.5f, r)) - 1.15f,
                                y - (3.0f - i * 0.4f));
            d = ui_min(d, arco);
        }
        return d;
    case JQI_VIBRACAO:
        d = ui_box(x, y, 3.4f, 7.5f, 1.6f);
        d = ui_min(d, ui_seg(x, y, -7.5f, -4.5f, -7.5f, 4.5f, 1.2f));
        d = ui_min(d, ui_seg(x, y, 7.5f, -4.5f, 7.5f, 4.5f, 1.2f));
        d = ui_min(d, ui_seg(x, y, -10.0f, -2.5f, -10.0f, 2.5f, 1.1f));
        return ui_min(d, ui_seg(x, y, 10.0f, -2.5f, 10.0f, 2.5f, 1.1f));
    case JQI_NOTA:
        d = ui_circle(x + 4.5f, y - 6.5f, 3.4f);
        d = ui_min(d, ui_circle(x - 4.5f, y - 8.0f, 3.4f));
        d = ui_min(d, ui_seg(x, y, -1.2f, 6.5f, -1.2f, -7.5f, 1.3f));
        d = ui_min(d, ui_seg(x, y, 7.8f, 8.0f, 7.8f, -6.0f, 1.3f));
        return ui_min(d, ui_seg(x, y, -1.2f, -7.5f, 7.8f, -6.0f, 1.7f));
    case JQI_BLUETOOTH:
        d = ui_seg(x, y, 0, -9, 0, 9, 1.5f);
        d = ui_min(d, ui_seg(x, y, 0, -9, 6, -4.5f, 1.5f));
        d = ui_min(d, ui_seg(x, y, 6, -4.5f, -4.5f, 4.5f, 1.5f));
        d = ui_min(d, ui_seg(x, y, -4.5f, -4.5f, 6, 4.5f, 1.5f));
        return ui_min(d, ui_seg(x, y, 6, 4.5f, 0, 9, 1.5f));
    case JQI_BATERIA:
        d = ui_max(ui_box(x + 1, y, 8.2f, 5.2f, 1.6f),
                   -ui_box(x + 1, y, 6.2f, 3.2f, 0.8f));
        d = ui_min(d, ui_box(x - 8.6f, y, 1.2f, 2.4f, 0.8f));
        return ui_min(d, ui_box(x + 3.6f, y, 3.4f, 3.2f, 0.8f));
    case JQI_INFO:
        d = fabsf(ui_circle(x, y, 8.4f)) - 1.5f;
        d = ui_min(d, ui_circle(x, y + 4.8f, 1.7f));
        return ui_min(d, ui_seg(x, y, 0, -1.2f, 0, 5.5f, 1.6f));
    default:
        return d;
    }
}

/* Entrada com leve "pulo"; t em segundos desde que a tela abriu. */
static inline float ui_pop_in(float t) {
    if (t >= 0.38f) return 1.0f;
    if (t <= 0) return 0.0f;
    float u = t / 0.38f - 1.0f;
    return 1.0f + 2.4f * u * u * u + 1.4f * u * u;
}
/* Resposta ao toque: afunda e volta balancando. */
static inline float ui_press(float t) {
    return t < 0 || t > 0.6f ? 1.0f : 1.0f - 0.18f * expf(-t * 8.0f) * cosf(t * 24.0f);
}
