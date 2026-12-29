#!/bin/bash
# idle.sh NAME MODE LIST SUFFIX: film of the standing motion, one MP4 per form (with weapon | without), then the raw frames go
cd "$(dirname "$0")"; mkdir -p out/id
HOST=build/port-gfx/still2/fe10_host FILM=130,3 DIRS=30:0:0:33:37.5 CROP=${ICROP:-2560,1920,800,860} FE10_LINEUP_FILM_STAND=1 ./run.sh "$1" "$2" "$3" film; rc=$?
python3 idle.py "$1" "$4" "$3" && rm -f runs/$1/shots/*.ppm; exit $rc
