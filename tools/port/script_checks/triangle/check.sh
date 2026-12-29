#!/bin/bash
# Does a weapon with "reaver" turn the weapon triangle around, as docs/formats/campaign.md says? Alone, against another one, and with the rules of the GBA games.
# usage: tools/port/script_checks/triangle/check.sh OUT_DIR
# make.py builds the campaign, with the rules and without, played at the same time. Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/triangle
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
play() {   # NAME [plain]
  local out=$OUT/$1
  mkdir -p "$out/user/nand"
  py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$ROOT/sdk/campaigns/rules/gba.luau" "$HERE/main.luau" "$out/source" $2
  "$TOOLS/fe10_campaign_pack$EXE" "$out/source" "$DISC" "$out/package" > "$out/pack.log"
  printf '[battle]\nanims = map\n' > "$out/user/settings.ini"
  env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
    FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$out/package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play rules & play plain plain & wait
"$TOOLS/fe10_campaign_build$EXE" "$OUT/plain/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/plain/source" "$DISC" "$OUT/built/files" || true
said() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*info: $2 $3 $4 ?(.*)/\1/p" | sort | paste -sd/ -; }
first() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*info: FORECAST $2 $3 (.*)/\1/p" | head -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
for run in plain rules; do
  d=1 h=10 dd=1 hh=10; [[ $run == rules ]] && h=15 dd=2 hh=30
  echo "-- in the game: $run. Damage and hit of the attacker, then of the defender"
  check "sword against axe" "$(said $run TRIANGLE sword axe)" "$d $h -$d -$h"
  check "a sword that turns it around against an axe" "$(said $run TRIANGLE hanger axe)" "-$dd -$hh $dd $hh"
  check "sword against an axe that turns it around" "$(said $run TRIANGLE sword hook)" "-$dd -$hh $dd $hh"
  check "two that turn it around" "$(said $run TRIANGLE hanger hook)" "$d $h -$d -$h"
  check "an axe that attacks a sword that turns it around" "$(said $run TRIANGLE axe hanger)" "$dd $hh -$dd -$hh"
  check "an axe that turns it around attacks a sword" "$(said $run TRIANGLE hook sword)" "$dd $hh -$dd -$hh"
  # The same numbers on both sides but for the triangle: the forecasts of the first fights differ by it alone.
  a=($(first $run sword axe)) b=($(first $run hanger axe))
  check "attack and hit of the forecast follow, on both sides" "${#a[@]} $((a[0]-b[0])) $((a[1]-b[1])) $((a[2]-b[2])) $((a[3]-b[3]))" "4 $((d+dd)) $((h+hh)) -$((d+dd)) -$((h+hh))"
  check "the four fights took place" "$(tr -d '\r' < "$OUT/$run/game.log" | sed -nE 's/.*info: STRIKE ((sword|hanger) (axe|hook))/\1/p' | sort | paste -sd, -)" "hanger axe,hanger hook,sword axe,sword hook"
done
