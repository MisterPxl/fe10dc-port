#!/bin/bash
# In-game check of lot D1 (fe10.battle strikes, follow-up, triangle, affinity, biorhythm).
# usage: tools/port/script_checks/d1/run.sh OUT_DIR MODE
#   Runs this mod through run_lot.sh with a bot script (Micaiah waits, fixed RNG, Edward attacks,
#   state dump after the battle), then check_dump.py compares the battle log and the BU fields of
#   the dump with what the hooks saw (mode 0) or were told to do (mode 1).
# Needs fe10_host (lib.sh) (macOS: the Battle's window address is read with nm) and the disc
# extract in orig/RFEE01/files. Rev 0 timing. Prints PASS/FAIL lines.
set -e
. "$(dirname "$0")/../lib.sh"
HERE=$(abspath "$(dirname "$0")")
OUT=$(abspath "${1:?OUT_DIR}"); MODE=${2:?MODE}
SRC="$OUT.src"
rm -rf "$SRC"; mkdir -p "$SRC/d1"
cp -R "$HERE/mod.json" "$HERE/res" "$SRC/d1/"
cat > "$SRC/d1/bot.txt" <<BOT
wait 5830
untilmenu 0x100 70 4 Wait
wait 60
press 0x200 4 60
press 0x200 4 60
settle 200
rngset 4660 22136 39612
wait 30
settle 200
log MARK d1-attack
act 6 1 1
settle 300
statedump $OUT/after.dump d1
log MARK d1-dump
BOT
"$ROOT/tools/port/script_checks/run_lot.sh" "$SRC/d1" "$OUT" "$MODE" 34000
BATTLE=$($(command -v nm || echo llvm-nm) "$HOST" | awk '$3 == "_lbl_803C8E80" || $3 == "lbl_803C8E80" { print $1 }' | head -1)
py "$HERE/check_dump.py" "$OUT/after.dump" "$OUT/game.log" "$MODE" "0x$BATTLE" "$DISC/FE10Data.cms"
