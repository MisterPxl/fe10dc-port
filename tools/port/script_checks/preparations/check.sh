#!/bin/bash
# Does a chapter with "preparations" open them as docs/formats/campaign.md says ("Preparations")? Two chapters: who can be chosen and who cannot,
# another tile, a save, the battle and turn 2; then that save, loaded again.
# usage: tools/port/script_checks/preparations/check.sh OUT_DIR
# make.py builds the campaign. Prints PASS/FAIL lines. Pictures in OUT_DIR/{first,second}/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/preparations
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || true
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
play() { # NAME KEYS
  mkdir -p "$OUT/$1"
  env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT/$1" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$2" FE10_QUIT_FRAME=26000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/$1/game.log" 2>&1 || echo "FAIL the game, $1: exit code $?"
}
play first "$NEWGAME"
play second "830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
log() { tr -d '\r' < "$OUT/$1/game.log"; }
# From a mark of the bot on, or up to it: the units, and what is said.
after() { log "$1" | awk -v m="$2" '/fe10-bot: MARK / { on = $3 == m } on' | sed -nE "s/.*mod 'watch' info: $3/\1/p"; }
menus() { log "$1" | awk -v m="$2" '/fe10-bot: MARK / { on = $3 == m } on' | sed -nE 's/.*bot: menu (.*)/\1/p' | head -1; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
MENU="Choose Units|Reposition|Items|Conditions|Options|Save|Fight"
CHOSEN="dana 2,4 lamp; ivo 4,4; nell 0,4; pia 2,6; tess 0,6"
echo "-- in the game"
check "the preparations open, after the opening scene and before the lines of the start" \
  "$(log first | sed -nE "/END C0101/,/MARK preparations/s/.*(SAID|bot: menu) .*/\1/p" | tr '\n' ' ')" "SAID bot: menu "
check "until the player chooses, the first members stand on the free places" "$(log first | sed -nE "s/.*info: (C2 T1 .*)/\1/p" | head -1)" \
  "C2 T1 ivo 2,6; nell 0,4; pia 4,4; rory 2,4; tess 0,6"
check "Dana for Rory; Pia and Ivo trade places; Nell, Tess and Wren cannot be moved" "$(after first fight '(C2 T1 .*)' | tail -1)" "C2 T1 $CHOSEN"
check "the lines of the start come with the battle" "$(after first fight '(SAID T1).*' | wc -l | tr -d ' ')" "1"
check "turn 2: Wren comes, and Rory takes the place of that turn" "$(after first battle '(C2 T2 .*)' | tail -1)" \
  "C2 T2 dana 2,4 lamp; ivo 4,4; nell 0,4; pia 2,6; rory 6,6; tess 0,6; wren 6,4"
check "the save made there opens them again" "$(log second | sed -nE 's/.*bot: menu (.*)/\1/p' | head -1)" "$MENU"
check "with the same choice" "$(after second resumed '(C2 T1 .*)' | head -1)" "C2 T1 $CHOSEN"
check "Restart goes back to them" "$(menus second restarted)" "$MENU"
check "and the battle starts with that choice again" "$(after second again '(C2 T1 .*)' | head -1)" "C2 T1 $CHOSEN"
check "chapter 2 is won" "$(after second again '(END C0102 .*)')" "END C0102 cleared=true turn=1"
