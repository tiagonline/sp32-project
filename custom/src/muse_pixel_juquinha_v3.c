/* Juquinha v3 — grillme rodada 2 do Ti (25/12/2026).
 * - Cenario acompanha o externo: Home dia/noite/chuva (arte v3, sem placas
 *   estaticas), chuva e vaga-lumes animados por codigo.
 * - Relogio/legenda REAIS em overlay desenhado por codigo (fonte pixel 3x5):
 *   hora do sistema (simulador: relogio do host; placa: RTC/NTP depois).
 * - Navegacao (28/12/2026, desenho do Ti): Home limpa com duas
 *   bolinhas embaixo (coracao 8-bit = Cuidar, Menu ao lado);
 *   Menu com fundo igual ao
 *   da Home e os mesmos icones vaga-lume maiores (Agenda/Luzes/
 *   Clima/Fidgets). Voltar de subpagina retorna ao Menu se veio
 *   dele. Lua = AOD. Swipe vertical vira reserva.
 * - AOD: preto AMOLED, so a face + relogio ambar, expressao por emocao/hora,
 *   anti burn-in do nucleo, transicao fade+zoom ao acionar. No simulador:
 *   tecla S (sleep) ou F7 (off) entra no AOD; toque/clique sai. Na placa:
 *   botao fisico (mode OFF) / toque na lua.
 * Overrides de simulador (screenshots deterministicas, sem efeito na placa):
 *   JQ_SIM_PAGE=home|escuta|respondendo|agenda|luzes|clima|aod
 *   JQ_SIM_ENV=dia|noite|chuva   JQ_SIM_TIME=HH:MM
 *   JQ_SIM_CAPTION="texto"       JQ_SIM_AOD_ANIM=0..1 (progresso transicao)
 *   JQ_SIM_WEATHER_FILE=arquivo.json (em vez de buscar Open-Meteo)
 * Weather (25/12/2026): Open-Meteo via modulo weather.c (cache
 * 15 min, fallback offline). Desktop busca com curl; na placa a busca e
 * esp_http_client HTTPS alimentando o mesmo cache (docs/weather.md).
 * Chuva real liga a variante chuva da Home; Clima mostra dado real.
 * Fidgets V1 (25/12/2026, mockups aprovados): pagina Fidgets (menu v2,
 * bolha+apertar ativos, spinner/violao/catraca em breve), bolha pra
 * estourar e apertar o Juquinha em branco sobre preto AMOLED. Toque
 * completo pressionar/arrastar/soltar (juquinha_ui_touch); wake word e
 * botao interrompem via mode; 2 min sem tocar cai pro AOD.
 *   JQ_SIM_PAGE=fidgets|bolha|apertar|spinner|violao|catraca
 *   JQ_SIM_FIDGET=estourada|careta|puto|feliz|giro|corda|tec
 * Fidgets V2 (25/12/2026, requisitos do Ti): spinner com inercia real
 * e freio do dedo, corda de violao vibrando (rasqueado, notas mi..mi),
 * catraca fluida com lingueta de mola e tec por dente. Os 5 ativos.
 * Correcao do Ti (25/12): sem doguinho nas telas de fidget, so a
 * animacao (excecao: Apertar, que e a face); violao com cordas
 * centradas sobre a boca circular.
 * Bolinha solta (25/12, pedido do Ti): fisica 2D, bate na borda circular
 * rebatendo e perdendo velocidade ate repousar no fundo. No simulador
 * arrastar inclina a mesa e chacoalhar da impulso; na placa a gravidade
 * vem do IMU da Waveshare 1.75 (confirmar com a placa na mao).
 *   JQ_SIM_PAGE=bolinha  JQ_SIM_FIDGET=bolinha (em acao p/ screenshot)
 * Labirinto circular (25/12, ideia da foto de referência): aneis concentricos
 * com abertura, bolinha rolando pelos corredores ate o centro; inclinar
 * move (IMU na placa, arrastar simula), chegou comemora e gera variacao.
 *   JQ_SIM_PAGE=labirinto  JQ_SIM_FIDGET=labirinto (bolinha no corredor)
 * Ajustes do Ti (25/12, noite): dentro de cada fidget sem hora, sem
 * titulo e sem seta — tela limpa, animacao centrada no aro (116,116).
 * Voltar = swipe esquerda->direita da borda, em todos os fidgets,
 * no menu e nas subpaginas (agenda/luzes/clima).
 * Ziper (27/12/2026): puxar o cursor pra baixo abre em V acima dele
 * (dentes intercalados abaixo), pra cima fecha; tec por dente no
 * nucleo. So toque, sem IMU. Menu Fidgets com 8 atalhos (3+3+2).
 *   JQ_SIM_PAGE=ziper  JQ_SIM_FIDGET=ziper (meio aberto p/ screenshot)
 * Visual traco branco no preto (27/12/2026, pedido do Ti):
 * fidgets de traco em branco puro sobre preto puro,
 * linha fina/pontilhada, tela redonda TODA preenchida SEM moldura
 * nem borda mediando (Ti, 27/12: "tela toda preenchida sem borda"), sem
 * preenchimento cinza, brilho, faisca decorativa nem texto. Fisica e
 * gestos intactos. Excecao: Apertar mantem a face do Juquinha
 * reconhecivel, tambem sem moldura e preenchendo a tela.
 * Visual v4-v8 (27/12/2026, serie integrada): pomar em camadas com
 * ambiente animado, calendario com data real (jq_calendar.h), sprite
 * 8-bit com rosto desenhado por codigo e transicao entre humores
 * (jq_face.h), tela Cuidar (comer/banho/brincar/estudar/saude/dormir
 * com necessidades), memoria do bichinho persistida (jq_save.h; NVS
 * na placa, arquivo JQ_SIM_SAVE no simulador) e minijogos Pega a
 * Jabuticaba e Continhas (jq_games.h).
 *   JQ_SIM_PAGE=cuidar|brincar|estudar (seed fixa)
 *   JQ_SIM_PEDIDOS=fome|sono|sujeira|carinho|dodoi|tedio (Home)
 *   JQ_SIM_ESTUDAR=pensando|acertou|errou|voltou|nota|cansado|
 *                  cheia|cores|figura|abc
 * Cenas proprias de cuidado (27/12/2026, pedido do Ti): Comer,
 * Banho (escovinha segue o dedo, espuma nasce onde esfrega, bolhas
 * sobem e estouram com ploc, enxague no fim), Saude e Dormir
 * (quartinho, Zzz; toque acorda, voltar mantem dormindo).
 * Recompensa uma vez por entrada (jq_care_scenes.h).
 * Comer com cardapio variado (27/12/2026, pedido do Ti): torta,
 * jabuticaba, bolo de cenoura, melancia, sanduiche e coxinha em
 * rodizio sem repetir seguido (1a entrada da sessao = torta); cada
 * toque e uma bocada com cabeca abaixando, boca mastigando,
 * bochecha estufada, migalhas, mordida visivel e som de nhac
 * (JQ_SND_NHAC pelo mesmo hook dos fidgets).
 *   JQ_SIM_PAGE=comer|banho|saude|dormir
 *   JQ_SIM_FOOD=torta|jabuticaba|bolo|melancia|sanduiche|coxinha
 * Comer interativo (30/12/2026, mockup aprovado no conceito): 3
 * pratos rodiziando entre as 6 comidas, arrastar ate a boca (olhos
 * seguem, alvo dourado), +11 por bocada (JQ_EV_BITE; JQ_EV_FEED
 * intacto), recusa acima de 90, dor de barriga ao insistir (-10),
 * favorito do dia, cafe/janta, puto fazendo charme e anti-farm ate
 * a fome voltar (jq_care_scenes.h). Cena em redesenho animado.
 *   JQ_SIM_COMER=parado|arrastando|mordendo|satisfeito|recusa|dor|
 *                cafe|janta|puto (estado forcado p/ screenshot)
 * Dormir interativo (31/12/2026, mockup aprovado pelo Ti): quarto
 * com o abajur real de jq_bg_luzes e cordinha por codigo (hitbox
 * r=18), cobertor arrastavel (dormindo = coberto + escuro), sonho
 * em nuvem (osso/bola/jabuticaba sem repetir), resmungo nos 2
 * primeiros toques e 3o acorda puto (-10 humor so energia < 50,
 * JQ_EV_WAKE_ANGRY). Energia < 20: bocejo e recusa Brincar/
 * Estudar. Anti-farm: sessao preserva estado ao sair/reentrar.
 * Cena em redesenho animado (12,5 fps).
 *   JQ_SIM_DORMIR=acordado|apagada|dormindo|sonho-osso|sonho-bola|
 *                 sonho-jabuticaba|resmungo|puto|bocejo
 * Banho interativo (31/12/2026, mockup aprovado pelo Ti): 3 etapas
 * com as ferramentas do cenario (escovinha esfrega/espuma,
 * chuveirinho enxagua, toalha seca), sacudida + CHEIROSO, limpeza
 * gradual (JQ_EV_SCRUB), recusa ja limpo (foge, insistir -5),
 * sujo demais so mostra (-2 saude/2 min ja existe), agua fria no
 * calor via jq_temp_heat() e anti-farm por sessao. Cena em
 * redesenho animado (12,5 fps).
 *   JQ_SIM_BANHO=sujo|esfregando|enxaguando|secando|sacudindo|
 *                cheiroso|recusa|frio|descuidado
 * Saude e vacina interativa (31/12/2026, mockup aprovado pelo
 * Ti): consultorio por codigo, 3 ferramentas em carta (termometro
 * mede 2 s, colher arrastavel cura +40 ou recusa, carimbo de
 * vacina sem agulha com medinho, consolo de carinho e selo de
 * coragem), doencas que nunca matam (piso 30), vacina de 30 dias
 * e anti-farm persistente na chave juquinha/saude (jq_saude.h),
 * sem tocar no save pet de 48 bytes. Cena animada (12,5 fps).
 *   JQ_SIM_SAUDE=saudavel|vencida|resfriado|pulga|barriga|medindo|
 *                febre|colher|curado|recusa|medinho|pic|consolo|
 *                selo|em-dia
 * Brincar interativo (01/01/2027, mockup aprovado pelo Ti, ultima
 * das 6 cenas do Cuidar): pomar vivo (entardecer/noite/frio/calor),
 * 3 cartas (bola pra buscar de costas sem sprite novo, cabo de
 * guerra segurando e puxando, Pega a Jabuticaba integrado), chuva
 * dentro de casa com bola de meia e escorregao no tapete, festa na
 * 10a jogada e deita cansado, energia < 20 abre deitado (recusa
 * sem punicao, como o Estudar). Paga so no fim da jogada
 * (JQ_EV_PLAY_TURN +2/-2/+4; partida de jabuticaba vale 3),
 * anti-farm de sessao em RAM (jq_brincar.h), save intacto.
 * Cena animada (12,5 fps).
 *   JQ_SIM_BRINCAR=esperando|peteleco|correndo|pegou|voltando|
 *                  entregou|cabo|soltou|jabuticaba|nhac|fim|festa|
 *                  cansado|recusa|chuva|escorregao|noite|calor
 * Balao de resposta (v9): legenda real do Muse vira balao de fala.
 * Fidgets v10 (27/12/2026): visual 8-bit colorido (bloco 2x2 tingido
 * por fidget), menu direto (ultimo item VOLTAR), aba de
 * voltar na borda, cortes corrigidos (ziper sobe, Newton limitado,
 * parede do labirinto), Apertar com o sprite do Juquinha amassando,
 * som no alto-falante via muse_voice_play_sound (placa) e vibracao
 * por evento no GPIO16 (jq_haptic.h; simulador: JQ_SIM_HAPTIC=1).
 * Atividade/popup/sono (28/12/2026, mockups aprovados, jq_status.h):
 * cartel com estado do SDK + cronometro (sem nome de ferramenta),
 * popup de dado grande extraido da resposta (toque dispensa) e sono
 * economico apos 30 s sem interacao (preto puro, relogio, bateria;
 * na bateria o corte de energia aos 150 s so acontece na placa).
 * AOD manual (luinha) continua existindo; o sono e o automatico.
 *   JQ_SIM_PAGE=sono  JQ_SIM_BATTERY=82
 *   JQ_SIM_ACTIVITY=pensando:14
 *   JQ_SIM_POPUP="MONITOR S5|R$ 1.250|bateu no seu teto!"
 * Cara por estado (28/12/2026, pedido do Ti): ouvindo orelha em pe e
 * olho atento, pensando olho pra cima/lado com pontinhos, falando boca
 * no lip-sync, erro puto/confuso com selinho "!". So os estados que o
 * SDK expoe; transicao suave pelo jq_face_step. Humor do bichinho
 * continua mandando fora da conversa.
 * Tela de carregamento (28/12/2026, desenho aprovado pelo Ti): preto
 * puro, aro grosso preenchido em volta da tela com pontas
 * arredondadas e cor viajando vermelho->laranja->amarelo->verde ao
 * longo da barra, percentual pequeno embutido na linha do aro no
 * topo, sem texto nem relogio. O Juca fica mais ativo conforme
 * carrega (sonolento -> acordado -> olho esbugalhado a 100%) com
 * movimento leve continuo (respiracao/balanco + deslocamento anti
 * burn-in do AOD) pra nao marcar o AMOLED. Plugou entra (sem
 * interromper conversa/fidget/jogo/cena: espera tela calma), toque
 * volta pra Home e nao reentra ate desplugar/replugar, desplugou
 * sai; a 100% no cabo fica ate toque/desplugar.
 *   JQ_SIM_PAGE=carregando JQ_SIM_BATTERY=70 (carregando forcado)
 *   JQ_SIM_CHARGING=1 (forca carregando em qualquer tela)
 * Tela Clima varia com a condicao real (28/12/2026, pedido do Ti):
 * sol (solzao com raios + oculos no Juca), nublado (cinzento +
 * nuvenzonas), chuva (gotas animadas + guarda-chuva aberto) e noite
 * (lua/estrelas), selecao pura jq_clima_scene() em jq_sky.h — chuva
 * manda mesmo a noite, depois noite, nublado de dia, resto sol; sem
 * rede mantem arte base + SEM REDE. Plaquinha de dados nao tinge.
 *   JQ_SIM_PAGE=clima JQ_SIM_CLIMA=sol|nublado|chuva|noite
 *   (forca a variante com dado de exemplo, sem buscar rede)
 * Temperatura no cenario (29/12/2026, pedido do Ti): Home e Menu
 * mudam gradual com s_wx.temp_c — frio (cheio <=8 C, some aos
 * 18 C) puxa azulado, Juca solta fumacinha e treme de leve; calor
 * (nasce >28 C, cheio >=35 C) puxa dourado, sol mais forte, Juca
 * sua e bota a lingua pra fora. Chuva/noite atenuam o calor,
 * noite reforca o frio; sem dado, nenhum efeito. Fatores puros
 * jq_temp_cold/heat/effect() em jq_sky.h.
 *   JQ_SIM_TEMP=8|24|38 (forca a temperatura, screenshot)
 * Menu 5 bolinhas + Configs (29/12/2026, desenho aprovado pelo Ti):
 * Menu alinhado 3+2 do mesmo tamanho (Agenda/Luzes/Clima/Fidgets/
 * Configs, icones sem mudar) e tela Configs rolavel estilo menus
 * suaves chamando muse_settings_* de verdade (tempo de tela, dormir
 * quando carregado, brilho, volume, alto-falante, Wi-Fi com lista de
 * redes, vibracao, sons dos fidgets salvo proprio, Bluetooth,
 * Bateria e Sobre em status). O tempo de tela do usuario
 * manda no sono economico (nunca = nao dorme sozinho; corte de
 * energia na bateria = max(150 s, timeout + 120 s); carregado com
 * "dormir quando carregado" desligado segura a tela acesa).
 *   JQ_SIM_PAGE=configs|wifi  JQ_SIM_CONFIGS_SCROLL=<px logicos>
 * Toque leve no BOOT (29/12/2026, pedido do Ti): igual celular —
 * apertar e soltar em <250 ms apaga pra tela de sono economico em
 * tela calma (Home/Menu/Configs/subpaginas) e acorda pra Home
 * dormindo; segurar continua push-to-talk. Conversa/fidget/jogo/
 * cena/carregamento nao apagam no toque. Bordas da tecla fisica
 * vem do patch JUQUINHA_BOOT_TAP (install_v3.sh) em muse_input.c;
 * logica pura jq_boot_decide() em jq_status.h.
 */
#define _POSIX_C_SOURCE 200809L
#include "muse_pixel.h"
#include "juquinha.h"
#include "weather.h"
#include "fidget.h"
#include "fidget_sound.h"
#include "jq_sndq.h"
#include "jq_calendar.h"
#include "jq_face.h"
#include "jq_games.h"
#include "jq_care_scenes.h"
#include "jq_estudar.h"
#include "jq_saude.h"
#include "jq_brincar.h"
#include "jq_save.h"
#include "jq_caption.h"
#include "jq_haptic.h"
#include "jq_pedidos.h"
#include "jq_sky.h"
#include "jq_ui.h"
#include "jq_fgdraw.h"
#include "jq_imu.h"
#ifdef ESP_PLATFORM
#include "driver/i2c_master.h"
#endif
#include "jq_status.h"
#include "jq_configs.h"
#include "muse_settings.h"
#include "muse_wifi.h"
#include "muse_ble.h"
#include "esp_app_desc.h"
#ifdef ESP_PLATFORM
#include "driver/gpio.h"
#include "muse_input.h" /* muse_input_request_power_off */
#include "esp_timer.h"
#endif
#ifdef ESP_PLATFORM
#include "nvs.h"
#endif
#include "juquinha_art_v2.h"   /* sprite + escuta/respondendo */
#include "juquinha_art_v3.h"   /* home dia/noite/chuva, clima, agenda, luzes */
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include <math.h>

enum { PAGE_HOME = 0, PAGE_ESCUTA, PAGE_RESPONDENDO, PAGE_AGENDA,
       PAGE_LUZES, PAGE_CLIMA, PAGE_BOLHA, PAGE_APERTAR,
       PAGE_SPINNER, PAGE_VIOLAO, PAGE_CATRACA, PAGE_BOLINHA, PAGE_LABIRINTO,
       PAGE_ZIPER, PAGE_MENU, PAGE_NEWTON, PAGE_BOLHAS, PAGE_DINO,
       PAGE_CUIDAR, PAGE_BRINCAR, PAGE_ESTUDAR, PAGE_COMER, PAGE_BANHO,
       PAGE_SAUDE, PAGE_DORMIR, PAGE_SONO, PAGE_AOD, PAGE_CARREGANDO,
       PAGE_NAVEGACAO, PAGE_CONFIGS, PAGE_WIFI, PAGE_COUNT };
/* jq_status.h espelha estes valores pra logica pura do BOOT */
_Static_assert((int)PAGE_HOME == JQ_PAGE_HOME
            && (int)PAGE_MENU == JQ_PAGE_MENU
            && (int)PAGE_SONO == JQ_PAGE_SONO
            && (int)PAGE_AOD == JQ_PAGE_AOD
            && (int)PAGE_CONFIGS == JQ_PAGE_CONFIGS
            && (int)PAGE_COUNT == JQ_PAGE_COUNT, "PAGE_* != JQ_PAGE_*");
enum { ENV_DIA = 0, ENV_NOITE, ENV_CHUVA };
enum { D_NEUTRO, D_FELIZ, D_PISCANDO, D_OUVINDO, D_FALA0, D_FALA1, D_FALA2,
       D_FALA3, D_PUTO, D_SARCASTICO, D_CHORO, D_SONO, D_FOME, D_COUNT };
/* 3 corpos (orelhas); o rosto vem do jq_face.h */
static const uint8_t *const DOG_PIX[D_COUNT] = {
    jq_dog_neutro, jq_dog_neutro, jq_dog_neutro, jq_dog_ouvindo, jq_dog_neutro, jq_dog_neutro, jq_dog_neutro, jq_dog_neutro, jq_dog_triste, jq_dog_neutro, jq_dog_triste, jq_dog_triste, jq_dog_neutro };
static const uint16_t *const DOG_PAL[D_COUNT] = {
    jq_dog_neutro_pal, jq_dog_neutro_pal, jq_dog_neutro_pal, jq_dog_ouvindo_pal, jq_dog_neutro_pal, jq_dog_neutro_pal, jq_dog_neutro_pal, jq_dog_neutro_pal, jq_dog_triste_pal, jq_dog_neutro_pal, jq_dog_triste_pal, jq_dog_triste_pal, jq_dog_neutro_pal };
static int in_circle(int lx, int ly, int cx, int cy, int r);
static int face_overlay(int sx, int sy, uint16_t *out);
static void face_update(uint32_t dt_ms);
static jq_face_t s_face;
static jq_caption_t s_cap;          /* resposta do Muse */
static float s_cap_t, s_reply_until;
static int s_hushed; /* toque calou: balao nao reabre ate o proximo turno */
/* toque leve no BOOT (Ti, 29/12/2026): bordas da tecla fisica vem
 * da task de input do SDK (patch JUQUINHA_BOOT_TAP no install_v3);
 * aqui so snapshot no aperto + acao pendente pro render aplicar. */
static volatile int s_boot_down, s_boot_page, s_boot_asleep;
static volatile int s_boot_blocked, s_boot_conversa;
static volatile int64_t s_boot_down_us;
static volatile int s_boot_pending; /* jq_boot_action_t */
static jq_brincar_t s_brincar; /* sessao da cena Brincar */
static jq_estudar_t s_estudar; /* sessao da cena Estudar */
static jq_saude_t s_saude; /* cena Saude/vacina (chave propria) */
static float s_estudar_open_t; /* entrada na cena (cochilo desce) */
static jq_care_scene_t s_care_scene;
static float s_care_scene_start;
static int s_last_food = -1; /* ultima comida servida (rodizio) */
static int s_last_trio[3] = { -1, -1, -1 }; /* sequencia anterior */
static jq_comer_meal_t s_meal; /* anti-farm da refeicao (sessao) */
static jq_dormir_session_t s_dormir; /* anti-farm do Dormir (sessao) */
static jq_banho_session_t s_banho;   /* anti-farm do Banho (sessao) */
static jq_pedidos_t s_ped;           /* ele pedindo as coisas (RAM) */
static float s_ped_t0;               /* quando o balao abriu */
static int s_sem_choro;              /* carente na Home: abatido, sem choro */
static void care_scene_apply(int act);
static float s_care_refuse_until = -1.0f; /* recusa energia < 20 */
static const char *s_care_refuse_text = "";
void juquinha_vibrate(int ms); /* definicao fraca mais abaixo */
static int care_scene_is_page(int page);
void juquinha_fidget_sound_pcm(const int16_t *pcm, int frames,
                               int sample_rate); /* hook fraco abaixo */
static int64_t s_pending_at; /* save lido antes do relogio sincronizar */
static float s_saved_t;

static jq_state_t s_jq;
static jq_lipsync_t s_ls;
static int s_init, s_size = 466, s_page = PAGE_HOME, s_env = ENV_DIA;
static int s_dog, s_bob, s_hour = 10, s_min;
static float s_t, s_aod_start = -10.0f, s_home_fade_start = -10.0f;
static muse_mode_t s_last_mode = MUSE_MODE_BOOT;
static float s_last_t;
static int s_year, s_month, s_day; /* 0 = sem data ainda */
static jq_fidgets_t s_fg;
#define FG_EPOCH_MS 100000u
static uint32_t fg_now_ms(void) { return FG_EPOCH_MS + (uint32_t)(s_t * 1000.0f); }
static float s_last_touch_up_t = -10.0f;
static char s_caption[40] = "PODE DEIXAR COMIGO";
/* atividade/popup/sono (jq_status.h) */
static jq_activity_t s_act = JQ_ACT_NONE;
static float s_act_secs;
static int s_act_forced;              /* JQ_SIM_ACTIVITY (screenshot) */
static int s_hush_turn_active;        /* turno de resposta em andamento */
static float s_hush_turn_start;       /* inicio dele (dica de 4 s) */
static jq_popup_t s_popup;
static float s_popup_until = -1.0f;   /* <0 = sem popup */
static float s_last_interact;         /* ultimo toque/conversa (sono) */
static int s_battery_pct = -1;        /* -1 = sem dado, nao inventa */
static int s_charging, s_on_battery, s_poweroff_sent;
static int s_usb, s_charge_done;      /* cabo plugado / carga terminou */
static int s_charge_dismissed;        /* toque dispensou: so replugar volta */
static int s_charge_forced;           /* JQ_SIM_PAGE=carregando/CHARGING */

/* Configs: estado lido do SDK (muse_settings_*) + toggle proprio
 * dos sons dos fidgets, salvo em NVS (placa) / arquivo (simulador). */
static int s_cfg_scroll;
static int s_cfg_sleep_s = 30, s_cfg_sleep_charged = 1;
static int s_cfg_brightness = 75, s_cfg_volume = 60, s_cfg_speaker = 1;
static int s_cfg_wifi_on, s_cfg_haptics = 1, s_cfg_sons = 1;
static int s_snd_queue; /* 1 = som de cuidado: pode entrar na fila */
static void care_play_sound(jq_fidget_sound_t snd);
static void care_play_sound_vol(jq_fidget_sound_t snd, float forca);
static int s_cfg_ble_on;
static muse_wifi_status_t s_cfg_wifi;
static muse_ble_status_t s_cfg_ble;
static int s_cfg_dragging, s_cfg_drag_y, s_cfg_drag_scroll, s_cfg_moved;
static jq_cfg_item_t s_cfg_slider_item = JQ_CFG_NONE;
static jq_cfg_confirm_t s_cfg_confirm; /* 1 = desligar Wi-Fi; 10+i = rede i */
static char s_cfg_wifi_msg[40]; /* aviso da lista de redes */
static muse_wifi_ap_t s_cfg_aps[6];
static char s_cfg_val[JQ_CFG_COUNT][28]; /* valor/status de cada linha */
static int s_cfg_ap_count;
static uint32_t s_cfg_ap_gen;

static void cfg_sons_load(void) {
#ifdef ESP_PLATFORM
    nvs_handle_t h;
    uint8_t v = 1;
    if (nvs_open("juquinha", NVS_READONLY, &h) == ESP_OK) {
        if (nvs_get_u8(h, "fidget_snd", &v) == ESP_OK) s_cfg_sons = v != 0;
        nvs_close(h);
    }
#else
    const char *path = getenv("JQ_SIM_CONFIGS");
    char buf[512];
    if (!path) {
        const char *save = getenv("JQ_SIM_SAVE");
        if (!save) return;
        snprintf(buf, sizeof buf, "%s.configs", save);
        path = buf;
    }
    FILE *f = fopen(path, "r");
    if (!f) return;
    int v = 1;
    if (fscanf(f, "sons=%d", &v) == 1) s_cfg_sons = v != 0;
    fclose(f);
#endif
}
static void cfg_sons_save(void) {
#ifdef ESP_PLATFORM
    nvs_handle_t h;
    if (nvs_open("juquinha", NVS_READWRITE, &h) == ESP_OK) {
        if (nvs_set_u8(h, "fidget_snd", (uint8_t)(s_cfg_sons != 0)) == ESP_OK)
            nvs_commit(h);
        nvs_close(h);
    }
#else
    const char *path = getenv("JQ_SIM_CONFIGS");
    char buf[512];
    if (!path) {
        const char *save = getenv("JQ_SIM_SAVE");
        if (!save) return;
        snprintf(buf, sizeof buf, "%s.configs", save);
        path = buf;
    }
    FILE *f = fopen(path, "w");
    if (!f) return;
    fprintf(f, "sons=%d\n", s_cfg_sons != 0);
    fclose(f);
#endif
}
/* Le o estado real do SDK; chamado no render (barato: escalares +
 * copia de status), entao ajuste feito pelo celular aparece aqui. */
static void cfg_refresh(void) {
    s_cfg_sleep_s = muse_settings_sleep_s();
    s_cfg_sleep_charged = muse_settings_sleep_when_charged();
    s_cfg_brightness = muse_settings_brightness();
    s_cfg_volume = muse_settings_volume();
    s_cfg_speaker = muse_settings_speaker_on();
    s_cfg_wifi_on = muse_settings_wifi_on();
    s_cfg_haptics = muse_settings_haptics();
    s_cfg_ble_on = muse_settings_ble_on();
    muse_wifi_status(&s_cfg_wifi);
    muse_ble_status(&s_cfg_ble);
    if (s_cfg_sleep_s <= 0)
        snprintf(s_cfg_val[JQ_CFG_TEMPO], 28, "nunca");
    else if (s_cfg_sleep_s < 60)
        snprintf(s_cfg_val[JQ_CFG_TEMPO], 28, "%d s", s_cfg_sleep_s);
    else if (s_cfg_sleep_s % 60 == 0)
        snprintf(s_cfg_val[JQ_CFG_TEMPO], 28, "%d min",
                 s_cfg_sleep_s / 60);
    else
        snprintf(s_cfg_val[JQ_CFG_TEMPO], 28, "%d s", s_cfg_sleep_s);
    snprintf(s_cfg_val[JQ_CFG_BRILHO], 28, "%d%%", s_cfg_brightness);
    snprintf(s_cfg_val[JQ_CFG_VOLUME], 28, "%d%%", s_cfg_volume);
    snprintf(s_cfg_val[JQ_CFG_WIFI], 28, "%.18s",
             !s_cfg_wifi_on ? "desligado"
             : s_cfg_wifi.state == MUSE_WIFI_CONNECTED
                   ? (s_cfg_wifi.ssid[0] ? s_cfg_wifi.ssid : "conectado")
             : s_cfg_wifi.state == MUSE_WIFI_CONNECTING ? "conectando"
             : s_cfg_wifi.state == MUSE_WIFI_FAILED ? "falhou"
             : s_cfg_wifi.state == MUSE_WIFI_NOT_NEARBY ? "longe"
             : "sem rede");
    snprintf(s_cfg_val[JQ_CFG_BLUETOOTH], 28, "%s",
             !s_cfg_ble_on ? "desligado"
             : s_cfg_ble.state == MUSE_BLE_CONNECTED ? "conectado"
             : s_cfg_ble.state == MUSE_BLE_ADVERTISING ? "procurando"
             : "ligado");
    if (s_battery_pct >= 0)
        snprintf(s_cfg_val[JQ_CFG_BATERIA], 28, "%d%%%s", s_battery_pct,
                 s_charging ? " cabo" : "");
    else
        snprintf(s_cfg_val[JQ_CFG_BATERIA], 28, "sem leitura");
    snprintf(s_cfg_val[JQ_CFG_SOBRE], 28, "%s",
             esp_app_get_description()->version);
    if (s_page == PAGE_WIFI) {
        uint32_t gen = s_cfg_ap_gen;
        int n = muse_wifi_scan_results(s_cfg_aps, 6, &gen);
        if (gen != s_cfg_ap_gen || n != s_cfg_ap_count) {
            s_cfg_ap_gen = gen;
            s_cfg_ap_count = n < 0 ? 0 : n > 6 ? 6 : n;
        }
    }
}

static int s_ui_page = -1;
static float s_ui_t0, s_press_t = -10.0f;
static int s_press_x, s_press_y;

static const struct { int x, y, scale_pct; } PLACE[PAGE_COUNT] = {
    { 56, 76, 86 }, { 36, 76, 88 }, { 20, 78, 92 }, { 82, 160, 50 },
    { 88, 98, 80 }, { 6, 98, 80 }, { 0, 0, 100 }, { 0, 0, 100 },
    { 0, 0, 100 }, { 0, 0, 100 }, { 0, 0, 100 }, { 0, 0, 100 },
    { 0, 0, 100 }, { 0, 0, 100 }, { 0, 0, 100 }, { 0, 0, 100 },
    { 0, 0, 100 }, { 0, 0, 100 }, { 56, 62, 86 }, { 0, 0, 100 },
    { 0, 0, 100 }, { 0, 0, 100 }, { 0, 0, 100 }, { 0, 0, 100 },
    { 0, 0, 100 }, { 0, 0, 100 }, { 0, 0, 100 }, { 0, 0, 100 },
    { 0, 0, 100 }, { 0, 0, 100 },
};

/* itens do Menu: 5 bolinhas do mesmo tamanho alinhadas 3+2, icones
 * sem mudar (geometria/toque em jq_status.h, desenho do Ti 29/12) */
static const struct { int x, y, page; const char *label; } NAV_ITEMS[5] = {
    { JQ_NAV_ITEM_X0, JQ_NAV_ITEM_Y0, PAGE_AGENDA, "AGENDA" },
    { JQ_NAV_ITEM_X1, JQ_NAV_ITEM_Y0, PAGE_LUZES, "LUZES" },
    { JQ_NAV_ITEM_X2, JQ_NAV_ITEM_Y0, PAGE_CLIMA, "CLIMA" },
    { JQ_NAV_ITEM_X3, JQ_NAV_ITEM_Y1, PAGE_MENU, "FIDGETS" },
    { JQ_NAV_ITEM_X4, JQ_NAV_ITEM_Y1, PAGE_CONFIGS, "CONFIGS" },
};
static int s_from_menu; /* subpagina veio do Menu: voltar retorna a ele */
static int nav_dest_page(jq_nav_t d) {
    return d == JQ_NAV_CUIDAR ? PAGE_CUIDAR
         : d == JQ_NAV_MENU ? PAGE_NAVEGACAO
         : d == JQ_NAV_AGENDA ? PAGE_AGENDA
         : d == JQ_NAV_LUZES ? PAGE_LUZES
         : d == JQ_NAV_CLIMA ? PAGE_CLIMA
         : d == JQ_NAV_FIDGETS ? PAGE_MENU
         : d == JQ_NAV_CONFIGS ? PAGE_CONFIGS : PAGE_HOME;
}
/* botoes de cuidado: cada um mostra a barrinha do que ele cuida */
static const struct { int x, y; jq_event_t ev; const char *label, *done; } CARE[6] = {
    {  36,  76, JQ_EV_FEED,     "COMER",   "NHAC NHAC" },
    {  30, 128, JQ_EV_BATH,     "BANHO",   "CHEIROSO" },
    {  56, 178, JQ_EV_PLAY,     "BRINCAR", "EBA" },
    { 196,  76, JQ_EV_STUDY,    "ESTUDAR", "APRENDI" },
    { 202, 128, JQ_EV_MEDICINE, "SAUDE",   "ECA REMEDIO" },
    { 176, 178, JQ_EV_SLEEP,    "DORMIR",  "BOA NOITE" },
};
#define MOON_X 204
#define MOON_Y 68
#define BACK_X 28
#define BACK_Y 70

static uint16_t rgb565(int r, int g, int b) {
    return (uint16_t)(((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3));
}
static uint16_t dim565(uint16_t c, int pct) {
    int r = ((c >> 11) & 31) * pct / 100, g = ((c >> 5) & 63) * pct / 100,
        b = (c & 31) * pct / 100;
    return (uint16_t)((r << 11) | (g << 5) | b);
}
static uint16_t blend565(uint16_t a, uint16_t b, int pct_b) {
    int r = (((a >> 11) & 31) * (100 - pct_b) + ((b >> 11) & 31) * pct_b) / 100;
    int g = (((a >> 5) & 63) * (100 - pct_b) + ((b >> 5) & 63) * pct_b) / 100;
    int bl = ((a & 31) * (100 - pct_b) + (b & 31) * pct_b) / 100;
    return (uint16_t)((r << 11) | (g << 5) | bl);
}

/* ---------- fonte pixel 3x5 (overlay relogio/legenda/rotulos) ---------- */
static const char *glyph(char c) {
    switch (c) {
    case '0': return "### # # # # # # ###";
    case '1': return " #  ##   #   #  ###";
    case '2': return "##    #  #  #   ###";
    case '3': return "##    #  #    # ## ";
    case '4': return "# # # # ###   #   #";
    case '5': return "### #   ##    # ## ";
    case '6': return " #  #   ##  # #  # ";
    case '7': return "###   #  #   #   # ";
    case '8': return " #  # #  #  # #  # ";
    case '9': return " #  # #  ##   #  # ";
    case ':': return "     #       #     ";
    case 'A': return " #  # # ### # # # #";
    case 'B': return "##  # # ##  # # ## ";
    case 'C': return " ## #   #   #    ##";
    case 'F': return "### #   ##  #   #   ";
    case 'D': return "##  # # # # # # ## ";
    case 'E': return "### #   ##  #   ###";
    case 'G': return " ## #   # # # #  ##";
    case 'H': return "# # # # ### # # # #";
    case 'I': return "###  #   #   #  ###";
    case 'J': return "  #   #   # # #  # ";
    case 'K': return "# # # # ##  # # # #";
    case 'L': return "#   #   #   #   ###";
    case 'M': return "# # ### ### # # # #";
    case 'N': return "##  # # # # # # # #";
    case '?': return "##    #  #       # ";
    case '\'': return " #   #             ";
    case 'O': return " #  # # # # # #  # ";
    case 'P': return "##  # # ##  #   #  ";
    case 'Q': return " #  # # # # ##   ##";
    case 'R': return "##  # # ##  # # # #";
    case 'S': return " ## #    #    # ## ";
    case 'T': return "###  #   #   #   # ";
    case 'U': return "# # # # # # # # ###";
    case 'V': return "# # # # # # # #  # ";
    case 'W': return "# # # # ### ### # #";
    case 'X': return "# # # #  #  # # # #";
    case 'Y': return "# # # #  #   #   # ";
    case 'Z': return "###   #  #  #   ###";
    case '.': return "            ##  ##  ";
    case '!': return " #   #   #       # ";
    case '%': return "# #   #  #  #   # #";
    case '$': return " #  ### ##   ## ### ";
    case '+': return "     #  ###  #     ";
    case '-': return "       ###         ";
    case ',': return "              #  # ";
    case '/': return "  #   #   #   #  #  ";
    case '^': return " #  # #            ";
    case '<': return "  #  #  #    #    #";
    case '>': return "#    #    #  #  #  ";
    /* minusculas 3x5 (rotulos das Configs, como no mockup) */
    case 'a': return "    ##    #  ##  ##";
    case 'b': return "#   ##  # # # # ## ";
    case 'c': return "     ## #   #    ##";
    case 'd': return "  #  ## # # # #  ##";
    case 'e': return "    ##  ### ##   ##";
    case 'f': return " ##  #  ###  #   # ";
    case 'g': return "     ## # #  ## ## ";
    case 'h': return "#   ##  # # # # # #";
    case 'i': return " #      ##   #  ###";
    case 'j': return "  #      ##   # # #";
    case 'k': return "#   # # ##  # # # #";
    case 'l': return "##   #   #   #  ###";
    case 'm': return "    ### ### # # # #";
    case 'n': return "    ##  # # # # # #";
    case 'o': return "    ##  # # # # ## ";
    case 'p': return "    ##  # # ##  #  ";
    case 'q': return "     ## # #  ##   #";
    case 'r': return "    # # ##  #   #  ";
    case 's': return "     ## #     # ## ";
    case 't': return " #   #  ###  #   ##";
    case 'u': return "    # # # # # #  ##";
    case 'v': return "    # # # # # #  # ";
    case 'w': return "    # # # # ### ###";
    case 'x': return "    # #  #  # # # #";
    case 'y': return "    # # # #  ## ## ";
    case 'z': return "    ###   #  #  ###";
    default:  return "                   ";
    }
}
/* texto centrado em (cx, y); scale = px logicos por pixel da fonte */
static int text_hit(const char *s, int cx, int y, int scale, int lx, int ly) {
    int n = (int)strlen(s), w = n * 4 * scale - scale;
    int x0 = cx - w / 2;
    if (lx < x0 || lx >= x0 + w || ly < y || ly >= y + 5 * scale) return 0;
    int ci = (lx - x0) / (4 * scale), gx = ((lx - x0) % (4 * scale)) / scale;
    int gy = (ly - y) / scale;
    if (gx > 2) return 0;
    return glyph(s[ci])[gy * 4 + gx] == '#';
}
/* 2 = letra, 1 = contorno (rotulo legivel sobre cenario ocupado) */
static int text_hit_outline(const char *s, int cx, int y, int scale, int lx, int ly) {
    if (text_hit(s, cx, y, scale, lx, ly)) return 2;
    if (text_hit(s, cx - 1, y, scale, lx, ly) || text_hit(s, cx + 1, y, scale, lx, ly)
        || text_hit(s, cx, y - 1, scale, lx, ly) || text_hit(s, cx, y + 1, scale, lx, ly))
        return 1;
    return 0;
}

/* ---------- weather Open-Meteo (cache 15 min, fallback offline) ---------- */
static jq_weather_cache_t s_wx_cache;
static jq_weather_t s_wx;
static int s_wx_ok, s_wx_stale;
static int s_clima_forced = -1; /* JQ_SIM_CLIMA (screenshot) */
static void weather_refresh(void) {
    uint32_t now = (uint32_t)time(NULL);
    if (!jq_weather_cache_due(&s_wx_cache, now)) {
        s_wx_ok = jq_weather_cache_get(&s_wx_cache, now, &s_wx, &s_wx_stale);
        return;
    }
#if !defined(ESP_PLATFORM)
    /* Desktop/simulador: curl. Na placa: esp_http_client (docs/weather.md)
     * alimenta o mesmo cache; aqui sem rede cai no ultimo dado bom. */
    char buf[4096];
    size_t n = 0;
    const char *file = getenv("JQ_SIM_WEATHER_FILE");
    FILE *f = file ? fopen(file, "r") : NULL;
    if (!f && !file) {
        char cmd[640];
        snprintf(cmd, sizeof(cmd), "curl -s --max-time 8 '%s' 2>/dev/null",
                 JQ_WEATHER_URL);
        f = popen(cmd, "r");
        if (f) { n = fread(buf, 1, sizeof(buf) - 1, f); pclose(f); f = NULL; }
    }
    if (f) { n = fread(buf, 1, sizeof(buf) - 1, f); fclose(f); }
    buf[n] = 0;
    jq_weather_t w;
    if (n && jq_weather_parse(buf, n, now, &w))
        jq_weather_cache_store(&s_wx_cache, &w);
    else
        jq_weather_cache_fail(&s_wx_cache, now); /* backoff, nao por frame */
#endif
    s_wx_ok = jq_weather_cache_get(&s_wx_cache, now, &s_wx, &s_wx_stale);
}

static float s_night, s_wet = -1.0f; /* -1: ainda sem estado */
static float s_temp_cold, s_temp_heat; /* fatores 0..1 (jq_sky.h) */
static int s_raining;

/* Preparo por frame (perf 29/12/2026): tudo que so depende do tempo/
 * clima e calculado UMA vez em muse_pixel_render, nao por pixel.
 * O desenho (pixel_at/ui_sky/ui_button) so le daqui; as faixas do
 * LVGL leem em paralelo, ninguem escreve durante o desenho. */
static struct {
    float nuv, warm, ui_nuv;
    int nuv_pct, night_pct, cold_pct, heat_pct, warm_chao_pct;
    int warm_ceu_pct[JQ_ART_W];
    int ax, ay, lua, luz, cloud_cx[2], raincloud_cx[5], cloud_alpha;
    uint16_t grad[466][4]; /* ceu dos menus: linha x dither bayer */
    float grad_key[5];
    int grad_ok, serra_ok;
    float serra1[466], serra2[466]; /* por coluna de tela */
    uint16_t serra1_cor, serra2_cor, nuvem_cor;
    float nuvem_alpha, ui_cloud_cx[3], twinkle[32], rain_alpha;
    int clima_cena;
    int smoke_cx[3], smoke_cy[3], smoke_r[3], smoke_alpha[3];
    int leaf_x[5], leaf_y[5], leaf_flip[5], bfly_x, bfly_y, bfly_w;
    int breath_off[3], breath_cy[3], breath_r[3], breath_alpha[3];
    int sweat_gy[3], tongue_balanco;
    int dog_dx[PAGE_COUNT], dog_span[PAGE_COUNT];
    int dog_tall[PAGE_COUNT], dog_top[PAGE_COUNT];
    int heart_hx[3], heart_hy[3];
    float pop[16], float_y[16], press_s;
    int act_dot_r[3];
} s_fr;
static void read_clock(void) {
    const char *e = getenv("JQ_SIM_TIME");
    if (e && strlen(e) >= 5) { s_hour = atoi(e); s_min = atoi(e + 3); return; }
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    if (tm) { s_hour = tm->tm_hour; s_min = tm->tm_min; }
}
static void read_date(void) {
    const char *e = getenv("JQ_SIM_DATE"); /* AAAA-MM-DD */
    int y, m, d;
    if (e && sscanf(e, "%d-%d-%d", &y, &m, &d) == 3 && m >= 1 && m <= 12) {
        s_year = y; s_month = m; s_day = d; return;
    }
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    /* relogio nao sincronizado (1970): nao inventa data */
    if (tm && tm->tm_year + 1900 >= 2025) {
        s_year = tm->tm_year + 1900; s_month = tm->tm_mon + 1; s_day = tm->tm_mday;
    }
}
/* Variante visual da tela Clima (forcada no simulador ou do dado real). */
static int clima_scene(void) {
    if (s_clima_forced >= 0) return s_clima_forced;
    return jq_clima_scene(s_wx_ok, s_wx.raining, (int)s_wx.cond,
                          s_wx.is_day, s_night);
}
/* JQ_SIM_CLIMA=sol|nublado|chuva|noite: forca variante + dado de
 * exemplo (screenshot deterministica, sem rede). 1 = forcado. */
static int clima_override(void) {
    const char *e = getenv("JQ_SIM_CLIMA");
    if (!e) { s_clima_forced = -1; return 0; }
    static const struct { const char *nome, *texto; float temp;
                          int hum, vento, dia, cond, chuva; } EX[4] = {
        { "sol",     "ENSOLARADO", 28.0f, 42,  9, 1, JQ_WX_CLEAR,  0 },
        { "nublado", "NUBLADO",    24.0f, 68, 12, 1, JQ_WX_CLOUDY, 0 },
        { "chuva",   "CHUVA",      21.0f, 89, 14, 1, JQ_WX_RAIN,   1 },
        { "noite",   "CEU LIMPO",  22.0f, 57,  8, 0, JQ_WX_CLEAR,  0 },
    };
    for (int i = 0; i < 4; i++) {
        if (strcmp(e, EX[i].nome)) continue;
        s_clima_forced = i;
        memset(&s_wx, 0, sizeof s_wx);
        s_wx.valid = 1;
        s_wx.temp_c = EX[i].temp;
        s_wx.humidity_pct = EX[i].hum;
        s_wx.wind_kmh = (float)EX[i].vento;
        s_wx.is_day = EX[i].dia;
        s_wx.cond = (jq_wx_cond_t)EX[i].cond;
        s_wx.raining = EX[i].chuva;
        strncpy(s_wx.text_pt, EX[i].texto, sizeof(s_wx.text_pt) - 1);
        s_wx_ok = 1;
        s_wx_stale = 0;
        return 1;
    }
    s_clima_forced = -1;
    return 0;
}
/* So escolhe os alvos; a passagem de um pro outro e gradual. */
static void pick_env(void) {
    if (!clima_override())
        weather_refresh(); /* clima carrega mesmo com cenario forcado */
    const char *e = getenv("JQ_SIM_ENV");
    s_raining = e ? !strcmp(e, "chuva") : s_wx_ok && s_wx.raining;
    s_night = e && !strcmp(e, "noite") ? 1.0f
            : e && !strcmp(e, "dia") ? 0.0f
            : jq_sky_night((float)(s_hour * 60 + s_min));
    if (s_wet < 0) s_wet = s_raining ? 1.0f : 0.0f;
    { const char *tp = getenv("JQ_SIM_TEMP"); /* screenshot deterministica */
      if (tp) {
          if (!s_wx_ok) {
              memset(&s_wx, 0, sizeof s_wx);
              s_wx.valid = 1; s_wx.is_day = s_night > 0.5f ? 0 : 1;
              s_wx.cond = JQ_WX_CLEAR;
              strncpy(s_wx.text_pt, "CEU LIMPO", sizeof(s_wx.text_pt) - 1);
              s_wx_ok = 1; s_wx_stale = 0;
          }
          s_wx.temp_c = (float)atof(tp);
      } }
    jq_temp_effect(s_wx_ok, s_wx.temp_c, s_night, s_wet,
                   &s_temp_cold, &s_temp_heat);
    s_env = jq_sky_rain(s_wet) > 0.3f ? ENV_CHUVA : s_night > 0.5f ? ENV_NOITE : ENV_DIA;
}

/* Calcula o preparo do frame (ver s_fr). Chamado no fim do render e
 * do ensure_init; nunca durante o desenho das faixas. */
static void frame_prep(void) {
    float min = (float)(s_hour * 60 + s_min);
    s_fr.nuv = jq_sky_clouds(s_wet);
    s_fr.warm = jq_sky_warm(min) * (1.0f - s_fr.nuv);
    s_fr.nuv_pct = (int)(100 * s_fr.nuv);
    s_fr.night_pct = (int)(100 * s_night);
    s_fr.cold_pct = (int)(30 * s_temp_cold);
    s_fr.heat_pct = (int)(15 * s_temp_heat);
    s_fr.warm_chao_pct = (int)(s_fr.warm * 12);
    for (int ly = 0; ly < JQ_ART_W; ly++)
        s_fr.warm_ceu_pct[ly] = (int)(s_fr.warm * (15 + ly * 45 / 140));
    s_fr.lua = jq_sky_body(min, &s_fr.ax, &s_fr.ay);
    s_fr.luz = (int)(100 * (1.0f - s_fr.nuv));
    for (int i = 0; i < 2; i++)
        s_fr.cloud_cx[i] = (int)fmodf(s_t * (2.0f + i) + 130 * i + 90, 280.0f) - 24;
    {
        static const short N[5] = { 40, 120, 196, 84, 166 };
        for (int i = 0; i < 5; i++)
            s_fr.raincloud_cx[i] = N[i]
                + (int)((i & 1 ? 230.0f : -230.0f) * (1.0f - s_fr.nuv));
    }
    s_fr.cloud_alpha = (int)(80 * (1 - s_night * 0.7f));
    /* ceu dos menus suaves: gradiente por linha (LUT) + serras */
    s_fr.ui_nuv = s_fr.nuv;
    if (s_wx_ok && s_wx.cond == JQ_WX_CLOUDY && s_fr.ui_nuv < 0.55f)
        s_fr.ui_nuv = 0.55f;
    {
        float key[5] = { min, s_fr.ui_nuv, s_night, s_temp_cold, s_temp_heat };
        if (!s_fr.grad_ok || memcmp(key, s_fr.grad_key, sizeof key)) {
            static const short H[7] = { 0, 320, 370, 480, 960, 1085, 1170 };
            static const uint8_t TOP[7][3] = { {14,18,52}, {26,28,70}, {92,96,168},
                {70,150,232}, {66,140,224}, {96,86,160}, {18,22,60} };
            static const uint8_t BOT[7][3] = { {52,48,100}, {88,70,128}, {255,158,120},
                {188,226,255}, {200,226,250}, {255,140,92}, {60,50,104} };
            static const float FRIO[3] = { 82, 122, 178 };
            static const float QUENTE[3] = { 255, 172, 66 };
            static const signed char BAYER[4] = { -3, 1, 3, -1 };
            int i = 6;
            while (i > 0 && min < H[i]) i--;
            int j = (i + 1) % 7;
            float a = H[i], b = j ? H[j] : 1440.0f, k = (min - a) / (b - a);
            float top[3], bot[3];
            for (int n = 0; n < 3; n++) {
                top[n] = TOP[i][n] + (TOP[j][n] - TOP[i][n]) * k;
                bot[n] = BOT[i][n] + (BOT[j][n] - BOT[i][n]) * k;
            }
            for (int hy = 0; hy < 466; hy++) {
                float fy = hy * 0.5f;
                float g = ui_max(0, ui_min(1, fy / 190.0f));
                int rgb[3];
                for (int n = 0; n < 3; n++) {
                    float v = top[n] + (bot[n] - top[n]) * g;
                    v += (120.0f * (1.0f - 0.6f * s_night) - v)
                       * 0.62f * s_fr.ui_nuv;
                    v += (FRIO[n] - v) * 0.30f * s_temp_cold;
                    v += (QUENTE[n] - v) * 0.15f * s_temp_heat;
                    rgb[n] = (int)v;
                }
                for (int by = 0; by < 4; by++) {
                    int bayer = BAYER[by], c[3];
                    for (int n = 0; n < 3; n++) {
                        int w = rgb[n] + (n == 1 ? bayer / 2 : bayer);
                        c[n] = w < 0 ? 0 : w > 255 ? 255 : w;
                    }
                    s_fr.grad[hy][by] = rgb565(c[0], c[1], c[2]);
                }
            }
            memcpy(s_fr.grad_key, key, sizeof key);
            s_fr.grad_ok = 1;
        }
    }
    if (!s_fr.serra_ok) {
        for (int lx = 0; lx < 466; lx++) {
            float fx = lx * 0.5f;
            s_fr.serra1[lx] = 168 + 10 * sinf(fx * 0.038f + 1.0f)
                            + 4 * sinf(fx * 0.11f);
            s_fr.serra2[lx] = 192 + 9 * sinf(fx * 0.027f + 4.0f);
        }
        s_fr.serra_ok = 1;
    }
    {
        uint16_t c1 = blend565(rgb565(104, 156, 150), rgb565(26, 44, 74),
                               (int)(s_night * 100.0f + 0.5f));
        uint16_t c2 = blend565(rgb565(72, 150, 78), rgb565(16, 44, 46),
                               (int)(s_night * 100.0f + 0.5f));
        /* ui_mix arredonda igual a blend565 com pct arredondado */
        s_fr.serra1_cor = blend565(blend565(c1, rgb565(82, 122, 178),
            (int)(0.22f * s_temp_cold * 100.0f + 0.5f)),
            rgb565(255, 172, 66), (int)(0.10f * s_temp_heat * 100.0f + 0.5f));
        s_fr.serra2_cor = blend565(blend565(c2, rgb565(82, 122, 178),
            (int)(0.22f * s_temp_cold * 100.0f + 0.5f)),
            rgb565(255, 172, 66), (int)(0.10f * s_temp_heat * 100.0f + 0.5f));
        uint16_t nc = blend565(rgb565(255, 250, 244), rgb565(80, 88, 116),
                               (int)(s_night * 0.8f * 100.0f + 0.5f));
        s_fr.nuvem_cor = blend565(nc, rgb565(124, 134, 150),
                                  (int)(s_fr.ui_nuv * 0.8f * 100.0f + 0.5f));
    }
    s_fr.nuvem_alpha = 0.45f + 0.45f * s_fr.ui_nuv;
    {
        static const float NX[3] = { 10, 120, 200 };
        for (int n = 0; n < 3; n++)
            s_fr.ui_cloud_cx[n] = fmodf(NX[n] + s_t * (3.0f + n), 300.0f) - 34;
    }
    for (int i = 0; i < 32; i++)
        s_fr.twinkle[i] = 0.55f + 0.45f * sinf(s_t * 2.2f + i);
    s_fr.rain_alpha = 0.7f * jq_sky_rain(s_wet);
    s_fr.clima_cena = clima_scene();
    /* vida no pomar */
    for (int i = 0; i < 3; i++) {
        float k = fmodf(s_t * 0.22f + i / 3.0f, 1.0f);
        s_fr.smoke_cx[i] = 205 - (int)(10 * k) + (int)(3 * sinf(k * 6.0f + i));
        s_fr.smoke_cy[i] = 96 - (int)(30 * k);
        s_fr.smoke_r[i] = 2 + (int)(4 * k);
        s_fr.smoke_alpha[i] = 55 - (int)(45 * k);
    }
    for (int i = 0; i < 5; i++) {
        float k = fmodf(s_t * 0.11f + i * 0.213f, 1.0f);
        s_fr.leaf_x[i] = 18 + (i * 23) % 80 + (int)(9 * sinf(k * 9.0f + i))
                       + (int)(20 * k);
        s_fr.leaf_y[i] = 58 + (int)(132 * k);
        s_fr.leaf_flip[i] = ((int)(s_t * 4) + i) & 1;
    }
    s_fr.bfly_x = 150 + (int)(34 * sinf(s_t * 0.7f));
    s_fr.bfly_y = 92 + (int)(12 * sinf(s_t * 1.9f));
    s_fr.bfly_w = ((int)(s_t * 8) & 1) ? 4 : 2;
    /* temperatura no Juca */
    for (int i = 0; i < 3; i++) {
        float k = fmodf(s_t * 0.5f + i / 3.0f, 1.0f);
        s_fr.breath_off[i] = (int)(18 * k);
        s_fr.breath_cy[i] = 144 - (int)(9 * k);
        s_fr.breath_r[i] = 3 + (int)(5 * k);
        s_fr.breath_alpha[i] = (int)(80 * (1.0f - k) * s_temp_cold);
    }
    {
        static const short GY[3] = { 96, 90, 82 };
        for (int i = 0; i < 3; i++)
            s_fr.sweat_gy[i] = GY[i]
                + (int)fmodf(s_t * 24.0f + i * 19.0f, 30.0f);
    }
    s_fr.tongue_balanco = (int)(1.5f * sinf(s_t * 7.0f));
    /* geometria do Juca por pagina (respiracao) */
    for (int pg = 0; pg < PAGE_COUNT; pg++) {
        int span = JQ_DOG_W * PLACE[pg].scale_pct / 100;
        int tall = span + (int)(1.6f + 1.6f * sinf(s_t * 2.6f));
        s_fr.dog_span[pg] = span;
        s_fr.dog_tall[pg] = tall;
        s_fr.dog_top[pg] = PLACE[pg].y + span - tall;
        s_fr.dog_dx[pg] = PLACE[pg].x
            + (pg == PAGE_HOME && s_temp_cold > 0.2f
               && sinf(s_t * 26.0f) > 0.3f ? 1 : 0);
    }
    for (int i = 0; i < 3; i++) {
        float k = fmodf(s_t * 0.45f + i / 3.0f, 1.0f);
        s_fr.heart_hx[i] = (i & 1 ? 66 : 166) + (int)(5 * sinf(k * 8.0f + i));
        s_fr.heart_hy[i] = 128 - (int)(46 * k);
        float ph = fmodf(s_t * 1.6f + i * 0.33f, 1.0f);
        s_fr.act_dot_r[i] = ph < 0.5f ? 3 + (int)(3 * ph * 2)
                                      : 6 - (int)(3 * (ph - 0.5f) * 2);
    }
    for (int i = 0; i < 16; i++) {
        s_fr.pop[i] = ui_pop_in(s_t - s_ui_t0 - 0.05f * i);
        s_fr.float_y[i] = 0.7f * sinf(s_t * 2.0f + i);
    }
    s_fr.press_s = ui_press(s_t - s_press_t);
}
static void goto_page(int page) {
    if (page == PAGE_AOD && s_page != PAGE_AOD) s_aod_start = s_t;
    if (s_page == PAGE_AOD && page != PAGE_AOD) s_home_fade_start = s_t;
    if (page == PAGE_CUIDAR && (s_page == PAGE_HOME || s_page == PAGE_NAVEGACAO)
        && !s_jq.sleeping && jq_dormir_too_tired(s_jq.needs.energy))
        care_play_sound(JQ_SND_BOCEJO); /* abre o menu bocejando */
    s_page = page;
    jq_goto(&s_jq, page == PAGE_HOME ? JQ_SCREEN_HOME
                 : page == PAGE_ESCUTA ? JQ_SCREEN_LISTEN
                 : page == PAGE_RESPONDENDO ? JQ_SCREEN_SPEAKING
                 : page == PAGE_AGENDA ? JQ_SCREEN_AGENDA
                 : page == PAGE_LUZES ? JQ_SCREEN_LIGHTS
                 : page == PAGE_CLIMA ? JQ_SCREEN_WEATHER
                 : page == PAGE_MENU || page == PAGE_NAVEGACAO
                   || page == PAGE_CONFIGS || page == PAGE_WIFI
                   ? JQ_SCREEN_NAV
                 : page == PAGE_AOD || page == PAGE_SONO
                   || page == PAGE_CARREGANDO ? JQ_SCREEN_AOD
                 : JQ_SCREEN_HOME);
}
/* Placa: NVS. Simulador: arquivo em JQ_SIM_SAVE. */
static int store_read(jq_save_t *s) {
#ifdef ESP_PLATFORM
    nvs_handle_t h;
    size_t n = sizeof *s;
    if (nvs_open("juquinha", NVS_READONLY, &h) != ESP_OK) return 0;
    int ok = nvs_get_blob(h, "pet", s, &n) == ESP_OK && n == sizeof *s;
    nvs_close(h);
    return ok;
#else
    const char *path = getenv("JQ_SIM_SAVE");
    FILE *f = path ? fopen(path, "rb") : NULL;
    if (!f) return 0;
    int ok = fread(s, sizeof *s, 1, f) == 1;
    fclose(f);
    return ok;
#endif
}
static void store_write(const jq_save_t *s) {
#ifdef ESP_PLATFORM
    nvs_handle_t h;
    if (nvs_open("juquinha", NVS_READWRITE, &h) != ESP_OK) return;
    if (nvs_set_blob(h, "pet", s, sizeof *s) == ESP_OK) nvs_commit(h);
    nvs_close(h);
#else
    const char *path = getenv("JQ_SIM_SAVE");
    FILE *f = path ? fopen(path, "wb") : NULL;
    if (!f) return;
    fwrite(s, sizeof *s, 1, f);
    fclose(f);
#endif
}
/* Chave juquinha/saude: NVS na placa; simulador, arquivo .saude
 * ao lado de JQ_SIM_SAVE. Nao toca no save pet de 48 bytes. */
static int saude_store_read(jq_saude_save_t *sv) {
#ifdef ESP_PLATFORM
    nvs_handle_t h;
    size_t n = sizeof *sv;
    if (nvs_open("juquinha", NVS_READONLY, &h) != ESP_OK) return 0;
    int ok = nvs_get_blob(h, "saude", sv, &n) == ESP_OK && n == sizeof *sv;
    nvs_close(h);
    return ok;
#else
    const char *path = getenv("JQ_SIM_SAVE");
    if (!path) return 0;
    char buf[512];
    snprintf(buf, sizeof buf, "%s.saude", path);
    FILE *f = fopen(buf, "rb");
    if (!f) return 0;
    int ok = fread(sv, sizeof *sv, 1, f) == 1;
    fclose(f);
    return ok;
#endif
}
static void saude_store_write(void) {
#ifdef ESP_PLATFORM
    nvs_handle_t h;
    if (nvs_open("juquinha", NVS_READWRITE, &h) != ESP_OK) return;
    if (nvs_set_blob(h, "saude", &s_saude.sv, sizeof s_saude.sv) == ESP_OK)
        nvs_commit(h);
    nvs_close(h);
#else
    const char *path = getenv("JQ_SIM_SAVE");
    if (!path) return;
    char buf[512];
    snprintf(buf, sizeof buf, "%s.saude", path);
    FILE *f = fopen(buf, "wb");
    if (!f) return;
    fwrite(&s_saude.sv, sizeof s_saude.sv, 1, f);
    fclose(f);
#endif
}
static int32_t saude_today(void) {
    read_date();
    return jq_saude_day(s_year, s_month, s_day);
}
static void saude_apply(int act, int drain_pts);
static void brincar_apply(int act);
static uint16_t brincar_pixel(int lx, int ly);
static int scene_heart(int lx, int ly, int cx, int cy, int r);
static int estudar_star(int lx, int ly, int cx, int cy, int r);
static int64_t clock_now(void) {
    int64_t now = (int64_t)time(NULL);
    return now > 1735689600 ? now : 0; /* antes de 2025 = sem hora */
}
static void pet_save(void) {
    jq_save_t s = jq_save_pack(&s_jq, s_pending_at ? s_pending_at : clock_now());
    store_write(&s);
    s_saved_t = s_t;
}
static void pet_load(void) {
    jq_save_t s;
    if (store_read(&s) && jq_save_unpack(&s_jq, &s)) s_pending_at = s.saved_at;
    jq_saude_save_t sv;
    jq_saude_load(&s_saude, saude_store_read(&sv) ? &sv : NULL);
}
/* Ele pedindo as coisas: decide o balao da Home e o som (uma vez). */
static void pedidos_tick(void) {
    jq_ped_in_t in = {
        .satiety = s_jq.needs.satiety, .energy = s_jq.needs.energy,
        .hygiene = s_jq.needs.hygiene, .affection = s_jq.needs.affection,
        .health = s_jq.needs.health,
        .doente = s_saude.sv.illness != JQ_ILL_NONE,
        .dormindo = s_jq.sleeping,
        .comer_recusa = jq_comer_meal_blocked(&s_meal, s_jq.needs.satiety),
        .banho_recusa = jq_banho_session_blocked(&s_banho,
                                                 s_jq.needs.hygiene),
        .brincar_recusa = jq_brincar_too_tired(s_jq.needs.energy)
            || s_brincar.turns >= JQ_BRINCAR_LIMITE,
    };
    int antes = s_ped.visivel;
    uint32_t desde = s_ped.desde;
    jq_pedido_t som = jq_pedidos_step(&s_ped, &in, (uint32_t)s_t,
        s_page == PAGE_HOME && s_popup_until <= s_t,
        s_hour >= 22 || s_hour < 6);
    if (s_ped.visivel && (!antes || s_ped.desde != desde)) s_ped_t0 = s_t;
    if (som) { /* baixinho: metade da amplitude dos sons do Cuidar */
        static const jq_fidget_sound_t SOM[JQ_PED_COUNT] = {
            JQ_SND_NONE, JQ_SND_PED_DODOI, JQ_SND_PED_FOME, JQ_SND_BOCEJO,
            JQ_SND_PED_SUJEIRA, JQ_SND_PED_CARINHO, JQ_SND_PED_TEDIO };
        care_play_sound_vol(SOM[som], 0.15f);
    }
}
static void pet_tick(uint32_t dt_ms) {
    if (s_pending_at && clock_now()) {
        jq_save_catch_up(&s_jq, s_pending_at, clock_now());
        s_pending_at = 0;
        pet_save();
    }
    if (care_scene_is_page(s_page)) {
        int act = jq_care_scene_tick(&s_care_scene, dt_ms);
        if (act) care_scene_apply(act); /* sacudida terminou: fecha */
    }
    if (s_page == PAGE_DORMIR) /* resmungo/sonho persistem ao sair */
        jq_dormir_session_save(&s_care_scene, &s_dormir);
    if (s_page == PAGE_BANHO) /* etapa/espuma persistem ao sair */
        jq_banho_session_save(&s_care_scene, &s_banho);
    { /* Brincar: jogada/contador andam dentro e fora da cena;
       * dormir zera o contador das 10 jogadas */
        static int was_sleeping_b;
        if (s_jq.sleeping && !was_sleeping_b)
            jq_brincar_sleep_reset(&s_brincar);
        was_sleeping_b = s_jq.sleeping;
        int act = jq_brincar_tick(&s_brincar, dt_ms,
                                  s_jq.needs.energy,
                                  s_env == ENV_CHUVA);
        if (act) brincar_apply(act);
    }
    { /* Saude: sorteio/dano andam dentro e fora da cena */
        int pts = 0;
        int act = jq_saude_day_tick(&s_saude, saude_today(),
                                    (uint32_t)time(NULL) ^ fg_now_ms(),
                                    s_jq.needs.health, &pts);
        if (act) saude_apply(act, pts);
        pts = 0;
        act = jq_saude_tick(&s_saude, dt_ms, s_jq.needs.health, &pts);
        if (act) saude_apply(act, pts);
    }
    { /* Estudar: animacao/contador andam dentro e fora da cena;
       * dormir zera o contador de licoes (cabeca cheia) */
        static int was_sleeping;
        if (s_jq.sleeping && !was_sleeping)
            jq_estudar_sleep_reset(&s_estudar);
        was_sleeping = s_jq.sleeping;
        jq_estudar_tick(&s_estudar, dt_ms);
    }
    pedidos_tick();
    if (s_t - s_saved_t > 120.0f) pet_save(); /* poupa a flash */
}
static float s_blink;
static int s_fx = -1;          /* acao de cuidado em andamento */
static float s_fx_start = -10.0f;

/* ---- cenas proprias de cuidado (Comer/Banho/Saude/Dormir) ---- */
static int care_scene_page(jq_care_scene_kind_t kind) {
    return kind == JQ_CARE_SCENE_COMER ? PAGE_COMER
         : kind == JQ_CARE_SCENE_BANHO ? PAGE_BANHO
         : kind == JQ_CARE_SCENE_SAUDE ? PAGE_SAUDE : PAGE_DORMIR;
}
static int care_scene_is_page(int page) {
    return page >= PAGE_COMER && page <= PAGE_DORMIR;
}
/* Abre a cena a partir do botao i da tela Cuidar. */
static void care_scene_open(int i) {
    static const jq_care_scene_kind_t KIND[6] = {
        JQ_CARE_SCENE_COMER, JQ_CARE_SCENE_BANHO, JQ_CARE_SCENE_COMER,
        JQ_CARE_SCENE_COMER, JQ_CARE_SCENE_SAUDE, JQ_CARE_SCENE_DORMIR };
    if (KIND[i] == JQ_CARE_SCENE_COMER) {
        /* 3 pratos rodiziando sem repetir a sequencia; favorito
         * deterministico pela data; periodo pela hora; puto faz
         * charme. Anti-farm: bocadas parciais retomam e refeicao
         * paga so libera quando a fome voltar (sem relogio). */
        jq_comer_meal_update(&s_meal, s_jq.needs.satiety);
        jq_food_t trio[3];
        jq_food_trio_pick((uint32_t)time(NULL) ^ fg_now_ms()
                          ^ (uint32_t)(s_t * 1000.0f),
                          s_last_trio, trio);
        for (int k = 0; k < 3; k++) s_last_trio[k] = (int)trio[k];
        s_last_food = (int)trio[1];
        uint32_t day_seed = s_year
            ? (uint32_t)(s_year * 10000 + s_month * 100 + s_day)
            : (uint32_t)(time(NULL) / 86400);
        jq_care_scene_start_comer(
            &s_care_scene, trio, jq_food_favorite(day_seed),
            jq_comer_period(s_hour),
            s_jq.emotion == JQ_EMO_ANGRY || s_jq.needs.mood <= -50,
            s_meal.bites,
            jq_comer_meal_blocked(&s_meal, s_jq.needs.satiety));
    } else if (KIND[i] == JQ_CARE_SCENE_BANHO) {
        /* Retoma etapa/espuma da sessao ou entra cheiroso (sem
         * pagar de novo); ja limpo recusa. Agua fria so com dado
         * de clima quente (jq_temp_heat); sem dado, agua normal. */
        jq_care_scene_start_banho(
            &s_care_scene, &s_banho, s_jq.needs.hygiene,
            s_wx_ok && jq_temp_heat(s_wx.temp_c) > 0.0f);
    } else if (KIND[i] == JQ_CARE_SCENE_DORMIR) {
        /* Entra acordado na cama (abajur aceso) ou retomando o
         * sono/resmungos da sessao; dormir e gesto, nao entrada. */
        jq_care_scene_start_dormir(&s_care_scene, &s_dormir,
                                   s_jq.sleeping);
    } else if (KIND[i] == JQ_CARE_SCENE_SAUDE) {
        /* Retoma doenca/vacina/consolo salvos, sem bonus de entrada:
         * o +40 a cada entrada da Saude antiga nao existe mais. */
        jq_care_scene_start(&s_care_scene, KIND[i]);
        jq_saude_open(&s_saude);
    } else {
        jq_care_scene_start(&s_care_scene, KIND[i]);
    }
    s_care_scene_start = s_t;
    goto_page(care_scene_page(KIND[i]));
}
/* Aplica o resultado de um toque/esfregada na cena: recompensa uma
 * vez (evento + save), acordar e/ou voltar pra Cuidar. */
static void care_play_sound(jq_fidget_sound_t snd) {
    care_play_sound_vol(snd, 0.85f);
}
static void care_play_sound_vol(jq_fidget_sound_t snd, float forca) {
    static int16_t buf[4800]; /* 300 ms a 16 kHz: o maior e o bocejo */
    if (!s_cfg_sons) return; /* Configs > Sons cala o Cuidar tambem */
    /* no cuidado, o clique seco e o zumbido dos fidgets viram sons macios */
    if (snd == JQ_SND_CLICK) snd = JQ_SND_TOQUE;
    if (snd == JQ_SND_BUZZ) snd = JQ_SND_HUMHUM;
    int n = jq_fidget_sound_render(snd, forca, 0.0f, 16000, buf, 4800);
    if (n <= 0) return;
    s_snd_queue = 1; /* ex.: pop do acerto + vitoria: os dois tocam */
    juquinha_fidget_sound_pcm(buf, n, 16000);
    s_snd_queue = 0;
}
static void saude_apply(int act, int drain_pts) {
    if (act & JQ_SAUDE_ACT_DRAIN) {
        jq_event(&s_jq, JQ_EV_ILL_DRAIN, (uint32_t)drain_pts);
        pet_save();
    }
    if (act & JQ_SAUDE_ACT_MEDICINE) {
        jq_event(&s_jq, JQ_EV_MEDICINE, 0); /* +40, intacto */
        s_fx = 4; s_fx_start = s_t;
        care_play_sound(JQ_SND_POP);
        if (s_cfg_haptics) juquinha_vibrate(45);
        pet_save();
    }
    if (act & JQ_SAUDE_ACT_MED_REFUSE) {
        jq_event(&s_jq, JQ_EV_MED_REFUSE, 0); /* -5 humor */
        care_play_sound(JQ_SND_BUZZ);
        if (s_cfg_haptics) juquinha_vibrate(100);
        pet_save();
    }
    if (act & JQ_SAUDE_ACT_VACCINE) {
        jq_event(&s_jq, JQ_EV_VACCINE, 0);
        care_play_sound(JQ_SND_POP);
        if (s_cfg_haptics) juquinha_vibrate(30);
        pet_save();
    }
    if (act & JQ_SAUDE_ACT_PET) {
        jq_event(&s_jq, JQ_EV_PET, 0); /* premio do consolo */
        care_play_sound(JQ_SND_WIN);
        if (s_cfg_haptics) juquinha_vibrate(45);
        pet_save();
    }
    if (act & JQ_SAUDE_ACT_RESULT) care_play_sound(JQ_SND_CLICK);
    if (act & JQ_SAUDE_ACT_WIGGLE) care_play_sound(JQ_SND_CLICK);
    if (act & JQ_SAUDE_ACT_SAVE) saude_store_write();
}
static void brincar_apply(int act) {
    if (act & JQ_BRINCAR_ACT_LAUNCH) {
        care_play_sound(JQ_SND_POP);
        if (s_cfg_haptics) juquinha_vibrate(30);
    }
    if (act & JQ_BRINCAR_ACT_STAR) {
        care_play_sound(JQ_SND_CLICK);
        if (s_cfg_haptics) juquinha_vibrate(20);
    }
    if (act & JQ_BRINCAR_ACT_NHAC) {
        care_play_sound(JQ_SND_NHAC);
        if (s_cfg_haptics) juquinha_vibrate(30);
    }
    if (act & JQ_BRINCAR_ACT_PAY) {
        /* paga so no fim da jogada, uma vez: bola/cabo = 1 jogada,
         * partida de jabuticaba = 3 (+6/-6/+12) */
        for (int i = 0; i < s_brincar.pay_turns; i++)
            jq_event(&s_jq, JQ_EV_PLAY_TURN, 0);
        s_fx = 2; s_fx_start = s_t;
        care_play_sound(JQ_SND_WIN);
        if (s_cfg_haptics) juquinha_vibrate(45);
        pet_save();
    }
    if (act & JQ_BRINCAR_ACT_FESTA) {
        care_play_sound(JQ_SND_WIN);
        if (s_cfg_haptics) juquinha_vibrate(60);
    }
}
static void care_scene_apply(int act) {
    if (act & JQ_CARE_ACT_BITE) {
        care_play_sound(JQ_SND_NHAC);
        if (s_cfg_haptics) juquinha_vibrate(45); /* vibracao leve */
        if (s_care_scene.kind == JQ_CARE_SCENE_COMER) {
            /* +11 por bocada, evento separado: JQ_EV_FEED (+45)
             * nao entra na cena e segue intacto pra compat. */
            jq_event(&s_jq, JQ_EV_BITE, 0);
            jq_comer_meal_bite(&s_meal, s_jq.needs.satiety);
            s_fx = 0; s_fx_start = s_t;
            pet_save();
        }
    }
    if (act & JQ_CARE_ACT_BELLYACHE) {
        jq_event(&s_jq, JQ_EV_BELLYACHE, 0); /* saude -10 */
        if (s_cfg_haptics) juquinha_vibrate(100);
        pet_save();
    }
    if (s_care_scene.kind == JQ_CARE_SCENE_BANHO) {
        if ((act & JQ_CARE_ACT_WASH) && s_care_scene.banho_gain > 0) {
            /* limpeza gradual: so os pontos deste gesto, sem o
             * JQ_EV_BATH (=100) que segue intacto pra compat */
            jq_event(&s_jq, JQ_EV_SCRUB,
                     (uint32_t)s_care_scene.banho_gain);
            pet_save();
        }
        if (act & JQ_CARE_ACT_STAGE) {
            care_play_sound(JQ_SND_POP);
            if (s_cfg_haptics) juquinha_vibrate(30);
        }
        if (act & JQ_CARE_ACT_SHAKE) {
            care_play_sound(JQ_SND_WIN);
            if (s_cfg_haptics) juquinha_vibrate(45);
        }
        if (act & JQ_CARE_ACT_FLEE) {
            care_play_sound(JQ_SND_CLICK);
            if (s_cfg_haptics) juquinha_vibrate(30);
        }
        if (act & JQ_CARE_ACT_BATH_REFUSE) {
            jq_event(&s_jq, JQ_EV_BATH_REFUSE, 0); /* -5 humor */
            care_play_sound(JQ_SND_BUZZ);
            if (s_cfg_haptics) juquinha_vibrate(100);
            pet_save();
        }
        if (act & JQ_CARE_ACT_WIGGLE) care_play_sound(JQ_SND_CLICK);
        if (act & JQ_CARE_ACT_REWARD) { /* sacudida acabou: cheiroso */
            s_fx = 1; s_fx_start = s_t;
            care_play_sound(JQ_SND_WIN);
            pet_save();
        }
        jq_banho_session_save(&s_care_scene, &s_banho);
    } else if ((act & JQ_CARE_ACT_REWARD)
               && s_care_scene.kind != JQ_CARE_SCENE_COMER) {
        static const int CARE_I[4] = { 0, 1, 4, 5 };
        int i = CARE_I[s_care_scene.kind];
        jq_event(&s_jq, CARE[i].ev, 0);
        s_fx = i; s_fx_start = s_t;
        pet_save();
    }
    if (s_care_scene.kind == JQ_CARE_SCENE_DORMIR) {
        if (act & JQ_CARE_ACT_LIGHT) care_play_sound(JQ_SND_CLICK);
        if (act & JQ_CARE_ACT_BLANKET) care_play_sound(JQ_SND_POP);
        if (act & JQ_CARE_ACT_GRUMBLE) {
            care_play_sound(JQ_SND_BUZZ);
            if (s_cfg_haptics) juquinha_vibrate(30);
        }
        if (act & JQ_CARE_ACT_WAKE_ANGRY) {
            /* evento separado: puto e -10 de humor so energia < 50 */
            jq_event(&s_jq, JQ_EV_WAKE_ANGRY, 0);
            care_play_sound(JQ_SND_BUZZ);
            if (s_cfg_haptics) juquinha_vibrate(100);
            pet_save();
        } else if ((act & JQ_CARE_ACT_SLEEP) && !s_jq.sleeping) {
            jq_event(&s_jq, JQ_EV_SLEEP, 0); /* coberto + escuro */
            s_fx = 5; s_fx_start = s_t;
            pet_save();
        } else if ((act & JQ_CARE_ACT_WAKE) && s_jq.sleeping) {
            jq_event(&s_jq, JQ_EV_SLEEP, 0); /* acordou de leve */
            pet_save();
        }
        jq_dormir_session_save(&s_care_scene, &s_dormir);
    } else if ((act & JQ_CARE_ACT_WAKE) && s_jq.sleeping) {
        jq_event(&s_jq, JQ_EV_SLEEP, 0); /* alterna: acorda */
        pet_save();
    }
    if (act & JQ_CARE_ACT_RETURN) goto_page(PAGE_CUIDAR);
}

static void ensure_init(void) {
    if (s_init) return;
    read_clock(); read_date(); pick_env();
    jq_init(&s_jq, s_hour); jq_lipsync_init(&s_ls); s_init = 1;
    pet_load();
    cfg_sons_load();
    jq_fidgets_init(&s_fg);
    s_fg.last_touch_ms = FG_EPOCH_MS;
    { const char *fg = getenv("JQ_SIM_FIDGET");
      if (fg && !strcmp(fg, "estourada")) jq_bubble_reset(&s_fg, 1, FG_EPOCH_MS);
      if (fg && (!strcmp(fg, "careta") || !strcmp(fg, "puto"))) {
          jq_squeeze_touch(&s_fg, JQ_TOUCH_DOWN, 168, 138, FG_EPOCH_MS);
          s_fg.squeeze.amount = 0.95f;
          if (!strcmp(fg, "puto")) {
              s_fg.squeeze.irritation = 0.95f; s_fg.squeeze.mood = JQ_SQ_ANGRY;
          }
          s_fg.squeeze.mood_until_ms = FG_EPOCH_MS + 600000;
      }
      if (fg && !strcmp(fg, "giro")) { /* spinner em acao p/ screenshot */
          s_fg.spinner.angle = -0.9f; s_fg.spinner.vel = 19.0f;
      }
      if (fg && !strcmp(fg, "corda")) { /* rasqueado vibrando */
          jq_guitar_touch(&s_fg, JQ_TOUCH_DOWN, 50, 120, FG_EPOCH_MS);
          jq_guitar_touch(&s_fg, JQ_TOUCH_MOVE, 185, 120, FG_EPOCH_MS + 130);
          jq_guitar_touch(&s_fg, JQ_TOUCH_UP, 185, 120, FG_EPOCH_MS + 140);
          for (int i = 0; i < JQ_STRING_COUNT; i++)
              s_fg.guitar.strings[i].phase = 1.1f + i * 0.35f;
      }
      if (fg && !strcmp(fg, "tec")) { /* catraca girando, lingueta no dente */
          s_fg.ratchet.angle = 0.42f; s_fg.ratchet.vel = 9.0f;
          s_fg.ratchet.pawl_lift = 0.82f;
          s_fg.ratchet.last_tec_ms = FG_EPOCH_MS;
          s_fg.ratchet.tec_total = 37;
      }
      if (fg && !strcmp(fg, "bolinha")) { /* rebatendo na borda, rastro */
          /* encostada na parede no instante do impacto (efeito) */
          s_fg.ball.impact_nx = 0.88f; s_fg.ball.impact_ny = -0.475f;
          s_fg.ball.x = JQ_BALL_CX + 0.88f * (JQ_BALL_ARENA_R - JQ_BALL_R);
          s_fg.ball.y = JQ_BALL_CY - 0.475f * (JQ_BALL_ARENA_R - JQ_BALL_R);
          s_fg.ball.vx = -185.0f; s_fg.ball.vy = 95.0f;
          s_fg.ball.bounce_total = 7;
          s_fg.ball.last_bounce_ms = FG_EPOCH_MS;
          s_fg.ball.last_impact = 0.9f;
          /* rastro em arco dentro da arena (mockup 09) */
          for (int i = 0; i < JQ_BALL_TRAIL; i++) {
              float age = (float)(JQ_BALL_TRAIL - 1 - i);
              float a = -0.85f + age * 0.11f;
              float r = 92.0f - age * 0.9f;
              s_fg.ball.trail_x[i] = JQ_BALL_CX + cosf(a) * r;
              s_fg.ball.trail_y[i] = JQ_BALL_CY + sinf(a) * r;
          }
          s_fg.ball.trail_head = JQ_BALL_TRAIL - 1;
          s_fg.ball.trail_ms = FG_EPOCH_MS;
      }
      if (fg && !strcmp(fg, "pegada")) { /* bolinha pegada, arrastando */
          s_fg.ball.x = JQ_BALL_CX; s_fg.ball.y = JQ_BALL_CY;
          s_fg.ball.vx = s_fg.ball.vy = 0.0f;
          jq_ball_touch(&s_fg, JQ_TOUCH_DOWN, 116, 116, FG_EPOCH_MS);
          jq_ball_touch(&s_fg, JQ_TOUCH_MOVE, 150, 92, FG_EPOCH_MS + 60);
          for (int i = 0; i < JQ_BALL_TRAIL; i++) {
              float age = (float)(JQ_BALL_TRAIL - 1 - i);
              s_fg.ball.trail_x[i] = s_fg.ball.x - age * 3.4f;
              s_fg.ball.trail_y[i] = s_fg.ball.y + age * 2.4f;
          }
          s_fg.ball.trail_head = JQ_BALL_TRAIL - 1;
          s_fg.ball.trail_ms = FG_EPOCH_MS;
      }
      if (fg && !strcmp(fg, "labirinto")) { /* bolinha no 2o corredor */
          float a = 2.35f, r = 58.0f;
          s_fg.maze.x = JQ_MAZE_CX + cosf(a) * r;
          s_fg.maze.y = JQ_MAZE_CY + sinf(a) * r;
          s_fg.maze.vx = -sinf(a) * 120.0f;
          s_fg.maze.vy = cosf(a) * 120.0f;
          s_fg.maze.level = 1;
      }
      if (fg && !strcmp(fg, "ziper")) { /* meio aberto p/ screenshot */
          jq_zipper_reset(&s_fg, 0.5f);
          s_fg.zipper.tec_total = 9;
          s_fg.zipper.last_tec_ms = FG_EPOCH_MS;
          s_fg.zipper.last_dir = 1;
      }
      if (fg && !strcmp(fg, "newton")) { /* ponta levantada (reset) + tec */
          jq_newton_reset(&s_fg);
          s_fg.newton.tec_total = 12;
          s_fg.newton.last_tec_ms = FG_EPOCH_MS;
          s_fg.newton.last_impact = 0.8f;
      }
      if (fg && !strcmp(fg, "bolhas")) { /* uma estourando no meio */
          s_fg.freebubbles.bubbles[3].x = 116.0f;
          s_fg.freebubbles.bubbles[3].y = 110.0f;
          s_fg.freebubbles.bubbles[3].r = 24.0f;
          s_fg.freebubbles.bubbles[3].state = 1;
          s_fg.freebubbles.bubbles[3].since_ms = FG_EPOCH_MS - 150;
          s_fg.freebubbles.popped_total = 5;
      }
      if (fg && !strcmp(fg, "dino")) { /* disco girado, dino andando */
          s_fg.dino.angle = 0.7f;
          s_fg.dino.walk_phase = 2.2f;
          s_fg.dino.tec_total = 18;
          s_fg.dino.last_tec_ms = FG_EPOCH_MS;
      }
      if (fg && !strcmp(fg, "feliz")) {
          s_fg.squeeze.mood = JQ_SQ_HAPPY;
          s_fg.squeeze.mood_until_ms = FG_EPOCH_MS + 600000;
      }
    }
    const char *cap = getenv("JQ_SIM_CAPTION");
    if (cap) { /* legenda de teste: balao (v9) + faixa de baixo */
        strncpy(s_caption, cap, sizeof(s_caption) - 1);
        jq_caption_set(&s_cap, cap);
        s_cap_t = s_t;
        if (jq_popup_extract(cap, &s_popup)) s_popup_until = 1.0e9f;
    }
    { const char *pop = getenv("JQ_SIM_POPUP");
      if (pop && jq_popup_parse_override(pop, &s_popup))
          s_popup_until = 1.0e9f; /* screenshot: nao expira */
      const char *act = getenv("JQ_SIM_ACTIVITY");
      if (act) { /* "pensando:14" forca o cartel p/ screenshot */
          s_act = !strncmp(act, "ouvindo", 7) ? JQ_ACT_OUVINDO
                : !strncmp(act, "pensando", 8) ? JQ_ACT_PENSANDO
                : !strncmp(act, "falando", 7) ? JQ_ACT_FALANDO
                : !strncmp(act, "erro", 4) ? JQ_ACT_ERRO : JQ_ACT_NONE;
          const char *colon = strchr(act, ':');
          s_act_secs = colon ? (float)atof(colon + 1) : 0.0f;
          s_act_forced = s_act != JQ_ACT_NONE;
          if (s_act == JQ_ACT_FALANDO || s_act == JQ_ACT_PENSANDO) {
              s_hush_turn_active = 1;
              s_hush_turn_start = -s_act_secs; /* ja decorreu no turno */
          }
      }
      const char *bat = getenv("JQ_SIM_BATTERY");
      if (bat) s_battery_pct = atoi(bat);
      if (getenv("JQ_SIM_CHARGING")) {
          s_charging = 1; s_usb = 1; s_charge_forced = 1;
      }
    }
    { const char *cs = getenv("JQ_SIM_CONFIGS_SCROLL");
      if (cs) s_cfg_scroll = jq_cfg_scroll_clamp(atoi(cs)); }
    const char *pg = getenv("JQ_SIM_PAGE");
    if (pg) {
        int p = !strcmp(pg, "escuta") ? PAGE_ESCUTA
              : !strcmp(pg, "respondendo") ? PAGE_RESPONDENDO
              : !strcmp(pg, "agenda") ? PAGE_AGENDA
              : !strcmp(pg, "luzes") ? PAGE_LUZES
              : !strcmp(pg, "clima") ? PAGE_CLIMA
              : !strcmp(pg, "fidgets") ? PAGE_MENU
              : !strcmp(pg, "bolha") ? PAGE_BOLHA
              : !strcmp(pg, "apertar") ? PAGE_APERTAR
              : !strcmp(pg, "spinner") ? PAGE_SPINNER
              : !strcmp(pg, "violao") ? PAGE_VIOLAO
              : !strcmp(pg, "catraca") ? PAGE_CATRACA
              : !strcmp(pg, "bolinha") ? PAGE_BOLINHA
              : !strcmp(pg, "labirinto") ? PAGE_LABIRINTO
              : !strcmp(pg, "ziper") ? PAGE_ZIPER
              : !strcmp(pg, "menu") || !strcmp(pg, "navegacao") ? PAGE_NAVEGACAO
              : !strcmp(pg, "newton") ? PAGE_NEWTON
              : !strcmp(pg, "bolhas") ? PAGE_BOLHAS
              : !strcmp(pg, "dino") ? PAGE_DINO
              : !strcmp(pg, "cuidar") ? PAGE_CUIDAR
              : !strcmp(pg, "brincar") ? PAGE_BRINCAR
              : !strcmp(pg, "estudar") ? PAGE_ESTUDAR
              : !strcmp(pg, "comer") ? PAGE_COMER
              : !strcmp(pg, "banho") ? PAGE_BANHO
              : !strcmp(pg, "saude") ? PAGE_SAUDE
              : !strcmp(pg, "dormir") ? PAGE_DORMIR
              : !strcmp(pg, "sono") ? PAGE_SONO
              : !strcmp(pg, "carregando") ? PAGE_CARREGANDO
              : !strcmp(pg, "configs") ? PAGE_CONFIGS
              : !strcmp(pg, "wifi") ? PAGE_WIFI
              : !strcmp(pg, "aod") ? PAGE_AOD : PAGE_HOME;
        if (p == PAGE_CARREGANDO) { /* screenshot: carregando forcado */
            s_charging = 1; s_usb = 1; s_charge_forced = 1;
        }
        if (p == PAGE_BRINCAR) { /* JQ_SIM_BRINCAR: estado forcado */
            const char *br = getenv("JQ_SIM_BRINCAR");
            memset(&s_brincar, 0, sizeof s_brincar);
            s_jq.needs.energy = 80; s_jq.needs.affection = 60;
            jq_brincar_open(&s_brincar, 80, s_env == ENV_CHUVA, 12345);
            if (br && !strcmp(br, "peteleco")) {
                int cx = jq_brincar_card_cx(JQ_BRINCAR_BOLA);
                jq_brincar_press(&s_brincar, cx,
                                 JQ_BRINCAR_CARD_Y + 18);
                jq_brincar_move(&s_brincar, cx + 26,
                                JQ_BRINCAR_CARD_Y - 52);
            } else if (br && (!strcmp(br, "correndo")
                              || !strcmp(br, "pegou")
                              || !strcmp(br, "voltando")
                              || !strcmp(br, "entregou")
                              || !strcmp(br, "escorregao"))) {
                if (!strcmp(br, "escorregao")) s_brincar.raining = 1;
                s_brincar.mode = !strcmp(br, "correndo")
                                     ? JQ_BRINCAR_CORRENDO
                                 : !strcmp(br, "pegou")
                                     ? JQ_BRINCAR_PEGOU
                                 : !strcmp(br, "entregou")
                                     ? JQ_BRINCAR_ENTREGOU
                                     : JQ_BRINCAR_VOLTANDO;
                s_brincar.mode_ms = s_brincar.mode == JQ_BRINCAR_CORRENDO
                                        ? 900
                                    : s_brincar.mode == JQ_BRINCAR_VOLTANDO
                                        ? (!strcmp(br, "escorregao")
                                               ? jq_brincar_correr_ms(
                                                     &s_brincar) - 200
                                               : 800)
                                    : s_brincar.mode == JQ_BRINCAR_ENTREGOU
                                        ? 500 : 300;
                if (s_brincar.mode == JQ_BRINCAR_ENTREGOU)
                    s_brincar.turns = 1;
            } else if (br && (!strcmp(br, "cabo")
                              || !strcmp(br, "soltou"))) {
                s_brincar.mode = !strcmp(br, "cabo")
                                     ? JQ_BRINCAR_CABO
                                     : JQ_BRINCAR_CABO_FIM;
                s_brincar.cabo_ms = 2100;
                s_brincar.cabo_stars = 2;
                s_brincar.cabo_hold = s_brincar.mode == JQ_BRINCAR_CABO;
                s_brincar.cabo_x = 116; s_brincar.cabo_y = 196;
                s_brincar.mode_ms = 400;
            } else if (br && (!strcmp(br, "jabuticaba")
                              || !strcmp(br, "nhac")
                              || !strcmp(br, "fim"))) {
                jq_catch_start(&s_brincar.catch_game, 7);
                s_brincar.catch_active = 1;
                s_brincar.mode = JQ_BRINCAR_FRUTA_JOGO;
                s_brincar.catch_game.caught = 3;
                s_brincar.catch_game.round = 3;
                s_brincar.catch_game.x = 150;
                s_brincar.catch_game.y = 92.0f;
                if (!strcmp(br, "nhac")) {
                    s_brincar.nhac_ms = 200;
                    s_brincar.nhac_x = 150; s_brincar.nhac_y = 92;
                } else if (!strcmp(br, "fim")) {
                    s_brincar.catch_game.round = JQ_CATCH_TOTAL;
                    s_brincar.catch_game.caught = 6;
                    s_brincar.catch_active = 0;
                    s_brincar.mode = JQ_BRINCAR_FRUTA_FIM;
                    s_brincar.turns = 3;
                }
            } else if (br && !strcmp(br, "festa")) {
                s_brincar.mode = JQ_BRINCAR_FESTA;
                s_brincar.mode_ms = 600;
                s_brincar.turns = JQ_BRINCAR_LIMITE;
            } else if (br && (!strcmp(br, "cansado")
                              || !strcmp(br, "recusa"))) {
                s_brincar.mode = JQ_BRINCAR_CANSADO;
                s_brincar.recusa = !strcmp(br, "recusa");
                if (s_brincar.recusa) s_jq.needs.energy = 12;
                else s_brincar.turns = JQ_BRINCAR_LIMITE;
            } else if (br && !strcmp(br, "chuva")) {
                s_brincar.raining = 1;
            } else if (br && !strcmp(br, "noite")) {
                s_night = 1.0f; s_env = ENV_NOITE;
            } else if (br && !strcmp(br, "calor")) {
                s_temp_heat = 1.0f; s_temp_cold = 0.0f;
            } /* esperando: cartas no pomar */
        }
        if (p == PAGE_ESTUDAR) { /* JQ_SIM_ESTUDAR: estado forcado */
            const char *es = getenv("JQ_SIM_ESTUDAR");
            memset(&s_estudar, 0, sizeof s_estudar);
            s_jq.needs.energy = 80; s_jq.needs.study = 40;
            jq_estudar_open(&s_estudar, 12345, 80, 40);
            /* materia forcada sem mexer no rodizio da sessao */
            int mat = es && !strcmp(es, "cores") ? JQ_MATERIA_CORES
                    : es && !strcmp(es, "figura") ? JQ_MATERIA_FIGURA
                    : es && !strcmp(es, "abc") ? JQ_MATERIA_ABC
                    : JQ_MATERIA_CONTAS;
            s_estudar.materia = s_estudar.last_materia = mat;
            s_estudar.question = 2; s_estudar.points = 4;
            s_estudar.hits = 2;
            jq_estudar_question(&s_estudar);
            if (mat == JQ_MATERIA_CONTAS) { /* 2+2 do mockup */
                s_estudar.a = 2; s_estudar.b = 2; s_estudar.target = 4;
                s_estudar.opt[0] = 3; s_estudar.opt[1] = 4;
                s_estudar.opt[2] = 5; s_estudar.correct = 1;
            }
            if (es && !strcmp(es, "acertou")) {
                jq_estudar_answer(&s_estudar, s_estudar.correct, 40);
                s_estudar.hit_ms = 700; /* pousou, +4 e coracoes */
            } else if (es && !strcmp(es, "errou")) {
                jq_estudar_answer(&s_estudar,
                                  (s_estudar.correct + 1) % 3, 40);
                s_estudar.wrong_ms = 500; /* cabeca torta */
            } else if (es && !strcmp(es, "voltou")) {
                s_estudar.errou = 1;
                s_estudar.disabled_mask =
                    1 << ((s_estudar.correct + 1) % 3);
            } else if (es && !strcmp(es, "nota")) {
                s_estudar.done = 1; s_estudar.active = 0;
                s_estudar.nota = 10; s_estudar.points = 10;
                s_estudar.nota_ms = JQ_ESTUDAR_NOTA_MS;
                s_estudar.open_mode = JQ_ESTUDAR_ABRE_SELO;
            } else if (es && !strcmp(es, "cansado")) {
                s_jq.needs.energy = 12;
                s_estudar.open_mode = JQ_ESTUDAR_ABRE_CANSADO;
            } else if (es && !strcmp(es, "cheia")) {
                s_estudar.licoes = JQ_ESTUDAR_LIMITE_LICOES;
                s_estudar.active = 0;
                s_estudar.open_mode = JQ_ESTUDAR_ABRE_CHEIA;
            }
            s_estudar_open_t = -2.0f; /* cochilo ja descido */
        }
        if (care_scene_is_page(p)) { /* momento bonito p/ screenshot */
            jq_care_scene_kind_t kind = p == PAGE_COMER ? JQ_CARE_SCENE_COMER
                : p == PAGE_BANHO ? JQ_CARE_SCENE_BANHO
                : p == PAGE_SAUDE ? JQ_CARE_SCENE_SAUDE : JQ_CARE_SCENE_DORMIR;
            jq_care_scene_start(&s_care_scene, kind);
            s_care_scene_start = 0.0f;
            if (kind == JQ_CARE_SCENE_COMER) {
                /* Estado forcado p/ screenshot (JQ_SIM_COMER); sem
                 * ele, torta no meio da bocada como antes. */
                static const jq_food_t TRIO_A[3] = {
                    JQ_FOOD_TORTA, JQ_FOOD_JABUTICABA, JQ_FOOD_COXINHA };
                static const jq_food_t TRIO_B[3] = {
                    JQ_FOOD_BOLO, JQ_FOOD_MELANCIA, JQ_FOOD_SANDUICHE };
                static const jq_food_t TRIO_C[3] = {
                    JQ_FOOD_SANDUICHE, JQ_FOOD_JABUTICABA,
                    JQ_FOOD_MELANCIA };
                const char *cm = getenv("JQ_SIM_COMER");
                s_jq.needs.satiety = 55;
                jq_care_scene_start_comer(&s_care_scene, TRIO_A,
                                          JQ_FOOD_TORTA, JQ_COMER_NORMAL,
                                          0, 0, 0);
                if (!cm || !strcmp(cm, "mordendo")) {
                    s_care_scene.food = JQ_FOOD_TORTA;
                    s_care_scene.progress = 2;
                    s_care_scene.bite_ms = 380; /* cabeca abaixada */
                } else if (!strcmp(cm, "arrastando")) {
                    jq_care_comer_press(&s_care_scene,
                                        jq_comer_plate_x(0),
                                        JQ_COMER_PLATE_Y);
                    jq_care_comer_move(&s_care_scene, 86, 148);
                } else if (!strcmp(cm, "satisfeito")) {
                    s_jq.needs.satiety = 84;
                    jq_care_scene_start_comer(&s_care_scene, TRIO_A,
                                              JQ_FOOD_TORTA,
                                              JQ_COMER_NORMAL, 0, 4, 1);
                } else if (!strcmp(cm, "recusa")) {
                    s_jq.needs.satiety = 95;
                    jq_care_comer_press(&s_care_scene,
                                        jq_comer_plate_x(2),
                                        JQ_COMER_PLATE_Y);
                    jq_care_comer_move(&s_care_scene, 154, 140);
                    s_care_scene.refused_once = 1;
                    s_care_scene.refuse_ms = 200;
                } else if (!strcmp(cm, "dor")) {
                    s_jq.needs.satiety = 95;
                    s_jq.needs.health = 80;
                    s_care_scene.refused_once = 1;
                    s_care_scene.belly_ms = 300;
                    s_care_scene.done = 1;
                } else if (!strcmp(cm, "cafe")) {
                    jq_care_scene_start_comer(&s_care_scene, TRIO_B,
                                              JQ_FOOD_BOLO, JQ_COMER_CAFE,
                                              0, 0, 0);
                } else if (!strcmp(cm, "janta")) {
                    jq_care_scene_start_comer(&s_care_scene, TRIO_C,
                                              JQ_FOOD_MELANCIA,
                                              JQ_COMER_JANTA, 0, 0, 0);
                } else if (!strcmp(cm, "puto")) {
                    jq_care_scene_start_comer(&s_care_scene, TRIO_A,
                                              JQ_FOOD_BOLO, JQ_COMER_NORMAL,
                                              1, 0, 0);
                    s_care_scene.charme_done = 1;
                    s_care_scene.refuse_ms = 200;
                } /* parado: trio A, favorito torta, sem arrastar */
                const char *fd = getenv("JQ_SIM_FOOD");
                static const char *const FOOD_ENV[JQ_FOOD_COUNT] = {
                    "torta", "jabuticaba", "bolo",
                    "melancia", "sanduiche", "coxinha" };
                for (int i = 0; fd && i < JQ_FOOD_COUNT; i++)
                    if (!strcmp(fd, FOOD_ENV[i])) {
                        s_care_scene.food = (jq_food_t)i;
                        s_care_scene.plates[1] = (jq_food_t)i;
                    }
                s_last_food = (int)s_care_scene.food;
                for (int k = 0; k < 3; k++)
                    s_last_trio[k] = (int)s_care_scene.plates[k];
            }
            if (kind == JQ_CARE_SCENE_BANHO) {
                /* Estado forcado p/ screenshot (JQ_SIM_BANHO); sem
                 * ele, esfregando com espuma como antes. */
                const char *bn = getenv("JQ_SIM_BANHO");
                static const uint8_t FOAM_SEED[JQ_BATH_FOAM_ROWS]
                                              [JQ_BATH_FOAM_COLS] = {
                    {2,0,0,0,0,0,0,2}, {3,2,0,0,0,0,2,3},
                    {3,3,1,0,0,1,3,3}, {3,3,2,2,2,2,3,3},
                    {3,3,3,3,3,3,3,3} };
                memset(&s_banho, 0, sizeof s_banho);
                s_jq.needs.hygiene = 45;
                jq_care_scene_start_banho(&s_care_scene, &s_banho,
                                          s_jq.needs.hygiene, 0);
                if (bn && !strcmp(bn, "sujo")) {
                    s_jq.needs.hygiene = 32;
                    jq_care_scene_start_banho(&s_care_scene, &s_banho,
                                              32, 0);
                } else if (bn && !strcmp(bn, "descuidado")) {
                    s_jq.needs.hygiene = 12;
                    jq_care_scene_start_banho(&s_care_scene, &s_banho,
                                              12, 0);
                } else if (bn && !strcmp(bn, "enxaguando")) {
                    s_jq.needs.hygiene = 68;
                    jq_care_scene_start_banho(&s_care_scene, &s_banho,
                                              20, 0);
                    s_care_scene.banho_stage = JQ_BANHO_ENXAGUAR;
                    s_care_scene.banho_scrub_work = JQ_BANHO_SCRUB_WORK;
                    s_care_scene.rinse_ms = 300;
                    s_care_scene.banho_tool = JQ_BANHO_TOOL_CHUVEIRO;
                    s_care_scene.banho_tool_x = 126;
                    s_care_scene.banho_tool_y = 88;
                } else if (bn && !strcmp(bn, "frio")) {
                    s_jq.needs.hygiene = 68;
                    jq_care_scene_start_banho(&s_care_scene, &s_banho,
                                              20, 1);
                    s_care_scene.banho_stage = JQ_BANHO_ENXAGUAR;
                    s_care_scene.banho_scrub_work = JQ_BANHO_SCRUB_WORK;
                    s_care_scene.rinse_ms = 300;
                    s_care_scene.banho_tool = JQ_BANHO_TOOL_CHUVEIRO;
                    s_care_scene.banho_tool_x = 126;
                    s_care_scene.banho_tool_y = 88;
                } else if (bn && !strcmp(bn, "secando")) {
                    s_jq.needs.hygiene = 86;
                    jq_care_scene_start_banho(&s_care_scene, &s_banho,
                                              20, 0);
                    s_care_scene.banho_stage = JQ_BANHO_SECAR;
                    s_care_scene.banho_dry_work = 54;
                    s_care_scene.banho_wet = 55;
                    s_care_scene.banho_tool = JQ_BANHO_TOOL_TOALHA;
                    s_care_scene.banho_tool_x = 102;
                    s_care_scene.banho_tool_y = 104;
                } else if (bn && !strcmp(bn, "sacudindo")) {
                    s_jq.needs.hygiene = 100;
                    jq_care_scene_start_banho(&s_care_scene, &s_banho,
                                              20, 0);
                    s_care_scene.banho_stage = JQ_BANHO_SACUDIR;
                    s_care_scene.banho_shake_ms = 520;
                    s_care_scene.banho_wet = 0;
                } else if (bn && !strcmp(bn, "cheiroso")) {
                    s_jq.needs.hygiene = 100;
                    jq_care_scene_start_banho(&s_care_scene, &s_banho,
                                              20, 0);
                    s_care_scene.banho_stage = JQ_BANHO_PRONTO;
                    s_care_scene.done = 1;
                    s_care_scene.rewarded = 1;
                    s_care_scene.banho_wet = 0;
                } else if (bn && !strcmp(bn, "recusa")) {
                    s_jq.needs.hygiene = 96;
                    jq_care_scene_start_banho(&s_care_scene, &s_banho,
                                              96, 0);
                    s_care_scene.banho_refused_once = 1;
                    s_care_scene.banho_penalized = 1;
                    s_care_scene.banho_refuse_ms = 300;
                } else { /* esfregando (padrao) */
                    s_care_scene.banho_scrub_work = 120;
                    s_care_scene.banho_tool = JQ_BANHO_TOOL_ESCOVA;
                    s_care_scene.banho_tool_x = 142;
                    s_care_scene.banho_tool_y = 118;
                    jq_care_bath_brush(&s_care_scene, 142, 118, 1);
                }
                if (!bn || !strcmp(bn, "esfregando")
                    || !strcmp(bn, "enxaguando") || !strcmp(bn, "frio")) {
                    /* espuma alta nas laterais/embaixo, rosto visivel;
                     * no enxague, metade ja derreteu */
                    int rinse = s_care_scene.banho_stage
                                == JQ_BANHO_ENXAGUAR;
                    for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
                        for (int c = 0; c < JQ_BATH_FOAM_COLS; c++) {
                            int lvl = FOAM_SEED[r][c];
                            if (rinse && lvl > 1) lvl--;
                            if (rinse && c >= 3 && c <= 4 && r < 3)
                                lvl = 0;
                            s_care_scene.foam[r][c] = (uint8_t)lvl;
                        }
                    s_care_scene.banho_foam_start =
                        jq_banho_foam_total(&s_care_scene) + (rinse ? 18 : 0);
                    static const int BUB[6][4] = {
                        {70,96,5,1}, {96,76,4,1}, {164,88,6,1},
                        {186,120,4,1}, {52,132,4,1}, {120,64,5,2} };
                    for (int i = 0; i < 6; i++) {
                        s_care_scene.bubbles[i].x = BUB[i][0];
                        s_care_scene.bubbles[i].y = BUB[i][1];
                        s_care_scene.bubbles[i].r = BUB[i][2];
                        s_care_scene.bubbles[i].state = BUB[i][3];
                        s_care_scene.bubbles[i].age_ms = 90;
                    }
                }
                jq_banho_update_progress(&s_care_scene);
                jq_banho_session_save(&s_care_scene, &s_banho);
            }
            if (kind == JQ_CARE_SCENE_SAUDE) {
                /* Estado forcado p/ screenshot (JQ_SIM_SAUDE); sem
                 * ele, saudavel com vacina em dia. */
                const char *sd = getenv("JQ_SIM_SAUDE");
                int32_t today = saude_today();
                if (!today) { s_year = 2026; s_month = 12; s_day = 31;
                              today = saude_today(); }
                jq_saude_load(&s_saude, NULL);
                s_saude.sv.vac_day = today - 16;
                s_saude.sv.roll_day = today;
                s_saude.sv.refuse_day = today;
                s_jq.needs.health = 82;
                if (sd && !strcmp(sd, "vencida")) {
                    s_saude.sv.vac_day = today - 31;
                } else if (sd && !strcmp(sd, "resfriado")) {
                    s_saude.sv.illness = JQ_ILL_RESFRIADO;
                } else if (sd && !strcmp(sd, "pulga")) {
                    s_saude.sv.illness = JQ_ILL_PULGA;
                } else if (sd && !strcmp(sd, "barriga")) {
                    s_saude.sv.illness = JQ_ILL_BARRIGA;
                } else if (sd && !strcmp(sd, "medindo")) {
                    s_saude.sv.illness = JQ_ILL_RESFRIADO;
                    s_saude.mode = JQ_SAUDE_MEDINDO;
                    s_saude.mode_ms = 200;
                } else if (sd && !strcmp(sd, "febre")) {
                    s_saude.sv.illness = JQ_ILL_RESFRIADO;
                    s_saude.mode = JQ_SAUDE_RESULTADO;
                    s_saude.fever = 1;
                } else if (sd && !strcmp(sd, "colher")) {
                    s_saude.sv.illness = JQ_ILL_RESFRIADO;
                    s_saude.drag_tool = JQ_SAUDE_TOOL_COLHER;
                    s_saude.drag_x = 128; s_saude.drag_y = 132;
                } else if (sd && !strcmp(sd, "curado")) {
                    s_saude.mode = JQ_SAUDE_CURADO;
                    s_saude.mode_ms = 500;
                    s_jq.needs.health = 100;
                } else if (sd && !strcmp(sd, "recusa")) {
                    s_saude.mode = JQ_SAUDE_RECUSA;
                    s_saude.mode_ms = -600; /* segura p/ screenshot */
                    s_saude.sv.refusals = 1;
                } else if (sd && !strcmp(sd, "medinho")) {
                    s_saude.sv.vac_day = today - 31;
                    s_saude.drag_tool = JQ_SAUDE_TOOL_CARIMBO;
                    s_saude.drag_x = 164; s_saude.drag_y = 128;
                } else if (sd && !strcmp(sd, "pic")) {
                    s_saude.sv.vac_day = today;
                    s_saude.sv.consolo = 0;
                    s_saude.mode = JQ_SAUDE_PIC;
                    s_saude.mode_ms = -400; /* segura p/ screenshot */
                } else if (sd && !strcmp(sd, "consolo")) {
                    s_saude.sv.vac_day = today;
                    s_saude.sv.consolo = 1;
                    s_saude.mode = JQ_SAUDE_CONSOLO;
                } else if (sd && !strcmp(sd, "selo")) {
                    s_saude.sv.vac_day = today;
                    s_saude.mode = JQ_SAUDE_SELO;
                } else if (sd && !strcmp(sd, "em-dia")) {
                    s_saude.sv.vac_day = today;
                    s_saude.mode = JQ_SAUDE_EM_DIA;
                }
            }
            if (kind == JQ_CARE_SCENE_DORMIR) {
                /* Estado forcado p/ screenshot (JQ_SIM_DORMIR);
                 * sem ele, dormindo sonhando com osso. */
                const char *dm = getenv("JQ_SIM_DORMIR");
                s_jq.needs.energy = 46;
                s_dormir.initialized = 1;
                s_dormir.light_on = 0; s_dormir.covered = 1;
                s_dormir.messy = 0; s_dormir.grumbles = 0;
                s_dormir.grumble_idle_ms = 0;
                s_dormir.dream = JQ_DREAM_OSSO;
                s_dormir.last_dream = -1;
                s_dormir.dream_ms = JQ_DORMIR_DREAM_SHOW_MS + 600;
                s_jq.sleeping = 1;
                if (dm && !strcmp(dm, "acordado")) {
                    s_dormir.light_on = 1; s_dormir.covered = 0;
                    s_jq.sleeping = 0; s_jq.needs.energy = 42;
                } else if (dm && !strcmp(dm, "apagada")) {
                    s_dormir.covered = 0; s_jq.sleeping = 0;
                    s_jq.needs.energy = 42;
                } else if (dm && !strcmp(dm, "dormindo")) {
                    s_dormir.dream_ms = 1200; /* ainda no Zzz */
                } else if (dm && !strcmp(dm, "sonho-bola")) {
                    s_dormir.dream = JQ_DREAM_BOLA;
                } else if (dm && !strcmp(dm, "sonho-jabuticaba")) {
                    s_dormir.dream = JQ_DREAM_JABUTICABA;
                } else if (dm && !strcmp(dm, "resmungo")) {
                    s_dormir.grumbles = 1;
                    s_dormir.dream_ms = 1200;
                } else if (dm && !strcmp(dm, "puto")) {
                    s_jq.needs.energy = 38; /* selo -10 HUMOR */
                } else if (dm && !strcmp(dm, "bocejo")) {
                    s_dormir.light_on = 1; s_dormir.covered = 0;
                    s_jq.sleeping = 0; s_jq.needs.energy = 12;
                } /* sonho-osso: padrao acima */
                jq_care_scene_start_dormir(&s_care_scene, &s_dormir,
                                           s_jq.sleeping);
                if (dm && !strcmp(dm, "resmungo"))
                    s_care_scene.grumble_ms = 250;
                if (dm && !strcmp(dm, "puto")) {
                    s_care_scene.grumbles = 2;
                    jq_care_dormir_tap_dog(&s_care_scene,
                                           s_jq.needs.energy);
                    s_care_scene.wake_ms = 300;
                    s_jq.sleeping = 0;
                    jq_dormir_session_save(&s_care_scene, &s_dormir);
                }
                if (dm && !strcmp(dm, "bocejo"))
                    s_care_scene.yawn_ms = 950; /* abre no avanco do sim */
            }
        }
        if (p == PAGE_HOME) { /* JQ_SIM_PEDIDOS: pedido forcado */
            const char *pd = getenv("JQ_SIM_PEDIDOS");
            if (pd) {
                s_jq.needs.satiety = s_jq.needs.energy = 80;
                s_jq.needs.hygiene = s_jq.needs.affection = 80;
                s_jq.needs.health = 80;
                s_jq.sleeping = 0;
                if (!strcmp(pd, "fome")) s_jq.needs.satiety = 40;
                else if (!strcmp(pd, "sono")) s_jq.needs.energy = 40;
                else if (!strcmp(pd, "sujeira")) s_jq.needs.hygiene = 40;
                else if (!strcmp(pd, "carinho")) s_jq.needs.affection = 20;
                else if (!strcmp(pd, "dodoi")) s_jq.needs.health = 40;
                else if (!strcmp(pd, "tedio")) s_jq.needs.affection = 45;
            }
        }
        goto_page(p);
        const char *anim = getenv("JQ_SIM_AOD_ANIM");
        s_aod_start = anim ? -0.6f * (float)atof(anim) : -10.0f;
    }
    frame_prep();
}

uint32_t muse_pixel_accent(muse_mode_t mode) {
    switch (mode) {
    case MUSE_MODE_LISTENING: return 0x5cb8ff;
    case MUSE_MODE_SPEAKING: return 0x6ff0bf;
    case MUSE_MODE_THINKING: return 0xe07bff;
    case MUSE_MODE_ERROR: return 0xff5c5c;
    default: return 0xf0a848;
    }
}
uint32_t muse_pixel_working_accent(void) { return 0xffb54d; }
void muse_pixel_set_background(uint32_t rgb) { (void)rgb; }
void muse_pixel_set_size(int px) { s_size = px > MUSE_PIXEL_MAX_PX ? MUSE_PIXEL_MAX_PX : px; }

/* Reserva: swipe vertical circula as telas de conversa (atalho e o caminho). */
void juquinha_ui_swipe(int dir) {
    ensure_init();
    static const int ring[3] = { PAGE_HOME, PAGE_ESCUTA, PAGE_RESPONDENDO };
    int cur = s_page == PAGE_ESCUTA ? 1 : s_page == PAGE_RESPONDENDO ? 2 : 0;
    goto_page(ring[(cur + dir + 3) % 3]);
}

/* Toque completo (fidgets V1): pressionar/arrastar/soltar em coordenadas
 * de tela 0..466. Wake word/botao interrompem via mode (render). */
#ifdef ESP_PLATFORM
/* Alto-falante pelo caminho de "sons de app" do SDK: ele recusa sozinho
 * enquanto o Muse ouve ou fala. Sem CAPABILITIES_REGISTRY fica mudo. */
extern int muse_voice_play_sound(const int16_t *pcm, size_t frames,
                                 void (*done)(void *, bool, int), void *ctx)
    __attribute__((weak));
static volatile bool s_snd_busy[2];
static void snd_done(void *ctx, bool played, int left) {
    (void)played; (void)left;
    s_snd_busy[(intptr_t)ctx & 1] = false;
}
#endif
__attribute__((weak)) void juquinha_fidget_sound_pcm(const int16_t *pcm,
                                                     int frames,
                                                     int sample_rate) {
#ifdef ESP_PLATFORM
    static int16_t play[2][4800]; /* 300 ms: vivos ate o done() */
    (void)sample_rate;         /* ja vem em 16 kHz */
    if (!muse_voice_play_sound || frames <= 0) return;
    int k = jq_sndq_pick(s_snd_busy[0], s_snd_busy[1], s_snd_queue);
    if (k < 0) return;
    if (frames > 4800) frames = 4800;
    memcpy(play[k], pcm, (size_t)frames * sizeof play[k][0]);
    s_snd_busy[k] = true;
    if (!muse_voice_play_sound(play[k], (size_t)frames, snd_done,
                               (void *)(intptr_t)k))
        s_snd_busy[k] = false;
#else
    (void)pcm; (void)sample_rate;
    if (getenv("JQ_SIM_SOUND_LOG"))
        fprintf(stderr, "SOM %d frames fila=%d\n", frames, s_snd_queue);
#endif
}

/* Motor no GPIO16 (IN do modulo). No simulador so registra em JQ_SIM_HAPTIC. */
#define JQ_MOTOR_GPIO 16
#ifdef ESP_PLATFORM
static void motor_off(void *arg) { (void)arg; gpio_set_level(JQ_MOTOR_GPIO, 0); }
#endif
__attribute__((weak)) void juquinha_vibrate(int ms) {
#ifdef ESP_PLATFORM
    static esp_timer_handle_t timer;
    if (!timer) {
        const esp_timer_create_args_t args = { .callback = motor_off, .name = "jq_motor" };
        if (esp_timer_create(&args, &timer) != ESP_OK) return;
        gpio_reset_pin(JQ_MOTOR_GPIO);
        gpio_set_direction(JQ_MOTOR_GPIO, GPIO_MODE_OUTPUT);
    }
    /* Timer armado ANTES de ligar (auditoria 30/12/2026): se armar
     * falhar, o motor nem liga; se o callback ja tiver rodado quando
     * ligar, o is_active abaixo desliga. Motor preso ligado, nao. */
    esp_timer_stop(timer);
    gpio_set_level(JQ_MOTOR_GPIO, 0);
    if (ms <= 0
        || esp_timer_start_once(timer, (uint64_t)ms * 1000) != ESP_OK)
        return;
    gpio_set_level(JQ_MOTOR_GPIO, 1);
    if (!esp_timer_is_active(timer)) gpio_set_level(JQ_MOTOR_GPIO, 0);
#else
    if (getenv("JQ_SIM_HAPTIC")) fprintf(stderr, "vibra %d ms\n", ms);
#endif
}

static void fg_personality(int ev) {
    if (ev & (JQ_FG_PET | JQ_FG_CALM)) jq_event(&s_jq, JQ_EV_PET, 0);
    if (ev & JQ_FG_ANGRY) jq_event(&s_jq, JQ_EV_SCOLD, 0);
}
static jq_swipe_back_t s_swipe; /* swipe esquerda->direita = voltar */
/* menu de icones: grade 4x3, 11 fidgets + VOLTAR (v10, menu
 * direto: o atalho da Home abre este menu). */
static const struct { int x, y, page; } FG_MENU[12] = {
    { 56, 52, PAGE_BOLHA },
    { 96, 52, PAGE_APERTAR },
    { 136, 52, PAGE_SPINNER },
    { 176, 52, PAGE_CATRACA },
    { 56, 110, PAGE_VIOLAO },
    { 96, 110, PAGE_BOLINHA },
    { 136, 110, PAGE_LABIRINTO },
    { 176, 110, PAGE_ZIPER },
    { 56, 168, PAGE_NEWTON },
    { 96, 168, PAGE_BOLHAS },
    { 136, 168, PAGE_DINO },
    { 176, 168, PAGE_HOME },
};

/* Toque pra calar (parceiro Claude, 28/12/2026): na placa o
 * install_v3 define juquinha_hush() como um aperta-e-solta do botao
 * de falar; o SDK descarta o toque curto (<250 ms, HOLD_MS) como
 * fala, entao nao abre gravacao vazia — so interrompe a resposta.
 * No simulador o hook fraco nao faz nada e vale o fechamento visual. */
__attribute__((weak)) void juquinha_hush(void) {}

/* Bordas da tecla fisica de falar (BOOT na 1.75 Standard), da task
 * de input: press/release podem vir juntos num poll (toque rapido
 * ou soltura do aperto anterior + aperto novo ainda segurado).
 * Segurar >=250 ms continua fala do SDK; aqui so o toque curto
 * vira acao pendente, aplicada no render (sem mexer em pagina de
 * outra task). Toque na tela/bench nao passa por aqui. */
void juquinha_boot_edges(int press, int release, int sdk_asleep,
                         int blocked, int64_t at_us) {
    int was_down = s_boot_down;
    if (release && was_down) {
        int dur_ms = (int)((at_us - s_boot_down_us) / 1000);
        jq_boot_action_t a = jq_boot_decide(dur_ms, s_boot_page,
                                            s_boot_asleep, s_boot_blocked,
                                            s_boot_conversa);
        if (a != JQ_BOOT_NONE) s_boot_pending = (int)a;
        s_boot_down = 0;
    }
    if (press && !s_boot_down) {
        s_boot_down = 1;
        s_boot_down_us = at_us;
        s_boot_page = s_page;
        s_boot_asleep = sdk_asleep;
        s_boot_blocked = blocked;
        s_boot_conversa = s_last_mode == MUSE_MODE_LISTENING
                       || s_last_mode == MUSE_MODE_THINKING
                       || s_last_mode == MUSE_MODE_SPEAKING;
        if (release && !was_down) { /* aperto+soltura no poll: toque */
            jq_boot_action_t a = jq_boot_decide(0, s_boot_page,
                                                s_boot_asleep,
                                                s_boot_blocked,
                                                s_boot_conversa);
            if (a != JQ_BOOT_NONE) s_boot_pending = (int)a;
            s_boot_down = 0;
        }
    }
}

static int hush_reply(void) {
    jq_activity_t act = s_last_mode == MUSE_MODE_SPEAKING ? JQ_ACT_FALANDO
                      : s_last_mode == MUSE_MODE_THINKING ? JQ_ACT_PENSANDO
                      : s_last_mode == MUSE_MODE_ERROR ? JQ_ACT_ERRO
                      : s_last_mode == MUSE_MODE_LISTENING ? JQ_ACT_OUVINDO
                      : JQ_ACT_NONE;
    jq_hush_action_t a = jq_hush_decide(s_page == PAGE_RESPONDENDO, act);
    if (a == JQ_HUSH_NONE) return 0;
    if (a == JQ_HUSH_STOP) { s_hushed = 1; juquinha_hush(); }
    s_reply_until = 0;
    s_popup_until = -1.0f;
    jq_caption_set(&s_cap, "");
    goto_page(PAGE_HOME);
    return 1;
}

/* Configs: aplicar um toque num controle chamando o SDK de verdade.
 * O estado da tela vem de cfg_refresh() no render seguinte. */
static void cfg_apply(jq_cfg_hit_t hit) {
    cfg_refresh();
    switch (hit.item) {
    case JQ_CFG_TEMPO:
        if (hit.kind == JQ_CFG_HIT_MINUS || hit.kind == JQ_CFG_HIT_PLUS)
            muse_settings_set_sleep_s(jq_cfg_sleep_step(
                s_cfg_sleep_s, hit.kind == JQ_CFG_HIT_PLUS ? 1 : -1));
        break;
    case JQ_CFG_DORMIR_CARREGADO:
        if (hit.kind == JQ_CFG_HIT_TOGGLE)
            muse_settings_set_sleep_when_charged(!s_cfg_sleep_charged);
        break;
    case JQ_CFG_BRILHO:
        if (hit.kind == JQ_CFG_HIT_SLIDER)
            muse_settings_set_brightness(hit.slider_pct);
        break;
    case JQ_CFG_VOLUME:
        if (hit.kind == JQ_CFG_HIT_SLIDER)
            muse_settings_set_volume(hit.slider_pct);
        break;
    case JQ_CFG_ALTOFALANTE:
        if (hit.kind == JQ_CFG_HIT_TOGGLE)
            muse_settings_set_speaker_on(!s_cfg_speaker);
        break;
    case JQ_CFG_WIFI:
        if (hit.kind == JQ_CFG_HIT_TOGGLE) {
            if (!s_cfg_wifi_on || jq_cfg_confirm(&s_cfg_confirm, 1, fg_now_ms()))
                muse_settings_set_wifi_on(!s_cfg_wifi_on);
        }
        else if (hit.kind == JQ_CFG_HIT_ROW) {
            s_cfg_wifi_msg[0] = '\0';
            s_cfg_ap_count = 0;
            goto_page(PAGE_WIFI);
            if (s_cfg_wifi_on) muse_wifi_scan();
        }
        break;
    case JQ_CFG_VIBRACAO:
        if (hit.kind == JQ_CFG_HIT_TOGGLE)
            muse_settings_set_haptics(!s_cfg_haptics);
        break;
    case JQ_CFG_SONS:
        if (hit.kind == JQ_CFG_HIT_TOGGLE) {
            s_cfg_sons = !s_cfg_sons;
            cfg_sons_save();
        }
        break;
    case JQ_CFG_BLUETOOTH:
        if (hit.kind == JQ_CFG_HIT_TOGGLE)
            muse_ble_phone_setup(!s_cfg_ble_on);
        break;
    default:
        break; /* Bateria/Sobre: so status */
    }
    cfg_refresh();
}

/* Toque nas Configs e na lista de redes: arrastar rola (sem disparar
 * controle), slider acompanha o dedo, toque curto aplica no soltar,
 * swipe da borda esquerda e bolinha voltar retornam. */
static void cfg_touch(int phase, int lx, int ly, uint32_t now) {
    static jq_cfg_hit_t down_hit;
    static int down_x, down_y;
    if (jq_swipe_back_touch(&s_swipe, (jq_touch_phase_t)phase, lx, ly, now)) {
        s_cfg_dragging = 0;
        goto_page(s_page == PAGE_WIFI ? PAGE_CONFIGS : PAGE_NAVEGACAO);
        return;
    }
    int dx = lx - JQ_NAV_VOLTAR_CX, dy = ly - JQ_NAV_VOLTAR_CY;
    if (phase == 0 && dx * dx + dy * dy
            <= JQ_NAV_VOLTAR_HIT_R * JQ_NAV_VOLTAR_HIT_R) {
        s_cfg_dragging = 0;
        goto_page(s_page == PAGE_WIFI ? PAGE_CONFIGS : PAGE_NAVEGACAO);
        return;
    }
    if (s_page == PAGE_WIFI) {
        if (phase == 0 && lx >= JQ_CFG_LIST_X0 && lx <= JQ_CFG_LIST_X1
            && ly >= 52 && ly < 52 + 6 * 36) {
            int i = (ly - 52) / 36;
            if ((ly - 52) % 36 < 30 && i < s_cfg_ap_count) {
                if (s_cfg_aps[i].secure) {
                    /* sem teclado nesta entrega: honesto, nao inventa */
                    snprintf(s_cfg_wifi_msg, sizeof s_cfg_wifi_msg,
                             "Senha pelo celular");
                } else if (!jq_cfg_confirm(&s_cfg_confirm, 10 + i, now)) {
                    snprintf(s_cfg_wifi_msg, sizeof s_cfg_wifi_msg,
                             "Toque de novo");
                } else {
                    muse_settings_set_wifi(s_cfg_aps[i].ssid, "");
                    snprintf(s_cfg_wifi_msg, sizeof s_cfg_wifi_msg,
                             "Conectando...");
                }
            }
        }
        return;
    }
    if (phase == 0) {
        down_x = lx; down_y = ly;
        down_hit = jq_cfg_hit(lx, ly, s_cfg_scroll);
        s_cfg_dragging = 1;
        s_cfg_drag_y = ly;
        s_cfg_drag_scroll = s_cfg_scroll;
        s_cfg_moved = 0;
        s_cfg_slider_item = JQ_CFG_NONE;
    } else if (phase == 1 && s_cfg_dragging) {
        if (s_cfg_slider_item == JQ_CFG_NONE && !s_cfg_moved) {
            jq_cfg_gesture_t g = jq_cfg_gesture(lx - down_x, ly - down_y,
                                                down_hit.kind == JQ_CFG_HIT_SLIDER);
            if (g == JQ_CFG_G_SLIDE) s_cfg_slider_item = down_hit.item;
            else if (g == JQ_CFG_G_SCROLL) s_cfg_moved = 1;
        }
        if (s_cfg_slider_item != JQ_CFG_NONE) {
            jq_cfg_hit_t hit = { s_cfg_slider_item, JQ_CFG_HIT_SLIDER,
                                 jq_cfg_slider_value(s_cfg_slider_item, lx) };
            cfg_apply(hit);
        } else if (s_cfg_moved) {
            s_cfg_scroll = jq_cfg_scroll_drag(s_cfg_drag_scroll, ly - s_cfg_drag_y);
        }
    } else if (phase == 2) {
        if (s_cfg_dragging && !s_cfg_moved && s_cfg_slider_item == JQ_CFG_NONE
            && down_hit.kind != JQ_CFG_HIT_NONE)
            cfg_apply(down_hit); /* toque parado, inclusive na barra */
        s_cfg_dragging = 0;
        s_cfg_slider_item = JQ_CFG_NONE;
    }
}

/* Tocou no balao: vai direto pra cena certa (carinho e na Home). */
static void ped_abrir(jq_pedido_t k, uint32_t now) {
    if (k == JQ_PED_CARINHO) {
        jq_event(&s_jq, JQ_EV_PET, 0);
        care_play_sound(JQ_SND_AU);
        return;
    }
    care_play_sound(JQ_SND_TOQUE);
    if (k == JQ_PED_TEDIO) {
        jq_brincar_open(&s_brincar, s_jq.needs.energy, s_env == ENV_CHUVA,
                        now ^ (uint32_t)time(NULL));
        goto_page(PAGE_BRINCAR);
        return;
    }
    /* indices de CARE[]: comer, banho, saude, dormir */
    care_scene_open(k == JQ_PED_FOME ? 0 : k == JQ_PED_SUJEIRA ? 1
                    : k == JQ_PED_DODOI ? 4 : 5);
}

void juquinha_ui_touch(int phase, int sx, int sy) {
    ensure_init();
    int lx = sx * JQ_ART_W / 466, ly = sy * JQ_ART_W / 466;
    uint32_t now = fg_now_ms();
    s_fg.last_touch_ms = now;
    s_last_interact = s_t; /* qualquer toque adia o sono economico */
    if (phase == 2) s_last_touch_up_t = s_t;
    if (s_page == PAGE_SONO) {
        if (phase == 0) goto_page(PAGE_HOME); /* toque acorda */
        return;
    }
    if (s_page == PAGE_CARREGANDO) {
        if (phase == 0) { /* toque dispensa: so replugar traz de volta */
            s_charge_dismissed = 1;
            goto_page(PAGE_HOME);
        }
        return;
    }
    if (phase == 0 && s_page == PAGE_RESPONDENDO && hush_reply())
        return; /* toque na resposta: cala e volta pra Home */
    if (phase == 0 && s_popup_until > s_t) {
        s_popup_until = -1.0f; /* toque dispensa o popup de dado */
        return;
    }
    if (s_page == PAGE_AOD) {
        if (phase == 0) goto_page(PAGE_HOME);
        return;
    }
    if (s_page == PAGE_CONFIGS || s_page == PAGE_WIFI) {
        cfg_touch(phase, lx, ly, now);
        return;
    }
    /* swipe voltar (Ti, 25/12): fidget -> menu; menu/subpagina -> home.
     * Comeca na borda esquerda, nao briga com o arrastar dos fidgets. */
    if ((s_page >= PAGE_AGENDA && s_page <= PAGE_DINO)
        || (s_page >= PAGE_CUIDAR && s_page <= PAGE_DORMIR)
        || s_page == PAGE_NAVEGACAO) {
        if (jq_swipe_back_touch(&s_swipe, (jq_touch_phase_t)phase, lx, ly, now)) {
            /* fidget -> menu de icones; subpagina -> Menu se veio dele */
            goto_page(s_page == PAGE_BRINCAR || s_page == PAGE_ESTUDAR
                      || care_scene_is_page(s_page) ? PAGE_CUIDAR
                      : s_page == PAGE_NAVEGACAO ? PAGE_HOME
                      : s_page >= PAGE_BOLHA && s_page <= PAGE_DINO
                        && s_page != PAGE_MENU ? PAGE_MENU
                      : nav_dest_page(jq_nav_back(s_from_menu)));
            return;
        }
    }
    if (phase == 0 && s_page >= PAGE_BOLHA && s_page <= PAGE_DINO
        && s_page != PAGE_MENU && lx <= 16 && ly >= 92 && ly <= 140) {
        goto_page(PAGE_MENU); /* aba de voltar da borda (v10) */
        return;
    }
    if (s_page == PAGE_BOLHA) {
        { int ev = jq_bubble_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly, now);
          s_fg.pending_events |= ev; fg_personality(ev); }
        return;
    }
    if (s_page == PAGE_APERTAR) {
        { int ev = jq_squeeze_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly, now);
          s_fg.pending_events |= ev; fg_personality(ev); }
        return;
    }
    if (s_page == PAGE_NEWTON || s_page == PAGE_BOLHAS
        || s_page == PAGE_DINO) {
        int ev = s_page == PAGE_NEWTON
               ? jq_newton_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly, now)
               : s_page == PAGE_BOLHAS
               ? jq_freebubbles_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly, now)
               : jq_dino_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly, now);
        s_fg.pending_events |= ev; /* som drenado no render */
        return;
    }
    if (s_page == PAGE_SPINNER || s_page == PAGE_VIOLAO
        || s_page == PAGE_CATRACA || s_page == PAGE_BOLINHA
        || s_page == PAGE_LABIRINTO || s_page == PAGE_ZIPER) {
        int ev = s_page == PAGE_SPINNER
               ? jq_spinner_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly, now)
               : s_page == PAGE_VIOLAO
               ? jq_guitar_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly, now)
               : s_page == PAGE_BOLINHA
               ? jq_ball_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly, now)
               : s_page == PAGE_LABIRINTO
               ? jq_maze_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly, now)
               : s_page == PAGE_ZIPER
               ? jq_zipper_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly - 14, now)
               : jq_ratchet_touch(&s_fg, (jq_touch_phase_t)phase, lx, ly, now);
        s_fg.pending_events |= ev;
        if (ev & (JQ_FG_NOTE | JQ_FG_CALM)) jq_event(&s_jq, JQ_EV_PET, 0);
        return;
    }
    if (care_scene_is_page(s_page)) {
        if (phase == 0 && in_circle(lx, ly, 116, 214, 14)) {
            goto_page(PAGE_CUIDAR); /* voltar: dormir continua dormindo */
            return;
        }
        if (s_page == PAGE_DORMIR) {
            /* 3 opcoes: cordinha, cobertor, Juquinha (+ voltar).
             * Acordou puto: toque volta pra Cuidar. */
            if (s_care_scene.wake_ms >= 0) {
                if (phase == 0)
                    care_scene_apply(jq_care_scene_tap(&s_care_scene));
            } else if (phase == 0) {
                jq_care_dormir_press(&s_care_scene, lx, ly);
            } else if (phase == 1) {
                jq_care_dormir_move(&s_care_scene, lx, ly);
            } else if (phase == 2 && s_care_scene.dormir_drag) {
                care_scene_apply(jq_care_dormir_release(
                    &s_care_scene, lx, ly, s_jq.needs.energy));
            }
            return;
        }
        if (s_page == PAGE_BANHO) {
            /* 3 ferramentas do cenario (+ voltar): escova esfrega,
             * chuveirinho enxagua, toalha seca, na ordem da etapa.
             * Cheiroso: toque volta, mas pegar a escova e a
             * tentativa que faz ele fugir/recusar. */
            if (phase == 0) {
                if (s_care_scene.done
                    && jq_banho_tool_at(lx, ly) != JQ_BANHO_TOOL_ESCOVA)
                    care_scene_apply(jq_care_scene_tap(&s_care_scene));
                else
                    care_scene_apply(jq_care_banho_press(
                        &s_care_scene, lx, ly, s_jq.needs.hygiene));
            } else if (phase == 1) {
                care_scene_apply(jq_care_banho_move(
                    &s_care_scene, lx, ly, s_jq.needs.hygiene));
            } else if (phase == 2) {
                care_scene_apply(jq_care_banho_release(&s_care_scene,
                                                       lx, ly));
            }
            return;
        }
        if (s_page == PAGE_COMER) {
            /* Arrastar o prato ate a boca; so os 3 pratos (e o
             * voltar) respondem. Bocada em andamento espera
             * mastigar; concluida/dor, toque volta pra Cuidar. */
            int mastigando = !s_care_scene.done
                && s_care_scene.bite_ms >= 0 && s_care_scene.bite_ms < 300;
            if (phase == 0) {
                if (s_care_scene.done)
                    care_scene_apply(jq_care_scene_tap(&s_care_scene));
                else if (!mastigando)
                    jq_care_comer_press(&s_care_scene, lx, ly);
            } else if (phase == 1) {
                jq_care_comer_move(&s_care_scene, lx, ly);
            } else if (phase == 2 && s_care_scene.drag_slot >= 0) {
                care_scene_apply(jq_care_comer_release(
                    &s_care_scene, lx, ly, s_jq.needs.satiety));
            }
            return;
        }
        if (s_page == PAGE_SAUDE) {
            /* 3 ferramentas em carta (+ voltar): termometro, colher
             * e carimbo arrastaveis; consolo e carinho com o dedo;
             * curado/selo, toque volta pras cartas. */
            if (phase == 0) {
                if (s_saude.mode == JQ_SAUDE_CURADO
                    || s_saude.mode == JQ_SAUDE_SELO)
                    jq_saude_tap(&s_saude);
                else
                    saude_apply(jq_saude_press(&s_saude, lx, ly,
                                               saude_today()), 0);
            } else if (phase == 1) {
                jq_saude_move(&s_saude, lx, ly);
            } else if (phase == 2) {
                saude_apply(jq_saude_release(&s_saude, lx, ly,
                                             saude_today(),
                                             s_jq.needs.health), 0);
            }
            return;
        }
        return;
    }
    if (s_page == PAGE_BRINCAR) {
        /* 3 cartas (+ voltar): bola peteleco, corda segurar e
         * puxar, fruta tocar. Durante a jogada so o voltar. */
        if (phase == 0 && in_circle(lx, ly, 116, 214, 14)) {
            goto_page(PAGE_CUIDAR); /* jogada continua ao voltar */
            return;
        }
        if (phase == 0) {
            if (s_brincar.mode == JQ_BRINCAR_ENTREGOU
                || s_brincar.mode == JQ_BRINCAR_CABO_FIM
                || s_brincar.mode == JQ_BRINCAR_FRUTA_FIM
                || s_brincar.mode == JQ_BRINCAR_FESTA)
                brincar_apply(jq_brincar_tap(&s_brincar,
                                             s_jq.needs.energy,
                                             s_env == ENV_CHUVA));
            else
                brincar_apply(jq_brincar_press(&s_brincar, lx, ly));
        } else if (phase == 1) {
            jq_brincar_move(&s_brincar, lx, ly);
        } else if (phase == 2) {
            brincar_apply(jq_brincar_release(&s_brincar, lx, ly));
        }
        return;
    }
    if (phase != 0) return;
    if (s_page == PAGE_CUIDAR) {
        for (int i = 0; i < 6; i++) {
            int dx = lx - CARE[i].x, dy = ly - CARE[i].y;
            if (dx * dx + dy * dy < 22 * 22) {
                /* dormindo, so o botao DORMIR (acordar) responde */
                if (s_jq.sleeping && CARE[i].ev != JQ_EV_SLEEP) {
                    care_play_sound(JQ_SND_HUMHUM); /* shh, dormindo */
                    return;
                }
                care_play_sound(JQ_SND_TOQUE);
                if (CARE[i].ev == JQ_EV_PLAY) {
                    /* energia < 20 abre deitado (recusa sem punicao,
                     * como o Estudar); jogada no meio retoma */
                    jq_brincar_open(&s_brincar, s_jq.needs.energy,
                                    s_env == ENV_CHUVA,
                                    now ^ (uint32_t)time(NULL));
                    goto_page(PAGE_BRINCAR);
                    return;
                }
                if (CARE[i].ev == JQ_EV_STUDY) {
                    jq_estudar_open(&s_estudar,
                                    now ^ (uint32_t)time(NULL),
                                    s_jq.needs.energy, s_jq.needs.study);
                    s_estudar_open_t = s_t;
                    goto_page(PAGE_ESTUDAR);
                    return;
                }
                care_scene_open(i); /* comer/banho/saude/dormir: cena */
                return;
            }
        }
        if (in_circle(lx, ly, 116, 212, 16)) { goto_page(PAGE_HOME); return; }
        if (in_circle(lx, ly, 116, 122, 52) && !s_jq.sleeping) {
            jq_event(&s_jq, JQ_EV_PET, 0);
            care_play_sound(JQ_SND_AU);
        }
        return;
    }
    if (s_page == PAGE_ESTUDAR) {
        if (in_circle(lx, ly, 116, 214, 14)
            || s_estudar.open_mode != JQ_ESTUDAR_ABRE_LICAO) {
            goto_page(PAGE_CUIDAR); /* selo/recusa: toque volta */
            return;
        }
        int card = jq_estudar_card_at(lx, ly);
        if (card >= 0) {
            s_estudar.touch_x = lx; s_estudar.touch_y = ly;
            s_estudar.touch_ms = 0; /* anel no dedo */
            int act = jq_estudar_answer(&s_estudar, card,
                                        s_jq.needs.study);
            if (act & JQ_ESTUDAR_ACT_LESSON)
                jq_event(&s_jq, JQ_EV_LESSON, 0); /* -8 uma vez */
            if (act & JQ_ESTUDAR_ACT_HIT) {
                jq_event(&s_jq, JQ_EV_STUDY_HIT, 0); /* +4 */
                care_play_sound(JQ_SND_POP);
                if (s_cfg_haptics) juquinha_vibrate(30);
                if (s_estudar.question >= JQ_ESTUDAR_PERGUNTAS - 1) {
                    s_fx = 3; s_fx_start = s_t + 1.2f; /* APRENDI */
                    care_play_sound(JQ_SND_WIN);
                }
                pet_save();
            }
            if (act & JQ_ESTUDAR_ACT_WRONG) {
                care_play_sound(JQ_SND_CLICK);
                if (s_cfg_haptics) juquinha_vibrate(20);
            }
        }
        return;
    }
    if (s_page == PAGE_MENU) {
        for (int i = 0; i < 12; i++) {
            int dx = lx - FG_MENU[i].x, dy = ly - FG_MENU[i].y;
            if (dx * dx + dy * dy < 21 * 21) {
                goto_page(FG_MENU[i].page == PAGE_HOME
                          ? nav_dest_page(jq_nav_back(s_from_menu))
                          : FG_MENU[i].page);
                return;
            }
        }
        return;
    }
    if (s_page == PAGE_NAVEGACAO) {
        jq_nav_t d = jq_nav_menu_hit(lx, ly);
        if (d != JQ_NAV_NONE) {
            s_from_menu = d != JQ_NAV_HOME;
            goto_page(nav_dest_page(d));
        }
        return;
    }
    if (s_page == PAGE_HOME && jq_pedidos_hit(&s_ped, lx, ly)) {
        ped_abrir(jq_pedidos_tocar(&s_ped, (uint32_t)s_t), now);
        return;
    }
    if (s_page == PAGE_HOME) {
        int dx = lx - MOON_X, dy = ly - MOON_Y;
        /* com pedido na tela a Lua some: o toque dela some junto */
        if (!jq_pedidos_visivel(&s_ped)
            && dx * dx + dy * dy < 18 * 18) { goto_page(PAGE_AOD); return; }
        jq_nav_t d = jq_nav_home_hit(lx, ly);
        if (d != JQ_NAV_NONE) { goto_page(nav_dest_page(d)); return; }
    } else {
        int dx = lx - BACK_X, dy = ly - BACK_Y;
        if (dx * dx + dy * dy < 18 * 18) {
            goto_page(nav_dest_page(jq_nav_back(s_from_menu)));
            return;
        }
    }
    jq_event(&s_jq, JQ_EV_PET, 0); /* toque no caramelo = carinho */
}

/* Movimento (IMU na placa chama isto): acorda do sono economico. */
void juquinha_ui_motion(void) {
    ensure_init();
    s_last_interact = s_t;
    if (s_page == PAGE_SONO) goto_page(PAGE_HOME);
}

/* Compat: CLICKED antigo vira toque sintetico so se o toque completo
 * nao tiver acabado de acontecer (evita disparo duplo). */
void juquinha_ui_tap(int sx, int sy) {
    ensure_init();
    { /* botao tocado balanca */
        int px = sx * JQ_ART_W / (s_size > 0 ? s_size : 466);
        int py = sy * JQ_ART_W / (s_size > 0 ? s_size : 466);
        for (int i = 0; i < 6 && s_page == PAGE_CUIDAR; i++)
            if (abs(px - CARE[i].x) < 22 && abs(py - CARE[i].y) < 22) {
                s_press_x = CARE[i].x; s_press_y = CARE[i].y; s_press_t = s_t;
            }
    }
    if (hush_reply()) return; /* clique na resposta cala (sem disparo duplo) */
    if (s_t - s_last_touch_up_t < 0.6f) return;
    juquinha_ui_touch(0, sx, sy);
    juquinha_ui_touch(2, sx, sy);
}

static int dog_for_emotion(jq_emotion_t e) {
    switch (e) {
    case JQ_EMO_HAPPY: return D_FELIZ;
    case JQ_EMO_LISTENING: return D_OUVINDO;
    case JQ_EMO_ANGRY: return D_PUTO;
    case JQ_EMO_SARCASTIC: case JQ_EMO_THINKING: return D_SARCASTICO;
    case JQ_EMO_CRYING: return D_CHORO;
    case JQ_EMO_SLEEPY: return D_SONO;
    case JQ_EMO_HUNGRY: return D_FOME;
    default: return D_NEUTRO;
    }
}

/* ---- Ele pedindo as coisas: gestos e balao na Home ------------- */
static jq_pedido_t ped_na_tela(void) {
    return s_page == PAGE_HOME ? jq_pedidos_visivel(&s_ped) : JQ_PED_NADA;
}
static int ped_traco(int lx, int ly, float ax, float ay, float bx, float by,
                     float w) {
    float dx = bx - ax, dy = by - ay;
    float t = ((lx - ax) * dx + (ly - ay) * dy) / (dx * dx + dy * dy + 0.001f);
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    float ex = lx - ax - t * dx, ey = ly - ay - t * dy;
    return ex * ex + ey * ey <= w * w / 4;
}
/* traco claro com contorno escuro: le no dia, na noite e na chuva */
static uint16_t ped_risco(uint16_t px, int lx, int ly, float ax, float ay,
                          float bx, float by) {
    if (ped_traco(lx, ly, ax, ay, bx, by, 3.6f)) px = rgb565(74, 42, 34);
    if (ped_traco(lx, ly, ax, ay, bx, by, 1.7f)) px = rgb565(255, 248, 235);
    return px;
}
/* objetos do pedido, por cima da cena */
static uint16_t ped_extras(uint16_t px, int lx, int ly) {
    jq_pedido_t k = ped_na_tela();
    if (!k) return px;
    float t = s_t - s_ped_t0;
    uint16_t dk = rgb565(74, 42, 34), cr = rgb565(255, 248, 235);
    if (k == JQ_PED_FOME) { /* tigela e barriga roncando */
        int cx = 48, cy = 172;
        float ex = (lx - cx) / 19.0f, ey = (ly - cy) / 11.0f;
        if (ly >= cy && ex * ex + ey * ey <= 1.15f) px = dk;
        if (ly >= cy && ex * ex + ey * ey <= 0.86f) px = rgb565(232, 140, 40);
        float fy = (ly - cy) / 5.0f;
        if (ex * ex + fy * fy <= 1) px = dk;
        if (ex * ex + fy * fy <= 0.7f) px = rgb565(150, 90, 50);
        if (in_circle(lx, ly, cx - 6, cy - 1, 3)
            || in_circle(lx, ly, cx + 2, cy - 3, 3)
            || in_circle(lx, ly, cx + 8, cy, 2))
            px = rgb565(186, 118, 62);
        int w = ((int)(t * 8) % 2) * 2;
        for (int lado = -1; lado <= 1; lado += 2)
            for (int i = 0; i < 2; i++) {
                float x = 116 + lado * (36 + i * 7 + w), y = 160;
                px = ped_risco(px, lx, ly, x, y - 6, x + lado * 3, y - 2);
                px = ped_risco(px, lx, ly, x + lado * 3, y - 2, x, y + 2);
                px = ped_risco(px, lx, ly, x, y + 2, x + lado * 3, y + 6);
            }
    } else if (k == JQ_PED_SONO) { /* Z subindo */
        for (int i = 0; i < 3; i++) {
            int x = 62 - i * 11, y = 96 - i * 14 - (int)(t * 6) % 4;
            int n = 5 + i * 2;
            px = ped_risco(px, lx, ly, x, y, x + n, y);
            px = ped_risco(px, lx, ly, x + n, y, x, y + n);
            px = ped_risco(px, lx, ly, x, y + n, x + n, y + n);
        }
    } else if (k == JQ_PED_SUJEIRA) { /* manchas, mosquinhas, coceira */
        static const int M[4][3] = {
            { 96, 158, 5 }, { 138, 170, 4 }, { 132, 98, 4 }, { 88, 120, 3 } };
        for (int i = 0; i < 4; i++)
            if (in_circle(lx, ly, M[i][0], M[i][1], M[i][2])
                && (((lx + ly) & 1)
                    || in_circle(lx, ly, M[i][0], M[i][1], M[i][2] - 2)))
                px = rgb565(126, 92, 58);
        for (int i = 0; i < 2; i++) {
            float a = t * 5 + i * 3.1f;
            int x = (int)(116 + (i ? -56 : 52) * cosf(a * 0.7f));
            int y = (int)(88 + i * 20 + 14 * sinf(a * 1.6f));
            if (in_circle(lx, ly, x - 4, y - 3, 4)
                || in_circle(lx, ly, x + 4, y - 3, 4))
                px = rgb565(225, 240, 255);
            if (in_circle(lx, ly, x, y, 4)) px = rgb565(30, 26, 34);
        }
        for (int i = 0; i < 3; i++)
            px = ped_risco(px, lx, ly, 160 + i * 5, 112 + i * 9,
                           169 + i * 5, 107 + i * 9);
    } else if (k == JQ_PED_CARINHO) { /* patinhas encostadas no vidro */
        uint16_t rosa = rgb565(240, 140, 150);
        for (int lado = -1; lado <= 1; lado += 2) {
            int x = 116 + lado * 46, y = 166;
            if (in_circle(lx, ly, x, y, 15)) px = dk;
            if (in_circle(lx, ly, x, y, 13)) px = cr;
            if (in_circle(lx, ly, x, y + 4, 5)) px = rosa;
            for (int j = -1; j <= 1; j++)
                if (in_circle(lx, ly, x + j * 7, y - 6 + (j ? 2 : -1), 3))
                    px = rosa;
        }
    } else if (k == JQ_PED_DODOI) { /* gotinha */
        int x = 80, y = 106 + (int)(t * 6) % 4;
        if (in_circle(lx, ly, x, y, 5)
            || (ly < y && ly > y - 9 && abs(lx - x) <= (ly - (y - 9)) / 2))
            px = rgb565(130, 200, 245);
        if (in_circle(lx, ly, x - 1, y - 1, 1)) px = cr;
    } else if (k == JQ_PED_TEDIO) { /* a bola que ele trouxe */
        int cx = 57, cy = 172 - (int)(3 * fabsf(sinf(t * 6)));
        if (in_circle(lx, ly, cx, cy, 14)) px = dk;
        if (in_circle(lx, ly, cx, cy, 12)) {
            px = rgb565(232, 72, 72);
            if (abs(ly - cy) <= 2) px = cr;
        }
        if (in_circle(lx, ly, cx - 4, cy - 5, 3)) px = cr;
    }
    return px;
}
/* a carinha de cada pedido */
static void ped_face(jq_face_t *to) {
    jq_pedido_t k = ped_na_tela();
    if (!k && !(s_sem_choro && (s_page == PAGE_HOME || s_page == PAGE_AOD)))
        return;
    float t = s_t - s_ped_t0;
    int olha = ((int)(t / 0.8f)) & 1;
    *to = jq_face_target(JQF_NEUTRO);
    if (!k) k = JQ_PED_DODOI; /* carente sem balao: abatido, sem choro */
    if (k == JQ_PED_FOME) {
        to->mouth = 0.35f;
        if (olha) { to->gaze_x = -1.0f; to->gaze_y = 0.9f; }
    } else if (k == JQ_PED_SONO) { /* bocejo grande, olhinho fechando */
        float u = fmodf(t, 2.4f);
        to->mouth = u < 1.4f ? 1.0f : 0.1f;
        to->open = u < 1.4f ? 0.0f : 0.4f;
        to->happy = 0.0f; to->brow = 0.3f;
    } else if (k == JQ_PED_SUJEIRA) {
        to->open = 0.5f; to->curve = -0.1f; to->mouth = 0.2f;
        to->gaze_y = -0.8f; to->gaze_x = sinf(t * 5);
    } else if (k == JQ_PED_CARINHO) {
        to->mouth = 0.4f; to->curve = 0.8f; to->blush = 1.0f; to->open = 1.0f;
    } else if (k == JQ_PED_DODOI) {
        to->open = 0.45f; to->brow = 0.6f; to->curve = -0.25f;
        to->mouth = 0.05f; to->gaze_y = 0.5f;
    } else {
        to->mouth = 0.25f; to->open = 0.9f;
        if (!olha) { to->gaze_x = -1.0f; to->gaze_y = 1.0f; }
    }
}

static void face_update(uint32_t dt_ms) {
    static const jq_mood_face_t MOOD[D_COUNT] = {
        JQF_NEUTRO, JQF_FELIZ, JQF_NEUTRO, JQF_OUVINDO, JQF_NEUTRO, JQF_NEUTRO, JQF_NEUTRO,
        JQF_NEUTRO, JQF_BRAVO, JQF_SARCASTICO, JQF_TRISTE, JQF_SONO, JQF_FOME };
    jq_face_t to = jq_face_target(MOOD[s_dog]);
    int conversa = (s_page == PAGE_ESCUTA || s_page == PAGE_RESPONDENDO)
                && s_act != JQ_ACT_NONE;
    if (conversa) to = jq_face_for_activity(s_act);
    if (s_page == PAGE_CARREGANDO) /* mais ativo conforme carrega */
        to = jq_face_for_charge(s_battery_pct);
    if (s_dog >= D_FALA0 && s_dog <= D_FALA3) {
        static const float OPEN[4] = { 0.0f, 0.4f, 1.0f, 0.6f };
        to.mouth = OPEN[s_dog - D_FALA0];
        s_face.mouth = to.mouth; /* boca acompanha a fala sem atraso */
    }
    /* Cuidar: carente vira carinha de dodoi, sem choro */
    if (s_page == PAGE_CUIDAR && s_dog == D_CHORO) {
        to = jq_face_target(JQF_NEUTRO);
        to.open = 0.55f; to.brow = 0.5f; to.curve = -0.2f; to.blush = 0.4f;
    }
    ped_face(&to);
    static int ready;
    if (!ready) { s_face = to; ready = 1; }
    jq_face_step(&s_face, &to, dt_ms ? dt_ms : 33);
    if (conversa && s_act == JQ_ACT_FALANDO
        && !(s_dog >= D_FALA0 && s_dog <= D_FALA3)) {
        /* falando forcado no simulador (sem nivel de voz): envelope
         * simples pra boca nao ficar congelada no screenshot */
        s_face.mouth = 0.25f + 0.65f * fabsf(sinf(s_t * 7.0f));
    }
    if (s_page == PAGE_COMER) { /* efeito de comer no rosto */
        float ph = jq_care_bite_phase(&s_care_scene);
        if (s_care_scene.belly_ms >= 0) { /* dor de barriga */
            s_face.happy = 0.0f; s_face.brow = 1.0f;
            s_face.curve = -1.0f; s_face.mouth = 0.45f;
            s_face.blush = 0.0f;
        } else if (s_care_scene.refuse_ms >= 0) {
            /* recusa/charme: vira a cara, olho de birra */
            s_face.happy = 0.0f; s_face.open = 0.45f;
            s_face.brow = -0.8f; s_face.curve = -0.8f;
            s_face.mouth = 0.0f; s_face.gaze_x = 1.0f;
            s_face.gaze_y = s_care_scene.angry_charme ? -1.0f : 0.0f;
            s_face.blush = s_care_scene.angry_charme ? 1.0f : 0.2f;
        } else if (s_care_scene.drag_slot >= 0) {
            /* olhos seguem a comida arrastada */
            float gx = (s_care_scene.drag_x - JQ_COMER_MOUTH_X) / 55.0f;
            float gy = (s_care_scene.drag_y - JQ_COMER_MOUTH_Y) / 55.0f;
            s_face.gaze_x = gx < -1.0f ? -1.0f : gx > 1.0f ? 1.0f : gx;
            s_face.gaze_y = gy < -1.0f ? -1.0f : gy > 1.0f ? 1.0f : gy;
            s_face.open = 1.0f; s_face.happy = 0.0f;
            s_face.mouth = 0.35f;
        }
        if (ph >= 0.0f) {
            /* boca abre na descida, mastiga nhac-nhac na volta */
            s_face.mouth = ph < 0.35f ? 0.35f + 1.8f * ph
                : 0.30f + 0.55f * fabsf(sinf((ph - 0.35f) * 22.0f));
            if (s_face.mouth > 1.0f) s_face.mouth = 1.0f;
            s_face.happy = ph > 0.3f ? 1.0f : s_face.happy;
            s_face.blush = 1.0f;
            s_face.curve = 1.0f;
        } else if (s_care_scene.done) {
            s_face.happy = 1.0f; s_face.blush = 1.0f;
        }
    }
    if (s_page == PAGE_DORMIR) { /* rosto da cena Dormir */
        if (s_care_scene.wake_ms >= 0) { /* acordou puto */
            s_face.open = 0.85f; s_face.happy = 0.0f;
            s_face.brow = -1.0f; s_face.curve = -1.0f;
            s_face.mouth = 0.5f; s_face.blush = 0.2f;
        } else if (s_care_scene.grumble_ms >= 0) { /* resmungo */
            s_face.open = 0.12f; s_face.happy = 0.0f;
            s_face.brow = -0.9f; s_face.curve = -0.6f;
            s_face.mouth = 0.25f;
        } else if (jq_dormir_sleeping(&s_care_scene)) {
            s_face.open = 0.0f; s_face.happy = 0.0f;
            s_face.brow = 0.0f; s_face.curve = 0.2f;
            s_face.mouth = 0.15f; s_face.blush = 0.8f;
        } else { /* acordado na cama: sonolento, boceja se cansado */
            s_face.open = 0.38f; s_face.happy = 0.0f;
            s_face.brow = 0.2f; s_face.curve = 0.0f;
            s_face.mouth = 0.1f;
            if (jq_dormir_too_tired(s_jq.needs.energy)) {
                float y = s_care_scene.yawn_ms / 3600.0f;
                float open = y < 0.25f ? 0.0f
                    : y < 0.55f ? (y - 0.25f) / 0.30f
                    : y < 0.75f ? 1.0f - (y - 0.55f) / 0.20f : 0.0f;
                if (open > 0.0f) {
                    s_face.mouth = open;
                    s_face.open = 0.38f - 0.26f * open;
                }
            }
        }
    }
    if (s_page == PAGE_BANHO) { /* rosto da cena Banho */
        if (s_care_scene.banho_refuse_ms >= 0) { /* DE NOVO? */
            s_face.open = 0.5f; s_face.happy = 0.0f;
            s_face.brow = -1.0f; s_face.curve = -1.0f;
            s_face.mouth = 0.3f; s_face.gaze_x = 1.0f;
            s_face.blush = 0.2f;
        } else if (s_care_scene.banho_flee_ms >= 0) { /* fugindo */
            s_face.open = 0.9f; s_face.happy = 0.0f;
            s_face.brow = -0.6f; s_face.curve = -0.6f;
            s_face.mouth = 0.45f; s_face.gaze_x = -1.0f;
        } else if (s_care_scene.banho_stage == JQ_BANHO_SACUDIR
                   || s_care_scene.banho_stage == JQ_BANHO_PRONTO
                   || s_care_scene.banho_cold) {
            s_face.open = 0.85f; s_face.happy = 1.0f;
            s_face.blush = 1.0f; s_face.curve = 1.0f;
            s_face.mouth = 0.55f;
        } else if (jq_banho_dirty(s_jq.needs.hygiene)) {
            s_face.open = 0.42f; s_face.happy = 0.0f;
            s_face.brow = 0.5f; s_face.curve = -0.7f;
            s_face.mouth = 0.08f;
        } else { /* tomando banho, contente */
            s_face.open = 0.8f; s_face.happy = 0.7f;
            s_face.blush = 0.8f; s_face.curve = 0.7f;
            s_face.mouth = 0.3f;
        }
    }
    if (s_page == PAGE_ESTUDAR) { /* rosto da cena Estudar */
        if (s_estudar.open_mode == JQ_ESTUDAR_ABRE_CANSADO) {
            s_face.open = 0.0f; s_face.happy = 0.0f;
            s_face.curve = 0.2f; s_face.mouth = 0.15f;
            s_face.blush = 0.8f;
        } else if (s_estudar.open_mode == JQ_ESTUDAR_ABRE_CHEIA) {
            s_face.open = 0.35f; s_face.happy = 0.0f;
            s_face.brow = 0.4f; s_face.curve = -0.4f;
            s_face.mouth = 0.1f;
        } else if (s_estudar.hit_ms >= 0
                   || s_estudar.open_mode == JQ_ESTUDAR_ABRE_SELO) {
            s_face.open = 0.85f; s_face.happy = 1.0f;
            s_face.blush = 1.0f; s_face.curve = 1.0f;
            s_face.mouth = 0.55f; s_face.gaze_y = 0.0f;
        } else if (s_estudar.wrong_ms >= 0) {
            s_face.open = 0.9f; s_face.happy = 0.0f;
            s_face.brow = 0.5f; s_face.curve = -0.5f;
            s_face.mouth = 0.2f; s_face.gaze_x = 0.6f;
        } else { /* pensando: olhar pra lousa */
            s_face.open = 0.75f; s_face.happy = 0.0f;
            s_face.curve = 0.1f; s_face.mouth = 0.12f;
            s_face.gaze_y = -0.8f;
        }
    }
    if (s_page == PAGE_SAUDE) { /* rosto da cena Saude */
        if (s_saude.mode == JQ_SAUDE_GLUP
            || s_saude.mode == JQ_SAUDE_CURADO
            || s_saude.mode == JQ_SAUDE_SELO
            || s_saude.mode == JQ_SAUDE_CONSOLO) {
            /* na cena, cara feliz depois do remedio (fora dela a
             * sarcasica do nucleo fica como esta) */
            s_face.open = 0.85f; s_face.happy = 1.0f;
            s_face.blush = 1.0f; s_face.curve = 1.0f;
            s_face.mouth = 0.55f;
        } else if (s_saude.mode == JQ_SAUDE_PIC) {
            s_face.open = 0.0f; s_face.happy = 0.0f;
            s_face.curve = 0.2f; s_face.mouth = 0.3f;
            s_face.blush = 0.9f;
        } else if (s_saude.mode == JQ_SAUDE_RECUSA
                   || s_saude.mode == JQ_SAUDE_INSISTIU) {
            s_face.open = 0.5f; s_face.happy = 0.0f;
            s_face.brow = -1.0f; s_face.curve = -1.0f;
            s_face.mouth = 0.3f; s_face.gaze_x = 1.0f;
        } else if (jq_saude_medinho(&s_saude)) {
            s_face.open = 0.95f; s_face.happy = 0.0f;
            s_face.brow = 0.7f; s_face.curve = -0.5f;
            s_face.mouth = 0.35f; s_face.gaze_x = 0.8f;
        } else if (s_saude.sv.illness != JQ_ILL_NONE) {
            s_face.open = 0.42f; s_face.happy = 0.0f;
            s_face.brow = 0.5f; s_face.curve = -0.7f;
            s_face.mouth = 0.08f; s_face.blush = 0.7f;
        } else if (s_saude.drag_tool >= 0) {
            s_face.open = 0.8f; s_face.happy = 0.4f;
            s_face.curve = 0.4f; s_face.mouth = 0.35f;
            s_face.gaze_x = (s_saude.drag_x - 116) / 90.0f;
            s_face.gaze_y = (s_saude.drag_y - 124) / 90.0f;
        } else {
            s_face.open = 0.8f; s_face.happy = 0.7f;
            s_face.blush = 0.8f; s_face.curve = 0.7f;
            s_face.mouth = 0.3f;
        }
    }
    if (s_page == PAGE_BRINCAR) { /* rosto da cena Brincar */
        int m = s_brincar.mode;
        if (m == JQ_BRINCAR_CANSADO) {
            s_face.open = 0.0f; s_face.happy = 0.0f;
            s_face.curve = 0.2f; s_face.mouth = 0.2f;
            s_face.blush = 0.8f;
        } else if (m == JQ_BRINCAR_CABO) { /* esforco puxando */
            s_face.open = 0.55f; s_face.happy = 0.0f;
            s_face.brow = -0.7f; s_face.curve = -0.3f;
            s_face.mouth = 0.45f; s_face.blush = 0.9f;
        } else if (m == JQ_BRINCAR_ENTREGOU || m == JQ_BRINCAR_CABO_FIM
                   || m == JQ_BRINCAR_FESTA
                   || m == JQ_BRINCAR_FRUTA_FIM) {
            s_face.open = 0.85f; s_face.happy = 1.0f;
            s_face.blush = 1.0f; s_face.curve = 1.0f;
            s_face.mouth = 0.6f;
        } else if (m == JQ_BRINCAR_FRUTA_JOGO) {
            s_face.open = 0.9f; s_face.happy = 0.4f;
            s_face.curve = 0.4f; s_face.mouth = 0.35f;
            s_face.gaze_x = (s_brincar.catch_game.x - 116) / 90.0f;
            s_face.gaze_y = -0.6f;
        } else { /* esperando/correndo/voltando: atento e feliz */
            s_face.open = 0.9f; s_face.happy = 0.7f;
            s_face.blush = 0.9f; s_face.curve = 0.8f;
            s_face.mouth = 0.4f;
            if (s_brincar.drag_ball) {
                s_face.gaze_x = (s_brincar.drag_x - 116) / 90.0f;
                s_face.gaze_y = (s_brincar.drag_y - 120) / 90.0f;
            }
        }
    }
    if (s_page == PAGE_CUIDAR && !s_jq.sleeping
        && jq_dormir_too_tired(s_jq.needs.energy)) { /* bocejo */
        float y = fmodf(s_t, 3.6f) / 3.6f;
        float open = y < 0.25f ? 0.0f
            : y < 0.55f ? (y - 0.25f) / 0.30f
            : y < 0.75f ? 1.0f - (y - 0.55f) / 0.20f : 0.0f;
        if (open > 0.0f) {
            s_face.mouth = open;
            s_face.open = 0.4f - 0.28f * open;
        }
    }
    float ph = fmodf(s_t, 3.7f); /* piscada: fecha e abre em 0,2 s */
    s_blink = ph < 0.1f ? ph * 10.0f : ph < 0.2f ? (0.2f - ph) * 10.0f : 0.0f;
}

/* Fidgets brancos sobre AMOLED (Claude, 30/12/2026): lista de formas
 * montada 1x por frame aqui; o desenho so le. Indice -1 = nao e fidget. */
static jq_fgd_t s_fgd;
static int fg_page_index(void) {
    switch (s_page) {
    case PAGE_BOLHA: return 0;     case PAGE_APERTAR: return 1;
    case PAGE_SPINNER: return 2;   case PAGE_VIOLAO: return 3;
    case PAGE_CATRACA: return 4;   case PAGE_BOLINHA: return 5;
    case PAGE_LABIRINTO: return 6; case PAGE_ZIPER: return 7;
    case PAGE_NEWTON: return 8;    case PAGE_BOLHAS: return 9;
    case PAGE_DINO: return 10;     default: return -1;
    }
}


/* ---------- acelerometro (QMI8658, 0x6B, no I2C da placa) ----------
 * O SDK so o liga na 1.75C; aqui lemos direto, e so nas telas que usam.
 * Init igual ao driver provado do SDK (qmi8658_motion.c): WHO_AM_I=5,
 * +/-2 g, low-power 21 Hz. Ao sair das telas o sensor desliga, e
 * tambem quando o SDK dorme com Bolinha/Labirinto abertos: o render
 * para no escuro, entao o desligamento vem do hook
 * juquinha_on_sdk_sleep (patch JUQUINHA_SLEEP_HOOK no muse_state.c,
 * auditoria 30/12/2026). Leitura no ritmo do sensor (21 Hz). */
static jq_imu_t s_imu;
static uint32_t s_imu_last_ms;
#ifdef ESP_PLATFORM
extern i2c_master_bus_handle_t bsp_i2c_get_handle(void);
static i2c_master_dev_handle_t s_imu_dev;
static int s_imu_falhas;
static volatile int s_imu_ligado; /* hook de sono roda noutra task */
static int imu_read(int *x, int *y, int *z) {
    if (s_imu_falhas > 20) return 0; /* sem sensor: desiste, o dedo vale */
    if (!s_imu_dev) {
        const i2c_device_config_t cfg = { .dev_addr_length = I2C_ADDR_BIT_LEN_7,
                                          .device_address = 0x6b, .scl_speed_hz = 400000 };
        if (i2c_master_bus_add_device(bsp_i2c_get_handle(), &cfg, &s_imu_dev) != ESP_OK) {
            s_imu_falhas++;
            return 0;
        }
        uint8_t reg = 0x00, id = 0;
        if (i2c_master_transmit_receive(s_imu_dev, &reg, 1, &id, 1, 20) != ESP_OK
            || id != 5) { s_imu_falhas = 21; return 0; } /* nao e QMI8658 */
        static const uint8_t INI[3][2] = { {0x02, 0x40}, {0x03, 0x0d}, {0x08, 0x21} };
        for (int i = 0; i < 3; i++) i2c_master_transmit(s_imu_dev, INI[i], 2, 20);
        s_imu_ligado = 1;
    } else if (!s_imu_ligado) {
        static const uint8_t ON[2] = {0x08, 0x21};
        if (i2c_master_transmit(s_imu_dev, ON, 2, 20) != ESP_OK) { s_imu_falhas++; return 0; }
        s_imu_ligado = 1;
    }
    uint8_t reg = 0x35, d[6];
    if (i2c_master_transmit_receive(s_imu_dev, &reg, 1, d, 6, 20) != ESP_OK) { s_imu_falhas++; return 0; }
    s_imu_falhas = 0;
    int16_t v[3];
    for (int i = 0; i < 3; i++) v[i] = (int16_t)(d[2 * i] | (d[2 * i + 1] << 8));
    *x = v[0] * 1000 / 16384; *y = v[1] * 1000 / 16384; *z = v[2] * 1000 / 16384;
    return *x || *y || *z;
}
static void imu_off(void) {
    if (s_imu_dev && s_imu_ligado) {
        static const uint8_t OFF[2] = {0x08, 0x00};
        /* So marca desligado se o I2C confirmar: falhou, o proximo
         * imu_tick fora das telas (ou o proximo sono) tenta de novo,
         * em vez de achar que desligou pra sempre. */
        if (i2c_master_transmit(s_imu_dev, OFF, 2, 20) == ESP_OK)
            s_imu_ligado = 0;
    }
}
#else
static int imu_read(int *x, int *y, int *z) { /* simulador: JQ_SIM_IMU="x,y,z" em mg */
    const char *e = getenv("JQ_SIM_IMU");
    return e && sscanf(e, "%d,%d,%d", x, y, z) == 3;
}
static void imu_off(void) {}
#endif

/* SDK dormiu (auto-sleep, PWR, gesto nosso): desliga o sensor no
 * escuro, sem esperar o render voltar. Chamado pelo patch
 * JUQUINHA_SLEEP_HOOK em muse_state_set_asleep(true). */
void juquinha_on_sdk_sleep(void) {
    s_imu.pronto = 0;
    s_imu_last_ms = 0;
    imu_off();
}

static void imu_tick(void) {
    if (s_page != PAGE_BOLINHA && s_page != PAGE_LABIRINTO) {
        s_imu.pronto = 0;
        s_imu_last_ms = 0; /* voltar le na hora */
        imu_off(); /* sensor so gasta nas telas que usam */
        return;
    }
    if (!jq_imu_due(s_imu_last_ms, fg_now_ms())) return; /* 21 Hz */
    s_imu_last_ms = fg_now_ms();
    int x, y, z;
    if (!imu_read(&x, &y, &z)) return;
    jq_imu_feed(&s_imu, x, y, z);
    if (s_page == PAGE_BOLINHA && !s_fg.ball.grabbing && !s_fg.ball.dragging) {
        jq_ball_set_tilt(&s_fg, s_imu.gx * 520.0f, s_imu.gy * 520.0f);
        if (s_imu.shake_x != 0 || s_imu.shake_y != 0)
            jq_ball_shake(&s_fg, s_imu.shake_x * 260.0f, s_imu.shake_y * 260.0f);
    } else if (s_page == PAGE_LABIRINTO && !s_fg.maze.dragging) {
        jq_maze_set_tilt(&s_fg, s_imu.gx * 460.0f, s_imu.gy * 460.0f);
    }
    if (s_imu.moveu) { /* inclinar tambem e usar: segura nosso sono
                        * economico, o timeout do fidget e o idle do
                        * SDK (keep_lit nunca acorda tela apagada) */
        s_fg.last_touch_ms = fg_now_ms();
        s_last_interact = s_t;
#ifdef ESP_PLATFORM
        muse_input_keep_lit("imu");
#endif
    }
}

/* ---------- sono de verdade (auditoria 30/12/2026) ----------
 * SONO/AOD nossos pedem muse_state_set_asleep(true): painel apaga,
 * render pausa, CPU pode light-sleep. Sem isso, com tempo de tela
 * "nunca", o desenho preto ficava com painel alimentado pra sempre.
 * O corte de energia em SONO na bateria ganha timer proprio, porque
 * no escuro o render (e o jq_cfg_sleep_decide) nao roda. No
 * simulador nao pede: o desenho do SONO/AOD continua pra screenshot. */
#ifdef ESP_PLATFORM
static esp_timer_handle_t s_poweroff_timer;
static void poweroff_cb(void *arg) {
    (void)arg;
    if (s_page != PAGE_SONO || !muse_state_asleep() || s_poweroff_sent)
        return;
    if (muse_state_on_battery_real()) {
        s_poweroff_sent = 1;
        muse_input_request_power_off();
    } else if (s_poweroff_timer) {
        /* plugou no meio: confere de novo em 60 s (desplugar volta) */
        esp_timer_start_once(s_poweroff_timer, 60u * 1000000u);
    }
}
#endif
static void sleep_request_tick(int conversa) {
#ifdef ESP_PLATFORM
    if (s_page != PAGE_SONO && s_poweroff_timer)
        esp_timer_stop(s_poweroff_timer);
    if (!jq_sleep_request(s_page, conversa, muse_state_asleep()))
        return;
    muse_state_set_asleep(true); /* veto do SDK (mic vivo) pode recusar;
                                  * o proximo frame pede de novo */
    if (s_page == PAGE_SONO && s_on_battery && !s_poweroff_sent) {
        if (!s_poweroff_timer) {
            const esp_timer_create_args_t args = {
                .callback = poweroff_cb, .name = "jq_poweroff" };
            if (esp_timer_create(&args, &s_poweroff_timer) != ESP_OK)
                s_poweroff_timer = NULL;
        }
        if (s_poweroff_timer && !esp_timer_is_active(s_poweroff_timer)) {
            float falta = jq_cfg_poweroff_after_s(s_cfg_sleep_s)
                        - (s_t - s_last_interact);
            if (falta < 1.0f) falta = 1.0f;
            esp_timer_start_once(s_poweroff_timer,
                                 (uint64_t)(falta * 1000000.0f));
        }
    }
#else
    (void)conversa;
#endif
}

void muse_pixel_render(const muse_pose_t *p) {
    ensure_init();
    cfg_refresh(); /* estado real das Configs (SDK) p/ desenho/sono */
    s_t = p->t;
    uint32_t dt_ms = (uint32_t)((p->t - s_last_t) * 1000.0f);
    if (dt_ms > 1000) dt_ms = 1000;
    s_last_t = p->t;
    if (s_boot_pending) { /* toque leve no BOOT apaga/acorda */
        jq_boot_action_t a = (jq_boot_action_t)s_boot_pending;
        s_boot_pending = JQ_BOOT_NONE;
        int conversa = p->mode == MUSE_MODE_LISTENING
                    || p->mode == MUSE_MODE_THINKING
                    || p->mode == MUSE_MODE_SPEAKING;
        if (!conversa && a == JQ_BOOT_SLEEP
            && jq_boot_page_calm(s_page)) {
            s_popup_until = -1.0f;
            s_last_interact = s_t; /* corte de energia conta daqui */
            goto_page(PAGE_SONO);
        } else if (!conversa && a == JQ_BOOT_WAKE) {
            s_last_interact = s_t;
            goto_page(PAGE_HOME);
        }
    }
    read_clock(); read_date(); pick_env();
    s_wet = jq_sky_step_wet(s_wet, s_raining, dt_ms);
    s_jq.hour = s_hour;
    if (p->mode != s_last_mode) {
        jq_activity_t act_new = p->mode == MUSE_MODE_LISTENING ? JQ_ACT_OUVINDO
                              : p->mode == MUSE_MODE_THINKING ? JQ_ACT_PENSANDO
                              : p->mode == MUSE_MODE_SPEAKING ? JQ_ACT_FALANDO
                              : p->mode == MUSE_MODE_ERROR ? JQ_ACT_ERRO
                              : JQ_ACT_NONE;
        int was_hushed = s_hushed;
        s_hushed = jq_hush_next(s_hushed, act_new);
        if (was_hushed && s_hushed
            && (p->mode == MUSE_MODE_SPEAKING || p->mode == MUSE_MODE_THINKING
                || p->mode == MUSE_MODE_IDLE)) {
            /* resposta calada: fica na Home, sem reabrir balao/popup */
            if (s_page == PAGE_RESPONDENDO) goto_page(PAGE_HOME);
            s_reply_until = 0;
        } else if (p->mode == MUSE_MODE_LISTENING) {
            jq_event(&s_jq, JQ_EV_WAKE_WORD, 0); goto_page(PAGE_ESCUTA);
        } else if (p->mode == MUSE_MODE_SPEAKING) {
            jq_event(&s_jq, JQ_EV_REPLY_START, 0); goto_page(PAGE_RESPONDENDO);
        } else if (p->mode == MUSE_MODE_THINKING) {
            goto_page(PAGE_RESPONDENDO);
        } else if (p->mode == MUSE_MODE_OFF) {
            goto_page(PAGE_AOD); /* botao/sleep aciona o AOD com transicao */
        } else if (s_last_mode == MUSE_MODE_OFF) {
            goto_page(PAGE_HOME);
        } else if (s_last_mode == MUSE_MODE_SPEAKING || s_last_mode == MUSE_MODE_THINKING) {
            jq_event(&s_jq, JQ_EV_REPLY_END, 0);
            goto_page(PAGE_RESPONDENDO); /* segura o balao enquanto da pra ler */
            s_reply_until = s_t + 4.0f + 3.5f * jq_caption_pages(&s_cap);
        } else if (s_last_mode == MUSE_MODE_LISTENING) {
            jq_event(&s_jq, JQ_EV_REPLY_END, 0); goto_page(PAGE_HOME);
        } else if (p->mode == MUSE_MODE_ERROR) {
            jq_event(&s_jq, JQ_EV_SCOLD, 0);
        }
        s_last_mode = p->mode;
    }
    if (s_reply_until > 0 && s_t > s_reply_until) {
        s_reply_until = 0;
        if (s_page == PAGE_RESPONDENDO && p->mode == MUSE_MODE_IDLE) goto_page(PAGE_HOME);
    }
    if (p->happy > 0.5f) jq_event(&s_jq, JQ_EV_PET, 0);
    jq_event(&s_jq, JQ_EV_TICK, dt_ms);
    jq_fidgets_tick(&s_fg, fg_now_ms(), dt_ms);
    { /* som ASMR dos fidgets: evento -> PCM sintetizado (clique seco).
       * Saida via hook fraco: placa liga no muse_audio_write,
       * simulador pode gravar/tocar; sem hook, sintese pronta. */
        int ev = jq_fidgets_drain_events(&s_fg);
        /* os fidgets seguem simulando em segundo plano (Newton, bolinha):
         * som e vibracao so quando um deles esta na tela */
        if (s_page < PAGE_BOLHA || s_page > PAGE_DINO || s_page == PAGE_MENU) ev = 0;
        static uint32_t last_buzz;
        int buzz = jq_haptic_ms(ev);
        if (buzz && fg_now_ms() - last_buzz > (uint32_t)buzz + 25) {
            last_buzz = fg_now_ms();
            if (s_cfg_haptics) juquinha_vibrate(buzz);
        }
        if (ev) {
            static int16_t snd_buf[14400]; /* 900 ms a 16 kHz (nota) */
            float strength = 0.8f;
            if (ev & JQ_FG_BOUNCE) strength = 0.3f + 0.7f * s_fg.ball.last_impact;
            if (ev & JQ_FG_TEC) strength = 0.85f;
            float freq = s_fg.guitar.last_note >= 0
                       ? jq_string_freq_hz[s_fg.guitar.last_note] : 0.0f;
            int n = jq_fidget_sound_from_events(ev, strength, freq,
                                                16000, snd_buf, 14400);
            if (n > 0 && s_cfg_sons)
                juquinha_fidget_sound_pcm(snd_buf, n, 16000);
        }
    }
    if (s_page >= PAGE_BOLHA && s_page <= PAGE_DINO
        && s_cfg_sleep_s > 0
        && fg_now_ms() - s_fg.last_touch_ms
               > (uint32_t)s_cfg_sleep_s * 1000u)
        goto_page(PAGE_AOD); /* tempo de tela do usuario manda; nunca
                                = fidget nao cai sozinho */
    /* cartel de atividade: estado generico do SDK + cronometro do
     * proprio SDK (mode_t zera ao trocar de estado) */
    if (!s_act_forced) {
        s_act = p->mode == MUSE_MODE_LISTENING ? JQ_ACT_OUVINDO
              : p->mode == MUSE_MODE_THINKING ? JQ_ACT_PENSANDO
              : p->mode == MUSE_MODE_SPEAKING ? JQ_ACT_FALANDO
              : p->mode == MUSE_MODE_ERROR ? JQ_ACT_ERRO : JQ_ACT_NONE;
        s_act_secs = p->mode_t;
    }
    /* dica "TOQUE PRA CALAR": conta o turno inteiro (pensando e
     * falando juntos, sem reaparecer na troca); fora de resposta
     * zera, entao o proximo turno mostra a dica de novo. No
     * simulador forcado, s_act_secs e o tempo ja decorrido. */
    if (s_act == JQ_ACT_FALANDO || s_act == JQ_ACT_PENSANDO) {
        if (!s_hush_turn_active) {
            s_hush_turn_active = 1;
            s_hush_turn_start = s_t - (s_act_forced ? s_act_secs
                                                    : p->mode_t);
        }
    } else {
        s_hush_turn_active = 0;
    }
    /* bateria real do SDK (placa); JQ_SIM_BATTERY manda no simulador */
    if (!getenv("JQ_SIM_BATTERY") && !s_charge_forced) {
        muse_power_t pw = muse_state_power();
        s_battery_pct = pw.battery_pct;
        s_charging = pw.charging;
        s_usb = pw.usb;
        s_charge_done = pw.charge_done;
        s_on_battery = muse_state_on_battery_real();
    } else if (!s_charge_forced) {
        s_on_battery = 1;
    }
    /* tela de carregamento: plugou entra sem interromper conversa/
     * fidget/jogo/cena (espera tela calma), toque dispensa ate
     * replugar, desplugou sai, 100% no cabo fica (jq_charge_decide) */
    {
        int conversa_c = p->mode == MUSE_MODE_LISTENING
                      || p->mode == MUSE_MODE_THINKING
                      || p->mode == MUSE_MODE_SPEAKING;
        int plugged = s_charging || s_usb;
        if (!plugged) s_charge_dismissed = 0;
        int calma = s_page == PAGE_HOME || s_page == PAGE_AGENDA
                 || s_page == PAGE_LUZES || s_page == PAGE_CLIMA
                 || s_page == PAGE_CUIDAR || s_page == PAGE_MENU
                 || s_page == PAGE_NAVEGACAO || s_page == PAGE_CONFIGS
                 || s_page == PAGE_WIFI
                 || s_page == PAGE_SONO || s_page == PAGE_AOD;
        jq_charge_action_t ca = jq_charge_decide(
            s_charging || s_charge_done, plugged,
            s_page == PAGE_CARREGANDO, s_charge_dismissed, calma,
            conversa_c || s_popup_until > s_t);
        if (ca == JQ_CHARGE_ENTER) goto_page(PAGE_CARREGANDO);
        else if (ca == JQ_CHARGE_EXIT) goto_page(PAGE_HOME);
    }
    /* sono economico reconciliado com as Configs: o tempo de tela do
     * usuario manda no automatico (padrao 30 s; nunca = nao dorme
     * sozinho), fora de conversa/fidget/jogo/cena; carregado com
     * "dormir quando carregado" desligado segura a tela; ja em SONO
     * na bateria, corte de energia em max(150 s, timeout + 120 s)
     * mesmo com "nunca" (gesto explicito). SONO/AOD pedem o sono de
     * verdade ao SDK logo abaixo (sleep_request_tick). */
    {
        int conversa = p->mode == MUSE_MODE_LISTENING
                    || p->mode == MUSE_MODE_THINKING
                    || p->mode == MUSE_MODE_SPEAKING;
        if (conversa) s_last_interact = s_t;
        int elegivel = s_page == PAGE_HOME || s_page == PAGE_AGENDA
                    || s_page == PAGE_LUZES || s_page == PAGE_CLIMA
                    || s_page == PAGE_CUIDAR || s_page == PAGE_MENU
                    || s_page == PAGE_NAVEGACAO || s_page == PAGE_CONFIGS
                    || s_page == PAGE_WIFI;
        int busy = conversa || (!elegivel && s_page != PAGE_SONO)
                || s_popup_until > s_t || s_cfg_dragging;
        int hold_on = jq_cfg_hold_on(s_cfg_sleep_charged, s_usb,
                                     s_charge_done, s_battery_pct);
        jq_cfg_sleep_action_t act = jq_cfg_sleep_decide(
            s_t - s_last_interact, busy, s_page == PAGE_SONO,
            s_on_battery, s_cfg_sleep_s, hold_on);
        if (act == JQ_CFG_SLEEP_ENTER) goto_page(PAGE_SONO);
        else if (act == JQ_CFG_SLEEP_POWEROFF && !s_poweroff_sent) {
            s_poweroff_sent = 1;
#ifdef ESP_PLATFORM
            muse_input_request_power_off(); /* corte so na placa */
#endif
        }
        if (s_page != PAGE_SONO) s_poweroff_sent = 0;
        sleep_request_tick(conversa);
    }
    s_bob = ((int)(p->t / 0.9f) % 2) ? 1 : 0;
    if (s_page == PAGE_CARREGANDO) {
        /* orelha acompanha a energia: caida -> neutra -> em pe */
        s_dog = s_battery_pct < 40 ? D_SONO
              : s_battery_pct < 85 ? D_NEUTRO : D_OUVINDO;
    } else if (s_page == PAGE_SONO) {
        s_dog = D_SONO;
    } else if (s_page == PAGE_AOD) {
        s_dog = (s_hour >= 22 || s_hour < 6 || s_jq.emotion == JQ_EMO_SLEEPY)
              ? D_SONO : dog_for_emotion(s_jq.emotion);
        if (s_dog == D_NEUTRO && ((int)(p->t * 2) % 9) == 0) s_dog = D_NEUTRO;
    } else if (p->mode == MUSE_MODE_SPEAKING) {
        float lvl = p->level;
        s_dog = D_FALA0 + (int)jq_lipsync_feed(&s_ls, lvl, dt_ms ? dt_ms : 33);
    } else if (s_page == PAGE_ESCUTA || p->mode == MUSE_MODE_LISTENING) {
        s_dog = D_OUVINDO;
    } else {
        s_dog = dog_for_emotion(s_jq.emotion);
        if (s_env == ENV_NOITE && s_page == PAGE_HOME && s_dog == D_NEUTRO) s_dog = D_SONO;
        if (s_dog == D_NEUTRO && ((int)(p->t * 2) % 9) == 0) s_dog = D_NEUTRO;
        if (s_page == PAGE_HOME && s_env == ENV_DIA && ((int)(p->t * 2) % 14) < 3
            && s_dog == D_NEUTRO) s_dog = D_FELIZ;
        if (s_page == PAGE_BRINCAR)
            s_dog = s_brincar.mode == JQ_BRINCAR_CANSADO ? D_SONO
                  : s_brincar.mode == JQ_BRINCAR_ESPERANDO
                        || s_brincar.mode == JQ_BRINCAR_LANCANDO
                        || s_brincar.mode == JQ_BRINCAR_FRUTA_JOGO
                        ? D_OUVINDO : D_FELIZ;
        if (s_page == PAGE_ESTUDAR)
            s_dog = s_estudar.open_mode == JQ_ESTUDAR_ABRE_CANSADO
                        || s_estudar.open_mode == JQ_ESTUDAR_ABRE_CHEIA
                        ? D_SONO
                  : s_estudar.hit_ms >= 0
                        || s_estudar.open_mode == JQ_ESTUDAR_ABRE_SELO
                        ? D_OUVINDO : D_NEUTRO;
        if (care_scene_is_page(s_page)) /* expressao da cena */
            s_dog = s_page == PAGE_DORMIR
                        ? (s_care_scene.wake_ms >= 0 ? D_PUTO
                           : jq_dormir_sleeping(&s_care_scene)
                                 || s_care_scene.grumble_ms >= 0
                                 || jq_dormir_too_tired(s_jq.needs.energy)
                               ? D_SONO : D_NEUTRO)
                  : s_page == PAGE_SAUDE
                        && (s_saude.mode == JQ_SAUDE_RECUSA
                            || s_saude.mode == JQ_SAUDE_INSISTIU) ? D_PUTO
                  : s_page == PAGE_SAUDE
                        && s_saude.sv.illness != JQ_ILL_NONE
                        && s_saude.mode != JQ_SAUDE_CURADO ? D_SONO
                  : s_page == PAGE_SAUDE && s_saude.drag_tool >= 0
                        ? D_OUVINDO
                  : s_page == PAGE_COMER
                        && (s_care_scene.belly_ms >= 0
                            || s_care_scene.refuse_ms >= 0) ? D_PUTO
                  : s_page == PAGE_COMER && s_care_scene.drag_slot >= 0
                        ? D_OUVINDO /* orelha em pe seguindo a comida */
                  : s_page == PAGE_COMER && !s_care_scene.done ? D_FOME
                  : s_page == PAGE_BANHO
                        && (s_care_scene.banho_refuse_ms >= 0
                            || s_care_scene.banho_flee_ms >= 0) ? D_PUTO
                  : s_page == PAGE_BANHO
                        && s_care_scene.banho_stage == JQ_BANHO_SACUDIR
                        ? D_OUVINDO /* orelhas em pe sacudindo */
                  : s_page == PAGE_BANHO
                        && jq_banho_dirty(s_jq.needs.hygiene)
                        && s_care_scene.banho_stage == JQ_BANHO_ESFREGAR
                        ? D_SONO /* abatido de sujo */
                  : D_FELIZ;
    }
    if ((s_page == PAGE_ESCUTA || s_page == PAGE_RESPONDENDO)
        && s_act != JQ_ACT_NONE) {
        /* corpo acompanha a cara do estado: orelha em pe ouvindo,
         * orelha caida no erro; falando mantem o lip-sync */
        s_dog = s_act == JQ_ACT_OUVINDO ? D_OUVINDO
              : s_act == JQ_ACT_ERRO ? D_PUTO
              : s_act == JQ_ACT_PENSANDO ? D_NEUTRO
              : (s_dog >= D_FALA0 && s_dog <= D_FALA3) ? s_dog : D_FALA2;
    }
    pet_tick(dt_ms);
    if (s_page == PAGE_APERTAR) { /* Apertar com o Juquinha (v10) */
        jq_squeeze_mood_t m = s_fg.squeeze.mood;
        s_dog = m == JQ_SQ_ANGRY ? D_PUTO : m == JQ_SQ_SQUEEZED ? D_SARCASTICO
              : m == JQ_SQ_HAPPY ? D_FELIZ : D_NEUTRO;
    }
    /* Home e tela apagada: precisando de cuidado ele fica abatido, sem
     * choro (bronca continua com a reacao de sempre) */
    s_sem_choro = (s_page == PAGE_HOME || s_page == PAGE_AOD)
        && s_jq.emotion == JQ_EMO_CRYING
        && (s_jq.needs.health < 30 || s_jq.needs.affection < 20);
    if ((s_sem_choro && s_dog == D_CHORO) || ped_na_tela()) s_dog = D_NEUTRO;
    if (s_page != s_ui_page) { s_ui_page = s_page; s_ui_t0 = s_t; } /* entrada */
    face_update(dt_ms);
    imu_tick();
    if (fg_page_index() >= 0) /* quadro dos fidgets; som/motor saem no proximo */
        s_fg.pending_events |= jq_fgd_build(&s_fgd, fg_page_index(), &s_fg,
                                            fg_now_ms(), s_t, dt_ms / 1000.0f);
    frame_prep(); /* hoist: desenho so le daqui (perf 29/12/2026) */
}

/* ---------- overlays desenhados por codigo ---------- */
static int in_circle(int lx, int ly, int cx, int cy, int r) {
    int dx = lx - cx, dy = ly - cy;
    return dx * dx + dy * dy <= r * r;
}
static int in_rrect(int lx, int ly, int x0, int y0, int x1, int y1, int r) {
    if (lx < x0 || lx > x1 || ly < y0 || ly > y1) return 0;
    int cx = lx < x0 + r ? x0 + r : lx > x1 - r ? x1 - r : lx;
    int cy = ly < y0 + r ? y0 + r : ly > y1 - r ? y1 - r : ly;
    return in_circle(lx, ly, cx, cy, r);
}
/* relogio real em pilula no topo (todas as telas menos AOD, que tem o dele) */
static int clock_overlay(int lx, int ly, uint16_t *out) {
    if (!in_rrect(lx, ly, 84, 6, 149, 27, 10)) return 0;
    char buf[6];
    buf[0] = '0' + s_hour / 10; buf[1] = '0' + s_hour % 10; buf[2] = ':';
    buf[3] = '0' + s_min / 10; buf[4] = '0' + s_min % 10; buf[5] = 0;
    *out = text_hit(buf, 116, 9, 3, lx, ly) ? rgb565(255, 244, 214)
                                             : rgb565(46, 34, 30);
    return 1;
}
/* Pilha 8-bit 22x10 centrada em (cx, y) — v11 do parceiro Claude,
 * adaptada ao s_battery_pct que ja lemos do SDK (sem hook novo).
 * Verde normal, vermelho <= 20%, azul carregando; sem leitura, nada. */
static int battery_overlay(int lx, int ly, int cx, int y, uint16_t *out) {
    jq_battery_state_t st = jq_battery_state(s_battery_pct, s_charging);
    if (st == JQ_BATT_NONE) return 0;
    int x = lx - (cx - 11), dy = ly - y;
    if (x < 0 || x > 23 || dy < 0 || dy > 9) return 0;
    if (x > 21 && (dy < 3 || dy > 6)) return 0;
    int borda = x == 0 || x >= 21 || dy == 0 || dy == 9;
    int cheio = x >= 2 && x < 2 + jq_battery_fill_px(s_battery_pct, 18)
             && dy >= 2 && dy <= 7;
    *out = borda ? rgb565(255, 248, 235)
         : cheio ? (st == JQ_BATT_CHARGING ? rgb565(120, 200, 255)
                    : st == JQ_BATT_LOW ? rgb565(236, 76, 70)
                                        : rgb565(96, 200, 96))
                 : rgb565(40, 28, 30);
    return 1;
}
/* A placa chama isto quando a legenda do SDK muda (patch em muse_ui.c). */
void juquinha_set_caption(const char *utf8) {
    if (s_hushed) return; /* legenda atrasada da resposta calada */
    jq_caption_set(&s_cap, utf8 ? utf8 : "");
    s_cap_t = s_t;
    s_last_interact = s_t;
    /* dado destacado na resposta vira popup grande por 6 s */
    if (jq_popup_extract(utf8 ? utf8 : "", &s_popup))
        s_popup_until = s_t + 6.0f;
}


/* Dica do toque pra calar: pilula logo abaixo do balao, so nos
 * primeiros segundos do turno (jq_hush_hint_alpha, com fade no
 * fim). O gesto vale o tempo todo, com ou sem dica na tela. */
static int hush_hint_overlay(int lx, int ly, uint16_t *out, int *alpha) {
    if (s_page != PAGE_RESPONDENDO) return 0;
    *alpha = s_hush_turn_active
           ? jq_hush_hint_alpha(s_act, s_t - s_hush_turn_start) : 0;
    if (!*alpha) return 0;
    if (!in_rrect(lx, ly, 56, 94, 176, 113, 9)) return 0;
    *out = text_hit("TOQUE PRA CALAR", 116, 99, 2, lx, ly)
         ? rgb565(255, 248, 235) : rgb565(46, 34, 30);
    return 1;
}

static int balloon_overlay(int lx, int ly, uint16_t *out) {
    if (s_cap.n == 0 || lx < 28 || lx > 204 || ly < 30 || ly > 90) return 0;
    if ((lx < 31 || lx > 201) && (ly < 33 || ly > 87)) return 0; /* cantos 8-bit */
    int pages = jq_caption_pages(&s_cap);
    int page = (int)((s_t - s_cap_t) / 3.5f);
    if (page >= pages) page = pages - 1;
    if (page < 0) page = 0;
    *out = lx < 30 || lx > 202 || ly < 32 || ly > 88 ? rgb565(74, 42, 34) : rgb565(255, 248, 235);
    for (int r = 0; r < JQ_CAP_ROWS && page * JQ_CAP_ROWS + r < s_cap.n; r++)
        if (text_hit(s_cap.line[page * JQ_CAP_ROWS + r], 116, 35 + 13 * r, 2, lx, ly))
            *out = rgb565(74, 42, 34);
    return 1;
}

static int caption_overlay(int lx, int ly, const char *text, uint16_t *out) {
    if (!in_rrect(lx, ly, 34, 196, 199, 220, 11)) return 0;
    *out = text_hit(text, 116, 203, 2, lx, ly) ? rgb565(74, 48, 32)
                                               : rgb565(255, 248, 235);
    return 1;
}
/* Cartel de atividade (mockup aprovado): pilula escura com borda e
 * pontinho na cor do estado, texto branco "PENSANDO - 14s". */
static int activity_overlay(int lx, int ly, uint16_t *out) {
    if (s_act == JQ_ACT_NONE) return 0;
    if (s_page != PAGE_ESCUTA && s_page != PAGE_RESPONDENDO) return 0;
    if (!in_rrect(lx, ly, 34, 196, 199, 220, 11)) return 0;
    unsigned c = jq_activity_color(s_act);
    uint16_t cor = rgb565((int)(c >> 16) & 255, (int)(c >> 8) & 255, (int)c & 255);
    int borda = !in_rrect(lx, ly, 36, 198, 197, 218, 10);
    char buf[40];
    jq_activity_format(s_act, s_act_secs, buf, sizeof buf);
    if (text_hit(buf, 124, 203, 2, lx, ly)) *out = rgb565(255, 248, 235);
    else if (in_circle(lx, ly, 49, 208, 4)) *out = cor;
    else if (borda) *out = cor;
    else *out = blend565(rgb565(20, 12, 32), cor, 22);
    return 1;
}

/* Sinais da cara por estado: pontinhos animados pensando, selinho
 * "!" no erro. Discretos, do lado da cabeca, sem poluir o balao. */
static int activity_face_overlay(int lx, int ly, uint16_t *out) {
    if (s_page != PAGE_ESCUTA && s_page != PAGE_RESPONDENDO) return 0;
    if (s_act == JQ_ACT_PENSANDO) {
        for (int i = 0; i < 3; i++) {
            int cx = 166 + 15 * i, cy = 108 - 5 * i;
            int r = s_fr.act_dot_r[i];
            if (in_circle(lx, ly, cx, cy, r + 2)) {
                *out = in_circle(lx, ly, cx, cy, r)
                     ? rgb565(180, 92, 255) : rgb565(255, 248, 235);
                return 1;
            }
        }
    } else if (s_act == JQ_ACT_ERRO) {
        if (in_circle(lx, ly, 186, 104, 14)) {
            *out = text_hit("!", 186, 96, 3, lx, ly) ? rgb565(255, 248, 235)
                 : in_circle(lx, ly, 186, 104, 12) ? rgb565(224, 60, 60)
                 : rgb565(255, 248, 235);
            return 1;
        }
    }
    return 0;
}

/* Popup de dado grande (mockup aprovado): cartao com faixa ambar de
 * rotulo, dado gigante e linha de apoio; Juquinha aparece acima. */
static int popup_overlay(int lx, int ly, uint16_t *out) {
    if (s_popup_until <= s_t) return 0;
    if (!in_rrect(lx, ly, 26, 136, 206, 220, 10)) return 0;
    int borda = !in_rrect(lx, ly, 28, 138, 204, 218, 9);
    if (borda) { *out = rgb565(74, 42, 34); return 1; }
    if (ly < 162) { /* faixa do rotulo */
        *out = text_hit(s_popup.label, 116, 141, 3, lx, ly)
             ? rgb565(74, 42, 34) : rgb565(255, 176, 60);
        return 1;
    }
    int vl = (int)strlen(s_popup.value);
    int vscale = vl <= 8 ? 5 : vl <= 11 ? 4 : 3;
    if (text_hit(s_popup.value, 116, 166, vscale, lx, ly)) {
        *out = rgb565(52, 32, 96); return 1;
    }
    if (s_popup.sub[0] && text_hit(s_popup.sub, 116, 200, 2, lx, ly)) {
        *out = rgb565(146, 104, 72); return 1;
    }
    *out = rgb565(255, 248, 235);
    return 1;
}

/* Sono economico (mockup aprovado): preto puro AMOLED, relogio grande
 * ambar, face dormindo, bateria (so com dado real) e aviso curto.
 * Anti burn-in com o mesmo deslocamento do AOD. */
static uint16_t sono_pixel(int lx, int ly) {
    int dx, dy;
    jq_aod_offset((uint32_t)(s_t * 1000.0f), &dx, &dy);
    int cx = 116 + dx / 2;
    char buf[8];
    buf[0] = '0' + s_hour / 10; buf[1] = '0' + s_hour % 10; buf[2] = ':';
    buf[3] = '0' + s_min / 10; buf[4] = '0' + s_min % 10; buf[5] = 0;
    if (text_hit(buf, cx, 14 + dy / 2, 6, lx, ly))
        return rgb565(255, 176, 60);
    /* cabeca dormindo recortada do sprite, maior que a do AOD */
    int face_w = 128, face_h = face_w * 86 / 112;
    int x0 = cx - face_w / 2, y0 = 54 + dy / 2;
    if (lx >= x0 && lx < x0 + face_w && ly >= y0 && ly < y0 + face_h) {
        int sx = 14 + (lx - x0) * 112 / face_w;
        int sy = 4 + (ly - y0) * 86 / face_h;
        uint8_t idx = DOG_PIX[D_SONO][sy * JQ_DOG_W + sx];
        uint16_t fc;
        if (face_overlay(sx, sy, &fc)) return dim565(fc, 85);
        if (idx) return dim565(DOG_PAL[D_SONO][idx], 85);
    }
    if (text_hit("Z", cx + 52, 62 + dy / 2, 2, lx, ly))
        return rgb565(140, 170, 220);
    /* bateria: icone + percentual, so quando ha dado de verdade */
    if (s_battery_pct >= 0) {
        int pct = s_battery_pct > 100 ? 100 : s_battery_pct;
        int bx0 = cx - 44, bx1 = cx + 6, by0 = 162 + dy / 2, by1 = by0 + 16;
        jq_battery_state_t bst = jq_battery_state(pct, s_charging);
        uint16_t verde = bst == JQ_BATT_CHARGING ? rgb565(120, 200, 255)
                       : bst == JQ_BATT_LOW ? rgb565(255, 92, 92)
                                            : rgb565(90, 220, 130);
        if (lx >= bx1 + 1 && lx <= bx1 + 4 && ly >= by0 + 5 && ly <= by0 + 11)
            return verde; /* terminalzinho */
        if (in_rrect(lx, ly, bx0, by0, bx1, by1, 4)) {
            int borda = !in_rrect(lx, ly, bx0 + 2, by0 + 2, bx1 - 2, by1 - 2, 3);
            if (borda) return verde;
            int fill = bx0 + 3 + (bx1 - bx0 - 6) * pct / 100;
            return lx <= fill ? verde : rgb565(24, 34, 28);
        }
        snprintf(buf, sizeof buf, "%d%%", pct);
        if (text_hit(buf, cx + 32, by0 + 1, 3, lx, ly)) return verde;
        if (s_charging && text_hit("+", cx - 56, by0 + 1, 3, lx, ly))
            return verde;
    }
    if (text_hit("TOQUE PRA ACORDAR", cx, 192 + dy / 2, 2, lx, ly))
        return rgb565(170, 160, 150);
    return 0; /* preto AMOLED */
}

/* Tela de carregamento (desenho aprovado pelo Ti, 28/12/2026):
 * preto puro, aro grosso preenchido com pontas arredondadas e cor
 * viajando ao longo da barra (jq_charge_color), percentual pequeno
 * embutido na linha do aro no topo interrompendo a barra, Juquinha
 * grandao ficando mais ativo conforme carrega (jq_face_for_charge)
 * e raiozinho discreto. Movimento leve continuo — respiracao,
 * balanco e o deslocamento anti burn-in do AOD — pra nao marcar o
 * AMOLED; a amplitude/ritmo crescem com a carga (sonolento quase
 * parado, cheio ativao). Sem leitura de percentual: so o trilho
 * apagado e a cara sonolenta, sem numero inventado. */
static int bolt_hit(float x, float y) {
    /* poligono do raio, coordenadas locais 0..34 x 0..66 */
    static const float P[6][2] = {
        { 20, 0 }, { 2, 38 }, { 14, 38 }, { 8, 66 }, { 34, 26 }, { 20, 26 }
    };
    int inside = 0;
    for (int i = 0, j = 5; i < 6; j = i++) {
        if ((P[i][1] > y) != (P[j][1] > y)
            && x < (P[j][0] - P[i][0]) * (y - P[i][1])
                       / (P[j][1] - P[i][1]) + P[i][0])
            inside = !inside;
    }
    return inside;
}
static uint16_t carregando_pixel(int lx, int ly) {
    int odx, ody;
    jq_aod_offset((uint32_t)(s_t * 1000.0f), &odx, &ody);
    float frac = jq_charge_frac(s_battery_pct); /* -1 sem leitura */
    float energy = frac < 0 ? 0.0f : frac;
    uint16_t px = 0; /* preto AMOLED */
    /* --- aro: trilho apagado + barra preenchida, borda suave --- */
    {
        float cx = 116.0f + odx * 0.5f, cy = 116.0f + ody * 0.5f;
        float dx = lx - cx, dy = ly - cy;
        float r = sqrtf(dx * dx + dy * dy);
        const float R = 102.0f, HALF = 4.2f, GAP = 26.0f;
        float ang = atan2f(dx, -dy) * 57.29578f; /* 0 topo, horario */
        if (ang < 0) ang += 360.0f;
        float u = (ang - GAP * 0.5f) / (360.0f - GAP);
        /* pontos das pontas arredondadas (inicio, fim da barra, fim
         * do trilho) em coordenadas da tela */
        float cap[3][2];
        float capu[3] = { 0.0f, frac < 0 ? 0.0f : frac, 1.0f };
        for (int i = 0; i < 3; i++) {
            float a = (GAP * 0.5f + capu[i] * (360.0f - GAP)) / 57.29578f;
            cap[i][0] = cx + R * sinf(a);
            cap[i][1] = cy - R * cosf(a);
        }
        /* distancia ate o arco preenchido / ate o trilho */
        float d_fill = 1.0e9f, d_track = 1.0e9f;
        if (frac >= 0 && u >= 0.0f && u <= frac) d_fill = fabsf(r - R);
        if (u >= (frac < 0 ? 0.0f : frac) && u <= 1.0f)
            d_track = fabsf(r - R);
        for (int i = 0; i < 3; i++) {
            float ex = lx - cap[i][0], ey = ly - cap[i][1];
            float d = sqrtf(ex * ex + ey * ey);
            if (i < 2 && frac >= 0 && d < d_fill) d_fill = d;
            if (i > 0 && d < d_track) d_track = d;
        }
        float a_track = HALF + 0.6f - d_track;
        if (a_track > 0) {
            if (a_track > 1) a_track = 1;
            px = blend565(px, rgb565(52, 64, 78), (int)(a_track * 100));
        }
        float a_fill = HALF + 0.6f - d_fill;
        if (frac >= 0 && a_fill > 0) {
            if (a_fill > 1) a_fill = 1;
            float cu = u < 0 ? 0.0f : u > frac ? frac : u;
            unsigned c = jq_charge_color(cu);
            px = blend565(px, rgb565((int)(c >> 16) & 255,
                                     (int)(c >> 8) & 255, (int)c & 255),
                          (int)(a_fill * 100));
        }
    }
    /* --- Juquinha grandao, respirando/balancando --- */
    float ritmo = 1.2f + 2.2f * energy;
    float bob = sinf(s_t * ritmo) * (1.0f + 2.0f * energy);
    float sway = sinf(s_t * 0.7f) * (1.0f + 1.5f * energy);
    int face_w = 148 + (int)(sinf(s_t * ritmo) * (1.0f + 2.0f * energy));
    int face_h = face_w * 80 / 112; /* recorte sem a fileira solta do sprite */
    int fx = 116 + odx + (int)sway, fy = 118 + ody + (int)bob;
    int x0 = fx - face_w / 2, y0 = fy - face_h / 2;
    if (lx >= x0 && lx < x0 + face_w && ly >= y0 && ly < y0 + face_h) {
        int sx = 14 + (lx - x0) * 112 / face_w;
        int sy = 4 + (ly - y0) * 80 / face_h;
        uint8_t idx = DOG_PIX[s_dog][sy * JQ_DOG_W + sx];
        uint16_t fc;
        if (idx) px = DOG_PAL[s_dog][idx];
        if (face_overlay(sx, sy, &fc)) px = fc;
    }
    /* --- raiozinho ao lado da cabeca, pulsando de leve --- */
    {
        float bx = lx - (fx + 52.0f), by = ly - (fy - 38.0f);
        if (bolt_hit(bx, by)) {
            int pulso = 92 + (int)(8 * sinf(s_t * (2.0f + 3.0f * energy)));
            int borda = !bolt_hit(bx - 1, by) || !bolt_hit(bx + 1, by)
                     || !bolt_hit(bx, by - 1) || !bolt_hit(bx, by + 1);
            return dim565(borda ? rgb565(255, 244, 190)
                                : rgb565(255, 200, 40), pulso);
        }
    }
    /* --- percentual pequeno embutido na linha do aro --- */
    if (s_battery_pct >= 0) {
        char buf[8];
        snprintf(buf, sizeof buf, "%d%%",
                 s_battery_pct > 100 ? 100 : s_battery_pct);
        int w = (int)strlen(buf) * 8 - 2;
        int tx = 116 + odx, ty = 10 + ody;
        if (lx >= tx - w / 2 - 5 && lx <= tx + w / 2 + 5
            && ly >= ty - 3 && ly <= ty + 13)
            return text_hit(buf, tx, ty, 2, lx, ly)
                 ? rgb565(255, 255, 255) : 0; /* interrompe a barra */
    }
    return px;
}




/* chuva animada / vaga-lumes da noite sobre o pomar e a tela Clima */
static int weather_overlay(int lx, int ly, uint16_t *out) {
    int clima_chuva = s_page == PAGE_CLIMA && clima_scene() == JQ_CLIMA_CHUVA;
    if (s_page != PAGE_HOME && s_page != PAGE_NAVEGACAO && !clima_chuva) return 0;
    /* na tela Clima a gota nao cai sobre a plaquinha (legibilidade)
     * nem debaixo do guarda-chuva do Juca */
    if (clima_chuva && lx >= 100 && lx <= 218 && ly >= 90 && ly <= 186)
        return 0;
    if (clima_chuva && ly < 104) {
        float ex = (lx - 76) / 58.0f, ey = (ly - 96) / 28.0f;
        if (ex * ex + ey * ey <= 1.0f) return 0;
    }
    float gotas = clima_chuva ? 80.0f
                              : 70.0f * jq_sky_rain(s_wet); /* engrossa/afina */
    for (int i = 0; i < (int)(gotas + 0.99f); i++) {
        int x = (i * 37 + 11) % JQ_ART_W;
        int y = (int)((i * 53 + s_t * 150.0f)) % 260 - 14;
        if ((lx == x || lx == x + 1) && ly >= y && ly < y + 8) {
            *out = rgb565(190, 220, 245); return 2;
        }
    }
    if ((s_page == PAGE_HOME || s_page == PAGE_NAVEGACAO)
        && s_night > 0.6f && s_wet < 0.2f) { /* vagalumes */
        int n = (int)(14.0f * jq_clamp01((s_night - 0.6f) / 0.4f));
        for (int i = 0; i < n; i++) {
            int x = 20 + (i * 53) % 195 + (int)(6 * ((i % 3) - 1));
            int y = 120 + (i * 29) % 90;
            if (((int)(s_t * 1.5f) + i) % 4 != 0 && in_circle(lx, ly, x, y, 2)) {
                *out = rgb565(255, 240, 160); return 2;
            }
        }
    }
    return 0;
}

/* Dados reais na plaquinha do Clima (arte sem valores baked).
 * Plaquinha logica x106..216 y94..182; coordenadas abaixo sao +6,+14. */
static int clima_overlay(int sx, int sy, uint16_t *out) {
    if (s_page != PAGE_CLIMA) return 0;
    int lx = sx + 6, ly = sy + 14; /* placa deslocada pra dentro do circulo */
    uint16_t cream = rgb565(255, 238, 200);
    if (!s_wx_ok) {
        if (text_hit("SEM REDE", 178, 140, 2, lx, ly)) { *out = cream; return 1; }
        if (text_hit("TENTANDO", 178, 156, 2, lx, ly)) { *out = cream; return 1; }
        return 0;
    }
    /* termometro: nivel 0..40C */
    int lvl = (int)(s_wx.temp_c * 28.0f / 40.0f);
    if (lvl < 0) lvl = 0;
    if (lvl > 28) lvl = 28;
    if (lx >= 130 && lx <= 134 && ly >= 156 - lvl && ly <= 156) {
        *out = rgb565(232, 76, 60); return 1;
    }
    char buf[24];
    int temp_i = (int)(s_wx.temp_c + (s_wx.temp_c < 0 ? -0.5f : 0.5f));
    snprintf(buf, sizeof(buf), "%d", temp_i);
    if (text_hit(buf, 176, 116, 7, lx, ly)) { *out = cream; return 1; }
    if (in_circle(lx, ly, 206, 122, 5) && !in_circle(lx, ly, 206, 122, 2)) {
        *out = cream; return 1; /* grau */
    }
    if (text_hit(s_wx.text_pt, 172, 158, 2, lx, ly)) { *out = cream; return 1; }
    snprintf(buf, sizeof(buf), "%d%% VENTO %d", s_wx.humidity_pct,
             (int)(s_wx.wind_kmh + 0.5f));
    if (text_hit(buf, 172, 174, 2, lx, ly)) { *out = cream; return 1; }
    if (s_wx_stale && in_circle(lx, ly, 216, 116, 3)) {
        *out = rgb565(255, 180, 80); return 1; /* pontinho: dado velho/offline */
    }
    return 0;
}

static const char *MONTHS[12] = { "JANEIRO", "FEVEREIRO", "MARCO", "ABRIL",
    "MAIO", "JUNHO", "JULHO", "AGOSTO", "SETEMBRO", "OUTUBRO", "NOVEMBRO", "DEZEMBRO" };

/* Calendario com a data real sobre a folha em branco (x46..186 y28..160). */
static int agenda_overlay(int lx, int ly, uint16_t *out) {
    if (s_page != PAGE_AGENDA || lx < 46 || lx > 186 || ly < 28 || ly > 160) return 0;
    if (s_year == 0) return 0;
    if (text_hit(MONTHS[s_month - 1], 116, 38, 3, lx, ly)) {
        *out = rgb565(255, 248, 238); return 1;
    }
    static const char *WD[7] = { "D", "S", "T", "Q", "Q", "S", "S" };
    for (int c = 0; c < 7; c++)
        if (text_hit(WD[c], 59 + 19 * c, 64, 2, lx, ly)) {
            *out = rgb565(160, 118, 86); return 1;
        }
    int first = jq_weekday(s_year, s_month, 1), n = jq_days_in_month(s_year, s_month);
    for (int day = 1; day <= n; day++) {
        int cell = first + day - 1, cx = 59 + 19 * (cell % 7), y = 79 + 14 * (cell / 7);
        if (lx < cx - 9 || lx > cx + 9 || ly < y - 3 || ly > y + 12) continue;
        char buf[3] = { 0, 0, 0 };
        if (day < 10) buf[0] = (char)('0' + day);
        else { buf[0] = (char)('0' + day / 10); buf[1] = (char)('0' + day % 10); }
        int today = day == s_day, ink = text_hit(buf, cx, y, 2, lx, ly);
        if (today && in_circle(lx, ly, cx, y + 4, 8)) {
            *out = ink ? rgb565(255, 255, 255) : rgb565(236, 84, 122); return 1;
        }
        if (ink) {
            *out = cell % 7 == 0 ? rgb565(200, 72, 66) : rgb565(84, 58, 40); return 1;
        }
    }
    return 0;
}

/* Vida no pomar (so no fundo, atras do Juquinha): fumaca da chamine,
 * folhas caindo e uma borboleta de dia. */
static uint16_t home_ambient(int lx, int ly, uint16_t px) {
    if (s_page != PAGE_HOME && s_page != PAGE_NAVEGACAO
        && !(s_page == PAGE_BRINCAR && !s_brincar.raining)) return px;
    if (s_env != ENV_CHUVA) {
        for (int i = 0; i < 3; i++) {
            if (in_circle(lx, ly, s_fr.smoke_cx[i], s_fr.smoke_cy[i],
                          s_fr.smoke_r[i]))
                px = blend565(px, rgb565(240, 240, 245), s_fr.smoke_alpha[i]);
        }
    }
    if (s_env != ENV_NOITE) {
        for (int i = 0; i < 5; i++) {
            int flip = s_fr.leaf_flip[i];
            int dx = lx - s_fr.leaf_x[i], dy = ly - s_fr.leaf_y[i];
            if (dx * dx * (flip ? 1 : 3) + dy * dy * (flip ? 3 : 1) <= 12)
                px = i & 1 ? rgb565(196, 222, 88) : rgb565(118, 186, 72);
        }
    }
    if (s_env == ENV_DIA) {
        int w = s_fr.bfly_w, dx = lx - s_fr.bfly_x, dy = ly - s_fr.bfly_y;
        if (dx >= -w && dx <= w && dy >= -3 && dy <= 2 && (dx > 0 ? dx : -dx) >= 1)
            px = rgb565(255, 176, 60);
        else if (dx == 0 && dy >= -2 && dy <= 2)
            px = rgb565(70, 44, 30);
    }
    return px;
}

/* Temperatura no Juca da Home: frio = fumacinha de respiracao dos
 * lados do focinho; calor = gotinhas de suor caindo e lingua pra
 * fora. Menu nao tem Juca: la so o fundo tinge. */
static uint16_t temp_dog_overlay(int lx, int ly, uint16_t px) {
    /* Home e Brincar esperando no pomar (mesma posicao do Juca) */
    if (s_page != PAGE_HOME
        && !(s_page == PAGE_BRINCAR && !s_brincar.raining
             && s_brincar.mode == JQ_BRINCAR_ESPERANDO)) return px;
    if (s_temp_cold > 0.15f) {
        for (int i = 0; i < 3; i++) {
            int alpha = s_fr.breath_alpha[i];
            if (alpha <= 0) continue;
            if (in_circle(lx, ly, 88 - s_fr.breath_off[i],
                          s_fr.breath_cy[i], s_fr.breath_r[i])
                || in_circle(lx, ly, 144 + s_fr.breath_off[i],
                             s_fr.breath_cy[i], s_fr.breath_r[i]))
                px = blend565(px, rgb565(235, 245, 255), alpha);
        }
    }
    if (s_temp_heat > 0.15f) {
        static const short GOTA[3][2] = { { 68, 96 }, { 164, 90 }, { 82, 82 } };
        int n = s_temp_heat > 0.7f ? 3 : 2;
        for (int i = 0; i < n; i++) {
            int gx = GOTA[i][0];
            int gy = s_fr.sweat_gy[i];
            int corpo = in_circle(lx, ly, gx, gy + 4, 3)
                     || (ly >= gy - 3 && ly < gy + 4
                         && abs(lx - gx) <= (ly - (gy - 3)) / 3);
            if (corpo) px = blend565(px, rgb565(140, 210, 255),
                                     55 + (int)(40 * s_temp_heat));
            if (lx == gx - 1 && ly == gy + 3) px = rgb565(240, 250, 255);
        }
        if (s_temp_heat > 0.4f) { /* lingua pra fora, ofegando */
            int balanco = s_fr.tongue_balanco;
            if (in_rrect(lx, ly, 109, 145, 123, 158 + balanco, 6)) {
                int borda = !in_rrect(lx, ly, 111, 147, 121, 156 + balanco, 5);
                px = borda ? rgb565(196, 84, 104)
                     : lx == 116 ? rgb565(226, 110, 130)
                                 : rgb565(250, 146, 162);
            }
        }
    }
    return px;
}

static const uint8_t *bg_pix(void) {
    switch (s_page) {
    case PAGE_ESCUTA: return jq_bg_escuta;
    case PAGE_RESPONDENDO: return jq_bg_respondendo;
    case PAGE_AGENDA: return jq_bg_agenda;
    case PAGE_LUZES: return jq_bg_luzes;
    case PAGE_CLIMA: return jq_bg_clima;
    default: return s_env == ENV_NOITE ? jq_bg_home_noite
                   : s_env == ENV_CHUVA ? jq_bg_home_chuva : jq_bg_home_dia;
    }
}
static const uint16_t *bg_pal(void) {
    switch (s_page) {
    case PAGE_ESCUTA: return jq_bg_escuta_pal;
    case PAGE_RESPONDENDO: return jq_bg_respondendo_pal;
    case PAGE_AGENDA: return jq_bg_agenda_pal;
    case PAGE_LUZES: return jq_bg_luzes_pal;
    case PAGE_CLIMA: return jq_bg_clima_pal;
    default: return s_env == ENV_NOITE ? jq_bg_home_noite_pal
                   : s_env == ENV_CHUVA ? jq_bg_home_chuva_pal : jq_bg_home_dia_pal;
    }
}

static int nuvem(int lx, int ly, int cx, int cy, int s) {
    if (lx < cx - 2 * s || lx > cx + 2 * s || ly < cy - s || ly > cy + s) return 0;
    return in_circle(lx, ly, cx, cy - s / 4, s) || in_circle(lx, ly, cx - s, cy + s / 4, s * 3 / 4)
        || in_circle(lx, ly, cx + s, cy + s / 4, s * 3 / 4);
}

/* Tela Clima por condicao: tinge a arte base e desenha o ceu da
 * variante por cima. Plaquinha (x100..218 y90..186) e titulo
 * (x68..164 y16..50) nao tingem: dado legivel em todas. O Juca e
 * desenhado depois (acessorio em clima_accessory). */
static uint16_t clima_bg(int lx, int ly, uint16_t c) {
    int cena = s_fr.clima_cena;
    if (cena < 0) return c; /* sem rede: comportamento atual */
    int protegido = (lx >= 102 && lx <= 216 && ly >= 96 && ly <= 184)
                 || (lx >= 78 && lx <= 154 && ly >= 20 && ly <= 46)
                 || in_circle(lx, ly, 78, 33, 13)
                 || in_circle(lx, ly, 154, 33, 13);
    if (protegido) return c; /* ceu da variante passa atras */
    {
        if (cena == JQ_CLIMA_SOL)
            c = blend565(c, rgb565(255, 214, 110), ly < 120 ? 12 : 5);
        else if (cena == JQ_CLIMA_NUBLADO)
            c = blend565(c, rgb565(105, 118, 132), 48);
        else if (cena == JQ_CLIMA_CHUVA)
            c = blend565(c, rgb565(52, 70, 96), 52);
        else
            c = blend565(c, rgb565(18, 26, 62), 62);
    }
    if (cena == JQ_CLIMA_SOL) { /* solzao com raios sobre o da arte */
        int dx = lx - 184, dy = ly - 56, d2 = dx * dx + dy * dy;
        int adx = dx < 0 ? -dx : dx, ady = dy < 0 ? -dy : dy;
        if (d2 <= 18 * 18) return rgb565(255, 232, 130);
        if (d2 <= 21 * 21) return rgb565(255, 196, 64);
        if (d2 >= 24 * 24 && d2 <= 33 * 33
            && (adx <= 2 || ady <= 2 || (adx - ady <= 2 && ady - adx <= 2)))
            return blend565(c, rgb565(255, 214, 90), 85);
        if (nuvem(lx, ly, 128, 78, 10) || nuvem(lx, ly, 206, 92, 8))
            return blend565(c, rgb565(255, 250, 240), 88);
    } else if (cena == JQ_CLIMA_NUBLADO) { /* nuvenzonas cobrem o sol */
        if (nuvem(lx, ly, 184, 50, 22) || nuvem(lx, ly, 124, 66, 16)
            || nuvem(lx, ly, 208, 82, 13))
            return blend565(c, rgb565(168, 178, 190), 92);
        if (nuvem(lx, ly, 160, 34, 14))
            return blend565(c, rgb565(196, 204, 214), 90);
    } else if (cena == JQ_CLIMA_CHUVA) { /* nuvens carregadas */
        if (nuvem(lx, ly, 184, 48, 22) || nuvem(lx, ly, 120, 62, 17)
            || nuvem(lx, ly, 208, 80, 13))
            return blend565(c, rgb565(76, 88, 108), 94);
        if (nuvem(lx, ly, 152, 32, 14))
            return blend565(c, rgb565(104, 118, 138), 92);
    } else { /* noite: lua crescente no lugar do sol + estrelas */
        if (in_circle(lx, ly, 184, 54, 17)
            && !in_circle(lx, ly, 192, 48, 15))
            return rgb565(250, 244, 208);
        if (ly < 92 && lx > 88 && !protegido) {
            int h = (lx * 73 + ly * 149) % 211;
            if (h == 0 && ((int)(s_t * 1.5f) + lx) % 4 != 0)
                return rgb565(255, 248, 220);
        }
    }
    return c;
}

/* Acessorio do Juca na tela Clima, por cima do sprite: oculos de sol
 * no sol, guarda-chuva aberto na chuva. Olhos do sprite caem em
 * (42,139) e (80,139) logicos nesta pagina. */
static uint16_t clima_accessory(int lx, int ly, uint16_t px) {
    if (s_page != PAGE_CLIMA) return px;
    int cena = s_fr.clima_cena;
    if (cena == JQ_CLIMA_SOL) {
        int lente = (lx >= 27 && lx <= 57 && ly >= 130 && ly <= 147)
                 || (lx >= 65 && lx <= 95 && ly >= 130 && ly <= 147);
        int ponte = lx >= 57 && lx <= 65 && ly >= 134 && ly <= 137;
        int haste = ((lx >= 18 && lx < 27) || (lx > 95 && lx <= 104))
                 && ly >= 132 && ly <= 135;
        if (ponte || haste) return rgb565(40, 32, 36);
        if (lente) {
            int borda = lx == 27 || lx == 57 || lx == 65 || lx == 95
                     || ly == 130 || ly == 147;
            int brilho = (lx + ly) % 17 < 3 && ly < 140;
            return borda ? rgb565(40, 32, 36)
                 : brilho ? rgb565(120, 170, 205) : rgb565(38, 52, 72);
        }
    } else if (cena == JQ_CLIMA_CHUVA) {
        /* cabo inclinado ate a patinha + gancho */
        int cabo_x = 88 + (ly - 76) / 12;
        if (ly >= 76 && ly <= 162 && lx >= cabo_x && lx <= cabo_x + 2)
            return rgb565(92, 60, 38);
        if (ly >= 162 && ly <= 170 && lx >= cabo_x - 7 && lx <= cabo_x + 2
            && (ly == 170 || lx == cabo_x - 7))
            return rgb565(92, 60, 38);
        /* copa: elipse com paineis alternados e borda escura */
        float ex = (lx - 76) / 58.0f, ey = (ly - 96) / 28.0f;
        float e = ex * ex + ey * ey;
        if (e <= 1.0f && ly <= 100) {
            if (e > 0.86f) return rgb565(120, 40, 44);
            int painel = ((lx - 18) / 15) & 1;
            return painel ? rgb565(250, 196, 64) : rgb565(226, 72, 72);
        }
        if (lx >= 87 && lx <= 89 && ly >= 64 && ly < 76) /* pontinha */
            return rgb565(120, 40, 44);
    }
    return px;
}

/* Cor do fundo. Na Home mistura dia/chuva/noite e desenha o ceu vivo.
 * Fatores/posicoes vem do preparo por frame (s_fr). */
static uint16_t bg_px_env(int lx, int ly, int force_env) {
    int k = ly * JQ_ART_W + lx;
    if (force_env < 0) {
        const uint8_t *pix = bg_pix();
        if (pix == jq_bg_clima) return clima_bg(lx, ly, bg_pal()[pix[k]]);
        if (pix != jq_bg_home_dia && pix != jq_bg_home_noite
            && pix != jq_bg_home_chuva)
            return bg_pal()[pix[k]];
    }
    /* force_env (Brincar): pomar sem chuva mesmo se o tempo virou
     * no meio da jogada; noite/frio/calor seguem do preparo */
    int nuv_pct = force_env >= 0 ? 0 : s_fr.nuv_pct;
    uint16_t c = jq_bg_home_dia_pal[jq_bg_home_dia[k]];
    if (nuv_pct > 0) c = blend565(c, jq_bg_home_chuva_pal[jq_bg_home_chuva[k]], nuv_pct);
    if (s_night > 0) c = blend565(c, jq_bg_home_noite_pal[jq_bg_home_noite[k]], s_fr.night_pct);
    int ceu = (jq_sky_mask[k >> 3] >> (k & 7)) & 1;
    if (s_fr.warm > 0)
        c = blend565(c, rgb565(255, 128, 72),
                     ceu ? s_fr.warm_ceu_pct[ly] : s_fr.warm_chao_pct);
    /* temperatura: frio puxa azulado, calor puxa dourado (gradual;
     * icones/bolinhas sao overlay depois e nao tingem) */
    if (s_temp_cold > 0)
        c = blend565(c, rgb565(82, 122, 178), s_fr.cold_pct);
    if (s_temp_heat > 0)
        c = blend565(c, rgb565(255, 172, 66), s_fr.heat_pct);
    if (!ceu) return c;

    int ax = s_fr.ax, ay = s_fr.ay, lua = s_fr.lua;
    int luz = s_fr.luz; /* o astro some atras do tempo fechado */
    if (luz > 0 && lx > ax - 32 && lx < ax + 32 && ly > ay - 32 && ly < ay + 32) {
        if (in_circle(lx, ly, ax, ay, 13)) {
            if (!lua || !in_circle(lx, ly, ax + 7, ay - 5, 12))
                c = blend565(c, lua ? rgb565(250, 244, 208) : rgb565(255, 240, 168), luz);
        } else if (!lua) { /* calor: halo maior e mais forte */
            int r1 = 20 + (int)(4 * s_temp_heat), r2 = 30 + (int)(6 * s_temp_heat);
            if (in_circle(lx, ly, ax, ay, r1))
                c = blend565(c, rgb565(255, 224, 130), luz * (45 + (int)(15 * s_temp_heat)) / 100);
            else if (in_circle(lx, ly, ax, ay, r2))
                c = blend565(c, rgb565(255, 224, 130), luz * (18 + (int)(8 * s_temp_heat)) / 100);
        }
    }
    /* nuvens de tempo bom, passeando devagar */
    for (int i = 0; i < 2; i++) {
        if (nuvem(lx, ly, s_fr.cloud_cx[i], 46 + 30 * i, 9 - i * 2))
            c = blend565(c, rgb565(255, 248, 235), s_fr.cloud_alpha);
    }
    /* as de chuva entram pelos lados e saem do mesmo jeito */
    static const short N[5][2] = { { 30, 17 }, { 24, 20 }, { 40, 16 },
                                   { 60, 12 }, { 70, 11 } };
    for (int i = 0; nuv_pct > 0 && i < 5; i++) {
        if (nuvem(lx, ly, s_fr.raincloud_cx[i], N[i][0], N[i][1])) {
            c = blend565(c, s_night > 0.5f ? rgb565(70, 78, 104) : rgb565(140, 152, 166), 90);
            break;
        }
    }
    return c;
}
static uint16_t bg_px(int lx, int ly) { return bg_px_env(lx, ly, -1); }

/* AOD: preto, face recortada do sprite, relogio ambar, anti burn-in,
 * transicao fade+zoom de 0.6s ao acionar. */
static uint16_t aod_pixel(int lx, int ly) {
    float prog = (s_t - s_aod_start) / 0.6f;
    if (prog > 1.0f) prog = 1.0f;
    if (prog < 0.0f) prog = 0.0f;
    float ease = prog * prog * (3.0f - 2.0f * prog);
    int dim = 18 + (int)(52 * ease);            /* fade in ate 70% (AMOLED) */
    int face_w = (int)(80 + 56 * ease);         /* zoom 86 -> 150 logicos */
    int dx, dy;
    jq_aod_offset((uint32_t)(s_t * 1000.0f), &dx, &dy);
    int cx = 116 + dx / 2, cy = 122 + dy / 2;
    /* relogio ambar acima da face */
    char buf[6];
    buf[0] = '0' + s_hour / 10; buf[1] = '0' + s_hour % 10; buf[2] = ':';
    buf[3] = '0' + s_min / 10; buf[4] = '0' + s_min % 10; buf[5] = 0;
    if (text_hit(buf, cx, 34 + dy / 2, 4, lx, ly))
        return dim565(rgb565(255, 176, 84), 30 + (int)(70 * ease));
    { uint16_t b;
      if (battery_overlay(lx, ly, cx, 192 + dy / 2, &b))
          return dim565(b, 45); }
    if (text_hit("JUQUINHA", cx, 206 + dy / 2, 2, lx, ly))
        return dim565(rgb565(200, 150, 100), dim);
    /* recorte da cabeca do sprite (x 26..114, y 2..94 de 140) */
    int x0 = cx - face_w / 2, y0 = cy - face_w * 86 / 112 / 2;
    int face_h = face_w * 86 / 112;
    if (lx >= x0 && lx < x0 + face_w && ly >= y0 && ly < y0 + face_h) {
        int sx = 14 + (lx - x0) * 112 / face_w;
        int sy = 4 + (ly - y0) * 86 / face_h;
        uint8_t idx = DOG_PIX[s_dog][sy * JQ_DOG_W + sx];
        uint16_t fc;
        if (face_overlay(sx, sy, &fc)) return dim565(fc, dim);
        if (idx) return dim565(DOG_PAL[s_dog][idx], dim);
    }
    return 0; /* preto AMOLED: pixel desligado */
}

/* ---------- Fidgets V1: branco em linha sobre preto AMOLED ----------
 * Visual colado nos mockups aprovados (08 menu, 02 bolha, 03 apertar):
 * fundo preto puro, traco branco/cinza. Sem hora/titulo/seta dentro
 * do fidget (Ti, 25/12): so a animacao centrada no aro; voltar e
 * swipe esquerda->direita. Desenho por distancia (linha suave). */
static uint16_t gray565(int v) {
    int l = v * 31 / 255;
    return (uint16_t)((l << 11) | ((l * 63 / 31) << 5) | l);
}
static float fg_dist(int lx, int ly, float cx, float cy) {
    float dx = lx - cx, dy = ly - cy;
    return sqrtf(dx * dx + dy * dy);
}
/* anel suave: 1 dentro da linha, 0 fora, borda anti-aliased */
static float fg_ring(int lx, int ly, float cx, float cy, float r, float w) {
    float d = fabsf(fg_dist(lx, ly, cx, cy) - r);
    if (d >= w) return 0.0f;
    return 1.0f - d / w;
}
static float fg_seg(int lx, int ly, float x0, float y0, float x1, float y1, float w) {
    float vx = x1 - x0, vy = y1 - y0;
    float len2 = vx * vx + vy * vy;
    float t = len2 > 0 ? ((lx - x0) * vx + (ly - y0) * vy) / len2 : 0;
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    float d = fg_dist(lx, ly, x0 + t * vx, y0 + t * vy);
    if (d >= w) return 0.0f;
    return 1.0f - d / w;
}
/* elipse: valor normalizado <1 dentro; contorno perto de 1 */
static float fg_ellipse_n(int lx, int ly, float cx, float cy, float rx, float ry) {
    float dx = (lx - cx) / rx, dy = (ly - cy) / ry;
    return sqrtf(dx * dx + dy * dy);
}
static uint16_t fg_ink(uint16_t bg, int v, float a) {
    if (a <= 0.0f) return bg;
    if (a > 1.0f) a = 1.0f;
    /* mistura em luminancia: blend565 truncava e puxava verde no escuro */
    int bg_lum = ((bg >> 11) & 31) * 255 / 31;
    return gray565((int)(bg_lum * (1.0f - a) + v * a));
}

/* sem moldura (Ti, 27/12): o fidget preenche a tela redonda toda,
 * a propria borda da tela e o limite — nenhuma linha mediando. */

/* icones do menu (local ao centro do circulo) */
static float fg_quad(int lx, int ly, float x0, float y0, float cx, float cy,
                     float x1, float y1, float w);
static float fg_outline(float n, float w);
static float fg_icon(int kind, int lx, int ly, int cx, int cy) {
    float a = 0;
    int dx = lx - cx, dy = ly - cy;
    if (kind == 0) { /* bolha: grade 4x4 */
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 4; j++)
                a = fmaxf(a, fg_ring(lx, ly, cx - 10.5f + i * 7, cy - 10.5f + j * 7, 3.0f, 1.0f));
    } else if (kind == 1) { /* apertar: bochecha entre dois dedos */
        float n = fg_ellipse_n(lx, ly, cx, cy, 11, 13);
        a = fg_outline(n, 0.09f);
        a = fmaxf(a, fg_quad(lx, ly, cx - 17, cy - 8, cx - 12, cy, cx - 17, cy + 8, 1.3f));
        a = fmaxf(a, fg_quad(lx, ly, cx + 17, cy - 8, cx + 12, cy, cx + 17, cy + 8, 1.3f));
        if (fg_dist(lx, ly, cx - 4, cy - 3) < 1.6f) a = 1;
        if (fg_dist(lx, ly, cx + 4, cy - 3) < 1.6f) a = 1;
        a = fmaxf(a, fg_quad(lx, ly, cx - 5, cy + 5, cx, cy + 8, cx + 5, cy + 5, 1.1f));
    } else if (kind == 2) { /* spinner: 3 lobulos */
        static const float px[3] = { 0, -11, 11 }, py[3] = { -11, 7, 7 };
        for (int i = 0; i < 3; i++) {
            a = fmaxf(a, fg_ring(lx, ly, cx + px[i], cy + py[i], 7.5f, 1.2f));
            a = fmaxf(a, fg_ring(lx, ly, cx + px[i], cy + py[i], 3.0f, 1.0f));
            a = fmaxf(a, fg_seg(lx, ly, cx, cy, cx + px[i], cy + py[i], 2.2f) * 0.85f);
        }
        a = fmaxf(a, fg_ring(lx, ly, cx, cy, 4.5f, 1.2f));
    } else if (kind == 3) { /* violao */
        float n = fg_ellipse_n(lx, ly, cx - 3, cy + 8, 9.5f, 9);
        a = fmaxf(a, fabsf(n - 1.0f) < 0.11f ? 1.0f - fabsf(n - 1.0f) / 0.11f : 0);
        float n2 = fg_ellipse_n(lx, ly, cx, cy - 1, 7, 6.5f);
        a = fmaxf(a, fabsf(n2 - 1.0f) < 0.13f ? 1.0f - fabsf(n2 - 1.0f) / 0.13f : 0);
        a = fmaxf(a, fg_ring(lx, ly, cx - 1, cy + 3, 3.2f, 1.0f));
        a = fmaxf(a, fg_seg(lx, ly, cx + 2, cy - 2, cx + 11, cy - 15, 1.6f));
        a = fmaxf(a, fg_seg(lx, ly, cx + 11, cy - 15, cx + 14, cy - 12, 1.6f));
    } else if (kind == 5) { /* bolinha: arena + bolinha rebatendo */
        a = fmaxf(a, fg_ring(lx, ly, cx, cy, 15, 1.2f));
        a = fmaxf(a, fg_ring(lx, ly, cx + 8, cy - 8, 5.5f, 1.2f));
        if (fg_dist(lx, ly, cx + 6, cy - 10) < 1.6f) a = 1;
        for (int i = 0; i < 3; i++) { /* rastro */
            float gx = cx + 2 - i * 6, gy = cy - 4 + i * 5;
            a = fmaxf(a, fg_ring(lx, ly, gx, gy, 4.5f - i * 0.7f, 0.9f) * (0.75f - i * 0.2f));
        }
    } else if (kind == 6) { /* labirinto: aneis c/ abertura + bolinha */
        float ang = atan2f((float)dy, (float)dx);
        static const float rr[3] = { 15.5f, 10.5f, 5.5f };
        static const float gg[3] = { 1.9f, -0.7f, 2.8f };
        for (int i = 0; i < 3; i++) {
            float da = ang - gg[i];
            while (da > 3.14159f) da -= 6.28318f;
            while (da < -3.14159f) da += 6.28318f;
            if (fabsf(da) < 0.55f) continue; /* abertura do anel */
            a = fmaxf(a, fg_ring(lx, ly, cx, cy, rr[i], 1.1f));
        }
        if (fg_dist(lx, ly, cx, cy) < 1.7f) a = 1; /* alvo no centro */
        if (fg_dist(lx, ly, cx + 9, cy + 13) < 3.0f) a = 1; /* bolinha */
    } else if (kind == 7) { /* ziper: V aberto, cursor e puxador */
        a = fmaxf(a, fg_seg(lx, ly, cx - 3, cy - 3, cx - 12, cy - 16, 1.2f));
        a = fmaxf(a, fg_seg(lx, ly, cx + 3, cy - 3, cx + 12, cy - 16, 1.2f));
        for (int i = 0; i < 3; i++) { /* dentes abertos acompanhando o V */
            float yy = cy - 8 - i * 4.0f, off = 5.0f + i * 2.4f;
            a = fmaxf(a, fg_seg(lx, ly, cx - off - 3, yy, cx - off + 2, yy, 1.1f));
            a = fmaxf(a, fg_seg(lx, ly, cx + off + 3, yy - 2, cx + off - 2, yy - 2, 1.1f));
        }
        /* cursor: retangulo em linha */
        a = fmaxf(a, fg_seg(lx, ly, cx - 6, cy - 3, cx + 6, cy - 3, 1.3f));
        a = fmaxf(a, fg_seg(lx, ly, cx - 6, cy + 6, cx + 6, cy + 6, 1.3f));
        a = fmaxf(a, fg_seg(lx, ly, cx - 6, cy - 3, cx - 6, cy + 6, 1.3f));
        a = fmaxf(a, fg_seg(lx, ly, cx + 6, cy - 3, cx + 6, cy + 6, 1.3f));
        a = fmaxf(a, fg_seg(lx, ly, cx, cy + 6, cx, cy + 9, 1.2f));
        a = fmaxf(a, fg_ring(lx, ly, cx, cy + 13, 4.2f, 1.2f)); /* puxador */
    } else if (kind == 8) { /* newton: bolinhas penduradas */
        static const int bx[5] = { -14, -7, 0, 7, 14 };
        for (int i = 0; i < 5; i++) {
            float lift = i == 0 ? -9.0f : 0.0f;
            float ballx = cx + bx[i] + (i == 0 ? -4.0f : 0.0f);
            float bally = cy + 9 + lift;
            a = fmaxf(a, fg_seg(lx, ly, cx + bx[i], cy - 16, ballx, bally, 0.9f));
            if (fg_dist(lx, ly, ballx, bally) < 3.6f) a = 1;
        }
    } else if (kind == 9) { /* bolhas livres: circulos flutuando */
        a = fmaxf(a, fg_ring(lx, ly, cx - 7, cy + 6, 8.5f, 1.1f));
        a = fmaxf(a, fg_ring(lx, ly, cx + 8, cy - 7, 6.0f, 1.1f));
        a = fmaxf(a, fg_ring(lx, ly, cx + 10, cy + 10, 4.0f, 1.0f));
        if (fg_dist(lx, ly, cx - 10, cy + 3) < 1.4f) a = 1;
    } else if (kind == 10) { /* dino sobre o disco */
        a = fmaxf(a, fg_ring(lx, ly, cx, cy + 7, 11, 1.1f));
        for (int i = 0; i < 8; i++) {
            float ta = i * 0.7853981f;
            if (fg_dist(lx, ly, cx + cosf(ta) * 8.5f,
                        cy + 7 + sinf(ta) * 8.5f) < 1.1f) a = 1;
        }
        /* dinossaurinho: corpo, cabeca, cauda, perninhas */
        if (fg_ellipse_n(lx, ly, cx, cy - 9, 6, 4) < 1.0f) a = 1;
        if (fg_dist(lx, ly, cx + 6, cy - 13) < 3.2f) a = 1;
        a = fmaxf(a, fg_seg(lx, ly, cx - 5, cy - 9, cx - 11, cy - 5, 1.6f));
        a = fmaxf(a, fg_seg(lx, ly, cx - 2, cy - 5, cx - 2, cy - 1, 1.4f));
        a = fmaxf(a, fg_seg(lx, ly, cx + 3, cy - 5, cx + 3, cy - 1, 1.4f));
    } else { /* catraca: engrenagem + lingueta */
        float d = fg_dist(lx, ly, cx - 2, cy + 2);
        float ang = atan2f((float)dy - 2, (float)dx + 2);
        float ph = ang * 9.0f / 6.2831853f;
        float fr = ph - floorf(ph);
        float prof = fr < 0.82f ? fr / 0.82f : 1.0f - (fr - 0.82f) / 0.18f;
        float tooth = 10.0f + 3.0f * prof; /* dente de serra igual ao fidget */
        a = fmaxf(a, fabsf(d - tooth) < 1.1f ? 1.0f - fabsf(d - tooth) / 1.1f : 0);
        a = fmaxf(a, fg_ring(lx, ly, cx - 2, cy + 2, 7.5f, 1.0f));
        a = fmaxf(a, fg_ring(lx, ly, cx - 2, cy + 2, 2.2f, 1.0f));
        a = fmaxf(a, fg_seg(lx, ly, cx + 12, cy - 6, cx + 6, cy - 12, 1.5f));
        if (fg_dist(lx, ly, cx + 12, cy - 6) < 1.8f) a = 1; /* pivo da lingueta */
    }
    return a;
}


static uint16_t fg_bubble_pixel(int lx, int ly) {
    uint16_t px = 0;
    uint32_t now = fg_now_ms();
    for (int i = 0; i < s_fg.bubble.count; i++) {
        const jq_bubble_t *b = &s_fg.bubble.bubbles[i];
        /* margem maior: anel/particulas do estouro vazam da bolha */
        if (lx < b->x - 34 || lx > b->x + 34 || ly < b->y - 34 || ly > b->y + 34) continue;
        float d = fg_dist(lx, ly, b->x, b->y);
        uint32_t age = now - b->since_ms;
        if (b->state == 0) { /* cheia: so o contorno fino + pontinho */
            float a = fg_ring(lx, ly, b->x, b->y, JQ_BUBBLE_R, 0.9f);
            if (a > 0) px = fg_ink(px, 255, a);
            if (fg_dist(lx, ly, b->x - 6, b->y - 7) < 1.5f)
                px = gray565(255);
        } else if (b->state == 2) { /* reinflando elastico: passa do tamanho e assenta */
            float prog = age / (float)JQ_BUBBLE_INFLATE_MS;
            if (prog > 1.0f) prog = 1.0f;
            /* ease-out-back: cresce rapido, overshoot ~12%, volta */
            float u = prog - 1.0f;
            float ease = 1.0f + 2.7f * u * u * u + 1.7f * u * u;
            float r = JQ_BUBBLE_R * (0.30f + 0.70f * ease);
            if (r < 2.0f) r = 2.0f;
            float a = fg_ring(lx, ly, b->x, b->y, r, 0.9f);
            if (a > 0) px = fg_ink(px, 255, a * (0.30f + 0.70f * prog));
            if (prog > 0.55f && fg_dist(lx, ly, b->x - 6, b->y - 7) < 1.5f)
                px = fg_ink(px, 255, (prog - 0.55f) / 0.45f); /* pontinho volta */
        } else if (age < JQ_BUBBLE_POP_FX_MS) {
            /* ESTOURO animado (Ti: nao e so cheia->vazia): afunda/amassa,
             * anel expandindo, particulas voando e caindo, amarrotada
             * nascendo por baixo. Cada bolha tem seu relogio: arrastar
             * estourando em sequencia anima uma a uma. */
            float t = age / (float)JQ_BUBBLE_POP_FX_MS; /* 0..1 */
            /* 1) a bolha afunda: encolhe e apaga nos primeiros 40% */
            if (t < 0.45f) {
                float k = t / 0.45f;
                float r = JQ_BUBBLE_R * (1.0f - 0.55f * k);
                float a = fg_ring(lx, ly, b->x, b->y, r, 0.95f);
                if (a > 0) px = fg_ink(px, 255, a * (1.0f - k * 0.85f));
                /* miolo afundando: anel interno encolhendo junto */
                a = fg_ring(lx, ly, b->x, b->y, r * 0.55f, 0.8f);
                if (a > 0) px = fg_ink(px, 255, a * (1.0f - k) * 0.8f);
            }
            /* 2) anel de choque expandindo e sumindo */
            {
                float rr = JQ_BUBBLE_R * (0.8f + 1.15f * t);
                float a = fg_ring(lx, ly, b->x, b->y, rr, 0.85f);
                if (a > 0) px = fg_ink(px, 255, a * (1.0f - t) * 0.9f);
            }
            /* 3) particulas: tracinhos radiais voando, com queda */
            for (int k = 0; k < 10; k++) {
                float ang = k * 0.6283f + 0.35f + (i % 5) * 0.21f;
                float sp = 19.0f + (k % 3) * 8.0f;      /* alcance */
                float pr = JQ_BUBBLE_R * 0.75f + sp * t;
                float pxp = b->x + cosf(ang) * pr;
                float pyp = b->y + sinf(ang) * pr + 14.0f * t * t; /* gravidade */
                float tl = 6.0f * (1.0f - t * 0.5f);    /* comprimento do traco */
                float a = fg_seg(lx, ly, pxp, pyp,
                                 pxp + cosf(ang) * tl, pyp + sinf(ang) * tl, 1.15f);
                if (a > 0) px = fg_ink(px, 255, a * (1.0f - t * 0.55f));
            }
            /* 4) amarrotada nasce por baixo na segunda metade */
            if (t > 0.35f) {
                float k = (t - 0.35f) / 0.65f;
                float ang = atan2f((float)ly - b->y, (float)lx - b->x);
                float wob = 0.88f + 0.055f * sinf(ang * 5.0f + i * 1.7f)
                          + 0.03f * sinf(ang * 9.0f + i);
                float rr = JQ_BUBBLE_R * wob * (0.8f + 0.2f * k);
                float a = fabsf(d - rr) < 0.9f ? 1.0f - fabsf(d - rr) / 0.9f : 0;
                if (a > 0) px = fg_ink(px, 255, a * 0.75f * k);
            }
        } else { /* estourada assentada: amarrotada, pontilhado */
            float ang = atan2f((float)ly - b->y, (float)lx - b->x);
            float wob = 0.88f + 0.055f * sinf(ang * 5.0f + i * 1.7f)
                      + 0.03f * sinf(ang * 9.0f + i);
            float rr = JQ_BUBBLE_R * wob;
            float a = fabsf(d - rr) < 0.9f ? 1.0f - fabsf(d - rr) / 0.9f : 0;
            if (a > 0) px = fg_ink(px, 255, a * 0.75f);
            float inner = fabsf(d - rr * 0.55f) < 0.8f
                        ? 1.0f - fabsf(d - rr * 0.55f) / 0.8f : 0;
            if (inner > 0 && sinf(ang * 6.0f + i) > 0.1f)
                px = fg_ink(px, 255, inner * 0.55f); /* pontilhado */
        }
    }
    return px; /* grade ate a borda, sem moldura por cima */
}

/* curva quadratica suave (distancia amostrada): traco organico do mockup */
static float fg_quad(int lx, int ly, float x0, float y0, float cx, float cy,
                     float x1, float y1, float w) {
    float best = 1e9f, px0 = x0, py0 = y0;
    for (int i = 1; i <= 20; i++) {
        float t = i / 20.0f, u = 1.0f - t;
        float x = u * u * x0 + 2 * u * t * cx + t * t * x1;
        float y = u * u * y0 + 2 * u * t * cy + t * t * y1;
        float vx = x - px0, vy = y - py0;
        float len2 = vx * vx + vy * vy;
        float s = len2 > 0 ? ((lx - px0) * vx + (ly - py0) * vy) / len2 : 0;
        if (s < 0) s = 0;
        if (s > 1) s = 1;
        float d = fg_dist(lx, ly, px0 + s * vx, py0 + s * vy);
        if (d < best) best = d;
        px0 = x; py0 = y;
    }
    if (best >= w) return 0.0f;
    float a = 1.0f - best / w;
    return a * a * (3.0f - 2.0f * a);
}
static float fg_outline(float n, float w) {
    float d = fabsf(n - 1.0f);
    if (d >= w) return 0.0f;
    float a = 1.0f - d / w;
    return a * a * (3.0f - 2.0f * a);
}

static uint16_t fg_squeeze_pixel(int lx, int ly) {
    /* o mesmo Juquinha, grandao; a bochecha apertada amassa pra dentro */
    float amt = s_fg.squeeze.amount;
    int side = s_fg.squeeze.side, x = lx, y = ly;
    if (side && amt > 0.02f) {
        float dx = (float)(lx - (116 + side * 52)) / 46.0f, dy = (float)(ly - 122) / 46.0f;
        float k = 1.0f - dx * dx - dy * dy;
        if (k > 0) {
            x = lx + (int)(side * amt * 22.0f * k);       /* afunda */
            y = 122 + (int)((ly - 122) * (1.0f - 0.25f * amt * k)); /* estufa */
        }
    }
    int sx = (x - 11) * JQ_DOG_W / 210, sy = (y - 22) * JQ_DOG_W / 210;
    if (x < 11 || y < 22 || sx >= JQ_DOG_W || sy >= JQ_DOG_W) return 0;
    uint16_t fc;
    if (face_overlay(sx, sy, &fc)) return fc;
    uint8_t idx = DOG_PIX[s_dog][sy * JQ_DOG_W + sx];
    return idx ? DOG_PAL[s_dog][idx] : 0;
}

/* ---------- Fidgets V2: spinner / violao / catraca ----------
 * Requisitos do Ti: spinner com inercia igual ao real (freio do dedo
 * no nucleo), corda vibrando, catraca fluida com sensacao no pino. */

/* sem doguinho nos fidgets (Ti, 25/12): so a animacao do fidget.
 * Excecao: Apertar o Juquinha, que e a propria face. */

/* SDF do corpo do spinner (3 lobulos + centro + bracos) num angulo */
static float fg_spinner_sdf(int lx, int ly, float angle) {
    float best = fg_dist(lx, ly, JQ_SPINNER_CX, JQ_SPINNER_CY) - 40.0f;
    for (int i = 0; i < 3; i++) {
        float a = angle + i * 2.0943951f;
        float cx = JQ_SPINNER_CX + cosf(a) * 68.0f;
        float cy = JQ_SPINNER_CY + sinf(a) * 68.0f;
        float d = fg_dist(lx, ly, cx, cy) - 40.0f;
        if (d < best) best = d;
        /* braco: capsula centro->lobulo afinando (aprox. largura 23) */
        float vx = cx - JQ_SPINNER_CX, vy = cy - JQ_SPINNER_CY;
        float t = ((lx - JQ_SPINNER_CX) * vx + (ly - JQ_SPINNER_CY) * vy)
                / (vx * vx + vy * vy);
        if (t < 0) t = 0;
        if (t > 1) t = 1;
        d = fg_dist(lx, ly, JQ_SPINNER_CX + t * vx, JQ_SPINNER_CY + t * vy)
          - (31.0f - 4.0f * t);
        if (d < best) best = d;
    }
    return best;
}

static uint16_t fg_spinner_pixel(int lx, int ly) {
    uint16_t px = 0;
    float angle = s_fg.spinner.angle, vel = s_fg.spinner.vel;
    float speed = fabsf(vel);
    /* rastro de giro: fantasmas atras, intensidade pela velocidade */
    if (speed > 2.0f) {
        for (int g = 3; g >= 1; g--) {
            float ga = angle - vel * 0.022f * g;
            float sdf = fg_spinner_sdf(lx, ly, ga);
            float a = fabsf(sdf) < 0.9f ? 1.0f - fabsf(sdf) / 0.9f : 0;
            float fade = (speed > 16.0f ? 0.5f : speed / 32.0f) / g;
            if (a > 0) px = fg_ink(px, 255, a * fade);
        }
    }
    /* corpo: so o contorno fino, sem preenchimento (traco branco, sem texto) */
    float sdf = fg_spinner_sdf(lx, ly, angle);
    float a = fabsf(sdf) < 0.95f ? 1.0f - fabsf(sdf) / 0.95f : 0;
    if (a > 0) px = fg_ink(px, 255, a);
    /* rolamentos dos lobulos: aneis + bolinhas girando */
    for (int i = 0; i < 3; i++) {
        float la = angle + i * 2.0943951f;
        float cx = JQ_SPINNER_CX + cosf(la) * 68.0f;
        float cy = JQ_SPINNER_CY + sinf(la) * 68.0f;
        a = fg_ring(lx, ly, cx, cy, 24, 0.9f);
        if (a > 0) px = fg_ink(px, 255, a);
        a = fg_ring(lx, ly, cx, cy, 12, 0.85f);
        if (a > 0) px = fg_ink(px, 255, a);
        for (int b = 0; b < 8; b++) {
            float ba = angle * 1.6f + b * 0.7853981f;
            float bx = cx + cosf(ba) * 18.0f, by = cy + sinf(ba) * 18.0f;
            if (fg_dist(lx, ly, bx, by) < 1.7f) px = gray565(255);
        }
    }
    /* centro: tampa do rolamento central girando com o corpo */
    a = fg_ring(lx, ly, JQ_SPINNER_CX, JQ_SPINNER_CY, 37, 0.95f);
    if (a > 0) px = fg_ink(px, 255, a);
    a = fg_ring(lx, ly, JQ_SPINNER_CX, JQ_SPINNER_CY, 12, 0.9f);
    if (a > 0) px = fg_ink(px, 255, a);
    for (int b = 0; b < 6; b++) { /* parafusinhos da tampa */
        float ba = angle + b * 1.0471976f;
        float bx = JQ_SPINNER_CX + cosf(ba) * 26.0f;
        float by = JQ_SPINNER_CY + sinf(ba) * 26.0f;
        if (fg_dist(lx, ly, bx, by) < 1.8f) px = gray565(255);
    }
    if (fg_dist(lx, ly, JQ_SPINNER_CX, JQ_SPINNER_CY) < 2.6f)
        px = gray565(255);
    return px;
}

static uint16_t fg_guitar_pixel(int lx, int ly) {
    uint16_t px = 0;
    /* boca do violao (Ti, 25/12): circulo centrado, cordas por cima,
     * como olhar de frente pra boca. Roseta em aneis + tampo discreto. */
    {
        float bcx = 116.0f, bcy = (JQ_STRING_Y0 + JQ_STRING_Y1) / 2.0f;
        float a = fg_ring(lx, ly, bcx, bcy, 92, 0.95f);  /* borda da boca */
        if (a > 0) px = fg_ink(px, 255, a);
        a = fg_ring(lx, ly, bcx, bcy, 103, 0.8f);         /* roseta pontilhada */
        if (a > 0) {
            float ang = atan2f((float)ly - bcy, (float)lx - bcx);
            if (sinf(ang * 36.0f) > 0.35f) px = fg_ink(px, 255, a * 0.8f);
        }
        if (a > 0) px = fg_ink(px, 255, a);
    }
    for (int i = 0; i < JQ_STRING_COUNT; i++) {
        int sx = JQ_STRING_X0 + i * JQ_STRING_DX;
        float w = 0.62f - i * 0.06f; /* corda grave um tiquinho mais grossa */
        if (ly >= JQ_STRING_Y0 && ly <= JQ_STRING_Y1
            && lx > sx - 14 && lx < sx + 14) {
            float off = jq_string_offset(&s_fg, i, ly);
            /* eco cinza da vibracao (mockup 06) */
            float d_echo = fabsf((float)lx - (sx + off * 0.55f));
            if (d_echo < w + 1.2f && fabsf(off) > 0.8f && (ly % 4) < 2)
                px = fg_ink(px, 255, 0.4f * (1.0f - d_echo / (w + 1.2f)));
            float d = fabsf((float)lx - (sx + off));
            if (d < w + 0.55f) {
                float a = 1.0f - d / (w + 0.55f);
                px = fg_ink(px, 255, a);
            }
        }
        /* sem rotulo de nota (sem texto) */
    }
    return px;
}

static uint16_t fg_ratchet_pixel(int lx, int ly) {
    /* Catraca em traco branco: so o essencial em
     * traco branco fino no preto — roda dentada, um anel interno,
     * cubo pequeno e lingueta simples. Sem raios, sem pontinhos,
     * sem texto, sem enfeite. Tudo dentro da tela: a lingueta nao
     * encosta mais na borda (antes o pivo ficava cortado). */
    uint16_t px = 0;
    float angle = s_fg.ratchet.angle;
    float dx = (float)lx - JQ_RATCHET_CX, dy = (float)ly - JQ_RATCHET_CY;
    float d = sqrtf(dx * dx + dy * dy);
    float ang = atan2f(dy, dx);
    /* dente de serra de verdade: rampa longa subindo, queda seca */
    float phase = (ang - angle) * (float)JQ_RATCHET_TEETH / 6.2831853f;
    float frac = phase - floorf(phase);
    float profile = frac < 0.82f ? frac / 0.82f
                                 : 1.0f - (frac - 0.82f) / 0.18f;
    float r_out = 93.0f + 14.0f * profile; /* ponta 107, tela toda */
    float a = fabsf(d - r_out) < 0.95f ? 1.0f - fabsf(d - r_out) / 0.95f : 0;
    if (a > 0) px = fg_ink(px, 255, a);
    /* um unico anel interno fino (corpo da roda) */
    a = fg_ring(lx, ly, JQ_RATCHET_CX, JQ_RATCHET_CY, 80, 0.85f);
    if (a > 0) px = fg_ink(px, 255, a * 0.9f);
    /* cubo: anel pequeno + ponto central, nada mais */
    a = fg_ring(lx, ly, JQ_RATCHET_CX, JQ_RATCHET_CY, 15, 0.9f);
    if (a > 0) px = fg_ink(px, 255, a);
    if (d < 2.0f) px = gray565(255);
    /* lingueta simples no topo-direita, TODA dentro da tela:
     * pivo em (196,44), dentro do circulo da tela, e ponta
     * encostando nos dentes; levanta na rampa, cai com snap. */
    float lift = s_fg.ratchet.pawl_lift;
    float pivot_x = 196.0f, pivot_y = 44.0f;
    /* ponta base sobre os dentes (raio ~100 a -68 graus) */
    float tip_x = 156.0f - lift * 3.0f;
    float tip_y = 18.0f - lift * 7.0f; /* levanta pra fora do dente */
    /* corpo: capsula fina pivo->ponta, so contorno */
    {
        float vx = tip_x - pivot_x, vy = tip_y - pivot_y;
        float t = ((lx - pivot_x) * vx + (ly - pivot_y) * vy)
                / (vx * vx + vy * vy);
        if (t < 0) t = 0;
        if (t > 1) t = 1;
        float pd = fg_dist(lx, ly, pivot_x + t * vx, pivot_y + t * vy);
        float pw = 7.0f - 3.5f * t; /* afina ate a ponta */
        float pa = fabsf(pd - pw) < 0.9f ? 1.0f - fabsf(pd - pw) / 0.9f : 0;
        if (pa > 0) px = fg_ink(px, 255, pa);
    }
    /* pino do pivo: anelzinho + ponto */
    a = fg_ring(lx, ly, pivot_x, pivot_y, 4.2f, 0.9f);
    if (a > 0) px = fg_ink(px, 255, a);
    if (fg_dist(lx, ly, pivot_x, pivot_y) < 1.5f) px = gray565(255);
    /* tec recente: risquinhos no contato (sem texto) */
    uint32_t now = fg_now_ms();
    if (now - s_fg.ratchet.last_tec_ms < 420 && s_fg.ratchet.tec_total > 0) {
        float fade = 1.0f - (now - s_fg.ratchet.last_tec_ms) / 420.0f;
        for (int k = 0; k < 3; k++) {
            float sa = -1.15f + k * 0.5f;
            float x0 = tip_x + cosf(sa) * 8, y0 = tip_y + sinf(sa) * 8;
            float x1 = tip_x + cosf(sa) * 14, y1 = tip_y + sinf(sa) * 14;
            float sa2 = fg_seg(lx, ly, x0, y0, x1, y1, 0.95f);
            if (sa2 > 0) px = fg_ink(px, 255, sa2 * fade);
        }
    }
    return px;
}

/* bolinha solta (mockup 09): arena circular, rastro fantasma, bolinha
 * brilhante rebatendo na borda. Sem doguinho, so a animacao. */
static uint16_t fg_ball_pixel(int lx, int ly) {
    uint16_t px = 0;
    const jq_ball_fidget_t *b = &s_fg.ball;
    uint32_t now = fg_now_ms();
    /* efeito de impacto (Ti: bateu na parede, tem efeito): squash na
     * bolinha + flash em arco na parede + particulas no contato,
     * tudo proporcional a forca da batida, traco branco fino. */
    uint32_t bounce_age = now - b->last_bounce_ms;
    float fx = 0.0f; /* 0..1 intensidade do efeito agora */
    if (b->bounce_total > 0 && bounce_age < 460)
        fx = (1.0f - bounce_age / 460.0f) * (0.35f + 0.65f * b->last_impact);
    float nx = b->impact_nx, ny = b->impact_ny;
    float nl = sqrtf(nx * nx + ny * ny);
    if (nl < 0.001f) { /* seed antigo/sem normal: usa direcao do centro */
        nx = b->x - JQ_BALL_CX; ny = b->y - JQ_BALL_CY;
        nl = sqrtf(nx * nx + ny * ny);
        if (nl < 0.001f) { nx = 1.0f; ny = 0.0f; nl = 1.0f; }
    }
    nx /= nl; ny /= nl;
    /* rastro: fantasmas atras, somem com a idade */
    float speed = sqrtf(b->vx * b->vx + b->vy * b->vy);
    if (speed > 40.0f) {
        for (int k = 1; k < JQ_BALL_TRAIL; k++) {
            int idx = (b->trail_head - k + JQ_BALL_TRAIL * 2) % JQ_BALL_TRAIL;
            float gx = b->trail_x[idx], gy = b->trail_y[idx];
            float gd = fg_dist(lx, ly, gx, gy);
            float fade = (1.0f - (float)k / JQ_BALL_TRAIL) * 0.5f;
            float a = fabsf(gd - JQ_BALL_R) < 0.85f
                    ? 1.0f - fabsf(gd - JQ_BALL_R) / 0.85f : 0;
            if (a > 0 && (k % 2) == 0) px = fg_ink(px, 255, a * fade);
        }
    }
    /* sem anel de arena: a parede e a propria borda da tela */
    float a;
    if (fx > 0.0f) {
        float t = bounce_age / 460.0f; /* 0..1 vida do efeito */
        float cxp = JQ_BALL_CX + nx * JQ_BALL_ARENA_R;
        float cyp = JQ_BALL_CY + ny * JQ_BALL_ARENA_R;
        float base_ang = atan2f(ny, nx);
        /* flash em arco na parede: trecho da borda acende no contato
         * e vai apagando/encolhendo (sem virar moldura permanente) */
        {
            float d = fg_dist(lx, ly, JQ_BALL_CX, JQ_BALL_CY);
            float ang = atan2f((float)ly - JQ_BALL_CY, (float)lx - JQ_BALL_CX);
            float da = ang - base_ang;
            while (da > 3.14159f) da -= 6.28318f;
            while (da < -3.14159f) da += 6.28318f;
            float half = (0.10f + 0.30f * b->last_impact) * (1.0f - t * 0.55f);
            if (fabsf(da) < half) {
                float rr = JQ_BALL_ARENA_R - 1.5f;
                float aa = fabsf(d - rr) < 1.6f ? 1.0f - fabsf(d - rr) / 1.6f : 0;
                float fall = 1.0f - fabsf(da) / half;
                if (aa > 0) px = fg_ink(px, 255, aa * fall * fx);
            }
        }
        /* anel de choque saindo do ponto de contato pra dentro */
        {
            float rr = 4.0f + t * (16.0f + 22.0f * b->last_impact);
            float aa = fg_ring(lx, ly, cxp, cyp, rr, 0.85f);
            if (aa > 0) px = fg_ink(px, 255, aa * (1.0f - t) * 0.85f);
        }
        /* particulas: risquinhos voando pra dentro, leque no contato */
        int npart = 5 + (int)(b->last_impact * 5.0f); /* batida forte: mais */
        for (int k = 0; k < npart; k++) {
            float spread = (npart > 1) ? (float)k / (npart - 1) - 0.5f : 0.0f;
            float sa = base_ang + 3.14159f + spread * 1.9f
                     + ((k * 37 + b->bounce_total * 13) % 10 - 5) * 0.03f;
            float reach = (13.0f + (k % 3) * 9.0f) * (0.6f + b->last_impact);
            float pr = 3.0f + reach * t;
            float pxp = cxp + cosf(sa) * pr;
            float pyp = cyp + sinf(sa) * pr + 8.0f * t * t; /* cai um tiquinho */
            float tl = 5.0f * (1.0f - t * 0.45f);
            float aa = fg_seg(lx, ly, pxp, pyp,
                              pxp + cosf(sa) * tl, pyp + sinf(sa) * tl, 0.95f);
            if (aa > 0) px = fg_ink(px, 255, aa * (1.0f - t * t));
        }
    }
    /* pegada na mao: anel externo acende (soltar arremessa) */
    if (b->grabbing) {
        a = fg_ring(lx, ly, b->x, b->y, JQ_BALL_R + 5, 0.85f);
        if (a > 0) px = fg_ink(px, 255, a);
    }
    /* bolinha: contorno fino + pontinho, com SQUASH no impacto:
     * achata contra a parede (eixo normal) e estica de lado, com
     * rebound elastico curto. Sem impacto, circulo normal. */
    {
        float dx = (float)lx - b->x, dy = (float)ly - b->y;
        float rn = (float)JQ_BALL_R, rt = (float)JQ_BALL_R;
        if (fx > 0.0f && !b->grabbing) {
            float t = bounce_age / 460.0f;
            /* squash maximo no comeco, oscila e assenta (mola) */
            float sq = fx * cosf(t * 9.0f) * (1.0f - t);
            rn = JQ_BALL_R * (1.0f - 0.34f * sq);
            rt = JQ_BALL_R * (1.0f + 0.24f * sq);
        }
        float un = (dx * nx + dy * ny) / rn;   /* eixo da parede */
        float ut = (-dx * ny + dy * nx) / rt;  /* eixo de lado */
        float en = sqrtf(un * un + ut * ut);
        float w = 0.95f / (float)JQ_BALL_R;
        a = fabsf(en - 1.0f) < w ? 1.0f - fabsf(en - 1.0f) / w : 0;
        if (a > 0) px = fg_ink(px, 255, a);
        if (fg_dist(lx, ly, b->x - 5, b->y - 6) < 1.8f) px = gray565(255);
    }
    return px;
}

/* labirinto circular (mockup 10, branco sobre preto):
 * aneis luminosos com abertura, bolinha pequena nos corredores, alvo
 * no centro. Chegou: faiscas + "CHEGOU!" e nasce variacao nova. */
static uint16_t fg_maze_pixel(int lx, int ly) {
    uint16_t px = 0;
    const jq_maze_fidget_t *m = &s_fg.maze;
    uint32_t now = fg_now_ms();
    float d = fg_dist(lx, ly, JQ_MAZE_CX, JQ_MAZE_CY);
    float ang = atan2f((float)ly - JQ_MAZE_CY, (float)lx - JQ_MAZE_CX);
    for (int i = 1; i < JQ_MAZE_RINGS; i++) { /* anel 0: parede e a borda, sem linha */
        float rw = jq_maze_ring_r[i];
        if (fabsf(d - rw) > 4.0f) continue;
        float gap_half = jq_maze_gap_half(i);
        if (gap_half > 0.0f) {
            float da = ang - m->gap_angle[i];
            while (da > 3.14159f) da -= 6.28318f;
            while (da < -3.14159f) da += 6.28318f;
            if (fabsf(da) < gap_half) continue; /* abertura */
        }
        float a = fg_ring(lx, ly, JQ_MAZE_CX, JQ_MAZE_CY, rw, 0.9f);
        if (a > 0) px = fg_ink(px, 255, a);
    }
    /* alvo no centro: anelzinho + ponto, pulsa devagar */
    float pulse = 0.75f + 0.25f * sinf(s_t * 2.4f);
    float a = fg_ring(lx, ly, JQ_MAZE_CX, JQ_MAZE_CY, 7.5f, 0.85f);
    if (a > 0) px = fg_ink(px, 255, a * pulse);
    if (d < 2.2f) px = fg_ink(px, 255, pulse);
    /* bolinha: contorno fino + pontinho (traco branco, sem texto) */
    float bd = fg_dist(lx, ly, m->x, m->y);
    a = fabsf(bd - JQ_MAZE_BALL_R) < 0.85f
      ? 1.0f - fabsf(bd - JQ_MAZE_BALL_R) / 0.85f : 0;
    if (a > 0) px = fg_ink(px, 255, a);
    if (fg_dist(lx, ly, m->x - 1.8f, m->y - 2.2f) < 1.1f)
        px = gray565(255);
    /* comemoracao: aneis expandindo + faiscas + texto */
    if (m->celebrating) {
        float prog = (float)(now - m->won_ms) / (float)JQ_MAZE_CELEBRATE_MS;
        for (int k = 0; k < 3; k++) {
            float rr = 10.0f + prog * 100.0f - k * 18.0f;
            if (rr < 4.0f) continue;
            float ra = fg_ring(lx, ly, JQ_MAZE_CX, JQ_MAZE_CY, rr, 0.85f);
            if (ra > 0) px = fg_ink(px, 255, ra * (1.0f - prog) * 0.8f);
        }
        for (int k = 0; k < 8; k++) {
            float sa = k * 0.785f + prog * 1.5f;
            float r0 = 14.0f + prog * 26.0f;
            float fa = fg_seg(lx, ly, JQ_MAZE_CX + cosf(sa) * r0,
                              JQ_MAZE_CY + sinf(sa) * r0,
                              JQ_MAZE_CX + cosf(sa) * (r0 + 7),
                              JQ_MAZE_CY + sinf(sa) * (r0 + 7), 1.1f);
            if (fa > 0) px = fg_ink(px, 255, fa * (1.0f - prog));
        }
        /* sem texto (traco branco, sem texto): so aneis e risquinhos */
    }
    return px;
}


/* ziper (27/12/2026): fitas abrindo em V acima do cursor, dentes
 * intercalados abaixo, cursor com puxador bem legivel. Branco em
 * linha sobre preto, tela limpa, centrado no aro. Puxar pra baixo
 * abre, pra cima fecha (nucleo em fidget.c). */
/* afastamento da fita em relacao ao centro: fechada embaixo do cursor,
 * abrindo em V acima dele, sem sair do circulo da tela */
static float fg_zipper_tape_off(float cursor_y, int ly, int outer) {
    float off = outer ? 26.0f : 4.0f;
    float dy = cursor_y - (float)ly;
    if (dy > 0) off += dy * (outer ? 0.40f : 0.38f);
    float cap = outer ? 94.0f : 70.0f;
    if (off > cap) off = cap;
    float ry = (float)ly - 116.0f;
    float room = 116.0f * 116.0f - ry * ry;
    float max_ax = room > 0 ? sqrtf(room) - 2.0f : 0.0f;
    if (off > max_ax) off = max_ax;
    return off;
}
static uint16_t fg_zipper_pixel(int lx, int ly) {
    /* Duas fileiras de tracinhos brancos em V,
     * cursor quadradinho no meio, preto puro atras. Sem fita
     * preenchida, sem costura, sem sombra. */
    uint16_t px = 0;
    const jq_zipper_fidget_t *z = &s_fg.zipper;
    float cy = jq_zipper_cursor_y(&s_fg);
    /* dentes: tracinhos curtos; abertos acompanham o V acima do
     * cursor, fechados intercalados cruzando o centro abaixo */
    {
        float pitch = (float)(JQ_ZIPPER_BOTTOM_Y - JQ_ZIPPER_TOP_Y)
                    / (float)JQ_ZIPPER_TEETH;
        for (int i = 0; i < JQ_ZIPPER_TEETH; i++) {
            for (int side = -1; side <= 1; side += 2) {
                float yy = JQ_ZIPPER_TOP_Y + (i + 0.5f) * pitch
                         + (side > 0 ? pitch * 0.5f : 0.0f);
                if (yy > JQ_ZIPPER_BOTTOM_Y + 2.0f) continue;
                if (fabsf((float)ly - yy) > 5.0f) continue;
                float x0, x1;
                if (yy < cy - 13.0f) { /* aberto: tracinho no V */
                    float inner = fg_zipper_tape_off(cy, (int)yy, 0);
                    x0 = JQ_ZIPPER_CX + side * (inner + 10.0f);
                    x1 = JQ_ZIPPER_CX + side * (inner - 3.0f);
                    if (side < 0 && x1 > JQ_ZIPPER_CX - 3.0f)
                        x1 = JQ_ZIPPER_CX - 3.0f;
                    if (side > 0 && x1 < JQ_ZIPPER_CX + 3.0f)
                        x1 = JQ_ZIPPER_CX + 3.0f;
                } else if (yy > cy + 13.0f) { /* fechado: intercalado */
                    x0 = JQ_ZIPPER_CX + side * 13.0f;
                    x1 = JQ_ZIPPER_CX - side * 3.0f;
                } else {
                    continue; /* embaixo do cursor */
                }
                float a = fg_seg(lx, ly, x0, yy, x1, yy, 1.05f);
                if (a > 0) px = fg_ink(px, 255, a);
            }
        }
    }
    /* cursor quadradinho + puxador pequeno, so contorno fino */
    {
        int icy = (int)(cy + 0.5f);
        float a = 0;
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX - 13, icy - 14,
                            JQ_ZIPPER_CX + 13, icy - 14, 0.95f));
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX - 13, icy + 14,
                            JQ_ZIPPER_CX + 13, icy + 14, 0.95f));
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX - 13, icy - 14,
                            JQ_ZIPPER_CX - 13, icy + 14, 0.95f));
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX + 13, icy - 14,
                            JQ_ZIPPER_CX + 13, icy + 14, 0.95f));
        /* janelinha do cursor */
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX - 6.0f, icy - 7,
                            JQ_ZIPPER_CX + 6.0f, icy - 7, 0.8f));
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX - 6.0f, icy + 7,
                            JQ_ZIPPER_CX + 6.0f, icy + 7, 0.8f));
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX - 6.0f, icy - 7,
                            JQ_ZIPPER_CX - 6.0f, icy + 7, 0.8f));
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX + 6.0f, icy - 7,
                            JQ_ZIPPER_CX + 6.0f, icy + 7, 0.8f));
        /* ponte + argola + lingueta do puxador */
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX, icy + 14,
                            JQ_ZIPPER_CX, icy + 18, 0.95f));
        a = fmaxf(a, fg_ring(lx, ly, JQ_ZIPPER_CX, icy + 22, 4.5f, 0.9f));
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX - 8, icy + 27,
                            JQ_ZIPPER_CX + 8, icy + 27, 0.95f));
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX - 8, icy + 46,
                            JQ_ZIPPER_CX + 8, icy + 46, 0.95f));
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX - 8, icy + 27,
                            JQ_ZIPPER_CX - 8, icy + 46, 0.95f));
        a = fmaxf(a, fg_seg(lx, ly, JQ_ZIPPER_CX + 8, icy + 27,
                            JQ_ZIPPER_CX + 8, icy + 46, 0.95f));
        if (a > 0) px = fg_ink(px, 255, a);
        /* tec recente: risquinhos dos lados do cursor */
        uint32_t now = fg_now_ms();
        if (z->tec_total > 0 && now - z->last_tec_ms < 350) {
            float fade = 1.0f - (now - z->last_tec_ms) / 350.0f;
            for (int k = -1; k <= 1; k++) {
                float yy = cy + k * 9.0f;
                float ta = fg_seg(lx, ly, JQ_ZIPPER_CX - 20, yy,
                                  JQ_ZIPPER_CX - 15, yy - 3, 0.85f);
                ta = fmaxf(ta, fg_seg(lx, ly, JQ_ZIPPER_CX + 20, yy,
                                      JQ_ZIPPER_CX + 15, yy - 3, 0.85f));
                if (ta > 0) px = fg_ink(px, 255, ta * fade);
            }
        }
    }
    return px;
}

/* ================= Traco branco (27/12/2026): Newton,
 * bolhas livres, figurinha sobre o disco =================
 * Desenho em traco branco: branco puro
 * preenchido/traco fino sobre preto puro, tela toda sem moldura. */

/* pendulo de Newton: linhas finas do topo, bolinhas brancas
 * preenchidas encostadas; as das pontas balancam e batem. */
static uint16_t fg_newton_pixel(int lx, int ly) {
    uint16_t px = 0;
    uint32_t now = fg_now_ms();
    for (int i = 0; i < JQ_NEWTON_BALLS; i++) {
        float bx, by;
        jq_newton_ball_pos(&s_fg, i, &bx, &by);
        float pivx = JQ_NEWTON_X0 + (float)i * JQ_NEWTON_DX;
        float a = fg_seg(lx, ly, pivx, 0, bx, by, 0.85f);
        if (a > 0) px = fg_ink(px, 255, a);
        float d = fg_dist(lx, ly, bx, by);
        if (d < JQ_NEWTON_R) px = gray565(255); /* bolinha cheia */
        /* tec recente: risquinhos no ponto de contato entre bolinhas */
        if (i + 1 < JQ_NEWTON_BALLS && s_fg.newton.tec_total > 0
            && now - s_fg.newton.last_tec_ms < 300) {
            float fade = 1.0f - (now - s_fg.newton.last_tec_ms) / 300.0f;
            float cxp = bx + JQ_NEWTON_R, cyp = by;
            for (int k = -1; k <= 1; k++) {
                float sa = -1.5708f + k * 0.55f;
                float ta = fg_seg(lx, ly,
                                  cxp + cosf(sa) * 5, cyp + sinf(sa) * 5,
                                  cxp + cosf(sa) * 11, cyp + sinf(sa) * 11,
                                  0.9f);
                if (ta > 0) px = fg_ink(px, 255, ta * fade);
            }
        }
    }
    return px;
}

/* bolhas livres: circulos de contorno fino subindo e balancando;
 * toque estoura com anel + particulas (mesmo efeito aprovado). */
static uint16_t fg_freebubbles_pixel(int lx, int ly) {
    uint16_t px = 0;
    uint32_t now = fg_now_ms();
    for (int i = 0; i < JQ_FREEBUBBLE_MAX; i++) {
        const jq_freebubble_t *b = &s_fg.freebubbles.bubbles[i];
        if (lx < b->x - 44 || lx > b->x + 44
            || ly < b->y - 44 || ly > b->y + 44) continue;
        if (b->state == 0) {
            float a = fg_ring(lx, ly, b->x, b->y, b->r, 0.9f);
            if (a > 0) px = fg_ink(px, 255, a);
            if (fg_dist(lx, ly, b->x - b->r * 0.35f,
                        b->y - b->r * 0.4f) < 1.5f)
                px = gray565(255); /* pontinho de brilho */
        } else {
            float t = (now - b->since_ms) / (float)JQ_FREEBUBBLE_POP_MS;
            if (t > 1.0f) t = 1.0f;
            float rr = b->r * (0.85f + 0.9f * t);
            float a = fg_ring(lx, ly, b->x, b->y, rr, 0.85f);
            if (a > 0) px = fg_ink(px, 255, a * (1.0f - t) * 0.9f);
            for (int k = 0; k < 8; k++) {
                float ang = k * 0.7854f + 0.3f + i * 0.17f;
                float pr = b->r * 0.7f + 17.0f * t;
                float pxp = b->x + cosf(ang) * pr;
                float pyp = b->y + sinf(ang) * pr + 10.0f * t * t;
                float ta = fg_seg(lx, ly, pxp, pyp,
                                  pxp + cosf(ang) * 5.0f,
                                  pyp + sinf(ang) * 5.0f, 1.05f);
                if (ta > 0) px = fg_ink(px, 255, ta * (1.0f - t * 0.5f));
            }
        }
    }
    return px;
}

/* dinossaurinho branco preenchido (silhueta do frame): cabeca
 * grande, cauda afinando, perninhas curtas, bracinho minusculo.
 * Mapa 16x12, escala 2 = ~32x24 logicos (~1/7 da tela). */
static const char *const FG_DINO_MAP[12] = {
    "..........XXXX..",
    ".........XXXXXX.",
    ".........XXXX.X.",
    ".........XXXXXX.",
    "..X.....XXXX....",
    ".XXX...XXXXX....",
    "..XXXXXXXXXX....",
    "...XXXXXXXX.X...",
    "....XXXXXX......",
    "....XX..XX......",
    "....XX..XX......",
    "...XXX..XXX.....",
};
static int fg_dino_hit(int lx, int ly, float ox, float oy, int leg) {
    int mx = (int)((lx - ox) / 2.0f), my = (int)((ly - oy) / 2.0f);
    if (mx < 0 || mx >= 16 || my < 0 || my >= 12) return 0;
    if (my >= 9) { /* perninhas alternam no passo */
        int left = mx >= 4 && mx <= 5, right = mx >= 8 && mx <= 9;
        if (leg == 0 && right && my == 11) return 0;
        if (leg == 1 && left && my == 11) return 0;
    }
    return FG_DINO_MAP[my][mx] == 'X';
}

/* figurinha sobre o disco (frame DhWTjRmhsWq conferido): estrelas
 * esparsas, disco azul-acinzentado escuro preenchido na metade
 * inferior, contorno branco fino, ticks por dentro da borda
 * girando junto, saliencia branca no topo girando com o disco,
 * dino branco andando sobre a circunferencia. */
static uint16_t fg_dino_pixel(int lx, int ly) {
    uint16_t px = 0;
    const jq_dino_fidget_t *dn = &s_fg.dino;
    /* pontinhos de estrela deterministicos no preto */
    {
        /* estrela esparsa: 1 pontinho por celula 7x7 sorteada */
        int cell_x = lx / 7, cell_y = ly / 7;
        uint32_t h = (uint32_t)(cell_x * 374761393 + cell_y * 668265263);
        h = (h ^ (h >> 13)) * 1274126177u;
        if ((h >> 24) > 205 && lx % 7 == (int)(h % 7)
            && ly % 7 == (int)((h >> 8) % 7)) px = gray565(210);
    }
    float d = fg_dist(lx, ly, JQ_DINO_CX, JQ_DINO_CY);
    if (d < JQ_DINO_R) px = rgb565(42, 44, 62); /* disco escuro cheio */
    float a = fg_ring(lx, ly, JQ_DINO_CX, JQ_DINO_CY, JQ_DINO_R, 0.9f);
    if (a > 0) px = fg_ink(px, 255, a); /* contorno branco fino */
    /* ticks regulares por dentro da borda, girando com o disco */
    for (int i = 0; i < JQ_DINO_TICKS; i++) {
        float ta = dn->angle + i * 6.2831853f / (float)JQ_DINO_TICKS;
        float tx = JQ_DINO_CX + cosf(ta) * (JQ_DINO_R - 6.0f);
        float ty = JQ_DINO_CY + sinf(ta) * (JQ_DINO_R - 6.0f);
        if (fg_dist(lx, ly, tx, ty) < 1.6f) px = gray565(255);
    }
    /* saliencia branca arredondada sobre a borda (gira junto) */
    {
        float ba = dn->angle - 1.5708f;
        float bx = JQ_DINO_CX + cosf(ba) * JQ_DINO_R;
        float by = JQ_DINO_CY + sinf(ba) * JQ_DINO_R;
        if (fg_dist(lx, ly, bx, by) < 4.2f) px = gray565(255);
    }
    /* dino andando sobre o topo do disco: passinhos + balancinho */
    {
        int leg = ((int)(dn->walk_phase * 2.2f) & 1);
        float bob = fabsf(sinf(dn->walk_phase * 2.2f)) * 1.6f;
        float ox = JQ_DINO_CX - 16.0f;
        float oy = JQ_DINO_CY - JQ_DINO_R - 24.0f - bob;
        if (fg_dino_hit(lx, ly, ox, oy, leg)) px = gray565(255);
    }
    return px;
}

/* Rosto na celula do sprite (sx, sy em 0..139). */
static int face_overlay(int sx, int sy, uint16_t *out) {
    long c = jq_face_cell(&s_face, s_blink, s_t, sx / 3, sy / 3);
    if (c < 0) return 0;
    *out = rgb565((int)(c >> 16), (int)(c >> 8) & 255, (int)c & 255);
    return 1;
}

static int care_overlay(int lx, int ly, uint16_t *out) {
    if (s_t < s_care_refuse_until) { /* recusa: energia baixa */
        if (text_hit(s_care_refuse_text, 116, 30, 2, lx, ly)) {
            *out = rgb565(255, 248, 235); return 1;
        }
        if (text_hit("DESCANSAR ANTES", 116, 44, 1, lx, ly)) {
            *out = rgb565(255, 226, 140); return 1;
        }
        if (in_rrect(lx, ly, 48, 24, 184, 54, 9)) {
            *out = rgb565(52, 44, 58); return 1;
        }
    }
    /* reacao da ultima acao */
    float k = s_t - s_fx_start;
    if (s_fx >= 0 && k >= 0.0f && k < 2.5f) {
        if (text_hit(CARE[s_fx].done, 116, 30, 2, lx, ly)) { *out = rgb565(255, 248, 235); return 1; }
        for (int i = 0; i < 6; i++) { /* quadradinhos subindo na cor da acao */
            static const uint8_t COL[6][3] = { {250,186,60}, {150,214,255}, {255,106,138},
                                               {255,240,120}, {120,220,140}, {180,170,255} };
            float u = fmodf(k * 0.8f + i * 0.17f, 1.0f);
            int px = 70 + i * 18, py = 130 - (int)(70 * u);
            if (lx >= px && lx < px + 5 && ly >= py && ly < py + 5) {
                *out = rgb565(COL[s_fx][0], COL[s_fx][1], COL[s_fx][2]); return 1;
            }
        }
    }
    /* botao dormir apaga a luz do quarto */
    return 0;
}

static int num_hit(int v, int cx, int y, int scale, int lx, int ly) {
    char b[16];
    snprintf(b, sizeof b, "%d", v);
    return text_hit(b, cx, y, scale, lx, ly);
}

/* Brincar interativo (01/01/2027): pomar vivo com 3 cartas (bola,
 * corda, fruta); chuva vira dentro de casa com bola de meia e
 * escorregao no tapete. Corrida em profundidade sem sprite novo:
 * de costas sem rosto (creme vira pelo, medalha escondida),
 * encolhendo indo e crescendo voltando; galope estica-e-achata e
 * patas alternando por faixa; deitado achatado/alargado com patas
 * por codigo. Linha de origem uma vez por linha, nao por pixel. */
#define JQ_BR_BASE 156 /* chao do pomar na cena */
static void brincar_pose(int *cx, int *base, int *span, int *tall,
                         int *back, int *lying, int *ball_mouth) {
    jq_brincar_t *b = &s_brincar;
    float t = s_t;
    *cx = 116; *base = JQ_BR_BASE; *span = 92; *tall = 92;
    *back = 0; *lying = 0; *ball_mouth = 0;
    switch (b->mode) {
    case JQ_BRINCAR_ESPERANDO: { /* quique esperando, patas batendo */
        float q = fabsf(sinf(t * 5.2f));
        *base -= (int)(q * 5.0f);
        *tall = 92 - (int)((1.0f - q) * 6.0f);
        *span = 92 + (int)((1.0f - q) * 5.0f);
        break;
    }
    case JQ_BRINCAR_LANCANDO: /* olhando a bola subir */
        *base -= 2;
        break;
    case JQ_BRINCAR_CORRENDO: { /* de costas encolhendo, galope */
        float p = (float)b->mode_ms / (float)jq_brincar_correr_ms(b);
        if (p > 1) p = 1;
        float e = p * p * (3 - 2 * p);
        *cx = 116 + (int)(34 * e);
        *base = JQ_BR_BASE - (int)(38 * e);
        int sc = 92 - (int)(50 * e);
        float g = sinf(t * 13.0f);
        *base -= (int)(fabsf(g) * 7.0f * (1.0f - e * 0.5f));
        *span = sc + (int)(g * 4.0f);
        *tall = sc - (int)(g * 5.0f);
        *back = 1;
        break;
    }
    case JQ_BRINCAR_PEGOU: /* la longe, de frente, bola na boca */
        *cx = 150; *base = JQ_BR_BASE - 38;
        *span = 44; *tall = 44 - (int)(fabsf(sinf(t * 9.0f)) * 3.0f);
        *ball_mouth = 1;
        break;
    case JQ_BRINCAR_VOLTANDO: { /* crescendo e quicando */
        float p = (float)b->mode_ms / (float)jq_brincar_correr_ms(b);
        if (p > 1) p = 1;
        float e = p * p * (3 - 2 * p);
        *cx = 150 - (int)(34 * e);
        *base = JQ_BR_BASE - 38 + (int)(38 * e);
        int sc = 42 + (int)(50 * e);
        float g = sinf(t * 13.0f);
        *base -= (int)(fabsf(g) * (5.0f + 4.0f * e));
        *span = sc + (int)(g * 4.0f);
        *tall = sc - (int)(g * 5.0f);
        *ball_mouth = 1;
        if (jq_brincar_slip(b)) *base += 4; /* patinou no tapete */
        break;
    }
    case JQ_BRINCAR_ENTREGOU: { /* pulo de entrega */
        float p = (float)b->mode_ms / JQ_BRINCAR_ENTREGOU_MS;
        *base -= (int)(sinf(p * 3.14159f) * 12.0f);
        *span = 96; *tall = 96;
        break;
    }
    case JQ_BRINCAR_CABO: { /* achata puxando, tremendo */
        float pull = b->cabo_hold ? 1.0f : 0.35f;
        *span = 92 + (int)(pull * 8.0f);
        *tall = 92 - (int)(pull * 9.0f);
        *base += (int)(pull * 3.0f);
        break;
    }
    case JQ_BRINCAR_CABO_FIM: /* quase cai pra tras, rindo */
        *base -= (int)(fabsf(sinf(t * 8.0f)) * 5.0f);
        *span = 96; *tall = 94;
        break;
    case JQ_BRINCAR_FRUTA_JOGO:
    case JQ_BRINCAR_FRUTA_FIM: /* embaixo da fruta, andando */
        *cx = b->mode == JQ_BRINCAR_FRUTA_FIM ? 116
              : (b->catch_game.x < 62 ? 62
                 : b->catch_game.x > 170 ? 170 : b->catch_game.x);
        *base = 204; *span = 56; *tall = 56;
        break;
    case JQ_BRINCAR_FESTA: /* pulando de alegria */
        *base -= (int)(fabsf(sinf(t * 7.5f)) * 14.0f);
        *span = 96; *tall = 96;
        break;
    case JQ_BRINCAR_CANSADO: /* deitado: achatado e alargado */
        *base = 170; *span = 114; *tall = 62; *lying = 1;
        break;
    default:
        break;
    }
    if (*span < 20) *span = 20;
    if (*tall < 20) *tall = 20;
}

static int brincar_dog(int lx, int ly, uint16_t *out) {
    int cx, base, span, tall, back, lying, ball_mouth;
    brincar_pose(&cx, &base, &span, &tall, &back, &lying, &ball_mouth);
    jq_brincar_t *b = &s_brincar;
    int dx = cx - span / 2, dy = base - tall;
    /* patas por codigo (galope alternando / deitado esticadas) */
    int galope = b->mode == JQ_BRINCAR_CORRENDO
              || b->mode == JQ_BRINCAR_VOLTANDO;
    if (galope || lying) {
        int pw = span / 6 > 4 ? span / 6 : 4;
        int ph = lying ? 7 : span / 7;
        int alt = ((int)(s_t * 6.5f) & 1) ? 1 : -1;
        for (int i = 0; i < 2; i++) {
            int pcx = cx + (i ? span / 4 : -span / 4);
            int pbase = base + (lying ? 2
                                : (i ? alt : -alt) * ph / 3);
            if (in_rrect(lx, ly, pcx - pw / 2, pbase - ph, pcx + pw / 2, pbase, 3)) {
                *out = rgb565(255, 246, 230); /* patinha creme */
                return 1;
            }
        }
    }
    if (lx < dx || lx >= dx + span || ly < dy || ly >= dy + tall)
        return 0;
    /* origem uma vez por linha: sy e a faixa da cabeca saem so do ly */
    int sy = (ly - dy) * JQ_DOG_W / tall;
    int sx = (lx - dx) * JQ_DOG_W / span;
    if (b->mode == JQ_BRINCAR_CABO && sy < 78) {
        /* cabeca sacudindo: deslocamento por linha, como no Estudar */
        int shake = (int)(sinf(s_t * 21.0f) * (78 - sy) * 0.10f);
        sx -= shake * JQ_DOG_W / span;
        if (sx < 0 || sx >= JQ_DOG_W) return 0;
    }
    if (lying && sx > 112 && sy > 86) return 0; /* rabo recolhido */
    uint8_t idx = DOG_PIX[s_dog][sy * JQ_DOG_W + sx];
    if (!idx) return 0;
    if (back) {
        /* de costas: sem rosto, creme vira pelo, medalha some */
        if (idx == 1 || idx == 3 || idx == 5) idx = 4;
        else if (idx == 2) idx = 6;
        *out = DOG_PAL[s_dog][idx];
        return 1;
    }
    *out = DOG_PAL[s_dog][idx];
    if (!lying) {
        uint16_t fc;
        if (face_overlay(sx, sy, &fc)) *out = fc;
    } else if (sy >= 66 && sy <= 76
               && ((sx >= 46 && sx <= 58) || (sx >= 82 && sx <= 94))) {
        *out = rgb565(74, 40, 32); /* olho fechado deitado */
    }
    /* lingua de fora: cansado, festa e calor esperando */
    int lingua = lying || b->mode == JQ_BRINCAR_FESTA
              || (b->mode == JQ_BRINCAR_ESPERANDO && s_temp_heat > 0.4f
                  && !b->raining);
    if (lingua && !ball_mouth && sx >= 62 && sx <= 78
        && sy >= 88 && sy <= 102) {
        int w = 8 - (sy - 88) / 3;
        if (abs(sx - 70) <= w) *out = rgb565(255, 138, 168);
    }
    return 1;
}

static uint16_t brincar_ball(int lx, int ly, int cx, int cy, int r,
                             int meia) {
    if (!in_circle(lx, ly, cx, cy, r)) return 0;
    if (meia) { /* bola de meia: cinza com listras */
        int band = ((lx - cx) + (ly - cy)) / 4;
        return (band & 1) ? rgb565(150, 152, 160)
                          : rgb565(196, 198, 206);
    }
    if (abs(ly - cy) <= r / 4) return rgb565(255, 248, 238);
    if (lx < cx - r / 3) return rgb565(240, 84, 84);
    return rgb565(214, 52, 52);
}

static uint16_t brincar_pixel(int lx, int ly) {
    jq_brincar_t *b = &s_brincar;
    float t = s_t;
    uint16_t px;
    if (b->raining) {
        /* dentro de casa: sala da pagina Luzes + tapete */
        px = jq_bg_luzes_pal[jq_bg_luzes[ly * JQ_ART_W + lx]];
        if (fg_ellipse_n(lx, ly, 116, 196, 86, 30) <= 1.0f)
            px = rgb565(196, 92, 108); /* tapete */
        if (fg_ellipse_n(lx, ly, 116, 196, 70, 22) <= 1.0f)
            px = rgb565(222, 128, 140);
    } else {
        px = bg_px_env(lx, ly, ENV_DIA); /* pomar vivo, sem chuva */
        px = home_ambient(lx, ly, px);
    }
    int cx, base, span, tall, back, lying, ball_mouth;
    brincar_pose(&cx, &base, &span, &tall, &back, &lying, &ball_mouth);
    /* sombra no chao */
    if (fg_ellipse_n(lx, ly, cx, base + 3, span / 2, 7) <= 1.0f
        && b->mode != JQ_BRINCAR_FRUTA_JOGO)
        px = dim565(px, 72);
    /* poeira da corrida (atras dele) */
    if (b->mode == JQ_BRINCAR_CORRENDO
        || b->mode == JQ_BRINCAR_VOLTANDO) {
        for (int i = 0; i < 4; i++) {
            int ph = ((int)(t * 10.0f) + i * 3) % 12;
            int px_ = cx - span / 3 + i * span / 5;
            int py_ = base - ph;
            if (in_circle(lx, ly, px_, py_, 3 + ph / 3))
                px = blend565(px, rgb565(232, 214, 180), 55);
        }
    }
    uint16_t out;
    if (brincar_dog(lx, ly, &out)) px = out;
    if (!b->raining) px = temp_dog_overlay(lx, ly, px);
    /* bola: na carta, no dedo, voando, na boca ou entregue */
    {
        int bx = -100, by = -100, br = 12, show = 0;
        if (b->drag_ball) {
            bx = b->drag_x; by = b->drag_y; show = 1;
        } else if (b->mode == JQ_BRINCAR_ESPERANDO && !b->raining) {
            bx = jq_brincar_card_cx(JQ_BRINCAR_BOLA);
            by = JQ_BRINCAR_CARD_Y + 18; show = 1;
        } else if (b->mode == JQ_BRINCAR_LANCANDO) {
            float p = (float)b->mode_ms / JQ_BRINCAR_LANCAR_MS;
            if (p > 1) p = 1;
            int tx = b->fraco ? 138 : 150, ty = b->fraco ? 126 : 106;
            bx = 116 + (int)((tx - 116) * p);
            by = 120 + (int)((ty - 120) * p)
               - (int)(sinf(p * 3.14159f) * 34.0f);
            br = 12 - (int)(p * 6.0f); show = 1;
        } else if (ball_mouth) {
            bx = cx; by = base - tall * 38 / 100; br = span / 7;
            if (br < 4) br = 4;
            show = 1;
        } else if (b->mode == JQ_BRINCAR_ENTREGOU
                   || b->mode == JQ_BRINCAR_FESTA) {
            bx = cx + 52; by = base - 10
               - (int)(fabsf(sinf(t * 6.0f)) * 6.0f);
            br = 11; show = 1;
        } else if (b->mode == JQ_BRINCAR_CANSADO) {
            bx = cx + 58; by = base - 8; br = 10; show = 1;
        }
        if (show) {
            uint16_t bc = brincar_ball(lx, ly, bx, by, br, b->raining);
            if (bc) px = bc;
        }
    }
    /* cabo de guerra: corda da boca ao punho */
    if (b->mode == JQ_BRINCAR_CABO || b->mode == JQ_BRINCAR_CABO_FIM) {
        int mx = cx, my = base - tall * 38 / 100;
        int hx = b->mode == JQ_BRINCAR_CABO ? b->cabo_x : 176;
        int hy = b->mode == JQ_BRINCAR_CABO ? b->cabo_y : 150;
        if (fg_seg(lx, ly, mx, my, hx, hy, 3.2f))
            px = ((lx + ly) / 5 & 1) ? rgb565(214, 170, 96)
                                     : rgb565(176, 128, 66);
        if (in_circle(lx, ly, hx, hy, 9))
            px = rgb565(84, 140, 220); /* punho azul */
        if (in_circle(lx, ly, hx, hy, 5))
            px = rgb565(120, 176, 240);
        /* 3 estrelas do puxado */
        for (int i = 0; i < 3; i++)
            if (estudar_star(lx, ly, 88 + i * 28, 52, 9))
                px = i < b->cabo_stars ? rgb565(255, 206, 65)
                                       : rgb565(120, 116, 110);
    }
    /* jabuticaba caindo / voando pra boca */
    if (b->mode == JQ_BRINCAR_FRUTA_JOGO) {
        int fx = b->catch_game.x, fy = (int)b->catch_game.y;
        if (b->nhac_ms > 0) {
            float p = 1.0f - (float)b->nhac_ms / JQ_BRINCAR_NHAC_MS;
            fx = b->nhac_x + (int)((cx - b->nhac_x) * p);
            fy = b->nhac_y + (int)(((base - 34) - b->nhac_y) * p);
        }
        if (in_circle(lx, ly, fx, fy, 9))
            px = rgb565(96, 44, 128);
        if (in_circle(lx, ly, fx - 3, fy - 3, 3))
            px = rgb565(196, 140, 220);
        if (in_rrect(lx, ly, fx - 1, fy - 13, fx + 1, fy - 9, 1))
            px = rgb565(74, 128, 60);
        char buf[16];
        snprintf(buf, sizeof buf, "%d/%d", b->catch_game.caught,
                 JQ_CATCH_TOTAL);
        if (text_hit(buf, 116, 52, 2, lx, ly))
            px = rgb565(255, 248, 238);
    }
    if (b->mode == JQ_BRINCAR_FRUTA_FIM) {
        char buf[24];
        snprintf(buf, sizeof buf, "PEGOU %d DE %d",
                 b->catch_game.caught, JQ_CATCH_TOTAL);
        if (in_rrect(lx, ly, 36, 78, 196, 108, 8))
            px = rgb565(46, 30, 52);
        if (text_hit(buf, 116, 88, 2, lx, ly))
            px = rgb565(255, 220, 120);
    }
    /* coracoes da entrega/festa e confete */
    if (b->mode == JQ_BRINCAR_ENTREGOU || b->mode == JQ_BRINCAR_FESTA
        || b->mode == JQ_BRINCAR_CABO_FIM) {
        for (int i = 0; i < 4; i++) {
            int hx = 66 + i * 34;
            int hy = 66 - (int)(fabsf(sinf(t * 3.0f + i)) * 10.0f);
            if (scene_heart(lx, ly, hx, hy, 8))
                px = rgb565(255, 106, 138);
        }
    }
    if (b->mode == JQ_BRINCAR_FESTA) {
        for (int i = 0; i < 14; i++) {
            int fx = 34 + (i * 47) % 168;
            int fy = 40 + ((int)(t * 42.0f) + i * 31) % 120;
            if (in_rrect(lx, ly, fx, fy, fx + 5, fy + 3, 1))
                px = i % 3 == 0 ? rgb565(255, 206, 65)
                     : i % 3 == 1 ? rgb565(84, 200, 220)
                                  : rgb565(255, 122, 160);
        }
    }
    if (jq_brincar_slip(b)) { /* estrelinhas do escorregao */
        for (int i = 0; i < 3; i++)
            if (estudar_star(lx, ly, cx - 30 + i * 30, base - tall - 8, 7))
                px = rgb565(255, 206, 65);
    }
    if (lying) { /* Zzz subindo */
        for (int i = 0; i < 3; i++) {
            int zy = 78 - i * 14
                   - (int)(fabsf(sinf(t * 2.0f + i)) * 4.0f);
            if (text_hit("Z", 158 + i * 12, zy, 2 + i, lx, ly))
                px = rgb565(190, 210, 255);
        }
    }
    /* titulo pilula curta */
    {
        const char *title =
            b->mode == JQ_BRINCAR_ESPERANDO
                ? (b->raining ? "JOGA A BOLA!" : "VAMOS BRINCAR?")
            : b->mode == JQ_BRINCAR_LANCANDO ? "LA VAI!"
            : b->mode == JQ_BRINCAR_CORRENDO ? "PEGA LA!"
            : b->mode == JQ_BRINCAR_PEGOU ? "PEGOU!"
            : b->mode == JQ_BRINCAR_VOLTANDO
                ? (jq_brincar_slip(b) ? "ESCORREGOU!" : "TRAZ AQUI!")
            : b->mode == JQ_BRINCAR_ENTREGOU ? "BOA! +2"
            : b->mode == JQ_BRINCAR_CABO
                ? (b->cabo_hold ? "PUXA!" : "SEGURA A CORDA!")
            : b->mode == JQ_BRINCAR_CABO_FIM ? "SOLTOU! +2"
            : b->mode == JQ_BRINCAR_FRUTA_JOGO ? "PEGA A FRUTA!"
            : b->mode == JQ_BRINCAR_FRUTA_FIM ? "FIM DE JOGO! +6"
            : b->mode == JQ_BRINCAR_FESTA ? "QUE FARRA!"
            : b->recusa ? "AGORA NAO..." : "UFA, CANSEI!";
        int tw = (int)strlen(title) * 8 + 18;
        if (in_rrect(lx, ly, 116 - tw / 2, 18, 116 + tw / 2, 40, 10))
            px = rgb565(46, 30, 52);
        if (text_hit(title, 116, 24, 2, lx, ly))
            px = rgb565(255, 248, 238);
    }
    /* cartas (so esperando; na jogada somem) */
    if (b->mode == JQ_BRINCAR_ESPERANDO) {
        for (int i = 0; i < 3; i++) {
            int x0 = JQ_BRINCAR_CARD_X0 + i * JQ_BRINCAR_CARD_DX;
            int y0 = JQ_BRINCAR_CARD_Y;
            int ccx = x0 + JQ_BRINCAR_CARD_W / 2, ccy = y0 + 18;
            if (in_rrect(lx, ly, x0, y0, x0 + JQ_BRINCAR_CARD_W,
                         y0 + JQ_BRINCAR_CARD_H, 7))
                px = rgb565(255, 246, 230);
            if (in_rrect(lx, ly, x0, y0, x0 + JQ_BRINCAR_CARD_W,
                         y0 + JQ_BRINCAR_CARD_H, 7)
                && !in_rrect(lx, ly, x0 + 3, y0 + 3,
                             x0 + JQ_BRINCAR_CARD_W - 3,
                             y0 + JQ_BRINCAR_CARD_H - 3, 5))
                px = rgb565(226, 156, 46);
            if (i == JQ_BRINCAR_BOLA && !b->drag_ball) {
                uint16_t bc = brincar_ball(lx, ly, ccx, ccy, 12,
                                           b->raining);
                if (bc) px = bc;
            } else if (i == JQ_BRINCAR_CORDA) {
                if (fg_seg(lx, ly, ccx - 14, ccy + 10, ccx + 14,
                           ccy - 10, 3.0f))
                    px = ((lx + ly) / 4 & 1) ? rgb565(214, 170, 96)
                                             : rgb565(176, 128, 66);
                if (in_circle(lx, ly, ccx + 15, ccy - 11, 6))
                    px = rgb565(84, 140, 220);
                if (in_circle(lx, ly, ccx - 15, ccy + 11, 6))
                    px = rgb565(240, 84, 84);
            } else if (i == JQ_BRINCAR_FRUTA) {
                if (in_circle(lx, ly, ccx - 7, ccy + 5, 8)
                    || in_circle(lx, ly, ccx + 8, ccy + 6, 8)
                    || in_circle(lx, ly, ccx, ccy - 6, 9))
                    px = rgb565(96, 44, 128);
                if (in_circle(lx, ly, ccx - 3, ccy - 9, 3))
                    px = rgb565(196, 140, 220);
                if (in_rrect(lx, ly, ccx - 1, ccy - 18, ccx + 1, ccy - 14, 1))
                    px = rgb565(74, 128, 60);
            }
        }
    }
    /* voltar padrao */
    if (in_circle(lx, ly, 116, 214, 13)) px = rgb565(112, 98, 140);
    if (fg_seg(lx, ly, 121, 207, 111, 214, 2.4f)
        || fg_seg(lx, ly, 111, 214, 121, 221, 2.4f))
        px = rgb565(255, 248, 238);
    return px;
}

/* ---- cenas proprias de cuidado: desenho por codigo (cozinha/banheiro) ---- */
static int scene_text(const char *t, int cx, int y, int scale,
                      int lx, int ly, uint16_t *out) {
    int hit = text_hit_outline(t, cx, y, scale, lx, ly);
    if (!hit) return 0;
    *out = hit == 2 ? rgb565(255, 248, 235) : rgb565(52, 44, 58);
    return 1;
}
static int scene_dog(int lx, int ly, int dx, int dy, int span, uint16_t *out) {
    int tall = span + (int)(1.6f + 1.6f * sinf(s_t * 2.6f)); /* respirando */
    int top = dy + span - tall;
    if (lx < dx || lx >= dx + span || ly < top || ly >= top + tall) return 0;
    int sx = (lx - dx) * JQ_DOG_W / span;
    int sy = (ly - top) * JQ_DOG_W / tall;
    uint16_t fc;
    if (face_overlay(sx, sy, &fc)) { *out = fc; return 1; }
    uint8_t idx = DOG_PIX[s_dog][sy * JQ_DOG_W + sx];
    if (!idx) return 0;
    *out = DOG_PAL[s_dog][idx];
    return 1;
}
static int scene_heart(int lx, int ly, int cx, int cy, int r) {
    int dx = lx - cx, dy = ly - cy;
    return in_circle(lx, ly, cx - r / 2, cy, r / 2 + 1)
        || in_circle(lx, ly, cx + r / 2, cy, r / 2 + 1)
        || (dy >= 0 && dy <= r && (dx < 0 ? -dx : dx) <= r - dy);
}
static int scene_cross(int lx, int ly, int cx, int cy, int r) {
    int dx = lx - cx, dy = ly - cy;
    int ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy;
    return (ax <= r / 3 && ay <= r) || (ay <= r / 3 && ax <= r);
}

/* Fundo da cena Comer: cozinha de verdade (pedido do Ti, 27/12/2026).
 * Parede quente, azulejo, janela com luz, armario, prateleira com
 * potinhos, fogao com panela soltando vapor, geladeira e piso. */
static uint16_t kitchen_pixel(int lx, int ly) {
    uint16_t px = ly < 70 ? rgb565(250, 232, 196)
                : ly < 146 ? rgb565(246, 220, 178)
                           : rgb565(238, 206, 160);
    if (ly >= 102 && ly < 146) { /* azulejo da bancada */
        int tx = lx / 14, ty = (ly - 102) / 14;
        px = (lx % 14 == 0 || (ly - 102) % 14 == 0) ? rgb565(255, 248, 230)
             : ((tx + ty) & 1) ? rgb565(150, 205, 190)
                               : rgb565(190, 228, 210);
    }
    if (ly >= 146 && ly < 152) px = rgb565(146, 96, 58); /* bancada */
    if (ly >= 152 && ly < 202) { /* armarios sob a bancada */
        px = rgb565(120, 168, 150);
        if (lx % 38 < 2 || ly == 152 || ly == 200) px = rgb565(88, 132, 116);
        if (ly == 164 && lx % 38 >= 16 && lx % 38 <= 22)
            px = rgb565(255, 226, 140); /* puxadores */
    }
    if (ly >= 202) { /* piso de madeira */
        px = ((lx / 26) & 1) ? rgb565(176, 122, 76) : rgb565(196, 140, 88);
        if (lx % 26 == 0 || ly % 12 == 0) px = rgb565(146, 96, 58);
    }
    /* janela com luz, a direita */
    if (in_rrect(lx, ly, 172, 28, 222, 98, 7)) {
        px = rgb565(146, 96, 58);
        if (in_rrect(lx, ly, 178, 34, 216, 92, 5)) {
            px = ly < 68 ? rgb565(150, 210, 245) : rgb565(190, 232, 200);
            if (in_circle(lx, ly, 204, 50, 10)) px = rgb565(255, 236, 150);
            if (in_circle(lx, ly, 190, 84, 16) || in_circle(lx, ly, 212, 88, 14))
                px = rgb565(120, 196, 120);
            if (lx == 197 || ly == 63) px = rgb565(146, 96, 58);
        }
        if (lx < 184 || lx > 210) /* cortininha xadrez */
            px = ((lx / 5 + ly / 5) & 1) ? rgb565(226, 84, 84)
                                         : rgb565(255, 240, 220);
        if (ly >= 92) px = rgb565(120, 78, 46); /* peitoril */
    }
    if (in_circle(lx, ly, 197, 96, 7)) px = rgb565(90, 170, 90); /* vasinho */
    /* armario alto a esquerda */
    if (lx >= 8 && lx < 62 && ly >= 24 && ly < 66) {
        px = rgb565(170, 116, 70);
        if (lx == 8 || lx == 61 || ly == 24 || ly == 65 || lx == 34)
            px = rgb565(128, 84, 48);
        if ((lx >= 13 && lx < 30) || (lx >= 39 && lx < 56))
            if (ly >= 30 && ly < 60) px = rgb565(190, 134, 82);
        if ((lx == 30 || lx == 39) && ly >= 42 && ly <= 48)
            px = rgb565(255, 226, 140);
    }
    /* prateleira com potinhos */
    for (int i = 0; i < 3; i++) {
        int jx = 14 + i * 17;
        if (lx >= jx && lx < jx + 12 && ly >= 76 && ly < 94) {
            static const uint8_t JAR[3][3] = { {240, 170, 80},
                                               {220, 90, 90},
                                               {140, 200, 140} };
            px = rgb565(JAR[i][0], JAR[i][1], JAR[i][2]);
            if (ly < 80) px = rgb565(128, 84, 48); /* tampa */
            if (lx == jx + 2) px = rgb565(255, 248, 235); /* brilho */
        }
    }
    if (lx >= 8 && lx < 62 && ly >= 94 && ly < 99) px = rgb565(146, 96, 58);
    for (int i = 0; i < 3; i++) { /* utensilios pendurados */
        int ux = 18 + i * 16;
        if (lx == ux && ly >= 99 && ly < 116) px = rgb565(150, 150, 160);
        if (in_circle(lx, ly, ux, 120, 4)) px = rgb565(190, 190, 200);
    }
    /* fogao com panela e vapor, a esquerda */
    if (lx >= 6 && lx < 60 && ly >= 132 && ly < 202) {
        px = rgb565(240, 242, 245);
        if (ly < 140) px = rgb565(70, 70, 80);
        if (in_rrect(lx, ly, 14, 156, 52, 190, 5)) px = rgb565(52, 44, 58);
        if (in_rrect(lx, ly, 18, 160, 48, 186, 4)) px = rgb565(96, 84, 110);
        if (ly >= 144 && ly <= 148 && lx % 13 >= 5 && lx % 13 <= 8)
            px = rgb565(90, 90, 100); /* botoes */
    }
    if (lx >= 14 && lx < 52 && ly >= 114 && ly < 134) { /* panela */
        px = rgb565(120, 170, 215);
        if (ly < 119) px = rgb565(90, 140, 190);
        if (lx < 17 || lx >= 49) px = rgb565(70, 110, 160);
        if (in_circle(lx, ly, 33, 112, 4)) px = rgb565(52, 44, 58);
    }
    for (int i = 0; i < 2; i++) { /* vaporzinho subindo */
        int cx = 26 + i * 14 + (int)(3.0f * sinf(s_t * 3.0f + ly * 0.35f + i * 2.0f));
        int dx = lx - cx;
        if (ly >= 92 && ly < 112 && dx >= -1 && dx <= 1)
            px = rgb565(255, 252, 245);
    }
    /* geladeira a direita */
    if (in_rrect(lx, ly, 178, 104, 224, 204, 7)) {
        px = rgb565(160, 216, 200);
        if (lx < 183) px = rgb565(190, 236, 220); /* brilho */
        if (ly == 134) px = rgb565(110, 180, 164); /* freezer */
        if (lx >= 184 && lx <= 187 && ly >= 140 && ly <= 164)
            px = rgb565(90, 150, 136); /* puxador */
        if (lx >= 196 && lx < 216 && ly >= 146 && ly < 172)
            px = rgb565(255, 248, 235); /* recadinho */
        if (in_circle(lx, ly, 192, 118, 4)) px = rgb565(255, 106, 138);
        if (in_circle(lx, ly, 206, 124, 4)) px = rgb565(255, 200, 70);
        if (in_circle(lx, ly, 214, 112, 4)) px = rgb565(110, 180, 240);
        if (lx <= 179 || lx >= 222 || ly <= 105 || ly >= 202)
            px = rgb565(88, 156, 140); /* contorno */
    }
    return px;
}

/* Fundo da cena Banho: banheiro de verdade (pedido do Ti, 27/12/2026).
 * Azulejo, espelho, janela fosca, toalha, chuveiro pingando, pia e
 * piso quadriculado. */
static uint16_t bathroom_pixel(int lx, int ly) {
    int tx = lx / 16, ty = ly / 16;
    uint16_t px = (lx % 16 == 0 || ly % 16 == 0) ? rgb565(240, 252, 252)
                  : ((tx + ty) & 1) ? rgb565(168, 224, 232)
                                    : rgb565(200, 240, 244);
    if (ly < 22) px = rgb565(120, 196, 210); /* faixa do topo */
    if (ly >= 202) { /* piso quadriculado */
        int fx = lx / 15, fy = (ly - 202) / 15;
        px = ((fx + fy) & 1) ? rgb565(90, 180, 196) : rgb565(245, 252, 252);
        if (lx % 15 == 0 || (ly - 202) % 15 == 0) px = rgb565(190, 226, 232);
    }
    if (fg_ellipse_n(lx, ly, 116, 214, 64, 13) <= 1.0f) /* tapetinho */
        px = fg_ellipse_n(lx, ly, 116, 214, 64, 13) > 0.72f
                 ? rgb565(255, 150, 175) : rgb565(255, 196, 212);
    /* espelho a esquerda, com prateleira e vidrinhos */
    if (in_rrect(lx, ly, 12, 26, 58, 84, 12)) {
        px = rgb565(70, 160, 180);
        if (in_rrect(lx, ly, 16, 30, 54, 80, 10)) {
            px = rgb565(205, 242, 248);
            if (fg_seg(lx, ly, 22, 74, 44, 38, 3.0f) > 0.25f)
                px = rgb565(255, 255, 255); /* reflexo */
        }
    }
    for (int i = 0; i < 3; i++) {
        int bx = 18 + i * 14;
        if (lx >= bx && lx < bx + 9 && ly >= 74 && ly < 90) {
            static const uint8_t BOT[3][3] = { {255, 150, 175},
                                               {120, 210, 250},
                                               {170, 230, 160} };
            px = rgb565(BOT[i][0], BOT[i][1], BOT[i][2]);
            if (ly < 78) px = rgb565(90, 90, 100);
        }
    }
    if (lx >= 10 && lx < 60 && ly >= 90 && ly < 94) px = rgb565(70, 160, 180);
    /* janela fosca a direita */
    if (in_rrect(lx, ly, 174, 26, 222, 80, 7)) {
        px = rgb565(245, 250, 252);
        if (in_rrect(lx, ly, 180, 32, 216, 74, 5)) {
            px = rgb565(190, 232, 248);
            if (in_circle(lx, ly, 206, 44, s_care_scene.banho_cold ? 13 : 9))
                px = rgb565(255, 240, 170); /* sol forte no calor */
            if (lx == 198 || ly == 53) px = rgb565(245, 250, 252);
        }
        if (ly >= 74) px = rgb565(200, 226, 232);
    }
    if (in_circle(lx, ly, 188, 78, 6)) px = rgb565(90, 190, 120); /* plantinha */
    /* toalha pendurada a esquerda (ferramenta da etapa secar:
     * destacada com moldura dourada, esmaecida nas outras, fora
     * do varal enquanto arrasta) */
    if (lx >= 12 && lx < 56 && ly >= 104 && ly <= 106) px = rgb565(150, 150, 160);
    if (s_care_scene.banho_tool != JQ_BANHO_TOOL_TOALHA
        && in_rrect(lx, ly, 16, 106, 52, 150, 5)) {
        px = rgb565(255, 170, 195);
        if (lx >= 30 && lx < 38) px = rgb565(255, 205, 220); /* dobra */
        if (ly >= 140) px = ((lx / 6) & 1) ? rgb565(255, 255, 255)
                                           : rgb565(255, 120, 160);
        if (!jq_banho_tool_highlighted(&s_care_scene, JQ_BANHO_TOOL_TOALHA))
            px = dim565(px, 72);
    }
    if (jq_banho_tool_highlighted(&s_care_scene, JQ_BANHO_TOOL_TOALHA)
        && s_care_scene.banho_tool != JQ_BANHO_TOOL_TOALHA
        && in_rrect(lx, ly, 13, 103, 55, 153, 7)
        && !in_rrect(lx, ly, 16, 106, 52, 150, 5)
        && ((lx + ly) / 5) % 2 == 0)
        px = rgb565(255, 200, 70);
    /* chuveirinho a direita (ferramenta da etapa enxaguar:
     * destacado, esmaecido nas outras, fora do suporte enquanto
     * arrasta, ligado pela mangueira desenhada na cena) */
    if (lx >= 208 && lx <= 212 && ly >= 80 && ly < 126) px = rgb565(170, 180, 190);
    if (s_care_scene.banho_tool != JQ_BANHO_TOOL_CHUVEIRO) {
        int dim = !jq_banho_tool_highlighted(&s_care_scene,
                                             JQ_BANHO_TOOL_CHUVEIRO);
        if (ly >= 80 && ly <= 84 && lx >= 190 && lx <= 212)
            px = dim565(rgb565(170, 180, 190), dim ? 72 : 100);
        if (in_rrect(lx, ly, 178, 84, 204, 96, 6))
            px = dim565(rgb565(200, 210, 220), dim ? 72 : 100);
        if (ly >= 94 && ly <= 97 && lx >= 180 && lx <= 202)
            px = dim565(rgb565(140, 155, 170), dim ? 72 : 100);
        if (!dim)
            for (int i = 0; i < 4; i++) { /* gotinhas caindo */
                int dx = 183 + i * 6;
                int fall = (ly + (int)(s_t * 46.0f) + i * 7) % 13;
                if (lx == dx && ly >= 100 && ly < 152 && fall < 6)
                    px = rgb565(120, 205, 250);
            }
        if (!dim && in_rrect(lx, ly, 175, 81, 207, 100, 7)
            && !in_rrect(lx, ly, 178, 84, 204, 96, 6)
            && ((lx + ly) / 5) % 2 == 0)
            px = rgb565(255, 200, 70); /* moldura da etapa */
    }
    /* pia a esquerda, atras da banheirinha */
    if (fg_ellipse_n(lx, ly, 24, 162, 24, 11) <= 1.0f) {
        px = rgb565(250, 253, 255);
        if (fg_ellipse_n(lx, ly, 24, 162, 16, 7) <= 1.0f)
            px = rgb565(205, 232, 242);
    }
    if (lx >= 18 && lx < 30 && ly >= 168 && ly < 204) px = rgb565(235, 245, 250);
    if (fg_seg(lx, ly, 14, 158, 14, 144, 2.4f) > 0.25f
        || fg_seg(lx, ly, 14, 144, 26, 144, 2.4f) > 0.25f
        || fg_seg(lx, ly, 26, 144, 26, 152, 2.4f) > 0.25f)
        px = rgb565(170, 180, 190); /* torneira */
    return px;
}


/* ---- cardapio da cena Comer: 6 comidas em pixel, com mordida ---- */
static int in_tri(int lx, int ly, int x0, int y0, int x1, int y1,
                  int x2, int y2) {
    int d1 = (lx - x1) * (y0 - y1) - (x0 - x1) * (ly - y1);
    int d2 = (lx - x2) * (y1 - y2) - (x1 - x2) * (ly - y2);
    int d3 = (lx - x0) * (y2 - y0) - (x2 - x0) * (ly - y0);
    int neg = (d1 < 0) || (d2 < 0) || (d3 < 0);
    int pos = (d1 > 0) || (d2 > 0) || (d3 > 0);
    return !(neg && pos);
}
/* Centros dos entalhes de mordida, um por bocada, na ordem em que
 * ele ataca a comida. Dentro do entalhe nao pinta (aparece o prato). */
static const int FOOD_BITE[JQ_FOOD_COUNT][JQ_CARE_COMER_BOCADAS][3] = {
    { {80,184,12}, {94,174,12}, {108,165,12}, {124,157,12} }, /* torta */
    { {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },                 /* jabuticaba: somem */
    { {82,156,11}, {98,154,11}, {114,154,11}, {130,154,11} }, /* bolo */
    { {84,158,11}, {100,156,11}, {116,156,11}, {132,156,11} }, /* melancia */
    { {80,156,11}, {96,154,11}, {112,154,11}, {128,154,11} }, /* sanduiche */
    { {116,142,10}, {112,154,11}, {120,166,12}, {110,178,12} }, /* coxinha */
};
static uint16_t food_crumb(jq_food_t f) {
    static const uint8_t C[JQ_FOOD_COUNT][3] = {
        {240,190,110}, {90,50,120}, {245,150,70},
        {240,90,100}, {240,205,140}, {215,150,80} };
    return rgb565(C[f][0], C[f][1], C[f][2]);
}
/* Pinta a comida (com prato) em (lx,ly); 0 = nao pinta aqui. */
static int food_pixel_food(jq_food_t f, int bites, int lx, int ly,
                           uint16_t *out) {
    for (int i = 0; i < bites && i < JQ_CARE_COMER_BOCADAS; i++) {
        const int *b = FOOD_BITE[f][i];
        if (b[2] && in_circle(lx, ly, b[0], b[1], b[2])) return 0;
    }
    if (f == JQ_FOOD_JABUTICABA) {
        float bowl = fg_ellipse_n(lx, ly, 116, 186, 44, 16);
        if (bowl <= 1.0f) {
            *out = bowl > 0.82f ? rgb565(64, 120, 190)
                                : rgb565(120, 180, 235);
            if (ly < 180) *out = rgb565(150, 200, 245); /* borda */
        }
        static const int BERRY[12][2] = {
            {98,168},{110,168},{122,168},{134,168},
            {92,178},{104,178},{116,178},{128,178},{140,178},
            {104,188},{116,188},{128,188} };
        for (int i = bites * 3; i < 12; i++) { /* somem 3 por bocada */
            if (in_circle(lx, ly, BERRY[i][0] - 2, BERRY[i][1] - 2, 2)) {
                *out = rgb565(190, 170, 232); return 1;
            }
            if (in_circle(lx, ly, BERRY[i][0], BERRY[i][1], 7)) {
                *out = rgb565(56, 28, 82); return 1;
            }
        }
        return bowl <= 1.0f;
    }
    /* prato pras outras comidas */
    float plate = fg_ellipse_n(lx, ly, 116, 192, 48, 13);
    int on_plate = plate <= 1.0f;
    if (on_plate) *out = plate > 0.86f ? rgb565(180, 205, 230)
                                       : rgb565(248, 250, 252);
    switch (f) {
    case JQ_FOOD_TORTA: {
        if (fg_seg(lx, ly, 148, 140, 156, 130, 1.6f) > 0.25f) {
            *out = rgb565(90, 60, 40); return 1; /* cabinho da cereja */
        }
        if (in_circle(lx, ly, 146, 144, 8)) {
            *out = in_circle(lx, ly, 143, 141, 3) ? rgb565(255, 170, 180)
                                                  : rgb565(216, 40, 64);
            return 1;
        }
        if (!in_tri(lx, ly, 74, 188, 156, 146, 156, 192)) return on_plate;
        int top = 188 - (lx - 74) * 42 / 82;
        if (lx >= 148) *out = rgb565(196, 128, 62);        /* casca */
        else if (ly < top + 7) *out = rgb565(255, 214, 226); /* cobertura */
        else if (ly >= 184) *out = rgb565(222, 164, 92);   /* massa */
        else if (ly >= 170 && ly <= 177) *out = rgb565(255, 244, 214);
        else *out = rgb565(244, 120, 150);                 /* recheio */
        return 1;
    }
    case JQ_FOOD_BOLO: {
        if (in_tri(lx, ly, 128, 138, 140, 138, 134, 150)) {
            *out = rgb565(245, 130, 40); return 1; /* cenourinha */
        }
        if (in_circle(lx, ly, 130, 136, 4) || in_circle(lx, ly, 138, 136, 4)) {
            *out = rgb565(80, 190, 90); return 1;
        }
        if (lx < 76 || lx > 156 || ly < 150 || ly > 192) return on_plate;
        if (ly < 162 || in_circle(lx, ly, 92, 162, 6)
            || in_circle(lx, ly, 116, 164, 6)
            || in_circle(lx, ly, 140, 162, 6))
            *out = rgb565(96, 52, 36);                     /* cobertura */
        else if (ly > 186) *out = rgb565(214, 120, 52);    /* casquinha */
        else *out = rgb565(248, 156, 64);                  /* cenoura */
        return 1;
    }
    case JQ_FOOD_MELANCIA: {
        if (ly < 156) return on_plate;
        float n = fg_ellipse_n(lx, ly, 116, 156, 45, 38);
        if (n > 1.0f) return on_plate;
        if (n > 0.87f) *out = rgb565(46, 150, 76);         /* casca */
        else if (n > 0.79f) *out = rgb565(235, 248, 225);  /* parte branca */
        else {
            *out = rgb565(240, 72, 92);                    /* polpa */
            static const int SEED[7][2] = { {92,168},{108,164},{124,168},
                {140,164},{100,180},{116,178},{132,180} };
            for (int i = 0; i < 7; i++)
                if (in_circle(lx, ly, SEED[i][0], SEED[i][1], 2))
                    *out = rgb565(52, 36, 36);
        }
        return 1;
    }
    case JQ_FOOD_SANDUICHE: {
        if (lx < 74 || lx > 158 || ly < 148 || ly > 194) return on_plate;
        if (ly < 164) {                                    /* pao de cima */
            float dome = fg_ellipse_n(lx, ly, 116, 166, 44, 20);
            if (ly < 154 && dome > 1.0f) return on_plate;
            *out = ly < 154 ? rgb565(222, 164, 92) : rgb565(246, 214, 160);
        } else if (ly < 170) {                             /* alface */
            if ((lx / 8) % 2 == 0 && ly >= 168) return on_plate;
            *out = rgb565(110, 205, 100);
        } else if (ly < 176) *out = rgb565(232, 76, 66);   /* tomate */
        else if (ly < 182) {                               /* queijo */
            *out = rgb565(252, 200, 70);
            if (in_tri(lx, ly, 100, 182, 112, 182, 106, 190)
                || in_tri(lx, ly, 128, 182, 140, 182, 134, 190))
                *out = rgb565(252, 200, 70);
        } else if (ly < 188) *out = rgb565(246, 214, 160); /* pao */
        else *out = rgb565(222, 164, 92);
        return 1;
    }
    case JQ_FOOD_COXINHA: {
        int body = fg_ellipse_n(lx, ly, 116, 176, 34, 24) <= 1.0f
                || in_tri(lx, ly, 94, 170, 138, 170, 116, 136);
        if (!body) return on_plate;
        *out = rgb565(224, 156, 78);
        int hash = (lx * 37 + ly * 91) % 23;               /* crocante */
        if (hash == 0) *out = rgb565(180, 108, 48);
        else if (hash == 7) *out = rgb565(246, 196, 120);
        else if (hash == 13) *out = rgb565(90, 170, 80);   /* salsinha */
        if (lx < 96) *out = rgb565(200, 130, 62);          /* sombra */
        return 1;
    }
    default:
        return on_plate;
    }
}

static int food_pixel(int lx, int ly, uint16_t *out) {
    return food_pixel_food(s_care_scene.food, s_care_scene.progress,
                           lx, ly, out);
}
/* Comida em miniatura centrada em (cx,cy): reaproveita a arte
 * grande amostrando a grade canonica (centro 116,172) com escala
 * inv (2 = metade do tamanho, nos pratos; 3/2 arrastando). */
static int food_mini_pixel(jq_food_t f, int bites, int cx, int cy,
                           int inv_num, int inv_den, int lx, int ly,
                           uint16_t *out) {
    int kx = 116 + (lx - cx) * inv_num / inv_den;
    int ky = 172 + (ly - cy) * inv_num / inv_den;
    if (kx < 58 || kx > 174 || ky < 124 || ky > 212) return 0;
    return food_pixel_food(f, bites, kx, ky, out);
}


/* ---- cena Estudar interativa: sala de aula por codigo ---- */
/* Cabeca torta/cochilo por faixas: desloca cada linha da cabeca
 * (so soma/divisao inteira na caixa do sprite). Rotacao de verdade
 * custaria seno/cosseno por pixel; medido no simulador, a faixa
 * mantem o frame no mesmo patamar das outras cenas. */
static int estudar_dog(int lx, int ly, int dx, int dy, int span,
                       int tilt, uint16_t *out) {
    int tall = span + (int)(1.6f + 1.6f * sinf(s_t * 2.6f));
    int top = dy + span - tall;
    if (lx < dx - 14 || lx >= dx + span + 14 || ly < top || ly >= top + tall)
        return 0;
    int sy = (ly - top) * JQ_DOG_W / tall;
    int shift = sy < 92 ? tilt * (92 - sy) / 92 : 0;
    int sx = (lx - dx - shift) * JQ_DOG_W / span;
    if (sx < 0 || sx >= JQ_DOG_W) return 0;
    uint16_t fc;
    if (face_overlay(sx, sy, &fc)) { *out = fc; return 1; }
    uint8_t idx = DOG_PIX[s_dog][sy * JQ_DOG_W + sx];
    if (!idx) return 0;
    *out = DOG_PAL[s_dog][idx];
    return 1;
}
static int estudar_star(int lx, int ly, int cx, int cy, int r) {
    /* estrela de 5 pontas: leque de triangulos do centro pros
     * vertices alternados (ponta/raiz), sem sprite */
    static const float VX[10] = { 0.00f, 0.24f, 0.95f, 0.39f, 0.59f,
                                  0.00f, -0.59f, -0.39f, -0.95f, -0.24f };
    static const float VY[10] = { -1.00f, -0.32f, -0.31f, 0.13f, 0.81f,
                                  0.40f, 0.81f, 0.13f, -0.31f, -0.32f };
    for (int i = 0; i < 10; i++) {
        int j = (i + 1) % 10;
        if (in_tri(lx, ly, cx, cy,
                   cx + (int)(VX[i] * r), cy + (int)(VY[i] * r),
                   cx + (int)(VX[j] * r), cy + (int)(VY[j] * r)))
            return 1;
    }
    return 0;
}
static uint16_t estudar_color(int c) {
    static const uint8_t COL[5][3] = {
        {232, 72, 72}, {80, 150, 240}, {250, 200, 60},
        {80, 200, 110}, {250, 130, 175} };
    return rgb565(COL[c][0], COL[c][1], COL[c][2]);
}
static const char *const ESTUDAR_CORES[5] = {
    "VERMELHO", "AZUL", "AMARELO", "VERDE", "ROSA" };
static const char *const ESTUDAR_PALAVRAS[5] = {
    "ARVORE", "BOLA", "CASA", "DADO", "ESTRELA" };

/* Figura por codigo centrada em (cx,cy), raio r:
 * 0 estrela, 1 coracao, 2 osso, 3 bola, 4 casa. */
static int estudar_figure(int fig, int lx, int ly, int cx, int cy,
                          int r, uint16_t *out) {
    switch (fig) {
    case 0:
        if (!estudar_star(lx, ly, cx, cy, r)) return 0;
        *out = rgb565(250, 200, 60); return 1;
    case 1:
        if (!scene_heart(lx, ly, cx, cy - r / 3, r)) return 0;
        *out = rgb565(250, 110, 145); return 1;
    case 2: { /* osso deitado */
        int dx = lx - cx, dy = ly - cy;
        int bone = (dx >= -r && dx <= r && dy >= -r / 4 && dy <= r / 4)
            || in_circle(lx, ly, cx - r, cy - r / 3, r / 2)
            || in_circle(lx, ly, cx - r, cy + r / 3, r / 2)
            || in_circle(lx, ly, cx + r, cy - r / 3, r / 2)
            || in_circle(lx, ly, cx + r, cy + r / 3, r / 2);
        if (!bone) return 0;
        *out = rgb565(255, 248, 235); return 1;
    }
    case 3: /* bola azul com costura */
        if (!in_circle(lx, ly, cx, cy, r)) return 0;
        *out = (lx == cx || ly == cy) ? rgb565(220, 240, 255)
              : in_circle(lx, ly, cx - r / 3, cy - r / 3, r / 5 + 1)
                    ? rgb565(255, 255, 255) : rgb565(90, 170, 240);
        return 1;
    default: /* casa */
        if (in_tri(lx, ly, cx - r, cy - r / 4, cx + r, cy - r / 4,
                   cx, cy - r)) {
            *out = rgb565(226, 84, 84); return 1;
        }
        if (lx >= cx - r * 3 / 4 && lx <= cx + r * 3 / 4
            && ly >= cy - r / 4 && ly <= cy + r) {
            *out = (lx >= cx - r / 4 && lx <= cx + r / 4 && ly >= cy + r / 4)
                       ? rgb565(120, 78, 46) : rgb565(252, 226, 170);
            return 1;
        }
        return 0;
    }
}
/* Letra grossa A..E por segmentos (fonte 3x5 nao distingue B/D),
 * caixa de 2r x 2r centrada em (cx,cy). */
static int estudar_letter(int letter, int lx, int ly, int cx, int cy,
                          int r, uint16_t *out) {
    float w = r * 0.34f;
    int x0 = cx - r, x1 = cx + r, y0 = cy - r, y1 = cy + r, ym = cy;
    int hit = 0;
    switch (letter) {
    case 0: /* A */
        hit = fg_seg(lx, ly, x0, y1, cx, y0, w) > 0.25f
           || fg_seg(lx, ly, cx, y0, x1, y1, w) > 0.25f
           || fg_seg(lx, ly, cx - r / 2, ym + r / 4, cx + r / 2,
                     ym + r / 4, w) > 0.25f;
        break;
    case 1: /* B */
        hit = fg_seg(lx, ly, x0, y0, x0, y1, w) > 0.25f
           || fg_seg(lx, ly, x0, y0, cx + r / 2, y0, w) > 0.25f
           || fg_seg(lx, ly, cx + r / 2, y0, x1, ym - r / 2, w) > 0.25f
           || fg_seg(lx, ly, x1, ym - r / 2, cx + r / 2, ym, w) > 0.25f
           || fg_seg(lx, ly, x0, ym, cx + r / 2, ym, w) > 0.25f
           || fg_seg(lx, ly, cx + r / 2, ym, x1, ym + r / 2, w) > 0.25f
           || fg_seg(lx, ly, x1, ym + r / 2, cx + r / 2, y1, w) > 0.25f
           || fg_seg(lx, ly, x0, y1, cx + r / 2, y1, w) > 0.25f;
        break;
    case 2: /* C */
        hit = fg_seg(lx, ly, x1, y0 + r / 3, cx, y0, w) > 0.25f
           || fg_seg(lx, ly, cx, y0, x0, ym, w) > 0.25f
           || fg_seg(lx, ly, x0, ym, cx, y1, w) > 0.25f
           || fg_seg(lx, ly, cx, y1, x1, y1 - r / 3, w) > 0.25f;
        break;
    case 3: /* D */
        hit = fg_seg(lx, ly, x0, y0, x0, y1, w) > 0.25f
           || fg_seg(lx, ly, x0, y0, cx + r / 3, y0, w) > 0.25f
           || fg_seg(lx, ly, cx + r / 3, y0, x1, ym, w) > 0.25f
           || fg_seg(lx, ly, x1, ym, cx + r / 3, y1, w) > 0.25f
           || fg_seg(lx, ly, x0, y1, cx + r / 3, y1, w) > 0.25f;
        break;
    default: /* E */
        hit = fg_seg(lx, ly, x0, y0, x0, y1, w) > 0.25f
           || fg_seg(lx, ly, x0, y0, x1, y0, w) > 0.25f
           || fg_seg(lx, ly, x0, ym, cx + r / 2, ym, w) > 0.25f
           || fg_seg(lx, ly, x0, y1, x1, y1, w) > 0.25f;
        break;
    }
    if (!hit) return 0;
    *out = rgb565(255, 226, 140);
    return 1;
}
/* Desenho da palavra do ABC: arvore, bola, casa, dado, estrela. */
static int estudar_word_art(int letter, int lx, int ly, int cx, int cy,
                            uint16_t *out) {
    if (letter == 0) { /* arvore */
        if (lx >= cx - 3 && lx <= cx + 3 && ly >= cy + 2 && ly <= cy + 14) {
            *out = rgb565(146, 96, 58); return 1;
        }
        if (in_circle(lx, ly, cx, cy - 6, 12)
            || in_circle(lx, ly, cx - 9, cy + 1, 8)
            || in_circle(lx, ly, cx + 9, cy + 1, 8)) {
            *out = rgb565(80, 190, 100); return 1;
        }
        return 0;
    }
    if (letter == 3) { /* dado */
        if (!in_rrect(lx, ly, cx - 12, cy - 12, cx + 12, cy + 12, 5))
            return 0;
        *out = rgb565(255, 248, 235);
        static const int PIP[5][2] = { {-6,-6},{6,-6},{0,0},{-6,6},{6,6} };
        for (int i = 0; i < 5; i++)
            if (in_circle(lx, ly, cx + PIP[i][0], cy + PIP[i][1], 3))
                *out = rgb565(52, 44, 58);
        return 1;
    }
    return estudar_figure(letter == 1 ? 3 : letter == 2 ? 4 : 0,
                          lx, ly, cx, cy, 13, out);
}

/* Fundo: sala de aula (parede, barrado, piso, janela, cartaz ABC,
 * relogio, livros e globo), no molde da cozinha/banheiro. */
static uint16_t classroom_pixel(int lx, int ly) {
    uint16_t px = ly < 104 ? rgb565(250, 232, 196)
                : ly < 150 ? rgb565(150, 205, 190)
                           : rgb565(196, 140, 88);
    if (ly >= 104 && ly < 150 && lx % 18 == 0)
        px = rgb565(120, 178, 164); /* barrado */
    if (ly >= 100 && ly < 104) px = rgb565(146, 96, 58);
    if (ly >= 150) { /* piso de madeira */
        px = ((lx / 30 + (ly - 150) / 16) & 1) ? rgb565(186, 130, 82)
                                               : rgb565(204, 150, 96);
        if (lx % 30 == 0 || (ly - 150) % 16 == 0)
            px = rgb565(150, 100, 60);
    }
    /* janela a esquerda, com sol e verde */
    if (in_rrect(lx, ly, 8, 34, 34, 92, 5)) {
        px = rgb565(146, 96, 58);
        if (in_rrect(lx, ly, 12, 38, 30, 88, 4)) {
            px = ly < 66 ? rgb565(150, 210, 245) : rgb565(170, 228, 180);
            if (in_circle(lx, ly, 25, 47, 6)) px = rgb565(255, 236, 150);
            if (in_circle(lx, ly, 16, 84, 9) || in_circle(lx, ly, 28, 86, 8))
                px = rgb565(110, 196, 115);
            if (lx == 21 || ly == 63) px = rgb565(146, 96, 58);
        }
    }
    /* cartaz ABC */
    if (in_rrect(lx, ly, 10, 110, 44, 132, 4)) {
        px = rgb565(255, 248, 235);
        if (text_hit("ABC", 27, 116, 2, lx, ly)) px = rgb565(226, 84, 84);
    }
    /* relogio a direita */
    if (in_circle(lx, ly, 208, 52, 13)) {
        px = in_circle(lx, ly, 208, 52, 10) ? rgb565(255, 248, 235)
                                            : rgb565(146, 96, 58);
        if (fg_seg(lx, ly, 208, 52, 208, 45, 1.6f) > 0.25f
            || fg_seg(lx, ly, 208, 52, 213, 55, 1.6f) > 0.25f)
            px = rgb565(52, 44, 58);
    }
    /* prateleira com livros e globo */
    if (lx >= 184 && lx <= 224 && ly >= 94 && ly < 98)
        px = rgb565(146, 96, 58);
    for (int i = 0; i < 3; i++) {
        int bx = 188 + i * 7;
        if (lx >= bx && lx < bx + 5 && ly >= 78 && ly < 94) {
            static const uint8_t BK[3][3] = { {226,84,84},
                                              {80,150,240},
                                              {250,180,60} };
            px = rgb565(BK[i][0], BK[i][1], BK[i][2]);
        }
    }
    if (in_circle(lx, ly, 218, 84, 9)) {
        px = rgb565(110, 190, 235);
        if (in_circle(lx, ly, 214, 80, 4) || in_circle(lx, ly, 222, 88, 4))
            px = rgb565(110, 205, 130);
    }
    if (lx >= 216 && lx <= 220 && ly >= 92 && ly < 96)
        px = rgb565(120, 84, 48);
    /* lousa com moldura e giz */
    if (in_rrect(lx, ly, 38, 30, 194, 86, 6)) {
        px = rgb565(146, 96, 58);
        if (in_rrect(lx, ly, 43, 35, 189, 81, 4))
            px = rgb565(38, 96, 72);
        if (lx >= 150 && lx <= 162 && ly >= 82 && ly <= 84)
            px = rgb565(255, 248, 235); /* giz na canaleta */
    }
    return px;
}

static uint16_t estudar_pixel(int lx, int ly) {
    const uint16_t WHITE = rgb565(255, 248, 235), DARK = rgb565(52, 44, 58),
                   GOLD = rgb565(255, 226, 140),
                   GREEN = rgb565(110, 220, 140);
    jq_estudar_t *e = &s_estudar;
    uint16_t px = classroom_pixel(lx, ly);
    uint16_t out;
    int mode = e->open_mode;
    int hit = e->hit_ms >= 0, wrong = e->wrong_ms >= 0;

    /* titulo em pilula no topo */
    const char *title = mode == JQ_ESTUDAR_ABRE_CANSADO ? "SONINHO.."
        : mode == JQ_ESTUDAR_ABRE_CHEIA ? "CABECA CHEIA"
        : mode == JQ_ESTUDAR_ABRE_SELO ? jq_estudar_praise(e->nota)
        : hit ? "ISSO!" : wrong ? "DE NOVO!"
        : e->materia == JQ_MATERIA_CONTAS ? "QUANTO DA?"
        : e->materia == JQ_MATERIA_CORES ? "QUE COR?"
        : e->materia == JQ_MATERIA_FIGURA ? "ACHA O IGUAL"
                                          : "QUE LETRA?";
    int tw = (int)strlen(title) * 8 + 14;
    if (in_rrect(lx, ly, 116 - tw / 2, 8, 116 + tw / 2, 26, 9)) px = DARK;
    if (text_hit(title, 116, 12, 2, lx, ly))
        px = hit || mode == JQ_ESTUDAR_ABRE_SELO ? GREEN
           : wrong ? GOLD : WHITE;

    /* conteudo da lousa */
    if (mode == JQ_ESTUDAR_ABRE_CANSADO) {
        if (text_hit("AMANHA A", 116, 44, 2, lx, ly)) px = WHITE;
        if (text_hit("GENTE VE", 116, 60, 2, lx, ly)) px = WHITE;
    } else if (mode == JQ_ESTUDAR_ABRE_CHEIA) {
        if (text_hit("UFA! CHEGA", 116, 44, 2, lx, ly)) px = WHITE;
        if (text_hit("POR AGORA", 116, 60, 2, lx, ly)) px = WHITE;
    } else if (mode == JQ_ESTUDAR_ABRE_SELO) {
        if (text_hit("NOTA", 66, 48, 2, lx, ly)) px = WHITE;
        if (num_hit(jq_estudar_nota_shown(e), 116, 40, 5, lx, ly))
            px = GOLD;
        if (text_hit("+20", 166, 48, 2, lx, ly)) px = WHITE;
        int lit = jq_estudar_stars_lit(e);
        for (int i = 0; i < 3; i++) {
            int cy = 66 - (i < lit && e->nota_ms < JQ_ESTUDAR_NOTA_MS
                               ? (int)(3.0f * fabsf(sinf(s_t * 9.0f + i)))
                               : 0);
            if (estudar_star(lx, ly, 92 + i * 24, cy, 9))
                px = i < lit ? rgb565(250, 200, 60)
                             : rgb565(28, 70, 54);
        }
    } else {
        /* pontinhos de progresso (giz) */
        for (int i = 0; i < JQ_ESTUDAR_PERGUNTAS; i++) {
            int cx = 92 + i * 12;
            if (in_circle(lx, ly, cx, 76, 3))
                px = i < e->question || (hit && i == e->question)
                         ? GOLD
                     : i == e->question ? WHITE
                                        : rgb565(28, 70, 54);
        }
        int landed = hit && e->hit_ms >= 480; /* resposta pousou */
        if (e->materia == JQ_MATERIA_CONTAS) {
            /* jabuticabas pra contar sobre cada parcela */
            for (int side = 0; side < 2; side++) {
                int n = side ? e->b : e->a;
                int cx = side ? 112 : 66;
                for (int i = 0; i < n; i++) {
                    int bx = cx + (i - (n - 1) / 2) * 11
                           - ((n % 2 == 0) ? 5 : 0);
                    if (in_circle(lx, ly, bx - 2, 42, 2))
                        px = rgb565(190, 170, 232);
                    else if (in_circle(lx, ly, bx, 44, 5))
                        px = rgb565(120, 80, 190);
                }
            }
            if (num_hit(e->a, 66, 52, 4, lx, ly)) px = WHITE;
            if (num_hit(e->b, 112, 52, 4, lx, ly)) px = WHITE;
            int dx = lx - 89, dy = ly - 62; /* + */
            if ((dx >= -6 && dx <= 6 && dy >= -1 && dy <= 1)
                || (dy >= -6 && dy <= 6 && dx >= -1 && dx <= 1))
                px = GOLD;
            dx = lx - 136; dy = ly - 62;    /* = por retangulos */
            if (dx >= -7 && dx <= 7 && (dy == -3 || dy == 3
                                        || dy == -2 || dy == 2))
                px = WHITE;
            if (landed) {
                if (num_hit(e->target, 164, 52, 4, lx, ly)) px = GREEN;
            } else if (text_hit("?", 164, 52, 4, lx, ly)) px = GOLD;
        } else if (e->materia == JQ_MATERIA_CORES) {
            if (in_rrect(lx, ly, 52, 38, 92, 70, 5)) px = WHITE;
            /* mancha de tinta irregular */
            if (in_circle(lx, ly, 72, 54, 13)
                || in_circle(lx, ly, 62, 47, 8)
                || in_circle(lx, ly, 82, 60, 9)
                || in_circle(lx, ly, 64, 62, 7))
                px = estudar_color(e->target);
            if (text_hit(ESTUDAR_CORES[e->target], 142, 50, 2, lx, ly))
                px = WHITE;
        } else if (e->materia == JQ_MATERIA_FIGURA) {
            if (in_rrect(lx, ly, 98, 36, 134, 72, 7)
                && !in_rrect(lx, ly, 101, 39, 131, 69, 6))
                px = landed ? GREEN : WHITE; /* moldura */
            if (estudar_figure(e->target, lx, ly, 116, 54, 13, &out))
                px = out;
        } else { /* ABC */
            if (estudar_letter(e->target, lx, ly, 66, 56, 15, &out))
                px = out;
            if (estudar_word_art(e->target, lx, ly, 104, 54, &out))
                px = out;
            if (text_hit("DE", 148, 44, 2, lx, ly)) px = WHITE;
            if (text_hit(ESTUDAR_PALAVRAS[e->target], 148, 58, 2, lx, ly))
                px = WHITE;
        }
    }

    /* Juquinha na mesinha: pulinhos no acerto, cabeca torta no
     * erro, descendo pro caderno no cochilo */
    int dog_dx = 72, dog_dy = 76, tilt = 0;
    if (hit) dog_dy -= (int)(5.0f * fabsf(sinf(e->hit_ms * 0.0105f)));
    if (wrong) {
        float k = e->wrong_ms / (float)JQ_ESTUDAR_ERRO_MS;
        float env = k < 0.27f ? k / 0.27f : k > 0.75f
                        ? (1.0f - k) / 0.25f : 1.0f;
        tilt = (int)(11.0f * env);
    }
    if (mode == JQ_ESTUDAR_ABRE_CANSADO) {
        float k = (s_t - s_estudar_open_t) / 1.0f;
        if (k > 1.0f) k = 1.0f;
        if (k < 0.0f) k = 0.0f;
        dog_dy += (int)(14.0f * k);
        tilt = (int)(13.0f * k);
    }
    if (estudar_dog(lx, ly, dog_dx, dog_dy, 88, tilt, &out)) px = out;
    if (wrong && text_hit("?", 172, 96, 3, lx, ly)) px = DARK;
    if (mode == JQ_ESTUDAR_ABRE_CANSADO) { /* Z subindo em laco */
        for (int i = 0; i < 3; i++) {
            float k = fmodf(s_t * 0.45f + i / 3.0f, 1.0f);
            int zx = 158 + (int)(8.0f * k), zy = 118 - (int)(34.0f * k);
            if (text_hit("Z", zx, zy, 1 + i, lx, ly))
                px = rgb565(120, 130, 220);
        }
    }
    if (mode == JQ_ESTUDAR_ABRE_CHEIA) {
        /* rabisco girando + gota escorrendo */
        float a = s_t * 3.2f;
        for (int i = 0; i < 3; i++) {
            float a0 = a + i * 2.1f, a1 = a0 + 1.5f;
            if (fg_seg(lx, ly, 172 + 10.0f * cosf(a0),
                       104 + 10.0f * sinf(a0),
                       172 + 10.0f * cosf(a1),
                       104 + 10.0f * sinf(a1), 1.8f) > 0.25f)
                px = DARK;
        }
        int gy = 96 + (int)(fmodf(s_t * 22.0f, 26.0f));
        if (in_circle(lx, ly, 58, gy, 4)
            || in_tri(lx, ly, 54, gy, 62, gy, 58, gy - 9))
            px = rgb565(120, 200, 250);
    }

    /* mesinha, caderno aberto e lapis */
    if (lx >= 34 && lx <= 198 && ly >= 146 && ly <= 154)
        px = ly <= 148 ? rgb565(196, 140, 88) : rgb565(150, 100, 60);
    if (lx >= 46 && lx <= 54 && ly > 154 && ly <= 196)
        px = rgb565(130, 86, 50);
    if (lx >= 178 && lx <= 186 && ly > 154 && ly <= 196)
        px = rgb565(130, 86, 50);
    if (in_rrect(lx, ly, 84, 134, 148, 150, 4)) {
        px = rgb565(90, 140, 220);
        if (in_rrect(lx, ly, 88, 137, 144, 147, 3)) px = WHITE;
        if (lx == 116) px = rgb565(170, 190, 220);
        if ((ly == 141 || ly == 145) && lx > 92 && lx < 140
            && lx != 116)
            px = rgb565(150, 170, 200); /* linhas do caderno */
    }
    if (lx >= 154 && lx <= 184 && ly >= 142 && ly <= 147) {
        px = rgb565(250, 200, 60); /* lapis */
        if (lx >= 180) px = rgb565(250, 150, 170); /* borracha */
        if (lx <= 156) px = rgb565(240, 220, 190);
    }

    /* faixa de baixo: cartas ou banner da recusa/selo */
    if (mode != JQ_ESTUDAR_ABRE_LICAO) {
        const char *banner = mode == JQ_ESTUDAR_ABRE_SELO
                                 ? "TOQUE PRA VOLTAR"
                             : mode == JQ_ESTUDAR_ABRE_CANSADO
                                 ? "HORA DE DORMIR" : "DEIXA DESCANSAR";
        if (in_rrect(lx, ly, 40, 164, 192, 196, 9)) px = DARK;
        if (text_hit(banner, 116, 175, 2, lx, ly)) px = WHITE;
    } else {
        for (int i = 0; i < JQ_ESTUDAR_CARTAS; i++) {
            int x = JQ_ESTUDAR_CARD_X0 + i * JQ_ESTUDAR_CARD_DX;
            int y = JQ_ESTUDAR_CARD_Y;
            if (wrong && e->selected == i && e->wrong_ms < 500)
                x += (int)(3.0f * sinf(e->wrong_ms * 0.09f));
            int disabled = (e->disabled_mask & (1 << i)) != 0;
            int chosen = hit && e->selected == i;
            if (!in_rrect(lx, ly, x, y, x + JQ_ESTUDAR_CARD_W - 1,
                          y + JQ_ESTUDAR_CARD_H - 1, 8))
                continue;
            int inner = in_rrect(lx, ly, x + 3, y + 3,
                                 x + JQ_ESTUDAR_CARD_W - 4,
                                 y + JQ_ESTUDAR_CARD_H - 4, 6);
            px = !inner ? (chosen ? GREEN
                           : disabled ? rgb565(240, 170, 140) : GOLD)
                 : chosen ? rgb565(46, 130, 76) : DARK;
            int cx = x + JQ_ESTUDAR_CARD_W / 2, cy = y + JQ_ESTUDAR_CARD_H / 2;
            uint16_t content = WHITE;
            int has = 0;
            if (e->materia == JQ_MATERIA_CONTAS)
                has = num_hit(e->opt[i], cx, cy - 10, 4, lx, ly);
            else if (e->materia == JQ_MATERIA_CORES) {
                has = in_circle(lx, ly, cx, cy, 12);
                content = estudar_color(e->opt[i]);
            } else if (e->materia == JQ_MATERIA_FIGURA)
                has = estudar_figure(e->opt[i], lx, ly, cx, cy, 12,
                                     &content);
            else
                has = estudar_letter(e->opt[i], lx, ly, cx, cy, 12,
                                     &content)
                      && (content = WHITE, 1);
            if (has) px = disabled ? dim565(content, 45) : content;
            if (disabled && inner) px = blend565(px, rgb565(90, 80, 90), 35);
        }
        /* resposta voando da carta ate a lousa em arco (0,48 s) */
        if (hit && e->hit_ms < 480 && e->selected >= 0) {
            float k = e->hit_ms / 480.0f;
            int x0 = jq_estudar_card_cx(e->selected);
            int y0 = JQ_ESTUDAR_CARD_Y + JQ_ESTUDAR_CARD_H / 2;
            int x1 = e->materia == JQ_MATERIA_CONTAS ? 164
                   : e->materia == JQ_MATERIA_CORES ? 72
                   : e->materia == JQ_MATERIA_FIGURA ? 116 : 66;
            int y1 = e->materia == JQ_MATERIA_CONTAS ? 62 : 56;
            int fx = x0 + (int)((x1 - x0) * k);
            int fy = y0 + (int)((y1 - y0) * k - 34.0f * sinf(3.14159f * k));
            int r = 12 - (int)(4.0f * k);
            if (e->materia == JQ_MATERIA_CONTAS) {
                if (num_hit(e->target, fx, fy - 8, 3, lx, ly)) px = GREEN;
            } else if (e->materia == JQ_MATERIA_CORES) {
                if (in_circle(lx, ly, fx, fy, r))
                    px = estudar_color(e->target);
            } else if (e->materia == JQ_MATERIA_FIGURA) {
                if (estudar_figure(e->target, lx, ly, fx, fy, r, &out))
                    px = out;
            } else if (estudar_letter(e->target, lx, ly, fx, fy, r, &out)) {
                px = GOLD;
            }
        }
        if (hit) { /* +4 e coracoes subindo */
            float k = e->hit_ms / (float)JQ_ESTUDAR_ACERTO_MS;
            int py = 118 - (int)(26.0f * k);
            if (text_hit("+4", 188, py, 2, lx, ly)) px = GREEN;
            for (int i = 0; i < 2; i++) {
                int hx = i ? 176 : 56;
                int hy = 132 - (int)(44.0f * k) - i * 10;
                if (scene_heart(lx, ly, hx, hy, 6))
                    px = rgb565(255, 106, 138);
            }
        }
    }
    /* anel branco abrindo no dedo */
    if (e->touch_ms >= 0) {
        float k = e->touch_ms / 240.0f;
        if (fg_ring(lx, ly, e->touch_x, e->touch_y, 4.0f + 13.0f * k,
                    2.0f) > 0.25f)
            px = blend565(px, WHITE, (int)(90.0f * (1.0f - k)));
    }
    /* voltar padrao */
    if (in_circle(lx, ly, 116, 214, 11)) {
        int dx = lx - 116, dy = ly - 214, ay = dy < 0 ? -dy : dy;
        return (ay <= 1 && dx >= -5 && dx <= 5)
            || (dx - ay >= -5 && dx - ay <= -4 && ay <= 4) ? WHITE : DARK;
    }
    return px;
}

/* ---- cena Saude e vacina: consultorio por codigo ---- */
static int saude_tool_pixel(int tool, int cx, int cy, int big,
                            int lx, int ly, uint16_t *out) {
    int r = big ? 17 : 13;
    if (tool == JQ_SAUDE_TOOL_TERMOMETRO) {
        /* tubo inclinado com coluna vermelha e bulbo */
        if (fg_seg(lx, ly, cx - r, cy + r, cx + r, cy - r,
                   big ? 4.2f : 3.4f) > 0.25f) {
            *out = rgb565(235, 245, 250);
            if (fg_seg(lx, ly, cx - r, cy + r, cx, cy,
                       big ? 2.0f : 1.6f) > 0.25f)
                *out = rgb565(230, 60, 60);
            return 1;
        }
        if (in_circle(lx, ly, cx - r, cy + r, big ? 6 : 5)) {
            *out = rgb565(230, 60, 60); return 1;
        }
        return 0;
    }
    if (tool == JQ_SAUDE_TOOL_COLHER) {
        if (fg_seg(lx, ly, cx - r, cy + r, cx + r / 3, cy - r / 3,
                   big ? 3.4f : 2.6f) > 0.25f) {
            *out = rgb565(200, 208, 220); return 1;
        }
        if (fg_ellipse_n(lx, ly, cx + r / 2, cy - r / 2,
                         big ? 11 : 9, big ? 8 : 6) <= 1.0f) {
            *out = rgb565(240, 110, 150); /* remedio rosinha */
            if (fg_ellipse_n(lx, ly, cx + r / 2 - 3, cy - r / 2 - 2,
                             3, 2) <= 1.0f)
                *out = rgb565(255, 190, 210);
            return 1;
        }
        return 0;
    }
    /* carimbo de vacina: cabo, corpo e estrela (sem agulha) */
    if (lx >= cx - 4 && lx <= cx + 4 && ly >= cy - r && ly <= cy - 2) {
        *out = rgb565(146, 96, 58); return 1;
    }
    if (in_circle(lx, ly, cx, cy - r - 2, big ? 7 : 6)) {
        *out = rgb565(196, 130, 80); return 1;
    }
    if (in_rrect(lx, ly, cx - r, cy - 2, cx + r, cy + r - 4, 4)) {
        *out = rgb565(80, 190, 120);
        if (estudar_star(lx, ly, cx, cy + r / 3, big ? 9 : 7))
            *out = rgb565(255, 248, 235);
        return 1;
    }
    if (lx >= cx - r && lx <= cx + r && ly > cy + r - 4 && ly <= cy + r) {
        *out = rgb565(52, 140, 90); return 1;
    }
    return 0;
}
static uint16_t saude_pixel(int lx, int ly) {
    const uint16_t WHITE = rgb565(255, 248, 235), DARK = rgb565(52, 44, 58),
                   GOLD = rgb565(255, 226, 140),
                   GREEN = rgb565(110, 220, 140),
                   RED = rgb565(226, 62, 70);
    jq_saude_t *e = &s_saude;
    int32_t today = saude_today();
    int expired = jq_saude_expired(e, today);
    int ill = e->sv.illness;
    uint16_t out;
    /* consultorio: parede clara, azulejo, piso xadrez */
    uint16_t px = ly < 104 ? rgb565(214, 238, 246)
                : ly < 150 ? rgb565(168, 214, 230)
                           : ((lx / 18 + ly / 18) & 1)
                                 ? rgb565(226, 220, 204)
                                 : rgb565(198, 192, 176);
    if (ly >= 104 && ly < 150 && (lx % 18 == 0 || ly % 18 == 0))
        px = rgb565(140, 190, 210);
    if (ly >= 100 && ly < 104) px = rgb565(120, 180, 200);
    /* cruz vermelha a esquerda, osso a direita */
    if (in_rrect(lx, ly, 10, 48, 40, 84, 6)) {
        px = WHITE;
        if (scene_cross(lx, ly, 25, 66, 11)) px = RED;
    }
    if (in_rrect(lx, ly, 193, 48, 223, 84, 6)) {
        px = rgb565(252, 238, 196);
        if (estudar_figure(2, lx, ly, 208, 66, 11, &out)) px = out;
    }
    /* balanca a direita */
    if (in_rrect(lx, ly, 192, 124, 224, 150, 6)) {
        px = rgb565(120, 205, 190);
        if (in_circle(lx, ly, 208, 134, 9)) {
            px = WHITE;
            if (fg_seg(lx, ly, 208, 134, 213, 129, 1.6f) > 0.25f)
                px = RED;
        }
    }
    /* quadro da vacina com data e validade */
    if (in_rrect(lx, ly, 52, 28, 180, 76, 7)) {
        px = rgb565(146, 96, 58);
        if (in_rrect(lx, ly, 56, 32, 176, 72, 5))
            px = expired ? rgb565(252, 226, 190) : WHITE;
        if (text_hit("VACINA", 96, 37, 2, lx, ly))
            px = rgb565(60, 130, 190);
        static const char *const MES[12] = {
            "JAN","FEV","MAR","ABR","MAI","JUN",
            "JUL","AGO","SET","OUT","NOV","DEZ" };
        char l1[24], l2[24];
        if (e->sv.vac_day > 0) {
            int y1, m1, d1, y2, m2, d2;
            jq_saude_civil(e->sv.vac_day, &y1, &m1, &d1);
            jq_saude_civil(e->sv.vac_day + JQ_SAUDE_VAC_DAYS,
                           &y2, &m2, &d2);
            snprintf(l1, sizeof l1, "TOMOU %d %s", d1, MES[m1 - 1]);
            snprintf(l2, sizeof l2, expired ? "VENCEU %d %s"
                                           : "VALE %d %s",
                     d2, MES[m2 - 1]);
        } else if (e->sv.vac_day < 0) {
            snprintf(l1, sizeof l1, "TOMOU");
            snprintf(l2, sizeof l2, "EM DIA");
        } else {
            snprintf(l1, sizeof l1, "SEM DATA");
            snprintf(l2, sizeof l2, "HORA DE TOMAR");
        }
        if (text_hit(l1, 96, 50, 1, lx, ly)) px = DARK;
        if (text_hit(l2, 96, 60, 1, lx, ly))
            px = expired ? rgb565(210, 90, 40) : rgb565(60, 160, 90);
        if (expired) {
            if (in_circle(lx, ly, 158, 52, 13)) px = rgb565(250, 160, 60);
            if (text_hit("!", 158, 45, 3, lx, ly)) px = WHITE;
        } else {
            if (in_circle(lx, ly, 158, 52, 13)) px = rgb565(80, 200, 120);
            if (fg_seg(lx, ly, 151, 52, 156, 58, 2.6f) > 0.25f
                || fg_seg(lx, ly, 156, 58, 166, 45, 2.6f) > 0.25f)
                px = WHITE;
        }
    }
    /* titulo em pilula */
    const char *title =
        e->mode == JQ_SAUDE_MEDINDO ? "ESPERA.."
        : e->mode == JQ_SAUDE_RESULTADO
              ? (e->fever ? "TA DODOI" : "TUDO BEM!")
        : e->mode == JQ_SAUDE_GLUP ? "GLUP!"
        : e->mode == JQ_SAUDE_CURADO ? "SAROU!"
        : e->mode == JQ_SAUDE_RECUSA ? "NAO PRECISO!"
        : e->mode == JQ_SAUDE_INSISTIU ? "HUNF!"
        : e->mode == JQ_SAUDE_PIC ? "JA FOI!"
        : e->mode == JQ_SAUDE_CONSOLO ? "FAZ CARINHO"
        : e->mode == JQ_SAUDE_SELO ? "QUE CORAGEM!"
        : e->mode == JQ_SAUDE_EM_DIA ? "VACINA EM DIA"
        : jq_saude_medinho(e) ? "AI, MEDINHO"
        : ill == JQ_ILL_RESFRIADO ? "ATCHIM.."
        : ill == JQ_ILL_PULGA ? "QUE COCEIRA"
        : ill == JQ_ILL_BARRIGA ? "AI, BARRIGA"
        : expired ? "VACINA VENCEU" : "TUDO BEM!";
    int tw = (int)strlen(title) * 8 + 14;
    if (in_rrect(lx, ly, 116 - tw / 2, 6, 116 + tw / 2, 24, 9)) px = DARK;
    if (text_hit(title, 116, 10, 2, lx, ly))
        px = e->mode == JQ_SAUDE_CURADO || e->mode == JQ_SAUDE_SELO
                 || e->mode == JQ_SAUDE_EM_DIA ? GREEN
             : ill != JQ_ILL_NONE || expired ? GOLD : WHITE;

    /* mesinha de exame */
    if (lx >= 40 && lx <= 192 && ly >= 150 && ly <= 158)
        px = ly <= 152 ? rgb565(110, 180, 220) : rgb565(80, 140, 190);
    if (lx >= 54 && lx <= 62 && ly > 158 && ly <= 196)
        px = rgb565(90, 110, 130);
    if (lx >= 170 && lx <= 178 && ly > 158 && ly <= 196)
        px = rgb565(90, 110, 130);

    /* Juquinha: pulinhos curado, tremida no medinho, cabeca de
     * lado na pulga/recusa (faixas do Estudar) */
    int dog_dx = 72, dog_dy = 64, tilt = 0;
    if (e->mode == JQ_SAUDE_CURADO)
        dog_dy -= (int)(5.0f * fabsf(sinf(e->mode_ms * 0.0105f)));
    if (jq_saude_medinho(e))
        dog_dx += (int)(2.0f * sinf(s_t * 30.0f));
    if (ill == JQ_ILL_PULGA && e->mode == JQ_SAUDE_NORMAL) tilt = 9;
    if (e->mode == JQ_SAUDE_RECUSA || e->mode == JQ_SAUDE_INSISTIU)
        tilt = -12; /* vira a cara */
    if (estudar_dog(lx, ly, dog_dx, dog_dy, 88, tilt, &out)) px = out;

    /* sintomas por codigo */
    if (ill == JQ_ILL_RESFRIADO && e->mode != JQ_SAUDE_CURADO) {
        if (in_circle(lx, ly, 116, 118, 5)) px = rgb565(250, 140, 160);
        int gy = 126 + (int)(fmodf(s_t * 16.0f, 12.0f));
        if (in_circle(lx, ly, 122, gy, 3)) px = rgb565(140, 210, 250);
        if (lx >= 84 && lx <= 148 && ly >= 136 && ly <= 146)
            px = ((lx / 8) & 1) ? rgb565(226, 84, 84)
                                : rgb565(250, 160, 160); /* cachecol */
    }
    if (ill == JQ_ILL_PULGA && e->mode != JQ_SAUDE_CURADO) {
        for (int i = 0; i < 5; i++) {
            float ph = fmodf(s_t * 1.4f + i * 0.37f, 1.0f);
            int fx = 62 + i * 26 + (int)(6.0f * sinf(s_t * 3.0f + i));
            int fy = 128 - (int)(22.0f * sinf(3.14159f * ph));
            if (in_circle(lx, ly, fx, fy, 3)) px = DARK;
            if (fg_seg(lx, ly, fx - 4, fy + 4, fx + 4, fy - 4, 1.2f)
                    > 0.25f)
                px = DARK;
        }
    }
    if (ill == JQ_ILL_BARRIGA && e->mode != JQ_SAUDE_CURADO) {
        float a = s_t * 4.0f;
        for (int i = 0; i < 3; i++) {
            float a0 = a + i * 2.1f;
            int rx = 116 + (int)((6 + i * 4) * cosf(a0));
            int ry = 146 + (int)((4 + i * 3) * sinf(a0));
            if (in_circle(lx, ly, rx, ry, 3))
                px = rgb565(90, 200, 110); /* redemoinho verde */
        }
    }
    /* curativo depois do carimbo */
    if (e->mode == JQ_SAUDE_PIC || e->mode == JQ_SAUDE_CONSOLO
        || e->mode == JQ_SAUDE_SELO) {
        if (in_rrect(lx, ly, 142, 122, 162, 134, 4)) {
            px = rgb565(252, 220, 180);
            if (scene_cross(lx, ly, 152, 128, 5)) px = RED;
        }
    }
    if (e->mode == JQ_SAUDE_PIC) {
        if (text_hit("PIC!", 186, 104, 2, lx, ly)) px = DARK;
        for (int i = 0; i < 3; i++)
            if (estudar_star(lx, ly, 164 + i * 16, 96 - i * 8, 7))
                px = rgb565(250, 200, 60);
    }
    /* termometro medindo: coluna sobe em 2 s */
    if (e->mode == JQ_SAUDE_MEDINDO) {
        if (saude_tool_pixel(JQ_SAUDE_TOOL_TERMOMETRO, 104, 132, 1,
                             lx, ly, &out))
            px = out;
        float k = e->mode_ms / (float)JQ_SAUDE_MEDIR_MS;
        if (k > 1.0f) k = 1.0f;
        int top = 140 - (int)(22.0f * k);
        if (lx >= 110 && lx <= 113 && ly >= top && ly <= 140)
            px = RED;
    }
    /* selo do resultado */
    if (e->mode == JQ_SAUDE_RESULTADO) {
        if (in_rrect(lx, ly, 168, 92, 224, 122, 7))
            px = e->fever ? rgb565(250, 160, 60) : rgb565(80, 200, 120);
        if (text_hit(e->fever ? "FEBRE" : "SEM", 196, 97, 2, lx, ly))
            px = WHITE;
        if (text_hit(e->fever ? "38.9" : "FEBRE", 196, 109, 2, lx, ly))
            px = WHITE;
    }
    /* curado: +40 e coracoes */
    if (e->mode == JQ_SAUDE_CURADO) {
        float k = e->mode_ms / 1400.0f;
        if (k > 1.0f) k = 1.0f;
        if (text_hit("+40", 188, 118 - (int)(22.0f * k), 2, lx, ly))
            px = GREEN;
        for (int i = 0; i < 3; i++) {
            int hx = 52 + i * 64, hy = 128 - (int)(40.0f * k) - i * 8;
            if (scene_heart(lx, ly, hx, hy, 6))
                px = rgb565(255, 106, 138);
        }
    }

    /* faixa de baixo: cartas, consolo ou selo */
    if (e->mode == JQ_SAUDE_CONSOLO) {
        int hearts = e->sv.consolo == 0xFF ? 3 : e->sv.consolo;
        for (int i = 0; i < 3; i++) {
            int hx = 88 + i * 28;
            if (scene_heart(lx, ly, hx, 182, 9))
                px = i < hearts ? rgb565(255, 80, 120)
                                : rgb565(200, 190, 200);
        }
        for (int i = 0; i < 3; i++) {
            float k = fmodf(s_t * 0.5f + i / 3.0f, 1.0f);
            if (scene_heart(lx, ly, 70 + i * 44,
                            140 - (int)(36.0f * k), 5))
                px = rgb565(255, 140, 170);
        }
    } else if (e->mode == JQ_SAUDE_SELO) {
        /* medalha de coragem com fita */
        if (in_tri(lx, ly, 98, 158, 116, 158, 104, 196))
            px = rgb565(80, 130, 240);
        if (in_tri(lx, ly, 116, 158, 134, 158, 128, 196))
            px = rgb565(60, 110, 220);
        if (in_circle(lx, ly, 116, 170, 19)) px = rgb565(250, 200, 60);
        if (in_circle(lx, ly, 116, 170, 15)) px = rgb565(255, 220, 110);
        if (estudar_star(lx, ly, 116, 170, 11)) px = WHITE;
        if (in_rrect(lx, ly, 76, 192, 156, 206, 6)) px = DARK;
        if (text_hit("CORAGEM", 116, 196, 2, lx, ly)) px = GOLD;
    } else {
        for (int i = 0; i < JQ_SAUDE_TOOL_COUNT; i++) {
            int x = JQ_SAUDE_CARD_X0 + i * JQ_SAUDE_CARD_DX;
            int y = JQ_SAUDE_CARD_Y;
            if (e->wiggle_tool == i && e->wiggle_ms >= 0)
                x += (int)(3.0f * sinf(e->wiggle_ms * 0.05f));
            if (!in_rrect(lx, ly, x, y, x + JQ_SAUDE_CARD_W - 1,
                          y + JQ_SAUDE_CARD_H - 1, 8))
                continue;
            int inner = in_rrect(lx, ly, x + 3, y + 3,
                                 x + JQ_SAUDE_CARD_W - 4,
                                 y + JQ_SAUDE_CARD_H - 4, 6);
            int highlight = (i == JQ_SAUDE_TOOL_CARIMBO && expired)
                || (i == JQ_SAUDE_TOOL_COLHER
                    && e->mode == JQ_SAUDE_RESULTADO && e->fever);
            int dim = (i == JQ_SAUDE_TOOL_CARIMBO && !expired)
                || (i == JQ_SAUDE_TOOL_COLHER && e->sv.refusals >= 2)
                || e->mode == JQ_SAUDE_GLUP;
            px = !inner ? (highlight ? rgb565(250, 180, 60) : GOLD)
                        : dim ? rgb565(210, 204, 196) : WHITE;
            if (e->drag_tool != i
                && saude_tool_pixel(i, x + JQ_SAUDE_CARD_W / 2,
                                    y + JQ_SAUDE_CARD_H / 2, 0,
                                    lx, ly, &out))
                px = dim ? dim565(out, 45) : out;
        }
        /* ferramenta arrastada segue o dedo, maior */
        if (e->drag_tool >= 0) {
            int tx = e->drag_tool == JQ_SAUDE_TOOL_CARIMBO ? 150
                                                           : JQ_SAUDE_MOUTH_X;
            int ty = e->drag_tool == JQ_SAUDE_TOOL_CARIMBO ? 116
                                                           : JQ_SAUDE_MOUTH_Y;
            float ring = fg_ellipse_n(lx, ly, tx, ty, 34, 34);
            if (ring <= 1.0f && ring > 0.88f && ((lx + ly) / 6) % 2 == 0)
                px = rgb565(255, 200, 70); /* alvo */
            if (saude_tool_pixel(e->drag_tool, e->drag_x, e->drag_y, 1,
                                 lx, ly, &out))
                px = out;
        }
    }
    /* voltar padrao */
    if (in_circle(lx, ly, 116, 214, 11)) {
        int dx = lx - 116, dy = ly - 214, ay = dy < 0 ? -dy : dy;
        return (ay <= 1 && dx >= -5 && dx <= 5)
            || (dx - ay >= -5 && dx - ay <= -4 && ay <= 4) ? WHITE : DARK;
    }
    return px;
}

static uint16_t care_scene_pixel(int lx, int ly) {
    const uint16_t WHITE = rgb565(255, 248, 235), DARK = rgb565(52, 44, 58),
                   GOLD = rgb565(255, 226, 140);
    int night = s_page == PAGE_DORMIR;
    uint16_t px = s_page == PAGE_COMER ? kitchen_pixel(lx, ly)
                : s_page == PAGE_BANHO ? bathroom_pixel(lx, ly)
                : night ? jq_bg_luzes_pal[jq_bg_luzes[ly * JQ_ART_W + lx]]
                        : jq_bg_home_dia_pal[jq_bg_home_dia[ly * JQ_ART_W + lx]];
    uint16_t out;
    /* voltar (dormir: volta mantendo o sono; so o toque acorda) */
    if (in_circle(lx, ly, 116, 214, 11)) {
        int dx = lx - 116, dy = ly - 214, ay = dy < 0 ? -dy : dy;
        return (ay <= 1 && dx >= -5 && dx <= 5)
            || (dx - ay >= -5 && dx - ay <= -4 && ay <= 4) ? WHITE : DARK;
    }
    const char *title = s_page == PAGE_COMER ? "COMER"
                      : s_page == PAGE_BANHO
                        ? (s_care_scene.banho_refuse_ms >= 0
                               || s_care_scene.banho_flee_ms >= 0
                               ? "JA LIMPO!"
                           : s_care_scene.banho_stage == JQ_BANHO_PRONTO
                               ? "CHEIROSO"
                           : s_care_scene.banho_stage == JQ_BANHO_SACUDIR
                               ? "SACUDINDO!"
                           : s_care_scene.banho_stage == JQ_BANHO_SECAR
                               ? "SECANDO"
                           : s_care_scene.banho_stage == JQ_BANHO_ENXAGUAR
                               ? "ENXAGUANDO"
                           : jq_banho_dirty(s_jq.needs.hygiene)
                                 && s_care_scene.banho_scrub_work == 0
                               ? "SUJO DEMAIS"
                           : s_care_scene.banho_scrub_work > 0
                               ? "ESFREGANDO" : "BANHO")
                      : s_page == PAGE_SAUDE ? "SAUDE"
                      : s_care_scene.wake_ms >= 0 ? "ACORDOU PUTO"
                      : jq_dormir_dream_visible(&s_care_scene) ? "SONHANDO"
                      : jq_dormir_sleeping(&s_care_scene)
                            || !s_care_scene.light_on ? "BOA NOITE"
                      : jq_dormir_too_tired(s_jq.needs.energy)
                            ? "SEM DORMIR" : "DORMIR";
    const char *hint = s_page == PAGE_COMER
        ? (s_care_scene.belly_ms >= 0 ? "AI! -10 SAUDE"
           : s_care_scene.refuse_ms >= 0
                 ? (s_care_scene.angry_charme && s_care_scene.charme_done
                        && s_jq.needs.satiety <= JQ_COMER_FULL_ABOVE
                        ? "HMPH.." : "CHEIO! INSISTE: -10")
           : s_care_scene.done ? "BARRIGUINHA CHEIA"
           : s_care_scene.drag_slot >= 0 ? "SOLTA NA BOCA"
           : s_care_scene.angry_charme && !s_care_scene.charme_done
                 ? "HMPH.."
                 : "ARRASTA ATE A BOCA")
        : s_page == PAGE_BANHO
        ? (s_care_scene.banho_refuse_ms >= 0 ? "INSISTIU: -5 HUMOR"
           : s_care_scene.banho_stage == JQ_BANHO_PRONTO
                 && s_care_scene.banho_flee_ms < 0 ? ""
           : s_care_scene.banho_flee_ms >= 0 ? "SAI ESPUMA!"
           : s_care_scene.banho_stage == JQ_BANHO_SACUDIR ? "SPLASH!"
           : s_care_scene.banho_stage == JQ_BANHO_SECAR
                 ? "USA A TOALHA!"
           : s_care_scene.banho_stage == JQ_BANHO_ENXAGUAR
                 ? "ARRASTA O CHUVEIRO"
           : jq_banho_foam_total(&s_care_scene) > 0 ? "FAZ ESPUMA!"
           : "ESFREGA COM ESCOVA")
        : s_care_scene.done && s_page != PAGE_DORMIR ? "ECA REMEDIO"
        : s_page == PAGE_SAUDE ? "TOQUE NO REMEDIO"
        : s_care_scene.wake_ms >= 0 ? "3/3 TOQUES!"
        : s_care_scene.grumble_ms >= 0
              ? (s_care_scene.grumbles >= 2 ? "TOQUE 2/3 - RESMUNGA"
                                            : "TOQUE 1/3 - RESMUNGA")
        : jq_dormir_dream_visible(&s_care_scene)
              ? jq_dream_name(s_care_scene.dream)
        : jq_dormir_sleeping(&s_care_scene) ? "+2 ENERGIA / 2 MIN"
        : jq_dormir_too_tired(s_jq.needs.energy) ? "ENERGIA BAIXA"
        : s_care_scene.light_on && !s_care_scene.covered
              ? "PUXA A CORDINHA"
        : !s_care_scene.covered ? "ARRASTA O COBERTOR"
        : "PUXA A CORDINHA";
    if (night && in_rrect(lx, ly, 48, 24, 184, 58, 10))
        px = blend565(px, rgb565(18, 16, 34), 62); /* placa da dica */
    if (scene_text(title, 116, 28, 2, lx, ly, &out)) return out;
    if (scene_text(hint, 116, 46, 1, lx, ly, &out)) return out;
    if (s_care_scene.done && s_page != PAGE_DORMIR
        && scene_text("TOQUE PRA VOLTAR", 116, 56, 1, lx, ly, &out)) return out;

    if (s_page == PAGE_COMER) {
        /* periodo: cafe doura a cozinha, janta esfria/escurece */
        if (s_care_scene.period == JQ_COMER_CAFE)
            px = blend565(px, rgb565(255, 190, 90), 16);
        else if (s_care_scene.period == JQ_COMER_JANTA)
            px = blend565(dim565(px, 72), rgb565(40, 60, 120), 22);
        float ph = jq_care_bite_phase(&s_care_scene);
        int dip = ph >= 0.0f ? (int)(11.0f * sinf(3.14159f * ph)) : 0;
        int belly = s_care_scene.belly_ms >= 0;
        int refusing = s_care_scene.refuse_ms >= 0;
        /* vira a cara na recusa; encolhe na dor de barriga */
        int dog_dx = 68 + (refusing ? -12 : 0);
        int dog_dy = 78 + dip + (belly ? 6 : 0);
        if (scene_dog(lx, ly, dog_dx, dog_dy, 96, &out))
            px = belly ? blend565(out, rgb565(120, 200, 110), 32) : out;
        if (belly) { /* olhos ><, suor e ronco na barriga */
            for (int side = 0; side < 2; side++) {
                int ex = dog_dx + (side ? 63 : 31), ey = dog_dy + 37;
                if (fg_seg(lx, ly, ex - 6, ey - 6, ex + 6, ey + 6, 2.4f) > 0.25f
                    || fg_seg(lx, ly, ex - 6, ey + 6, ex + 6, ey - 6, 2.4f) > 0.25f)
                    px = rgb565(40, 22, 26);
                int sx = dog_dx + (side ? 80 : 14);
                int sy = dog_dy + 24 + (int)(fmodf(s_t * 26.0f + side * 9, 18.0f));
                if (in_circle(lx, ly, sx, sy, 3)) px = rgb565(140, 215, 252);
            }
            for (int i = 0; i < 3; i++) /* raios do ronco */
                if (fg_ring(lx, ly, 116, 158, 10 + i * 7, 1.4f) > 0.25f
                    && ly > 150)
                    px = rgb565(240, 120, 90);
        }
        if (ph > 0.3f) { /* bochecha estufada mastigando */
            int puff = 9 + (int)(3.0f * fabsf(sinf((ph - 0.3f) * 22.0f)));
            for (int side = 0; side < 2; side++) {
                int cx = side ? 142 : 90, cy = 136 + dip;
                if (fg_ellipse_n(lx, ly, cx, cy, puff, 8) <= 1.0f)
                    px = rgb565(252, 238, 214);
                if (fg_ellipse_n(lx, ly, cx, cy, puff / 2, 4) <= 1.0f)
                    px = rgb565(255, 150, 150);
            }
        }
        /* bocadinhas + barra de saciedade sem numero (cor + risco
         * branco no 90), por cima do topo da cena */
        for (int i = 0; i < JQ_CARE_COMER_BOCADAS; i++)
            if (in_circle(lx, ly, 90 + i * 18, 62, 6))
                px = i < s_care_scene.progress ? GOLD : DARK;
        if (lx >= 76 && lx <= 156 && ly >= 71 && ly <= 76) {
            int sat = s_jq.needs.satiety;
            if (sat < 0) sat = 0;
            if (sat > 100) sat = 100;
            px = lx - 76 <= 80 * sat / 100
                     ? (sat > JQ_COMER_FULL_ABOVE ? rgb565(232, 70, 70)
                        : sat > 70 ? rgb565(245, 180, 70)
                                   : rgb565(110, 205, 110))
                     : DARK;
            if (lx == 76 + 80 * 90 / 100) px = WHITE; /* risco no 90 */
        }
        if (in_rrect(lx, ly, 24, 168, 208, 208, 12)) /* toalha xadrez */
            px = ((lx / 13 + ly / 13) & 1) ? rgb565(226, 84, 84)
                                           : rgb565(255, 240, 220);
        /* tigela azul na frente dele, no centro da mesa */
        {
            float bowl = fg_ellipse_n(lx, ly, 116, 166, 34, 11);
            if (bowl <= 1.0f)
                px = bowl > 0.8f ? rgb565(64, 120, 190)
                                  : rgb565(120, 180, 235);
            if (fg_ellipse_n(lx, ly, 116, 162, 30, 7) <= 1.0f)
                px = rgb565(150, 200, 245);
        }
        if (s_care_scene.period == JQ_COMER_CAFE) {
            /* canequinha soltando vapor, a esquerda da tigela */
            if (in_rrect(lx, ly, 30, 146, 46, 162, 3))
                px = rgb565(226, 84, 84);
            if (fg_ring(lx, ly, 49, 154, 5, 1.8f) > 0.25f && lx >= 46)
                px = rgb565(226, 84, 84);
            if (lx >= 32 && lx <= 44 && ly >= 146 && ly <= 149)
                px = rgb565(90, 55, 35); /* cafe */
            for (int i = 0; i < 2; i++) {
                int cx = 35 + i * 7
                       + (int)(2.0f * sinf(s_t * 3.0f + ly * 0.4f + i * 2.0f));
                if (ly >= 128 && ly < 145 && lx >= cx - 1 && lx <= cx + 1)
                    px = rgb565(255, 252, 245);
            }
        }
        if (s_care_scene.period == JQ_COMER_JANTA) {
            /* lua e estrelas na janela da cozinha */
            if (in_circle(lx, ly, 204, 50, 10)) px = rgb565(245, 240, 200);
            if (in_circle(lx, ly, 210, 46, 9))
                px = blend565(px, rgb565(30, 40, 90), 55);
            static const int STAR[5][2] = { {184,40},{192,58},{214,70},
                                            {186,76},{208,86} };
            for (int i = 0; i < 5; i++)
                if (in_circle(lx, ly, STAR[i][0], STAR[i][1], 1))
                    px = WHITE;
        }
        /* alvo dourado tracejado na boca enquanto arrasta */
        if (s_care_scene.drag_slot >= 0) {
            float ring = fg_ring(lx, ly, JQ_COMER_MOUTH_X,
                                 JQ_COMER_MOUTH_Y, 30, 2.0f);
            int dx = lx - JQ_COMER_MOUTH_X, dy = ly - JQ_COMER_MOUTH_Y;
            if (ring > 0.25f && ((dx + dy) / 7) % 2 == 0)
                px = rgb565(255, 200, 70);
        }
        /* os 3 pratos embaixo (favorito com aro dourado + estrela;
         * origem do arrasto vira contorno tracejado; concluido
         * esmaece) */
        static const char *const SHORT[JQ_FOOD_COUNT] = {
            "TORTA", "JABUTICABA", "BOLO",
            "MELANCIA", "SANDUICHE", "COXINHA" };
        for (int i = 0; i < JQ_COMER_PLATES; i++) {
            int cx = jq_comer_plate_x(i), cy = JQ_COMER_PLATE_Y;
            if (s_care_scene.wiggle_slot == i && s_care_scene.wiggle_ms >= 0)
                cx += (int)(4.0f * sinf(s_care_scene.wiggle_ms * 0.05f)
                            * (1.0f - s_care_scene.wiggle_ms
                                          / (float)JQ_COMER_WIGGLE_MS));
            if (s_care_scene.plates[i] == s_care_scene.favorite
                && !s_care_scene.done) {
                float aro = fg_ellipse_n(lx, ly, cx, cy + 1, 29, 13);
                if (aro <= 1.0f && aro > 0.86f) px = rgb565(255, 200, 70);
                int sx = cx + 24, sy = cy - 22; /* estrelinha */
                int ax = lx - sx, ay = ly - sy;
                if ((ax >= -1 && ax <= 1 && ay >= -6 && ay <= 6)
                    || (ay >= -1 && ay <= 1 && ax >= -6 && ax <= 6))
                    px = rgb565(255, 220, 90);
            }
            if (s_care_scene.drag_slot == i) {
                float dash = fg_ellipse_n(lx, ly, cx, cy, 27, 10);
                if (dash <= 1.0f && dash > 0.78f
                    && ((lx + ly) / 6) % 2 == 0)
                    px = rgb565(120, 100, 90);
            } else if (food_mini_pixel(s_care_scene.plates[i], 0, cx, cy,
                                       2, 1, lx, ly, &out)) {
                px = s_care_scene.done ? dim565(out, 55) : out;
            }
            if (scene_text(SHORT[s_care_scene.plates[i]], cx, 200, 1,
                           lx, ly, &out)
                && !(cx == 116 && in_circle(lx, ly, 116, 214, 12)))
                px = out;
        }
        /* comida grande com entalhe durante a bocada */
        if (ph >= 0.0f && food_pixel(lx, ly, &out)) px = out;
        /* comida seguindo o dedo */
        if (s_care_scene.drag_slot >= 0) {
            int dx = s_care_scene.drag_x, dy = s_care_scene.drag_y;
            if (fg_ring(lx, ly, dx, dy, 24, 1.6f) > 0.25f)
                px = blend565(px, rgb565(255, 220, 150), 60);
            if (food_mini_pixel(s_care_scene.plates[s_care_scene.drag_slot],
                                0, dx, dy, 3, 2, lx, ly, &out))
                px = out;
        }
        if (refusing && !belly) {
            /* patinha barrando + X vermelho */
            if (fg_ellipse_n(lx, ly, 152, 138, 13, 10) <= 1.0f)
                px = rgb565(252, 238, 214);
            for (int i = 0; i < 3; i++)
                if (in_circle(lx, ly, 143 + i * 9, 128, 4))
                    px = rgb565(252, 238, 214);
            if (fg_seg(lx, ly, 142, 128, 162, 148, 2.6f) > 0.25f
                || fg_seg(lx, ly, 142, 148, 162, 128, 2.6f) > 0.25f)
                px = rgb565(232, 60, 60);
        }
        /* balaozinho de reacao */
        const char *say = belly ? "AI!"
                        : refusing ? (s_care_scene.angry_charme
                                          && s_care_scene.charme_done
                                          && s_jq.needs.satiety
                                                 <= JQ_COMER_FULL_ABOVE
                                          ? "HMPH.." : "CHEIO!")
                        : ph >= 0.0f ? "NHAC!"
                        : s_care_scene.done ? "NHAC NHAC" : NULL;
        if (say) {
            int bw = (int)strlen(say) * 4 + 12;
            if (in_rrect(lx, ly, 172 - bw / 2, 84, 172 + bw / 2, 102, 7)) {
                px = WHITE;
                if (scene_text(say, 172, 89, 1, lx, ly, &out)
                    && out == WHITE)
                    px = DARK;
            }
            if (in_tri(lx, ly, 156, 102, 166, 102, 150, 114)) px = WHITE;
        }
        if (s_care_scene.progress > 0) { /* migalhas na toalha */
            static const int CRUMB[8][2] = { {72,196},{86,202},{100,198},
                {132,200},{146,196},{158,202},{94,190},{140,190} };
            for (int i = 0; i < s_care_scene.progress * 2 && i < 8; i++)
                if (lx >= CRUMB[i][0] && lx < CRUMB[i][0] + 3
                    && ly >= CRUMB[i][1] && ly < CRUMB[i][1] + 3)
                    px = food_crumb(s_care_scene.food);
        }
        if (ph >= 0.0f) { /* migalhinhas voando da bocada */
            for (int i = 0; i < 12; i++) {
                float delay = i * 0.028f;
                float k = (ph - delay) / 0.62f;
                if (k < 0.0f || k > 1.0f) continue;
                int cx = 96 + (i * 13) % 42 + (int)(10.0f * k)
                       * ((i & 1) ? 1 : -1);
                int cy = 140 + dip + (int)(52.0f * k * k);
                if (lx >= cx && lx < cx + 3 && ly >= cy && ly < cy + 3)
                    px = food_crumb(s_care_scene.food);
            }
        }
        if ((s_care_scene.progress > 0 || s_care_scene.done) && !belly)
            for (int i = 0; i < 2; i++) { /* coracoezinhos */
                float k = fmodf(s_t * 0.5f + i / 2.0f, 1.0f);
                int hx = (i ? 176 : 56) + (int)(4 * sinf(k * 8.0f + i));
                int hy = 156 - (int)(62 * k);
                if (scene_heart(lx, ly, hx, hy, 7)) px = rgb565(255, 106, 138);
            }
        if (belly) { /* vinheta vermelha na borda do AMOLED */
            int dx = lx - 116, dy = ly - 116;
            int d2 = dx * dx + dy * dy;
            if (d2 > 102 * 102)
                px = blend565(px, rgb565(200, 40, 40),
                              d2 > 112 * 112 ? 70 : 40);
        }
        return px;
    }
    if (s_page == PAGE_BANHO) {
        /* Banho interativo: barra de limpeza (vermelha sujo
         * demais, risco branco no 90 da recusa) + etapa 1/3. */
        if (s_care_scene.banho_stage != JQ_BANHO_PRONTO
            && lx >= 76 && lx <= 156 && ly >= 56 && ly <= 61) {
            int hyg = s_jq.needs.hygiene;
            if (hyg < 0) hyg = 0;
            if (hyg > 100) hyg = 100;
            px = lx - 76 <= 80 * hyg / 100
                     ? (hyg < JQ_BANHO_DIRTY_BELOW ? rgb565(232, 70, 70)
                        : hyg < 70 ? rgb565(245, 180, 70)
                                   : rgb565(110, 205, 160))
                     : DARK;
            if (lx == 76 + 80 * JQ_BANHO_CLEAN_ABOVE / 100) px = WHITE;
            return px;
        }
        {
            const char *etapa = s_care_scene.banho_stage
                                    == JQ_BANHO_ENXAGUAR ? "2/3"
                                : s_care_scene.banho_stage
                                    == JQ_BANHO_SECAR ? "3/3"
                                : s_care_scene.banho_stage
                                    == JQ_BANHO_ESFREGAR ? "1/3" : NULL;
            if (etapa && scene_text(etapa, 64, 56, 1, lx, ly, &out))
                return out;
        }
        /* Juquinha: foge da espuma, treme sacudindo, recua na
         * recusa; manchinhas e cheiro conforme a sujeira. */
        int dog_dx = 62, dog_dy = 62;
        if (s_care_scene.banho_flee_ms >= 0) {
            float k = s_care_scene.banho_flee_ms
                      / (float)JQ_BANHO_FLEE_MS;
            dog_dx -= (int)(20.0f * sinf(3.14159f * k));
        }
        if (s_care_scene.banho_refuse_ms >= 0) dog_dx -= 6;
        if (s_care_scene.banho_stage == JQ_BANHO_SACUDIR
            && s_care_scene.banho_shake_ms >= 0) {
            dog_dx += (int)(4.0f * sinf(s_care_scene.banho_shake_ms
                                        * 0.09f));
            dog_dy -= (int)(3.0f * fabsf(sinf(s_care_scene.banho_shake_ms
                                              * 0.045f)));
        }
        if (scene_dog(lx, ly, dog_dx, dog_dy, 108, &out)) px = out;
        if (s_care_scene.banho_stage <= JQ_BANHO_ENXAGUAR
            && s_jq.needs.hygiene < 70) {
            static const int SPOT[8][3] = {
                {86,96,6},{146,92,7},{104,128,5},{132,132,6},
                {78,126,5},{154,124,5},{116,84,5},{96,146,6} };
            int n = (70 - s_jq.needs.hygiene) / 8;
            if (n > 8) n = 8;
            for (int i = 0; i < n; i++)
                if (fg_ellipse_n(lx, ly, SPOT[i][0] + dog_dx - 62,
                                 SPOT[i][1], SPOT[i][2], SPOT[i][2] - 2)
                    <= 1.0f)
                    px = blend565(px, rgb565(110, 82, 52), 62);
            if (s_jq.needs.hygiene < 35) /* linhinhas de cheiro */
                for (int i = 0; i < 3; i++) {
                    int cx = 58 + i * 8
                           + (int)(3.0f * sinf(s_t * 3.0f + ly * 0.3f
                                               + i * 2.0f));
                    if (ly >= 84 && ly < 116 && lx >= cx - 1 && lx <= cx + 1)
                        px = rgb565(130, 190, 110);
                    cx = 160 + i * 8
                       + (int)(3.0f * sinf(s_t * 3.0f + ly * 0.3f
                                           + i * 2.0f + 1.0f));
                    if (ly >= 84 && ly < 116 && lx >= cx - 1 && lx <= cx + 1)
                        px = rgb565(130, 190, 110);
                }
        }
        /* montinhos de espuma onde a escova passou (3 niveis; no
         * enxague derretem de verdade, celula a celula) */
        for (int r = 0; r < JQ_BATH_FOAM_ROWS; r++)
            for (int c = 0; c < JQ_BATH_FOAM_COLS; c++) {
                int lvl = s_care_scene.foam[r][c];
                if (!lvl) continue;
                int rad = 5 + lvl * 3;
                int cx = jq_bath_foam_cx(c), cy = jq_bath_foam_cy(r);
                if (in_circle(lx, ly, cx - rad / 2, cy + 2, rad * 2 / 3))
                    px = rgb565(205, 235, 252);
                if (in_circle(lx, ly, cx, cy, rad)) px = WHITE;
                if (in_circle(lx, ly, cx + rad / 2, cy + 3, rad / 2))
                    px = rgb565(235, 248, 255);
                if (in_circle(lx, ly, cx - rad / 3, cy - rad / 3, 2))
                    px = rgb565(190, 230, 250);
            }
        /* bolhas nascendo da espuma, subindo e estourando (ploc) */
        for (int i = 0; i < JQ_BATH_BUBBLES; i++) {
            const jq_bath_bubble_t *b = &s_care_scene.bubbles[i];
            if (!b->state) continue;
            int sway = (int)(3.0f * sinf(b->age_ms * 0.012f + i * 1.7f));
            int bx = b->x + sway, by = b->y;
            if (b->state == 1) {
                if (fg_ring(lx, ly, bx, by, b->r, 1.4f) > 0.25f)
                    px = rgb565(230, 248, 255);
                else if (in_circle(lx, ly, bx - b->r / 2, by - b->r / 2, 1))
                    px = WHITE;
            } else { /* anelzinho do estouro + gotinhas */
                int rr = b->r + b->age_ms / 16;
                if (fg_ring(lx, ly, bx, by, rr, 1.6f) > 0.25f)
                    px = rgb565(210, 242, 255);
                static const int DROP[4][2] = { {-1,-1},{1,-1},{-1,1},{1,1} };
                for (int d = 0; d < 4; d++)
                    if (in_circle(lx, ly, bx + DROP[d][0] * rr,
                                  by + DROP[d][1] * rr, 2))
                        px = rgb565(160, 220, 250);
            }
        }
        /* gotinhas no pelo enquanto seca */
        if (s_care_scene.banho_stage == JQ_BANHO_SECAR
            && s_care_scene.banho_wet > 0) {
            static const int WET[10][2] = {
                {84,92},{104,80},{128,84},{148,96},{76,118},
                {156,120},{92,132},{140,134},{116,104},{116,146} };
            int n = s_care_scene.banho_wet / 10;
            for (int i = 0; i < n && i < 10; i++) {
                if (in_circle(lx, ly, WET[i][0], WET[i][1], 3)
                    || in_tri(lx, ly, WET[i][0] - 3, WET[i][1],
                              WET[i][0] + 3, WET[i][1],
                              WET[i][0], WET[i][1] - 7))
                    px = rgb565(120, 205, 250);
            }
        }
        /* sacudida: arcos laterais + gotinhas em parabola */
        if (s_care_scene.banho_stage == JQ_BANHO_SACUDIR
            && s_care_scene.banho_shake_ms >= 0) {
            float k = s_care_scene.banho_shake_ms
                      / (float)JQ_BANHO_SHAKE_MS;
            for (int side = 0; side < 2; side++) {
                int cx = side ? 176 : 56;
                if (fg_ring(lx, ly, cx, 112, 16, 1.8f) > 0.25f
                    && ((lx + ly) / 6) % 2 == 0)
                    px = rgb565(140, 215, 252);
            }
            for (int i = 0; i < 12; i++) {
                float delay = i * 0.045f;
                float t = (k - delay) / 0.55f;
                if (t < 0.0f || t > 1.0f) continue;
                int side = (i & 1) ? 1 : -1;
                int cx = 116 + side * (26 + (int)(58.0f * t));
                int cy = 96 - (int)(44.0f * t) + (int)(96.0f * t * t)
                       + (i % 3) * 9;
                if (in_circle(lx, ly, cx, cy, 3)
                    || in_tri(lx, ly, cx - 3, cy, cx + 3, cy,
                              cx, cy - 7))
                    px = rgb565(120, 205, 250);
            }
        }
        /* banheira: agua turva sujo, azul-gelo no calor */
        if (in_rrect(lx, ly, 40, 150, 192, 206, 16)) {
            px = rgb565(245, 250, 255);
            if (in_rrect(lx, ly, 48, 160, 184, 198, 12)) {
                px = s_care_scene.banho_cold ? rgb565(150, 225, 252)
                     : s_jq.needs.hygiene < 40
                           && s_care_scene.banho_stage
                                  == JQ_BANHO_ESFREGAR
                         ? rgb565(128, 164, 138) /* turva */
                         : rgb565(110, 190, 240);
                if (s_care_scene.banho_cold
                    && ((lx + ly * 2) % 34) < 2)
                    px = rgb565(215, 244, 252); /* reflexo gelado */
                if (s_jq.needs.hygiene < 40
                    && s_care_scene.banho_stage == JQ_BANHO_ESFREGAR
                    && ((lx * 31 + ly * 57) % 29) == 0)
                    px = rgb565(96, 128, 104); /* sujeirinha na agua */
            }
            if (ly >= 196) px = rgb565(205, 225, 245);
        }
        {
            int rim = s_care_scene.banho_stage == JQ_BANHO_PRONTO ? 6
                    : s_care_scene.banho_stage == JQ_BANHO_SECAR ? 8
                    : s_care_scene.banho_stage == JQ_BANHO_SACUDIR ? 7
                    : 11;
            for (int i = 0; i < 7; i++) { /* espuma na borda */
                int fx = 54 + i * 21, fy = 150 + ((i & 1) ? 3 : -2);
                if (in_circle(lx, ly, fx, fy, rim)) px = WHITE;
                else if (in_circle(lx, ly, fx - 3, fy - 3, 3))
                    px = rgb565(190, 230, 250);
            }
        }
        if ((lx == 58 || lx == 174) && ly >= 206 && ly <= 212)
            px = DARK; /* pezinhos */
        /* patinho de borracha boiando na borda da banheira */
        {
            int bob = (int)(2.0f * sinf(s_t * 2.4f));
            int dx0 = 152, dy0 = 146 + bob;
            if (in_tri(lx, ly, dx0 + 8, dy0 - 2, dx0 + 15, dy0 - 8,
                       dx0 + 13, dy0 + 2))
                px = rgb565(245, 200, 60); /* rabinho */
            if (fg_ellipse_n(lx, ly, dx0, dy0, 12, 8) <= 1.0f)
                px = rgb565(252, 214, 72); /* corpo */
            if (fg_ellipse_n(lx, ly, dx0 + 2, dy0 + 1, 7, 4) <= 1.0f)
                px = rgb565(240, 190, 56); /* asinha */
            if (in_circle(lx, ly, dx0 - 8, dy0 - 9, 7))
                px = rgb565(252, 214, 72); /* cabeca */
            if (in_tri(lx, ly, dx0 - 20, dy0 - 8, dx0 - 13, dy0 - 11,
                       dx0 - 13, dy0 - 5))
                px = rgb565(245, 140, 50); /* bico */
            if (in_circle(lx, ly, dx0 - 10, dy0 - 11, 2))
                px = DARK; /* olhinho */
        }
        /* selos na frente da banheira */
        if (s_care_scene.banho_refuse_ms >= 0) {
            if (in_rrect(lx, ly, 78, 172, 154, 190, 7))
                px = rgb565(200, 40, 40);
            if (scene_text("-5 HUMOR", 116, 177, 1, lx, ly, &out)
                && out == WHITE)
                px = WHITE;
        } else if (jq_banho_dirty(s_jq.needs.hygiene)
                   && s_care_scene.banho_stage == JQ_BANHO_ESFREGAR) {
            if (in_rrect(lx, ly, 64, 172, 168, 190, 7))
                px = rgb565(200, 40, 40);
            if (scene_text("-2 SAUDE / 2 MIN", 116, 177, 1, lx, ly,
                           &out)
                && out == WHITE)
                px = WHITE;
        } else if (s_care_scene.banho_stage == JQ_BANHO_PRONTO
                   && s_care_scene.banho_flee_ms < 0
                   && s_care_scene.banho_refuse_ms < 0) {
            if (in_rrect(lx, ly, 78, 172, 154, 190, 7))
                px = rgb565(255, 200, 70);
            if (scene_text("CHEIROSO", 116, 177, 1, lx, ly, &out)
                && out == WHITE)
                px = DARK;
        }
        if (s_care_scene.banho_stage == JQ_BANHO_PRONTO) {
            for (int i = 0; i < 6; i++) { /* brilhos dourados */
                float k = fmodf(s_t * 0.6f + i * 0.17f, 1.0f);
                int cx = 52 + (i * 27) % 130, cy = 150 - (int)(70 * k);
                int dx = lx - cx, dy = ly - cy;
                int ax = dx < 0 ? -dx : dx, ay = dy < 0 ? -dy : dy;
                if ((ax <= 1 && ay <= 6) || (ay <= 1 && ax <= 6))
                    px = rgb565(255, 240, 160);
            }
        }
        /* recusa: patinha barrando + X vermelho + vinheta */
        if (s_care_scene.banho_refuse_ms >= 0) {
            if (fg_ellipse_n(lx, ly, 152, 138, 13, 10) <= 1.0f)
                px = rgb565(252, 238, 214);
            for (int i = 0; i < 3; i++)
                if (in_circle(lx, ly, 143 + i * 9, 128, 4))
                    px = rgb565(252, 238, 214);
            if (fg_seg(lx, ly, 142, 128, 162, 148, 2.6f) > 0.25f
                || fg_seg(lx, ly, 142, 148, 162, 128, 2.6f) > 0.25f)
                px = rgb565(232, 60, 60);
            int dx = lx - 116, dy = ly - 116;
            int d2 = dx * dx + dy * dy;
            if (d2 > 102 * 102)
                px = blend565(px, rgb565(200, 40, 40),
                              d2 > 112 * 112 ? 70 : 40);
        }
        /* escovinha: arrastando segue o dedo; parada a direita da
         * banheira, destacada na etapa 1 e esmaecida depois */
        {
            int dragging = s_care_scene.banho_tool
                           == JQ_BANHO_TOOL_ESCOVA;
            int bx = dragging ? s_care_scene.banho_tool_x
                              : JQ_BANHO_BRUSH_X;
            int by = dragging ? s_care_scene.banho_tool_y
                              : JQ_BANHO_BRUSH_Y;
            if (s_care_scene.banho_wiggle_tool == JQ_BANHO_TOOL_ESCOVA
                && s_care_scene.banho_wiggle_ms >= 0)
                bx += (int)(4.0f * sinf(s_care_scene.banho_wiggle_ms
                                        * 0.05f));
            int dim = !jq_banho_tool_highlighted(&s_care_scene,
                                                 JQ_BANHO_TOOL_ESCOVA)
                      && !dragging;
            if (jq_banho_tool_highlighted(&s_care_scene,
                                          JQ_BANHO_TOOL_ESCOVA)
                && !dragging) {
                int rr = 24 + (int)(2.0f * sinf(s_t * 4.0f));
                if (fg_ring(lx, ly, bx, by, rr, 1.8f) > 0.25f
                    && ((lx + ly) / 5) % 2 == 0)
                    px = rgb565(255, 200, 70);
            }
            uint16_t cabo = dim565(rgb565(255, 120, 160), dim ? 72 : 100);
            uint16_t base = dim565(rgb565(90, 170, 235), dim ? 72 : 100);
            if (fg_seg(lx, ly, bx + 8, by - 8, bx + 24, by - 26, 5.0f)
                > 0.25f)
                px = cabo;
            if (in_circle(lx, ly, bx + 26, by - 28, 5))
                px = dim565(rgb565(255, 170, 195), dim ? 72 : 100);
            if (fg_ellipse_n(lx, ly, bx, by, 17, 10) <= 1.0f) px = base;
            for (int i = -3; i <= 3; i++) { /* cerdas */
                int cx = bx + i * 4;
                if (lx >= cx - 1 && lx <= cx + 1 && ly >= by + 6
                    && ly <= by + 15)
                    px = dim565(WHITE, dim ? 72 : 100);
            }
            if (!dim && (in_circle(lx, ly, bx - 10, by - 8, 6)
                         || in_circle(lx, ly, bx + 2, by - 11, 7)
                         || in_circle(lx, ly, bx + 12, by - 7, 5)))
                px = WHITE; /* espuminha na escova */
        }
        /* chuveirinho arrastando: mangueira flexivel da parede +
         * cabeca com jatos derretendo a espuma */
        if (s_care_scene.banho_tool == JQ_BANHO_TOOL_CHUVEIRO) {
            int hx = s_care_scene.banho_tool_x;
            int hy = s_care_scene.banho_tool_y;
            for (int i = 0; i < 18; i++) { /* Bezier simples */
                float t0 = i / 18.0f, t1 = (i + 1) / 18.0f;
                float mx = 206.0f, my = 150.0f;
                int x0 = (int)((1 - t0) * (1 - t0) * 210.0f
                               + 2 * (1 - t0) * t0 * mx + t0 * t0 * hx);
                int y0 = (int)((1 - t0) * (1 - t0) * 112.0f
                               + 2 * (1 - t0) * t0 * my + t0 * t0 * hy);
                int x1 = (int)((1 - t1) * (1 - t1) * 210.0f
                               + 2 * (1 - t1) * t1 * mx + t1 * t1 * hx);
                int y1 = (int)((1 - t1) * (1 - t1) * 112.0f
                               + 2 * (1 - t1) * t1 * my + t1 * t1 * hy);
                if (fg_seg(lx, ly, x0, y0, x1, y1, 2.6f) > 0.25f)
                    px = rgb565(150, 165, 180);
            }
            if (in_rrect(lx, ly, hx - 14, hy - 8, hx + 14, hy + 4, 6))
                px = rgb565(200, 210, 220);
            if (ly >= hy + 2 && ly <= hy + 5 && lx >= hx - 12
                && lx <= hx + 12)
                px = rgb565(140, 155, 170);
            if (fg_seg(lx, ly, hx + 8, hy - 6, hx + 16, hy - 16, 3.4f)
                > 0.25f)
                px = rgb565(170, 180, 190); /* cabo */
            for (int i = 0; i < 6; i++) { /* jatos */
                int dx = hx - 12 + i * 5;
                int fall = (ly + (int)(s_t * 130.0f) + i * 11) % 15;
                if (lx == dx && ly > hy + 5 && ly < hy + 52 && fall < 8)
                    px = s_care_scene.banho_cold
                             ? rgb565(170, 232, 255)
                             : rgb565(120, 205, 250);
            }
        }
        /* toalha arrastando: sai do varal e seca o pelo */
        if (s_care_scene.banho_tool == JQ_BANHO_TOOL_TOALHA) {
            int tx = s_care_scene.banho_tool_x;
            int ty = s_care_scene.banho_tool_y;
            if (in_rrect(lx, ly, tx - 22, ty - 18, tx + 22, ty + 20, 7)) {
                px = rgb565(255, 170, 195);
                if (lx >= tx - 4 && lx < tx + 4)
                    px = rgb565(255, 205, 220); /* dobra */
                if (ly >= ty + 10)
                    px = ((lx / 6) & 1) ? rgb565(255, 255, 255)
                                        : rgb565(255, 120, 160);
                if (lx <= tx - 21 || lx >= tx + 21 || ly <= ty - 17)
                    px = rgb565(230, 130, 165); /* contorno */
            }
        }
        /* balaozinho de reacao */
        {
            const char *say = s_care_scene.banho_refuse_ms >= 0
                                  ? "DE NOVO?"
                              : s_care_scene.banho_flee_ms >= 0
                                  ? "SAI ESPUMA!"
                              : s_care_scene.banho_cold
                                    && s_care_scene.banho_stage
                                           == JQ_BANHO_ENXAGUAR
                                  ? "DELICIA!"
                              : NULL;
            if (say) {
                int bw = (int)strlen(say) * 4 + 14;
                int bcx = s_care_scene.banho_flee_ms >= 0 ? 62 : 172;
                int bcy = 66;
                if (in_rrect(lx, ly, bcx - bw / 2, bcy, bcx + bw / 2,
                             bcy + 18, 7)) {
                    px = WHITE;
                    if (scene_text(say, bcx, bcy + 5, 1, lx, ly, &out)
                        && out == WHITE)
                        px = s_care_scene.banho_refuse_ms >= 0
                                 ? rgb565(200, 40, 40) : DARK;
                }
                if (in_tri(lx, ly, bcx - 8, bcy + 18, bcx + 2, bcy + 18,
                           bcx - 14, bcy + 30))
                    px = WHITE;
            }
        }
        return px;
    }
    if (s_page == PAGE_SAUDE) {
        if (scene_dog(lx, ly, 44, 64, 108, &out)) px = out;
        if (fg_seg(lx, ly, 64, 192, 98, 166, 2.6f) > 0.2f)
            px = rgb565(210, 215, 225); /* colher */
        if (fg_ellipse_n(lx, ly, 104, 160, 11, 7) <= 1.0f)
            px = s_care_scene.done ? rgb565(210, 215, 225)
                                   : rgb565(240, 110, 150); /* remedio */
        if (lx >= 162 && lx <= 190 && ly >= 132 && ly <= 192) { /* frasco */
            px = rgb565(196, 116, 44);
            if (lx >= 168 && lx <= 184 && ly >= 148 && ly <= 178)
                px = WHITE;
            if (scene_cross(lx, ly, 176, 163, 9)) px = rgb565(226, 62, 70);
        }
        if (lx >= 168 && lx <= 184 && ly >= 120 && ly <= 132)
            px = rgb565(90, 60, 40); /* tampa */
        if (s_care_scene.done) /* cruzinhas de melhora */
            for (int i = 0; i < 4; i++) {
                float k = fmodf(s_t * 0.45f + i * 0.25f, 1.0f);
                int cx = i < 2 ? 44 + i * 18 : 156 + (i - 2) * 22;
                int cy = 148 - (int)(58 * k);
                if (scene_cross(lx, ly, cx, cy, 6))
                    px = rgb565(120, 220, 140);
            }
        return px;
    }
    /* DORMIR interativo: quarto com o abajur real de jq_bg_luzes
     * (cupula x=179..213 y=96..121), cordinha por codigo, cama
     * x=36..170, cobertor arrastavel, sonho em nuvem e resmungo. */
    {
        int light = s_care_scene.light_on;
        int sleeping = jq_dormir_sleeping(&s_care_scene);
        int angry = s_care_scene.wake_ms >= 0;
        px = dim565(px, light ? 88 : 46);
        /* halo quente do abajur aceso; apagado, cupula cinza-azul */
        if (light) {
            float halo = fg_ellipse_n(lx, ly, 196, 112, 46, 40);
            if (halo <= 1.0f)
                px = blend565(px, rgb565(255, 196, 110),
                              (int)(34.0f * (1.0f - halo)));
        } else if (lx >= 178 && lx <= 214 && ly >= 95 && ly <= 122) {
            px = blend565(px, rgb565(70, 80, 104), 72);
        }
        /* cama + colchao + travesseiro */
        if (in_rrect(lx, ly, 36, 128, 170, 206, 12))
            px = dim565(rgb565(92, 62, 44), light ? 100 : 62);
        if (in_rrect(lx, ly, 44, 136, 162, 198, 10))
            px = dim565(rgb565(238, 232, 220), light ? 100 : 66);
        if (fg_ellipse_n(lx, ly, 74, 140, 30, 10) <= 1.0f)
            px = dim565(rgb565(250, 246, 238), light ? 100 : 70);
        /* Juquinha (treme no resmungo, chacoalha acordando puto) */
        int shake = s_care_scene.grumble_ms >= 0
                        ? (int)(2.0f * sinf(s_care_scene.grumble_ms * 0.09f))
                    : angry && s_care_scene.wake_ms < 700
                        ? (int)(3.0f * sinf(s_care_scene.wake_ms * 0.07f))
                        : 0;
        if (scene_dog(lx, ly, 64 + shake, 70, 88, &out))
            px = dim565(out, light ? 100 : 78);
        if (!sleeping && !angry
            && jq_dormir_too_tired(s_jq.needs.energy)) {
            /* bocejo bem aberto, por cima da boquinha do rosto */
            float y = s_care_scene.yawn_ms / 3600.0f;
            float open = y < 0.25f ? 0.0f
                : y < 0.55f ? (y - 0.25f) / 0.30f
                : y < 0.75f ? 1.0f - (y - 0.55f) / 0.20f : 0.0f;
            if (open > 0.25f) {
                int ry = 3 + (int)(5.0f * open);
                if (fg_ellipse_n(lx, ly, 116, 134, 6, ry) <= 1.0f)
                    px = rgb565(110, 40, 48);
                if (fg_ellipse_n(lx, ly, 116, 134 + ry / 2, 4, 2) <= 1.0f)
                    px = rgb565(240, 130, 140); /* linguinha */
            }
        }
        /* cobertor xadrez: topo segue o arrasto; baguncado ondula */
        int wig = s_care_scene.dormir_wiggle_ms >= 0
            ? (int)(3.0f * sinf(s_care_scene.dormir_wiggle_ms * 0.05f)
                    * (1.0f - s_care_scene.dormir_wiggle_ms
                                  / (float)JQ_COMER_WIGGLE_MS)) : 0;
        int top = s_care_scene.blanket_y + wig
                + (s_care_scene.messy
                       ? (int)(4.0f * sinf(lx * 0.35f)) : 0);
        if (lx >= 44 && lx <= 162 && ly >= top && ly <= 198
            && in_rrect(lx, ly, 44, top - 6, 162, 198, 10)) {
            px = rgb565(74, 96, 168);
            if (((lx / 16 + ly / 16) & 1) == 0) px = rgb565(92, 116, 190);
            if (ly < top + 5) px = GOLD; /* barra dourada da borda */
            px = dim565(px, light ? 100 : 72);
        }
        if (!s_care_scene.covered && !angry) {
            /* contorno tracejado + seta: convida a arrastar */
            float ring = fg_ellipse_n(lx, ly, 103, top + 4, 58, 12);
            if (ring <= 1.0f && ring > 0.86f && ((lx + ly) / 6) % 2 == 0)
                px = rgb565(255, 200, 70);
            int ay = top - 16 + (int)(3.0f * sinf(s_t * 4.0f));
            if (fg_seg(lx, ly, 103, ay + 10, 103, ay, 2.2f) > 0.25f
                || fg_seg(lx, ly, 103, ay, 96, ay + 7, 2.2f) > 0.25f
                || fg_seg(lx, ly, 103, ay, 110, ay + 7, 2.2f) > 0.25f)
                px = rgb565(255, 200, 70);
        }
        if (s_care_scene.dormir_drag == 2) { /* arrastando: alvo */
            int mid = (JQ_DORMIR_BLANKET_COVERED_Y
                       + JQ_DORMIR_BLANKET_OPEN_Y) / 2;
            if (ly == mid && lx >= 44 && lx <= 162 && (lx / 6) % 2 == 0)
                px = rgb565(255, 220, 150);
        }
        /* cordinha do abajur: fio + bolinha, balanca ao puxar */
        {
            int swing = s_care_scene.cord_ms >= 0
                ? (int)(5.0f * sinf(s_care_scene.cord_ms * 0.02f)
                        * (1.0f - s_care_scene.cord_ms / 900.0f))
                : (int)(1.5f * sinf(s_t * 2.0f));
            int bx = JQ_DORMIR_CORD_X + swing;
            int by = JQ_DORMIR_CORD_BALL_Y + s_care_scene.cord_pull;
            if (fg_seg(lx, ly, JQ_DORMIR_CORD_X, JQ_DORMIR_CORD_TOP_Y,
                       bx, by, 1.6f) > 0.25f)
                px = rgb565(230, 220, 200);
            if (in_circle(lx, ly, bx, by, 5)) px = GOLD;
            if (in_circle(lx, ly, bx - 2, by - 2, 2)) px = WHITE;
            if (!sleeping && !angry) { /* destaque pulsante */
                int rr = 9 + (int)(2.0f * sinf(s_t * 4.0f));
                if (fg_ring(lx, ly, bx, by, rr, 1.6f) > 0.25f
                    && ((lx + ly) / 5) % 2 == 0)
                    px = rgb565(255, 200, 70);
            }
        }
        /* Zzz subindo a esquerda enquanto dorme (sem sonho/resmungo) */
        if (sleeping && !jq_dormir_dream_visible(&s_care_scene)
            && s_care_scene.grumble_ms < 0)
            for (int i = 0; i < 3; i++) {
                float k = fmodf(s_t * 0.32f + i / 3.0f, 1.0f);
                int zx = 52 - i * 6 + (int)(4 * k);
                int zy = 104 - i * 18 - (int)(10 * k);
                if (text_hit("Z", zx, zy, 3, lx, ly))
                    px = rgb565(190, 214, 255);
            }
        /* balao de sonho: nuvem por codigo + icone sem sprite */
        if (jq_dormir_dream_visible(&s_care_scene)) {
            int cx = 178, cy = 76;
            if (in_circle(lx, ly, 152, 96, 4)
                || in_circle(lx, ly, 162, 88, 6))
                px = rgb565(240, 244, 255); /* trilha da nuvem */
            int cloud = in_circle(lx, ly, cx - 18, cy + 4, 13)
                     || in_circle(lx, ly, cx, cy - 6, 16)
                     || in_circle(lx, ly, cx + 18, cy + 4, 13)
                     || in_rrect(lx, ly, cx - 26, cy - 2, cx + 26,
                                 cy + 14, 8);
            if (cloud) px = rgb565(246, 248, 255);
            if (s_care_scene.dream == JQ_DREAM_OSSO) {
                int bone = in_rrect(lx, ly, cx - 13, cy - 3, cx + 13,
                                    cy + 5, 4)
                        || in_circle(lx, ly, cx - 13, cy - 4, 6)
                        || in_circle(lx, ly, cx - 13, cy + 6, 6)
                        || in_circle(lx, ly, cx + 13, cy - 4, 6)
                        || in_circle(lx, ly, cx + 13, cy + 6, 6);
                int edge = in_rrect(lx, ly, cx - 15, cy - 5, cx + 15,
                                    cy + 7, 5)
                        || in_circle(lx, ly, cx - 13, cy - 4, 8)
                        || in_circle(lx, ly, cx - 13, cy + 6, 8)
                        || in_circle(lx, ly, cx + 13, cy - 4, 8)
                        || in_circle(lx, ly, cx + 13, cy + 6, 8);
                if (edge) px = rgb565(190, 150, 100);
                if (bone) px = rgb565(252, 240, 214);
            } else if (s_care_scene.dream == JQ_DREAM_BOLA) {
                if (in_circle(lx, ly, cx, cy + 1, 14)) {
                    px = lx < cx - 4 ? rgb565(232, 76, 66)
                       : lx > cx + 5 ? rgb565(70, 130, 220)
                                     : rgb565(252, 200, 70);
                    if (in_circle(lx, ly, cx - 5, cy - 5, 4)) px = WHITE;
                }
                if (fg_ring(lx, ly, cx, cy + 1, 14, 1.6f) > 0.25f)
                    px = rgb565(90, 70, 80);
            } else { /* jabuticaba: paleta real do Comer */
                static const int JB[3][2] = { {-8, 4}, {7, 6}, {0, -6} };
                for (int i = 0; i < 3; i++) {
                    int jx = cx + JB[i][0], jy = cy + JB[i][1];
                    if (in_circle(lx, ly, jx, jy, 9))
                        px = rgb565(56, 28, 82);
                    if (in_circle(lx, ly, jx - 3, jy - 3, 3))
                        px = rgb565(190, 170, 232);
                }
                if (fg_ellipse_n(lx, ly, cx + 8, cy - 13, 8, 4) <= 1.0f)
                    px = rgb565(90, 180, 90); /* folhinha */
            }
        }
        /* balao de fala: resmungo, acordar puto ou bocejo */
        const char *say = angry ? "EI! DORMIR!"
                        : s_care_scene.grumble_ms >= 0
                              ? (s_care_scene.grumbles >= 2 ? "PARA.."
                                                            : "HMM..")
                        : !sleeping
                              && jq_dormir_too_tired(s_jq.needs.energy)
                              ? "AAAH.. SONO" : NULL;
        if (say) {
            int bw = (int)strlen(say) * 4 + 14;
            int bcx = 172;
            if (in_rrect(lx, ly, bcx - bw / 2, 62, bcx + bw / 2, 80, 7))
                px = WHITE;
            if (in_tri(lx, ly, bcx - 16, 80, bcx - 6, 80, bcx - 22, 92))
                px = WHITE;
            if (scene_text(say, bcx, 67, 1, lx, ly, &out) && out == WHITE)
                px = angry ? rgb565(200, 40, 40) : DARK;
        }
        /* bolinhas da paciencia (1/3, 2/3, 3/3) */
        if (s_care_scene.grumbles > 0 || angry)
            for (int i = 0; i < 3; i++)
                if (in_circle(lx, ly, 40 + i * 18, 74, 5))
                    px = i < s_care_scene.grumbles
                             ? (angry ? rgb565(232, 70, 70) : GOLD) : DARK;
        /* selo da penalidade, so quando ela aconteceu */
        if (angry && s_care_scene.wake_penalty) {
            if (in_rrect(lx, ly, 72, 168, 140, 186, 7))
                px = rgb565(200, 40, 40);
            if (scene_text("-10 HUMOR", 106, 173, 1, lx, ly, &out)
                && out == WHITE)
                px = WHITE;
        }
        if (angry) { /* vinheta vermelha, igual a dor de barriga */
            int dx = lx - 116, dy = ly - 116;
            int d2 = dx * dx + dy * dy;
            if (d2 > 102 * 102)
                px = blend565(px, rgb565(200, 40, 40),
                              d2 > 112 * 112 ? 70 : 40);
        }
        /* barra de energia (vermelha < 20, risco branco no 50) */
        if (lx >= 86 && lx <= 146 && ly >= 60 && ly <= 64) {
            int en = s_jq.needs.energy;
            if (en < 0) en = 0;
            if (en > 100) en = 100;
            px = lx - 86 <= 60 * en / 100
                     ? (en < JQ_DORMIR_TIRED_BELOW ? rgb565(232, 70, 70)
                        : rgb565(160, 170, 255))
                     : DARK;
            if (lx == 86 + 60 * 50 / 100) px = WHITE;
            return px;
        }
        return px;
    }
}

/* ---------- Botoes e menus em alta resolucao (jq_ui.h) ---------- */
static uint16_t ui_mix(uint16_t a, uint16_t b, float k) {
    return k <= 0 ? a : k >= 1 ? b : blend565(a, b, (int)(k * 100.0f + 0.5f));
}

/* Disco com sombra, degrade, brilho no topo, aro e icone branco. */
static uint16_t ui_button(uint16_t px, float fx, float fy, float cx, float cy, float r,
                          const uint8_t c[3], jq_icon_t icon, int ordem) {
    float x = fx - cx, y = fy - cy;
    if (x < -r - 7 || x > r + 7 || y < -r - 7 || y > r + 9) return px;
    float s = s_fr.pop[ordem & 15];
    if (fabsf(cx - s_press_x) < 2 && fabsf(cy - s_press_y) < 2) s *= s_fr.press_s;
    if (s <= 0.02f) return px;
    y -= s_fr.float_y[ordem & 15]; /* flutua de leve (preparo) */
    x /= s; y /= s;
    float sombra = ui_circle(x, y - 3.0f, r);
    if (sombra < 4.0f) px = ui_mix(px, 0, 0.34f * ui_min(1.0f, (4.0f - sombra) / 5.0f));
    float d = ui_circle(x, y, r);
    if (d > 0.5f) return px;
    float g = (y / r + 1.0f) * 0.5f; /* claro em cima, fundo embaixo */
    uint16_t top = rgb565(c[0] + (255 - c[0]) * 35 / 100, c[1] + (255 - c[1]) * 35 / 100,
                          c[2] + (255 - c[2]) * 35 / 100);
    uint16_t corpo = ui_mix(top, rgb565(c[0] * 68 / 100, c[1] * 68 / 100, c[2] * 68 / 100), g);
    float luz = ui_box(x, y + r * 0.52f, r * 0.52f, r * 0.24f, r * 0.24f);
    corpo = ui_mix(corpo, 0xFFFF, 0.28f * ui_cov(luz));
    corpo = ui_mix(corpo, rgb565(255, 248, 235), ui_cov(-(d + 1.6f))); /* aro */
    float k = r * 0.62f / 10.0f, di = ui_icon(icon, x / k, y / k) * k;
    corpo = ui_mix(corpo, rgb565(70, 40, 40), 0.35f * ui_cov(ui_icon(icon, x / k, (y - 1.2f) / k) * k));
    corpo = ui_mix(corpo, rgb565(255, 252, 244), ui_cov(di));
    return ui_mix(px, corpo, ui_cov(d));
}

/* Texto na resolucao real, com sombra. */
static uint16_t ui_text(uint16_t px, const char *s, int cx, int y, int scale,
                        int hx, int hy) {
    /* caixa delimitadora: fora dela nem chama text_hit (perf) */
    int w = (int)strlen(s) * 4 * scale - scale;
    int x0 = cx * 2 - w / 2;
    if (hx < x0 || hx >= x0 + w + 2 || hy < y * 2 || hy >= y * 2 + 5 * scale + 2)
        return px;
    if (text_hit(s, cx * 2, y * 2, scale, hx, hy)) return rgb565(255, 250, 240);
    if (text_hit(s, cx * 2 + 2, y * 2 + 2, scale, hx, hy)) return ui_mix(px, 0, 0.6f);
    return px;
}

/* Ceu do menu: gradiente da LUT do preparo (linha x dither), astro,
 * estrelas, serras e chuva por cima. Sem cache escrito no desenho:
 * as faixas do LVGL leem s_fr em paralelo (perf 29/12/2026). */
static uint16_t ui_sky(float fx, float fy, int hx, int hy) {
    float nuv = s_fr.ui_nuv;
    uint16_t px = s_fr.grad[hy < 0 ? 0 : hy > 465 ? 465 : hy]
                            [(hx & 1) | ((hy & 1) << 1)];
    if (s_night > 0.2f && fy < 130 && nuv < 0.6f) {
        int gx = (int)(fx / 17), gy = (int)(fy / 17);
        unsigned h = (unsigned)(gx * 73 + gy * 151) * 2654435761u;
        float ex = gx * 17 + 3 + (h >> 8) % 11, ey = gy * 17 + 3 + (h >> 16) % 11;
        if ((h & 3) == 0 && fabsf(fx - ex) < 1.5f && fabsf(fy - ey) < 1.5f)
            px = ui_mix(px, rgb565(255, 248, 214),
                        s_night * s_fr.twinkle[h & 31] * (1 - nuv)
                        * ui_cov(ui_circle(fx - ex, fy - ey, 0.8f)));
    }
    int ax = s_fr.ax, ay = s_fr.ay, lua = s_fr.lua;
    float x = fx - ax, y = fy - ay;
    if (x > -40 && x < 40 && y > -40 && y < 40 && nuv < 1) {
        float d = ui_circle(x, y, 11);
        float halo_r = lua ? 26.0f : 26.0f + 8.0f * s_temp_heat;
        float halo = 1.0f - ui_min(1, ui_max(0, d) / halo_r);
        uint16_t cor = lua ? rgb565(236, 236, 255) : rgb565(255, 236, 160);
        px = ui_mix(px, cor, halo * halo * (lua ? 0.55f : 0.55f + 0.20f * s_temp_heat)
                    * (1 - nuv));
        if (lua) d = ui_max(d, -ui_circle(x - 6, y + 4, 10));
        px = ui_mix(px, lua ? rgb565(250, 246, 220) : rgb565(255, 246, 190), ui_cov(d) * (1 - nuv));
    }
    static const float NY[3] = { 52, 30, 78 };
    for (int n = 0; n < 3; n++) { /* nuvens passando */
        float dx = fx - s_fr.ui_cloud_cx[n], dy = fy - NY[n];
        if (dx < -34 || dx > 34 || dy < -20 || dy > 14) continue;
        float d = ui_min(ui_box(dx, dy - 3, 25, 7, 7), ui_min(ui_circle(dx + 8, dy, 10),
                         ui_circle(dx - 6, dy + 3, 13)));
        px = ui_mix(px, s_fr.nuvem_cor, ui_cov(d) * s_fr.nuvem_alpha);
    }
    {
        int sx = hx < 0 ? 0 : hx > 465 ? 465 : hx;
        px = ui_mix(px, s_fr.serra1_cor, ui_cov(s_fr.serra1[sx] - fy));
        px = ui_mix(px, s_fr.serra2_cor, ui_cov(s_fr.serra2[sx] - fy));
    }
    if (s_wet > 0.4f) { /* chuva */
        int col = (int)(fx / 9);
        if (fabsf(fx - col * 9 - 4) < 0.6f) {
            float queda = fmodf(fy - s_t * 130.0f - col * 47 + 9000.0f, 46.0f);
            if (queda < 8)
                px = ui_mix(px, rgb565(200, 224, 245), s_fr.rain_alpha);
        }
    }
    return px;
}

/* Texto alinhado a esquerda (rotulos das Configs): x,y logicos do
 * canto esquerdo/centro vertical, mesma fonte pixel do resto. */
/* A fonte 3x5 so e legivel em maiusculas: converte aqui. cy = centro. */
static uint16_t ui_text_left(uint16_t px, const char *s, int x, int cy,
                             int scale, int hx, int hy) {
    /* caixa delimitadora antes de copiar/converter (perf) */
    int wn = (int)strlen(s) * 4 * scale - scale;
    if (hx < x * 2 - 4 || hx > x * 2 + wn + 4
        || hy < cy * 2 - 5 * scale - 4 || hy > cy * 2 + 5 * scale + 4)
        return px;
    char up[48];
    size_t n = 0;
    for (; s[n] && n < sizeof up - 1; n++)
        up[n] = s[n] >= 'a' && s[n] <= 'z' ? (char)(s[n] - 32) : s[n];
    up[n] = 0;
    if (!n) return px;
    int w = (int)n * 4 * scale - scale; /* largura em px de tela (466) */
    return ui_text(px, up, x + w / 4, cy - (5 * scale + 2) / 4, scale, hx, hy);
}
static uint16_t ui_text_mid(uint16_t px, const char *s, int cx, int cy,
                            int scale, int hx, int hy) {
    int w = (int)strlen(s) * 4 * scale - scale;
    return ui_text_left(px, s, cx - w / 4, cy, scale, hx, hy);
}
static uint16_t ui_rrect(uint16_t px, float fx, float fy, float x0, float y0,
                         float x1, float y1, float r, uint16_t cor) {
    float d = ui_box(fx - (x0 + x1) * 0.5f, fy - (y0 + y1) * 0.5f,
                     (x1 - x0) * 0.5f, (y1 - y0) * 0.5f, r);
    return ui_mix(px, cor, ui_cov(d));
}

/* Configs: lista rolavel de cartoes escuros sobre o ceu dos menus
 * suaves (mockup aprovado 29/12). Controles chamam muse_settings_*
 * no toque; aqui so desenha o estado lido por cfg_refresh(). */
static uint16_t ui_configs_pixel(int hx, int hy) {
    static const char *const LB[JQ_CFG_COUNT] = {
        "Tempo tela", "Dormir no cabo", "Brilho", "Volume",
        "Alto-falante", "Wi-Fi", "Vibracao geral", "Sons",
        "Parear celular", "Bateria", "Sobre" };
    static const jq_icon_t IC[JQ_CFG_COUNT] = {
        JQI_RELOGIO, JQI_LUA, JQI_SOL, JQI_ALTOFALANTE, JQI_ALTOFALANTE,
        JQI_WIFI, JQI_VIBRACAO, JQI_NOTA, JQI_BLUETOOTH,
        JQI_BATERIA, JQI_INFO };
    static const uint8_t COR[JQ_CFG_COUNT][3] = {
        {90,140,220}, {120,110,200}, {240,180,60}, {240,140,80},
        {220,110,90}, {60,170,220}, {170,110,220}, {240,120,160},
        {70,130,230}, {90,200,110}, {140,150,170} };
    float fx = hx * 0.5f, fy = hy * 0.5f;
    uint16_t px = ui_sky(fx, fy, hx, hy);
    px = ui_text(px, "CONFIGS", 116, 22, 4, hx, hy);
    if (fy >= JQ_CFG_LIST_Y0 - 2 && fy <= JQ_CFG_LIST_Y1 + 2) {
        for (int i = 0; i < JQ_CFG_COUNT; i++) {
            int y0 = jq_cfg_row_y(i, s_cfg_scroll);
            int y1 = y0 + JQ_CFG_ROW_H;
            if (y1 < JQ_CFG_LIST_Y0 || y0 > JQ_CFG_LIST_Y1) continue;
            if (fy < y0 - 2 || fy > y1 + 2) continue;
            int cy = y0 + JQ_CFG_ROW_H / 2;
            px = ui_rrect(px, fx, fy, JQ_CFG_LIST_X0, y0,
                          JQ_CFG_LIST_X1, y1, 10, rgb565(24, 30, 48));
            /* icone em disquinho colorido, como nos menus suaves */
            static const uint8_t BRANCO[3] = { 255, 255, 255 };
            (void)BRANCO;
            float di = ui_circle(fx - JQ_CFG_ICON_CX, fy - cy, 12.5f);
            px = ui_mix(px, rgb565(COR[i][0], COR[i][1], COR[i][2]),
                        ui_cov(di));
            float dicon = ui_icon(IC[i], (fx - JQ_CFG_ICON_CX) / 1.15f,
                                      (fy - cy) / 1.15f);
            px = ui_mix(px, 0xFFFF, ui_cov(dicon * 1.15f));
            int duas = jq_cfg_is_slider((jq_cfg_item_t)i) || i == JQ_CFG_WIFI
                     || i == JQ_CFG_BLUETOOTH || i == JQ_CFG_BATERIA || i == JQ_CFG_SOBRE;
            px = ui_text_left(px, LB[i], JQ_CFG_LABEL_X, duas ? cy - 7 : cy, 3, hx, hy);
            if (jq_cfg_is_slider((jq_cfg_item_t)i)) {
                int v = i == JQ_CFG_BRILHO ? s_cfg_brightness : s_cfg_volume;
                int kx = jq_cfg_slider_x((jq_cfg_item_t)i, v);
                px = ui_rrect(px, fx, fy, JQ_CFG_SLIDER_X0, cy + 7,
                              JQ_CFG_SLIDER_X1, cy + 11, 2, rgb565(70, 80, 105));
                px = ui_rrect(px, fx, fy, JQ_CFG_SLIDER_X0, cy + 7,
                              kx, cy + 11, 2, rgb565(90, 200, 120));
                float dk = ui_circle(fx - kx, fy - (cy + 9), 6.0f);
                px = ui_mix(px, 0xFFFF, ui_cov(dk));
                px = ui_text_left(px, s_cfg_val[i], 176, cy - 7, 3, hx, hy);
            } else if (jq_cfg_is_stepper((jq_cfg_item_t)i)) {
                px = ui_text_mid(px, "<", JQ_CFG_STEPPER_MINUS_CX, cy, 3, hx, hy);
                px = ui_text_mid(px, s_cfg_val[i], 161, cy, 3, hx, hy);
                px = ui_text_mid(px, ">", JQ_CFG_STEPPER_PLUS_CX, cy, 3, hx, hy);
            } else if (jq_cfg_is_toggle((jq_cfg_item_t)i)) {
                int on = i == JQ_CFG_DORMIR_CARREGADO ? s_cfg_sleep_charged
                       : i == JQ_CFG_ALTOFALANTE ? s_cfg_speaker
                       : i == JQ_CFG_WIFI ? s_cfg_wifi_on
                       : i == JQ_CFG_VIBRACAO ? s_cfg_haptics
                       : i == JQ_CFG_SONS ? s_cfg_sons : s_cfg_ble_on;
                if (i == JQ_CFG_WIFI && jq_cfg_confirming(&s_cfg_confirm, 1, fg_now_ms()))
                    px = ui_text_left(px, "toque de novo", JQ_CFG_LABEL_X, cy + 7, 2, hx, hy);
                else if (i == JQ_CFG_WIFI || i == JQ_CFG_BLUETOOTH)
                    px = ui_text_left(px, s_cfg_val[i], JQ_CFG_LABEL_X, cy + 7, 2, hx, hy);
                px = ui_rrect(px, fx, fy, JQ_CFG_TOGGLE_X0, cy - 8,
                              JQ_CFG_TOGGLE_X1, cy + 8, 8,
                              on ? rgb565(70, 200, 110) : rgb565(80, 88, 110));
                float dk = ui_circle(fx - (on ? JQ_CFG_TOGGLE_X1 - 9
                                              : JQ_CFG_TOGGLE_X0 + 9), fy - cy, 6.5f);
                px = ui_mix(px, 0xFFFF, ui_cov(dk));
            } else { /* Bateria/Sobre: status embaixo do nome, sem cortar */
                px = ui_text_left(px, s_cfg_val[i], JQ_CFG_LABEL_X, cy + 7, 2, hx, hy);
            }
        }
        /* barrinha de rolagem discreta na borda direita */
        if (jq_cfg_scroll_max() > 0) {
            float frac = (float)s_cfg_scroll / jq_cfg_scroll_max();
            int ty = JQ_CFG_LIST_Y0 + 6
                   + (int)(frac * (JQ_CFG_LIST_Y1 - JQ_CFG_LIST_Y0 - 42));
            px = ui_rrect(px, fx, fy, 211, ty, 214, ty + 30, 1.5f,
                          rgb565(200, 210, 230));
        }
    }
    static const uint8_t ROXO[3] = { 112, 98, 140 };
    return ui_button(px, fx, fy, JQ_NAV_VOLTAR_CX, JQ_NAV_VOLTAR_CY,
                     JQ_NAV_VOLTAR_R, ROXO, JQI_VOLTAR, 5);
}

/* Lista de redes Wi-Fi: scan do SDK; rede aberta conecta, rede com
 * senha avisa pra usar o celular (sem teclado nesta entrega). */
static uint16_t ui_wifi_pixel(int hx, int hy) {
    float fx = hx * 0.5f, fy = hy * 0.5f;
    uint16_t px = ui_sky(fx, fy, hx, hy);
    px = ui_text(px, "WI-FI", 116, 22, 4, hx, hy);
    if (!s_cfg_wifi_on || s_cfg_ap_count == 0) /* legivel no ceu claro */
        px = ui_rrect(px, fx, fy, 30, 86, 202, 136, 10, rgb565(24, 30, 48));
    if (s_cfg_wifi_msg[0])
        px = ui_rrect(px, fx, fy, 40, 186, 192, 204, 8, rgb565(24, 30, 48));
    if (!s_cfg_wifi_on) {
        px = ui_text_mid(px, "Wi-Fi desligado", 116, 103, 3, hx, hy);
        px = ui_text_mid(px, "liga nas Configs", 116, 120, 3, hx, hy);
    } else if (s_cfg_ap_count == 0) {
        px = ui_text_mid(px, muse_wifi_scanning() ? "Procurando redes..."
                                              : "Nenhuma rede achada",
                     116, 103, 3, hx, hy);
        if (s_cfg_wifi.state == MUSE_WIFI_CONNECTED && s_cfg_wifi.ssid[0])
            px = ui_text_mid(px, s_cfg_wifi.ssid, 116, 120, 3, hx, hy);
    } else {
        for (int i = 0; i < s_cfg_ap_count; i++) {
            int y0 = 52 + i * 36, cy = y0 + 15;
            if (fy < y0 - 2 || fy > y0 + 32) continue;
            px = ui_rrect(px, fx, fy, JQ_CFG_LIST_X0, y0,
                          JQ_CFG_LIST_X1, y0 + 30, 9, rgb565(24, 30, 48));
            char ssid[20];
            snprintf(ssid, sizeof ssid, "%.19s", s_cfg_aps[i].ssid);
            px = ui_text_left(px, ssid, 38, cy, 3, hx, hy);
            px = ui_text_left(px, s_cfg_aps[i].secure ? "senha" : "aberta",
                              168, cy, 2, hx, hy);
        }
    }
    if (s_cfg_wifi_msg[0])
        px = ui_text_mid(px, s_cfg_wifi_msg, 116, 195, 2, hx, hy);
    static const uint8_t ROXO[3] = { 112, 98, 140 };
    return ui_button(px, fx, fy, JQ_NAV_VOLTAR_CX, JQ_NAV_VOLTAR_CY,
                     JQ_NAV_VOLTAR_R, ROXO, JQI_VOLTAR, 5);
}

/* Menu geral: 5 bolinhas 3+2 + titulo + voltar. */
static uint16_t ui_nav_pixel(int hx, int hy) {
    float fx = hx * 0.5f, fy = hy * 0.5f;
    static const uint8_t COR[5][3] = { {236,104,96}, {240,170,44},
        {60,150,226}, {150,110,222}, {128,138,152} };
    static const jq_icon_t IC[5] = { JQI_AGENDA, JQI_LUZ, JQI_SOL,
                                     JQI_BOLHAS, JQI_ENGRENAGEM };
    uint16_t px = ui_sky(fx, fy, hx, hy);
    for (int i = 0; i < 5; i++) {
        px = ui_button(px, fx, fy, NAV_ITEMS[i].x, NAV_ITEMS[i].y, JQ_NAV_ITEM_R - 2,
                       COR[i], IC[i], i);
        px = ui_text(px, NAV_ITEMS[i].label, NAV_ITEMS[i].x, NAV_ITEMS[i].y + 31, 3, hx, hy);
    }
    px = ui_text(px, "MENU", 116, 22, 4, hx, hy);
    /* voltar: bolinha suave igual a do Cuidar, so a setinha (Ti 29/12) */
    static const uint8_t ROXO[3] = { 112, 98, 140 };
    return ui_button(px, fx, fy, JQ_NAV_VOLTAR_CX, JQ_NAV_VOLTAR_CY,
                     JQ_NAV_VOLTAR_R, ROXO, JQI_VOLTAR, 5);
}

/* Menu dos fidgets: mesmo ceu, escurecido, uma cor por brinquedo. */
static uint16_t ui_fidgets_pixel(int lx, int ly, int hx, int hy) {
    static const uint8_t COR[12][3] = {
        { 40,150,226 }, { 236,128,70 }, { 222,156,30 }, { 84,176,70 },
        { 214,104,48 }, { 136,104,220 }, { 36,168,150 }, { 168,160,36 },
        { 70,128,214 }, { 46,170,112 }, { 226,80,128 }, { 96,88,112 } };
    static const char *const LB[12] = { "BOLHA", "APERTAR", "SPINNER", "CATRACA", "VIOLAO",
        "BOLINHA", "LABIRINTO", "ZIPER", "NEWTON", "BOLHAS", "DINO", "VOLTAR" };
    static const int KIND[12] = { 0, 1, 2, 4, 3, 5, 6, 7, 8, 9, 10, 0 };
    float fx = hx * 0.5f, fy = hy * 0.5f;
    uint16_t px = ui_mix(ui_sky(fx, fy, hx, hy), rgb565(16, 12, 30), 0.52f);
    for (int i = 0; i < 12; i++) {
        int cx = FG_MENU[i].x, cy = FG_MENU[i].y;
        if (lx < cx - 30 || lx > cx + 30 || ly < cy - 26 || ly > cy + 34) continue;
        px = ui_button(px, fx, fy, cx, cy, 18, COR[i], i == 11 ? JQI_VOLTAR : JQI_NADA, i);
        float s = s_fr.pop[i];
        if (i < 11 && s >= 0.99f) {
            /* encolhe o desenho pra caber dentro do disco */
            float yy = fy - s_fr.float_y[i] - cy;
            float a = fg_icon(KIND[i], cx + (int)lroundf((fx - cx) * 1.3f),
                              cy + (int)lroundf(yy * 1.3f), cx, cy);
            if (a > 0) px = ui_mix(px, 0xFFFF, a);
        }
        int lc = cx + (cy > 150 ? (i % 4 == 0 ? 9 : i % 4 == 3 ? -9 : 0) : 0);
        px = ui_text(px, LB[i], lc, cy + 23, 2, hx, hy);
    }
    return px;
}

/* Cuidar: botao com anel mostrando o quanto falta. */
static uint16_t ui_care(uint16_t px, int hx, int hy) {
    static const uint8_t COR[6][3] = { {232,140,40}, {50,156,224}, {232,86,130},
                                       {130,104,214}, {54,168,96}, {76,84,168} };
    static const jq_icon_t IC[6] = { JQI_COMIDA, JQI_GOTA, JQI_BOLA, JQI_LIVRO, JQI_CRUZ, JQI_LUA };
    const int need[6] = { s_jq.needs.satiety, s_jq.needs.hygiene, s_jq.needs.affection,
                          s_jq.needs.study, s_jq.needs.health, s_jq.needs.energy };
    float fx = hx * 0.5f, fy = hy * 0.5f;
    for (int i = 0; i < 6; i++) {
        float x = fx - CARE[i].x, y = fy - CARE[i].y;
        if (x < -37 || x > 37 || y < -27 || y > 34) continue;
        uint16_t antes = px;
        float s = s_fr.pop[i];
        float yy = y - s_fr.float_y[i];
        float anel = fabsf(ui_circle(x, yy, 19.5f * s)) - 1.7f;
        if (anel < 0.5f && s > 0.5f) {
            float volta = atan2f(x, -yy) / 6.2831853f; /* 0 no topo, horario */
            if (volta < 0) volta += 1.0f;
            int v = need[i];
            uint16_t cor = volta * 100.0f > v ? rgb565(60, 48, 62)
                         : v < 30 ? rgb565(244, 80, 74) : v < 60 ? rgb565(255, 196, 60)
                                                                : rgb565(110, 224, 110);
            px = ui_mix(px, cor, ui_cov(anel));
        }
        px = ui_button(px, fx, fy, CARE[i].x, CARE[i].y, 16.5f, COR[i], IC[i], i);
        /* dormindo: so a lua responde, o resto fica apagado */
        if (s_jq.sleeping && i != 5) px = ui_mix(antes, px, 0.3f);
        const char *nome = s_jq.sleeping && i == 5 ? "ACORDAR" : CARE[i].label;
        if (!s_jq.sleeping || i == 5) { /* nome em pilula escura */
            float meia = (float)strlen(nome) * 3.0f + 2.0f;
            /* os dois de baixo puxam pro meio: a borda redonda cortava */
            int nx = CARE[i].x + (CARE[i].y > 150
                                  ? (CARE[i].x < 116 ? 12 : -12) : 0);
            px = ui_rrect(px, fx, fy, nx - meia, CARE[i].y + 19.5f,
                          nx + meia, CARE[i].y + 31.0f, 5.5f,
                          rgb565(52, 44, 58));
            px = ui_text(px, nome, nx, CARE[i].y + 22, 3, hx, hy);
        }
    }
    return px;
}

static uint16_t fg_raw(int lx, int ly) {
    switch (s_page) {
    case PAGE_BOLHA: return fg_bubble_pixel(lx, ly);
    case PAGE_SPINNER: return fg_spinner_pixel(lx, ly);
    case PAGE_VIOLAO: return fg_guitar_pixel(lx, ly);
    case PAGE_CATRACA: return fg_ratchet_pixel(lx, ly);
    case PAGE_BOLINHA: return fg_ball_pixel(lx, ly);
    case PAGE_LABIRINTO: return fg_maze_pixel(lx, ly);
    case PAGE_ZIPER: return fg_zipper_pixel(lx, ly - 14);
    case PAGE_NEWTON: return fg_newton_pixel(lx, ly);
    case PAGE_BOLHAS: return fg_freebubbles_pixel(lx, ly);
    case PAGE_DINO: return fg_dino_pixel(lx, ly);
    default: return 0;
    }
}

static int luma(uint16_t c) { return ((c >> 11) * 2 + ((c >> 5) & 63) + (c & 31) * 2) * 255 / 187; }

/* Visual 8-bit colorido (v10), substituido pelo branco AMOLED
 * (30/12/2026); mantido como referencia, sem uso. */
static uint16_t __attribute__((unused)) fg_styled(int lx, int ly) {
    static const uint8_t COR[10][3] = {
        { 120, 214, 255 }, { 255, 122, 160 }, { 255, 200, 90 }, { 160, 232, 120 },
        { 255, 160, 90 }, { 186, 160, 255 }, { 120, 232, 210 }, { 230, 230, 120 },
        { 150, 200, 255 }, { 150, 240, 170 } };
    if (lx <= 7 && ly >= 100 && ly <= 132) return rgb565(255, 248, 235); /* voltar */
    if (s_page == PAGE_APERTAR) return fg_squeeze_pixel(lx, ly);
    int i = s_page == PAGE_BOLHA ? 0 : s_page == PAGE_SPINNER ? 2 : s_page == PAGE_CATRACA ? 3
          : s_page == PAGE_VIOLAO ? 4 : s_page == PAGE_BOLINHA ? 5 : s_page == PAGE_LABIRINTO ? 6
          : s_page == PAGE_ZIPER ? 7 : s_page == PAGE_NEWTON ? 8 : s_page == PAGE_BOLHAS ? 9 : 1;
    int bx = lx & ~1, by = ly & ~1, v = 0;
    for (int k = 0; k < 4; k++) { /* o mais aceso do bloco: traco fino nao some */
        int c = luma(fg_raw(bx + (k & 1), by + (k >> 1)));
        if (c > v) v = c;
    }
    if (s_page == PAGE_LABIRINTO) { /* parede de fora, que nao era desenhada */
        int dx = bx - 116, dy = by - 116, d2 = dx * dx + dy * dy;
        if (d2 >= 111 * 111 && d2 <= 114 * 114) v = 230;
    }
    if (v > 255) v = 255;
    return rgb565(COR[i][0] * v / 255, COR[i][1] * v / 255, COR[i][2] * v / 255);
}

static uint16_t pixel_at(int lx, int ly, int hx, int hy) {
    if (lx < 0 || lx >= JQ_ART_W || ly < 0 || ly >= JQ_ART_W) return 0;
    if (s_page == PAGE_AOD) return aod_pixel(lx, ly);
    if (s_page == PAGE_SONO) return sono_pixel(lx, ly);
    if (s_page == PAGE_CARREGANDO) return carregando_pixel(lx, ly);
    { uint16_t po; if (popup_overlay(lx, ly, &po)) return po; }
    if (s_page == PAGE_NAVEGACAO) return ui_nav_pixel(hx, hy);
    if (s_page == PAGE_CONFIGS) return ui_configs_pixel(hx, hy);
    if (s_page == PAGE_WIFI) return ui_wifi_pixel(hx, hy);
    if (fg_page_index() >= 0) { /* fidgets: branco puro sobre preto AMOLED.
                                   Cache local: este caminho e a amostragem
                                   de celula; a faixa do scale tem o dela. */
        jq_fgd_row_t cache;
        jq_fgd_row_init(&cache);
        int v = (int)(255.0f * jq_fgd_sample(&s_fgd, &cache, hx * 0.5f,
                                             hy * 0.5f, hy) + 0.5f);
        return rgb565(v, v, v);
    }
    if (s_page == PAGE_ESTUDAR) return estudar_pixel(lx, ly);
    if (s_page == PAGE_SAUDE) return saude_pixel(lx, ly);
    if (s_page == PAGE_BRINCAR) return brincar_pixel(lx, ly);
    if (care_scene_is_page(s_page)) return care_scene_pixel(lx, ly);
    if (s_page == PAGE_MENU) return ui_fidgets_pixel(lx, ly, hx, hy);
    if (s_page == PAGE_NEWTON) return fg_newton_pixel(lx, ly);
    if (s_page == PAGE_BOLHAS) return fg_freebubbles_pixel(lx, ly);
    if (s_page == PAGE_DINO) return fg_dino_pixel(lx, ly);
    if (s_page == PAGE_BOLHA) return fg_bubble_pixel(lx, ly);
    if (s_page == PAGE_APERTAR) return fg_squeeze_pixel(lx, ly);
    if (s_page == PAGE_SPINNER) return fg_spinner_pixel(lx, ly);
    if (s_page == PAGE_VIOLAO) return fg_guitar_pixel(lx, ly);
    if (s_page == PAGE_CATRACA) return fg_ratchet_pixel(lx, ly);
    if (s_page == PAGE_BOLINHA) return fg_ball_pixel(lx, ly);
    if (s_page == PAGE_LABIRINTO) return fg_maze_pixel(lx, ly);
    if (s_page == PAGE_ZIPER) return fg_zipper_pixel(lx, ly);
    uint16_t out;
    int hit;
    /* com balao de resposta na tela, relogio sai da frente (v9) */
    if (s_page != PAGE_CLIMA && s_page != PAGE_AGENDA
        && !((s_page == PAGE_RESPONDENDO || s_page == PAGE_ESCUTA) && s_cap.n)
        && (hit = clock_overlay(lx, ly, &out))) return out;
    if (s_page == PAGE_HOME && battery_overlay(lx, ly, 116, 31, &out))
        return out;
    if (s_page == PAGE_CUIDAR && care_overlay(lx, ly, &out)) return out;
    if (clima_overlay(lx, ly, &out)) return out;
    if (agenda_overlay(lx, ly, &out)) return out;
    /* dica do toque pra calar entra com alpha (fade), entao e
     * misturada sobre a cena mais abaixo, nao retorno direto */
    uint16_t hush_out = 0;
    int hush_alpha = 0;
    int hush_hit = hush_hint_overlay(lx, ly, &hush_out, &hush_alpha);
    if ((s_page == PAGE_RESPONDENDO || s_page == PAGE_ESCUTA) && balloon_overlay(lx, ly, &out))
        return out;
    if (activity_overlay(lx, ly, &out)) return out;
    if (activity_face_overlay(lx, ly, &out)) return out;
    if (s_page == PAGE_RESPONDENDO && !s_cap.n && caption_overlay(lx, ly, s_caption, &out)) return out;
    if (s_page == PAGE_ESCUTA && !s_cap.n && caption_overlay(lx, ly, "OUVINDO", &out)) return out;
    /* cena + sprite */
    uint16_t px = bg_px(lx, ly);
    px = home_ambient(lx, ly, px);
    int dx = s_fr.dog_dx[s_page], dy;
    int span = s_fr.dog_span[s_page];
    int tall = s_fr.dog_tall[s_page]; /* respirando (preparo) */
    int top = s_fr.dog_top[s_page];
    dy = top;
    int torta = 0; /* cabeca inclinada por faixas, como no Estudar */
    {
        jq_pedido_t k = ped_na_tela();
        if (k == JQ_PED_CARINHO /* chega perto da tela; com bafo de frio ou */
            && s_temp_cold <= 0.15f && s_temp_heat <= 0.15f) { /* suor, nao:
                                  esses efeitos ficam na posicao normal */
            int g = span * 22 / 100;
            dx -= g / 2; dy -= g - 4; span += g; tall += g;
        }
        if (k == JQ_PED_SUJEIRA) torta = (int)(8 * sinf((s_t - s_ped_t0) * 14));
        if (k == JQ_PED_DODOI) torta = -6;
    }
    if (lx >= dx && lx < dx + span && ly >= dy && ly < dy + tall) {
        int sx = (lx - dx) * JQ_DOG_W / span;
        int sy = (ly - dy) * JQ_DOG_W / tall;
        if (torta && sy < 92) {
            sx -= torta * (92 - sy) / 92;
            sx = sx < 0 ? 0 : sx >= JQ_DOG_W ? JQ_DOG_W - 1 : sx;
        }
        uint8_t idx = DOG_PIX[s_dog][sy * JQ_DOG_W + sx];
        if (idx) px = DOG_PAL[s_dog][idx];
        uint16_t fc;
        if (face_overlay(sx, sy, &fc)) px = fc;
    }
    if (s_page == PAGE_CUIDAR && s_jq.sleeping) px = dim565(px, 45);
    px = clima_accessory(lx, ly, px);
    px = temp_dog_overlay(lx, ly, px);
    px = ped_extras(px, lx, ly);
    /* coracoezinhos subindo quando ele esta feliz */
    if (s_page == PAGE_HOME && s_dog == D_FELIZ) {
        for (int i = 0; i < 3; i++) {
            int hx = s_fr.heart_hx[i];
            int hy = s_fr.heart_hy[i];
            if (in_circle(lx, ly, hx - 3, hy, 3) || in_circle(lx, ly, hx + 3, hy, 3)
                || (ly >= hy && ly <= hy + 7 && abs(lx - hx) <= 7 - (ly - hy)))
                px = rgb565(255, 106, 138);
        }
    }
    if (hush_hit) px = blend565(px, hush_out, hush_alpha);
    if ((hit = weather_overlay(lx, ly, &out))) px = blend565(px, out, 65);
    /* fade de volta do AOD */
    float fp = (s_t - s_home_fade_start) / 0.45f;
    if (fp >= 0.0f && fp < 1.0f) px = dim565(px, 25 + (int)(75 * fp));
    return px;
}

static uint16_t ui_layer(uint16_t px, int hx, int hy);
uint16_t muse_pixel_cell_rgb565(int x, int y) {
    ensure_init();
    int lx = (x * 2 + 1) * JQ_ART_W / 128;
    int ly = (y * 2 + 1) * JQ_ART_W / 128;
    int hx = lx * 2 > 465 ? 465 : lx * 2;
    int hy = ly * 2 > 465 ? 465 : ly * 2;
    uint16_t px = ui_layer(pixel_at(lx, ly, hx, hy), hx, hy);
    return px;
}

/* Balaozinho de pensamento com a mesma bolinha do Cuidar. */
static uint16_t ped_balao(uint16_t px, float fx, float fy) {
    static const uint8_t C[JQ_PED_COUNT][3] = { {0,0,0},
        {54,168,96}, {232,140,40}, {76,84,168}, {50,156,224},
        {232,86,130}, {232,86,130} };
    static const jq_icon_t I[JQ_PED_COUNT] = { JQI_LUA,
        JQI_CRUZ, JQI_COMIDA, JQI_LUA, JQI_GOTA, JQI_CORACAO, JQI_BOLA };
    /* duas bolinhas subindo da cabeca e a nuvem */
    static const float D[3][3] = {
        { 160, 106, 3.5f }, { 167, 96, 5.5f },
        { JQ_PED_CX, JQ_PED_CY, JQ_PED_R } };
    jq_pedido_t k = ped_na_tela();
    float g = (s_t - s_ped_t0) / 0.4f;
    uint16_t dk = rgb565(74, 42, 34), wh = rgb565(255, 250, 240);
    for (int i = 0; i < 3; i++) {
        float r = D[i][2] * (i == 2 ? ui_pop_in(s_t - s_ped_t0 - 0.16f)
                                    : g > 0.3f * i ? 1.0f : 0.0f);
        if (r <= 0) continue;
        float d = ui_circle(fx - D[i][0], fy - D[i][1], r);
        if (d < 2.2f) px = ui_mix(px, dk, ui_cov(d - 1.6f));
        if (d < 0.5f) px = ui_mix(px, wh, ui_cov(d));
    }
    if (g > 0.8f)
        px = ui_button(px, fx, fy, JQ_PED_CX, JQ_PED_CY, 19, C[k], I[k], 2);
    return px;
}

static uint16_t ui_layer(uint16_t px, int hx, int hy) {
    if (s_popup_until > s_t) return px; /* popup de dado por cima */
    float fx = hx * 0.5f, fy = hy * 0.5f;
    /* caixa delimitadora dos botoes: fora dela nem chama ui_button */
    if (s_page == PAGE_HOME
        && !((fy >= 168 && fy <= 218) || (fy >= 46 && fy <= 90
              && fx >= 182 && fx <= 226)
             || (ped_na_tela() && fy >= 38 && fy <= 116
                 && fx >= 150 && fx <= 220)))
        return px;
    if (s_page == PAGE_CUIDAR && (fy < 42 || fy > 238)) return px;
    static const uint8_t ROXO[3] = { 112, 98, 140 };
    if (s_page == PAGE_HOME) {
        static const uint8_t ROSA[3] = { 232, 86, 130 }, OURO[3] = { 226, 156, 46 },
                             NOITE[3] = { 76, 84, 168 };
        px = ui_button(px, fx, fy, JQ_NAV_CUIDAR_CX, JQ_NAV_CUIDAR_CY, 15, ROSA, JQI_CORACAO, 0);
        px = ui_button(px, fx, fy, JQ_NAV_MENU_CX, JQ_NAV_MENU_CY, 15, OURO, JQI_MENU, 1);
        if (ped_na_tela()) return ped_balao(px, fx, fy);
        return ui_button(px, fx, fy, MOON_X, MOON_Y, 12, NOITE, JQI_LUA, 2);
    }
    if (s_page == PAGE_CUIDAR)
        return ui_button(ui_care(px, hx, hy), fx, fy, 116, 212, 12, ROXO, JQI_VOLTAR, 6);
    int sem_voltar = s_page == PAGE_NAVEGACAO || s_page == PAGE_MENU || s_page == PAGE_AOD
        || s_page == PAGE_CONFIGS || s_page == PAGE_WIFI /* voltar proprio embaixo */
        || s_page == PAGE_SONO || s_page == PAGE_CARREGANDO || s_page == PAGE_BRINCAR
        || s_page == PAGE_ESTUDAR || care_scene_is_page(s_page)
        || (s_page >= PAGE_BOLHA && s_page <= PAGE_DINO)
        || ((s_page == PAGE_RESPONDENDO || s_page == PAGE_ESCUTA) && s_cap.n);
    if (!sem_voltar) px = ui_button(px, fx, fy, BACK_X, BACK_Y, 12, ROXO, JQI_VOLTAR, 0);
    return px;
}

/* Redesenho sob demanda (perf 29/12/2026): o SDK pergunta o modo a
 * cada frame (patch JUQUINHA_REDRAW no install_v3). Configs/Wi-Fi
 * parados nao repintam: assinatura do conteudo (rolagem, valores,
 * estado do Wi-Fi, segundo) manda. Home/Menu/Cuidar repintam
 * inteiros no teto de 12,5 fps. Troca de tela sempre repinta, pra
 * nao sobrar resto de texto fino do quadro anterior. */
static unsigned cfg_signature(void) {
    unsigned h = 2166136261u;
    int vals[16] = { s_page, s_cfg_scroll, s_cfg_sleep_s,
        s_cfg_sleep_charged, s_cfg_brightness, s_cfg_volume,
        s_cfg_speaker, s_cfg_wifi_on, s_cfg_haptics, s_cfg_sons,
        s_cfg_ble_on, s_cfg_ap_count, (int)s_cfg_ap_gen,
        (int)s_cfg_wifi.state, s_battery_pct, (int)s_t };
    for (int i = 0; i < 16; i++) {
        h ^= (unsigned)(vals[i] + 0x9e3779b9u + (h << 6) + (h >> 2));
        h *= 16777619u;
    }
    for (int i = 0; i < JQ_CFG_COUNT; i++)
        for (const char *c = s_cfg_val[i]; *c; c++)
            h = (h ^ (unsigned char)*c) * 16777619u;
    for (const char *c = s_cfg_wifi.ssid; *c; c++)
        h = (h ^ (unsigned char)*c) * 16777619u;
    for (const char *c = s_cfg_wifi_msg; *c; c++)
        h = (h ^ (unsigned char)*c) * 16777619u;
    for (int i = 0; i < s_cfg_ap_count && i < 6; i++) {
        for (const char *c = s_cfg_aps[i].ssid; *c; c++)
            h = (h ^ (unsigned char)*c) * 16777619u;
        h = (h ^ (unsigned)s_cfg_aps[i].secure) * 16777619u;
    }
    h = (h ^ (unsigned)jq_cfg_confirming(&s_cfg_confirm, 1, fg_now_ms()))
      * 16777619u;
    h = (h ^ (unsigned)muse_wifi_scanning()) * 16777619u;
    h = (h ^ (unsigned)(s_hour * 60 + s_min)) * 16777619u;
    return h;
}
int juquinha_redraw_mode(void) {
    static int last_page = -1, last_bucket = -1;
    static unsigned last_sig;
    jq_redraw_kind_t kind =
        s_page == PAGE_CONFIGS || s_page == PAGE_WIFI
            ? JQ_REDRAW_KIND_STATIC
        : s_page == PAGE_HOME || s_page == PAGE_NAVEGACAO
          || s_page == PAGE_MENU || s_page == PAGE_CUIDAR
          || s_page == PAGE_COMER /* arrastar: parcial deixa rastro */
          || s_page == PAGE_BANHO /* ferramentas idem */
          || s_page == PAGE_DORMIR /* cobertor/cordinha idem */
          || s_page == PAGE_ESTUDAR /* cartas/voo idem */
          || s_page == PAGE_SAUDE /* ferramentas idem */
          || s_page == PAGE_BRINCAR /* corrida/cartas idem */
          || fg_page_index() >= 0 /* linha fina branca: parcial perde */
            ? JQ_REDRAW_KIND_ANIMATED : JQ_REDRAW_KIND_PARTIAL;
    unsigned sig = kind == JQ_REDRAW_KIND_STATIC ? cfg_signature() : 0;
    int bucket = (int)(s_t / 0.08f); /* teto de 12,5 fps */
    jq_redraw_t mode = jq_redraw_decide(kind, sig, last_sig, bucket,
                                        last_bucket, s_page != last_page);
    if (mode == JQ_REDRAW_FULL) {
        last_sig = sig;
        last_bucket = bucket;
    }
    last_page = s_page;
    return (int)mode;
}
/* Compat com patch antigo do SDK: repinta inteira nas telas finas. */
int juquinha_full_redraw(void) {
    return fg_page_index() >= 0 || s_page == PAGE_CONFIGS || s_page == PAGE_WIFI
        || s_page == PAGE_NAVEGACAO || s_page == PAGE_MENU
        || s_page == PAGE_CUIDAR || s_page == PAGE_HOME
        || s_page == PAGE_COMER || s_page == PAGE_BANHO
        || s_page == PAGE_DORMIR || s_page == PAGE_ESTUDAR
        || s_page == PAGE_SAUDE || s_page == PAGE_BRINCAR;
}

void muse_pixel_scale(uint16_t *dst, int stride_px, int x0, int x1, int y0, int y1) {
    ensure_init();
    int size = s_size > 0 ? s_size : 466;
    /* Framebuffer logico por linha (perf 29/12/2026): nas telas que
     * desenham na grade 233, cada celula e calculada uma vez e
     * ampliada 2x, em vez de 4x por pixel de tela. Cache local da
     * faixa: as 2 draw units do LVGL nao compartilham nada. Telas
     * em resolucao cheia (Menu/Configs/Wi-Fi/fidgets) seguem por
     * pixel, com ceu da LUT e botoes na caixa deles. */
    int fidget = fg_page_index() >= 0;
    int logico = size == 466 && !fidget && s_page != PAGE_NAVEGACAO
              && s_page != PAGE_CONFIGS && s_page != PAGE_WIFI
              && s_page != PAGE_MENU;
    uint16_t row[JQ_ART_W];
    int row_ly = -1;
    jq_fgd_row_t fgd_cache; /* cache da faixa: draw units nao compartilham */
    jq_fgd_row_init(&fgd_cache);
    for (int y = y0; y <= y1; y++, dst += stride_px) {
        int ly = y * JQ_ART_W / size;
        if (logico && ly != row_ly) {
            row_ly = ly;
            int lx0 = x0 >> 1, lx1 = x1 >> 1;
            if (lx0 < 0) lx0 = 0;
            if (lx1 >= JQ_ART_W) lx1 = JQ_ART_W - 1;
            for (int lx = lx0; lx <= lx1; lx++)
                row[lx] = pixel_at(lx, ly, lx * 2, ly * 2);
        }
        for (int x = x0; x <= x1; x++) {
            int hx = x * 466 / size; if (hx > 465) hx = 465; if (hx < 0) hx = 0;
            int hy = y * 466 / size; if (hy > 465) hy = 465; if (hy < 0) hy = 0;
            uint16_t base;
            if (fidget && size == 466) { /* branco HD na resolucao real */
                int v = (int)(255.0f * jq_fgd_sample(&s_fgd, &fgd_cache,
                                                     hx * 0.5f, hy * 0.5f, hy)
                              + 0.5f);
                base = rgb565(v, v, v);
            } else {
                base = logico ? row[x >> 1]
                              : pixel_at(x * JQ_ART_W / size, ly, hx, hy);
            }
            dst[x - x0] = ui_layer(base, hx, hy);
        }
    }
}
