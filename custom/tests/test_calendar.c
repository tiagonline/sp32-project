#include <assert.h>
#include <stdio.h>
#include "jq_calendar.h"

int main(void) {
    assert(jq_weekday(2026, 12, 1) == 2);   /* terca */
    assert(jq_weekday(2026, 12, 27) == 0);  /* domingo */
    assert(jq_weekday(2027, 1, 1) == 5);    /* sexta */
    assert(jq_days_in_month(2028, 2) == 29);
    assert(jq_days_in_month(2027, 2) == 28);
    assert(jq_days_in_month(2100, 2) == 28);
    puts("test_calendar: OK");
    return 0;
}
