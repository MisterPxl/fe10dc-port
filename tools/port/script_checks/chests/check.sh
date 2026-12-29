#!/bin/bash
# Do the chests of a chapter work as docs/formats/campaign.md says ("Places")? Four units, each with a chest two tiles away.
# usage: tools/port/script_checks/chests/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/chests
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
mkdir -p "$profile/mods"; cp -R "$CHECKS/places/watch" "$profile/mods/"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/game.log" 2>&1 || echo "FAIL the game: exit code $?"
echo "-- in the game"
step() { tr -d '\r' < "$OUT/game.log" | awk -v m="$1" '/fe10-bot: MARK / { on = $3 == m } on'; }
menu() { step $1 | sed -nE 's/.*bot: menu (.*Wait.*)/\1/p' | head -1; }
has() { menu $1 | tr '|' '\n' | grep -cx Chest || true; }   # 1: the menu has the entry; 0: not
bag() { step $1 | sed -nE "s/.*mod 'watch' info: BAG PID_$2 (.*)/\1/p" | tail -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
check "a menu was read for every step" "$(for s in key-opens thief-opens wrong-key no-key thief-again; do menu $s; done | wc -l | tr -d ' ')" 5
check "a unit with a key can open" "$(has key-opens)" 1
check "a copy of Heather can open without one" "$(has thief-opens)" 1
check "a door key does not open a chest" "$(has wrong-key)" 0
check "a unit without a key cannot open" "$(has no-key)" 0
check "the key is spent and the unit gets the item" "$(bag key-opens key)" "1 salve turn=1"
check "the thief gets the item" "$(bag thief-opens thief)" "1 salve turn=1"
check "a chest opens once" "$(has thief-again)" 0
