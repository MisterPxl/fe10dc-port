#!/bin/bash
# Capture isolated native game sequences for tiles.py or cadence.py.
# Example: bash coverage.sh build/check-status status 240
set -e
. "$(dirname "$0")/../lib.sh"
out=$(abspath "${1:?choose a new output directory}")
scene=${2:?choose title, file, part, pan, dialogue, prompt, tutorial, mapfight, phase, prologue, walk, status, options, weather or forge}
rate=${3:-240}
if ! [[ "$rate" =~ ^(9[0-9]|1[0-9][0-9]|2[0-3][0-9]|240)$ ]]; then
  echo "Use a rate from 90 to 240." >&2
  exit 2
fi
size=768x500
args=()
case "$scene" in
  title)    range=3390,542 ;;
  part)     range=6000,260 ;;
  prompt)   range=20190,233 ;;
  mapfight) range=26010,430 ;;
  phase)    range=29120,405 ;;
  prologue) range=15860,13500 ;;
  file)     range=4600,455 ;;
  pan)      range=15900,810 ;;
  dialogue) range=16890,345 ;;
  tutorial) range=21500,420 ;;
  walk|status|options|weather|forge) range= ;;
  *) echo "Unknown scene $scene" >&2; exit 2 ;;
esac
mkdir "$out"
mkdir -p "$out/user/nand"
limit=36000
every=16
case "$scene" in
  title|part|prompt|mapfight|phase|prologue)
    # Low-resolution readbacks keep the four-minute route under 15 GB.
    size=384x250
    limit=$((${range%,*} + ${range#*,} + 120))
    printf 'blinkpin 1\nrngset 291 1110 1929\nwait 5830\nuntilmenu 0x100 70 4 Wait\nwait 140\nquit\n' > "$out/bot"
    if [[ $rate == 240 && $scene != prologue ]]; then
      export FE10_SHOT_EFFECTS_AB=1
      args=(--paired)
    fi
    ;;
  walk)
    # Share the exact move sequence with the state comparison.
    awk '/^blinkpin 1$/ {bot=1}
         bot && /^quit$/ {print "wait 220"; print; exit}
         bot {print}
         bot && /^log START_CURSOR$/ {print "shotrange 510"}' "$CHECKS/interpolation/check.sh" > "$out/bot"
    ;;
  options)
    sed -n '/^blinkpin 1$/,/^drawn 1$/p' "$CHECKS/interpolation/check.sh" > "$out/bot"
    printf 'wait 60\npick 0x800 Options\nwait 160\nlog MARK options\nshotrange 680\nwait 10\n' >> "$out/bot"
    for ((i=0; i<9; i++)); do echo 'press 0x1 4 36' >> "$out/bot"; done
    for ((i=0; i<5; i++)); do echo 'press 0x2 4 36' >> "$out/bot"; done
    printf 'press 0x200 4 160\nwait 100\nquit\n' >> "$out/bot"
    if [[ $rate == 240 ]]; then
      export FE10_SHOT_PANELS_AB=1
      args=(--paired)
    fi
    ;;
  status)
    sed -n '/^blinkpin 1$/,/^drawn 1$/p' "$CHECKS/interpolation/check.sh" > "$out/bot"
    cat >> "$out/bot" <<'BOT'
unit 6
wait 60
log MARK status
shotrange 300
press 0x600 5 100
press 0x10 4 80
press 0x4 4 50
press 0x200 4 120
quit
BOT
    ;;
  weather)
    # randStir is separate from the gameplay RNG. Seed before New Game
    # and again on the loaded map, then sample it between weather changes.
    awk '/^blinkpin 1$/ {bot=1}
         bot {print}
         /^rngset 291 / {print "stirset 74565"}
         /^rngset 4660 / {print "waitframe 30100"; print "stirset 4660"; print "stirlog"}
         /^drawn 1$/ {exit}' "$CHECKS/interpolation/check.sh" > "$out/bot"
    # Include all active map variants plus three controls that spawn no weather draws.
    for kind in 0 1 2 3 4 5 6 7 8 9 11 13; do
      printf 'weather %d\nwait 120\nlog MARK weather_%d\nshotrange 42\nwait 65\nstirlog\n' "$kind" "$kind" >> "$out/bot"
    done
    cat >> "$out/bot" <<'BOT'
weather 6
wait 120
log MARK weather_fade
shotrange 70
wait 6
weatherfade 255 0 400
wait 30
weatherfade 0 255 400
wait 60
weather 0
wait 60
stirlog
statedump after.fe10dump after
quit
BOT
    if [[ $rate == 240 ]]; then export FE10_SHOT_WEATHER_AB=1; fi
    ;;
  forge)
    limit=150000
    every=48
    sed '/^basemenu$/q' "$CHECKS/e3/bot.txt" > "$out/bot"
    cat >> "$out/bot" <<'BOT'
