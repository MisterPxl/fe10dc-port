#!/bin/bash
# walk2.sh NAME MODE LIST SUFFIX W:H S : walk film from the side (big), front and back (small, their middle S), one picture per variant as on the reviewer's PoR page (560x648)
cd "$(dirname "$0")"; IFS=: read w h <<< "$5"
HOST=build/port-gfx/still2/fe10_host RES=5120x3840 CROP=5120,3840,$w,$h DIRS=90:1:0:31.3:35.5,0:0:1:33:37.5,180:0:-1:33:37.5 ./run.sh "$1" "$2" "$3" film; rc=$?
S=runs/$1/shots; export S s=$6 suf=$4
enc(){ q="-framerate 30 -i"; ffmpeg -nostdin -loglevel error -y $q "$S/$1_w0_%03d.ppm" $q "$S/$1_w1_%03d.ppm" $q "$S/$1_w2_%03d.ppm" -filter_complex "[0]scale=560:432:flags=area[a];[1]crop=iw*$s:ih*$s:(iw-ow)/2:(ih-oh)*.3,scale=280:216:flags=area[b];[2]crop=iw*$s:ih*$s:(iw-ow)/2:(ih-oh)*.3,scale=280:216:flags=area[c];[b][c]hstack[d];[a][d]vstack,format=yuv420p" -c:v libx264 -preset fast -crf 14 "out/w2/$1$suf.mp4"; }; export -f enc
awk '{print $1}' "$3" | xargs -P 3 -I@ bash -c 'enc @'
ok=1; for i in $(awk '{print $1}' "$3"); do n=$(ls $S/${i}_w0_* | wc -l); m=$(ls $S/${i}_w2_* | wc -l); [ -s out/w2/$i$4.mp4 ] && [ $n = $m ] && [ $n -gt 5 ] || { ok=; echo "BAD $4 $i $n $m"; }; done
[ -n "$ok" ] && rm -f $S/*.ppm; exit $rc
