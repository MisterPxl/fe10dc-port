#!/bin/bash
# Do units behave as their `ai` says (docs/formats/campaign.md, "Units")? Two turns in which the player does nothing.
# usage: tools/port/script_checks/behaviour/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/behaviour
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
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
cd "$ROOT"
play() {  # NAME INPUT
  env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$2" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/$1.log" 2>&1 || echo "FAIL $1: exit code $?"
}
play bot "$NEWGAME"
play resumed "830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
echo "-- in the game"
check() {   # NAME LANE AFTER_ONE_TURN AFTER_TWO
  local got; got=$(sed -nE "s/.*mod 'watch' info: TURN[23] $2 (.*)/\1/p" "$OUT/bot.log" | tr -d '\r' | paste -sd, -)
  if [[ $got == "$3,$4" ]]; then echo "PASS $1 ($got)"; else echo "FAIL $1: ${got:-nothing}, not $3,$4"; fi
}
# Tiles to the target after each turn. The unit walks 4 tiles and strikes at 1.
check "hold, next to its target: strikes" 0 "at 1 struck" "at 1 struck"
check "idle, next to its target: does nothing" 1 "at 1" "at 1"
check "wait, target in reach: goes and strikes" 2 "at 1 struck" "at 1 struck"
check "hold, target 4 tiles away: stays" 3 "at 4" "at 4"
check "idle, target 4 tiles away: stays" 4 "at 4" "at 4"
check "wait, target out of reach: stays" 5 "at 6" "at 6"
check "near, target 6 tiles away: comes, then strikes" 6 "at 2" "at 1 struck"
check "near, target at 9 (two moves and a strike): comes" 7 "at 5" "at 1 struck"
check "near, target at 10: stays" 8 "at 10" "at 10"
check "advance: comes from anywhere" 9 "at 11" "at 7"
check "no ai: advance" 10 "at 11" "at 7"
# This target is an idle enemy with a weapon.
check "an ally, wait: goes and strikes; idle strikes back" 11 "at 1 struck, struck back" "at 1 struck, struck back"
check "an ally, hold: stays" 12 "at 4" "at 4"
check "walk, target in reach: strikes first" 13 "at 1 struck" "at 1 struck"
check "walk to 6, target then out of reach: goes and stays" 14 "at 6" "at 6"
check "walk to 6 from 15: two turns and more" 15 "at 11" "at 7"
check "walk away from the target: goes and stays" 16 "at 13" "at 13"
check "an ally walks" 17 "at 11" "at 9"
check "walk to a tile that is taken: stops beside it" 18 "at 10" "at 7"
echo "-- the battle save of turn 2, resumed"
# The lanes again, for the watch mod starts anew: only where the units stand counts.
places() { sed -nE "s/.*mod 'watch' info: TURN3 ([0-9]+ at -?[0-9]+).*/\1/p" "$OUT/$1.log" | tr -d '\r' | paste -sd, -; }
if [[ -n $(places bot) && $(places resumed) == "$(places bot)" ]]; then echo "PASS every unit goes on as it would have"
else echo "FAIL the units after the save: $(places resumed), not $(places bot)"; fi
