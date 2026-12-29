#!/bin/zsh
# Builds "Radiant Dawn.app" from the game binary (docs/port/MAC_APP.md).
#
#   tools/macos/make_app.sh [-r] [-o OUTPUT_DIR] [-b FE10_HOST] [-d DTK] [-p PIPELINE_DB]
#     -o  where the app goes (default <checkout>/dist)
#     -b  game binary (default <checkout>/build/port-gfx/fe10_host)
#     -p  optional local Aurora pipeline_cache.db to seed a cold start
#     -d  decomp-toolkit binary to bundle for the first-start disc extraction
#         (default <checkout>/build/tools/dtk)
#     -r  release (docs/port/RELEASE.md): refuses a build with embedded game data, strips the
#         debug map, bundles the mod builder (Python + Pillow + numpy, the scripts, pre-rendered
#         button glyphs), runs check_release.py and check_paths.py on the whole app and makes
#         dist/ferd-macOS-arm64.dmg. Inputs (environment):
#           FE10_RELEASE_PYTHON  python-build-standalone "install_only" CPython 3.11,
#                                aarch64-apple-darwin: unpacked folder or .tar.gz; unset: the
#                                pinned archive below is downloaded and its SHA-256 checked
#           FE10_RELEASE_SITE    site-packages with Pillow and numpy for it; unset: pip
#           FE10_RELEASE_FFMPEG  folder made by tools/ffmpeg/build.sh (ffmpeg, LICENSE.txt); unset:
#                                build/ffmpeg, built when it is missing
#
# The bundle holds no disc files: on its first start the app asks for your own disc image or
# extracted disc (port/rvl-extra/gamesetup.cpp) and keeps everything it writes in
# ~/Library/Application Support/Radiant Dawn.
#   Contents/MacOS/fe10_host      the game
#   Contents/Helpers/dtk          decomp-toolkit (the launcher extracts disc images)
#   Contents/Frameworks/libnod.dylib  nod (plays from a disc image)
#   Contents/Frameworks/*.dylib   Homebrew libraries (SDL3, libpng, ...), see bundle_dylibs.py
#   Contents/Resources/AppIcon.icns  launcher portrait
#
# The game binary holds no bytes of the game: it reads them from the player's main.dol at start
# (docs/port/RELEASE.md). A build with FE10_DATA_EMBED=1 does hold them: never share that one.
set -euo pipefail

HERE="${0:A:h}"
ROOT="${HERE:h:h}"
OUT="$ROOT/dist"
BIN="$ROOT/build/port-gfx/fe10_host"
DTK="$ROOT/build/tools/dtk"
SEED=""
NOD="$ROOT/build/tools/nod/libnod.dylib"
RELEASE=0
# pinned mod-builder Python (python-build-standalone) and packages, used when FE10_RELEASE_PYTHON /
# FE10_RELEASE_SITE are not given (the same as the Path of Radiance port's release)
PBS_URL="https://github.com/astral-sh/python-build-standalone/releases/download/20260901/cpython-3.11.16+20260901-aarch64-apple-darwin-install_only.tar.gz"
PBS_SHA256="${PBS_SHA256:-50424fa409e8ae84b82a3052522f64695b47dff2158b70bb7358e0ebd6c085c9}"   # SHA256SUMS of release 20260901
PIP_PKGS=(pillow==13.0.0 numpy==2.4.6)
while getopts "o:b:d:p:r" opt; do
  case $opt in
    r) RELEASE=1 ;;
    o) OUT="${OPTARG:A}" ;;
    b) BIN="${OPTARG:A}" ;;
    p) SEED="${OPTARG:A}" ;;
    d) DTK="${OPTARG:A}" ;;
    *) sed -n '2,34p' "$0" >&2; exit 2 ;;
  esac
done

NAME="Radiant Dawn"
APP="$OUT/$NAME.app"
BUNDLE_ID="local.fe10port.radiantdawn"

[[ -x "$BIN" ]] || { echo "error: no game binary at $BIN (build it first: tools/macos/build.sh)" >&2; exit 1; }
[[ -x "$DTK" ]] || { echo "error: no dtk at $DTK (python3 configure.py && ninja build/tools/dtk)" >&2; exit 1; }
[[ -f "$NOD" ]] || { echo "error: no libnod.dylib at $NOD (python3 tools/port/fetch_nod.py)" >&2; exit 1; }
[[ "$APP" == */"$NAME.app" ]] || { echo "error: refusing to replace $APP" >&2; exit 1; }

