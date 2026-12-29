#!/bin/bash
# Do units with a `turn`, in the phase of the player or of the enemies, arrive as docs/formats/campaign.md says ("Arrivals")? Three turns in which the player does nothing, then a
# chapter whose only enemy dies before the next one arrives.
# usage: tools/port/script_checks/arrivals/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/arrivals
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
play() {   # NAME BOT [rout]
  local dir=$OUT/$1 profile
  mkdir -p "$dir/user/nand"
  py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$dir/source" ${3:+"$3"}
  "$TOOLS/fe10_campaign_pack$EXE" "$dir/source" "$DISC" "$dir/package" > "$dir/pack.log"
  "$TOOLS/fe10_campaign_build$EXE" "$dir/source" "$DISC" "$dir/built" > "$dir/build.log"
  py "$CHECKS/campaign/verify.py" "$dir/source" "$DISC" "$dir/built/files" || true
  profile=$dir/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$dir/pack.log")-1
  printf '[mods]\nwatch = on\n' > "$dir/user/settings.ini"
  mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
  env FE10_USER_DIR="$dir/user" FE10_NAND_DIR="$dir/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$dir" \
    FE10_BOT="$HERE/$2" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$dir/package" "$DISC" > "$dir/game.log" 2>&1 || echo "FAIL $1: exit code $?"
}
# The two at the same time, each with its own folders.
mkdir -p "$OUT"
play turns bot.txt > "$OUT/turns.txt" 2>&1 & first=$!
play rout rout.txt rout > "$OUT/rout.txt" 2>&1 & second=$!
wait $first || echo "FAIL turns did not run"
wait $second || echo "FAIL rout did not run"
cat "$OUT/turns.txt" "$OUT/rout.txt"
said() { sed -nE "s/.*mod 'watch' info: $2/$3/p" "$OUT/$1/game.log" | tr -d '\r' | paste -sd, -; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
lane() { check "$1" "$(said turns "(TURN[1-4]) $2( .*)" "\\1\\2")" "$3"; }
# Side and tile of everybody in the lane, at the end of each phase of the player.
lane "an enemy arrives at turn 2, and stays" 0 "TURN2 e10,TURN3 e10,TURN4 e10"
lane "an enemy arrives at turn 3, and walks in that turn" 1 "TURN1 p0,TURN2 p0,TURN3 e12 p0,TURN4 e8 p0"
lane "an ally arrives at turn 2" 2 "TURN2 a10,TURN3 a10,TURN4 a10"
lane "another unit arrives at turn 2" 3 "TURN2 o10,TURN3 o10,TURN4 o10"
lane "its tile is taken: the next one" 4 "TURN1 e12 p0,TURN2 e7 e8 p0,TURN3 e4 e7 p0,TURN4 e1 e7 p0"
lane "somebody of the same character died before" 10 "TURN1 e1 p0,TURN2 p0,TURN3 e10 p0,TURN4 e10 p0"
lane "an enemy arrives in the enemy phase of turn 1, and walks in it" 5 "TURN1 p0,TURN2 e8 p0,TURN3 e4 p0,TURN4 e1 p0"
lane "an ally and an enemy arrive in the enemy phase of turn 2" 6 "TURN3 a10 e1,TURN4 a10 e1"
lane "three enemies arrive on one tile, one after the other" 7 "TURN1 p0,TURN2 e12 e8 p0,TURN3 e4 e8 p0,TURN4 e1 e4 e8 p0"
lane "at turn 2: one if a flag is set, not unless it is, not if a later one is; an ally unless that is" 8 "TURN2 a0 e10,TURN3 a0 e10,TURN4 a0 e10"
lane "the flag set in turn 2 counts in its enemy phase, and at turn 3; if one and unless the other" 9 "TURN3 a0 e10,TURN4 a0 e10"
check "it speaks as it arrives, in that phase; who stays away says nothing" "$(said turns '(SAID .*)' "\\1")" "SAID Here I am. turn=1 phase=1,SAID Here I come. turn=2 phase=1"
check "rout: the chapter does not wait for who has not arrived" "$(said rout '(END C0101 .*)' "\\1")" "END C0101 cleared=true turn=1"
