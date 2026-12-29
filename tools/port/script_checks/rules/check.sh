#!/bin/bash
# Do the rules of the mod menu do what they say (port/rvl-extra/gameplay.cpp)? The same chapter twice, with and without them, then the
# first strike on Hard with and without its helps, and once with the hero who falls.
# usage: tools/port/script_checks/rules/check.sh OUT_DIR
# Prints PASS/FAIL lines. Pictures in OUT_DIR/*/shot_*.ppm.
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/rules
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_build.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
mkdir -p "$OUT"
for kind in usual lord; do
  py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/$kind.source" $([[ $kind == usual ]] || echo "$kind")
  "$TOOLS/fe10_campaign_pack$EXE" "$OUT/$kind.source" "$DISC" "$OUT/$kind.package" > "$OUT/$kind.log"
done
play() {  # NAME, SCRIPT of the bot, then the lines of [rules]
  local home=$OUT/$1 start=$NEWGAME kind=usual content
  [[ $2 != lord ]] || kind=lord
  content=$(sed -nE 's/^content (.{16}).*/\1/p' "$OUT/$kind.log")
  # In the window with the difficulty one step back from Easy is Hard.
  [[ $2 != hard ]] || start="$NEWGAME,5600:0x8:5,5900:0x100:5"
  mkdir -p "$home/user/nand" "$home/user/campaigns/river-post/saves/$content-1/mods"
  cp -R "$HERE/watch" "$home/user/campaigns/river-post/saves/$content-1/mods/"
  { printf '[mods]\nwatch = on\n[rules]\n'; printf '%s\n' "${@:3}"; } > "$home/user/settings.ini"
  env FE10_USER_DIR="$home/user" FE10_NAND_DIR="$home/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$home" \
    FE10_BOT="$HERE/$2.txt" FE10_AUTOPRESS="$start" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$OUT/$kind.package" "$DISC" > "$home/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
}
play off bot & play on bot 'casual = on' 'levelups = none' 'exp = 5' 'weapon_exp = 5' 'weapon_uses = unlimited' 'bow_range = none' &
play hard hard & play helps hard 'hard_triangle = on' 'hard_affinity = on' 'hard_ranges = on' & play lord lord 'casual = on' & wait
said() { tr -d '\r' < "$OUT/$1/game.log" | sed -nE "s/.*mod 'watch' info: (.*)/\1/p" | grep -E "$2" | tail -1; }
value() { sed -nE "s/.* $2=(-?[0-9]+).*/\1/p" <<< "$1"; }
check() { if [[ $2 == 1 ]]; then echo "PASS $1 ($3)"; else echo "FAIL $1: ${3:-nothing}"; fi; }
compare() { check "$1" "$(( $4 ))" "$2 -> $3"; }
a=$(said off '^C1 nell'); b=$(said on '^C1 nell')
compare "weapons wear out" "$(value "$a" uses)" "$(value "$b" uses)" "$(value "$a" uses) < 40 && $(value "$b" uses) == 40"
a=$(value "$(said off '^C1 olin')" exp); b=$(value "$(said on '^C1 olin')" exp)
compare "EXP x5" "$a" "$b" "$a > 0 && $b == ($a * 5 > 100 ? 100 : $a * 5)"
a=$(value "$(said off '^C1 wren level=5')" gains); b=$(value "$(said on '^C1 wren level=5')" gains)
compare "a level-up without gains" "$a" "$b" "$a > 0 && $b == 0"
a=$(value "$(said off 'HIT unit=3')" hit); b=$(value "$(said on 'HIT unit=3')" hit)
compare "a bow at range 3" "$a" "$b" "$b == $a + 30"
rank() { sed -nE 's/.*peek 1 0x2d4: ([0-9a-f]{2}).*/\1/p' "$OUT/$1/game.log" | tail -1; }
a=$(( 0x$(rank off) - 0x1f )); b=$(( 0x$(rank on) - 0x1f ))
compare "weapon EXP x5" "$a" "$b" "$a > 0 && $b == $a * 5"
a=$(said off 'ARMY C2 .'); b=$(said on 'ARMY C2 .')
check "who falls is gone, or back with Casual" "$([[ $a == 'ARMY C2 nell olin wren' && $b == 'ARMY C2 nell olin rory wren' ]] && echo 1)" "$a -> $b"
a=$(grep -c "info: TRIANGLE" "$OUT/hard/game.log" || true); b=$(grep -c "info: TRIANGLE" "$OUT/helps/game.log" || true)
compare "the weapon triangle on Hard" "$a" "$b" "$a == 0 && $b > 0"
marked() { local f; f=$(sed -nE 's/.*unit +5 side 1 .*flags 0x([0-9a-f]+) .*/\1/p' "$OUT/$1/game.log" | tail -1); [[ -n $f ]] && echo $(( (0x$f >> 11) & 1 )); }
a=$(marked hard); b=$(marked helps); compare "the range of an enemy on Hard" "$a" "$b" "$a == 0 && $b == 1"
fallen=$(sed -nE 's/.*unit +1 (side [0-9]) .* (hp [0-9]+) .*/\1 \2/p' "$OUT/lord/game.log" | tail -1)
check "a hero who falls still ends the game" "$([[ $fallen == 'side 6 hp 0' && -z $(said lord '^ARMY C2 .') ]] && echo 1)" "$fallen"
