/* Vaga pra um som no alto-falante. O SDK guarda ate 2 (tocando + proximo).
 * may_queue=1 (sons do cuidado): usa a segunda vaga, o som toca em seguida.
 * may_queue=0 (fidgets): como antes, descarta se ja ha algo tocando. */
#pragma once
static inline int jq_sndq_pick(int busy0, int busy1, int may_queue) {
    if (!may_queue && (busy0 || busy1)) return -1;
    if (!busy0) return 0;
    if (!busy1) return 1;
    return -1;
}
