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
cp "$ROOT/custom/include/jq_caption.h" "$DST/jq_caption.h"
cp "$ROOT/custom/include/jq_haptic.h" "$DST/jq_haptic.h"
cp "$ROOT/custom/include/jq_sky.h" "$DST/jq_sky.h"
cp "$ROOT/custom/include/jq_ui.h" "$DST/jq_ui.h"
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
echo "v3 instalado"
