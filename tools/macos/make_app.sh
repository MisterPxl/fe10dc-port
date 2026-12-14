#!/bin/zsh
# Builds "Radiant Dawn.app" from the game binary (docs/port/MAC_APP.md).
#
#   tools/macos/make_app.sh [-o OUTPUT_DIR] [-b FE10_HOST] [-d DTK] [-p PIPELINE_DB]
#     -o  where the app goes (default <checkout>/dist)
#     -b  game binary (default <checkout>/build/port-gfx/fe10_host)
#     -p  optional local Aurora pipeline_cache.db to seed a cold start
#     -d  decomp-toolkit binary to bundle for the first-start disc extraction
#         (default <checkout>/build/tools/dtk)
#
# The bundle holds no disc files: on its first start the app asks for your own disc image or
# extracted disc (port/rvl-extra/gamesetup.cpp) and keeps everything it writes in
# ~/Library/Application Support/Radiant Dawn.
#   Contents/MacOS/fe10_host      the game
#   Contents/Helpers/dtk          decomp-toolkit (disc image reader)
#   Contents/Frameworks/*.dylib   Homebrew libraries (SDL3, libpng, ...), see bundle_dylibs.py
#   Contents/Resources/AppIcon.icns  original icon drawn by make_icon.py
#
# Note: the game binary contains tables generated from YOUR main.dol at build time. The app is
# for your own use: do not share it.
set -euo pipefail

HERE="${0:A:h}"
ROOT="${HERE:h:h}"
OUT="$ROOT/dist"
BIN="$ROOT/build/port-gfx/fe10_host"
DTK="$ROOT/build/tools/dtk"
SEED=""
while getopts "o:b:d:p:" opt; do
  case $opt in
    o) OUT="${OPTARG:A}" ;;
    b) BIN="${OPTARG:A}" ;;
    p) SEED="${OPTARG:A}" ;;
    d) DTK="${OPTARG:A}" ;;
    *) sed -n '2,20p' "$0" >&2; exit 2 ;;
  esac
done

NAME="Radiant Dawn"
APP="$OUT/$NAME.app"
BUNDLE_ID="local.fe10port.radiantdawn"

[[ -x "$BIN" ]] || { echo "error: no game binary at $BIN (build it first: tools/macos/build.sh)" >&2; exit 1; }
[[ -x "$DTK" ]] || { echo "error: no dtk at $DTK (python3 configure.py && ninja build/tools/dtk)" >&2; exit 1; }
[[ "$APP" == */"$NAME.app" ]] || { echo "error: refusing to replace $APP" >&2; exit 1; }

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
if [[ -n "$SEED" ]]; then
  /usr/bin/python3 -I "$ROOT/tools/port/pipeline_seed.py" "$SEED" "$B/Resources/initial_pipeline_cache.db"
fi
cp "$ROOT/LICENSE" "$B/Resources/LICENSE.txt"
cp "$ROOT/port/ui/RmlUi-LICENSE.txt" "$B/Resources/"
cp "$HERE/THIRD_PARTY.txt" "$B/Resources/THIRD_PARTY.txt"

# --- icon (drawn by make_icon.py; needs Pillow + numpy, e.g. the venv of make_mods.sh) ----
ICONSET="$TMP/AppIcon.iconset"
mkdir -p "$ICONSET"
PY=""
for c in "${FE10_ICON_PYTHON:-}" "$ROOT/build/venv/bin/python3" python3; do
  [[ -n "$c" ]] || continue
  if "$c" -c "import numpy, PIL" >/dev/null 2>&1; then PY="$c"; break; fi
done
if [[ -n "$PY" ]]; then
  "$PY" "$HERE/make_icon.py" "$TMP/AppIcon.png"
  for s in 16 32 128 256 512; do
    sips -z $s $s "$TMP/AppIcon.png" --out "$ICONSET/icon_${s}x${s}.png" >/dev/null
    sips -z $((s * 2)) $((s * 2)) "$TMP/AppIcon.png" --out "$ICONSET/icon_${s}x${s}@2x.png" >/dev/null
  done
  iconutil -c icns "$ICONSET" -o "$B/Resources/AppIcon.icns"
else
  echo "note: no python3 with Pillow and numpy (run tools/macos/make_mods.sh --venv-only); the app gets the default icon" >&2
fi

# --- Info.plist ---------------------------------------------------------------------------
VERSION="$(git -C "$ROOT" rev-parse --short HEAD 2>/dev/null || echo dev)"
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
  <key>CFBundleShortVersionString</key><string>1.0</string>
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
/usr/bin/codesign --force --sign - --identifier "$BUNDLE_ID" "$TMP/$NAME.app" 2>/dev/null
/usr/bin/codesign --verify --strict "$TMP/$NAME.app"
rm -rf "$APP"
mv "$TMP/$NAME.app" "$APP"
echo "built: $APP ($(du -sh "$APP" | cut -f1), version $VERSION)"
echo "user data: ~/Library/Application Support/$NAME (the first start asks for your disc)"
