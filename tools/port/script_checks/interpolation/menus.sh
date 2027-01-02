#!/bin/bash
# New Game through C0105, using the E3 chapter-end shortcuts. Allow 8 GB for 240 Hz.
set -e
. "$(dirname "$0")/../lib.sh"
out=$(abspath "${1:?choose a new output directory}")
rate=${2:-240}
case "$rate" in 120|240) ;; *) echo "Expected 120 or 240" >&2; exit 2 ;; esac
mkdir "$out"
mkdir -p "$out/user/nand"
sed '/^basemenu$/q' "$CHECKS/e3/bot.txt" > "$out/bot"
cat >> "$out/bot" <<'BOT'
tutno 0
log MARK base_move
shotrange 68
wait 5
press 0x1 4 25
press 0x1 4 45
basepick Shop
wait 300
press 0x100 4 600
log MARK armory
shotrange 68
wait 4
press 0x1 4 26
press 0x2 4 38
press 0x200 4 300
press 0x200 4 300
press 0x1 6 80
press 0x100 4 600
log MARK itemshop
press 0x4 4 80
shotrange 62
wait 5
press 0x1 4 23
press 0x2 4 40
press 0x4 4 80
log MARK supplies
shotrange 64
wait 5
press 0x1 4 23
press 0x1 4 40
press 0x200 4 300
press 0x200 4 300
press 0x200 4 300
basepick End
wait 200
press 0x8 4 60
press 0x100 4 600
tutno 1
untilmenu 0x100 70 Fight
log MARK prep
shotrange 99
wait 15
press 0x1 4 25
press 0x1 4 25
press 0x2 4 55
shot
wait 40
quit
BOT
cd "$ROOT"
env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1280x832 \
    FE10_SHOT_DIR="$out" FE10_BOT="$out/bot" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=150000 \
    FE10_RENDER_EVERY=48 FE10_TRACE_INTERPOLATE=1 FE10_INTERPOLATE="$rate" FE10_SHOT_PANELS_AB=1 \
    "$HOST" "$DISC" > "$out/log" 2>&1
grep 'MARK' "$out/log"
py "$CHECKS/interpolation/menus.py" "$out" --rate "$rate"
