#!/bin/bash
# In-game check of the format writers (tools/formats): make.py builds a mod of rebuilt files from
# the disc extract, the game plays them.
# usage: tools/port/script_checks/formats/check.sh OUT_DIR
#   play  the prologue map: dispos, FE10Data.cms, message file, pack; a picture of the file menu
#   tone  the title screen plays the replaced music stream (FE10_SND_TEST) into a WAV file
# About two minutes, the sessions in parallel. Prints PASS/FAIL lines.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/formats
rm -rf "$OUT"; mkdir -p "$OUT"/play/{user,mods/writers} "$OUT/tone/user"
py "$HERE/make.py" "$DISC" "$OUT/play/mods/writers"
cp -R "$HERE/watch" "$OUT/play/mods/"
printf '[mods]\nwriters = on\nwatch = on\n' | tee "$OUT/play/user/settings.ini" > "$OUT/tone/user/settings.ini"
cat > "$OUT/bot.txt" <<'BOT'
wait 5830
untilmenu 0x100 70 4 Wait
wait 60
press 0x200 4 60
press 0x200 4 60
settle 300
rngset 24158 24158 1
wait 60
log MARK end
quit
BOT
cd "$ROOT"
FE10_USER_DIR="$OUT/play/user" FE10_NAND_DIR="$OUT/play/nand" FE10_MODS_DIR="$OUT/play/mods" FE10_FAST=1 FE10_OFFSCREEN=1 \
FE10_SHOT=4600 FE10_SHOT_DIR="$OUT/play" FE10_AUTOPRESS="$NEWGAME" FE10_BOT="$OUT/bot.txt" FE10_QUIT_FRAME=60000 \
  "$HOST" --fe10-game-session "$DISC" > "$OUT/play/game.log" 2>&1 &
FE10_USER_DIR="$OUT/tone/user" FE10_NAND_DIR="$OUT/tone/nand" FE10_MODS_DIR="$OUT/play/mods" FE10_OFFSCREEN=1 \
FE10_SND_OUT=null FE10_SND_WAV="$OUT/tone/out.wav" FE10_SND_TEST=BGM_MAP01 FE10_CLOSE_FRAME=900 FE10_QUIT_FRAME=1500 \
  "$HOST" --fe10-game-session "$DISC" > "$OUT/tone/game.log" 2>&1 &
wait
grep -E "mod 'watch' (info: (PASS|FAIL)|error)|script mod 'watch' failed" "$OUT/play/game.log" | sed -E "s/^fe10: mod '[^']*' info: //"
grep -q "MARK end" "$OUT/play/game.log" || echo "FAIL the bot reached the end"
py "$HERE/check.py" "$OUT"
