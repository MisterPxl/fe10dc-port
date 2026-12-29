#!/bin/bash
# Do the cracked walls, the weapons of one character and the items to win work as docs/formats/campaign.md says? Three units, each in a lane that a wall closes.
# usage: tools/port/script_checks/walls/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/walls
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
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
play() {  # NAME INPUT
  env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$2" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/$1.log" 2>&1 || echo "FAIL $1: exit code $?"
}
play bot "$NEWGAME"
play resumed "830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
step() { tr -d '\r' < "$OUT/$1.log" | awk -v m="$2" '/fe10-bot: MARK / { on = $3 == m } on'; }
menu() { step $1 $2 | sed -nE 's/.*bot: menu (.*Wait.*)/\1/p' | head -1; }
breaks() { menu $1 $2 | tr '|' '\n' | grep -cx "Break Wall" || true; }   # 1: the menu has the entry; 0: not
saw() { step $1 $2 | sed -nE "s/.*mod 'watch' info: $3 (.*) turn=.*/\1/p"; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "three walls stand at the start" "$(grep -c "info: WALL [0-9]* closed turn=1" "$OUT/bot.log")" 3
check "nobody goes through a wall" "$(menu bot blocked)$(saw bot blocked 'AT PID_other')" ""
check "a menu was read for every unit" "$(for s in other owner breaker; do menu bot $s; done | wc -l | tr -d ' ')" 3
check "a weapon of another character breaks nothing" "$(breaks bot other)" 0
check "a weapon of one's own does" "$(breaks bot owner)" 1
check "a wall with HP left stands" "$(saw bot owner 'WALL 8')" ""
check "a wall of 1 HP falls" "$(saw bot breaker 'WALL 6')" "open"
echo "-- the battle save of turn 2, resumed"
walls() { tr -d '\r' < "$OUT/resumed.log" | sed -nE "s/.*mod 'watch' info: WALL ([0-9]+ (open|closed)) turn=.*/\1/p" | head -3 | tr '\n' ' '; }
check "the walls are as they were" "$(walls)" "6 open 8 closed 10 closed "
check "the other wall kept its loss of HP: it falls now" "$(saw resumed owner 'WALL 8')" "open"
check "the unit goes through the broken wall" "$(saw resumed drop 'AT PID_breaker' | head -1)" "11,6"
check "the enemy leaves its item, then the victory gives its own" "$(saw resumed drop 'BAG PID_breaker' | tr '\n' ' ')" "2 herbs 3 prize "
