#!/bin/bash
# Do the field `magic` of a weapon and the effect `backfires` do what docs/formats/campaign.md says ("Effects")? Struck, and in the hands of an enemy.
# usage: tools/port/script_checks/weapons/check.sh OUT_DIR
# Plays the chapter of make.py with the rules of the disc, with those of the GBA games, and with animated battles, at the same time. About a minute.
# Prints PASS/FAIL lines. Look at the pictures too (OUT_DIR/*/shot_*.ppm): the numbers before a fight are those of the fight, but for a strike that backfires.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/weapons
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
play() {   # name, bot, how battles are shown, the rules
    local out=$OUT/$1 profile; mkdir -p "$out/user/nand"
    py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$out/source" "${@:4}"
    "$TOOLS/fe10_campaign_pack$EXE" "$out/source" "$DISC" "$out/package" > "$out/pack.log"
    profile=$out/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$out/pack.log")-1
    printf '[mods]\nwatch = on\n[battle]\nanims = %s\n' "$3" > "$out/user/settings.ini"
    mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
    cd "$ROOT"
    env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
      FE10_BOT="$HERE/$2.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
      "$HOST" --campaign "$out/package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play disc bot map & play gba bot map "$ROOT/sdk/campaigns/rules/gba.luau" & play show animated game & wait
"$TOOLS/fe10_campaign_build$EXE" "$OUT/disc/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/disc/source" "$DISC" "$OUT/built/files" > "$OUT/verify.log" || true
if grep -q PASS "$OUT/verify.log"; then grep FAIL "$OUT/verify.log" || echo "PASS the files"; else echo "FAIL the files: nothing was checked"; fi
RUN=disc
said() { tr -d '\r' < "$OUT/$RUN/game.log" | sed -nE "s/.*mod 'watch' info: $1/\1/p" | uniq | paste -sd'|' -; }
last() { said "HP $1 .* to (.*)" | sed 's/.*|//'; } # what is left of the HP: they run down one at a time
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
for RUN in disc gba; do
    check "$RUN: magic, from afar: 9 might, 7 of 13 strength, 4 resistance, 1 of the triangle, and no critical hit" "$(said 'STRIKE user0 (.*)')" "hit 13 of 40"
    check "$RUN: and next to the target" "$(said 'STRIKE user1 (.*)')" "hit 13 of 40"
    check "$RUN: the same sword without it" "$(said 'STRIKE user2 (.*)')" "hit 0 of 40"
    check "$RUN: magic that drains too" "$(said 'STRIKE user3 (.*)') $(last user3)" "hit 13 of 40 18"
    check "$RUN: magic in the hands of an enemy, 2 resistance" "$(said 'STRIKE foe7 (.*)')" "hit 15 of 40"
    check "$RUN: backfires: nothing for the target, all for its user" "$(said 'STRIKE user4 (.*)') $(said 'BACK user4 (.*)') $(last user4) $(last foe4)" "hit 0 of 40 gets 20 of 40 15 "
    check "$RUN: never with 31 luck" "$(said 'STRIKE user5 (.*)') $(said 'BACK user5 (.*)')" "hit 20 of 40 "
    check "$RUN: a critical hit too, which kills its user" "$(said 'STRIKE user6 (.*)') $(said 'BACK user6 (.*)') $(last user6)" "crit 0 of 40 gets 60 of 60 0"
    check "$RUN: an enemy that kills itself" "$(said 'STRIKE foe8 (.*)') $(said 'BACK foe8 (.*)') $(last foe8)" "hit 0 of 40 gets 20 of 20 0"
done
RUN=show
check "the animated battles: the same" "$(said 'STRIKE user0 (.*)') $(said 'BACK user(. gets .*)')" "hit 13 of 40 4 gets 20 of 40|6 gets 60 of 60"
