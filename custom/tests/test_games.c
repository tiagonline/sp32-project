#include <assert.h>
#include <stdio.h>
#include "jq_games.h"
#include "jq_save.h"

int main(void) {
    jq_catch_t c;
    jq_catch_start(&c, 7);
    assert(jq_catch_tap(&c, c.x, (int)c.y) == 1 && c.caught == 1);
    for (int i = 0; i < 2000; i++) jq_catch_tick(&c, 33);
    assert(jq_catch_done(&c) && c.caught == 1);

    for (uint32_t seed = 0; seed < 500; seed++) {
        jq_quiz_t q;
        jq_quiz_start(&q, seed);
        while (!jq_quiz_done(&q)) {
            int r = q.minus ? q.a - q.b : q.a + q.b;
            assert(r >= 0 && q.opt[q.right] == r && q.opt[0] >= 0);
            jq_quiz_answer(&q, q.right);
        }
        assert(q.score == JQ_QUIZ_TOTAL);
    }

    jq_state_t a = {0}, b = {0};
    a.needs.satiety = 70; a.needs.energy = 50;
    jq_save_t s = jq_save_pack(&a, 1000);
    assert(jq_save_unpack(&b, &s) && b.needs.satiety == 70);
    jq_save_catch_up(&b, s.saved_at, 1000 + 3600);
    assert(b.needs.satiety == 64);
    jq_save_catch_up(&b, 1000, 1000 + 30 * 86400); /* teto de 1 dia */
    assert(b.needs.satiety == 0 && b.needs.energy >= 0);
    s.magic = 0;
    assert(!jq_save_unpack(&b, &s));
    puts("test_games: OK");
    return 0;
}
