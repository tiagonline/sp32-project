/* Evento de fidget -> quanto o motor vibra (ms). 0 = nao vibra. */
#pragma once
#include "fidget.h"

/* Motor de moeda precisa de ~30 ms pra sair do lugar. */
static inline int jq_haptic_ms(int ev) {
    if (ev & JQ_FG_WIN) return 180;
    if (ev & (JQ_FG_DIZZY | JQ_FG_ANGRY)) return 100;
    if (ev & (JQ_FG_POP | JQ_FG_SQUEEZE | JQ_FG_BOUNCE | JQ_FG_NOTE)) return 45;
    if (ev & (JQ_FG_TEC | JQ_FG_ZIP | JQ_FG_CLICK | JQ_FG_BUZZ)) return 30;
    return 0;
}
