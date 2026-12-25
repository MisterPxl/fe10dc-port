#!/usr/bin/env bash
# One-step build of the Linux x86-64 port from a fresh checkout (README.md "Linux",
# docs/port/LINUX.md).
#
#   tools/linux/build.sh DISC_IMAGE_OR_FOLDER [-o OUTPUT_DIR] [-j N]
#
# DISC_IMAGE_OR_FOLDER: your own Fire Emblem: Radiant Dawn disc (US, RFEE01, Rev 1), as an
# image (.wbfs/.iso/.rvz/...) or an extracted folder (with files/ and sys/). The build needs the
# game's main.dol: the port's data tables are generated from it at build time.
#
# Steps (each is skipped when already done):
#   1. orig/RFEE01      the extracted disc (image: dtk disc extract; folder: a symlink)
#   2. build/RFEE01     decomp configure + DOL split (python3 configure.py; ninja build/RFEE01/config.json)
#   3. deps/aurora      Aurora at the pinned commit + port/aurora-patches/*.patch
#   4. build/port-gfx   the game (tools/port/host_build.sh --aurora deps/aurora)
#   5. OUTPUT_DIR       dist/Radiant Dawn/: fe10_host, its libraries, a start script and a
#                       .desktop file (tools/linux/package.sh)
#
# Requirements: clang + lld (the port is built with clang, like on macOS and Windows), cmake,
# ninja, python3, git, pkg-config, the SDL3 development files and a Vulkan driver. If cmake is
# missing, it is installed into build/venv with pip (no root needed).
# Network: step 2 downloads decomp-toolkit (dtk) and nod from GitHub, step 3 clones Aurora, and Aurora's
# first CMake configure downloads its dependencies (Dawn/WebGPU prebuilt, imgui, fmt, Zydis, ...).
# Extra CMake arguments for step 4 can be passed in FE10_CMAKE_ARGS.
set -euo pipefail

AURORA_URL="https://github.com/encounter/aurora.git"
AURORA_COMMIT="f77492f74b0a81895511220bafa6bdc7e8bb9734"

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"
SRC=""
OUT="$ROOT/dist"
JOBS="$(nproc 2>/dev/null || echo 8)"
while (( $# )); do
  case "$1" in
    -o) OUT="$(realpath -m "$2")"; shift ;;
    -j) JOBS="$2"; shift ;;
    -h|--help) sed -n '2,26p' "$0"; exit 0 ;;
    -*) echo "unknown option $1" >&2; exit 2 ;;
    *) SRC="$(realpath -m "$1")" ;;
  esac
  shift
done

need() { command -v "$1" >/dev/null 2>&1 || { echo "error: $1 not found. Install it first: $2" >&2; exit 1; }; }
need python3 "your distribution's python3 package"
need ninja "ninja (Arch: ninja, Debian/Ubuntu: ninja-build, Fedora: ninja-build)"
need git "git"
need clang "clang (Arch: clang, Debian/Ubuntu: clang, Fedora: clang)"
need ld.lld "lld (Arch: lld, Debian/Ubuntu: lld, Fedora: lld)"
need pkg-config "pkg-config / pkgconf"
pkg-config --exists sdl3 2>/dev/null || echo "note: pkg-config finds no sdl3; Aurora will build SDL3 from source (Arch: sdl3, Debian/Ubuntu 25.04+: libsdl3-dev, Fedora: SDL3-devel)"

# cmake: the system one, else a private copy from PyPI in build/venv
if ! command -v cmake >/dev/null 2>&1; then
  if [[ ! -x build/venv/bin/cmake ]]; then
    echo "== cmake not found: installing it into build/venv (pip)"
    mkdir -p build
    python3 -m venv build/venv
    build/venv/bin/pip -q install cmake
  fi
  export PATH="$ROOT/build/venv/bin:$PATH"
fi
export CC="${CC:-clang}" CXX="${CXX:-clang++}"

DOL_SHA1="d1b8deabfec5a96bf38945665ffe203867612c1c"