if (( RELEASE )); then
  # an installed game refuses a package whose program has another number (docs/port/UPDATE.md)
  [[ "$("$BIN" --fe10-version)" == "$(<"$ROOT/port/version.txt")" ]] || { echo "error: $BIN is not version $(<"$ROOT/port/version.txt")" >&2; exit 1; }
  # a release holds no game data: the build must read it from the player's main.dol
  [[ -n "$(nm "$BIN" | grep ' _fe10_dol_ops$')" ]] || { echo "error: $BIN has no data-from-disc ops" >&2; exit 1; }
  grep -q 'fe10_dol_nops = 0;' "${BIN:h}/hostgen/host_data.c" 2>/dev/null &&
    { echo "error: $BIN was built with FE10_DATA_EMBED=1" >&2; exit 1; }
fi

mkdir -p "$OUT"
TMP="$(mktemp -d "$OUT/.radiant-dawn-build.XXXXXX")"
trap 'rm -rf "$TMP"' EXIT
B="$TMP/$NAME.app/Contents"
mkdir -p "$B/MacOS" "$B/Helpers" "$B/Resources" "$B/Frameworks"

# --- binary, disc tool, libraries ---------------------------------------------------------
cp "$BIN" "$B/MacOS/fe10_host"
cp "$DTK" "$B/Helpers/dtk"
chmod 755 "$B/MacOS/fe10_host" "$B/Helpers/dtk"
/usr/bin/python3 -I "$HERE/bundle_dylibs.py" "$B" "$B/MacOS/fe10_host"
cp "$NOD" "$B/Frameworks/libnod.dylib"   # loaded at run time (disc_image.cpp)
chmod 755 "$B/Frameworks/libnod.dylib"
if [[ -n "$SEED" ]]; then
  /usr/bin/python3 -I "$ROOT/tools/port/pipeline_seed.py" "$SEED" "$B/Resources/initial_pipeline_cache.db"
fi
# release: no debug map (it names every object file with the build machine's folders); the
# symbol table stays for the crash report
(( RELEASE )) && /usr/bin/strip -S "$B/MacOS/fe10_host"
cp "$ROOT/LICENSE" "$B/Resources/LICENSE.txt"
cp "$ROOT/port/ui/RmlUi-LICENSE.txt" "$B/Resources/"
cp "$ROOT/port/mods/Luau-LICENSE.txt" "$B/Resources/"
cp "$HERE/THIRD_PARTY.txt" "$B/Resources/THIRD_PARTY.txt"

