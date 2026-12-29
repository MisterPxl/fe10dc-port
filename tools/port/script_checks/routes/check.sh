#!/bin/bash
# Two routes in one campaign (docs/formats/campaign.md, "Ways on" and "Departures"): the people of the first chapter leave the
# army, the player chooses a route, and the first route ends the campaign although the other one stands after it in the list.
# usage: tools/port/script_checks/routes/check.sh OUT_DIR
# make.py builds the campaign. Prints PASS/FAIL lines. Look at the pictures of the ending too (OUT_DIR/*/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/routes
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" > "$OUT/verify.log" || echo "FAIL the files: verify.py" >> "$OUT/verify.log"
play() {  # NAME [BUTTONS] [PROFILE]: its bot script. The two routes have a profile each, so that both can run at the same time
    local user=$OUT/${3:-$1}/user
    mkdir -p "$OUT/$1"
    local profile=$user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
    mkdir -p "$user/nand" "$profile/mods"
    printf '[mods]\nwatch = on\n' > "$user/settings.ini"
    cp -R "$CHECKS/ways/watch" "$profile/mods/"
    env FE10_USER_DIR="$user" FE10_NAND_DIR="$user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT/$1" \
      FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="${2:-$NEWGAME}" FE10_QUIT_FRAME=60000 \
      "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/$1/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play mara & play tove & wait
play resume "830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5" mara
said() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*$2.*/\1/p" | sort -u | tr '\n' ' ' | sed 's/ $//'; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
grep FAIL "$OUT/verify.log" || echo "PASS the files: $(grep -c PASS "$OUT/verify.log") comparisons"
# 1 tale, 2 east, 3 shore, 4 west, 55 the ending
check "the second answer, then the ending in place of the other route" "$(said mara 'info: START ([0-9]+) ')" "1 2 3 55"
check "the first answer" "$(said tove 'info: START ([0-9]+) ')" "1 4 55"
check "the people of the tale are there in it" "$(said mara 'info: UNIT 1 PID_([a-z]+)')" "finn ivo nell watch"
check "those who leave are gone, whoever stays takes a free place" "$(said mara 'info: UNIT 2 PID_([a-z]+)')" "finn mara watch"
check "also in the chapter after" "$(said mara 'info: UNIT 3 PID_([a-z]+)')" "finn mara watch"
check "the same on the other route" "$(said tove 'info: UNIT 4 PID_([a-z]+)')" "finn tove watch"
check "and after a quit and the save" "$(said resume 'info: UNIT 3 PID_([a-z]+)')" "finn mara watch"
