#!/bin/bash
# Do the rules of sdk/campaigns/rules/gba.luau hold in a campaign (docs/port/GBA_RULES.md)?
# usage: tools/port/script_checks/gba/check.sh OUT_DIR
# Two packages of one chapter, with the rules and without, played at the same time: two fights, a kill, a level-up.
# Expected numbers come from expected.py, which does not read the module. Prints PASS/FAIL lines.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/gba
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_pack.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
play() {   # NAME [plain]
  local out=$OUT/$1
  mkdir -p "$out/user/nand"
  py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$ROOT/sdk/campaigns/rules/gba.luau" "$HERE/main.luau" "$out/source" $2
  "$TOOLS/fe10_campaign_pack$EXE" "$out/source" "$DISC" "$out/package" > "$out/pack.log"
  env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
    FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$out/package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play rules & play plain plain & wait
py "$HERE/expected.py" "$OUT/rules/game.log" "$OUT/plain/game.log"
