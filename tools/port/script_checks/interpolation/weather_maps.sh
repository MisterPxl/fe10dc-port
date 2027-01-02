#!/bin/bash
# Test original terrain and weather flags in a temporary three-unit chapter.
# Usage: bash weather_maps.sh NEW_OUTPUT_DIR [MAP_NAME]
set -eu
. "$(dirname "$0")/../lib.sh"
out=$(abspath "${1:?choose a new output directory}")
mkdir "$out"
for map in ${2:-bmap0102 bmap0104 bmap0312 bmap0313 bmap0314 lmap09}; do
  wait_ticks=260
  case "$map" in
    # In the first cloud cycle the camera can be over a uniform patch.
    bmap0102|bmap0104) kind=1; wait_ticks=1890 ;;
    bmap0312) kind=2 ;;
    bmap0313) kind=4 ;;
    bmap0314) kind=7 ;;
    lmap09)   kind=9 ;;
    *) echo "Unknown weather fixture $map" >&2; exit 2 ;;
  esac
  dir="$out/$map"
  mkdir -p "$dir/user/nand"
  py - "$CHECKS" "$DISC" "$dir/mods/weather" "$map" <<'PY'
from pathlib import Path
import sys
sys.path.insert(0, sys.argv[1])
from chapter import Chapter, mod_json, opening, place_units
import mapdata

disc, mod, place = sys.argv[2:]
terrain = mapdata.open_file(str(Path(disc) / 'zmap' / place))
x, y = terrain.width // 2, terrain.height // 2
chapter = Chapter('C0101')
chapter.function('Startup')
chapter.function('Opening0', *opening(place))
chapter.save(mod)
place_units(disc, mod, place, (x, y), (x+1, y), (x+4, y))
mod_json(mod, 'weather')
PY
  printf '[mods]\nweather = on\n' > "$dir/user/settings.ini"
  cat > "$dir/bot" <<BOT
blinkpin 1
rngset 291 1110 1929
stirset 74565
wait 5830
need 0 40 17000
press 0x200 4 40
press 0x200 4 40
press 0x200 4 40
wait $wait_ticks
log MARK steady
shotrange 52
wait 90
log MARK move
shotrange 100
press 0x4 46 90
wait 60
quit
BOT
  (cd "$dir" && env FE10_USER_DIR="$dir/user" FE10_NAND_DIR="$dir/user/nand" FE10_MODS_DIR="$dir/mods" \
      FE10_FAST=1 FE10_OFFSCREEN=768x500 FE10_SHOT_DIR="$dir" FE10_BOT="$dir/bot" FE10_AUTOPRESS="$NEWGAME" \
      FE10_QUIT_FRAME=24500 FE10_RENDER_EVERY=8 FE10_TRACE_INTERPOLATE=1 FE10_INTERPOLATE=240 FE10_SHOT_WEATHER_AB=1 \
      "$HOST" --fe10-game-session "$DISC" > log 2>&1)
  py "$CHECKS/interpolation/weather.py" "$dir" --map-kind "$kind"
done
