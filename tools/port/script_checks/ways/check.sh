#!/bin/bash
# Does a campaign go where the field `next` of a chapter says (docs/formats/campaign.md, "Ways on")? Twelve chapters: the
# wrong ways lead to traps. The player answers yes, then no; a flag, the levels and the levels gained decide the others.
# usage: tools/port/script_checks/ways/check.sh OUT_DIR
# make.py builds the campaign. Prints PASS/FAIL lines. Look at the pictures of the questions too (OUT_DIR/*/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/ways
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" > "$OUT/verify.log" || echo "FAIL the files: verify.py" >> "$OUT/verify.log"
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
play() {  # NAME KEYS
    mkdir -p "$OUT/$1"
    env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT/$1" \
      FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$2" FE10_QUIT_FRAME=60000 \
      "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/$1/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play bot "$NEWGAME"
said() { tr -d '\r' < "$OUT/bot/game.log" | sed -nE "s/.*$1.*/\1/p" | tr '\n' ' ' | sed 's/ $//'; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
grep FAIL "$OUT/verify.log" || echo "PASS the files: $(grep -c PASS "$OUT/verify.log") comparisons"
# 1 fight, 3 yes, 4 no, 7 flag, 9 levels, 12 last. The others are the traps.
check "yes, no, a flag, the levels, then the levels gained" "$(said "info: START ([0-9]+) ")" "1 3 4 7 9 12"
check "the levels of those who are alive, against 6 and 5; then those gained, on both sides" \
  "$(said 'campaign: (all levels: [0-9]+, against -?[0-9]+)') $(said 'campaign: (gained levels: [0-9]+, against -?[0-9]+)')" \
  "all levels: 5, against 0 all levels: 5, against 0 gained levels: 0, against 1 gained levels: 1, against 0"
