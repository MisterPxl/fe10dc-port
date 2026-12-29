#!/bin/bash
# Is there no way back in an Ironman game (port/rvl-extra/ironman.cpp)? A battle save, a unit that falls after it, and that save again with
# the setting switched off meanwhile. The same in an ordinary game.
# usage: tools/port/script_checks/ironman/check.sh OUT_DIR
# Uses the campaign of the rules check. Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/ironman
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT"
py "$CHECKS/rules/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
session() {  # NAME, first or second, the ironman setting, the presses
  local home=$OUT/$1
  mkdir -p "$home/user/nand"
  printf '[rules]\nironman = %s\n[rewind]\nenabled = on\n[checkpoints]\nenabled = on\n' "$3" > "$home/user/settings.ini"
  env FE10_USER_DIR="$home/user" FE10_NAND_DIR="$home/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$home" \
    FE10_BOT="$HERE/$2.txt" FE10_AUTOPRESS="$4" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$home/$2.log" 2>&1 || echo "FAIL the game ($1 $2): exit code $?"
}
play() { session "$1" first "$2" "$NEWGAME"; session "$1" second "$3" "830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"; }
play ironman on off & play ordinary off on & wait
rory() { tr -d '\r' < "$OUT/$1/$2.log" | sed -nE 's/.*unit +4 (side [0-9]) .* (hp [0-9]+) .*/\1 \2/p' | tail -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
check "she falls in the Ironman game" "$(rory ironman first)" "side 6 hp 0"
check "and in the ordinary one" "$(rory ordinary first)" "side 6 hp 0"
check "the save from before does not bring her back" "$(rory ironman second)" "side 6 hp 0"
check "in an ordinary game it does, also with the setting switched on since" "$(rory ordinary second)" "side 0 hp 1"
check "the game goes on" "$(grep -c 'MARK next turn' "$OUT/ironman/second.log")" 1
ready() { sed -nE 's/.*rewind ready ([01]).*/\1/p' "$OUT/$1/second.log" | tail -1; }
check "no rewind" "$(ready ironman)" 0
check "rewind in the ordinary game" "$(ready ordinary)" 1
