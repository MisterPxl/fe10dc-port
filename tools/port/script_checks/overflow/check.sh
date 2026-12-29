#!/bin/bash
# Two places where the game follows an empty pointer, which the Wii forgives:
#   0  a unit whose class has no other form is transformed by an event
#   1  a unit gets a 19th skill
# usage: tools/port/script_checks/overflow/check.sh OUT_DIR
# A patched prologue script does both, each in a game of its own. Half a minute. Prints PASS/FAIL lines.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/overflow
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
mkdir -p "$OUT"
play() {   # MODE
  local mod=$OUT/mod$1/overflow log=$OUT/$1/game.log
  mkdir -p "$OUT/mod$1"; cp -R "$HERE" "$mod"; rm -f "$mod/check.sh" "$mod/build_cmb.py"
  py "$HERE/build_cmb.py" "$DISC" "$mod" "$1"
  "$CHECKS/run_lot.sh" "$mod" "$OUT/$1" "$1" 30200 > "$OUT/$1.txt" 2>&1 || true
}
play 0 & play 1 & wait
for mode in 0 1; do
  grep -E '^(PASS|FAIL)' "$OUT/$mode.txt" || echo "FAIL game $mode said nothing"
  if grep -qiE 'crash|signal [0-9]|SIGSEGV|abort' "$OUT/$mode/game.log"; then echo "FAIL game $mode crashed"; else echo "PASS game $mode went on"; fi
done
