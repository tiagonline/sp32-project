#include <assert.h>
#include <stdio.h>
#include "jq_haptic.h"

int main(void) {
    assert(jq_haptic_ms(JQ_FG_NONE) == 0);
    assert(jq_haptic_ms(JQ_FG_PET) == 0);
    assert(jq_haptic_ms(JQ_FG_TEC) == 30);
    assert(jq_haptic_ms(JQ_FG_POP | JQ_FG_WIN) == 180);
    puts("test_haptic: OK");
    return 0;
}
