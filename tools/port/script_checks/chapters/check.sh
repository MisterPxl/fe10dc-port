#!/bin/bash
# Can our own chapters follow each other in one session? Three chapters with our event scripts and
# unit placement (make.py): C0101, then C0102 by the game's own rule, then C0105 because our script
# asks for it, with the base before it, then the ending (CFINAL).
# usage: tools/port/script_checks/chapters/check.sh OUT_DIR FLAT_MAP
#   FLAT_MAP  flat.cmp, written by the editor's engine test: fe10_editor_engine_tests --flat ... OUT
#   chain     New Game, three battles, the save screen after the first, the base, the ending
#   resume    that save, back in the second chapter
# Under a minute. Prints PASS/FAIL lines. Look at the pictures too (OUT_DIR/*/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); MAP=$(abspath "${2:?FLAT_MAP}"); HERE=$CHECKS/chapters
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
mkdir -p "$OUT/mods" "$OUT/resume/save"
py "$HERE/make.py" "$DISC" "$MAP" "$OUT/mods/ours"
cp -R "$HERE/watch" "$OUT/mods/"
play() {  # NAME [VARIABLE=VALUE...]
  local name=$1; shift
  mkdir -p "$OUT/$name/user"
  printf '[mods]\nours = on\nwatch = on\n' > "$OUT/$name/user/settings.ini"
  env FE10_USER_DIR="$OUT/$name/user" FE10_NAND_DIR="$OUT/$name/nand" FE10_MODS_DIR="$OUT/mods" FE10_FAST=1 \
    FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT/$name" "$@" \
    "$HOST" --fe10-game-session "$DISC" > "$OUT/$name/game.log" 2>&1 || echo "FAIL $name: exit code $?"
}
cd "$ROOT"
play chain FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=60000
for f in FE10_US.dat banner.bin; do cp "$(find "$OUT/chain/nand" -name $f | head -1)" "$OUT/resume/save/"; done
play resume FE10_NAND_TEMPLATE="$OUT/resume/save" FE10_AUTOPRESS="830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5" \
  FE10_SHOT=3000 FE10_QUIT_FRAME=3200
said() { sed -nE "s/.*mod 'watch' info: ($2.*)/\1/p" "$OUT/$1/game.log" | tr -d '\r' | tr '\n' '|'; }   # SESSION PATTERN
check() { if [[ $2 == $3 ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: $2, not $3"; fi; }   # $3 is a pattern
check "the first chapter is won and the game goes to the next" "$(said chain 'END C0101')" "END C0101 cleared=true now=2|"
check "the second asks for another one" "$(said chain 'END C0102')" "END C0102 cleared=true now=5|"
check "the third asks for the ending" "$(said chain 'END C0105')" "END C0105 cleared=true now=55|"
check "order" "$(said chain START)" "START 1 C0101|START 2 C0102|START 5 C0105|START 55 CFINAL|*"
check "map of the second chapter, with the army of the first" "$(said chain 'MAP 2')" "MAP 2 18x14 PID_EDDIE:6,6:exp43 PID_GOON:7,6:exp0 PID_MICAIAH:5,6:exp0|"
check "base before the third" "$(said chain BASE)" "BASE open=true|BASE open=false|"
check "map of the third" "$(said chain 'MAP 5')" "MAP 5 18x14 PID_EDDIE:8,6:exp86 PID_GOON:7,6:exp0 PID_MICAIAH:9,6:exp0|"
check "the ending runs to its end" "$(said chain 'END CFINAL')" "END CFINAL *"
check "the save after the first chapter" "$(said resume '(START|MAP)')" "START 2 C0102|$(said chain 'MAP 2')"
