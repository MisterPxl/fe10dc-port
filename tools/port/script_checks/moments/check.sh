#!/bin/bash
# Do the moments of a chapter (turn, area, talk, battle, death) and the portraits work as docs/formats/campaign.md says ("Moments")?
# Five campaigns of make.py, played at the same time.
# usage: tools/port/script_checks/moments/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/moments
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
play() {  # MODE
  local to=$OUT/$1 profile
  mkdir -p "$to/user/nand"
  py "$HERE/make.py" "$1" "$ROOT/sdk/campaigns/river-post-2" "$to/source" "$to/bot.txt"
  "$TOOLS/fe10_campaign_pack$EXE" "$to/source" "$DISC" "$to/package" > "$to/pack.log"
  "$TOOLS/fe10_campaign_build$EXE" "$to/source" "$DISC" "$to/built" > "$to/build.log"
  py "$CHECKS/campaign/verify.py" "$to/source" "$DISC" "$to/built/files" > "$to/verify.log" 2>&1 || echo "FAIL $1: verify.py"
  profile=$to/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$to/pack.log")-1
  printf '[mods]\nwatch = on\n' > "$to/user/settings.ini"
  mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
  env FE10_USER_DIR="$to/user" FE10_NAND_DIR="$to/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$to" \
    FE10_BOT="$to/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=20000 \
    "$HOST" --campaign "$to/package" "$DISC" > "$to/game.log" 2>&1 || echo "FAIL $1: exit code $?"
}
for mode in talks fights struck falls lost; do play $mode & done
wait
for mode in talks fights struck falls lost; do cat "$OUT/$mode/verify.log"; done
# MODE: the texts in the order of the game, without control characters (~w2 is a rest after a comma) or the list of faces, and the marks of the bot
said() { LC_ALL=C tr -d '\r' < "$OUT/$1/game.log" | LC_ALL=C sed -nE "s/.*mod 'watch' info: ([TE].*)/\1/p; s/.*fe10-bot: MARK ([a-z]+).*/MARK \1/p" | tr '\n' '|'; }
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "start; an area; talks to an ally and to an enemy; a turn, where one with a flag not set is silent, then a plain window; a second time in the area is silent; a talk the other way round; victory" \
  "$(said talks)" "T1 P0 ~00~0DSTART one~11~1DSTART two~|T1 P0 ~01~1DGATE~|T1 P0 ~00~0DGREET~11~1DGREET back~|T1 P0 ~00~0DPLEAD~11~1DPLEAD no~|"\
"T2 P0 ~00~0DDUSK one~11~1DThis one is long enough for two~balloons: it goes on about the~river,~w2 the bridge,~w2 the mill and the~road,~w2 then about the weather,~w2 and it~stops here.~DUSK same balloon~00~20~0DDUSK takes the left side~11~10~0DDUSK changes side~|"\
"T2 P0 Wren: DUSK plain window~|MARK quiet|MARK loud|T2 P0 ~00~0DPALS~|T3 P0 ~00~0DWON~|END C0101 cleared=true turn=3|"
check "the enemy has words for one unit and others for anybody else, once each" \
  "$(said fights)" "T1 P0 ~01~1DDUEL~10~0DDUEL back~|MARK others|T1 P0 ~01~1DTAUNT~|MARK again|T3 P0 ~00~0DWON~|END C0101 cleared=true turn=3|"
check "the enemy attacks, in its phase: its words come first, once" "$(said struck)" "T1 P1 ~01~1DDUEL~|T3 P0 ~00~0DWON~|END C0101 cleared=true turn=3|"
check "last words: none for a hurt enemy, those of one who dies with an answer, and those of the boss before the victory" \
  "$(said falls)" "MARK hurt|T1 P0 ~01~1DFOE falls~|T1 P0 ~00~0DFOE answer~|MARK items|T2 P0 ~01~1DCHIEF falls~|T2 P0 ~00~0DWON~|END C0101 cleared=true turn=2|"
check "the player's unit falls in the enemy's phase: its words, then those of the defeat" "$(said lost)" "T1 P1 ~00~0DNELL falls~|T1 P1 ~01~1DLOST~|END C0101 cleared=false turn=1|"
menus=$(LC_ALL=C sed -nE 's/.*bot: menu (.*Wait).*/\1/p' "$OUT/talks/game.log" | tail -n +2 | uniq | tr '\n' ' ')
check "Talk comes first in the menu, and leaves it once said: the unit may still act" "$menus" \
  "Items|Wait Talk|Shove|Rescue|Wait Shove|Rescue|Wait Talk|Attack|Items|Wait Attack|Items|Wait Items|Wait Talk|Shove|Rescue|Trade|Wait Shove|Rescue|Trade|Wait "
