#!/bin/bash
# In-game check of lot H: fe10.map doors, chests and fog, fe10.battle on_staff_exp.
# usage: tools/port/script_checks/h/check.sh OUT_DIR MODE SAVE_DIR
#   SAVE_DIR  a NAND template (FE10_US.dat, banner.bin) whose resumed save is at the base before
#             1-4 (map bmap0105, with doors and chests). Not in the repository: make one by playing.
# The door and chest tiles come from mapdata.py, an independent reader of the map file.
# Prints PASS/FAIL lines. Rev 1 timing (menus are awaited, so Rev 0 should work too; not run).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); MODE=${2:?MODE}; SAVE=$(abspath "${3:?SAVE_DIR}")
HERE=$CHECKS/h
tiles() {   # tiles SET CLEAR: "x:y x:y" of the model objects with flag SET and none of CLEAR
  py "$ROOT/tools/formats/mapdata.py" "$DISC/zmap/bmap0105/map.cmp" --json | py -c "
import json, sys
m = json.load(sys.stdin)
f = lambda i: m['mapdesc'][i['desc']]['flags']
print(' '.join('%d:%d' % (i['x'], i['y']) for i in m['mapinst'] if f(i) & $1 and not f(i) & $2))"
}
DOORS=$(tiles 0x1000 0x10); CHESTS=$(tiles 0x200 0x410)
rm -rf "$OUT"; mkdir -p "$OUT/user" "$OUT/mods"
cp -R "$HERE" "$OUT/mods/h"; rm -f "$OUT/mods/h/bot.txt" "$OUT/mods/h/check.sh"
printf '[mods]\nh = on\n[mod-config]\nh.mode = %s\nh.doors = %s\nh.chests = %s\n' "$MODE" "$DOORS" "$CHESTS" > "$OUT/user/settings.ini"
cp "$HERE/bot.txt" "$OUT/bot.txt"
cd "$ROOT"
FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/nand" FE10_NAND_TEMPLATE="$SAVE" FE10_MODS_DIR="$OUT/mods" FE10_FAST=1 FE10_OFFSCREEN=1 \
FE10_AUTOPRESS="830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5" FE10_BOT="$OUT/bot.txt" FE10_SHOT_DIR="$OUT" FE10_QUIT_FRAME=60000 \
  "$HOST" --fe10-game-session "$DISC" > "$OUT/game.log" 2>&1 || true
grep -E "mod '(h|local.test.h)' (info: (PASS|FAIL)|error)|script mod '(h|local.test.h)' failed" "$OUT/game.log" | sed -E "s/^fe10: mod '[^']*' info: //"
grep -q "MARK end" "$OUT/game.log" || echo "FAIL the bot reached the end"
