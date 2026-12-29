#!/bin/bash
# Do maps play the music of the project (docs/formats/campaign.md, "Music")? A campaign of make.py, four chapters.
# usage: tools/port/script_checks/music/check.sh OUT_DIR
# Prints PASS/FAIL lines. No sound comes out of the computer: what the game plays is in OUT_DIR/out.wav.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/music
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source" "$OUT/bot.txt"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || echo "FAIL verify.py"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_SND_OUT=null FE10_SND_WAV="$OUT/out.wav" FE10_TRACE_MUSIC=1 \
  FE10_BOT="$OUT/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=60000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/game.log" 2>&1 || echo "FAIL exit code $?"
py "$HERE/listen.py" "$OUT"
