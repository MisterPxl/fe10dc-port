#!/bin/zsh
# In-game checks of the script services (docs/port/ROADMAP.md, M3.2 "In-game checks").
# usage: tools/port/script_checks/run.sh OUT_DIR MODE [END_FRAME]
#   OUT_DIR    scratch directory outside the repository (profile, NAND, mods, game.log)
#   MODE       0: observe only; 1: also data.set (+5 might), forced rates, level-up gains of 2,
#              player strike damage 3, battle EXP 50 (from the second prologue entry on)
#   END_FRAME  frame of the simulated window close (default 31450: after the enemy phase of turn 1,
#              before the prologue's tutorial map loads at about 31540). The checks print from
#              host.on_shutdown, which runs only when quitClean parks the game thread (SERVICES.md,
#              "Threading and shutdown"); under FE10_FAST it often does not, always during that
#              load and in about 1 of 8 runs at 31450 (2026-12-18). A run that prints nothing is
#              rerun once.
# Needs build/ci-gfx/fe10_host and the disc extract in orig/RFEE01/files. Rev 0 timing.
# Prints the PASS/FAIL lines of the check mod. FE10_SHOT=frames,... adds screenshots to OUT_DIR.
set -e
ROOT=${0:A:h:h:h:h}
OUT=${1:?OUT_DIR}; MODE=${2:?MODE}; END=${3:-31450}
rm -rf "$OUT"; mkdir -p "$OUT/user" "$OUT/mods"
cp -R "$ROOT/tools/port/script_checks/accept" "$OUT/mods/"
printf '[mods]\naccept = on\n[mod-config]\naccept.mode = %s\n' "$MODE" > "$OUT/user/settings.ini"
# Remote held sideways: 0x100 = 2 (confirm), 0x800 = A (map menu), 0x1 = raw LEFT (screen down),
# 0x2 = raw RIGHT (screen up), 0x10 = PLUS. New Game, then 2 every 70 frames through the
# prologue and its tutorial maps; at 29150 Micaiah's action menu: Wait; map menu > End
# (wraps to the last entry); 2 every 70 frames through the enemy phase.
P="3350:0x10:5,3850:0x100:5,4200:0x100:5,4600:0x100:5,5000:0x100:5,5400:0x100:5"
for ((f=5900; f<29080; f+=70)); do P="$P,$f:0x100:5"; done
P="$P,29150:0x1:5,29200:0x100:5,29400:0x800:5,29500:0x2:5,29600:0x100:5,29800:0x100:5"
for ((f=30000; f<END; f+=70)); do P="$P,$f:0x100:5"; done
cd "$ROOT"
FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/nand" FE10_MODS_DIR="$OUT/mods" FE10_FAST=1 FE10_OFFSCREEN=1 \
FE10_AUTOPRESS="$P" FE10_SHOT_DIR="$OUT" FE10_CLOSE_FRAME=$END FE10_QUIT_FRAME=$((END + 600)) \
  build/ci-gfx/fe10_host --fe10-game-session "$ROOT/orig/RFEE01/files" > "$OUT/game.log" 2>&1 || true
grep -E "mod 'accept' (info: (PASS|FAIL)|error)" "$OUT/game.log" | sed "s/^fe10: mod 'accept' info: //"
