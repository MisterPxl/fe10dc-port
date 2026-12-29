#!/bin/bash
# In-game check of version 2 of sdk/examples/randomizer: tables, chapter scripts, shops and enemy classes, and that each
# save keeps its own choices.
# usage: tools/port/script_checks/randomizer/check.sh OUT_DIR
#   new      New Game with the preset Chaos, seed 4242; a Battle Save on the prologue's map
#   again    that save, with other settings (everything off, seed 99): the same choices must hold
#   foreign  the same save without the mod's own data, as if it came from a game without the randomizer: nothing may change
#   off      that save without the randomizer: the disc's values
#   route    New Game to the first base (e3/bot.txt) with Chaos: enemies of four maps, both shops. Two minutes; the others run beside it
#   plain    the same route without the randomizer
# Prints PASS/FAIL lines (check.py). Pictures of the shops and maps in OUT_DIR/route.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/randomizer
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
session() {  # NAME, then the lines of [mod-config]; none: without the randomizer
  local o=$OUT/$1; mkdir -p "$o/user" "$o/mods"; cp -R "$HERE/watch" "$o/mods/"
  printf '[mods]\nwatch = on\n' > "$o/user/settings.ini"
  [[ $# == 1 ]] && return
  cp -R "$ROOT/sdk/examples/randomizer" "$o/mods/"
  { printf 'randomizer = on\n[mod-config]\nrandomizer.log_changes = on\n'; printf 'randomizer.%s\n' "${@:2}"; } >> "$o/user/settings.ini"
}
play() {   # NAME [VAR=VALUE...]
  local o=$OUT/$1; shift
  env FE10_USER_DIR="$o/user" FE10_NAND_DIR="$o/nand" FE10_MODS_DIR="$o/mods" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$o" \
    "$@" "$HOST" --fe10-game-session "$DISC" > "$o/game.log" 2>&1 || echo "FAIL the game ($o): exit code $?"
}
cd "$ROOT"
CHAOS=("preset = chaos" "seed = 4242")
session new "${CHAOS[@]}"; session route "${CHAOS[@]}"; session plain
session again "preset = custom" "seed = 99" "enemy_level = 0" "enemy_stats = 0" "enemy_weapons = off" "enemy_skills = 0" "weapon_triangle = off" "recruit_stats = 0"
session foreign "${CHAOS[@]}"; session off
cat > "$OUT/new/bot.txt" <<'BOT'
wait 5830
untilmenu 0x100 70 4 Wait
wait 60
press 0x200 4 60
press 0x200 4 60
settle 300
pick 0x800 Battle Save
wait 200
press 0x8 4 60
press 0x100 4 300
press 0x8 4 60
press 0x100 4 300
press 0x8 4 60
press 0x100 4 300
wait 300
quit
BOT
play route FE10_AUTOPRESS="$NEWGAME" FE10_BOT="$CHECKS/e3/bot.txt" FE10_QUIT_FRAME=140000 &
play plain FE10_AUTOPRESS="$NEWGAME" FE10_BOT="$CHECKS/e3/bot.txt" FE10_QUIT_FRAME=140000 &
play new FE10_AUTOPRESS="$NEWGAME" FE10_BOT="$OUT/new/bot.txt" FE10_QUIT_FRAME=60000
mkdir "$OUT/save"; find "$OUT/new/nand" \( -name FE10_US.dat -o -name banner.bin \) -exec cp {} "$OUT/save/" \;
for d in mod-data mod-saves; do [[ -d $OUT/new/user/$d ]] && cp -R "$OUT/new/user/$d" "$OUT/again/user/"; done
for s in again foreign off; do
  play $s FE10_NAND_TEMPLATE="$OUT/save" FE10_AUTOPRESS=830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5 FE10_QUIT_FRAME=4200 &
done
wait
py "$HERE/check.py" "$OUT"
