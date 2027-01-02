#!/bin/bash
# Compare two native runs of the River Post duel. Usage: battle.sh OUT [120|240] [sword|light|rider|pegasus]
# Optional FE10_SHOT_RANGE=9370,510 captures the fight (allow 8 GB of disk).
set -e
. "$(dirname "$0")/../lib.sh"
OUT=$(abspath "${1:?choose a new output directory}")
rate=${2:-120}
attack=${3:-sword}
verify=()
case "$attack" in
  sword) ground=plain ;;
  light) ground=hall ;;
  rider|pegasus) ground=plain; verify=(--mounted) ;;
  *) echo "Expected sword, light, rider or pegasus" >&2; exit 2 ;;
esac
case "$rate" in 120) phases=2 ;; 240) phases=123 ;; *) echo "Expected 120 or 240" >&2; exit 2 ;; esac
mkdir "$OUT"
cd "$ROOT"
TOOLS=$(dirname "$HOST"); EXE=
[[ -f $TOOLS/fe10_campaign_pack.exe || -f $TOOLS/editor/fe10_campaign_pack.exe ]] && EXE=.exe
[[ -f $TOOLS/fe10_campaign_pack$EXE ]] || TOOLS=$TOOLS/editor
py "$CHECKS/fights/make.py" "$ROOT/sdk/campaigns/river-post-2" "$OUT/source" "$ground" "$attack"
"$TOOLS/fe10_campaign_pack$EXE" "$OUT/source" "$DISC" "$OUT/package" > "$OUT/pack.log"
for mode in 1 0; do
  dir="$OUT/$mode"
  hz=$((rate * mode))
  mkdir -p "$dir/user/nand"
  printf '[battle]\nanims = game\n' > "$dir/user/settings.ini"
  awk 'BEGIN {print "rngset 291 1110 1929"}
       /MARK fight/ {print "rngset 4660 22136 39612"}
       /MARK over/ {print "dump"; print "statedump after.fe10dump after"}
       /^shot$/ {print "log MARK pose"; next}
       {print}' "$CHECKS/fights/bot.txt" > "$dir/bot.txt"
  (cd "$dir" && env FE10_INTERPOLATE=$hz FE10_TRACE_INTERPOLATE=1 FE10_FAST=1 FE10_OFFSCREEN=1280x832 \
    FE10_USER_DIR="$dir/user" FE10_NAND_DIR="$dir/user/nand" FE10_AUTOPRESS="$NEWGAME" \
    FE10_BOT="$dir/bot.txt" FE10_SHOT_DIR="$dir" FE10_QUIT_FRAME=12500 \
    "$HOST" --campaign "$OUT/package" "$DISC" > "$dir/game.log" 2>&1)
  grep 'MARK over' "$dir/game.log"
  test -s "$dir/after.fe10dump"
done
awk -v phases="$phases" '/^socket:/ {s[$3]++}
     /^pose:/ && $5==2 && $7>=4 && s[$3]>=2 {seen[$3]=seen[$3] $9}
     END {for (f in seen) {if (seen[f]!=phases) exit 1; ++n}
          print "Intervals with all poses, two skins and both sockets:",n; exit !(n>0)}' "$OUT/1/game.log"
if [[ "$attack" == light && ${FE10_INTERPOLATE_EFFECTS:-1} != 0 ]]; then
  awk '/^effects:/ && $5>0 && $7>0 && $9>0 && $13>0 {++n}
       END {print "Intervals with particles, ribbons, materials and new effects:",n; exit !(n>0)}' "$OUT/1/game.log"
fi
py "$CHECKS/interpolation/verify.py" "$OUT" "${verify[@]}"
