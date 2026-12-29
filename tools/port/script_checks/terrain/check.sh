#!/bin/bash
# Do the bonuses of a project's terrain work in the game (docs/formats/campaign.md, "Terrain")?
# usage: tools/port/script_checks/terrain/check.sh OUT_DIR
# Four packages of one chapter played at the same time (make.py): with bonuses, without them, against magic
# and with a defender that flies. Prints PASS/FAIL lines. Look at the pictures too (OUT_DIR/own/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/terrain
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_pack.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
play() {   # VARIANT
  local out=$OUT/$1
  mkdir -p "$out/user/nand"
  py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$HERE/main.luau" "$out/source" "$1"
  "$TOOLS/fe10_campaign_pack$EXE" "$out/source" "$DISC" "$out/package" > "$out/pack.log"
  "$TOOLS/fe10_campaign_build$EXE" "$out/source" "$DISC" "$out/built" > "$out/build.log"
  py "$CHECKS/campaign/verify.py" "$out/source" "$DISC" "$out/built/files" > "$out/verify.txt" || true
  env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
    FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$out/package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
for v in own plain magic fly; do play $v & done; wait
for v in own plain magic fly; do echo "-- $v"; grep -E 'FAIL|terrain' "$OUT/$v/verify.txt" || true; done
said() { sed -nE "s/.* info: $2 (.*)/\1/p" "$OUT/$1/game.log" | tr -d '\r' | tr '\n' '|'; }   # VARIANT KIND
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
first() { said "$1" FORECAST | cut -d'|' -f1; }
echo "-- in the game"
# The variants of the disc that carry the wood and the fort, or the presets themselves.
check "the tiles" "$(said own TILES)$(said plain TILES)" "5 6|64 21|"
# Nell: defense 5, avoid 2 x 10 + 7. The sentry: defense 3, resistance 1, avoid 2 x 8 + 5. Bushes give 10 and 1.
check "the presets" "$(first plain)" "attack 12-13 defense 5-4 avoid 27-31"
check "fort: avoid 25, defense 2. Wood: avoid 20, defense 1" "$(first own)" "attack 12-13 defense 7-4 avoid 52-41"
check "wood against magic: resistance 3" "$(first magic | sed 's/ avoid.*//')" "attack 11-14 defense 7-4"
check "nothing for a unit that flies" "$(first fly)" "attack 12-13 defense 7-3 avoid 52-21"
# 13 - 5 or 13 - 7 of 30, then 20 % of 30 back at the start of the turn, one by one on screen.
check "a hit without the fort" "$(said plain HP)" "22|14|"
check "healing" "$(said own HP)" "24|25|26|27|28|29|30|24|"
