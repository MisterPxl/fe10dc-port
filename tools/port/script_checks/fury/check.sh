#!/bin/bash
# Do the effects `enrages` and `warps` of a staff do what docs/formats/campaign.md says?
# usage: tools/port/script_checks/fury/check.sh OUT_DIR
# Plays the two chapters of make.py at the same time. Under a minute. Prints PASS/FAIL lines.
# Look at the pictures too (OUT_DIR/*/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/fury
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
play() {   # player, enemy or cure, the script of the bot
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
play player player.txt & play enemy enemy.txt & play cure cure.txt & wait
said() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*mod 'watch' info: //p"; }
last() { said "$1" | sed -nE "s/^IS $2 (at [0-9]+,[0-9]+) .*/\1/p" | tail -1; }
left() { sed -nE "s/.*peek $2 0x110: [0-9a-f]+ ([0-9a-f]+) \(.*/\1/p" "$OUT/$1/game.log" | sort -u -r | tr '\n' ' '; }
# The first strike of each phase, and the turn.
fights() { said "$1" | awk '/^TURN/{turn = $2; phase = $4; new = 1} /^STRIKE/ && new {printf "%d.%d %s>%s ", turn, phase, $2, $3; new = 0}'; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
# Three bits hold the turns, from 04 on.
check "The enemy is enraged for five turns" "$(left player 4)" "18 14 10 0c 08 04 00 "
check "It leaves its place and attacks the other enemy, five times" "$(fights player)" "1.1 foe0>foe1 2.1 foe0>foe1 3.1 foe0>foe1 4.1 foe0>foe1 5.1 foe0>foe1 "
check "The friend goes to the tile that the player chose" "$(last player friend1)" "at 11,13"
check "Nothing else moved" "$(last player user0), $(last player user1), $(last player foe1)" "at 7,6, at 7,15, at 14,8"
check "One of the player's units is enraged for five turns" "$(left enemy 2)" "14 10 0c 08 04 00 "
check "It attacks the other one when the player's phase ends, five times" "$(fights enemy)" "2.0 user1>user0 3.0 user1>user0 4.0 user1>user0 5.0 user1>user0 6.0 user1>user0 "
check "The other one obeys the player" "$(last enemy user0)" "at 8,7"
check "The enraged one does not" "$(grep -cE 'pick Wait: not in the menu.?$' "$OUT/enemy/game.log") $(last enemy user1)" "1 at 8,6"
check "Restore ends it" "$(sed -nE 's/.*peek 2 0x110: ([0-9a-f ]+) \(.*/\1/p' "$OUT/cure/game.log" | tr '\n' ' ')" "00 14 00 00 00 00 "
check "The cured one waits for its orders" "$(fights cure)$(last cure user1)" "at 9,9"
