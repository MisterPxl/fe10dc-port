#!/bin/bash
# In-game check of the example mods sdk/examples/randomizer and sdk/examples/custom_skill_demo.
# usage: tools/port/script_checks/examples/check.sh OUT_DIR [SAVE_DIR]
#   off  the prologue map without the two mods
#   a    with them, seed 4242: Edward, wounded, attacks; Battle Save
#   b    the same seed again (the same units must come out)
#   c    another seed
#   r    the Battle Save of run a, resumed (the recruits must not change a second time)
# With SAVE_DIR (a resumed save at the base before a chapter, such as 1-5), the same on its map,
# whose enemies carry more kinds of weapons:
#   moff, ma, mc  without the mods, seed 4242, seed 99
# The sessions run in parallel, four at a time (about two minutes). Prints PASS/FAIL lines (check.py).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/examples
SAVE=${2:+$(abspath "$2")}
rm -rf "$OUT"; mkdir -p "$OUT"
bot() {
  cat <<'BOT'
wait 5830
untilmenu 0x100 70 4 Wait
wait 60
press 0x200 4 60
press 0x200 4 60
settle 300
rngset 24158 24158 1
wait 30
sethp 6 8
act 6 1 1
settle 400
rngset 24158 24158 2
wait 60
BOT
  [[ $1 == a ]] && cat <<'BOT'
pick 0x800 Battle Save
wait 200
press 0x8 4 60
press 0x100 4 300
press 0x8 4 60
press 0x100 4 300
press 0x8 4 60
press 0x100 4 300
wait 300
BOT
  echo "log MARK end"; echo quit
}
mapbot() {   # the start of h/bot.txt: from the base to the first turn of the chapter
  sed -n '/^blinkpin/,/^settle/p' "$CHECKS/h/bot.txt"
  printf 'rngset 24158 24158 1\nwait 60\nlog MARK end\nquit\n'
}
session() {   # session NAME SEED: with the two mods unless SEED is empty
  local o=$OUT/$1; mkdir -p "$o/user" "$o/mods"
  cp -R "$HERE/watch" "$o/mods/"
  printf '[mods]\nwatch = on\n' > "$o/user/settings.ini"
  if [[ -n $2 ]]; then
    cp -R "$ROOT/sdk/examples/randomizer" "$ROOT/sdk/examples/custom_skill_demo" "$o/mods/"
    printf 'randomizer = on\ncustom_skill_demo = on\n[mod-config]\nrandomizer.seed = %s\nrandomizer.enemy_skills = 60\nrandomizer.log_changes = on\nrandomizer.any_save = on\ncustom_skill_demo.chance = 100\n' "$2" >> "$o/user/settings.ini"
  fi
}
play() {   # play NAME [VAR=VALUE...]
  local o=$OUT/$1; shift
  env FE10_USER_DIR="$o/user" FE10_NAND_DIR="$o/nand" FE10_MODS_DIR="$o/mods" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$o" \
    "$@" "$HOST" --fe10-game-session "$DISC" > "$o/game.log" 2>&1 || true
}
cd "$ROOT"
session off ""; session a 4242; session b 4242; session c 99; session r 4242
for s in off a b c; do
  bot $s > "$OUT/$s/bot.txt"
  play $s FE10_AUTOPRESS="$NEWGAME" FE10_BOT="$OUT/$s/bot.txt" FE10_QUIT_FRAME=60000 &
done
wait
RESUME=FE10_AUTOPRESS=830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5
if [[ -n $SAVE ]]; then
  session moff ""; session ma 4242; session mc 99
  for s in moff ma mc; do
    mapbot > "$OUT/$s/bot.txt"
    play $s FE10_NAND_TEMPLATE="$SAVE" "$RESUME" FE10_BOT="$OUT/$s/bot.txt" FE10_QUIT_FRAME=60000 &
  done
fi
mkdir "$OUT/save"
find "$OUT/a/nand" \( -name FE10_US.dat -o -name banner.bin \) -exec cp {} "$OUT/save/" \;
for d in mod-data mod-saves; do [[ -d $OUT/a/user/$d ]] && cp -R "$OUT/a/user/$d" "$OUT/r/user/"; done
play r FE10_NAND_TEMPLATE="$OUT/save" "$RESUME" FE10_QUIT_FRAME=4200 &
wait
py "$HERE/check.py" "$OUT"
