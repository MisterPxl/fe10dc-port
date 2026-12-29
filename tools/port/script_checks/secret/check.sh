#!/bin/bash
# Do the secret shops of a chapter work as docs/formats/campaign.md says ("Shops")? A unit with the item that they ask for, one without,
# a shop that asks for nothing, and a thief who takes the item from an enemy.
# usage: tools/port/script_checks/secret/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/secret
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || true
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/game.log" 2>&1 || echo "FAIL the game: exit code $?"
step() { tr -d '\r' < "$OUT/game.log" | awk -v m="$1" '/fe10-bot: MARK / { on = $3 == m } on'; }
menu() { step $1 | sed -nE 's/.*bot: menu (.*Wait.*)/\1/p' | head -1; }
bag() { step $1 | sed -nE "s/.*mod 'watch' info: BAG PID_(.*) turn=.*/\1/p" | paste -sd, -; }
gold() { step $1 | sed -nE 's/.*campaign: shop (.*)/\1/p' | paste -sd, -; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "whoever carries the item can visit" "$(menu member)" "Visit|Items|Wait"
check "the shop sells a weapon" "$(gold member) $(bag member)" "open, 3000 G,closed, 2540 G member 3 blade"
check "without the item there is no Visit" "$(menu guest)" "Items|Wait"
check "a shop that asks for nothing is open to all" "$(menu anybody)" "Visit|Items|Wait"
check "it sells other things on the same page" "$(gold anybody) $(bag anybody)" "open, 2540 G,closed, 2240 G member 4 salve"
check "a thief takes the item from an enemy" "$(bag steals)" "robber 2 pass"
check "and can visit from then on" "$(menu thief)" "Visit|Items|Wait"
