#!/bin/zsh
# In-game check of the closing lot Z: a handler that fails mid-battle, and an enemy unit (side 1).
# usage: tools/port/script_checks/z/check.sh OUT_DIR
#   Runs this mod twice through run_lot.sh with bot.txt (OUT_DIR/m0 observes, OUT_DIR/m1 raises in
#   the first on_damage call of the second prologue entry), then compare.py reads both logs, the
#   dispos of the prologue (tools/formats/dispos.py) and FE10Data (fe10data.py).
# Needs build/ci-gfx/fe10_host and the disc extract in orig/RFEE01/files. Rev 0 timing.
# Prints PASS/FAIL lines.
set -e
ROOT=${0:A:h:h:h:h:h}
OUT=${1:?OUT_DIR}; OUT=${OUT:A}
rm -rf "$OUT"; mkdir -p "$OUT"
for m in 0 1; do
  "$ROOT/tools/port/script_checks/run_lot.sh" "$ROOT/tools/port/script_checks/z" "$OUT/m$m" $m 34000 > "$OUT/m$m.out" || true
  echo "== mode $m (mod lines of the log: $OUT/m$m/game.log)"
  grep -E "^(PASS|FAIL)|error" "$OUT/m$m.out" || true
done
python3 -I "$ROOT/tools/port/script_checks/z/compare.py" "$OUT/m0/game.log" "$OUT/m1/game.log" \
  "$ROOT/orig/RFEE01/files/zmap/bmap0101/dispos_n.bin" "$ROOT/orig/RFEE01/files/FE10Data.cms"
