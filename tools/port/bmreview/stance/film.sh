#!/bin/bash
# film.sh NAME MODE LIST SUFFIX: film run, then one MP4 per id (both views side by side), then the raw frames go
cd "$(dirname "$0")"; mkdir -p out/mv
CROP=2560,1920,800,860 ./run.sh "$1" "$2" "$3" film; rc=$?
S=runs/$1/shots
ls $S | sed 's/_.*//' | sort -u | xargs -P 3 -n 1 ./enc.sh "$1" "$4"
ok=1; for i in $(awk '{print $1}' "$3"); do n=$(ls $S | grep -c "^${i}_w0_"); m=$(ls $S | grep -c "^${i}_w1_"); echo "$4 $i $n $m"; [ -s out/mv/$i$4.mp4 ] || ok=; done >> film.cnt
[ -n "$ok" ] && rm -f $S/*.ppm; exit $rc
