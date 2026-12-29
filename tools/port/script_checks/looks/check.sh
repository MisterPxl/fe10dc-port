#!/bin/bash
# Does a class with `looks` take the other class's models with that weapon (docs/formats/campaign.md, "Database")?
# usage: tools/port/script_checks/looks/check.sh OUT_DIR
# One chapter played at the same time with battle scenes, with map animations, and with the port's battle models on the map. The files that the game reads
# and its trace say which models it shows. Prints PASS/FAIL lines. Look at the pictures too (OUT_DIR/*/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/looks
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_pack.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
refused() {   # CLASS REASON: the builder needs a class of the disc that fights with a lance
  py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/$1" "$1"
  if "$TOOLS/fe10_campaign_pack$EXE" "$OUT/$1" "$DISC" "$OUT/$1.package" > "$OUT/$1.log" 2>&1; then echo "FAIL $1: built"
  elif grep -q "$2" "$OUT/$1.log"; then echo "PASS $1: refused"
  else echo "FAIL $1: $(cat "$OUT/$1.log")"; fi
}
refused JID_NOBODY "your disc has no JID_NOBODY"
refused JID_BLADE "JID_BLADE does not fight with the weapon type lance"
play() {   # NAME ANIMATIONS [BATTLE_MODELS]
  local out=$OUT/$1
  mkdir -p "$out/user/nand"
  printf '[battle]\nanims = %s\n' "$2" > "$out/user/settings.ini"
  env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
    FE10_TRACE_DVD=1 FE10_TRACE_LOOK=1 FE10_TRACE_BMW=1 ${3:+FE10_BATTLE_MODELS_UNITS=$3} FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play scene game & play map map & play models map barbarian=bandi:ax,knight1_sp=knilL:sp,knight1_sw=knisL:sw & wait
py "$HERE/verify.py" "$OUT"
