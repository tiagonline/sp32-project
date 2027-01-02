/* Fila de som: cuidado usa a 2a vaga; fidget descarta se ocupado.
 *   gcc -std=c11 -Wall -Wextra -Werror -Iinclude tests/test_sndq.c \
 *       -o /tmp/test_sndq && /tmp/test_sndq
 */
#include <assert.h>
#include <stdio.h>
#include "jq_sndq.h"

int main(void) {
    assert(jq_sndq_pick(0, 0, 0) == 0);
    assert(jq_sndq_pick(0, 0, 1) == 0);
    assert(jq_sndq_pick(1, 0, 0) == -1); /* fidget: como antes */
    assert(jq_sndq_pick(0, 1, 0) == -1);
    assert(jq_sndq_pick(1, 0, 1) == 1);  /* vitoria depois do pop */
    assert(jq_sndq_pick(0, 1, 1) == 0);
    assert(jq_sndq_pick(1, 1, 1) == -1);
    puts("test_sndq OK");
    return 0;
}
