#!/bin/zsh
# In-game check of lot B1 (fe10.units items, skills, supports), RFEE01 Rev 0.
# usage: tools/port/script_checks/b1/check.sh OUT_DIR MODE
#   Session 1: run_lot.sh with this mod and bot.txt (prologue: marker, writes in mode 1, Edward's
#   status screen in OUT_DIR/s1/shot_*.ppm, Edward attacks, Battle Save).
#   Session 2: the NAND of session 1 as template, Resume Chapter, the mod reads Edward again.
#   Then savegame.py reads the Battle Save (an independent reader of the game's own save code)
#   and compares Edward's skills, items and support points with what the mod logged.
# Prints every PASS/FAIL line of both sessions and of the comparison.
set -e
ROOT=${0:A:h:h:h:h:h}
OUT=${1:?OUT_DIR}; MODE=${2:?MODE}
rm -rf "$OUT"; mkdir -p "$OUT"
echo "== session 1"
"$ROOT/tools/port/script_checks/run_lot.sh" "$ROOT/tools/port/script_checks/b1" "$OUT/s1" "$MODE" ${S1_END:-40000}
grep -q "MARK saved" "$OUT/s1/game.log" || echo "FAIL session 1 reached the Battle Save"
SAVE=$(find "$OUT/s1/nand" -name FE10_US.dat | head -1)
[[ -n "$SAVE" ]] || { echo "FAIL no save file"; exit 1; }
mkdir -p "$OUT/tmpl" "$OUT/s2/user" "$OUT/s2/mods"; cp "$SAVE" "$OUT/tmpl/"
B=$(find "$OUT/s1/nand" -name banner.bin | head -1); [[ -n "$B" ]] && cp "$B" "$OUT/tmpl/"
cp -R "$ROOT/tools/port/script_checks/b1" "$OUT/s2/mods/"; rm -f "$OUT/s2/mods/b1/bot.txt"
printf '[mods]\nb1 = on\n[mod-config]\nb1.mode = %s\nb1.session = 2\n' "$MODE" > "$OUT/s2/user/settings.ini"
# Title screen: Resume Chapter (rewind_save.sh)
P2="830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
cd "$ROOT"
FE10_USER_DIR="$OUT/s2/user" FE10_NAND_DIR="$OUT/s2/nand" FE10_NAND_TEMPLATE="$OUT/tmpl" FE10_MODS_DIR="$OUT/s2/mods" \
FE10_FAST=1 FE10_OFFSCREEN=1 FE10_AUTOPRESS="$P2" FE10_SHOT_DIR="$OUT/s2" FE10_QUIT_FRAME=${S2_END:-3600} \
  "${FE10_HOST:-$ROOT/build/ci-gfx/fe10_host}" --fe10-game-session "${FE10_DISC:-$ROOT/orig/RFEE01/files}" > "$OUT/s2/game.log" 2>&1 || true
echo "== session 2"
grep -E "mod '(b1|local.test.b1)' (info: (PASS|FAIL)|error)" "$OUT/s2/game.log" | sed -E "s/^fe10: mod '[^']*' info: //"
echo "== savegame.py"
python3 -I "$ROOT/tools/formats/savegame.py" "$SAVE" --fe10data "${FE10_DISC:-$ROOT/orig/RFEE01/files}/FE10Data.cms" --json "$OUT/save.json" > /dev/null
python3 -I "$ROOT/tools/port/script_checks/b1/compare.py" "$OUT/save.json" "$OUT/s1/game.log" "$OUT/s2/game.log"
