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

    /* tela Clima: chuva > noite > nublado > sol; sem dado, -1 */
    assert(jq_clima_scene(0, 1, 2, 0, 1.0f) == -1);
    assert(jq_clima_scene(1, 1, 0, 1, 0.0f) == JQ_CLIMA_CHUVA);
    assert(jq_clima_scene(1, 0, 3, 0, 1.0f) == JQ_CLIMA_CHUVA);
    assert(jq_clima_scene(1, 0, 1, 0, 1.0f) == JQ_CLIMA_NOITE);
    assert(jq_clima_scene(1, 0, 0, -1, 0.9f) == JQ_CLIMA_NOITE);
    assert(jq_clima_scene(1, 0, 1, 1, 0.0f) == JQ_CLIMA_NUBLADO);
    assert(jq_clima_scene(1, 0, 1, -1, 0.1f) == JQ_CLIMA_NUBLADO);
    assert(jq_clima_scene(1, 0, 0, 1, 0.0f) == JQ_CLIMA_SOL);
    assert(jq_clima_scene(1, 0, 4, 1, 0.0f) == JQ_CLIMA_SOL);
    /* temperatura no cenario: gradual, faixa agradavel sem efeito */
    assert(jq_temp_cold(8.0f) == 1.0f && jq_temp_cold(4.0f) == 1.0f);
    assert(jq_temp_cold(18.0f) == 0.0f && jq_temp_cold(24.0f) == 0.0f);
    assert(jq_temp_cold(15.0f) > 0.0f && jq_temp_cold(15.0f) < 0.5f);
    assert(jq_temp_heat(28.0f) == 0.0f && jq_temp_heat(24.0f) == 0.0f);
    assert(jq_temp_heat(35.0f) == 1.0f && jq_temp_heat(38.0f) == 1.0f);
    assert(jq_temp_heat(30.0f) > 0.0f && jq_temp_heat(30.0f) < 0.5f);
    for (int t = -5; t < 45; t++) { /* sem salto de um grau pro outro */
        float dc = jq_temp_cold((float)t + 1) - jq_temp_cold((float)t);
        float dh = jq_temp_heat((float)t + 1) - jq_temp_heat((float)t);
        assert(dc < 0.25f && dc > -0.25f && dh < 0.25f && dh > -0.25f);
        assert(!(jq_temp_cold((float)t) > 0 && jq_temp_heat((float)t) > 0));
    }
    float cold, heat, cold2, heat2;
    jq_temp_effect(0, 8.0f, 0.0f, 0.0f, &cold, &heat); /* sem dado: nada */
    assert(cold == 0.0f && heat == 0.0f);
    jq_temp_effect(1, 24.0f, 0.0f, 0.0f, &cold, &heat);
    assert(cold == 0.0f && heat == 0.0f);
    jq_temp_effect(1, 8.0f, 0.0f, 0.0f, &cold, &heat);
    jq_temp_effect(1, 8.0f, 1.0f, 0.0f, &cold2, &heat2);
    assert(cold > 0.7f && cold2 > cold && heat == 0.0f); /* noite reforca frio */
    jq_temp_effect(1, 38.0f, 0.0f, 0.0f, &cold, &heat);
    jq_temp_effect(1, 38.0f, 1.0f, 0.0f, &cold2, &heat2);
    assert(heat == 1.0f && heat2 < heat * 0.5f);         /* noite atenua calor */
    jq_temp_effect(1, 38.0f, 0.0f, 1.0f, &cold2, &heat2);
    assert(heat2 < heat * 0.5f);                         /* chuva atenua calor */
    jq_temp_effect(1, 8.0f, 0.0f, 1.0f, &cold2, &heat2);
    jq_temp_effect(1, 8.0f, 0.0f, 0.0f, &cold, &heat);
    assert(cold2 < cold);                                /* chuva atenua frio */
    puts("test_sky: OK");
    return 0;
}
