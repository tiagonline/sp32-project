#include <assert.h>
#include <stdio.h>
#include "jq_fgdraw.h"

int main(void) {
    static jq_fidgets_t f;
    static jq_fgd_t s;
    jq_fidgets_init(&f);
    for (int pg = 0; pg <= 10; pg++) {
        jq_fgd_build(&s, pg, &f, 1000, 1.0f, 0.033f);
        assert(s.n > 1 && s.n < FGP_MAX); /* desenha e nao estoura a lista */
        int acesos = 0;
        jq_fgd_row_t cache;
        jq_fgd_row_init(&cache);
        for (int y = 0; y < 233; y++)
            for (int x = 0; x < 233; x++)
                acesos += jq_fgd_sample(&s, &cache, x, y, y) > 0.5f;
        assert(acesos > 200 && acesos < 233 * 233 / 2); /* fundo preto de verdade */
    }
    /* gelatina: afunda no toque e volta ao repouso ao soltar */
    memset(&s, 0, sizeof s);
    f.squeeze.touching = true; f.squeeze.amount = 1; f.squeeze.last_x = 40; f.squeeze.last_y = 122;
    for (int i = 0; i < 30; i++) jq_fgd_build(&s, 1, &f, 0, 0, 0.033f);
    assert(s.soft[FGD_SOFT / 2] < -8);
    f.squeeze.touching = false;
    assert(jq_fgd_build(&s, 1, &f, 0, 0, 0.033f) & JQ_FG_BOUNCE);
    for (int i = 0; i < 150; i++) jq_fgd_build(&s, 1, &f, 0, 0, 0.033f);
    assert(fabsf(s.soft[FGD_SOFT / 2]) < 1);
    puts("test_fgdraw: OK");
    return 0;
}
