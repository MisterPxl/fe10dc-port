#!/bin/bash
# Is a campaign's copy of a record the same for the game as that of the disc? Every item, class and character that can be copied is, and the
# records are compared once the game has prepared them. Then two healers in the dark hold a Torch, the disc's and a copy.
# What the game looks up by ID: docs/formats/items_by_id.md, people_by_id.md. usage: tools/port/script_checks/copies/check.sh OUT_DIR
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/copies
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$DISC" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=30000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/bot.log" 2>&1 || echo "FAIL exit code $?"
said() { tr -d '\r' < "$OUT/bot.log" | sed -nE "s/.*mod 'watch' info: $1/\1/p"; }
check() { if [[ $2 == 1 ]]; then echo "PASS $1 ($3)"; else echo "FAIL $1: ${3:-nothing}"; fi; }
said '(DIFFERS .*)'
for kind in item job person; do
  copies=$(said "(COPIES $kind .*)"); check "a copy of every $kind has the same record" "$([[ $copies =~ ^COPIES\ $kind\ [1-9][0-9]*\ different=0$ ]] && echo 1)" "$copies"
done
sees=$(said '(SEES disc=.*)'); a=$(sed -nE 's/.*disc=([0-9]+).*/\1/p' <<< "$sees"); b=$(sed -nE 's/.*copy=([0-9]+).*/\1/p' <<< "$sees")
without=$(said 'SEES without=([0-9]+).*')
check "a Torch in hand shows as much of the dark" "$([[ -n $a && $a == "$b" && $a -gt $without ]] && echo 1)" "$sees, without $without"
