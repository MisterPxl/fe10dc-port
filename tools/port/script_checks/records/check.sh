#!/bin/bash
# Can FE10Data's person, class and item tables grow? A new character of a new class with a new
# weapon, all at the end of their tables, is placed in the prologue, fights, is saved and resumed.
# usage: tools/port/script_checks/records/check.sh OUT_DIR [base]
#   few, many   New Game, attack, Battle Save. "many" has 300 more records before each new one
#   again       resumes the save of "few" with the same tables
#   moved       ... with the tables of "many": the new records have other numbers
#   without     ... with the disc's tables: the new IDs do not exist, the unit is gone
#   base, next  with "base": four chapters and a save in the base; then that save with the
#               tables of "many", into chapter 1-4
# The New Games run together, then the saves: one minute, or three with "base". Prints PASS/FAIL
# lines. Look at the pictures too (OUT_DIR/*/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); BASE=$2; HERE=$CHECKS/records
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
mkdir -p "$OUT"/{few,many}/mods "$OUT/without/mods"
py "$HERE/make.py" "$DISC" "$OUT/few/mods/new" 0 & few=$!
py "$HERE/make.py" "$DISC" "$OUT/many/mods/new" 300
wait $few
for s in few many without; do cp -R "$HERE/watch" "$OUT/$s/mods/"; done
play() {  # NAME MODS BOT [VARIABLE=VALUE...]
  local name=$1 mods=$2 bot=$3; shift 3
  mkdir -p "$OUT/$name/user"
  printf '[mods]\nnew = on\nwatch = on\n' > "$OUT/$name/user/settings.ini"
  env FE10_USER_DIR="$OUT/$name/user" FE10_NAND_DIR="$OUT/$name/nand" FE10_MODS_DIR="$OUT/$mods/mods" FE10_FAST=1 \
    FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT/$name" ${bot:+FE10_BOT="$HERE/$bot.txt"} "$@" \
    "$HOST" --fe10-game-session "$DISC" > "$OUT/$name/game.log" 2>&1 || echo "FAIL $name: exit code $?"
}
resume() {  # NAME MODS BOT SAVE_OF [VARIABLE=VALUE...]
  local name=$1 mods=$2 bot=$3 from=$4 f; shift 4
  mkdir -p "$OUT/$name/save"
  for f in FE10_US.dat banner.bin; do cp "$(find "$OUT/$from/nand" -name $f | head -1)" "$OUT/$name/save/" || return 0; done
  play "$name" "$mods" "$bot" FE10_NAND_TEMPLATE="$OUT/$name/save" "$@" \
    FE10_AUTOPRESS="830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
}
cd "$ROOT"
play few few fight FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=45000 &
play many many fight FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=45000 &
[[ $BASE ]] && play base few base FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=200000 &
wait
resume again few "" few FE10_SHOT=3400 FE10_QUIT_FRAME=3600 &
resume moved many "" few FE10_SHOT=3400 FE10_QUIT_FRAME=3600 &
resume without without "" few FE10_SHOT=3400 FE10_QUIT_FRAME=3600 &
[[ $BASE ]] && resume next many next base FE10_QUIT_FRAME=60000 &
wait
line() { sed -nE "s/.*mod 'watch' info: $2 $3 //p" "$OUT/$1/game.log"; }   # SESSION KIND WHEN
check() { if [[ $2 == $3 ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: $2, not $3"; fi; }   # $3 is a pattern
START="JID_DUELIST lv=4 exp=0 hp=27/27 str=7 lck=3 def=9 mov=7 at=12,11 items=IID_SABRE:33,IID_VULNERARY:8"
check "few: the new numbers" "$(line few TABLE mark1)" "person=462 job=172 item=297 of 462 172 297"
check "many: the new numbers" "$(line many TABLE mark1)" "person=762 job=472 item=597 of 762 472 597"
for s in few many; do
  check "$s: deployed with the stats of the new records" "$(line $s UNIT mark1)" "$START"
  check "$s: the new names" "$(line $s TEXT mark1)" "Recruit / Duelist / Sabre"
  after=$(line $s UNIT mark2)
  check "$s: fought" "$([[ $after == *exp=0* || $after == *SABRE:33* || -z $after ]] && echo no || echo yes)" yes
  check "$s: saved" "$(grep -c "MARK saved" "$OUT/$s/game.log")" 1
done
fought=$(line few UNIT mark2)
check "again: the same unit from the save" "$(line again UNIT map)" "${fought:-none}"
check "moved: the same unit under other numbers" "$(line moved UNIT map)" "${fought:-none}"
check "without: no such unit, the rest loads" "$(line without UNIT map)" "none of 254"
if [[ $BASE ]]; then
  check "base: still in the army after four chapters" "$(line base UNIT mark1)" "JID_DUELIST*IID_SABRE:33*"
  check "next: the base save under other numbers" "$(line next UNIT mark1)" "$(line base UNIT mark1)"
  check "next: on the map of 1-4" "$(line next UNIT mark2)" "JID_DUELIST*IID_SABRE:33*"
fi
