#!/bin/bash
# Do ballistae work as docs/formats/campaign.md says ("Places")? Shot by the player, by an enemy that holds its tile and by one that walks there,
# without the rules of the GBA games and with them, where the strength of the archer counts.
# usage: tools/port/script_checks/ballistae/check.sh OUT_DIR
# make.py builds the campaign, with the rules and without, played at the same time. Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/ballistae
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
said() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*info: $2/\1/p" | paste -sd/ -; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
for run in plain rules; do
  near=8 wing=24 great=6; [[ $run == rules ]] && near=11 wing=19 great=9   # might 8 and 6, strength 3. The flier: three times the might, or twice
  echo "-- in the game: $run"
  check "attack of the archer: 12 tiles are too far" "$(said $run 'FORECAST T1 gunner@2,2 ([a-z]+).*')" "wing/target"
  check "attack against a flier" "$(said $run 'FORECAST T1 gunner@2,2 wing@8,0 (.*)')" "IID_LONGARCH $wing"
  check "attack against anybody else" "$(said $run 'FORECAST T1 gunner@2,2 target@8,2 (.*)')" "IID_LONGARCH $near"
  check "one shot for each turn, two in all" "$(said $run 'STRIKE (T[0-9] gunner@.*)')" "T1 gunner@2,2 target@8,2/T2 gunner@2,2 wing@8,0"
  check "an enemy shoots from its tile, 15 tiles away" "$(said $run 'STRIKE (T1 keeper@.*)')" "T1 keeper@17,5 blade@2,5"
  check "another walks to a free ballista and shoots" "$(said $run 'STRIKE (T1 walker@.*)')" "T1 walker@12,8 blade@2,5"
  check "attack of the enemies" "$(said $run 'FORECAST T1 (keeper|walker)@.* IID_IRONARCH '$great)" "keeper/walker"
  check "Ballista is chosen in two turns" "$(grep -c 'pick Ballista: not in the menu' "$OUT/$run/game.log" || true)" "0"
done
