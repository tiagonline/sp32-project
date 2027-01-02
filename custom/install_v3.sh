#!/bin/sh
# Instala a v3 (grillme rodada 2) no SDK: AOD, Home dia/noite/chuva sem
# placas, relogio/legenda reais, atalhos tocaveis. Idempotente.
# Roda o install_fullscreen.sh (geometria/chrome) e troca o renderer.
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
sh "$ROOT/custom/install_fullscreen.sh"
DST="$ROOT/sdk/esp32/components/muse/avatar"
cat "$ROOT/custom/src/muse_pixel_juquinha_v3.c" > "$DST/muse_pixel.c"
printf '\n#include "juquinha_core.c"\n#include "weather_core.c"\n#include "fidget_core.c"\n#include "fidget_sound_core.c"\n' >> "$DST/muse_pixel.c"
cp "$ROOT/assets/juquinha_art_v3.h" "$DST/juquinha_art_v3.h"
cp "$ROOT/custom/include/jq_calendar.h" "$DST/jq_calendar.h"
cp "$ROOT/custom/include/jq_face.h" "$DST/jq_face.h"
cp "$ROOT/custom/include/jq_save.h" "$DST/jq_save.h"
cp "$ROOT/custom/include/jq_games.h" "$DST/jq_games.h"
cp "$ROOT/custom/include/jq_care_scenes.h" "$DST/jq_care_scenes.h"
cp "$ROOT/custom/include/jq_estudar.h" "$DST/jq_estudar.h"
cp "$ROOT/custom/include/jq_saude.h" "$DST/jq_saude.h"
cp "$ROOT/custom/include/jq_brincar.h" "$DST/jq_brincar.h"
cp "$ROOT/custom/include/jq_caption.h" "$DST/jq_caption.h"
cp "$ROOT/custom/include/jq_haptic.h" "$DST/jq_haptic.h"
cp "$ROOT/custom/include/jq_pedidos.h" "$DST/jq_pedidos.h"
cp "$ROOT/custom/include/jq_sndq.h" "$DST/jq_sndq.h"
cp "$ROOT/custom/include/jq_sky.h" "$DST/jq_sky.h"
cp "$ROOT/custom/include/jq_ui.h" "$DST/jq_ui.h"
cp "$ROOT/custom/include/jq_fgdraw.h" "$DST/jq_fgdraw.h"
cp "$ROOT/custom/include/jq_imu.h" "$DST/jq_imu.h"
cp "$ROOT/custom/include/jq_status.h" "$DST/jq_status.h"
cp "$ROOT/custom/include/jq_configs.h" "$DST/jq_configs.h"
cp "$ROOT/custom/src/juquinha.c" "$DST/juquinha_core.c"
cp "$ROOT/custom/include/juquinha.h" "$DST/juquinha.h"
cp "$ROOT/custom/include/weather.h" "$DST/weather.h"
cp "$ROOT/custom/src/weather.c" "$DST/weather_core.c"
cp "$ROOT/custom/include/fidget.h" "$DST/fidget.h"
cp "$ROOT/custom/src/fidget.c" "$DST/fidget_core.c"
cp "$ROOT/custom/include/fidget_sound.h" "$DST/fidget_sound.h"
cp "$ROOT/custom/src/fidget_sound.c" "$DST/fidget_sound_core.c"

python3 - "$ROOT" <<'PY'
import sys
root = sys.argv[1]
ui = f"{root}/sdk/esp32/components/muse/muse_ui.c"
s = open(ui).read()
if "JUQUINHA_V3_TAP" not in s:
    anchor = "static void on_canvas_clicked(lv_event_t *e)\n{\n    (void)e;"
    assert anchor in s, "ancora on_canvas_clicked muse_ui.c"
    s = s.replace(anchor, """/* JUQUINHA_V3_TAP: toque vira atalho/AOD/voltar/carinho no renderer v3. */
__attribute__((weak)) void juquinha_ui_tap(int x, int y) { (void)x; (void)y; }
static void on_canvas_clicked(lv_event_t *e)
{
    (void)e;
    {
        lv_point_t pt;
        lv_indev_get_point(lv_indev_active(), &pt);
        juquinha_ui_tap((int)pt.x, (int)pt.y);
        if (s_canvas) lv_obj_invalidate(s_canvas);
    }""", 1)
    open(ui, "w").write(s)
    print("patch tap muse_ui.c ok")
else:
    print("patch tap muse_ui.c ja aplicado")
