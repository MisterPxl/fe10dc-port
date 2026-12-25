#!/bin/sh
# Build the "sharp-font" mod (the variant folder "Palatino fett" keeps its name so existing
# settings.ini files stay valid; mod.ini "labels" gives the menu name "Palatino Bold"): all game fonts redrawn with Palatino (two variants), Japanese with
# Hiragino Sans. The Ancient Language script (fe_font*) is traced from the game's own glyphs
# (font_trace.py); the debug font stays original.
#   tools/mods/build_font_mod.sh [OUTDIR]   (default build/mods/sharp-font)
# Needs the upscale venv (Pillow): ../upscale/venv/bin/python
set -e
cd "$(dirname "$0")/../.."
OUT=${1:-build/mods/sharp-font}
PY=${PY:-../upscale/venv/bin/python}
FILES=orig/RFEE01/files/Fonts
JP="/System/Library/Fonts/ヒラギノ角ゴシック W3.ttc"
rm -rf "$OUT"
mkdir -p "$OUT"
for v in "Palatino|/System/Library/Fonts/Palatino.ttc" "Palatino fett|/System/Library/Fonts/Palatino.ttc#2"; do
    name=${v%%|*}
    font=${v#*|}
    for f in alpha alpha_w bigkana bigkana_w ruby system system_w talk talk_w; do
        "$PY" tools/mods/font_build.py "$FILES/$f.cms" "$OUT/$name" "$JP" --latin "$font"
    done
done
"$PY" tools/mods/font_trace.py "$FILES" "$OUT/Palatino" "$OUT/Palatino fett"
cat > "$OUT/mod.ini" <<INI
[mod]
name = Sharp Font
description = Game fonts redrawn (Palatino, Japanese in Hiragino Sans), 4x
default = on
variants = Palatino, Palatino fett
labels = Palatino, Palatino Bold
version = $(awk -F'\t' '$2 == "sharp-font" {print $3}' tools/mods/mod_versions.tsv)
INI
echo "built $OUT"
