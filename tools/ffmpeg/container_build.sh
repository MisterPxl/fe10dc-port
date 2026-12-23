#!/usr/bin/env bash
# Builds the packages' ffmpeg for Linux x86-64 and Windows x64 with docker on any machine:
# build/ffmpeg-linux and build/ffmpeg-windows (tools/ffmpeg/build.sh in Ubuntu 24.04 containers;
# the Linux one is an amd64 container, emulated and slower on an Arm machine).
#
#   tools/ffmpeg/container_build.sh [linux] [windows]      (default: both)
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
D="${FE10_DOCKER:-docker}"
build() {   # NAME PLATFORM PACKAGES ARGUMENTS
  local opt=(); [[ -n "$2" ]] && opt=(--platform "$2")
  "$D" build ${opt[@]+"${opt[@]}"} -t "fe10-ffmpeg-$1" - <<EOF
FROM ubuntu:24.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
    ca-certificates curl xz-utils make perl pkg-config file nasm gcc g++ libc6-dev $3 && rm -rf /var/lib/apt/lists/*
EOF
  "$D" run --rm ${opt[@]+"${opt[@]}"} -u "$(id -u):$(id -g)" -e HOME=/tmp -v "$ROOT:/src" -w /src "fe10-ffmpeg-$1" \
    tools/ffmpeg/build.sh -o "build/ffmpeg-$1" $4
}
for t in "${@:-linux windows}"; do
  for n in $t; do
    case "$n" in
      linux) build linux linux/amd64 "" "" ;;
      windows) build windows "" "gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64 binutils-mingw-w64-x86-64" --windows ;;
      *) sed -n '2,7p' "$0" >&2; exit 2 ;;
    esac
  done
done
