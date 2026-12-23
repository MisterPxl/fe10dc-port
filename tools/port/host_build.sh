#!/bin/sh
# P2: build fe10_host, the whole game linked natively (docs/port/P2_LINK.md).
#   tools/port/host_build.sh [--sanitize] [--aurora DIR] [-j N]
# --aurora DIR: P4 graphics build with Aurora (docs/port/P4_GFX.md), build dir build/port-gfx.
# Build dir: build/port-host (build/port-host-san with --sanitize). The compiler output
# (warnings) goes to <build>/build.log. Needs the MWCC build's asm split
# (build/RFEE01/asm, from `python3 configure.py && ninja`) for the data generator.
# FE10_BUILD_DIR: another build dir for --aurora (tools/linux/container_build.sh).
# Extra CMake arguments: $FE10_CMAKE_ARGS (e.g. FETCHCONTENT_SOURCE_DIR_<DEP>=... for offline builds).
# Run: <build>/fe10_host [orig/RFEE01/files]
set -e
cd "$(dirname "$0")/../.."
BUILD=build/port-host
FLAGS=
AURORA=
JOBS=12
while [ $# -gt 0 ]; do
    case "$1" in
        --sanitize) BUILD=build/port-host-san; FLAGS=-DFE10_SANITIZE=ON ;;
        --aurora) BUILD=${FE10_BUILD_DIR:-build/port-gfx}; AURORA=$(cd "$2" && pwd); shift ;;
        -j) JOBS=$2; shift ;;
        -j*) JOBS=${1#-j} ;;
        *) echo "usage: $0 [--sanitize] [--aurora DIR] [-j N]"; exit 2 ;;
    esac
    shift
done
[ -d build/RFEE01/asm ] || { echo "build/RFEE01/asm missing: run python3 configure.py && ninja first"; exit 2; }
mkdir -p "$BUILD"
python3 -I tools/port/host_sources.py --out "$BUILD/sources.cmake" -j "$JOBS"
cmake -S port -B "$BUILD" -G Ninja -DFE10_HOST=ON -DFE10_HOST_SOURCES_FILE="$PWD/$BUILD/sources.cmake" "-DFE10_AURORA_DIR=$AURORA" $FLAGS ${FE10_CMAKE_ARGS:-} >/dev/null
set +e
nice -n 10 ninja -C "$BUILD" -j "$JOBS" fe10_host > "$BUILD/build.log" 2>&1
rc=$?
set -e
grep -E "^(objects compiled|game functions|weakened|data:|stubs:)" "$BUILD/build.log" || true
printf 'warnings: %s, errors: %s (details in %s)\n' \
    "$(grep -c ' warning: ' "$BUILD/build.log" || true)" "$(grep -c ' error: ' "$BUILD/build.log" || true)" "$BUILD/build.log"
[ $rc -eq 0 ] && echo "built $BUILD/fe10_host" || { tail -30 "$BUILD/build.log"; echo "BUILD FAILED"; }
exit $rc
