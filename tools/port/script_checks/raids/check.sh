#!/bin/bash
# Do units with the `ai` "raid" destroy visits as docs/formats/campaign.md says ("Places")? Eight lanes, three turns.
# usage: tools/port/script_checks/raids/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/raids
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || true
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
printf '[mods]\nwatch = on\n[battle]\nanims = map\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/game.log" 2>&1 || echo "FAIL the game: exit code $?"
echo "-- in the game"
said() { sed -nE "s/.*mod 'watch' info: $1/$2/p" "$OUT/game.log" | tr -d '\r' | paste -sd, -; }
place() { said "PLACE (T[0-9]+) $1 ([0-9]+)" "\\1 \\2"; }
lane() { said "(TURN[1-4]) $1 (.*)" "\\1 \\2"; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
# 38 is the event of whoever destroys the place, 9 that of Visit.
check "a place in reach is destroyed in the first turn, then the raider goes for the unit" "$(place 0) $(lane 0)" "T1 38 TURN1 e14 p0,TURN2 e11 p0,TURN3 e7 p0,TURN4 e3 p0"
check "a place further away, in the second" "$(place 1) $(lane 1)" "T2 38 TURN1 e17 p0,TURN2 e13 p0,TURN3 e11 p0,TURN4 e7 p0"
check "a class that is no Bandit, with a sword" "$(place 2)" "T1 38"
check "a visit that cannot be destroyed" "$(place 3) $(lane 3)" " TURN1 e14 p0,TURN2 e10 p0,TURN3 e6 p0,TURN4 e2 p0"
check "an enemy with another ai leaves the place alone" "$(place 4) $(lane 4)" " TURN1 e14 p0,TURN2 e10 p0,TURN3 e6 p0,TURN4 e2 p0"
check "a unit in reach comes before the place" "$(place 5) $(lane 5)" " TURN1 e14 p10,TURN2 e11 p10,TURN3 e11 p10,TURN4 e11 p10"
check "after the visit nothing is left to destroy" "$(place 6)" "T1 9"
check "whom the visit would bring does not come" "$(place 7) $(lane 7)" "T1 38 TURN1 e14 p0,TURN2 e11 p0,TURN3 e7 p0,TURN4 e3 p0"
