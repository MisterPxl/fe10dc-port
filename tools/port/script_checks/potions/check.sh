#!/bin/bash
# Do units that the game plays use a campaign's copies of the healing items as those of the disc? One turn in which the player does nothing.
# usage: tools/port/script_checks/potions/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/potions
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=30000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/bot.log" 2>&1 || echo "FAIL exit code $?"
lane() { tr -d '\r' < "$OUT/bot.log" | sed -nE "s/.*mod 'watch' info: TURN2 $1 (.*)/\1/p" | head -1 | tr '[:upper:]' '[:lower:]'; }
check() {   # NAME CASE: the unit with copies does as the one with the items of the disc
  local disc copy; disc=$(lane $((2*$2))); copy=$(lane $((2*$2 + 1)))
  if [[ -n $disc && $copy == "$disc" ]]; then echo "PASS $1 ($copy)"; else echo "FAIL $1: ${copy:-nothing}, not ${disc:-nothing}"; fi
}
check "a Herb" 0
check "Herb, Concoction or Elixir" 1
check "the same in the other order" 2
check "Vulnerary or Elixir" 3
check "the same in the other order" 4
check "an ally" 5
check "idle: none of them, neither" 6
[[ $(lane 13) == "hp=0 "* ]] && echo "PASS idle uses nothing" || echo "FAIL idle: $(lane 13)"
