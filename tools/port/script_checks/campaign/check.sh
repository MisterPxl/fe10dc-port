#!/bin/bash
# Is a format 2 campaign playable from its first chapter to its end? Packages one, unzips the package, builds
# the files of the game from it and reads them again with the Python readers, then plays it with fe10_host --campaign.
# usage: tools/port/script_checks/campaign/check.sh OUT_DIR [all]
#   all     also runs through a campaign with 78 chapters (wide.py), of which it plays 50: two minutes more
#   first   New Game, The River Post: Arrive in chapter 1, the save after it, Seize in chapter 2, ending
#   second  that save: the army, the items and the story flag are back
#   lamp    that save: a new item is used
# 45 seconds. Prints PASS/FAIL lines. Look at the pictures too (OUT_DIR/*/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/campaign; STORY=${STORY:-$ROOT/sdk/campaigns/river-post-2}  # or a variant of it
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
mkdir -p "$OUT"
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
build() {  # CAMPAIGN OUT: the package, and the files the game makes from it, for verify.py. Only the ZIP goes on
  mkdir -p "$2"
  "$TOOLS/fe10_campaign_pack$EXE" "$1" "$DISC" "$2/package.zip" > "$2/pack.log"
  py -m zipfile -e "$2/package.zip" "$2/package"
  "$TOOLS/fe10_campaign_build$EXE" "$2/package/river-post" "$DISC" "$2/built" > "$2/build.log"
}
build "$STORY" "$OUT"
py "$HERE/verify.py" "$STORY" "$DISC" "$OUT/built/files" || true
mkdir -p "$OUT/wide"
py "$HERE/wide.py" "$STORY" "$OUT/wide/source" "$OUT/wide/bot.txt"
build "$OUT/wide/source" "$OUT/wide"
wide=$(py "$HERE/verify.py" "$OUT/wide/source" "$DISC" "$OUT/wide/built/files") || true
grep FAIL <<< "$wide" || echo "PASS 78 chapters: $(grep -c PASS <<< "$wide") comparisons"
# The normal profile: the campaign may read its settings and write nothing there, except in campaigns/ and cache/.
USERDIR=$OUT/user; mkdir -p "$USERDIR/nand/title" "$USERDIR/mods"
printf '[mods]\nwatch = on\n' > "$USERDIR/settings.ini"; echo "a normal save" > "$USERDIR/nand/title/FE10_US.dat"
normal() { (cd "$USERDIR" && find . -path ./campaigns -prune -o -path ./cache -prune -o -type f -exec cksum {} + | sort); }
before=$(normal)
profile() { echo "$USERDIR/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$1/pack.log")-1"; }   # OUT of build
play() {  # NAME PACKAGE [VARIABLE=VALUE...]
  local name=$1 from=$2; shift 2
  mkdir -p "$OUT/$name" "$(profile "$from")/mods"; cp -R "$HERE/watch" "$(profile "$from")/mods/"
  env FE10_USER_DIR="$USERDIR" FE10_NAND_DIR="$USERDIR/nand" FE10_FAST=1 \
    FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT/$name" FE10_BOT="$HERE/$name.txt" "$@" \
    "$HOST" --campaign "$from/package/river-post" "$DISC" > "$OUT/$name/game.log" 2>&1 || echo "FAIL $name: exit code $?"
}
cd "$ROOT"
RESUME="830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
play first "$OUT" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000
play second "$OUT" FE10_AUTOPRESS="$RESUME" FE10_QUIT_FRAME=9000
play lamp "$OUT" FE10_AUTOPRESS="$RESUME" FE10_QUIT_FRAME=9000
said() { sed -nE "s/.*mod 'watch' info: ($2.*)/\1/p" "$OUT/$1/game.log" | tr -d '\r' | tr '\n' '|'; }   # SESSION PATTERN
check() { if [[ $2 == $3 ]]; then echo "PASS $1 ($2)"; else echo "FAIL $1: $2, not $3"; fi; }   # $3 is a pattern
menus() { sed -nE 's/^fe10-bot: menu (.*)/\1/p' "$OUT/first/game.log" | grep -E "Arrive|Seize" | tr -d '\r' | tr '\n' '/'; }
echo "-- in the game"
check "own names, class, HP, movement and items" "$(said first 'UNIT 1')" \
  "UNIT 1 PID_ivo#? 7,8 hp16/16 mov5 lv4 IID_knife:40|UNIT 1 PID_nell#? 7,7 hp18/18 mov5 lv4 IID_knife:40+IID_lamp:3|UNIT 1 PID_watch#? 10,6 hp8/8 mov4 lv1 IID_hatchet:40|"
check "Arrive, then Seize" "$(menus)" "Arrive|Items|Wait/Seize|Items|Wait/"
check "chapters in order, to the end" "$(said first '(START|END)')" \
  "START 1 C0101|END C0101 cleared=true now=2|START 2 C0102|END C0102 cleared=true now=55|START 55 CFINAL|END CFINAL *"
check "the army goes on, Ivo takes the free place" "$(said first 'UNIT 2')" \
  "UNIT 2 PID_ivo#? 8,8 * IID_knife:40|UNIT 2 PID_nell#? 9,8 * IID_knife:39+IID_lamp:3|UNIT 2 PID_watch#? 10,7 *|UNIT 2 PID_watch#? 8,7 *|"
bare() { said "$1" 'UNIT 2' | sed 's/#[0-9]*//g'; }
check "the same after a quit and the save" "$(bare second)" "$(bare first)"
over=$(said second END); check "Nell dies: no next chapter" "${over:-none}" none
check "the new lamp heals 10 HP" "$(sed -nE 's/^fe10-bot: +unit +1 .* hp ([0-9]+) .*/\1/p' "$OUT/lamp/game.log" | tail -1)" 15
# Saves under the name of another version: no start, no change.
mkdir -p "$OUT/other/campaigns/river-post/saves"
cp -R "$(profile "$OUT")" "$OUT/other/campaigns/river-post/saves/$(basename "$(profile "$OUT/wide")")"
sums() { (cd "$OUT/other" && find . -type f -exec cksum {} + | sort); }
kept=$(sums); code=0
FE10_USER_DIR="$OUT/other" FE10_OFFSCREEN=1 "$HOST" --campaign "$OUT/wide/package/river-post" "$DISC" \
  > "$OUT/other.log" 2>&1 || code=$?
check "saves of another version are refused" "$code $([[ $(sums) == "$kept" ]] && echo same) $(grep -c "belong to another version" "$OUT/other.log")" "3 same 1"
check "the normal profile is untouched" "$(normal)" "$before"
[[ ${2:-} == all ]] || exit 0
play wide "$OUT/wide" FE10_BOT="$OUT/wide/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=200000
check "50 chapters in one session, 20 of the first and the last 30" "$(said wide 'END C0' | tr '|' '\n' | grep -c 'cleared=true')" 50
check "then the ending" "$(said wide '(START|END)' | tr '|' '\n' | tail -2 | tr '\n' '|')" "START 55 CFINAL|END CFINAL *"
