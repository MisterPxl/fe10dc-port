#!/bin/bash
# Do the armories and vendors of a chapter work as docs/formats/campaign.md says ("Shops")? Three units, each with a shop two tiles away.
# usage: tools/port/script_checks/shops/check.sh OUT_DIR
# make.py builds a map of lanes, one for each case. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/shops
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || true
watched() {  # USER PACK_LOG: the mod that reports what each unit carries, in the profile of a campaign
  local profile=$OUT/$1/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/$2")-1
  mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
  printf '[mods]\nwatch = on\n' > "$OUT/$1/settings.ini"
}
watched user pack.log
play() {  # NAME INPUT PACKAGE USER
  env FE10_USER_DIR="$OUT/${4:-user}" FE10_NAND_DIR="$OUT/${4:-user}/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$2" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$OUT/${3:-package}" "$DISC" > "$OUT/$1.log" 2>&1 || echo "FAIL $1: exit code $?"
}
# A second campaign, where a unit carries a copy of the Silver Card.
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/card_source" card
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/card_source" "$DISC" "$OUT/card_package" > "$OUT/card_pack.log"
mkdir -p "$OUT/card_user/nand"
watched card_user card_pack.log
play card "$NEWGAME" card_package card_user &
play bot "$NEWGAME"
wait
play resumed "830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
step() { tr -d '\r' < "$OUT/$1.log" | awk -v m="$2" '/fe10-bot: MARK / { on = $3 == m } on'; }
menu() { step $1 $2 | sed -nE 's/.*bot: menu (.*Wait.*)/\1/p' | head -1; }
has() { menu $1 $2 | tr '|' '\n' | grep -cx Visit || true; }   # 1: the menu has the entry; 0: not
bag() { step $1 $2 | sed -nE "s/.*mod 'watch' info: BAG PID_(.*) turn=.*/\1/p" | paste -sd, -; }
gold() { step $1 $2 | sed -nE 's/.*campaign: shop (.*)/\1/p' | paste -sd, -; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
refused() {  # ITEMS OTHERS: why the source is refused when a shop sells others
  rm -rf "$OUT/changed"; cp -R "$OUT/source" "$OUT/changed"
  py -c 'import sys
text = open(sys.argv[1], encoding="utf-8").read()
assert text.count(sys.argv[2]) == 1
open(sys.argv[1], "w", encoding="utf-8").write(text.replace(sys.argv[2], sys.argv[3]))' "$OUT/changed/chapters/crossing.json" "$1" "$2"
  { "$TOOLS/fe10_campaign_pack$EXE" "$OUT/changed" "$DISC" "$OUT/none" 2>&1 || true; } | tr -d '\r' | sed -nE 's/.*cannot sell (.*)/\1/p'
}
echo "-- what the lists of the game would not show"
check "a sword at a vendor is refused" "$(refused '"mend", "salve"' '"mend", "blade"')" "Blade. Only an armory can."
check "a staff in an armory is refused" "$(refused '"blade", "hatchet", "ember"' '"blade", "mend"')" "Mend. Only a vendor can."
echo "-- in the game"
check "the army starts with its gold, and a sword takes its price" "$(gold bot one-buys)" "open, 1300 G,closed, 840 G"
check "the visitor gets it" "$(bag bot one-buys)" "one 2 blade"
check "a unit with a full pack can buy for another one, once while the gold lasts" "$(gold bot full-buys)" "open, 840 G,closed, 380 G"
check "the other one gets it" "$(bag bot full-buys)" "two 2 blade"
check "a vendor sells items" "$(gold bot two-buys)" "open, 380 G,closed, 80 G"
check "anybody in the army can get them" "$(bag bot two-buys)" "one 3 salve"
check "a copy of the Silver Card halves the prices" "$(gold card one-buys)" "open, 1300 G,closed, 1070 G"
check "a vendor sells tomes" "$(gold card two-buys)" "open, 1070 G,closed, 810 G"
check "the tome is in the pack" "$(bag card two-buys)" "one 3 ember"
echo "-- the battle save of turn 2, resumed"
check "the shop is still open" "$(has resumed again)" 1
check "the gold is what was left" "$(gold resumed again)" "open, 80 G,closed, 80 G"
