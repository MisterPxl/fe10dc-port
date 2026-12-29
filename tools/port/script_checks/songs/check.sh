#!/bin/bash
# Does somebody with SID_GALLDRER let others act again, as docs/formats/campaign.md says ("Songs")? A character has the skill, and a class.
# usage: tools/port/script_checks/songs/check.sh OUT_DIR
# make.py builds the campaign. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/songs
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || true
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
printf '[mods]\nwatch = on\n[battle]\nanims = map\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/game.log" 2>&1 || echo "FAIL the game: exit code $?"
step() { tr -d '\r' < "$OUT/game.log" | awk -v m="$1" '/fe10-bot: MARK / { on = $3 == m } on'; }
menu() { step "$1" | sed -nE 's/.*bot: menu (.*Wait.*)/\1/p' | head -1; }
has() { menu "$1" | tr '|' '\n' | grep -cx "$2" || true; }   # 1: the menu has the entry; 0: not
unit() { step "$1" | sed -nE "s/.*mod 'watch' info: UNIT ($2 .*)/\1/p" | paste -sd, -; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "no Galdr while nobody beside has acted" "$(has early Galdr) $(has early Wait)" "0 1"
check "a unit that waited has no menu" "$(menu done)" ""
check "Galdr is there once it has" "$(has sings Galdr)" 1
check "the song gives experience" "$(unit sings bard)" "bard 0,0 exp=10 turn=1"
check "the other walks again in the same turn" "$(unit again one)" "one 2,0 exp=0 turn=1"
check "and can attack" "$(has again Attack)" 1
check "the singer has acted" "$(menu spent)" ""
check "nobody without the skill has Galdr" "$(has plain Galdr) $(has plain Wait)" "0 1"
check "a class can have the skill" "$(has class-sings Galdr)" 1
check "with the same effect" "$(unit class-again three)" "three 6,4 exp=0 turn=2"
check "the bard sings again in the next turn" "$(unit second-again two)" "two 0,2 exp=0 turn=2"
