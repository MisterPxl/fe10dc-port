#!/bin/bash
# Do units pay the `costs` of a terrain (docs/formats/campaign.md, "Terrain")? One turn in which every unit walks as far as it can.
# usage: tools/port/script_checks/costs/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/costs
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
mkdir -p "$OUT/user/nand"
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || true
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$CHECKS/behaviour/watch" "$profile/mods/"   # logs the column of each lane's unit
cd "$ROOT"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/game.log" 2>&1 || echo "FAIL the game: exit code $?"
echo "-- in the game"
lane=0
check() {   # NAME TILES: how far the unit of the next lane went, from column 15
  local at; at=$(sed -nE "s/.*mod 'watch' info: TURN2 $lane at (-?[0-9]+).*/\1/p" "$OUT/game.log" | tr -d '\r')
  if [[ -n $at && $((15 - at)) == "$2" ]]; then echo "PASS $1 ($2 tiles)"; else echo "FAIL $1: from 15 to ${at:-nothing}, not $2 tiles"; fi
  lane=$((lane + 1))
}
# Every unit has a movement of 6. The peak looks like a cliff, which only fliers cross, without a stop.
check "plain ground: 1 a tile" 6
check "peak, on foot: 6" 1
check "peak, armor: 3" 2
check "peak, mage: 2" 3
check "peak, rider: 0 is closed" 0
check "peak, flier: 3" 2
check "peak, thief: 1" 6
check "peak, brigand: 2" 3
check "peak, a promoted class on foot: 6" 1
check "cliff without costs, on foot: closed" 0
check "cliff without costs, brigand: closed" 0
check "cliff without costs, flier: crosses it, but nobody stops there" 0
check "plain closed on foot" 0
check "plain closed to fliers" 0
check "plain, a rider: as the preset" 6
