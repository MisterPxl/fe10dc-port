#!/bin/bash
# Exercise the windowed F1 menu in an isolated profile, then check targets
# offscreen so the test also works on a 60 Hz desktop. Requires RmlUi.
set -eu
. "$(dirname "$0")/../lib.sh"
out=$(abspath "${1:?choose a new output directory}")
mkdir "$out"
cd "$out"
mkdir -p user/nand
export FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand"
export FE10_FAST=1 FE10_TRACE_MENU=1 FE10_MENU_PAGE=Graphics
unset FE10_INTERPOLATE FE10_SET_AT FE10_MENU_ONLY
printf '[graphics]\nfullscreen = off\nresolution = 1\n[audio]\nmute = on\n' > user/settings.ini

# Enter Graphics, move from Internal resolution to Frame interpolation,
# step from Auto through all presets to Custom, then increment 120 by one.
keys='60:F1:2'
for ((frame=100; frame<=160; frame+=10)); do keys="$keys;$frame:Down:2"; done
for ((frame=170; frame<=230; frame+=10)); do keys="$keys;$frame:Right:2"; done
keys="$keys;240:Down:2;250:Right:2;270:F1:2"
window() {
    FE10_OFFSCREEN=0 FE10_INPUT_SIM="$2" FE10_QUIT_FRAME=320 "$HOST" "$DISC" > "$1.log" 2>&1
    grep -q 'fe10-menu: RmlUi settings ready' "$1.log"
    grep -q 'fe10: FE10_QUIT_FRAME 320 reached' "$1.log"
}
window first "$keys"
grep -Fq '[Graphics] Frame interpolation = Auto' first.log
grep -q '^interpolation = custom' user/settings.ini
grep -q '^interpolation_fps = 121' user/settings.ini
window reload '60:F1:2;120:F1:2'
grep -Fq '[Graphics] Frame interpolation = Custom' reload.log
grep -Fq '[Graphics] Custom frame rate = 121 FPS' reload.log

export FE10_OFFSCREEN=960x624 FE10_QUIT_FRAME=180
changes='40:graphics.interpolation=90;55:graphics.interpolation=144;80:graphics.interpolation=165'
changes="$changes;110:graphics.interpolation=240;125:graphics.interpolation=off;138:graphics.interpolation=custom;153:graphics.interpolation=auto"
FE10_SET_AT="$changes" "$HOST" "$DISC" > rates.log 2>&1
actual=$(awk '/^fe10: experimental interpolation/ {print substr($4,2)} /^fe10: interpolation off/ {print 0}' rates.log | paste -sd ' ' -)
test "$actual" = '121 90 144 165 240 0 121 0' || { echo "Unexpected targets: $actual" >&2; exit 1; }
FE10_INTERPOLATE=0 FE10_SET_AT="$changes" "$HOST" "$DISC" > override.log 2>&1
grep -q 'fe10: FE10_QUIT_FRAME 180 reached' override.log
if grep -q 'experimental interpolation' override.log; then echo 'Override ignored' >&2; exit 1; fi
echo 'Verified Auto, F1 controls, Custom persistence, live rate changes and the environment override.'
