#!/bin/bash
# Do the doors of a chapter work as docs/formats/campaign.md says ("Places")? Six units, each in a lane that a door closes.
# usage: tools/port/script_checks/doors/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/doors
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
echo "-- in the game"
step() { tr -d '\r' < "$OUT/bot.log" | awk -v m="$1" '/fe10-bot: MARK / { on = $3 == m } on'; }
menu() { step $1 | sed -nE 's/.*bot: menu (.*Wait.*)/\1/p' | head -1; }
has() { menu $1 | tr '|' '\n' | grep -cx Door || true; }   # 1: the menu has the entry; 0: not
saw() { step $1 | sed -nE "s/.*mod 'watch' info: $2 (.*)/\1/p" | tail -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
check "a menu was read for every step" "$(for s in no-key key-opens thief-opens wrong-key picks-lock sealed thief-again key-passes; do menu $s; done | wc -l | tr -d ' ')" 8
check "six doors are closed at the start" "$(grep -c "info: DOOR [0-9]* closed turn=1" "$OUT/bot.log")" 6
check "nobody goes through a closed door" "$(menu blocked)$(saw blocked 'AT PID_none')" ""
check "a unit without a key cannot open" "$(has no-key)" 0
check "a unit with a key can open" "$(has key-opens)" 1
check "a copy of Heather can open without one" "$(has thief-opens)" 1
check "a unit with the skill SID_KEYFREE can open without one" "$(has picks-lock)" 1
check "and its door is open" "$(saw picks-lock 'DOOR 16')" "open turn=1"
check "a chest key does not open a door" "$(has wrong-key)" 0
check "a key does not open a sealed door" "$(has sealed)" 0
check "a moment opens the sealed door" "$(saw sealed 'DOOR 14')" "open turn=1"
check "and another door with it" "$(saw sealed 'DOOR 12')" "open turn=1"
check "the key is not spent" "$(saw key-opens 'BAG PID_lever')$(saw sealed 'BAG PID_lever')" ""
check "the door of the key is open" "$(saw key-opens 'DOOR 6')" "open turn=1"
check "the door of the thief is open" "$(saw thief-opens 'DOOR 8')" "open turn=1"
check "the key is spent" "$(saw key-opens 'BAG PID_key')" "0 - turn=1"
check "a door opens once" "$(has thief-again)" 0
check "the unit goes through the open door" "$(saw key-passes 'AT PID_key')" "11,6 turn=2"
check "the other doors stay closed" "$(grep -c "info: DOOR 10 open" "$OUT/bot.log" || true)" 0
echo "-- the battle save of turn 2, resumed"
doors() { tr -d '\r' < "$OUT/resumed.log" | sed -nE "s/.*mod 'watch' info: DOOR ([0-9]+ (open|closed)) turn=.*/\1/p" | tr '\n' ' '; }
check "the doors are as they were" "$(doors)" "6 open 8 open 10 closed 12 open 14 open 16 open "
check "a unit goes through the open door" "$(sed -nE "s/.*mod 'watch' info: AT PID_thief (.*)/\1/p" "$OUT/resumed.log" | tr -d '\r' | tail -1)" "11,8 turn=3"
