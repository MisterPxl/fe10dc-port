#!/bin/bash
# Do the `places` of a chapter work as docs/formats/campaign.md says ("Places")? Units with a visit or a shop two tiles away.
# usage: tools/port/script_checks/places/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/places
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
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/game.log" 2>&1 || echo "FAIL the game: exit code $?"
echo "-- in the game"
step() { tr -d '\r' < "$OUT/game.log" | awk -v m="$1" '/fe10-bot: MARK / { on = $3 == m } on'; }
menu() { step $1 | sed -nE 's/.*bot: menu (.*Wait.*)/\1/p' | head -1; }
has() { menu $1 | tr '|' '\n' | grep -cx Visit || true; }   # 1: the menu has the entry; 0: not
bag() { step $1 | sed -nE "s/.*mod 'watch' info: BAG PID_$2 (.*)/\1/p" | paste -sd, -; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
check "a menu was read for every step" "$(for s in one-visits full-visits later-waits one-again later-visits; do menu $s; done | wc -l | tr -d ' ')" 5
check "the menu has Visit on the tile" "$(has one-visits) $(has full-visits) $(has later-waits)" "1 1 1"
check "the unit gets the item" "$(bag one-visits one)" "2 salve turn=1"
check "a visit happens once" "$(has one-again)" 0
check "Wait on the tile leaves the visit for later" "$(has later-visits)" 1
check "a visit without an item gives nothing" "$(bag later-visits later)" ""
check "a visit gives gold, or an item and gold" "$(bag both-visits both) $(step buyer-opens | sed -nE 's/.*campaign: shop open, (.*)/\1/p')" "1 salve turn=2 47000 G"
