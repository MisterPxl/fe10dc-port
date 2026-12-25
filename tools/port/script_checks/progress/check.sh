#!/bin/bash
# Do the army, the items and the progress of our own chapters survive a save? Two chapters with our
# scripts (make.py); the saves are read outside the game (state.py).
# usage: tools/port/script_checks/progress/check.sh OUT_DIR FLAT_MAP
#   FLAT_MAP  flat.cmp, written by the editor's engine test: fe10_editor_engine_tests --flat ... OUT
#   first     New Game, chapter 1 (a death, a level up, items, gold, flags), Save in the base
#   second    that save: Save again, chapter 2, Battle Save in the middle of turn 2
#   third     that battle save: Battle Save again, then the last bandit
# Each needs the save of the one before: a minute and a quarter. Prints PASS/FAIL lines. Look at the
# pictures too (OUT_DIR/*/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); MAP=$(abspath "${2:?FLAT_MAP}"); HERE=$CHECKS/progress
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
mkdir -p "$OUT/mods"
py "$HERE/make.py" "$DISC" "$MAP" "$OUT/mods/ours"
cp -R "$CHECKS/chapters/watch" "$OUT/mods/"
play() {  # NAME [VARIABLE=VALUE...]
  local name=$1; shift
  mkdir -p "$OUT/$name/user"
  printf '[mods]\nours = on\nwatch = on\n' > "$OUT/$name/user/settings.ini"
  env FE10_USER_DIR="$OUT/$name/user" FE10_NAND_DIR="$OUT/$name/nand" FE10_MODS_DIR="$OUT/mods" FE10_FAST=1 \
    FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT/$name" FE10_BOT="$HERE/$name.txt" FE10_QUIT_FRAME=26000 "$@" \
    "$HOST" --fe10-game-session "$DISC" > "$OUT/$name/game.log" 2>&1 || echo "FAIL $name: exit code $?"
}
resume() {  # NAME SAVE_OF
  mkdir -p "$OUT/$1/save"
  for f in FE10_US.dat banner.bin; do cp "$(find "$OUT/$2/nand" -name $f | head -1)" "$OUT/$1/save/"; done
  play "$1" FE10_NAND_TEMPLATE="$OUT/$1/save" FE10_AUTOPRESS="830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
}
cd "$ROOT"
play first FE10_AUTOPRESS="$NEWGAME"
resume second first
resume third second
save() { abspath "$(find "$OUT/$1/nand" -name FE10_US.dat | head -1)"; }
state() { py "$HERE/state.py" show "$DISC/FE10Data.cms" "$(save $1):$2"; }   # SESSION saves|suspends
same() { py "$HERE/state.py" diff "$DISC/FE10Data.cms" "$(save $1):$3" "$(save $2):$3"; }   # SESSION SESSION KIND
said() { sed -nE "s/.*mod 'watch' info: ($2.*)/\\1/p" "$OUT/$1/game.log" | tr -d '\r'; }
check() { if [[ $2 == $3 ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: $2, not $3"; fi; }   # $3 is a pattern
base=$(state first saves); battle=$(state second suspends)
line() { grep "^$2 " <<< "$1" || echo none; }
echo "-- the base save after chapter 1"
check "Edward: level, EXP, uses, new item and skill" "$(line "$base" PID_EDDIE)" "* force=5 lv=5 *IID_IRONSWORD:49,IID_VULNERARY:3,IID_ELIXIR:3 skills=*SID_CRITRISE*"
check "Nolan is dead" "$(line "$base" PID_NOYCE)" "* force=6 * hp=0 *"
check "Laura is in the army" "$(line "$base" PID_LAURA)" "* force=5 *"
check "convoy" "$(line "$base" convoy)" "convoy IID_VULNERARY:8"
check "gold and the three flags" "$(line "$base" chapter)" "chapter 5 * gold 5000 flags 25,27,28"
check "resumed and saved again" "$(same first second saves)" same
echo "-- the battle save in turn 2 of chapter 2"
check "Edward: EXP and uses go on" "$(line "$battle" PID_EDDIE)" "* force=0 lv=5 exp=83 * at=8,6 items=IID_IRONSWORD:48,*SID_CRITRISE*"
check "Micaiah moved; the flags of chapter 1 gave her three items" "$(line "$battle" PID_MICAIAH)" "* at=5,8 items=IID_LIGHT:40,IID_HERB:*,IID_HOLYWATER:*,IID_TORCH:* *"
check "Nolan stays dead, Leonardo takes his place" "$(line "$battle" PID_LEONARDO) / $(line "$battle" PID_NOYCE)" "* force=0 * at=13,8 * / * force=6 * hp=0 *"
check "Laura came on turn 2" "$(line "$battle" PID_LAURA)" "* force=0 * at=5,5 *"
check "turn, gold, flags with the chapter's own" "$(line "$battle" chapter)" "chapter 5 turn 2 gold 5000 flags 25,27,28,127"
check "resumed and saved again" "$(same second third suspends)" same
check "the resumed battle is won and the game goes on" "$(said third 'END C0105')" "END C0105 cleared=true now=55"
