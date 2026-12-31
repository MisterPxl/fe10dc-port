#!/bin/bash
# Does an arena work as docs/formats/campaign.md says ("Arenas")? One who wins, one who falls and leaves too little gold for the next, one who gives up.
# usage: tools/port/script_checks/arena/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/arena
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
play() {  # wins, falls or yields: the script of the bot
  local home=$OUT/$1
  mkdir -p "$home/user/nand" "$home/user/campaigns/river-post/saves/$content-1/mods"
  cp -R "$HERE/watch" "$home/user/campaigns/river-post/saves/$content-1/mods/"
  printf '[mods]\nwatch = on\n' > "$home/user/settings.ini"
  env FE10_USER_DIR="$home/user" FE10_NAND_DIR="$home/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$home" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=30000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$home/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
for run in ${ARENA_RUNS:-wins falls yields}; do play $run & done; wait
log() { tr -d '\r' < "$OUT/$1/game.log"; }
at() { log $1 | awk -v m="$2" '/fe10-bot: MARK / { on = $3 == m } on'; }
met() { at $1 $2 | sed -nE 's/.*campaign: arena: PID_([a-z]+) level [0-9]+ with IID_([a-z]+) against PID_([a-z]+) level ([0-9]+) with IID_([a-z]+), at ([0-9]), stake.*/\1 \2, \3 \5, at \6/p' | head -1; }
stake() { at $1 $2 | sed -nE 's/.*stake ([0-9]+) G.*/\1/p' | head -1; }
last() { at $1 $2 | sed -nE "s/.*mod 'watch' info: MAP (.*)/\1/p" | tail -1; }
gold() { at $1 $2 | sed -nE 's/.*stake [0-9]+ G of ([0-9]+)/\1/p' | head -1; } # before the bet of a visit
left() { at $1 $2 | sed -nE 's/.*campaign: arena left, ([0-9]+) G/\1/p' | head -1; }
menu() { at $1 $2 | sed -nE 's/.*bot: menu (.*)/\1/p' | head -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "a sword meets an axe, never a bow" "$(met wins champion)" "champion sword, axeman axe, at 1"
check "who wins gets twice the stake" "$(gold wins bowman)" "$((1500 + $(stake wins champion)))"
check "and keeps the wounds; the opponent is gone, the others are as before" "$(at wins champion | sed "/MARK bowman/q" | sed -nE "s/.*info: MAP (.*)/\1/p" | tail -1 | sed -E 's/champion [0-9]+ L5 E[1-9][0-9]*/champion/')" "!foe 30 L1 E0; bowman 30 L5 E0; champion; healer 20 L5 E0; novice 1 L5 E0"
check "who falls is dead, and the stake is lost" "$(at falls novice | sed "/MARK bowman/q" | sed -nE "s/.*info: MAP (.*)/\1/p" | tail -1) $(left falls novice)" "!foe 30 L1 E0; bowman 30 L5 E0; champion 40 L5 E0; healer 20 L5 E0 $((1500 - $(stake falls novice)))"
check "a bow meets a bow" "$(met falls bowman)" "bowman bow, shooter bow, at 2"
check "without enough gold nobody fights" "$(left falls bowman) $(last falls bowman)" "$((1500 - $(stake falls novice))) !foe 30 L1 E0; bowman 30 L5 E0; champion 40 L5 E0; healer 20 L5 E0"
check "who gives up loses the stake and gains no experience" "$(left yields bowman) $(last yields bowman | grep -oE 'bowman [0-9]+ L5 E0' | sed 's/ [0-9]* / /')" "$((1500 - $(stake yields bowman))) bowman L5 E0"
check "a healer has no Visit there" "$(menu yields healer)" "Wait"
