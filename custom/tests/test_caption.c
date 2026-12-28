#include <assert.h>
#include <stdio.h>
#include "jq_caption.h"

int main(void) {
    static jq_caption_t c;
    jq_caption_set(&c, "Amanhã às 9h eu te lembro do passeio, pode deixar comigo!");
    assert(c.n >= 3);
    assert(!strncmp(c.line[0], "AMANHA AS 9H", 12));
    for (int i = 0; i < c.n; i++) assert(strlen(c.line[i]) <= JQ_CAP_COLS);
    jq_caption_set(&c, "");
    assert(c.n == 0 && jq_caption_pages(&c) == 0);
    jq_caption_set(&c, "supercalifragilisticexpialidocious é 😀 ok");
    assert(c.n == 3 && !strcmp(c.line[2], "OK")); /* palavra longa partida em duas */
    puts("test_caption: OK");
    return 0;
}
