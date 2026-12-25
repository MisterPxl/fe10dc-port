#!/bin/bash
# Is command 13 of a location event Seize, and who may use it? One chapter with our own script
# (make.py) in the prologue slot, with a tile for each of the commands 13, 42 and 14.
# usage: tools/port/script_checks/seize/check.sh OUT_DIR
#   own    Edward and Micaiah as they are: menus, Wait on the tile, then Seize the turn after
#   swap   the script gives SID_HERO to Edward and takes it from Micaiah: he seizes
#   arrive Edward, the only unit our Arrive event (42) accepts, ends the chapter with it
# All run together, half a minute. Prints PASS/FAIL lines. Look at the pictures too.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/seize
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
cd "$ROOT"
play() {  # NAME [swap]
  mkdir -p "$OUT/$1/user"
  py "$HERE/make.py" "$DISC" "$OUT/$1/mods/seize" $2
  cp -R "$CHECKS/chapters/watch" "$OUT/$1/mods/"
  printf '[mods]\nseize = on\nwatch = on\n' > "$OUT/$1/user/settings.ini"
  env FE10_USER_DIR="$OUT/$1/user" FE10_NAND_DIR="$OUT/$1/nand" FE10_MODS_DIR="$OUT/$1/mods" FE10_FAST=1 \
    FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT/$1" FE10_AUTOPRESS="$NEWGAME" FE10_BOT="$HERE/$1.txt" FE10_QUIT_FRAME=40000 \
    "$HOST" --fe10-game-session "$DISC" > "$OUT/$1/game.log" 2>&1 || echo "FAIL $1: exit code $?"
}
play own &
play swap swap &
play arrive &
wait
# the lines of one step, from its MARK to the next one: the first menu, and the chapter's end
step() { tr -d '\r' < "$OUT/$1/game.log" | awk -v m="$2" '/fe10-bot: MARK / { on = $3 == m } on'; }
menu() { step $1 $2 | sed -nE 's/.*bot: menu (.*Wait.*)/\1/p' | head -1; }
ends() { step $1 $2 | sed -nE "s/.*mod 'watch' info: (END.*)/\1/p"; }
check() { if [[ $2 == $3 ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: $2, not $3"; fi; }   # $3 is a pattern
has() { menu $1 $2 | tr '|' '\n' | grep -cx "$3" || true; }   # 1: the menu has the entry; 0: not
check "a menu was read for every step" "$(for s in micaiah-arrive edward-seize edward-arrive edward-escape micaiah-wait; do menu own $s; done | wc -l | tr -d " ")" 5
check "Seize (13): Micaiah, not Edward" "$(has own micaiah-wait Seize) $(has own edward-seize Seize)" "1 0"
check "Arrive (42): Edward, not Micaiah, as our script says" "$(has own edward-arrive Arrive) $(has own micaiah-arrive Arrive)" "1 0"
check "Escape (14): Edward" "$(has own edward-escape Escape)" 1
check "Wait on the tile does not end the chapter" "$(ends own micaiah-wait)$(ends own waited)" ""
check "Micaiah seizes the turn after, without moving" "$(ends own micaiah-seize)" "END C0101 cleared=true now=2"
check "SID_HERO moved to Edward: Seize for him, not for Micaiah" "$(has swap edward-seize Seize) $(has swap micaiah-seize Seize)" "1 0"
check "Edward seizes" "$(ends swap edward-seize)" "END C0101 cleared=true now=2"
check "Edward arrives" "$(ends arrive edward-arrive)" "END C0101 cleared=true now=2"
