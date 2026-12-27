/* Contas de calendario (gregoriano), sem dependencia de plataforma. */
#pragma once

static inline int jq_days_in_month(int year, int month) {
    static const int DAYS[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    return month == 2 && leap ? 29 : DAYS[month - 1];
}

/* 0 = domingo ... 6 = sabado (Sakamoto). */
static inline int jq_weekday(int year, int month, int day) {
    static const int OFF[12] = { 0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4 };
    if (month < 3) year--;
    return (year + year / 4 - year / 100 + year / 400 + OFF[month - 1] + day) % 7;
}
