#!/bin/bash
# Do the scenes on a world map play (docs/formats/campaign.md, "The world map")? A campaign of make.py, in 4:3 and in 16:9 at once.
# usage: tools/port/script_checks/worlds/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/4x3 and OUT_DIR/16x9.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/worlds
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_pack.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source" "$OUT/bot.txt"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || echo "FAIL verify.py"
play() {   # FOLDER ASPECT
  local out=$OUT/$1
  mkdir -p "$out/user/nand"
  printf '[graphics]\naspect = %s\n' "$2" > "$out/user/settings.ini"
  env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
    FE10_BOT="$OUT/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=20000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL $1: exit code $?"
  py "$HERE/look.py" "$out/game.log" "$out" | sed "s/^\([A-Z]*\) /\1 $1 /"
}
play 4x3 4:3 & play 16x9 16:9 & wait