tutno 0
basepick Shop
wait 300
press 0x1 4 60
press 0x1 4 60
log MARK sell
shotrange 245
press 0x100 4 460
press 0x200 4 420
press 0x100 4 720
press 0x1 4 62
log MARK forge_enter
press 0x100 4 542
shot
log MARK type
shotrange 179
press 0x100 4 76
press 0x1 4 30
press 0x2 4 40
press 0x100 4 250
shot
log MARK weapon
shotrange 150
press 0x1 4 45
press 0x2 4 45
press 0x100 4 240
shot
log MARK options
shotrange 180
press 0x1 4 48
press 0x4 4 48
press 0x1 4 90
shot
wait 60
quit
BOT
    ;;
  *)
    # This route ends before the fourth unit menu. Stop after readbacks drain.
    limit=$((${range%,*} + ${range#*,} + 160))
    printf 'wait 5830\nuntilmenu 0x100 70 4 Wait\nquit\n' > "$out/bot"
    ;;
esac
capture() {
  local dir=$1 hz=$2
  (cd "$dir" && env FE10_USER_DIR="$dir/user" FE10_NAND_DIR="$dir/user/nand" FE10_FAST=1 FE10_OFFSCREEN="$size" \
      FE10_SHOT_DIR="$dir" FE10_BOT="$out/bot" FE10_AUTOPRESS="$NEWGAME" FE10_QUIT_FRAME="$limit" \
      FE10_SHOT_RANGE="$range" FE10_RENDER_EVERY="$every" FE10_TRACE_INTERPOLATE=1 FE10_INTERPOLATE="$hz" \
      "$HOST" "$DISC" > "$dir/log" 2>&1)
}
cd "$out"
capture "$out" "$rate"
if [[ -n $range ]]; then
  echo "${range%,*} ${range#*,}" > ranges.txt
else
  awk '/^fe10-bot: shotrange / {print $3,$5}' log > ranges.txt
  expected=1
  [[ $scene != forge ]] || expected=4
  if [[ $scene == weather ]]; then
    expected=13
    test "$(grep -c '^fe10-bot: weather .* applied' log)" -eq 14
    test "$(grep -c '^fe10-bot: weatherfade .* applied' log)" -eq 2
  fi
  test "$(wc -l < ranges.txt)" -eq "$expected" || { echo "Missing scene in $out/log" >&2; exit 1; }
fi
if [[ $scene == options ]]; then
  # The list advances 32 units in four steps. At a row boundary,
  # matching by ordinal used to move values sideways by up to 92 units.
  awk '/^menu:/ && $5 == 32 && $7 == 5 {
         if ($13 != 0 || $15 > 8 || $15 < -8) bad++
         if ($15 > 0) up++
         if ($15 < 0) down++
       }
       END {print "Options row deltas, up", up+0, "down", down+0, "invalid", bad+0
            exit !(up && down && !bad)}' log
fi
if [[ $scene == weather && $rate == 240 ]]; then
  # A second native process checks state and endpoints independently
  # of the paired readbacks from the interpolated process.
  # Check both clocks before comparing anything else. The tutorial
  # can consume another input cycle, and boot can offset the game's
  # counter from the bot by one tick. Rain uses the former modulo 4.
  origin() {
    awk '/^fe10-bot: menu Wait open / {menu=$NF; sub(/\)$/, "", menu)}
         /^fe10-bot: stir tick / && menu {print menu, $4; found=1; exit}
         END {if (!found) exit 1}' "$1"
  }
  marker=$(origin "$out/log")
  for attempt in 1 2 3; do
    mkdir -p "$out/native/user/nand"
    capture "$out/native" 0
    candidate=$(origin "$out/native/log")
    if [[ $candidate == "$marker" ]]; then break; fi
    echo "Unmatched menu frame and game tick in native run $attempt ($candidate vs $marker)" >&2
    mv "$out/native" "$out/unmatched-$attempt"
    if [[ $attempt == 3 ]]; then exit 1; fi
  done
  py "$CHECKS/interpolation/verify.py" "$out" --weather
  py "$CHECKS/interpolation/weather.py" "$out"
  exit
fi
while read -r start count; do
  end=$((start + count - 1))
  echo "$scene at $rate Hz, frames $start through $end"
  if [[ $rate == 240 ]]; then
    py "$CHECKS/interpolation/tiles.py" "$out" "$start" "$end" --csv "$out/motion-$start.csv" "${args[@]}"
  else
    py "$CHECKS/interpolation/cadence.py" "$out" "$rate" "$start" "$end"
  fi
done < ranges.txt
