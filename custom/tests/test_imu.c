#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "jq_imu.h"

static void segura(jq_imu_t *s, int x, int y, int z) {
    for (int i = 0; i < 40; i++) jq_imu_feed(s, x, y, z);
}

int main(void) {
    jq_imu_t s;
    memset(&s, 0, sizeof s);
    segura(&s, 0, 1000, 0);                  /* em pe */
    assert(s.gy > 0.95f && s.gx == 0 && !s.moveu);
    segura(&s, -700, 700, 0);                /* lado direito abaixa */
    assert(s.gx > 0.6f);
    segura(&s, 0, 0, 1000);                  /* deitado na mesa */
    assert(s.gx == 0 && s.gy == 0);
    jq_imu_feed(&s, 1400, 0, 1000);          /* tranco */
    assert(s.shake_x != 0 && s.moveu);
    /* leitura no ritmo do sensor (21 Hz), nao a cada frame */
    assert(jq_imu_due(0, 100000));           /* nunca leu */
    assert(!jq_imu_due(100000, 100040));     /* frame de 25 fps: pula */
    assert(jq_imu_due(100000, 100048));      /* 48 ms: le */
    puts("test_imu: OK");
    return 0;
}
