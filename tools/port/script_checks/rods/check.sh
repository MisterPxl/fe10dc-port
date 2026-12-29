#!/bin/bash
# Do a campaign's copies of the staves that do more than heal a neighbor work, and those of the far tomes?
# usage: tools/port/script_checks/rods/check.sh OUT_DIR
# Plays the two chapters of make.py at the same time. Under a minute. Prints PASS/FAIL lines.
# Look at the pictures too (OUT_DIR/*/shot_*.ppm). The staff of light needs fog: here it only has to stay out of the menu.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/rods
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
play() {   # all or restore, the script of the bot
    local out=$OUT/$1 profile; mkdir -p "$out/user/nand"
    py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$out/source" "$1"
    "$TOOLS/fe10_campaign_pack$EXE" "$out/source" "$DISC" "$out/package" > "$out/pack.log"
    profile=$out/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$out/pack.log")-1
    printf '[mods]\nwatch = on\n[battle]\nanims = map\n' > "$out/user/settings.ini"
    mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
    cd "$ROOT"
    env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
      FE10_BOT="$HERE/$2" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
      "$HOST" --campaign "$out/package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play all bot.txt & play restore restore.txt; wait
last() { tr -d '\r' < "$OUT/all/game.log" | sed -nE "s/.*mod 'watch' info: IS $1 (at [0-9,]+ hp [0-9]+ res [0-9]+ uses[ 0-9]*) flags.*/\1/p" | tail -1; }
unit() { sed -nE "s/.*unit +([0-9]+) .*PID_$1( .*)?$/\1/p" "$OUT/all/game.log" | head -1; }
status() { sed -nE "s/.*peek $(unit "$1") 0x110: ([0-9a-f ]+) \(.*/\1/p" "$OUT/all/game.log" | tail -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
# Three bits for each status: 6 is five turns, and one for the phase of the other side.
check "Silence for five turns" "$(status foe0)" "60 00"
check "Sleep for five turns" "$(status foe1)" "00 03"
check "Rescue brings someone to the user" "$(last user0)" "at 8,8 hp 20 res 10 uses 8"
check "Hammerne fills the staff that Rescue used" "$(last user2)" "at 7,8 hp 20 res 10 uses 9"
check "Ward: 7 resistance" "$(last user3)" "at 7,9 hp 20 res 17 uses 8"
check "Physic heals from afar 10 and the magic of its user, 12" "$(last friend5)" "at 13,11 hp 23 res 0 uses 40"
check "Fortify: the same" "$(last friend6)" "at 13,12 hp 23 res 0 uses 40"
check "Unlock was used on the door" "$(last user7)" "at 7,13 hp 20 res 10 uses 8"
check "Bolting strikes from 6 tiles" "$(last user9)" "at 7,15 hp 20 res 9 uses 8"
check "Purge strikes from 6 tiles" "$(last user10)" "at 7,16 hp 20 res 4 uses 8"
seen=$(sed -nE 's/.*peek ([12]) 0x110: ([0-9a-f]+) .*/\1:\2/p' "$OUT/restore/game.log" | sort -s -t: -k1,1 | uniq | tr '\n' ' ')
check "Restore cures the mage; then the enemy silences the mage, one turn less as the next one starts" "$seen" "1:60 1:00 1:60 1:50 2:00 "
