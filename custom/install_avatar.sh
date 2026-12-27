#!/bin/sh
# Instala o avatar Juquinha no hook do SDK (components/muse/avatar/).
# Fonte da verdade fica em custom/ + assets/; sdk/ e referencia, fora do git.
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
DST="$ROOT/sdk/esp32/components/muse/avatar"
mkdir -p "$DST"
# renderer + nucleo compilados juntos (juquinha.c entra via include)
cat "$ROOT/custom/src/muse_pixel_juquinha.c" > "$DST/muse_pixel.c"
printf '\n#include "juquinha_core.c"\n' >> "$DST/muse_pixel.c"
cp "$ROOT/custom/src/juquinha.c" "$DST/juquinha_core.c"
cp "$ROOT/custom/include/juquinha.h" "$DST/juquinha.h"
cp "$ROOT/assets/juquinha_frames.h" "$DST/juquinha_frames.h"
echo "avatar Juquinha instalado em $DST"
