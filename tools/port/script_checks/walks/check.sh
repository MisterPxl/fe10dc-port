#!/bin/bash
# Do units walk in the dialogue as docs/formats/campaign.md says ("Units that walk")? Two campaigns of make.py: talks, which is
# also played with its first talk skipped, twice, and from its battle save, and carried.
# usage: tools/port/script_checks/walks/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm: those of `talks` follow the first walk, with the unit on the screen.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/walks
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
make() {  # MODE
  mkdir -p "$OUT/$1/bots"
  py "$HERE/make.py" "$1" "$ROOT/sdk/campaigns/river-post-2" "$OUT/$1/source" "$OUT/$1/bots"
  "$TOOLS/fe10_campaign_pack$EXE" "$OUT/$1/source" "$DISC" "$OUT/$1/package" > "$OUT/$1/pack.log"
  "$TOOLS/fe10_campaign_build$EXE" "$OUT/$1/source" "$DISC" "$OUT/$1/built" > "$OUT/$1/build.log"
  py "$CHECKS/campaign/verify.py" "$OUT/$1/source" "$DISC" "$OUT/$1/built/files" > "$OUT/$1/verify.log" 2>&1 || echo "FAIL $1: verify.py"
}
play() {  # MODE RUN USER_FOLDER INPUT
  local user=$OUT/$3 profile
  if [[ ! -e $user ]]; then
    mkdir -p "$user/nand"
    profile=$user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/$1/pack.log")-1
    printf '[mods]\nwatch = on\n' > "$user/settings.ini"
    mkdir -p "$profile/mods" "$OUT/$2"; cp -R "$HERE/watch" "$profile/mods/"
  fi
  mkdir -p "$OUT/$2"
  env FE10_USER_DIR="$user" FE10_NAND_DIR="$user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT/$2" \
    FE10_BOT="$OUT/$1/bots/$2.txt" FE10_AUTOPRESS="$4" FE10_QUIT_FRAME=30000 \
    "$HOST" --campaign "$OUT/$1/package" "$DISC" > "$OUT/$2.log" 2>&1 || echo "FAIL $2: exit code $?"
}
refused() {  # MODE MESSAGE: a walk that the ground of the chapter does not allow
  mkdir -p "$OUT/$1/bots"
  py "$HERE/make.py" "$1" "$ROOT/sdk/campaigns/river-post-2" "$OUT/$1/source" "$OUT/$1/bots"
  if "$TOOLS/fe10_campaign_build$EXE" "$OUT/$1/source" "$DISC" "$OUT/$1/built" > "$OUT/$1/build.log" 2>&1; then echo "FAIL $1: it was built"
  elif grep -q "$2" "$OUT/$1/build.log"; then echo "PASS $1: $2"
  else echo "FAIL $1: $(tail -1 "$OUT/$1/build.log")"; fi
}
make talks & make carried &
refused closed "e_chief cannot walk to 10, 8: its class cannot enter Rock" & refused walled "e_foe cannot walk to 9, 7: no way leads there." &
wait
{ play talks talks user "$NEWGAME"; play talks resumed user "830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"; } &
play talks skip user-skip "$NEWGAME" &
play talks midway user-midway "$NEWGAME" &
play carried carried user-carried "$NEWGAME" &
wait
cat "$OUT"/*/verify.log
echo "-- in the game"
py "$HERE/read.py" "$OUT"
