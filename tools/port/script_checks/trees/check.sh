#!/bin/bash
# Do the dead trees work as docs/formats/campaign.md says? Four units, each with a tree to fell over the water, and an enemy on the other side.
# usage: tools/port/script_checks/trees/check.sh OUT_DIR
# make.py builds the map. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/trees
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
saw() { step $1 $2 | sed -nE "s/.*mod 'watch' info: $3 (.*) turn=.*/\1/p"; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "four trees stand at the start" "$(grep -c "info: TREE [a-z]* closed turn=1" "$OUT/bot.log")" 4
check "nobody goes through a tree" "$(menu bot blocked)$(saw bot blocked 'AT PID_east')" ""
LOG=$(saw bot north 'WATER north' | head -1)
check "the menu has the command" "$(menu bot north)" "Break Terrain|Items|Wait"
for s in north south east; do
  check "$s: a tree of 1 HP falls" "$(saw bot $s "TREE $s" | head -1)" "open"
  check "$s: the water becomes the terrain it leaves" "$(saw bot $s "WATER $s" | head -1)" "$LOG"
done
check "west: a tree with HP left stands, over water" "$(saw bot west 'TREE west')$(saw bot west 'WATER west')" ""
check "an enemy walks on a fallen tree" "$(saw bot east 'AT PID_hunter' | head -1)" "10,6"
echo "-- the battle save of turn 2, resumed"
now() { tr -d '\r' < "$OUT/resumed.log" | sed -nE "s/.*mod 'watch' info: $1 ([a-z]+ [a-z0-9]+) turn=.*/\1/p" | grep -v " n[oi][nl]" | head -4 | sort | tr '\n' ' '; }
check "the trees are as they were" "$(now TREE)" "east open north open south open west closed "
check "so are the terrains under them" "$(now WATER | tr ' ' '\n' | grep -cx "$LOG")" 3
check "the other tree kept its loss of HP: it falls now" "$(saw resumed west 'TREE west' | head -1)" "open"
check "a unit stands on a fallen tree" "$(saw resumed south 'AT PID_south' | head -1)" "9,11"
check "another walks over one" "$(saw resumed north 'AT PID_north' | head -1)" "15,12"
