#!/bin/sh
# Instala a UI fullscreen redonda v2 no SDK (sdk/ e referencia, fora do git).
# Fonte da verdade: custom/ + assets/. Idempotente: rodar de novo nao duplica
# patch (marcador JUQUINHA_FULLSCREEN).
#
# Patches no SDK:
# 1. muse_home.c geometria: canvas = tela inteira (466), centrado, hold disc
#    grande, botoes/dots fora da tela.
# 2. muse_home.c build: chrome da Home (relogio, data, botoes, top row)
#    invisivel via opa 0 no root — a cena v2 ja desenha relogio/placa/dots.
#    (Legenda/estado do SDK somem junto: balao da cena e estatico por ora.)
# 3. muse_ui.c: swipe vertical na face/canvas -> juquinha_ui_swipe().
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
DST="$ROOT/sdk/esp32/components/muse/avatar"
mkdir -p "$DST"
cat "$ROOT/custom/src/muse_pixel_juquinha_v2.c" > "$DST/muse_pixel.c"
printf '\n#include "juquinha_core.c"\n' >> "$DST/muse_pixel.c"
cp "$ROOT/custom/src/juquinha.c" "$DST/juquinha_core.c"
cp "$ROOT/custom/include/juquinha.h" "$DST/juquinha.h"
cp "$ROOT/assets/juquinha_art_v2.h" "$DST/juquinha_art_v2.h"

python3 - "$ROOT" <<'PY'
import sys
root = sys.argv[1]
home = f"{root}/sdk/esp32/components/muse/muse_home.c"
ui = f"{root}/sdk/esp32/components/muse/muse_ui.c"

s = open(home).read()
if "JUQUINHA_FULLSCREEN" not in s:
    anchor = "    g->button_x = pr(dx);\n}"
    assert anchor in s, "ancora geometria muse_home.c"
    s = s.replace(anchor, """    g->button_x = pr(dx);
    /* JUQUINHA_FULLSCREEN: canvas redondo tela cheia, sem chrome. */
    g->muse_px = s;
    g->muse_y = 0;
    g->hold_d = pr(0.66 * s);
    g->button_x = s;          /* botoes fora da tela */
    g->dot_cy = h + 60;       /* page dots fora da tela (cena desenha os dela) */
}""", 1)
    anchor2 = "    bench_build(g, (int)lround(g->dot_cy + g->dot_d / 2.0 - box));\n}"
    assert anchor2 in s, "ancora build muse_home.c"
    s = s.replace(anchor2, """    bench_build(g, (int)lround(g->dot_cy + g->dot_d / 2.0 - box));
    /* JUQUINHA_FULLSCREEN: chrome invisivel (a cena v2 e a tela). */
    lv_obj_set_style_opa(s_root, LV_OPA_TRANSP, 0);
}""", 1)
    open(home, "w").write(s)
    print("patch muse_home.c ok")
else:
    print("patch muse_home.c ja aplicado")

s = open(ui).read()
if "JUQUINHA_FULLSCREEN" not in s:
    # handler + declaracao antes de build_screen (ancora no canvas click)
    anchor = "static void on_canvas_clicked(lv_event_t *e)"
    assert anchor in s, "ancora handler muse_ui.c"
    s = s.replace(anchor, """/* JUQUINHA_FULLSCREEN: swipe vertical troca a tela do Juquinha. */
__attribute__((weak)) void juquinha_ui_swipe(int dir) { (void)dir; } /* renderer v2 sobrescreve */
static void on_juquinha_gesture(lv_event_t *e)
{
    lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_active());
    if (dir == LV_DIR_TOP) juquinha_ui_swipe(1);
    else if (dir == LV_DIR_BOTTOM) juquinha_ui_swipe(-1);
    else return;
    if (s_canvas) lv_obj_invalidate(s_canvas);
    (void)e;
}

static void on_canvas_clicked(lv_event_t *e)""", 1)
    anchor2 = "    lv_obj_add_event_cb(s_canvas, on_canvas_clicked, LV_EVENT_CLICKED, NULL);"
    assert anchor2 in s, "ancora canvas muse_ui.c"
    s = s.replace(anchor2, anchor2 + """
    lv_obj_add_event_cb(s_canvas, on_juquinha_gesture, LV_EVENT_GESTURE, NULL); /* JUQUINHA_FULLSCREEN */""", 1)
    anchor3 = "        muse_home_build(face, &s_hg);"
    assert anchor3 in s, "ancora home build muse_ui.c"
    s = s.replace(anchor3, anchor3 + """
        lv_obj_add_event_cb(face, on_juquinha_gesture, LV_EVENT_GESTURE, NULL); /* JUQUINHA_FULLSCREEN */""", 1)
    open(ui, "w").write(s)
    print("patch muse_ui.c ok")
else:
    print("patch muse_ui.c ja aplicado")
PY
echo "fullscreen v2 instalado"
