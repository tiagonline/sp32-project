/* Gera os WAVs de demonstracao dos sons dos fidgets (pro Ti ouvir).
 * 16kHz mono 16-bit, forca 0.85, um arquivo por som:
 *   tec.wav zip.wav pop.wav bounce.wav click.wav buzz.wav
 *   nota-mi.wav (mi agudo, 329.63Hz) win.wav
 *
 *   gcc -std=c11 -Wall -Wextra -Werror -Iinclude \
 *       src/fidget_sound.c tests/gen_fidget_sound_wav.c -lm \
 *       -o /tmp/gen_fidget_sound_wav && /tmp/gen_fidget_sound_wav som-demo
 * (a partir de custom/; o diretorio de saida precisa existir)
 */
#include "fidget_sound.h"

#include <stdio.h>
#include <string.h>

#define SR 16000
#define BUF_MAX 48000

static void put_u16le(FILE *f, unsigned v)
{
    fputc((int)(v & 0xFFu), f);
    fputc((int)((v >> 8) & 0xFFu), f);
}

static void put_u32le(FILE *f, unsigned long v)
{
    put_u16le(f, (unsigned)(v & 0xFFFFul));
    put_u16le(f, (unsigned)((v >> 16) & 0xFFFFul));
}

static int write_wav(const char *path, const int16_t *samples, int n)
{
    FILE *f = fopen(path, "wb");
    int i;
    if (!f) {
        fprintf(stderr, "nao consegui abrir %s\n", path);
        return 0;
    }
    /* Cabecalho WAV PCM canonico (44 bytes), mono 16-bit. */
    fwrite("RIFF", 1, 4, f);
    put_u32le(f, (unsigned long)(36 + n * 2));
    fwrite("WAVEfmt ", 1, 8, f);
    put_u32le(f, 16);              /* tamanho do chunk fmt */
    put_u16le(f, 1);               /* PCM */
    put_u16le(f, 1);               /* canais: mono */
    put_u32le(f, SR);              /* sample rate */
    put_u32le(f, SR * 2);          /* byte rate */
    put_u16le(f, 2);               /* block align */
    put_u16le(f, 16);              /* bits por amostra */
    fwrite("data", 1, 4, f);
    put_u32le(f, (unsigned long)(n * 2));
    for (i = 0; i < n; i++)
        put_u16le(f, (unsigned)(uint16_t)samples[i]);
    if (fclose(f) != 0) {
        fprintf(stderr, "erro ao fechar %s\n", path);
        return 0;
    }
    return 1;
}

int main(int argc, char **argv)
{
    static int16_t buf[BUF_MAX];
    static const struct {
        jq_fidget_sound_t snd;
        const char *file;
        float freq_hz;
    } demos[] = {
        { JQ_SND_TEC,    "tec.wav",     0.0f },
        { JQ_SND_ZIP,    "zip.wav",     0.0f },
        { JQ_SND_POP,    "pop.wav",     0.0f },
        { JQ_SND_BOUNCE, "bounce.wav",  0.0f },
        { JQ_SND_CLICK,  "click.wav",   0.0f },
        { JQ_SND_BUZZ,   "buzz.wav",    0.0f },
        { JQ_SND_NOTE,   "nota-mi.wav", 329.63f },
        { JQ_SND_WIN,    "win.wav",     0.0f },
    };
    const char *dir = (argc > 1) ? argv[1] : "som-demo";
    size_t i;
    int ok = 1;

    for (i = 0; i < sizeof(demos) / sizeof(demos[0]); i++) {
        char path[512];
        int n, j, peak = 0;
        n = jq_fidget_sound_render(demos[i].snd, 0.85f, demos[i].freq_hz,
                                   SR, buf, BUF_MAX);
        if (n <= 0) {
            fprintf(stderr, "render vazio: %s\n", demos[i].file);
            ok = 0;
            continue;
        }
        for (j = 0; j < n; j++) {
            int a = buf[j] < 0 ? -(int)buf[j] : (int)buf[j];
            if (a > peak) peak = a;
        }
        snprintf(path, sizeof(path), "%s/%s", dir, demos[i].file);
        if (!write_wav(path, buf, n)) {
            ok = 0;
            continue;
        }
        printf("%s: %d amostras (%dms), pico %d\n", path, n,
               jq_fidget_sound_duration_ms(demos[i].snd), peak);
    }
    return ok ? 0 : 1;
}
