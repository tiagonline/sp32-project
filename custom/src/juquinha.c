/* Juquinha — maquina de emocoes/personalidade, telas, lip-sync, AOD.
 * C11 portatil, sem alocacao dinamica: cabe no ESP32-S3 e no desktop.
 */
#include "juquinha.h"

static int clampi(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void jq_init(jq_state_t *st, int hour) {
    st->screen = JQ_SCREEN_HOME;
    st->emotion = JQ_EMO_NEUTRAL;
    st->needs.satiety = 80;
    st->needs.energy = 80;
    st->needs.affection = 70;
    st->needs.mood = 10;
    st->needs.hygiene = 80;
    st->needs.health = 90;
    st->needs.study = 40;
    st->sleeping = false;
    st->decay_ms = 0;
    st->hour = clampi(hour, 0, 23);
    st->emotion_ms = 0;
    st->speaking = false;
    st->listening = false;
}

/* Emocao de fundo derivada das necessidades/hora, quando nao ha
 * emocao transitoria (carinho, bronca, fala) mandando. */
static jq_emotion_t base_emotion(const jq_state_t *st) {
    if (st->speaking) return JQ_EMO_SPEAKING;
    if (st->listening) return JQ_EMO_LISTENING;
    if (st->sleeping) return JQ_EMO_SLEEPY;
    if (st->needs.health < 30) return JQ_EMO_CRYING;
    if (st->needs.hygiene < 25) return JQ_EMO_SARCASTIC;
    if (st->needs.energy < 20 || st->hour >= 23 || st->hour < 6)
        return JQ_EMO_SLEEPY;
    if (st->needs.satiety < 25) return JQ_EMO_HUNGRY;
    if (st->needs.affection < 20) return JQ_EMO_CRYING;
    if (st->needs.mood <= -50) return JQ_EMO_ANGRY;
    if (st->needs.mood <= -20) return JQ_EMO_SARCASTIC;
    if (st->needs.mood >= 40) return JQ_EMO_HAPPY;
    return JQ_EMO_NEUTRAL;
}

static void set_transient(jq_state_t *st, jq_emotion_t e, uint32_t ms) {
    st->emotion = e;
    st->emotion_ms = ms;
}

void jq_event(jq_state_t *st, jq_event_t ev, uint32_t dt_ms) {
    jq_needs_t *n = &st->needs;
    switch (ev) {
    case JQ_EV_TICK: {
        /* Decaimento lento: ~1 ponto a cada 2 min acordado. */
        static const uint32_t STEP_MS = 120000;
        st->decay_ms += dt_ms;
        uint32_t steps = st->decay_ms / STEP_MS;
        st->decay_ms %= STEP_MS;
        for (uint32_t i = 0; i < steps; i++) {
            n->satiety = clampi(n->satiety - 1, 0, 100);
            n->affection = clampi(n->affection - 1, 0, 100);
            n->hygiene = clampi(n->hygiene - 1, 0, 100);
            n->study = clampi(n->study - 1, 0, 100);
            if (n->satiety < 25 || n->hygiene < 25)
                n->health = clampi(n->health - 2, 0, 100);
            if (st->screen == JQ_SCREEN_AOD || st->sleeping)
                n->energy = clampi(n->energy + 2, 0, 100); /* dormindo */
            else
                n->energy = clampi(n->energy - 1, 0, 100);
            /* humor relaxa devagar pro neutro */
            if (n->mood > 0) n->mood--;
            else if (n->mood < 0) n->mood++;
        }
        if (st->emotion_ms > 0) {
            st->emotion_ms = dt_ms >= st->emotion_ms
                                 ? 0 : st->emotion_ms - dt_ms;
        }
        if (st->emotion_ms == 0 && !st->speaking && !st->listening)
            st->emotion = base_emotion(st);
        break;
    }
    case JQ_EV_PET:
        n->affection = clampi(n->affection + 12, 0, 100);
        n->mood = clampi(n->mood + 15, -100, 100);
        set_transient(st, JQ_EMO_HAPPY, 4000);
        break;
    case JQ_EV_FEED:
        n->satiety = clampi(n->satiety + 45, 0, 100);
        n->mood = clampi(n->mood + 10, -100, 100);
        set_transient(st, JQ_EMO_HAPPY, 5000);
        break;
    case JQ_EV_BITE:
        /* Evento separado do JQ_EV_FEED (+45, compatibilidade): a cena
         * Comer paga +11 por bocada arrastada, 4 bocadas por refeicao. */
        n->satiety = clampi(n->satiety + 11, 0, 100);
        n->mood = clampi(n->mood + 3, -100, 100);
        set_transient(st, JQ_EMO_HAPPY, 2500);
        break;
    case JQ_EV_BELLYACHE:
        n->health = clampi(n->health - 10, 0, 100);
        n->mood = clampi(n->mood - 12, -100, 100);
        set_transient(st, JQ_EMO_CRYING, 4000);
        break;
    case JQ_EV_PLAY:
        n->affection = clampi(n->affection + 8, 0, 100);
        n->energy = clampi(n->energy - 6, 0, 100);
        n->mood = clampi(n->mood + 12, -100, 100);
        set_transient(st, JQ_EMO_HAPPY, 6000);
        break;
    case JQ_EV_SCOLD:
        n->mood = clampi(n->mood - 35, -100, 100);
        n->affection = clampi(n->affection - 10, 0, 100);
        set_transient(st,
                      n->mood <= -50 ? JQ_EMO_CRYING : JQ_EMO_ANGRY, 6000);
        break;
    case JQ_EV_SILLY:
        n->mood = clampi(n->mood - 8, -100, 100);
        set_transient(st, JQ_EMO_SARCASTIC, 5000);
        break;
    case JQ_EV_LEFT_ALONE:
        n->affection = clampi(n->affection - 30, 0, 100);
        n->mood = clampi(n->mood - 20, -100, 100);
        set_transient(st, JQ_EMO_CRYING, 8000);
        break;
    case JQ_EV_BATH:
        n->hygiene = 100;
        set_transient(st, JQ_EMO_HAPPY, 4000);
        break;
    case JQ_EV_SCRUB:
        /* Evento separado do JQ_EV_BATH (=100, compatibilidade): a
         * cena Banho paga a limpeza aos poucos, conforme o gesto;
         * dt_ms carrega quantos pontos este trecho rendeu. */
        n->hygiene = clampi(n->hygiene + (int)dt_ms, 0, 100);
        if (n->hygiene >= 100)
            set_transient(st, JQ_EMO_HAPPY, 4000);
        break;
    case JQ_EV_BATH_REFUSE:
        /* Insistiu no banho ja limpo: -5 de humor, higiene intacta. */
        n->mood = clampi(n->mood - 5, -100, 100);
        set_transient(st, JQ_EMO_ANGRY, 4000);
        break;
    case JQ_EV_STUDY:
        n->study = clampi(n->study + 20, 0, 100);
        n->energy = clampi(n->energy - 8, 0, 100);
        set_transient(st, JQ_EMO_THINKING, 4000);
        break;
    case JQ_EV_STUDY_HIT:
        /* Evento separado do JQ_EV_STUDY (+20/-8, compatibilidade):
         * a cena Estudar paga +4 por acerto, mesmo apos erro. */
        n->study = clampi(n->study + 4, 0, 100);
        set_transient(st, JQ_EMO_HAPPY, 2500);
        break;
    case JQ_EV_LESSON:
        /* Custo da licao, cobrado uma vez no 1o acerto. */
        n->energy = clampi(n->energy - 8, 0, 100);
        break;
    case JQ_EV_MEDICINE:
        n->health = clampi(n->health + 40, 0, 100);
        set_transient(st, JQ_EMO_SARCASTIC, 3000); /* remedio e ruim */
        break;
    case JQ_EV_MED_REFUSE:
        /* Insistiu no remedio sem precisar: -5 de humor, saude intacta. */
        n->mood = clampi(n->mood - 5, -100, 100);
        set_transient(st, JQ_EMO_ANGRY, 3000);
        break;
    case JQ_EV_ILL_DRAIN: {
        /* Doenca tira devagar ate o piso 30: ele nunca morre. */
        int pts = (int)dt_ms;
        if (pts > 0 && n->health > 30) {
            n->health -= pts;
            if (n->health < 30) n->health = 30;
        }
        break;
    }
    case JQ_EV_VACCINE:
        n->mood = clampi(n->mood + 5, -100, 100);
        set_transient(st, JQ_EMO_HAPPY, 3000);
        break;
    case JQ_EV_PLAY_TURN:
        /* Evento separado do JQ_EV_PLAY (+8/-6/+12, compatibilidade):
         * a cena Brincar paga por jogada (bola/cabo = 1, partida de
         * jabuticaba = 3, ou seja +6/-6/+12). */
        n->affection = clampi(n->affection + 2, 0, 100);
        n->energy = clampi(n->energy - 2, 0, 100);
        n->mood = clampi(n->mood + 4, -100, 100);
        set_transient(st, JQ_EMO_HAPPY, 4000);
        break;
    case JQ_EV_SLEEP:
        st->sleeping = !st->sleeping;
        st->emotion_ms = 0;
        st->emotion = base_emotion(st);
        break;
    case JQ_EV_WAKE_ANGRY:
        /* Evento separado do JQ_EV_SLEEP (que segue alternando):
         * acordado na marra fica puto; com energia < 50 ainda
         * perde 10 de humor. */
        st->sleeping = false;
        if (n->energy < 50) n->mood = clampi(n->mood - 10, -100, 100);
        set_transient(st, JQ_EMO_ANGRY, 6000);
        break;
    case JQ_EV_WAKE_WORD:
        st->sleeping = false;
        st->listening = true;
        st->screen = JQ_SCREEN_LISTEN;
        st->emotion = JQ_EMO_LISTENING;
        st->emotion_ms = 0;
        break;
    case JQ_EV_USER_SPOKE:
        st->listening = false;
        set_transient(st, JQ_EMO_THINKING, 15000);
        break;
    case JQ_EV_REPLY_START:
        st->speaking = true;
        st->screen = JQ_SCREEN_SPEAKING;
        st->emotion = JQ_EMO_SPEAKING;
        st->emotion_ms = 0;
        break;
    case JQ_EV_REPLY_END:
        st->speaking = false;
        st->screen = JQ_SCREEN_HOME;
        st->emotion = base_emotion(st);
        break;
    }
}

void jq_goto(jq_state_t *st, jq_screen_t screen) {
    if (screen < JQ_SCREEN_COUNT) st->screen = screen;
}

void jq_swipe(jq_state_t *st, int dir) {
    /* Paginas navegaveis: todas menos o AOD (repouso). */
    int pages = JQ_SCREEN_AOD; /* 0..AOD-1 */
    int cur = (int)st->screen;
    if (cur >= pages) cur = 0;
    cur = (cur + (dir >= 0 ? 1 : -1) + pages) % pages;
    st->screen = (jq_screen_t)cur;
}

const char *jq_tone_hint(const jq_state_t *st) {
    switch (st->emotion) {
    case JQ_EMO_HAPPY:     return "animado, carinhoso, rabo abanando";
    case JQ_EMO_SARCASTIC: return "sarcastico, olho meio fechado, resposta atravessada mas util";
    case JQ_EMO_ANGRY:     return "puto, curto e grosso, mas resolve";
    case JQ_EMO_CRYING:    return "tristinho, pede carinho, voz baixa";
    case JQ_EMO_SLEEPY:    return "sonolento, bocejando, respostas curtas";
    case JQ_EMO_HUNGRY:    return "com fome, reclama da barriga, pede comida";
    case JQ_EMO_LISTENING: return "atento, orelha em pe";
    case JQ_EMO_THINKING:  return "pensando, cabecinha inclinada";
    case JQ_EMO_SPEAKING:  return "falando";
    default:               return "neutro, companheiro";
    }
}

const char *jq_emotion_name(jq_emotion_t e) {
    static const char *names[JQ_EMO_COUNT] = {
        "neutro", "feliz", "sarcastico", "puto", "chorando",
        "sono", "fome", "ouvindo", "pensando", "falando"
    };
    return (e >= 0 && e < JQ_EMO_COUNT) ? names[e] : "?";
}

const char *jq_screen_name(jq_screen_t s) {
    static const char *names[JQ_SCREEN_COUNT] = {
        "Home/Pet", "Escuta", "Navegacao", "Agenda",
        "Luzes/Casa", "Clima", "Respondendo", "AOD"
    };
    return (s >= 0 && s < JQ_SCREEN_COUNT) ? names[s] : "?";
}

/* ---------- Lip-sync ---------- */
void jq_lipsync_init(jq_lipsync_t *ls) {
    ls->envelope = 0.0f;
    ls->prev = 0.0f;
    ls->mouth = JQ_MOUTH_CLOSED;
    ls->hold_ms = 0;
}

jq_mouth_t jq_lipsync_feed(jq_lipsync_t *ls, float level, uint32_t dt_ms) {
    if (level < 0.0f) level = 0.0f;
    if (level > 1.0f) level = 1.0f;
    ls->prev = ls->envelope;
    /* Ataque rapido, relaxamento mais lento: boca acompanha a silaba
     * sem tremer em cada bloco de audio. */
    float k = level > ls->envelope ? 0.65f : 0.30f;
    ls->envelope += (level - ls->envelope) * k;

    if (ls->hold_ms > dt_ms) { ls->hold_ms -= dt_ms; return ls->mouth; }
    ls->hold_ms = 0;

    float e = ls->envelope;
    jq_mouth_t next;
    if (e < 0.08f)      next = JQ_MOUTH_CLOSED;
    else if (e < 0.28f) next = JQ_MOUTH_HALF;
    else if (e < 0.55f && e < ls->prev - 0.05f)
        next = JQ_MOUTH_ROUND; /* queda suave: som de o/u fechando */
    else                next = JQ_MOUTH_OPEN;

    if (next != ls->mouth) {
        ls->mouth = next;
        ls->hold_ms = 45; /* visema minimo ~45ms */
    }
    return ls->mouth;
}

/* ---------- AOD anti burn-in ---------- */
void jq_aod_offset(uint32_t now_ms, int *dx, int *dy) {
    /* Percorre um quadradinho de 5x5 px, um passo a cada 60 s. */
    static const int path[8][2] = {
        {0,0},{2,0},{2,2},{0,2},{-2,2},{-2,0},{-2,-2},{0,-2}
    };
    uint32_t idx = (now_ms / 60000u) % 8u;
    *dx = path[idx][0];
    *dy = path[idx][1];
}