PY
python3 - "$ROOT" <<'PY2'
import sys
root = sys.argv[1]
ui = f"{root}/sdk/esp32/components/muse/muse_ui.c"
s = open(ui).read()
if "JUQUINHA_FIDGET_TOUCH" not in s:
    anchor = "static void on_canvas_clicked(lv_event_t *e)"
    assert anchor in s, "ancora on_canvas_clicked muse_ui.c"
    s = s.replace(anchor, """/* JUQUINHA_FIDGET_TOUCH: pressionar/arrastar/soltar pro renderer (fidgets). */
__attribute__((weak)) void juquinha_ui_touch(int phase, int x, int y) { (void)phase; (void)x; (void)y; }
static void on_juquinha_touch(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    int phase = code == LV_EVENT_PRESSED ? 0 : code == LV_EVENT_PRESSING ? 1 : 2;
    lv_point_t pt;
    lv_indev_get_point(lv_indev_active(), &pt);
    juquinha_ui_touch(phase, (int)pt.x, (int)pt.y);
    if (s_canvas) lv_obj_invalidate(s_canvas);
}
static void on_canvas_clicked(lv_event_t *e)""", 1)
    reg = "lv_obj_add_event_cb(s_canvas, on_canvas_clicked, LV_EVENT_CLICKED, NULL);"
    assert reg in s, "registro on_canvas_clicked muse_ui.c"
    s = s.replace(reg, reg + """
    lv_obj_add_event_cb(s_canvas, on_juquinha_touch, LV_EVENT_PRESSED, NULL); /* JUQUINHA_FIDGET_TOUCH */
    lv_obj_add_event_cb(s_canvas, on_juquinha_touch, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(s_canvas, on_juquinha_touch, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(s_canvas, on_juquinha_touch, LV_EVENT_PRESS_LOST, NULL);""", 1)
    open(ui, "w").write(s)
    print("patch fidget touch muse_ui.c ok")
else:
    print("patch fidget touch muse_ui.c ja aplicado")
PY2
python3 - "$ROOT" <<'PY3'
import sys
ui = f"{sys.argv[1]}/sdk/esp32/components/muse/muse_ui.c"
s = open(ui).read()
if "JUQUINHA_CAPTION" not in s:
    anchor = "    bool fresh = muse_state_caption(caption, sizeof(caption), &s_caption_version);\n"
    assert anchor in s, "ancora caption muse_ui.c"
    layout = "    if (answer != s_answer || relaid) {\n"
    assert layout in s, "ancora answer muse_ui.c"
    s = s.replace(layout, "    answer = -1; /* JUQUINHA_CAPTION: tela cheia; a resposta vai no balao */\n" + layout, 1)
    s = s.replace(anchor, anchor + """    /* JUQUINHA_CAPTION: a resposta vai pro balao do renderer. */
    extern void juquinha_set_caption(const char *utf8) __attribute__((weak));
    if (fresh && juquinha_set_caption) juquinha_set_caption(caption);
""", 1)
    open(ui, "w").write(s)
    print("patch caption muse_ui.c ok")
else:
    print("patch caption muse_ui.c ja aplicado")
PY3
python3 - "$ROOT" <<'PY4'
import sys
k = f"{sys.argv[1]}/sdk/esp32/components/muse/Kconfig"
s = open(k).read()
if "JUQUINHA_SOUND" not in s:
    anchor = "    config CAPABILITIES_REGISTRY\n        bool\n"
    assert anchor in s, "ancora Kconfig CAPABILITIES_REGISTRY"
    # JUQUINHA_SOUND: liga o caminho de sons de app (som dos fidgets)
    s = s.replace(anchor, anchor + "        # JUQUINHA_SOUND\n        default y\n", 1)
    open(k, "w").write(s)
    print("patch Kconfig som ok")
PY4
python3 - "$ROOT" <<'PYH'
import sys
ui = f"{sys.argv[1]}/sdk/esp32/components/muse/muse_ui.c"
s = open(ui).read()
if "JUQUINHA_HUSH" not in s:
    a = "static void update_power(float now)\n{\n"
    assert a in s, "ancora update_power"
    s = s.replace(a, """/* JUQUINHA_HUSH: toque na resposta = aperta e solta o falar. Interrompe, e o
 * SDK descarta o toque curto (menos de 250 ms, HOLD_MS, nao vira fala). */
void juquinha_hush(void)
{
    muse_input_press(MUSE_PRESS_PANEL);
    muse_input_touch_talk(true);
    muse_input_touch_talk(false);
}

""" + a, 1)
    open(ui, "w").write(s)
    print("patch hush muse_ui.c ok")
else:
    print("patch hush muse_ui.c ja aplicado")
