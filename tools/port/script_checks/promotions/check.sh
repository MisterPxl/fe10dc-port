#!/bin/bash
# Do a campaign's classes have their own line of promotion, and do its items say whom they promote?
# (docs/formats/campaign.md, "Promotion")
# usage: tools/port/script_checks/promotions/check.sh OUT_DIR
# Plays the chapter of make.py twice at the same time, with and without "promotion": "items". One minute.
# Prints PASS/FAIL lines. Look at the pictures too (OUT_DIR/*/shot_*.ppm): Use is gray for those who cannot,
# and Top fights as a Duelist in the second chapter of levels.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/promotions
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
play() {   # items or levels
    local out=$OUT/$1 profile; mkdir -p "$out/user/nand"
    py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$out/source" "$1"
    "$TOOLS/fe10_campaign_pack$EXE" "$out/source" "$DISC" "$out/package" > "$out/pack.log"
    "$TOOLS/fe10_campaign_build$EXE" "$out/source" "$DISC" "$out/built" > "$out/build.log"
    py "$CHECKS/campaign/verify.py" "$out/source" "$DISC" "$out/built/files" > "$out/verify.log" || true
    profile=$out/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$out/pack.log")-1
    printf '[mods]\nwatch = on\n[battle]\nanims = %s\n' $([[ $1 == items ]] && echo map || echo game) > "$out/user/settings.ini"   # both ways to show a fight
    mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
    cd "$ROOT"
    env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
      FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
      "$HOST" --campaign "$out/package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play items & play levels; wait
# What a member is after a chapter began (1, 2): class, level, statistics str/mag/skl/spd/lck/def/res.
is() { awk -v c="CHAPTER $2" 'index($0,c) {on=1} index($0,"CHAPTER") && !index($0,c) {on=0} on' "$OUT/$1/game.log" |
       sed -nE "s/.*mod 'watch' info: IS PID_$3 ([^ ]* [^ ]*) exp[0-9]* (.*)/\1 \2/p" | tr -d '\r' | uniq | tr '\n' '|'; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
for way in items levels; do
    echo "-- $way"
    grep FAIL "$OUT/$way/verify.log" || echo "PASS the files"
    check "the next class is the project's, with its gains" "$(is $way 2 able)" "JID_duelist lv1 hp25 7/0/14/12/8/6/0 mov6 items0|"
    check "another class cannot use the crest" "$(is $way 2 barred)" "JID_squire lv10 hp20 4/0/8/8/0/7/2 mov5 items1|"
    check "a class that only the story promotes on the disc" "$(is $way 2 second)" "JID_duelist lv1 hp25 5/1/16/11/0/10/2 mov6 items0|"
    check "not before level 10" "$(is $way 2 green)" "JID_cadet lv9 hp20 7/0/11/12/8/5/0 mov5 items1|"
    check "nothing after the last class" "$(is $way 2 last)" "JID_duelist lv10 hp20 16/6/21/22/8/14/10 mov6 items1|"
done
check "no promotion by a level" "$(is items 2 top)" "JID_cadet lv20 hp20 7/0/11/12/8/5/0 mov5 items1|"
check "promotion by a level, as on the disc" "$(is levels 2 top)" "JID_duelist lv1 hp25 7/0/14/12/8/6/0 mov6 items1|"