# --- release: the mod builder (docs/port/RELEASE.md) ------------------------------------------
if (( RELEASE )); then
  MB="$B/Resources/modbuilder"
  mkdir -p "$MB/tools/mods/button_icons" "$MB/tools/formats"
  PYSRC="${FE10_RELEASE_PYTHON:-}"
  if [[ -z "$PYSRC" ]]; then
    PYSRC="$TMP/python.tar.gz"
    curl -fsSL -o "$PYSRC" "$PBS_URL"
    [[ "$(shasum -a 256 "$PYSRC" | cut -d' ' -f1)" == "$PBS_SHA256" ]] || { echo "error: SHA-256 of $PBS_URL differs" >&2; exit 1; }
  fi
  if [[ -f "$PYSRC" ]]; then tar -xzf "$PYSRC" -C "$MB"; else ditto "$PYSRC" "$MB/python"; fi
  PYB="$MB/python/bin/python3"
  [[ -x "$PYB" ]] && PYTHONDONTWRITEBYTECODE=1 "$PYB" -I -c 'import sys; assert sys.version_info[:2] == (3, 11)' ||
    { echo "error: no CPython 3.11 at $PYB" >&2; exit 1; }
  rm -rf "$MB/python/include" "$MB/python/share" "$MB/python/lib/pkgconfig" "$MB/python/lib/itcl"* "$MB/python/lib/tcl"* "$MB/python/lib/tk"* \
         "$MB/python/lib"/lib{tcl,tk}*.dylib(N) "$MB/python/lib"/libtcl9tk*.dylib(N)
  PYLIB="$MB/python/lib/python3.11"
  rm -rf "$PYLIB/test" "$PYLIB/idlelib" "$PYLIB/tkinter" "$PYLIB/turtledemo" "$PYLIB/lib2to3" "$PYLIB/ensurepip" \
         "$PYLIB"/lib-dynload/_tkinter* "$PYLIB"/config-3.11-darwin
  SITE="$PYLIB/site-packages"
  if [[ -n "${FE10_RELEASE_SITE:-}" ]]; then
    for f in "$FE10_RELEASE_SITE"/{PIL,numpy,numpy.libs,pillow-*.dist-info,numpy-*.dist-info}(N); do ditto "$f" "$SITE/${f:t}"; done
  else
    PYTHONDONTWRITEBYTECODE=1 "$PYB" -m pip install -q --disable-pip-version-check --no-cache-dir --only-binary=:all: --target "$SITE" "${PIP_PKGS[@]}"
  fi
  rm -rf "$SITE"/pip "$SITE"/pip-*.dist-info "$SITE"/bin   # bin/: console scripts with this machine's path
  PYTHONDONTWRITEBYTECODE=1 "$PYB" -I -c 'import PIL.Image, numpy, sys; print("  mod builder Python:", sys.version.split()[0], "Pillow", PIL.__version__, "numpy", numpy.__version__)'
  # scripts: everything build_all.py runs (tools/mods, its button_icons and the format readers)
  # and the updater (app_update.py)
  cp "$ROOT"/tools/mods/*.py "$ROOT"/tools/mods/*.json "$ROOT/tools/mods/mod_versions.tsv" "$MB/tools/mods/"
  cp "$ROOT"/tools/mods/button_icons/{build_button_icons.py,mapping.tsv,styles.tsv,LICENSE.txt,README.md} "$MB/tools/mods/button_icons/"
  ditto "$ROOT/tools/mods/button_icons/glyphs" "$MB/tools/mods/button_icons/glyphs"
  cp "$ROOT"/tools/formats/*.py "$MB/tools/formats/"
  # button glyphs (Kenney Input Prompts, CC0) pre-rendered to PNG: no SVG renderer on the player's Mac
  ditto "$ROOT/tools/mods/button_icons/kenney" "$MB/glyphs"
  GPY="${FE10_GLYPH_PYTHON:-$ROOT/build/venv/bin/python3}"
  DYLD_FALLBACK_LIBRARY_PATH=/opt/homebrew/lib:/usr/local/lib PYTHONDONTWRITEBYTECODE=1 \
    "$GPY" "$ROOT/tools/mods/button_icons/prerender.py" "$MB/glyphs" "$MB/tools/mods/button_icons/glyphs" ||
    { echo "error: glyphs not pre-rendered (needs a Python with cairosvg: tools/macos/make_mods.sh --venv-only, brew install cairo)" >&2; exit 1; }
  # texkeys.py's XXH64 helper, prebuilt (no compiler on the player's Mac); no folder of this
  # machine in it (-S, @loader_path install name)
  XXH="$(sed -n 's/^FETCHCONTENT_SOURCE_DIR_XXHASH:PATH=//p' "${BIN:h}/CMakeCache.txt" 2>/dev/null)/xxhash.h"
  [[ -f "$XXH" ]] || XXH="$(find "${BIN:h}/_deps" -maxdepth 3 -name xxhash.h 2>/dev/null | head -1)"
  [[ -n "$XXH" ]] || { echo "error: xxhash.h not found (the Aurora build's _deps)" >&2; exit 1; }
  printf '#define XXH_INLINE_ALL\n#include "xxhash.h"\nunsigned long long fe10_xxh64(const void* p, unsigned long n) { return XXH64(p, n, 0); }\n' > "$TMP/xxh64.c"
  cc -O2 -shared -Wl,-S -Wl,-install_name,@loader_path/libxxh64.dylib -I "${XXH:h}" -o "$MB/tools/mods/libxxh64.dylib" "$TMP/xxh64.c"
  # the C functions of lz10.py and mathfast.py, prebuilt
  cc -O2 -shared -ffp-contract=off -Wl,-S -Wl,-install_name,@loader_path/libfast.dylib -o "$MB/tools/formats/libfast.dylib" "$ROOT/tools/formats/lz10_fast.c"
  "$PYB" -B -I -c 'import sys; sys.path.insert(0, sys.argv[1]); import lz10, mathfast; assert lz10.fast_lib() and mathfast.F' "$MB/tools/formats" ||
    { echo "error: libfast.dylib does not work" >&2; exit 1; }
  # the small ffmpeg for the Blu-ray movies (hd_movies.py)
  FF="${FE10_RELEASE_FFMPEG:-$ROOT/build/ffmpeg}"
  [[ -n "${FE10_RELEASE_FFMPEG:-}" || -x "$FF/ffmpeg" ]] || "$ROOT/tools/ffmpeg/build.sh" -o "$FF"
  mkdir -p "$MB/ffmpeg"
  cp "$FF/ffmpeg" "$FF/LICENSE.txt" "$MB/ffmpeg/"
  "$MB/ffmpeg/ffmpeg" -hide_banner -version >/dev/null || { echo "error: $FF/ffmpeg does not run" >&2; exit 1; }
  # bytecode written by any Python run above holds the build folder: the player's Python writes its own
  find "$MB" -name __pycache__ -type d -prune -exec rm -rf {} +
fi

# --- icon ------------------------------------------------------------------------------
ICON="$ROOT/assets/launcher/AppIcon.png"
ICONSET="$TMP/AppIcon.iconset"
mkdir -p "$ICONSET"
for s in 16 32 128 256 512; do
  sips -z $s $s "$ICON" --out "$ICONSET/icon_${s}x${s}.png" >/dev/null
  sips -z $((s * 2)) $((s * 2)) "$ICON" --out "$ICONSET/icon_${s}x${s}@2x.png" >/dev/null
done
iconutil -c icns "$ICONSET" -o "$B/Resources/AppIcon.icns"

# --- Info.plist ---------------------------------------------------------------------------
VERSION="$(git -C "$ROOT" rev-parse --short HEAD 2>/dev/null || echo dev)"
SHORT_VERSION="$(<"$ROOT/port/version.txt")"   # the release's number (docs/port/UPDATE.md)
cat > "$B/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "http://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
  <key>CFBundleName</key><string>$NAME</string>
  <key>CFBundleDisplayName</key><string>$NAME</string>
  <key>CFBundleIdentifier</key><string>$BUNDLE_ID</string>
  <key>CFBundleExecutable</key><string>fe10_host</string>
  <key>CFBundleIconFile</key><string>AppIcon</string>
  <key>CFBundlePackageType</key><string>APPL</string>
  <key>CFBundleShortVersionString</key><string>$SHORT_VERSION</string>
  <key>CFBundleVersion</key><string>$VERSION</string>
  <key>CFBundleInfoDictionaryVersion</key><string>6.0</string>
  <key>LSApplicationCategoryType</key><string>public.app-category.role-playing-games</string>
  <key>LSMinimumSystemVersion</key><string>13.0</string>
  <key>NSHighResolutionCapable</key><true/>
  <key>GCSupportsControllerUserInteraction</key><true/>
</dict>
</plist>
EOF

# --- sign (ad hoc) + install ----------------------------------------------------------------
for l in "$B/Frameworks"/*(N) "$B/Helpers/dtk"; do /usr/bin/codesign --force --sign - "$l" 2>/dev/null; done
if (( RELEASE )); then   # the mod builder's Mach-O files (python, extension modules, dylibs)
  find "$B/Resources/modbuilder" -type f \( -perm -u+x -o -name '*.so' -o -name '*.dylib' \) -print0 |
    while IFS= read -r -d '' f; do
      file -b "$f" | grep -q Mach-O && /usr/bin/codesign --force --sign - "$f" 2>/dev/null
    done
fi
/usr/bin/codesign --force --sign - --identifier "$BUNDLE_ID" "$TMP/$NAME.app" 2>/dev/null
/usr/bin/codesign --verify --strict "$TMP/$NAME.app"
rm -rf "$APP"
mv "$TMP/$NAME.app" "$APP"
echo "built: $APP ($(du -sh "$APP" | cut -f1), version $VERSION)"
if (( RELEASE )); then
  # no bytes of the game in anything that goes out
  ( cd "$ROOT" && /usr/bin/python3 -I tools/port/check_release.py \
      --third-party '/Contents/Frameworks/[^/]+\.dylib$' --third-party '/modbuilder/python/' --third-party '/modbuilder/ffmpeg/ffmpeg$' --third-party '/Contents/Helpers/dtk$' "$APP" ) ||
    { echo "error: check_release.py found game data in $APP: not packaged" >&2; exit 1; }
  # nor the folders (and user name) of the machine it was built on
  # (dependency sources given to CMake from elsewhere count as this machine's folders too)
  DEPDIRS=("${(@f)$(sed -n 's/^FETCHCONTENT_SOURCE_DIR_[A-Z_]*:PATH=//p' "${BIN:h}/CMakeCache.txt" 2>/dev/null)}")
  /usr/bin/python3 -I "$ROOT/tools/port/check_paths.py" "$APP" "$ROOT" "$HOME" ${DEPDIRS:#} ||
    { echo "error: paths of this machine in $APP: not packaged" >&2; exit 1; }
  DMG="$OUT/ferd-macOS-arm64.dmg"
  STAGE="$(mktemp -d "$OUT/.radiant-dawn-dmg.XXXXXX")"
  ditto "$APP" "$STAGE/$NAME.app"
  ln -s /Applications "$STAGE/Applications"
  rm -f "$DMG"
  hdiutil create -quiet -volname "$NAME" -srcfolder "$STAGE" -fs HFS+ -format UDZO -ov "$DMG"
  rm -rf "$STAGE"
  echo "dmg: $DMG ($(du -h "$DMG" | cut -f1))"
fi
echo "user data: ~/Library/Application Support/$NAME (the first start asks for your disc)"
