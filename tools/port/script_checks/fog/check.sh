#!/bin/bash
# Does the fog of war of a chapter work as docs/formats/campaign.md says ("Fog of war")? From the start of one chapter, from turn 2 of the next.
# usage: tools/port/script_checks/fog/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/fog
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
play() {  # lights or turns: the script of the bot
  local home=$OUT/$1
  mkdir -p "$home/user/nand" "$home/user/campaigns/river-post/saves/$content-1/mods"
  cp -R "$HERE/watch" "$home/user/campaigns/river-post/saves/$content-1/mods/"
  printf '[mods]\nwatch = on\n' > "$home/user/settings.ini"
  env FE10_USER_DIR="$home/user" FE10_NAND_DIR="$home/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$home" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=30000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$home/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play lights & play turns & wait
sees() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*mod 'watch' info: $2 (fog .*)/\1/p" | { if [[ ${3:-head} == cat ]]; then cat; else "${3:-head}" -1; fi; }; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "from the start: each class sees as far as it says, and 2 more with the staff Torch in hand" "$(sees lights 'C1 T1')" "fog 1: far -, healer 5, mole 0, near +, nell 3, scout 8"
check "a torch shows more" "$(sees lights 'C1 T1' cat | sed -n 2p)" "fog 1: far +, healer 5, mole 0, near +, nell 7, scout 8"
check "the staff Torch too, once used" "$(sees lights 'C1 T1' tail)" "fog 1: far +, healer 9, mole 0, near +, nell 7, scout 8"
check "the next chapter starts without fog" "$(sees turns 'C2 T1')" "fog 3: far +, healer 25, mole 25, near +, nell 25, scout 25"
check "and gets it at turn 2" "$(sees turns 'C2 T2')" "fog 1: far -, healer 5, mole 0, near +, nell 3, scout 8"
