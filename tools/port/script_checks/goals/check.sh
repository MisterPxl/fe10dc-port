#!/bin/bash
# Do the victories boss, survive and escape, and the defeats by another unit or by a turn limit, work as docs/formats/campaign.md
# says ("Objectives")? Five campaigns of make.py, played at the same time.
# usage: tools/port/script_checks/goals/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/goals
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
play() {  # MODE
  local to=$OUT/$1 profile
  mkdir -p "$to/user/nand"
  py "$HERE/make.py" "$1" "$ROOT/sdk/campaigns/river-post-2" "$to/source" "$to/bot.txt"
  "$TOOLS/fe10_campaign_pack$EXE" "$to/source" "$DISC" "$to/package" > "$to/pack.log"
  "$TOOLS/fe10_campaign_build$EXE" "$to/source" "$DISC" "$to/built" > "$to/build.log"
  py "$CHECKS/campaign/verify.py" "$to/source" "$DISC" "$to/built/files" > "$to/verify.log" || true
  profile=$to/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$to/pack.log")-1
  printf '[mods]\nwatch = on\n' > "$to/user/settings.ini"
  mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
  env FE10_USER_DIR="$to/user" FE10_NAND_DIR="$to/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$to" \
    FE10_BOT="$to/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$to/package" "$DISC" > "$to/game.log" 2>&1 || echo "FAIL $1: exit code $?"
}
for mode in wins lost late limit ally; do play $mode & done
wait
for mode in wins lost late limit ally; do cat "$OUT/$mode/verify.log"; done
said() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*mod 'watch' info: ($2.*)/\1/p" | tr '\n' '|'; }   # MODE PATTERN
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "the boss falls, his soldier stands: won" "$(said wins 'END C0101')" "END C0101 cleared=true turn=1|"
check "two turns to survive: won as turn 3 starts, before the limit of 3" "$(said wins 'END C0102')" "END C0102 cleared=true turn=3|"
check "Ivo leaves, the chapter goes on" "$(said wins 'C3 ')" \
  "C3 T1 ivo 0,2; nell 0,0; wren 0,4|C3 T1 ivo 1,0; nell 0,0; wren 0,4|C3 T1 nell 0,0; wren 0,4|C3 T1 nell 1,0; wren 0,4|C3 T1 wren 0,4|"
check "Nell leaves: won, with Wren on the map" "$(said wins 'END C0103')" "END C0103 cleared=true turn=1|"
check "whoever left or stayed is in the next chapter" "$(said wins 'C4 ')" "C4 T1 ivo 0,2; nell 0,0; wren 0,4|"
check "another unit of the defeat dies: lost" "$(said lost '(LOST|END)')" "LOST turn=1|"
check "an ally of the defeat dies: lost" "$(said ally '(LOST|END)')" "LOST turn=1|"
check "one who comes at turn 2 too" "$(said late '(LOST|END)')" "LOST turn=2|"
check "a limit of 2 turns: lost as turn 3 starts" "$(said limit '(LOST|END)')" "LOST turn=3|"
