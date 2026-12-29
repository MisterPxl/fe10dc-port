#!/bin/bash
# Does a character fight with the `model` of its own (docs/formats/campaign.md, "Battle models")?
# usage: tools/port/script_checks/models/check.sh OUT_DIR
# Two fights at the same time: two fighters with models made from the same one of the disc, and one whose model has no motions for
# her lance. The files that the game reads say which models it shows. Prints PASS/FAIL lines. Look at the pictures too
# (OUT_DIR/*/shot_*.ppm): red armour without a shield against green armour with one. Needs numpy.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/models
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_pack.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT"
py "$HERE/recipes.py" "$ROOT" "$DISC" "$OUT/art" > "$OUT/recipes.log"
pack() {   # NAME RECIPE [lance]
  py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/$1.source" "$OUT/art" "${@:2}"
  "$TOOLS/fe10_campaign_pack$EXE" "$OUT/$1.source" "$DISC" "$OUT/$1.package" > "$OUT/$1.log" 2>&1
}
refused() {   # NAME REASON
  if pack "$1" "$1"; then echo "FAIL $1: packed"
  elif grep -q "$2" "$OUT/$1.log"; then echo "PASS $1: refused"
  else echo "FAIL $1: $(cat "$OUT/$1.log")"; fi
}
refused copy "holds parts of a model of the disc"
refused other "another version of zu/swoUw/pack.cmp"
play() {   # NAME
  local out=$OUT/$1
  mkdir -p "$out/user/nand"
  printf '[battle]\nanims = game\n' > "$out/user/settings.ini"
  env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
    FE10_TRACE_DVD=1 FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=20000 \
    "$HOST" --campaign "$OUT/$1.package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
pack same red; pack lance sword lance
play same & play lance & wait
py "$HERE/verify.py" "$OUT"
