#!/bin/bash
# Do the settings for enemies (port/rvl-extra/gameplay.cpp) change the enemies of the prologue's own map, and only them?
# usage: tools/port/script_checks/enemies/check.sh OUT_DIR
# Two games, half a minute. Prints PASS/FAIL lines.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/enemies
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
play() {  # NAME, then the lines of [rules]
  local home=$OUT/$1
  mkdir -p "$home/user" "$home/nand" "$home/mods"; cp -R "$HERE/watch" "$home/mods/"
  { printf '[mods]\nwatch = on\n[rules]\n'; printf '%s\n' "${@:2}"; } > "$home/user/settings.ini"
  env FE10_USER_DIR="$home/user" FE10_NAND_DIR="$home/nand" FE10_MODS_DIR="$home/mods" FE10_FAST=1 FE10_OFFSCREEN=1 \
    FE10_AUTOPRESS="$PROLOGUE" FE10_QUIT_FRAME=29200 "$HOST" "$DISC" > "$home/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play off & play on 'enemy_level = 3' 'enemy_hp = 100' 'enemy_power = 50' 'enemy_speed = -100' 'enemy_defence = 100' 'boss_hp = 10' 'boss_stats = 5' & wait
# hp str mag skl spd lck def res of the first enemy with this ID
stats() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*ENEMY $2 .* level=([0-9]+) [a-z]+ (.*)/\1 \2/p" | sort | head -1; }
check() { if [[ $2 == 1 ]]; then echo "PASS $1 ($3)"; else echo "FAIL $1: ${3:-nothing}"; fi; }
read -r l hp str mag skl spd lck def res <<< "$(stats off PID_GOON)"; read -r L HP STR MAG SKL SPD LCK DEF RES <<< "$(stats on PID_GOON)"
check "a bandit has three levels more" "$(( L == l + 3 ))" "$l -> $L"
check "more HP, strength, defence and resistance" "$(( HP >= hp + 4 && STR > str && DEF >= def + 3 && RES >= res + 3 ))" "$hp $str $def $res -> $HP $STR $DEF $RES"
check "no more skill and speed" "$(( SKL == skl && SPD == spd ))" "$skl $spd -> $SKL $SPD"
read -r l hp str mag skl spd lck def res <<< "$(stats off PID_PUGO)"; read -r L HP STR MAG SKL SPD LCK DEF RES <<< "$(stats on PID_PUGO)"
check "the boss keeps his level and has 10 HP and 5 of each stat more" \
  "$(( L == l && HP == hp + 10 && STR == str + 5 && SKL == skl + 5 && SPD == spd + 5 && DEF == def + 5 && RES == res + 5 ))" "$l $hp $str $def -> $L $HP $STR $DEF"
check "the opponent of the tutorial stays as he is" "$([[ -n $(stats off PID_TUT_SW_R) && $(stats off PID_TUT_SW_R) == "$(stats on PID_TUT_SW_R)" ]] && echo 1)" "$(stats on PID_TUT_SW_R)"
