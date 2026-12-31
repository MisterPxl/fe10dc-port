#!/bin/bash
# Are the items that lie in an area found as docs/formats/campaign.md says ("Moments")? By a thief, by somebody with little luck, and without a chance.
# usage: tools/port/script_checks/hidden/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/hidden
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
play() {
  local home=$OUT/$1
  mkdir -p "$home/user/nand" "$home/user/campaigns/river-post/saves/$content-1/mods"
  cp -R "$HERE/watch" "$home/user/campaigns/river-post/saves/$content-1/mods/"
  printf '[mods]\nwatch = on\n' > "$home/user/settings.ini"
  env FE10_USER_DIR="$home/user" FE10_NAND_DIR="$home/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$home" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=30000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$home/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play game
bags() { tr -d '\r' < "$OUT/game/game.log" | sed -nE "s/.*mod 'watch' info: BAGS (.*)/\1/p" | tail -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "who steals finds it, the others with luck (1 in 100 here), and without a chance whoever comes first" "$(bags)" "first lamp; thief lamp; unlucky"
