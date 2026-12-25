#!/bin/bash
# In-game check of one lot's check mod (docs/port/DOMAIN_SERVICES_PLAN.md, "In-game check").
# usage: tools/port/script_checks/run_lot.sh MOD_DIR OUT_DIR MODE [END_FRAME]
#   MOD_DIR    check mod directory (mod.json, res/main.luau), e.g. tools/port/script_checks/a1
#   OUT_DIR    scratch directory outside the repository (profile, NAND, mods, game.log)
#   MODE       0: observe only; 1: with changes. Given to the mod as setting `<dir name>.mode`,
#              so mod.json declares an int setting "mode" (0..1), as accept/mod.json does.
#   END_FRAME  frame of the simulated window close (default 32000, with a bot.txt 34000)
# Input: the scripted prologue input of run.sh (New Game, the tutorial maps, Micaiah waits,
# End, the enemy phase). If MOD_DIR/bot.txt exists, only its New Game part is, and the file is
# FE10_BOT (bot.cpp): it plays the rest itself (lib.sh shows how); FE10_SHOT=frames,... adds screenshots to OUT_DIR.
# Needs fe10_host (lib.sh) (or FE10_HOST=<path>) and the disc extract in
# orig/RFEE01/files (or FE10_DISC=<path>). Rev 0 timing.
# Prints the PASS/FAIL lines of the check mod, and its errors.
set -e
. "$(dirname "$0")/lib.sh"
MOD=${1:?MOD_DIR}; OUT=$(abspath "${2:?OUT_DIR}"); MODE=${3:?MODE}; END=${4:-32000}
MOD=$(abspath "$MOD"); NAME=$(basename "$MOD")
[[ -n "$4" || ! -f "$MOD/bot.txt" ]] || END=34000
[[ -f "$MOD/mod.json" ]] || { echo "no mod.json in $MOD" >&2; exit 2; }
rm -rf "$OUT"; mkdir -p "$OUT/user" "$OUT/mods"
cp -R "$MOD" "$OUT/mods/$NAME"
rm -f "$OUT/mods/$NAME/bot.txt"
printf '[mods]\n%s = on\n[mod-config]\n%s.mode = %s\n' "$NAME" "$NAME" "$MODE" > "$OUT/user/settings.ini"
# The input of run.sh: New Game, then 2 every 70 frames through the prologue and its tutorial
# maps; at 29150 Micaiah's action menu: Wait; map menu > End; 2 every 70 frames.
P=$PROLOGUE
BOT=()
if [[ -f "$MOD/bot.txt" ]]; then
  P=$NEWGAME; cp "$MOD/bot.txt" "$OUT/bot.txt"; BOT=(FE10_BOT="$OUT/bot.txt")
else
  P="$P,29150:0x1:5,29200:0x100:5,29400:0x800:5,29500:0x2:5,29600:0x100:5,29800:0x100:5"
  for ((f=30000; f<END; f+=70)); do P="$P,$f:0x100:5"; done
fi
cd "$ROOT"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/nand" FE10_MODS_DIR="$OUT/mods" FE10_FAST=1 FE10_OFFSCREEN=1 \
  FE10_AUTOPRESS="$P" FE10_SHOT_DIR="$OUT" FE10_CLOSE_FRAME=$END FE10_QUIT_FRAME=$((END + 600)) "${BOT[@]}" \
  "$HOST" --fe10-game-session "$DISC" > "$OUT/game.log" 2>&1 || true
ID=$(sed -n 's/.*"id": *"\([^"]*\)".*/\1/p' "$MOD/mod.json" | head -1)
grep -E "mod '($NAME|$ID)' (info: (PASS|FAIL)|error)|script mod '($NAME|$ID)' failed" "$OUT/game.log" | sed -E "s/^fe10: mod '[^']*' info: //"
