/* Legenda real do Muse no balao: UTF-8 -> fonte 3x5, quebra e paginas. */
#pragma once
#include <string.h>

#define JQ_CAP_COLS 20
#define JQ_CAP_ROWS 4
#define JQ_CAP_LINES 40

typedef struct { char line[JQ_CAP_LINES][JQ_CAP_COLS + 1]; int n; } jq_caption_t;

/* Maiusculas sem acento (a fonte nao tem); o que nao couber vira espaco. */
static inline void jq_caption_fold(char *out, size_t cap, const char *in) {
    static const char LAT[] = "AAAAAAACEEEEIIIIDNOOOOOxOUUUUY  "; /* C3 80..9F */
    size_t k = 0;
    for (const unsigned char *p = (const unsigned char *)in; *p && k + 1 < cap; p++) {
        unsigned char c = *p;
        if (c >= 'a' && c <= 'z') c = (unsigned char)(c - 32);
        else if (c == 0xC3 && p[1] >= 0x80) c = (unsigned char)LAT[*++p & 0x1F];
        else if (c >= 0x80) {
            while ((p[1] & 0xC0) == 0x80) p++;
            c = ' ';
        } else if (c == '\n' || c == '\t') c = ' ';
        out[k++] = (char)c;
    }
    out[k] = 0;
}

static inline void jq_caption_set(jq_caption_t *c, const char *utf8) {
    static char t[JQ_CAP_LINES * JQ_CAP_COLS];
    jq_caption_fold(t, sizeof t, utf8);
    c->n = 0;
    const char *p = t;
    while (c->n < JQ_CAP_LINES) {
        while (*p == ' ') p++;
        if (!*p) break;
        int len = (int)strlen(p), take = len;
        if (len > JQ_CAP_COLS) {
            for (take = JQ_CAP_COLS; take > 0 && p[take] != ' '; take--) {}
            if (!take) take = JQ_CAP_COLS; /* palavra maior que a linha */
        }
        memcpy(c->line[c->n], p, (size_t)take);
        c->line[c->n++][take] = 0;
        p += take;
    }
}

static inline int jq_caption_pages(const jq_caption_t *c) {
    return (c->n + JQ_CAP_ROWS - 1) / JQ_CAP_ROWS;
}
