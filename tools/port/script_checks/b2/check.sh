#!/bin/zsh
# In-game check of lot B2 (fe10.units move, spawn, remove), RFEE01 Rev 0.
# usage: tools/port/script_checks/b2/check.sh OUT_DIR MODE
#   Session 1: New Game and the scripted prologue input of run_lot.sh, then bot.txt with rewind on
#   (markers A, B, C of res/main.luau; screenshots OUT_DIR/s1/shot_*.ppm; Battle Save at B).
#   Session 2: the NAND of session 1 as template, Resume Chapter, the mod logs every unit.
#   compare.py then checks the units the mod logged at B against savegame.py (an independent
#   reader of the game's own save code) and against the resumed session.
# Prints every PASS/FAIL line of both sessions and of the comparison.
set -e
ROOT=${0:A:h:h:h:h:h}
OUT=${1:?OUT_DIR}; MODE=${2:?MODE}
HOST=${FE10_HOST:-$ROOT/build/ci-gfx/fe10_host}; DISC=${FE10_DISC:-$ROOT/orig/RFEE01/files}
# The prologue map's border (map.cmp header byte 0x11 = map model +0xB0, fn_8013554C), for the mod.
BORDER=$(python3 -I "$ROOT/tools/formats/mapdata.py" "$DISC/zmap/bmap0101/map.cmp" --json | python3 -I -c "import json,sys; print(json.load(sys.stdin)['header']['unk_11'])")
rm -rf "$OUT"; mkdir -p "$OUT/s1/user" "$OUT/s1/mods" "$OUT/s2/user" "$OUT/s2/mods" "$OUT/tmpl"
for s in s1 s2; do cp -R "$ROOT/tools/port/script_checks/b2" "$OUT/$s/mods/"; rm -f "$OUT/$s/mods/b2/bot.txt"; done
printf '[mods]\nb2 = on\n[mod-config]\nb2.mode = %s\nb2.border = %s\n[rewind]\nenabled = on\nper_chapter = 0\n' "$MODE" "$BORDER" > "$OUT/s1/user/settings.ini"
printf '[mods]\nb2 = on\n[mod-config]\nb2.mode = %s\nb2.border = %s\nb2.session = 2\n' "$MODE" "$BORDER" > "$OUT/s2/user/settings.ini"
# unit 7 is the spawned bandit (the head of the free pool in this run); mode 0 spawns nothing
if [[ $MODE == 0 ]]; then grep -v "^unit 7" "$ROOT/tools/port/script_checks/b2/bot.txt" > "$OUT/s1/bot.txt"
else cp "$ROOT/tools/port/script_checks/b2/bot.txt" "$OUT/s1/bot.txt"; fi
# New Game, then 2 every 70 frames through the prologue and its tutorial maps (run_lot.sh)
P="3350:0x10:5,3850:0x100:5,4200:0x100:5,4600:0x100:5,5000:0x100:5,5400:0x100:5"
for ((f=5900; f<29080; f+=70)); do P="$P,$f:0x100:5"; done
cd "$ROOT"
FE10_USER_DIR="$OUT/s1/user" FE10_NAND_DIR="$OUT/s1/nand" FE10_MODS_DIR="$OUT/s1/mods" FE10_FAST=1 FE10_OFFSCREEN=1 \
FE10_AUTOPRESS="$P" FE10_BOT="$OUT/s1/bot.txt" FE10_SHOT_DIR="$OUT/s1" FE10_QUIT_FRAME=${S1_END:-48000} \
  "$HOST" --fe10-game-session "$DISC" > "$OUT/s1/game.log" 2>&1 || true
echo "== session 1"
grep -E "mod '(b2|local.test.b2)' (info: (PASS|FAIL)|error)|script mod '(b2|local.test.b2)' failed" "$OUT/s1/game.log" | sed -E "s/^fe10: mod '[^']*' info: //"
grep -q "MARK saved" "$OUT/s1/game.log" || echo "FAIL session 1 reached the Battle Save"
grep -q "MARK rewound-2" "$OUT/s1/game.log" || echo "FAIL session 1 reached the second rewind"
SAVE=$(find "$OUT/s1/nand" -name FE10_US.dat | head -1)
[[ -n "$SAVE" ]] || { echo "FAIL no save file"; exit 1; }
cp "$SAVE" "$OUT/tmpl/"
B=$(find "$OUT/s1/nand" -name banner.bin | head -1); [[ -n "$B" ]] && cp "$B" "$OUT/tmpl/"
# Title screen: Resume Chapter (rewind_save.sh)
P2="830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
FE10_USER_DIR="$OUT/s2/user" FE10_NAND_DIR="$OUT/s2/nand" FE10_NAND_TEMPLATE="$OUT/tmpl" FE10_MODS_DIR="$OUT/s2/mods" \
FE10_FAST=1 FE10_OFFSCREEN=1 FE10_AUTOPRESS="$P2" FE10_SHOT="3400" FE10_SHOT_DIR="$OUT/s2" FE10_QUIT_FRAME=${S2_END:-3600} \
  "$HOST" --fe10-game-session "$DISC" > "$OUT/s2/game.log" 2>&1 || true
echo "== session 2"
grep -E "mod '(b2|local.test.b2)' (info: (PASS|FAIL)|error)" "$OUT/s2/game.log" | sed -E "s/^fe10: mod '[^']*' info: //"
echo "== savegame.py"
python3 -I "$ROOT/tools/formats/savegame.py" "$SAVE" --fe10data "$DISC/FE10Data.cms" --json "$OUT/save.json" > /dev/null
python3 -I "$ROOT/tools/port/script_checks/b2/compare.py" "$OUT/save.json" "$OUT/s1/game.log" "$OUT/s2/game.log"
