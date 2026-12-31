#!/bin/bash
# The rewind window (docs/port/REWIND.md): the map shows the selected moment, Cancel brings the present back
# without a trace, Confirm costs one use, a caught Game Over can be undone or taken. The mod menu (F1) closes the
# window, or covers it after a Game Over; its keys do nothing in the window, nor in
# the restart window.
# usage: tools/port/script_checks/rewind_view/check.sh OUT_DIR SAVE_DIR
#   SAVE_DIR  a folder with FE10_US.dat (and banner.bin) whose slot 1 has a battle save of the prologue's first
#             turn: OUT_DIR/tmpl of rewind_save.sh. Seven short games run side by side, about 20 seconds.
# Needs fe10_host (lib.sh) and the disc extract in orig/RFEE01/files. Rev 0 timing. Prints PASS/FAIL lines.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); SAVE=$(abspath "${2:?SAVE_DIR}")
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
[[ -f $SAVE/FE10_US.dat ]] || { echo "no FE10_US.dat in $SAVE"; exit 1; }
cd "$ROOT"
START='wait 2700
settle 200
act 6 1 1
settle 300'
game() {   # NAME, the uses per chapter; the bot script comes from stdin
  local dir=$OUT/$1
  mkdir -p "$dir/user"
  { echo "$START"; cat; echo quit; } > "$dir/bot.txt"
  printf '[rewind]\nenabled = on\nper_chapter = %s\n' "$2" > "$dir/user/settings.ini"
  env FE10_USER_DIR="$dir/user" FE10_NAND_DIR="$dir/nand" FE10_NAND_TEMPLATE="$SAVE" FE10_FAST=1 FE10_OFFSCREEN=960x624 \
    FE10_AUTOPRESS="830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5" FE10_BOT="$dir/bot.txt" FE10_SHOT_DIR="$dir" \
    FE10_TRACE_REWIND=1 FE10_REWIND_ASK=1 FE10_QUIT_FRAME=25000 \
    "$HOST" --fe10-game-session "$DISC" > "$dir/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
game look 3 <<B &
act 5 1 1
nextturn
settle 300
act 6 1 1
settle 200
log MARK present
dump
rewindinfo
key R
wait 40
key Up
wait 40
log MARK older
dump
key Escape
wait 60
settle 200
log MARK cancelled
dump
rewindinfo
key R
wait 40
key Return
wait 60
settle 200
log MARK confirmed
dump
rewindinfo
B
game undo 3 <<B &
setflag gf_gameover
act 5 1 1
wait 600
key Return
wait 60
settle 200
log MARK undone
rewindinfo
B
game take 3 <<B &
setflag gf_gameover
act 5 1 1
wait 600
key Escape
wait 40
key Return
wait 600
log MARK taken
rewindinfo
B
game spent 1 <<B &
act 5 1 1
nextturn
settle 300
key R
wait 40
key Return
wait 60
settle 200
log MARK first
rewindinfo
act 5 1 1
nextturn
settle 300
key R
wait 40
key Return
wait 40
key Escape
wait 60
settle 200
log MARK second
rewindinfo
B
game menu 3 <<B &
act 5 1 1
nextturn
settle 300
act 6 1 1
settle 200
log MARK present
dump
key R
wait 40
key Up
wait 40
key F1
wait 40
key Down
wait 20
key Return
wait 40
key F1
wait 60
settle 200
log MARK closed
dump
rewindinfo
B
game menuover 3 <<B &
setflag gf_gameover
act 5 1 1
wait 600
key F1
wait 40
key Return
wait 40
key F1
wait 60
log MARK covered
rewindinfo
key Return
wait 60
settle 200
log MARK undone
rewindinfo
B
game restart 3 <<B &
restartopen
wait 60
key F1
wait 40
key Return
wait 40
key Down
wait 20
key Return
wait 200
B
wait
log() { tr -d '\r' < "$OUT/$1/game.log"; }
part() { log "$1" | sed -n "/MARK $2 /,/MARK $3 /p"; }
units() { part "${3:-look}" "$1" "$2" | sed -nE 's/^fe10-bot: +unit +([0-9]+) (side [0-9] at [-0-9]+,[-0-9]+ hp [0-9]+) .* (lv [0-9]+ exp [0-9]+) .*/\1 \2 \3/p'; }
uses() { log "$1" | sed -n "/MARK $2 /,\$p" | sed -nE 's/.*rewind ready [01], uses ([0-9]+)\/.*/\1/p' | head -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1"; else echo "FAIL $1: ${2:-nothing}, not ${3:-nothing}"; fi; }
differ() { if [[ -n $2 && $2 != "$3" ]]; then echo "PASS $1"; else echo "FAIL $1: ${2:-nothing}"; fi; }
now=$(units present older); older=$(units older cancelled)
differ "the map shows the older moment" "$older" "$now"
check "Cancel brings the present back" "$(units cancelled confirmed)" "$now"
check "and costs nothing" "$(uses look cancelled)" 0
differ "Confirm goes back" "$(units confirmed END)" "$now"
check "for one use" "$(uses look confirmed)" 1
check "the last action of a turn has its name" "$(log look | grep -c 'snapshot 2 "Turn 2 · Micaiah moved"')" 1
check "a state put back and written again is the same (bytes that differ, at most 2)" \
  "$(log look | sed -nE 's/.*applied .* ms, ([0-9]+) of .*/\1/p' | awk '$1 > 2' | wc -l | tr -d ' ')" 0
check "a Game Over opens the window" "$(log undo | grep -c 'window open (3 points, Game Over)')" 1
check "and can be undone for one use" "$(uses undo undone)" 1
check "or taken" "$(log take | grep -c 'the Game Over is accepted')" 1
check "without a use" "$(uses take taken)" 0
check "the last use" "$(uses spent first)" 1
check "none is left after it" "$(uses spent second)" 1
check "the mod menu opens over the window" "$(log menu | grep -c 'fe10-menu: open')" 1
check "which closes and brings the present back" "$(units closed END menu)" "$(units present closed menu)"
check "the keys of the menu rewind nothing" "$(uses menu closed)" 0
check "nor after a Game Over" "$(uses menuover covered)" 0
check "where the window is still there afterwards" "$(uses menuover undone)" 1
check "the keys of the menu restart nothing" "$(log restart | grep -c 'restart chapter')" 0
