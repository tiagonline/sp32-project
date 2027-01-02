/* Som ASMR dos fidgets de traco branco no preto — sintese PCM.
 *
 * Nos reels sem musica o som e clique/toque seco e repetitivo
 * sincronizado com o dedo (ASMR): tec por dente, pop por bolha,
 * clique por toque. Sem melodia, sem som ambiente continuo.
 * Padrao sonoro: clique seco sincronizado com o dedo.
 *
 * Este modulo so SINTETIZA amostras int16 mono; nao toca nada.
 * Quem chama entrega o buffer pro alto-falante (na placa,
 * muse_audio_write do SDK; ligacao fica pra quando houver placa).
 *
 * Propriedades:
 *  - Deterministico: ruido vem de LCG proprio com seed fixa por som
 *    (sem rand() da libc); duas chamadas iguais = amostras iguais.
 *  - Sem alocacao dinamica; escreve no buffer do chamador.
 *  - Pico <= 0.85 do fundo de escala (sem clipping).
 *  - Envelope sempre decaindo a zero no fim (sem clique de corte),
 *    inclusive se max_samples truncar o som.
 *  - Sample rate configuravel; <= 0 usa o padrao de 16000 Hz
 *    (igual ao codec da placa).
 *
 * Demonstracao pra ouvir (WAVs em som-demo/):
 *   gcc -std=c11 -Wall -Wextra -Werror -Iinclude \
 *       src/fidget_sound.c tests/gen_fidget_sound_wav.c -lm \
 *       -o /tmp/gen_fidget_sound_wav && /tmp/gen_fidget_sound_wav som-demo
 * Teste:
 *   gcc -std=c11 -Wall -Wextra -Werror -Iinclude \
 *       src/fidget_sound.c tests/test_fidget_sound.c -lm \
 *       -o /tmp/test_fidget_sound && /tmp/test_fidget_sound
 */
#ifndef FIDGET_SOUND_H
#define FIDGET_SOUND_H

#include <stdint.h>
#include "fidget.h" /* mascara de eventos JQ_FG_* */

#ifdef __cplusplus
extern "C" {
#endif

#define JQ_FIDGET_SOUND_DEFAULT_SAMPLE_RATE 16000
/* Teto de pico (fracao do fundo de escala int16). */
#define JQ_FIDGET_SOUND_MAX_PEAK 0.85f

typedef enum {
    JQ_SND_NONE = -1,
    JQ_SND_TEC = 0,  /* catraca/dente: transiente + ressonancia 2.8kHz, ~12ms */
    JQ_SND_ZIP,      /* ziper: tec mais curto/agudo, 3.6kHz, ~8ms */
    JQ_SND_POP,      /* bolha: seno 900->300Hz + clique, ~45ms */
    JQ_SND_BOUNCE,   /* bolinha na parede: tec grave 1.6kHz, ~20ms, forca manda */
    JQ_SND_CLICK,    /* toque/troca de fidget: clique suave, ~6ms */
    JQ_SND_BUZZ,     /* catraca rapida: trem de tecs a ~90Hz, ~120ms */
    JQ_SND_NOTE,     /* corda dedilhada na freq dada, ~900ms */
    JQ_SND_WIN,      /* labirinto: dois pops suaves ascendentes, ~140ms */
    JQ_SND_NHAC,     /* bocada do Comer: dois nhacs macios, ~260ms */
    JQ_SND_TOQUE,    /* Cuidar: toque macio num botao, ~50ms */
    JQ_SND_AU,       /* Cuidar: latido alegre "au au", ~260ms */
    JQ_SND_HUMHUM,   /* Cuidar: recusa gentil, duas notas graves, ~280ms */
    JQ_SND_BOCEJO,   /* Cuidar: bocejo, ~300ms */
    JQ_SND_PED_FOME,    /* pedidos na Home: ronco da barriga, ~280ms */
    JQ_SND_PED_SUJEIRA, /* quatro tiques de coceira, ~255ms */
    JQ_SND_PED_CARINHO, /* Mi5-Sol5, ~280ms */
    JQ_SND_PED_DODOI,   /* La4-Fa4, ~300ms */
    JQ_SND_PED_TEDIO,   /* Sol4-Do5-Sol5, ~260ms */
    JQ_SND_COUNT
} jq_fidget_sound_t;

/* Duracao nominal do som em ms (0 pra JQ_SND_NONE/invalido). */
int jq_fidget_sound_duration_ms(jq_fidget_sound_t snd);

/* Sintetiza `snd` em `out` (int16 mono), no maximo `max_samples`.
 * Retorna o numero de amostras escritas (0 se out/max invalidos).
 *  strength: 0..1 (forca do evento; no BOUNCE e a forca da batida).
 *            <= 0 ou NaN = forca padrao (0.75); > 1 satura em 1.
 *  freq_hz:  so pro JQ_SND_NOTE (ex.: jq_string_freq_hz[i]);
 *            <= 0 = mi agudo (329.63 Hz). Ignorado nos outros sons.
 *  sample_rate: <= 0 = 16000 Hz. */
int jq_fidget_sound_render(jq_fidget_sound_t snd, float strength,
                           float freq_hz, int sample_rate,
                           int16_t *out, int max_samples);

/* Som dominante pra uma mascara de eventos JQ_FG_* do nucleo.
 * Prioridade (mais saliente primeiro):
 *   WIN > NOTE > POP > BUZZ > ZIP > TEC > BOUNCE
 *   > ANGRY/DIZZY (buzz) > PET/SQUEEZE/CALM (clique suave).
 * JQ_FG_NONE ou mascara desconhecida -> JQ_SND_NONE. */
jq_fidget_sound_t jq_fidget_sound_for_events(int event_mask);

/* Atalho: mapeia a mascara e sintetiza. Retorna amostras escritas
 * (0 se nenhum evento tem som). Mesmos parametros do render. */
int jq_fidget_sound_from_events(int event_mask, float strength,
                                float freq_hz, int sample_rate,
                                int16_t *out, int max_samples);

#ifdef __cplusplus
}
#endif
#endif /* FIDGET_SOUND_H */
