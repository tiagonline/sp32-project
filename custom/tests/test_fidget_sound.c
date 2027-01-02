/* Testes do som dos fidgets (sintese PCM, clique seco ASMR).
 *   gcc -std=c11 -Wall -Wextra -Werror -Iinclude \
 *       src/fidget_sound.c tests/test_fidget_sound.c -lm \
 *       -o /tmp/test_fidget_sound && /tmp/test_fidget_sound
 */
#include "fidget_sound.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static int fails, checks;
#define CHECK(cond, msg) do { checks++; \
    if (!(cond)) { fails++; printf("FALHOU: %s (linha %d)\n", msg, __LINE__); } \
} while (0)

#define SR 16000
#define BUF_MAX 48000 /* 1s a 48kHz: cabe qualquer som */
static int16_t buf_a[BUF_MAX];
static int16_t buf_b[BUF_MAX];

static const char *const k_names[JQ_SND_COUNT] = {
    "TEC", "ZIP", "POP", "BOUNCE", "CLICK", "BUZZ", "NOTE", "WIN",
    "NHAC", "TOQUE", "AU", "HUMHUM", "BOCEJO",
    "P_FOME", "P_SUJO", "P_CARIN", "P_DODOI", "P_TEDIO"
};

static int peak_of(const int16_t *s, int n)
{
    int i, peak = 0;
    for (i = 0; i < n; i++) {
        int a = s[i] < 0 ? -(int)s[i] : (int)s[i];
        if (a > peak) peak = a;
    }
    return peak;
}

static double rms_of(const int16_t *s, int n)
{
    int i;
    double acc = 0.0;
    if (n <= 0) return 0.0;
    for (i = 0; i < n; i++) acc += (double)s[i] * (double)s[i];
    return sqrt(acc / (double)n);
}

