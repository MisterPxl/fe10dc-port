#!/bin/bash
# Compare two native runs after a cursor move and Edward's walk. See FRAME_INTERPOLATION.md.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?choose a new output directory}")
rate=${2:-120}
case "$rate" in 120) phases=2 ;; 240) phases=123 ;; *) echo "Expected 120 or 240" >&2; exit 2 ;; esac
mkdir "$OUT"
cd "$ROOT"
for mode in 1 0; do
  dir="$OUT/$mode"
  hz=$((rate * mode))
  mkdir -p "$dir/user/nand"
  cat > "$dir/bot.txt" <<BOT
blinkpin 1
rngset 291 1110 1929
wait 5830
untilmenu 0x100 70 4 Wait
wait 60
pick Wait
settle 200
blinkpin 1
rngset 4660 22136 39612
statedump before.fe10dump before
drawn 1
log START_CURSOR
unit 6
wait 25
cursor 10 10
wait 30
unit 6
wait 30
log START_WALK
press 0x100 4 50
toward 1 1
wait 20
press 0x100 4 80
dump
wait 30
statedump after.fe10dump after
wait 30
quit
BOT
  (cd "$dir" && env FE10_INTERPOLATE=$hz FE10_TRACE_INTERPOLATE=1 FE10_FAST=1 FE10_OFFSCREEN=960x624 \
    FE10_USER_DIR="$dir/user" FE10_NAND_DIR="$dir/user/nand" FE10_AUTOPRESS="$NEWGAME" \
    FE10_BOT="$dir/bot.txt" FE10_SHOT_DIR="$dir" FE10_QUIT_FRAME=35000 \
    "$HOST" "$DISC" > "$dir/game.log" 2>&1)
  grep -E 'START_|drawn 6 |unit +6 side' "$dir/game.log"
  grep -q 'unit  *6 side 0 at 10,10 ' "$dir/game.log"
  test -s "$dir/before.fe10dump"
  test -s "$dir/after.fe10dump"
done
awk -v phases="$phases" '/START_CURSOR/ {start=1}
     start && /^motion:/ && $4=="cursor" {cursor[$3]=1}
     start && /^motion:/ && $4=="unit" && $5==6 {walk[$3]=1}
     start && /^view:/ && $7>0 {seen[$3]=seen[$3] $9}
     END {for (f in seen) {if (seen[f]!=phases) exit 1; c+=cursor[f]; w+=walk[f]}
          print "Moving intervals with all poses: cursor",c,"unit 6",w; exit !(c && w)}' "$OUT/1/game.log"
# Validate any native address changes against the selected unit and all
# six actor positions. Keep the unfiltered oracle report for both dumps.
py "$CHECKS/interpolation/verify.py" "$OUT" --map
