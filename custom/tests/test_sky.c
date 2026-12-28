#include <assert.h>
#include <stdio.h>
#include "jq_sky.h"

int main(void) {
    assert(jq_sky_night(720) == 0.0f && jq_sky_night(0) == 1.0f && jq_sky_night(1300) == 1.0f);
    for (int m = 1; m < 1440; m++) { /* sem salto de um minuto pro outro */
        float d = jq_sky_night(m) - jq_sky_night(m - 1);
        assert(d < 0.03f && d > -0.03f);
    }
    int x, y, x2, y2;
    assert(jq_sky_body(720, &x, &y) == 0 && y == 46);
    jq_sky_body(480, &x2, &y2);
    assert(x2 < x && y2 > y);
    assert(jq_sky_body(0, &x, &y) == 1);

    float wet = 0;
    for (int i = 0; i < 300; i++) wet = jq_sky_step_wet(wet, 1, 33);
    assert(jq_sky_clouds(wet) > 0.5f && jq_sky_rain(wet) == 0.0f); /* ~10 s: so nuvem */
    for (int i = 0; i < 700; i++) wet = jq_sky_step_wet(wet, 1, 33);
    assert(wet == 1.0f && jq_sky_rain(wet) == 1.0f);
    for (int i = 0; i < 600; i++) wet = jq_sky_step_wet(wet, 0, 33);
    assert(jq_sky_rain(wet) == 0.0f && jq_sky_clouds(wet) > 0.0f);
    puts("test_sky: OK");
    return 0;
}