int main(void)
{
    const int peak_limit = (int)(JQ_FIDGET_SOUND_MAX_PEAK * 32767.0f) + 1;
    int counts[JQ_SND_COUNT];
    int snd, n, n2;

    /* Cada som: gera amostras, sem clipping, audivel (RMS > 0),
     * termina perto de zero (sem clique de corte). */
    printf("%-7s %7s %6s %7s %8s\n", "som", "amostras", "ms", "pico", "rms");
    for (snd = 0; snd < JQ_SND_COUNT; snd++) {
        float freq = (snd == JQ_SND_NOTE) ? 329.63f : 0.0f;
        n = jq_fidget_sound_render((jq_fidget_sound_t)snd, 1.0f, freq,
                                   SR, buf_a, BUF_MAX);
        counts[snd] = n;
        printf("%-7s %7d %6d %7d %8.0f\n", k_names[snd], n,
               jq_fidget_sound_duration_ms((jq_fidget_sound_t)snd),
               peak_of(buf_a, n), rms_of(buf_a, n));
        CHECK(n > 0, "som gera amostras");
        CHECK(n == jq_fidget_sound_duration_ms((jq_fidget_sound_t)snd) * SR / 1000,
              "amostras = duracao x sample rate");
        CHECK(peak_of(buf_a, n) <= peak_limit, "pico <= 0.85 fundo de escala");
        CHECK(peak_of(buf_a, n) > 1000, "pico audivel");
        CHECK(rms_of(buf_a, n) > 200.0, "RMS > 0 (audivel)");
        CHECK(buf_a[n - 1] > -328 && buf_a[n - 1] < 328,
              "ultima amostra perto de zero");
        CHECK(buf_a[0] > -328 && buf_a[0] < 328,
              "primeira amostra perto de zero (ataque suave)");
    }

    /* Duracoes coerentes com o desenho (clique curto, corda longa). */
    CHECK(counts[JQ_SND_CLICK] < counts[JQ_SND_ZIP], "CLICK < ZIP");
    CHECK(counts[JQ_SND_ZIP] < counts[JQ_SND_TEC], "ZIP < TEC");
    CHECK(counts[JQ_SND_TEC] < counts[JQ_SND_POP], "TEC < POP");
    CHECK(counts[JQ_SND_POP] < counts[JQ_SND_BUZZ], "POP < BUZZ");
    CHECK(counts[JQ_SND_BUZZ] < counts[JQ_SND_NOTE], "BUZZ < NOTE");
    CHECK(jq_fidget_sound_duration_ms(JQ_SND_TEC) <= 20, "TEC curto (~12ms)");
    CHECK(jq_fidget_sound_duration_ms(JQ_SND_NOTE) >= 500, "NOTE longo (~900ms)");
    CHECK(jq_fidget_sound_duration_ms(JQ_SND_NHAC) >= 150 &&
          jq_fidget_sound_duration_ms(JQ_SND_NHAC) <= 400,
          "NHAC mastigada curta (~260ms)");
    CHECK(jq_fidget_sound_duration_ms(JQ_SND_NONE) == 0, "NONE sem duracao");

    /* BOUNCE: forca maior = pico maior; forca 0 = padrao audivel. */
    n = jq_fidget_sound_render(JQ_SND_BOUNCE, 0.2f, 0.0f, SR, buf_a, BUF_MAX);
    n2 = jq_fidget_sound_render(JQ_SND_BOUNCE, 0.9f, 0.0f, SR, buf_b, BUF_MAX);
    CHECK(n == n2 && peak_of(buf_b, n2) > peak_of(buf_a, n),
          "BOUNCE forca maior = pico maior");
    n = jq_fidget_sound_render(JQ_SND_BOUNCE, 0.0f, 0.0f, SR, buf_a, BUF_MAX);
    CHECK(peak_of(buf_a, n) > 1000, "forca 0 usa padrao audivel");

    /* Determinismo: duas chamadas iguais = amostras identicas. */
    for (snd = 0; snd < JQ_SND_COUNT; snd++) {
        float freq = (snd == JQ_SND_NOTE) ? 329.63f : 0.0f;
        n = jq_fidget_sound_render((jq_fidget_sound_t)snd, 0.85f, freq,
                                   SR, buf_a, BUF_MAX);
        n2 = jq_fidget_sound_render((jq_fidget_sound_t)snd, 0.85f, freq,
                                    SR, buf_b, BUF_MAX);
        CHECK(n == n2 && memcmp(buf_a, buf_b, (size_t)n * sizeof(int16_t)) == 0,
              "deterministico (sem rand da libc)");
    }

    /* NOTE respeita a frequencia da corda (mi grave != mi agudo). */
    n = jq_fidget_sound_render(JQ_SND_NOTE, 0.85f, 82.41f, SR, buf_a, BUF_MAX);
    n2 = jq_fidget_sound_render(JQ_SND_NOTE, 0.85f, 329.63f, SR, buf_b, BUF_MAX);
    CHECK(n == n2 && memcmp(buf_a, buf_b, (size_t)n * sizeof(int16_t)) != 0,
          "NOTE muda com a frequencia");
    CHECK(rms_of(buf_a, n) > 200.0 && rms_of(buf_b, n2) > 200.0,
          "NOTE audivel nas duas frequencias");

    /* Sample rate configuravel; 0 = padrao 16000. */
    n = jq_fidget_sound_render(JQ_SND_TEC, 0.85f, 0.0f, 8000, buf_a, BUF_MAX);
    CHECK(n == 12 * 8, "8000Hz: TEC tem 96 amostras");
    n = jq_fidget_sound_render(JQ_SND_TEC, 0.85f, 0.0f, 0, buf_a, BUF_MAX);
    CHECK(n == 12 * 16, "sample rate 0 = 16000 padrao");

    /* Truncamento pelo buffer: respeita max e ainda termina em zero. */
    n = jq_fidget_sound_render(JQ_SND_NOTE, 0.85f, 329.63f, SR, buf_a, 100);
    CHECK(n == 100, "trunca em max_samples");
    CHECK(buf_a[n - 1] > -328 && buf_a[n - 1] < 328,
          "truncado termina perto de zero");

    /* Entradas invalidas nao quebram nem escrevem. */
    CHECK(jq_fidget_sound_render(JQ_SND_NONE, 1.0f, 0.0f, SR, buf_a, BUF_MAX) == 0,
          "NONE nao gera som");
    CHECK(jq_fidget_sound_render(JQ_SND_TEC, 1.0f, 0.0f, SR, NULL, BUF_MAX) == 0,
          "out NULL retorna 0");
    CHECK(jq_fidget_sound_render(JQ_SND_TEC, 1.0f, 0.0f, SR, buf_a, 0) == 0,
          "max_samples 0 retorna 0");

    /* Mapeamento evento -> som dominante. */
    CHECK(jq_fidget_sound_for_events(JQ_FG_POP) == JQ_SND_POP, "POP -> pop");
    CHECK(jq_fidget_sound_for_events(JQ_FG_TEC) == JQ_SND_TEC, "TEC -> tec");
    CHECK(jq_fidget_sound_for_events(JQ_FG_ZIP) == JQ_SND_ZIP, "ZIP -> zip");
    CHECK(jq_fidget_sound_for_events(JQ_FG_NOTE) == JQ_SND_NOTE, "NOTE -> nota");
    CHECK(jq_fidget_sound_for_events(JQ_FG_BOUNCE) == JQ_SND_BOUNCE,
          "BOUNCE -> bounce");
    CHECK(jq_fidget_sound_for_events(JQ_FG_BUZZ) == JQ_SND_BUZZ, "BUZZ -> buzz");
    CHECK(jq_fidget_sound_for_events(JQ_FG_WIN) == JQ_SND_WIN, "WIN -> win");
    CHECK(jq_fidget_sound_for_events(JQ_FG_PET) == JQ_SND_CLICK, "PET -> clique");
    CHECK(jq_fidget_sound_for_events(JQ_FG_SQUEEZE) == JQ_SND_CLICK,
          "SQUEEZE -> clique");
    CHECK(jq_fidget_sound_for_events(JQ_FG_NONE) == JQ_SND_NONE, "NONE -> sem som");
    CHECK(jq_fidget_sound_for_events(JQ_FG_POP | JQ_FG_WIN) == JQ_SND_WIN,
          "WIN domina POP na mesma mascara");
    CHECK(jq_fidget_sound_for_events(JQ_FG_TEC | JQ_FG_BUZZ) == JQ_SND_BUZZ,
          "BUZZ domina TEC na mesma mascara");

    /* from_events sintetiza igual ao render do som mapeado. */
    n = jq_fidget_sound_from_events(JQ_FG_POP, 0.85f, 0.0f, SR, buf_a, BUF_MAX);
    n2 = jq_fidget_sound_render(JQ_SND_POP, 0.85f, 0.0f, SR, buf_b, BUF_MAX);
    CHECK(n > 0 && n == n2
          && memcmp(buf_a, buf_b, (size_t)n * sizeof(int16_t)) == 0,
          "from_events(POP) = render(POP)");
    n = jq_fidget_sound_from_events(JQ_FG_NOTE, 0.85f, 196.0f, SR, buf_a, BUF_MAX);
    CHECK(n == counts[JQ_SND_NOTE], "from_events(NOTE) gera a corda");
    CHECK(jq_fidget_sound_from_events(JQ_FG_NONE, 0.85f, 0.0f, SR,
                                      buf_a, BUF_MAX) == 0,
          "from_events(NONE) retorna 0");

    printf("%d checks, %d falhas\n", checks, fails);
    return fails ? 1 : 0;
}
