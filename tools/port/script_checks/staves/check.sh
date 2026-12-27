#!/bin/bash
# Does a campaign's copy of a staff heal as much as the staff of the disc?
# usage: tools/port/script_checks/staves/check.sh OUT_DIR
# make.py builds a map of lanes, one for each staff. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/staves
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
printf '[mods]\nwatch = on\n[battle]\nanims = map\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=30000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/bot.log" 2>&1 || echo "FAIL exit code $?"
said() { tr -d '\r' < "$OUT/bot.log" | sed -nE "s/.*mod 'watch' info: $1 ([0-9-]+).*/\1/p" | head -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
heals() { check "a copy of $1 heals $2 and the magic of its user" "$(said "HEAL $4")" "$(($2 + $(said "MAG $3")))"; }
heals IID_LIVE 10 PID_healer0 PID_patient0
heals IID_RELIVE 20 PID_healer1 PID_patient1
check "a copy of IID_RECOVER heals all that is missing, 1 of 60 HP before" "$(said "HEAL PID_patient2")" 59
