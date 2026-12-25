#!/bin/bash
# Does a fight take place where the terrain of the attacked unit says (docs/formats/campaign.md, "Terrain")?
# usage: tools/port/script_checks/fights/check.sh OUT_DIR [GROUND...]
# One fight on each ground (make.py), six games at a time. The scene that the game reads must be that of the ground.
# Ground that is missing in a picture: the shaders of a scene seen for the first time are still being made. Run it again.
# Prints PASS/FAIL lines. Look at the pictures too (OUT_DIR/*/shot_*.ppm).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?OUT_DIR}"); HERE=$CHECKS/fights; shift
[[ -e $OUT ]] && { echo "$OUT exists: choose a new folder"; exit 1; }
TOOLS=$(dirname "$HOST"); EXE=; [[ -f $TOOLS/fe10_campaign_pack.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
cd "$ROOT"
ALL="plain:bg0001grd forest:bg0002wod mountain:bg0003clf cliff:bg0313clf river:bg0107grd bridge:bg0107grd marsh:bg0303grd
  desert:bg0404snd snow:bg0315grd village:bg0202twn town:bg0101twn rampart:bg0205wal hall:bg0111rom_a cave:bg0203cav_b
  :bushes:bg0002wod :shallows:bg0107grd :paved:bg0101twn"
play() {   # GROUND SCENE
  local out=$OUT/${1#:}
  mkdir -p "$out/user/nand"
  printf '[battle]\nanims = game\n' > "$out/user/settings.ini"
  py "$HERE/make.py" "$ROOT/sdk/campaigns/river-post-2" "$out/source" "$1"
  "$TOOLS/fe10_campaign_pack$EXE" "$out/source" "$DISC" "$out/package" > "$out/pack.log"
  "$TOOLS/fe10_campaign_build$EXE" "$out/source" "$DISC" "$out/built" > "$out/build.log"
  py "$CHECKS/campaign/verify.py" "$out/source" "$DISC" "$out/built/files" > "$out/verify.txt" || true
  env FE10_USER_DIR="$out/user" FE10_NAND_DIR="$out/user/nand" FE10_FAST=1 FE10_OFFSCREEN=1 FE10_SHOT_DIR="$out" \
    FE10_TRACE_DVD=1 FE10_BOT="$HERE/bot.txt" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME=40000 \
    "$HOST" --campaign "$out/package" "$DISC" > "$out/game.log" 2>&1 || echo "FAIL the game ($1): exit code $?"
  grep FAIL "$out/verify.txt" | sed "s/^FAIL/FAIL $1:/" || true
  local got
  got=$(sed -n '/MARK fight/,/MARK over/p' "$out/game.log" | grep -oiE 'DVD read zbg/[^/ ]+' | sed 's/.*zbg.//' | sort -u | tr '\n' ' ')
  if ! grep -q 'MARK over' "$out/game.log"; then echo "FAIL $1: the script did not go through"
  elif [[ $got == "$2 " ]]; then echo "PASS $1: $got"; else echo "FAIL $1: ${got:-nothing}, not $2"; fi
}
n=0
for pair in $ALL; do
  ground=${pair%:*}
  [[ $# == 0 || " $* " == *" $ground "* ]] || continue
  play "$ground" "${pair##*:}" &
  (( ++n % 6 )) || wait
done
wait