# --- 1. game files ----------------------------------------------------------------------------
if [[ ! -f orig/RFEE01/sys/main.dol ]]; then
  [[ -n "$SRC" ]] || { echo "error: pass your disc image or extracted disc folder (see README.md)" >&2; exit 2; }
  mkdir -p orig
  if [[ -d "$SRC" ]]; then
    root="$SRC"
    for c in "$SRC" "$SRC/DATA" "$(dirname "$SRC")"; do
      [[ -f "$c/sys/main.dol" && -d "$c/files" ]] && { root="$c"; break; }
    done
    [[ -f "$root/sys/main.dol" ]] || { echo "error: $SRC has no sys/main.dol" >&2; exit 1; }
    echo "== 1. orig/RFEE01 -> $root"
    ln -sfn "$root" orig/RFEE01
  else
    echo "== 1. extracting $SRC to orig/RFEE01 (about 3 GB)"
    if [[ ! -x build/tools/dtk ]]; then
      DTK_TAG="$(sed -n 's/^config.dtk_tag = "\(.*\)"/\1/p' configure.py)"
      mkdir -p build/tools
      python3 tools/download_tool.py dtk build/tools/dtk --tag "$DTK_TAG"
    fi
    info="$(build/tools/dtk disc info "$SRC" 2>/dev/null || true)"
    [[ "$info" == *"Game ID: RFEE01"* ]] || { echo "error: $SRC is not the US version of Fire Emblem: Radiant Dawn (RFEE01)" >&2; exit 1; }
    rm -rf orig/RFEE01.partial
    build/tools/dtk disc extract -q "$SRC" orig/RFEE01.partial
    mv orig/RFEE01.partial orig/RFEE01
  fi
fi
sum="$(sha1sum orig/RFEE01/sys/main.dol | cut -d' ' -f1)"
if [[ "$sum" != "$DOL_SHA1" ]]; then
  echo "error: orig/RFEE01/sys/main.dol is not the US Rev 1 executable (SHA-1 $sum)." >&2
  echo "       Only Fire Emblem: Radiant Dawn US (RFEE01) revision 1 is supported." >&2
  exit 1
fi
echo "== 1. game files: orig/RFEE01 (main.dol = US Rev 1)"

# --- 2. decomp configure + DOL split ----------------------------------------------------------
if [[ ! -d build/RFEE01/asm ]]; then
  echo "== 2. configure + DOL split"
  python3 configure.py
  ninja build/RFEE01/config.json
fi
[[ -d build/RFEE01/asm ]] || { echo "error: the DOL split did not produce build/RFEE01/asm" >&2; exit 1; }
echo "== 2. DOL split: build/RFEE01/asm"

# --- the library that reads disc images -------------------------------------------------------
[[ -f build/tools/nod/libnod.so ]] || python3 -I tools/port/fetch_nod.py

# --- 3. Aurora ----------------------------------------------------------------------------------
A="deps/aurora"
aurora_ok() {
  [[ -d "$A/.git" ]] || return 1
  [[ "$(git -C "$A" rev-parse HEAD 2>/dev/null)" == "$AURORA_COMMIT" ]] || return 1
  local p
  for p in port/aurora-patches/*.patch; do
    git -C "$A" apply -R --check "$ROOT/$p" >/dev/null 2>&1 || { echo "   $(basename "$p") is not applied"; return 1; }
  done
  return 0
}
if ! aurora_ok; then
  echo "== 3. Aurora $AURORA_COMMIT + patches"
  if [[ ! -d "$A/.git" ]]; then
    mkdir -p deps
    git init -q "$A"
    git -C "$A" remote add origin "${FE10_AURORA_URL:-$AURORA_URL}"
  fi
  git -C "$A" cat-file -e "$AURORA_COMMIT^{commit}" 2>/dev/null || git -C "$A" fetch -q --depth 1 origin "$AURORA_COMMIT"
  git -C "$A" checkout -q --force "$AURORA_COMMIT"
  git -C "$A" reset -q --hard
  git -C "$A" clean -q -fd
  for p in port/aurora-patches/*.patch; do
    git -C "$A" apply "$ROOT/$p"
    echo "   applied $(basename "$p")"
  done
  aurora_ok || { echo "error: Aurora patches could not be applied" >&2; exit 1; }
fi
echo "== 3. Aurora: $A"

# --- 4. the game ----------------------------------------------------------------------------------
echo "== 4. building the game (several minutes on the first run)"
FE10_CMAKE_ARGS="-DCMAKE_C_COMPILER=$CC -DCMAKE_CXX_COMPILER=$CXX -DCMAKE_BUILD_TYPE=Release ${FE10_CMAKE_ARGS:-}" \
  tools/port/host_build.sh --aurora "$A" -j "$JOBS"

# --- 5. the package --------------------------------------------------------------------------------
echo "== 5. dist folder"
tools/linux/package.sh -o "$OUT"
echo
echo "Done. Start \"$OUT/Radiant Dawn/radiant-dawn\", or install the desktop entry:"
echo "  tools/linux/install_desktop.sh"
