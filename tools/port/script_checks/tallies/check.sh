#!/bin/bash
# Do the `flags` of a unit count what docs/formats/campaign.md says ("Units that arrive")? One game opens two doors that set a flag, the other one.
# usage: tools/port/script_checks/tallies/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/tallies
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
play() {  # two or one: the script of the bot
  local home=$OUT/$1
  mkdir -p "$home/user/nand" "$home/user/campaigns/river-post/saves/$content-1/mods"
  cp -R "$HERE/watch" "$home/user/campaigns/river-post/saves/$content-1/mods/"
  printf '[mods]\nwatch = on\n' > "$home/user/settings.ini"
  env FE10_USER_DIR="$home/user" FE10_NAND_DIR="$home/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$home" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$home/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play two & play one & wait
list() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*mod 'watch' info: ($2 .*)/\1/p" | "$3" -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "two doors open: Many comes, and Wren" "$(list two 'C1 T2 nell 0,0;' tail)" "C1 T2 nell 0,0; pia 0,4; rory 0,2; wren 7,2; ~many 5,4"
check "one door open: Few comes" "$(list one 'C1 T2' head)" "C1 T2 nell 0,0; pia 0,4; rory 0,2; ~few 5,3"
check "after two doors Olin joins at the victory" "$(list two 'C2 T1' tail)" "C2 T1 nell 0,4; olin 4,4; pia 0,6; rory 0,2; wren 2,4"
check "after one Abel does, and Wren never" "$(list one 'C2 T1' tail)" "C2 T1 abel 6,0; nell 0,4; pia 0,6; rory 0,2"
