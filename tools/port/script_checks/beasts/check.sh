#!/bin/bash
# Do copies of the beasts of the disc fight as docs/formats/campaign.md says ("Beasts")? Dragons near and far, a tiger that the computer moves.
# usage: tools/port/script_checks/beasts/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/beasts
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || true
content=$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")
play() {
  local home=$OUT/$1
  mkdir -p "$home/user/nand" "$home/user/campaigns/river-post/saves/$content-1/mods"
  cp -R "$HERE/watch" "$home/user/campaigns/river-post/saves/$content-1/mods/"
  printf '[mods]\nwatch = on\n' > "$home/user/settings.ini"
  env FE10_USER_DIR="$home/user" FE10_NAND_DIR="$home/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$home" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=30000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$home/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play game
log() { tr -d '\r' < "$OUT/game/game.log" | sed -nE "s/.*mod 'watch' info: (.*)/\1/p"; }
blow() { log | sed -nE "s/^STRIKE $1 $2 hit ([0-9]+)/\1/p" | head -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "a dragon answers with its breath, from its statistics as they are" "$(blow "T1 P0" one) $(blow "T1 P0" wyrm)" "16 20"
check "a dragon of the player breathes over a tile, with magic, and a sword does not answer" "$(blow "T1 P0" ally) $(blow "T1 P0" foe)" "20 "
check "the computer attacks with both; the tiger goes for the ice dragon, whose scales are thicker" "$(blow "T1 P1" wyrm) $(blow "T1 P1" cat)" "20 10"
check "the disc's own claws still need somebody who has transformed (5), copies do not (1)" "$(log | sed -nE 's/^ITEM IID_(.*)/\1/p' | paste -sd, -)" "REDBREATH1 5,TIGERFANG1 5,FLUTTER 5,IRONSWORD 1,flame 1,claw 1"
