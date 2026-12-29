#!/bin/bash
# Do the numbers of a project's records work in the game? Statistics, level, growths, caps, weapon ranks and
# skills of characters and classes, and the numbers of a weapon (docs/formats/campaign.md, "Database").
# usage: tools/port/script_checks/values/check.sh OUT_DIR
# The River Post with every one of them changed (make.py): the units on the map, a forecast, a level-up. 15 seconds.
# Prints PASS/FAIL lines. Look at the pictures too (OUT_DIR/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/values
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
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=30000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/game.log" 2>&1 || echo "FAIL the game: exit code $?"
said() { sed -nE "s/.*mod 'watch' info: $1 (.*)/\1/p" "$OUT/game.log" | tr -d '\r' | tr '\n' '|'; }   # KIND
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
# Statistics in the order str/mag/skl/spd/lck/def/res. Ivo keeps those of Edward, without his skill Wrath.
check "level, statistics, HP over the cap of the disc, skills" "$(said UNIT)" \
  "PID_nell lv7 hp31 9/3/12/13/6/8/4 con11 SID_CELERITY+SID_EQ_G+SID_NIHIL+SID_VANTAGE|PID_ivo lv4 hp16 7/0/11/12/8/5/0 con7 SID_EQ_G+SID_VANTAGE|PID_watch lv3 hp40 5/0/6/9/2/4/0 con13 SID_TACKLE+SID_VILLAGEDESTROY|"
check "weapon ranks: Nell C, Ivo E" "$(said RANK)" \
  "PID_nell IID_rank_e yes|PID_ivo IID_rank_e yes|PID_nell IID_rank_c yes|PID_ivo IID_rank_c no|PID_nell IID_rank_b no|PID_ivo IID_rank_b no|"
# Attack 9 + might 7 + 1 for sword against axe. Speed 13, less the weight 12 over the strength 9. Hit 70 + 2 x 12 + 6,
# + 10 for sword against axe. Critical 9 + 12/2: the class lost the +5 of the Myrmidon with its skills.
check "the weapon in a forecast" "$(said "FORECAST 1")" "attack 17 speed 10 hit 110 crit 15, against defense 4|"
# Growths 0 HP, 2 magic and so on. Strength (1) is at the cap of 9: the game does not roll it.
check "growths" "$(said GROWTH)" "0 100% gain 1|2 0% gain 0|3 100% gain 1|4 0% gain 0|5 0% gain 0|6 100% gain 1|7 0% gain 0|"
check "after the level-up, strength at its cap" "$(said AFTER)" "PID_nell lv8 hp32 9/3/13/13/6/9/4 con11 SID_CELERITY+SID_EQ_G+SID_NIHIL+SID_VANTAGE|"
