/* Acelerometro -> gravidade na tela. Sem plataforma (testavel no PC).
 * Amostra em mili-g no referencial do sensor. */
#pragma once
#include <math.h>

/* Montagem na placa. Se na 1.75 a bolinha rolar pro lado errado, mude aqui:
 * o sensor em repouso aponta pra borda de CIMA (+y) e +x pra direita. */
#ifndef JQ_IMU_SWAP_XY
#define JQ_IMU_SWAP_XY 0
#endif
#ifndef JQ_IMU_SIGN_X
#define JQ_IMU_SIGN_X (-1)
#endif
#ifndef JQ_IMU_SIGN_Y
#define JQ_IMU_SIGN_Y (1)
#endif

typedef struct {
    float gx, gy;          /* gravidade na tela em g (x direita, y baixo) */
    float px, py, pz;      /* amostra anterior, pra achar chacoalhada */
    int pronto;
    float shake_x, shake_y; /* != 0 so no quadro da chacoalhada */
    int moveu;             /* mexeu o bastante pra contar como uso */
} jq_imu_t;

static inline void jq_imu_feed(jq_imu_t *s, int mx, int my, int mz) {
    float x = mx / 1000.0f, y = my / 1000.0f, z = mz / 1000.0f;
    if (JQ_IMU_SWAP_XY) { float t = x; x = y; y = t; }
    float tx = JQ_IMU_SIGN_X * x, ty = JQ_IMU_SIGN_Y * y;
    s->shake_x = s->shake_y = 0;
    s->moveu = 0;
    if (!s->pronto) {
        s->gx = tx; s->gy = ty; s->px = x; s->py = y; s->pz = z; s->pronto = 1;
        return;
    }
    float dx = x - s->px, dy = y - s->py, dz = z - s->pz;
    float tranco = sqrtf(dx * dx + dy * dy + dz * dz);
    s->px = x; s->py = y; s->pz = z;
    s->moveu = tranco > 0.08f;
    if (tranco > 0.9f) {
        s->shake_x = JQ_IMU_SIGN_X * dx;
        s->shake_y = JQ_IMU_SIGN_Y * dy;
    }
    s->gx += (tx - s->gx) * 0.35f; /* tira o tremido sem atrasar */
    s->gy += (ty - s->gy) * 0.35f;
    if (fabsf(s->gx) < 0.02f) s->gx = 0; /* zona morta: parado e parado */
    if (fabsf(s->gy) < 0.02f) s->gy = 0;
}
