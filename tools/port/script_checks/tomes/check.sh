#!/bin/bash
# Does the field `effect` of a weapon do what docs/formats/campaign.md says ("Effects")? Struck, answered, and in the hands of an enemy.
# usage: tools/port/script_checks/tomes/check.sh OUT_DIR
# Plays the chapter of make.py twice at the same time: with the rules of the disc, and with those of the GBA games. About a minute. Prints PASS/FAIL lines. Look at the pictures too (OUT_DIR/*/shot_*.ppm):
# the numbers before a fight are those of the fight.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/tomes
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
play() {   # disc or gba, the might of the tome that halves, the rules
    local out=$OUT/$1 profile; mkdir -p "$out/user/nand"
    py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$out/source" "$2" "${@:3}"
    "$TOOLS/fe10_campaign_pack$EXE" "$out/source" "$DISC" "$out/package" > "$out/pack.log"
    profile=$out/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$out/pack.log")-1
    printf '[mods]\nwatch = on\n[battle]\nanims = map\n' > "$out/user/settings.ini"
    mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
    cd "$ROOT"
    env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
      FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
      "$HOST" --campaign "$out/package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play disc 9 & play gba 0 "$ROOT/sdk/campaigns/rules/gba.luau" & wait
"$TOOLS/fe10_campaign_build$EXE" "$OUT/disc/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/disc/source" "$DISC" "$OUT/built/files" > "$OUT/verify.log" || true
if grep -q PASS "$OUT/verify.log"; then grep FAIL "$OUT/verify.log" || echo "PASS the files"; else echo "FAIL the files: nothing was checked"; fi
RUN=disc
said() { tr -d '\r' < "$OUT/$RUN/game.log" | sed -nE "s/.*mod 'watch' info: $1/\1/p" | uniq | paste -sd'|' -; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
check "drains: 12 magic, 8 might, 3 resistance" "$(said 'STRIKE user0 (.*)')" "hit 17 of 40"
check "and its user gets them" "$(said 'HP user0 (.*)')" "40 to 5|5 to 22"
check "pierces: the magic of its user, whatever the resistance; a might of 0 counts as 1" "$(said 'STRIKE user1 (.*)')" "hit 13 of 40"
check "the same tome without it" "$(said 'STRIKE user2 (.*)')" "hit 0 of 40"
check "halves: rounded up, and never a critical hit" "$(said 'STRIKE user3 (.*)')" "hit 21 of 41"
check "halves, twice: half of what the target had before the fight" "$(said 'STRIKE user4 (.*)' | cut -c1-30)" "hit 21 of 41|hit 21 of 20"
check "pierces, with a critical hit" "$(said 'STRIKE user5 (.*)')" "crit 15 of 40"
check "pierces, with a sword: 6 strength, 5 might, 1 of the triangle" "$(said 'STRIKE user6 (.*)')" "hit 12 of 40"
check "nobody but the first gets HP" "$(said 'HP user[1-8] (.*)' | tr '|' '\n' | awk '$3 > $1')" ""
check "pierces when its user answers" "$(said 'STRIKE user7 (.*)')" "hit 13 of 40"
check "an enemy knows that its tome pierces: it kills the one with 30 resistance" "$(said 'STRIKE foe9 (.*)')" "hit 13 of 13"
check "halves in the hands of an enemy, from afar" "$(said 'STRIKE foe8 (.*)')" "hit 21 of 41"
RUN=gba
check "with the rules of the GBA games: drains" "$(said 'STRIKE user0 (.*)')" "hit 17 of 40"
check "they: its user gets them" "$(said 'HP user0 (.*)')" "40 to 5|5 to 22"
check "they: pierces" "$(said 'STRIKE user1 (.*)')" "hit 13 of 40"
check "they: halves, whatever the might" "$(said 'STRIKE user3 (.*)')" "hit 21 of 41"
check "they: halves in the hands of an enemy" "$(said 'STRIKE foe8 (.*)')" "hit 21 of 41"
