#!/bin/bash
# sh2.sh OUT.png FILE... : contact sheet, 12 pictures of each film in a row
cd "$(dirname "$0")"; o=$1; shift; T=$(mktemp -d); i=0
for f in "$@"; do n=$(ffprobe -v error -count_packets -select_streams v -show_entries stream=nb_read_packets -of csv=p=0 out/atk/$f.mp4); ffmpeg -nostdin -loglevel error -y -i out/atk/$f.mp4 -vf "select='lt(mod(n*12,$n),12)',crop=${CR:-iw:ih:0:0},scale=${SW:-230}:-1,tile=12x1" -frames:v 1 -fps_mode vfr $T/$i.png; i=$((i+1)); done
ffmpeg -nostdin -loglevel error -y -start_number 0 -i $T/%d.png -vf tile=1x$i -frames:v 1 "$o"; rm -r "$T"