PYH
python3 - "$ROOT" <<'PYB'
import sys
ui = f"{sys.argv[1]}/sdk/esp32/components/muse/muse_input.c"
s = open(ui).read()
if "JUQUINHA_BOOT_TAP" not in s:
    a = "        own = update_prompt_press(own, up);   /* a press on the update's prompt confirms the update, only that */\n"
    assert a in s, "ancora update_prompt_press muse_input.c"
    s = s.replace(a, a + """        /* JUQUINHA_BOOT_TAP: bordas da tecla fisica de falar (BOOT
         * na 1.75) pro renderer alternar a tela no toque curto;
         * segurar continua push-to-talk do SDK. Bench/tela nao. */
        if (own & (MUSE_BTN_TALK_PRESS | MUSE_BTN_TALK_RELEASE)) {
            extern void juquinha_boot_edges(int, int, int, int, int64_t)
                __attribute__((weak));
            if (juquinha_boot_edges)
                juquinha_boot_edges(
                    (own & MUSE_BTN_TALK_PRESS) != 0,
                    (own & MUSE_BTN_TALK_RELEASE) != 0,
                    muse_state_asleep(),
                    muse_link_state() == MUSE_LINK_CONFIRM
                        || muse_menu_is_open()
                        || muse_passcode_locked_at_press()
                        || muse_local_press_prompting()
                        || muse_app_view_is_open()
                        || muse_video_is_open(),
                    esp_timer_get_time());
        }
""", 1)
    open(ui, "w").write(s)
    print("patch boot tap muse_input.c ok")
else:
    print("patch boot tap muse_input.c ja aplicado")
PYB
python3 - "$ROOT" <<'PYR'
import sys
ui = f"{sys.argv[1]}/sdk/esp32/components/muse/muse_ui.c"
s = open(ui).read()
# JUQUINHA_REDRAW: modo de redesenho do renderer (perf 29/12/2026):
# 0 = pula o frame (Configs/Wi-Fi parados), 1 = parcial do SDK,
# 2 = repinta inteira (texto fino sem resto). Migra o bloco antigo.
bloco_novo = """    /* JUQUINHA_REDRAW: 0 pula, 1 parcial, 2 inteira (texto fino). */
    extern int juquinha_redraw_mode(void) __attribute__((weak));
    if (juquinha_redraw_mode) {
        int jq_mode = juquinha_redraw_mode();
        if (jq_mode == 0) return;
        if (jq_mode == 2) {
            s_cells_valid = false;
            lv_obj_invalidate(s_canvas);
            return;
        }
    }
"""
bloco_velho = """    /* JUQUINHA_REDRAW: tela com texto fino repinta inteira. */
    extern int juquinha_full_redraw(void) __attribute__((weak));
    if (juquinha_full_redraw && juquinha_full_redraw()) {
        s_cells_valid = false;
        lv_obj_invalidate(s_canvas);
        return;
    }
"""
if bloco_novo in s:
    print("patch redesenho muse_ui.c ja aplicado")
elif bloco_velho in s:
    s = s.replace(bloco_velho, bloco_novo, 1)
    open(ui, "w").write(s)
    print("patch redesenho muse_ui.c migrado")
else:
    a = "    int size = (int)s_muse_src.header.w;\n    bool direct = muse_pixel_cell_rgb565"
    assert s.count(a) == 1, "ancora invalidate_muse"
    s = s.replace(a, bloco_novo + a, 1)
    open(ui, "w").write(s)
    print("patch redesenho muse_ui.c ok")
PYR
python3 - "$ROOT" <<'PYS'
import sys
st = f"{sys.argv[1]}/sdk/esp32/components/muse/muse_state.c"
s = open(st).read()
if "JUQUINHA_SLEEP_HOOK" not in s:
    a = """    portENTER_CRITICAL(&s_lock);
    s_asleep = asleep;
    s_sleep_changes++;
    portEXIT_CRITICAL(&s_lock);
    publish_awake();
}"""
    assert s.count(a) == 1, "ancora muse_state_set_asleep"
    s = s.replace(a, """    portENTER_CRITICAL(&s_lock);
    s_asleep = asleep;
    s_sleep_changes++;
    portEXIT_CRITICAL(&s_lock);
    publish_awake();
    /* JUQUINHA_SLEEP_HOOK: dormiu de verdade, o renderer desliga o
     * IMU no escuro (o render para e nao desligaria sozinho). */
    if (asleep) {
        extern void juquinha_on_sdk_sleep(void) __attribute__((weak));
        if (juquinha_on_sdk_sleep) juquinha_on_sdk_sleep();
    }
}""", 1)
    open(st, "w").write(s)
    print("patch sleep hook muse_state.c ok")
else:
    print("patch sleep hook muse_state.c ja aplicado")
PYS
echo "v3 instalado"
