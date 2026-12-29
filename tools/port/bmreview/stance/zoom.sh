#!/bin/bash
# zoom.sh OUT ID START STEP COUNT [CROP] : consecutive pictures large, original over mod
cd "$(dirname "$0")"; T=$(mktemp -d); C=${6:-460:420:100:130}; for m in A M; do ffmpeg -nostdin -loglevel error -y -i out/atk/$2$m.mp4 -vf "select='gte(n,$3)*not(mod(n-$3,$4))',crop=$C,scale=420:-1,tile=$5x1" -frames:v 1 -fps_mode vfr $T/$m.png; done; ffmpeg -nostdin -loglevel error -y -i $T/A.png -i $T/M.png -filter_complex vstack "$1"; rm -r $T
