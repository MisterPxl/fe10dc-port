#!/bin/bash
# Do units of other sides join the army in a talk as docs/formats/campaign.md says ("Moments")? Two chapters: an enemy, an ally and one who
# arrives later join, one dies before the talk, one is never talked to, and the last enemy of a rout joins.
# A third one: a talk that brings several units.
# usage: tools/port/script_checks/turncoats/check.sh OUT_DIR
# make.py builds the campaign. Prints PASS/FAIL lines. Pictures in OUT_DIR/{story,both}/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/turncoats
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
play() { # GAME BOT [ARGUMENT OF make.py]
  local at=$OUT/$1 bot=$2 profile; shift 2
  mkdir -p "$at/user/nand"
  py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$at/source" "$@"
  "$TOOLS/fe10_campaign_pack$EXE" "$at/source" "$DISC" "$at/package" > "$at/pack.log"
  "$TOOLS/fe10_campaign_build$EXE" "$at/source" "$DISC" "$at/built" > "$at/build.log"
  py "$CHECKS/campaign/verify.py" "$at/source" "$DISC" "$at/built/files" || true
  profile=$at/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$at/pack.log")-1
  printf '[mods]\nwatch = on\n' > "$at/user/settings.ini"
  mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
  env FE10_USER_DIR="$at/user" FE10_NAND_DIR="$at/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$at" \
    FE10_BOT="$HERE/$bot" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$at/package" "$DISC" > "$at/game.log" 2>&1 || echo "FAIL the game $bot: exit code $?"
}
play story first.txt & story=$!
play both both.txt both & both=$!
wait $story || echo "FAIL the game of two chapters was not made"
wait $both || echo "FAIL the game of a talk that brings several was not made"
GAME=story
log() { tr -d '\r' < "$OUT/$GAME/game.log"; }
said() { log | sed -nE "s/.*mod 'watch' info: $1/\1/p"; }
menu() { log | awk -v m="$1" '/fe10-bot: MARK / { on = $3 == m } on' | sed -nE 's/.*bot: menu (.*Wait.*)/\1/p' | head -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
turns() { said "($1 .*)" | sed -n "$2p"; }
check "at the start four are the player's" "$(turns 'C1 T1' 1)" "C1 T1 nell 0,0; olin 0,4 knife; pia 0,6; rory 0,2 | dana ivo mara tess vera"
check "Ivo, an enemy, joins after the talk with his items" "$(turns 'C1 T1' 3)" \
  "C1 T1 ivo 3,0 knife lamp; nell 2,0; olin 0,4 knife; pia 0,6; rory 0,2 | dana mara tess vera"
check "Nell may still act after the talk" "$(log | sed '/MARK after/q' | sed -nE 's/.*bot: menu (.*)/\1/p' | tail -1)" "Shove|Trade|Wait"
check "Rory, who could have won him over too, has no talk left" "$(menu rory)" "Trade|Wait"
check "Ivo acts in the same turn" "$(turns 'C1 T1' 5)" "C1 T1 ivo 5,0 knife lamp; nell 2,0; olin 0,4 knife; pia 0,6; rory 3,1 | dana mara tess vera"
check "Dana, an ally, joins; Tess dies before anybody talks to her" "$(turns 'C1 T1' '$')" \
  "C1 T1 dana 4,6 lamp; ivo 5,0 knife lamp; nell 2,0; olin 2,4 knife; pia 3,6; rory 3,1 | mara vera"
check "turn 2: Wren arrives as an enemy" "$(turns 'C1 T2' 1)" \
  "C1 T2 dana 4,6 lamp; ivo 5,0 knife lamp; nell 2,0; olin 2,4 knife; pia 3,6; rory 3,1 | mara vera wren"
check "and joins" "$(turns 'C1 T2' 3)" "C1 T2 dana 4,6 lamp; ivo 5,0 knife lamp; nell 2,0; olin 2,4 knife; pia 4,5; rory 3,1; wren 5,5 knife | mara vera"
check "chapter 2: who joined is there with their items; the places of Mara and Tess are free" "$(turns 'C2 T1' 1)" \
  "C2 T1 dana 4,4 lamp; ivo 2,4 knife lamp; nell 0,4; pia 2,6; rory 0,6; wren 6,4 knife | greta"
check "the rout is won as the last enemy joins" "$(said '(END C0102 .*)')" "END C0102 cleared=true turn=1"
check "each says its lines once; Ivo starts a talk once he has joined; the flags of the talks count at once and in the next chapter" "$(said '(SAID .*)' | paste -sd, -)" \
  "SAID T1 I am Unswayed.,SAID T1 I am Ivo.,SAID T1 I am Vera.,SAID T1 I am Dana.,SAID T2 I am Wren.,SAID T2 ?,SAID T2 I am Swayed.,SAID T2 I am Greeted.,SAID T2 I am Unmissed.,SAID T1 I am Swayed.,SAID T1 I am Greeted.,SAID T1 I am Unmissed.,SAID T1 I am Greta.,SAID T1 ?,SAID T1 I am Swayed.,SAID T1 I am Greeted.,SAID T1 I am Unmissed."
GAME=both
check "a talk brings Wade, an ally, and Yuri, an enemy; Tess, whom it names too, is dead" "$(turns 'C1 T1' 5)" \
  "C1 T1 nell 2,0; olin 2,6 knife; pia 0,4; rory 0,2; wade 3,0 lamp; yuri 3,2 knife | quin vera"
check "Rory, who could have won Yuri over, has no talk left" "$(menu rory)" "Shove|Trade|Wait"
check "both act in the same turn" "$(turns 'C1 T1' 8)" "C1 T1 nell 2,0; olin 2,6 knife; pia 0,4; rory 2,2; wade 5,0 lamp; yuri 5,2 knife | quin vera"
check "another talk that names Wade still brings Quin" "$(turns 'C1 T1' '$')" \
  "C1 T1 nell 2,0; olin 2,6 knife; pia 2,4; quin 3,4; rory 2,2; wade 5,0 lamp; yuri 5,2 knife | vera"
check "each talk is said once" "$(said '(SAID .*)' | paste -sd, -)" "SAID T1 I am Unswayed.,SAID T1 I am Wade.,SAID T1 I am Quin."
