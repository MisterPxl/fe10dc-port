#!/bin/bash
# enc.sh RUN SUFFIX ID
S=runs/$1/shots; i=$3
case " $(cat big.ids) " in *" $i "*) c=800:860:0:0;; *) case " $(cat mid.ids) " in *" $i "*) c=720:775:35:35;; *) c=530:570:125:115;; esac;; esac
ffmpeg -nostdin -loglevel error -y -framerate 30 -i "$S/${i}_w0_%03d.ppm" -framerate 30 -i "$S/${i}_w1_%03d.ppm" -filter_complex "[0]crop=$c,scale=446:480:flags=lanczos[a];[1]crop=$c,scale=446:480:flags=lanczos[b];[a][b]hstack,format=yuv420p" -c:v libx264 -preset slow -crf 25 -movflags +faststart "out/mv/$i$2.mp4"
