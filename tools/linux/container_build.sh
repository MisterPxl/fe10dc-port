#!/usr/bin/env bash
# Builds the Linux package in an Ubuntu 24.04 container (glibc 2.39), so that the AppImage also
# runs on older distributions than the build machine's (Ubuntu 24.04+, Debian 13, Fedora 40+,
# SteamOS 3.6+, current Arch). Older bases (FE10_UBUNTU=22.04) do not link: Aurora's prebuilt Dawn
# needs glibc 2.38 and GCC 13's libstdc++ (building Dawn from source would lift that). Needs docker
# (or podman: FE10_DOCKER=podman). Steps 1-3 of tools/linux/build.sh (disc, DOL split, Aurora) must
# be done on the host first; the container builds into build/port-u22 and packages into
# dist/u22 (tools/linux/package.sh -o dist/u22 ...; extra arguments are passed on, e.g. --appimage).
#
#   tools/linux/container_build.sh [package.sh arguments]
#
# Downloads once: the ubuntu:22.04 image, the packages below and clang 20 from apt.llvm.org
# (about 1 GB in the local image fe10-linux-build).
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
D="${FE10_DOCKER:-docker}"
PARENT="$(dirname "$ROOT")"   # mounted at the same path: mod links and --icon may point next to the checkout
UBU="${FE10_UBUNTU:-24.04}"
IMG=fe10-linux-build:$UBU
[[ -d "$ROOT/build/RFEE01/asm" && -d "$ROOT/deps/aurora/.git" ]] || { echo "error: run tools/linux/build.sh first (steps 1-3)" >&2; exit 1; }
"$ROOT/tools/port/check_aurora.sh" "$ROOT/deps/aurora" || { echo "error: deps/aurora does not have all patches: run tools/linux/build.sh, it patches it again" >&2; exit 1; }
[[ -f "$ROOT/build/tools/nod/libnod.so" ]] || python3 -I "$ROOT/tools/port/fetch_nod.py"   # checkouts from before the disc image reader
if ! "$D" image inspect "$IMG" >/dev/null 2>&1 || ! "$D" run --rm "$IMG" sh -c '! dpkg -s libsqlite3-dev >/dev/null 2>&1 && command -v desktop-file-validate >/dev/null && command -v patchelf >/dev/null && command -v nasm >/dev/null && python3 -c "import numpy, cairosvg"'; then
  "$D" build --build-arg UBU="$UBU" -t "$IMG" - <<'EOF'
ARG UBU
FROM ubuntu:${UBU}
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates curl gnupg lsb-release software-properties-common git ninja-build python3 python3-venv python3-pip \
    pkg-config build-essential g++-12 libstdc++-12-dev file binutils desktop-file-utils patchelf libcairo2 nasm mingw-w64 \
    libpng-dev libfreetype-dev libzstd-dev zlib1g-dev libbz2-dev libbrotli-dev libsqlite3-dev \
    libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev libxss-dev libxtst-dev libxkbcommon-dev \
    libwayland-dev wayland-protocols libdecor-0-dev libegl-dev libgl-dev libvulkan-dev libdrm-dev libgbm-dev \
    libasound2-dev libpulse-dev libpipewire-0.3-dev libudev-dev libdbus-1-dev libibus-1.0-dev \
 && curl -fsSL https://apt.llvm.org/llvm.sh -o /tmp/llvm.sh && bash /tmp/llvm.sh 20 \
 && ln -sf /usr/bin/clang-20 /usr/local/bin/clang && ln -sf /usr/bin/clang++-20 /usr/local/bin/clang++ \
 && ln -sf /usr/bin/ld.lld-20 /usr/local/bin/ld.lld && ln -sf /usr/bin/llvm-nm-20 /usr/local/bin/llvm-nm \
 && ln -sf /usr/bin/llvm-objcopy-20 /usr/local/bin/llvm-objcopy \
 && python3 -m pip install --no-cache-dir --break-system-packages cmake pillow numpy cairosvg \
 && rm -rf /var/lib/apt/lists/*
# an old SQLite (22.04: 3.37) lacks sqlite3_filename: without the package Aurora fetches its own copy
RUN apt-get remove -y libsqlite3-dev
EOF
fi
"$D" run --rm -u "$(id -u):$(id -g)" -e HOME=/tmp -e FE10_AURORA_UNCHECKED -v "$PARENT:$PARENT" -w "$ROOT" "$IMG" bash -c '
  set -e
  export CC=clang CXX=clang++ FE10_BUILD_DIR=build/port-u22
  FE10_CMAKE_ARGS="-DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Release -DAURORA_SDL3_PROVIDER=vendor -DAURORA_SDL3_LINKAGE=shared -DCMAKE_SKIP_BUILD_RPATH=ON" \
    tools/port/host_build.sh --aurora deps/aurora -j "$(nproc)"
'
"$D" run --rm -u "$(id -u):$(id -g)" -e HOME=/tmp -e FE10_HOST_HOME="$HOME" -v "$PARENT:$PARENT" -w "$ROOT" "$IMG" bash -c '
  FE10_EXE=build/port-u22/fe10_host FE10_LIB_PATH=build/port-u22/_deps/sdl-build tools/linux/package.sh -o dist/u22 "$@"' _ "$@"
