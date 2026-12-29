#!/bin/bash
# Do player units with a `turn` arrive as docs/formats/campaign.md says ("Arrivals")? Three chapters: who joins later or at the end, who is kept
# for later, a Battle Save made before they come, and a Seize by somebody who came.
# usage: tools/port/script_checks/members/check.sh OUT_DIR
# make.py builds the campaign. Prints PASS/FAIL lines. Pictures in OUT_DIR/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/members
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -x $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT/user/nand"
py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
"$TOOLS/fe10_campaign_build$EXE" "$OUT/source" "$DISC" "$OUT/built" > "$OUT/build.log"
py "$CHECKS/campaign/verify.py" "$OUT/source" "$DISC" "$OUT/built/files" || true
profile=$OUT/user/campaigns/river-post/saves/$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/pack.log")-1
printf '[mods]\nwatch = on\n' > "$OUT/user/settings.ini"
mkdir -p "$profile/mods"; cp -R "$HERE/watch" "$profile/mods/"
play() {  # NAME INPUT
  env FE10_USER_DIR="$OUT/user" FE10_NAND_DIR="$OUT/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$OUT" \
    FE10_BOT="$HERE/$1.txt" FE10_AUTOPRESS="$2" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$OUT/$1.log" 2>&1 || echo "FAIL $1: exit code $?"
}
play first "$NEWGAME"
play resumed "830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5"
said() { tr -d '\r' < "$OUT/$1.log" | sed -nE "s/.*mod 'watch' info: $2/\1/p"; }   # SESSION PATTERN
here() { said "$1" "$2 (.*)" | head -1; }                                            # the first list of a turn
check() { if [[ $2 == "$3" ]]; then echo "PASS $1 (${2:-nothing})"; else echo "FAIL $1: ${2:-nothing}, not $3"; fi; }
echo "-- in the game"
check "chapter 1 starts with one unit" "$(here first 'C1 T1')" "nell 0,0"
check "four join at turn 2, one beside its taken tile" "$(here first 'C1 T2')" \
  "ash 8,6; ivo 0,2 lamp; nell 3,0; rory 0,4; wren 2,0"
check "one of them dies" "$(here first 'C1 T3')" "ivo 0,2 lamp; nell 3,0; rory 0,4; wren 2,0"
check "chapter 1 is won before two of them come" "$(said first '(END C0101 .*)')" "END C0101 cleared=true turn=3"
check "chapter 2: the free places leave those who come later" "$(here first 'C2 T1')" "dana 0,4; ivo 2,4 lamp; rory 2,2"
echo "-- the battle save of chapter 2, turn 1, resumed"
check "the same units" "$(here resumed 'C2 T1')" "dana 0,4; ivo 2,4 lamp; rory 2,2"
check "a member comes at turn 2 and can seize" "$(here resumed 'C2 T2')" "dana 0,4; ivo 2,4 lamp; nell 0,0 !; rory 2,2"
check "turn 3: a member, and those who joined at the end of chapter 1; the dead stay dead" "$(here resumed 'C2 T3')" \
  "dana 0,4; ivo 2,4 lamp; mara 6,0 knife; nell 0,0 !; olin 6,2; rory 2,2; wren 4,4"
check "chapter 2 is won with Seize" "$(said resumed '(END C0102 .*)')" "END C0102 cleared=true turn=3"
check "chapter 3: nobody can seize yet" "$(here resumed 'C3 T1')" "dana 0,4"
check "who joins at turn 2 can" "$(here resumed 'C3 T2')" "dana 0,4; pia 0,0 !"
check "chapter 3 is won with Seize" "$(said resumed '(END C0103 .*)')" "END C0103 cleared=true turn=2"
