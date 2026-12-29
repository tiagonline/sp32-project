#include <assert.h>
#include <stdio.h>
#include "jq_ui.h"

int main(void) {
    for (int k = 0; k < JQI_NADA; k++) { /* todo icone pinta algo e cabe no botao */
        int dentro = 0;
        for (float y = -14; y <= 14; y += .5f)
            for (float x = -14; x <= 14; x += .5f)
                if (ui_icon((jq_icon_t)k, x, y) < 0) {
                    dentro++;
                    assert(x > -12 && x < 12 && y > -12 && y < 12);
                }
        assert(dentro > 40);
    }
    assert(ui_pop_in(0) == 0.0f && ui_pop_in(1) == 1.0f);
    assert(ui_press(-1) == 1.0f && ui_press(0.0f) < 0.9f && ui_press(1) == 1.0f);
    puts("test_ui: OK");
    return 0;
}
