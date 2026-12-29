#!/bin/bash
# Do visits bring units as docs/formats/campaign.md says ("Places")? Two chapters: who comes with the visit, who comes by itself because nobody
# made it, who joins at the end, and what the next chapter does with those who never joined.
# usage: tools/port/script_checks/recruits/check.sh OUT_DIR
# make.py builds the campaign. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/recruits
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
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
  FE10_BOT="$HERE/first.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
  "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/game.log" 2>&1 || echo "FAIL the game: exit code $?"
log() { tr -d '\r' < "$OUT/game.log"; }
said() { log | sed -nE "s/.*mod 'watch' info: $1/\1/p"; }
menu() { log | awk -v m="$1" '/fe10-bot: MARK / { on = $3 == m } on' | sed -nE 's/.*bot: menu (.*Wait.*)/\1/p' | head -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
turns() { said "($1 .*)" | "$2" -1; }
visits() { menu "$1" | tr '|' '\n' | grep -cx Visit || true; }
check "nobody whom a visit brings is there at the start" "$(turns 'C1 T1' head)" "C1 T1 nell 0,0; pia 0,6; rory 0,2"
check "Ivo comes with the visit, beside his taken tile; Dana walks away from hers" "$(turns 'C1 T1' tail)" \
  "C1 T1 dana 6,6; ivo 2,0 lamp; nell 3,0; pia 2,6; rory 2,2"
check "turn 2: Wren comes without the visit, and Dana does not come again" "$(turns 'C1 T2' head)" \
  "C1 T2 dana 6,6; ivo 2,0 lamp; nell 3,0; pia 2,6; rory 2,2; wren 0,4"
check "the visit to Wren was open in turn 1 and is over then" "$(visits wren) $(visits closed)" "1 0"
check "chapter 1 is won" "$(said '(END C0101 .*)')" "END C0101 cleared=true turn=2"
check "chapter 2: Olin and Abel joined at the end; Mara never did, and her place is free" "$(turns 'C2 T1' tail)" "C2 T1 abel 6,0; nell 0,4; olin 4,4; pia 0,0; rory 2,4"
check "nor did Tess, whose place is free at its turn" "$(turns 'C2 T2' tail)" "C2 T2 abel 6,0; ivo 6,4 lamp; nell 0,4; olin 4,4; pia 0,0; rory 2,4"
check "each says its lines once, after the visit or as it comes by itself; Olin and Abel, who only join at the end, none" "$(said '(SAID .*)' | paste -sd, -)" \
  "SAID T1 Take me,SAID T1 I am Ivo.,SAID T1 Take me,SAID T1 I am Dana.,SAID T2 I am Wren.,SAID T2 ?"
