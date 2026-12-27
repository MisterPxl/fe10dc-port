#!/bin/bash
# Do enemy and ally healers heal with a campaign's copy of a staff? One turn in which the player does nothing.
# usage: tools/port/script_checks/healers/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/healers
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=30000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/bot.log" 2>&1 || echo "FAIL exit code $?"
check() {   # NAME LANE HP: a number and "+" for the magic of the healer
  local line hp mag want
  line=$(tr -d '\r' < "$OUT/bot.log" | sed -nE "s/.*mod 'watch' info: TURN2 $2 (.*)/\1/p" | head -1)
  hp=$(sed -E 's/hp=([0-9-]+).*/\1/' <<< "$line"); mag=$(sed -E 's/.*mag=([0-9]+).*/\1/' <<< "$line")
  want=$3; [[ $3 == *+ ]] && want=$((${3%+} + ${mag:-0}))
  if [[ -n $line && $hp == "$want" ]]; then echo "PASS $1 ($line)"; else echo "FAIL $1: ${line:-nothing}, not $want HP"; fi
}
check "an enemy with the disc's Heal" 0 10+
check "a copy of IID_LIVE" 1 10+
check "a copy of IID_RELIVE" 2 20+
check "a copy of IID_RECOVER heals all that is missing" 3 59
check "wait, 4 tiles away: goes and heals" 4 10+
check "no ai, 4 tiles away: goes and heals" 5 10+
check "hold, next to it: heals" 6 10+
check "hold, 4 tiles away: does not" 7 0
check "idle, next to it: does not" 8 0
check "an ally, 4 tiles away: goes and heals" 9 10+
check "the wounded one on hold does not come to the healer" 10 0
check "the wounded one on wait comes to the healer" 11 10+
