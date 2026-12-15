#!/bin/zsh
# Script writes across rewind and Battle Save (docs/port/ROADMAP.md, M3.2).
# usage: tools/port/script_checks/rewind_save.sh OUT_DIR
#   Session 1: New Game, scripted input to the prologue map, then FE10_BOT: marker A (the check
#   mod writes units and data), Edward attacks, two rewinds, marker B (units only), Battle Save.
#   Session 2: the NAND of session 1 as template, Resume Chapter, observe.
# Needs build/ci-gfx/fe10_host and the disc extract in orig/RFEE01/files. Rev 0 timing.
# Prints the bot markers and the check mod's lines of both sessions.
set -e
ROOT=${0:A:h:h:h:h}
OUT=${1:?OUT_DIR}
rm -rf "$OUT"; mkdir -p "$OUT/s1/user" "$OUT/s1/mods" "$OUT/s2/user" "$OUT/s2/mods"
for s in s1 s2; do cp -R "$ROOT/tools/port/script_checks/rewind_save" "$OUT/$s/mods/"; done
printf '[mods]\nrewind_save = on\n[mod-config]\nrewind_save.mode = 0\n[rewind]\nenabled = on\nper_chapter = 0\n' > "$OUT/s1/user/settings.ini"
printf '[mods]\nrewind_save = on\n[mod-config]\nrewind_save.mode = 1\n' > "$OUT/s2/user/settings.ini"
# New Game, then 2 every 70 frames through the prologue and its tutorial maps (run.sh)
P="3350:0x10:5,3850:0x100:5,4200:0x100:5,4600:0x100:5,5000:0x100:5,5400:0x100:5"
for ((f=5900; f<29080; f+=70)); do P="$P,$f:0x100:5"; done
cat > "$OUT/s1/bot.txt" <<'BOT'
wait 29100
pick Wait
settle 200
blinkpin 1
settle 200
log MARK start
dump
rewindinfo
rngset 4660 22136 39612
wait 30
settle 200
log MARK after-write-A
rewindinfo
act 6 1 1
settle 300
log MARK after-attack
dump
rewindinfo
rewind 1
settle 200
log MARK after-rewind-1
rewindinfo
rewind 1
settle 200
log MARK after-rewind-2
rewindinfo
rewind 1
settle 200
log MARK after-rewind-3
rewindinfo
rngset 4369 8738 13107
wait 30
settle 200
log MARK after-write-B
rewindinfo
pick 0x800 Battle Save
wait 200
press 0x8 4 60
shot
press 0x100 4 300
shot
press 0x8 4 60
shot
press 0x100 4 300
shot
press 0x8 4 60
press 0x100 4 300
shot
log MARK saved
wait 300
quit
BOT
cd "$ROOT"
FE10_USER_DIR="$OUT/s1/user" FE10_NAND_DIR="$OUT/s1/nand" FE10_MODS_DIR="$OUT/s1/mods" FE10_FAST=1 FE10_OFFSCREEN=1 \
FE10_AUTOPRESS="$P" FE10_BOT="$OUT/s1/bot.txt" FE10_SHOT_DIR="$OUT/s1" FE10_QUIT_FRAME=${S1_END:-45000} \
  build/ci-gfx/fe10_host --fe10-game-session "$ROOT/orig/RFEE01/files" > "$OUT/s1/game.log" 2>&1 || true
echo "== session 1"
grep -E "MARK|fe10-bot: (rewind|dump|unit)|^ *[0-9]+ side|mod 'rewind_save' (info|error)|snapshot|fe10-rewind" "$OUT/s1/game.log" | sed "s/^fe10: mod 'rewind_save' info: //" | head -200
[[ -n "$S1_ONLY" ]] && exit 0
# Session 2: resume the battle save of session 1
mkdir -p "$OUT/tmpl"; cp "$(find "$OUT/s1/nand" -name FE10_US.dat | head -1)" "$OUT/tmpl/"
B=$(find "$OUT/s1/nand" -name banner.bin | head -1); [[ -n "$B" ]] && cp "$B" "$OUT/tmpl/"
P2="830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
FE10_USER_DIR="$OUT/s2/user" FE10_NAND_DIR="$OUT/s2/nand" FE10_NAND_TEMPLATE="$OUT/tmpl" FE10_MODS_DIR="$OUT/s2/mods" \
FE10_FAST=1 FE10_OFFSCREEN=1 FE10_AUTOPRESS="$P2" FE10_SHOT_DIR="$OUT/s2" FE10_SHOT=2700 FE10_QUIT_FRAME=${S2_END:-3600} \
  build/ci-gfx/fe10_host --fe10-game-session "$ROOT/orig/RFEE01/files" > "$OUT/s2/game.log" 2>&1 || true
echo "== session 2"
grep -E "mod 'rewind_save' (info|error)" "$OUT/s2/game.log" | sed "s/^fe10: mod 'rewind_save' info: //" | head -60
