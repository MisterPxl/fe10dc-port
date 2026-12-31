#!/bin/bash
# Do the items that raise a number for a turn work as docs/formats/campaign.md says ("Effects")? Fights with and without, in the phase of the player,
# in that of the enemies, and in the next turn.
# usage: tools/port/script_checks/rings/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/rings
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || true
content=$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")
play() {  # strength or rates: the script of the bot
  local home=$OUT/$1
  mkdir -p "$home/user/nand" "$home/user/campaigns/river-post/saves/$content-1/mods"
  cp -R "$HERE/watch" "$home/user/campaigns/river-post/saves/$content-1/mods/"
  printf '[mods]\nwatch = on\n' > "$home/user/settings.ini"
  env FE10_USER_DIR="$home/user" FE10_NAND_DIR="$home/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$home" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=30000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$home/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play strength & play rates & wait
log() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*mod 'watch' info: (.*)/\1/p"; }
blow() { log $1 | sed -nE "s/^STRIKE $2 $3 hit ([0-9]+)/\1/p" | head -1; }  # RUN "T1 P0" WHO: the damage
rate() { log $1 | sed -nE "s/^RATES $2 .*$3 hit ([0-9]+) crit ([0-9]+).*/\\$4/p" | tail -1; }  # and 1 for the hit rate, 2 for the critical one
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
bare=$(blow strength "T1 P0" one4)
check "attack: 10 more damage, for the player and in the phase of the enemies" "$(blow strength "T1 P0" one0) $(blow strength "T1 P1" one0)" "$((bare + 10)) $((bare + 10))"
check "defense: 10 less, there too" "$(blow strength "T1 P0" foe1) $(blow strength "T1 P1" foe1)" "$((bare - 10)) $((bare - 10))"
check "nothing else changes" "$(blow strength "T1 P0" foe0) $(blow strength "T1 P0" one1) $(blow rates "T1 P0" one3)" "$bare $bare $bare"
check "critical rate: 10 more" "$(rate rates "T1 P0" one2 2) $(rate rates "T1 P1" one2 2)" "10 10"
check "avoid: 10 less for the hit rate of the enemy" "$(rate rates "T1 P0" foe3 1) $(rate rates "T1 P1" foe3 1)" "$(($(rate rates "T1 P0" foe4 1) - 10)) $(($(rate rates "T1 P1" foe4 1) - 10))"
check "all is as before in the next turn" "$(blow strength "T2 P0" one0) $(blow strength "T2 P0" foe1) $(rate rates "T2 P0" one2 2) $(rate rates "T2 P0" foe3 1)" "$bare $bare 0 $(rate rates "T1 P0" foe4 1)"
check "a priest who does not sing cannot use it" "$(tr -d '\r' < "$OUT/rates/game.log" | awk '/MARK priest/ { on = 1 } on' | sed -nE 's/.*bot: menu (.*)/\1/p' | head -1)" "Items|Trade|Wait"
