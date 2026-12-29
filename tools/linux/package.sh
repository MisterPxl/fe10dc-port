#!/usr/bin/env bash
# Puts the built game into a self-contained folder and, with --appimage, one AppImage file
# (docs/port/LINUX.md "Packaging").
#
#   tools/linux/package.sh [-o OUTPUT_DIR] [--appimage] [--mods DIR] [--icon PNG] [--release]
#
#   OUTPUT_DIR/Radiant Dawn/           AppDir: AppRun, usr/bin/fe10_host, usr/lib (bundled libraries),
#                                      usr/share/radiant-dawn/mods,
#                                      radiant-dawn.desktop + icon; start it with ./AppRun
#   OUTPUT_DIR/Radiant_Dawn-x86_64.AppImage   with --appimage (appimagetool is downloaded once into
#                                      build/tools)
#
# --mods DIR: every mod folder in DIR is copied into the package (small mods: sharp font, button
#             icons, battle models, round props). Big ones (the HD texture pack) stay in the user's
#             mods folder; a folder of the same name there replaces the bundled one.
# --icon PNG: the icon (default: tools/macos/make_icon.py draws one; no game artwork).
#
# fe10_host is always stripped of debug info (it names this machine's source folders) and of a
# RUNPATH into the build tree.
#
# --release (docs/port/RELEASE.md, like tools/macos/make_app.sh -r): a package without game data
#   that can be shared. Refuses a build with embedded data (FE10_DATA_EMBED=1, no fe10_dol_ops),
#   --mods and --icon; bundles the mod builder under usr/share/radiant-dawn/modbuilder (python-
#   build-standalone CPython 3.11 + Pillow + numpy, the builder scripts, a prebuilt libxxh64,
#   pre-rendered button glyphs with Kenney's CC0 license, the vector fonts for the sharp font with
#   their licenses), runs tools/port/check_release.py and check_paths.py over the AppDir and
#   writes OUTPUT_DIR/ferd-linux-x86_64.AppImage (implies --appimage). Inputs (environment):
#     FE10_RELEASE_PYTHON  python-build-standalone "install_only" CPython 3.11 x86_64-unknown-
#                          linux-gnu: unpacked folder or .tar.gz; unset: PBS_URL below, SHA-256 checked
#     FE10_RELEASE_SITE    site-packages with Pillow and numpy for it; unset: pip installs PIP_PKGS
#     FE10_RELEASE_FONTS   folder with latin.otf, jp.otf and their licenses; unset: the pinned
#                          fonts below are downloaded and checked (TeX Gyre Pagella, Noto Sans JP)
#     FE10_RELEASE_FFMPEG  folder made by tools/ffmpeg/build.sh (ffmpeg, LICENSE.txt); unset:
#                          build/ffmpeg-linux, built when it is missing (needs nasm)
#     FE10_GLYPH_PYTHON    a Python with cairosvg for the glyph pre-render (default python3)
#     FE10_HOST_HOME       the home folder check_paths.py looks for (the build container sets it)
#
# A package without --release holds fe10_host as built: a build with FE10_DATA_EMBED=1 has
# tables made from YOUR main.dol and is for your own use only, as are mods made from your disc.
#
# Bundled: every library fe10_host needs except the base system (glibc, the GPU driver and Vulkan
# loader, X11/Wayland/ALSA/PulseAudio/PipeWire, which SDL loads from the system at run time). The
# package runs on distributions with this machine's glibc version or newer.
set -euo pipefail
# pinned mod-builder Python and packages (the same as the macOS release and fe9-port)
PBS_URL="https://github.com/astral-sh/python-build-standalone/releases/download/20260901/cpython-3.11.16+20260901-x86_64-unknown-linux-gnu-install_only.tar.gz"
PBS_SHA256="${PBS_SHA256:-faa0758583a63f14c5eee516af82738403b59c13edda6fc0a21d953febd89eed}"   # SHA256SUMS of release 20260901
PIP_PKGS=(pillow==13.0.0 numpy==2.4.6)
# pinned fonts for the sharp font: URL SHA-256 name
FONT_FILES=(
  "https://www.gust.org.pl/projects/e-foundry/tex-gyre/pagella/qpl2_501otf.zip e16078d19860d68a54bcaedc00e35c2a81b396cdc36842700f1d556f89cf8ef2 pagella.zip"
  "https://www.gust.org.pl/projects/e-foundry/licenses/GUST-FONT-LICENSE.txt 5eb61bb836bb1845ef668717cb15b382e997748ce2629e4388cc5e4c3fa4e433 latin-LICENSE.txt"
  "https://raw.githubusercontent.com/notofonts/noto-cjk/Sans2.004/Sans/SubsetOTF/JP/NotoSansJP-Regular.otf dff723ba59d57d136764a04b9b2d03205544f7cd785a711442d6d2d085ac5073 jp.otf"
  "https://raw.githubusercontent.com/notofonts/noto-cjk/Sans2.004/LICENSE 6a73f9541c2de74158c0e7cf6b0a58ef774f5a780bf191f2d7ec9cc53efe2bf2 jp-LICENSE.txt"
)
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"
OUT="$ROOT/dist"
APPIMAGE=0
RELEASE=0
MODS=""
ICON=""
while (( $# )); do
  case "$1" in
    -o) OUT="$(realpath -m "$2")"; shift ;;
    --appimage) APPIMAGE=1 ;;
    --release) RELEASE=1; APPIMAGE=1 ;;
    --mods) MODS="$(realpath -m "$2")"; shift ;;
    --icon) ICON="$(realpath -m "$2")"; shift ;;
    -h|--help) sed -n '2,44p' "$0"; exit 0 ;;
    *) echo "unknown argument $1" >&2; exit 2 ;;
  esac
  shift
done
EXE="$(realpath -m "${FE10_EXE:-$ROOT/build/port-gfx/fe10_host}")"
# FE10_LIB_PATH: where ldd finds libraries the build made itself (a build without RUNPATH)
[[ -n "${FE10_LIB_PATH:-}" ]] && export LD_LIBRARY_PATH="$(realpath -m "$FE10_LIB_PATH")${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
NOD="$ROOT/build/tools/nod/libnod.so"
[[ -x "$EXE" ]] || { echo "error: $EXE missing: run tools/linux/build.sh first" >&2; exit 1; }
[[ -f "$NOD" ]] || { echo "error: $NOD missing (python3 tools/port/fetch_nod.py)" >&2; exit 1; }
if (( RELEASE )); then
  # an installed game refuses a package whose program has another number (docs/port/UPDATE.md)
  [[ "$("$EXE" --fe10-version)" == "$(head -n1 "$ROOT/port/version.txt")" ]] || { echo "error: $EXE is not version $(head -n1 "$ROOT/port/version.txt")" >&2; exit 1; }
  # a release holds no game data: the build must read it from the player's main.dol
  [[ -n "$(nm "$EXE" 2>/dev/null | grep -E ' [RDdr] fe10_dol_ops$')" ]] || { echo "error: $EXE has no data-from-disc ops" >&2; exit 1; }
  ! grep -q 'fe10_dol_nops = 0;' "$(dirname "$EXE")/hostgen/host_data.c" 2>/dev/null ||
    { echo "error: $EXE was built with FE10_DATA_EMBED=1" >&2; exit 1; }
  [[ -z "$MODS" ]] || { echo "error: --mods: mods are made from the game, not for a release" >&2; exit 1; }
  [[ -z "$ICON" ]] || { echo "error: --icon is for local builds only (a release has the drawn icon)" >&2; exit 1; }
  DOL="${FE10_DOL:-orig/RFEE01/sys/main.dol}"
  [[ -f "$DOL" ]] || { echo "error: no main.dol for check_release.py (FE10_DOL)" >&2; exit 1; }
  RTMP="$(mktemp -d "${TMPDIR:-/tmp}/fe10-release.XXXXXX")"
  trap 'rm -rf "$RTMP"' EXIT
fi

A="$OUT/Radiant Dawn"
rm -rf "$A"
mkdir -p "$A/usr/bin" "$A/usr/lib" "$A/usr/share/radiant-dawn/mods" \
         "$A/usr/share/applications" "$A/usr/share/icons/hicolor/256x256/apps"
cp "$EXE" "$A/usr/bin/fe10_host"
# no DWARF (it names every source path of this machine) and no RUNPATH into the build tree
strip --strip-debug "$A/usr/bin/fe10_host"
if readelf -d "$A/usr/bin/fe10_host" | grep -qE 'R(UN)?PATH'; then
  if command -v patchelf >/dev/null; then patchelf --remove-rpath "$A/usr/bin/fe10_host"
  else echo "note: fe10_host has a RUNPATH into the build tree (install patchelf to remove it)"; fi
fi
cp "$ROOT/LICENSE" "$A/usr/share/radiant-dawn/LICENSE"
cp "$ROOT/tools/linux/THIRD_PARTY.txt" "$A/usr/share/radiant-dawn/THIRD_PARTY.txt"

# libraries: everything ldd resolves, minus the base system (AppImage "excludelist" idea)
EXCLUDE='^(linux-vdso|ld-linux|libc\.so|libm\.so|libdl\.so|libpthread\.so|librt\.so|libresolv\.so|libutil\.so|libmvec\.so|libGL|libEGL|libGLX|libGLdispatch|libOpenGL|libvulkan|libdrm|libgbm|libX|libxcb|libwayland|libxkbcommon|libasound|libpulse|libpipewire|libjack|libdbus|libudev|libsystemd|libgcc_s|libstdc\+\+)'
# (paths may contain spaces: take what lies between "=> " and " (0x")
ldd "$EXE" | sed -n 's/^[[:space:]]*\([^ ]*\) => \(\/.*\) (0x[0-9a-f]*)$/\1\t\2/p' | while IFS=$'\t' read -r name path; do
  name="$(basename "$name")"
  [[ "$name" =~ $EXCLUDE ]] && continue
  cp -L "$path" "$A/usr/lib/$name"
done
cp "$NOD" "$A/usr/lib/libnod.so"   # loaded at run time (disc_image.cpp): ldd does not list it
# libstdc++/libgcc_s: bundled too, but AppRun only uses them when the system's are older
mkdir -p "$A/usr/lib/compat"
for n in libstdc++.so.6 libgcc_s.so.1; do
  p="$(ldd "$EXE" | sed -n "s/^[[:space:]]*$n => \(\/.*\) (0x[0-9a-f]*)\$/\1/p")"
  [[ -n "$p" ]] && cp -L "$p" "$A/usr/lib/compat/$n"
done
echo "   bundled $(ls "$A/usr/lib" | grep -c '\.so') libraries"

# small mods
if [[ -n "$MODS" ]]; then
  for m in "$MODS"/*/; do
    [[ -f "$m/mod.ini" ]] || continue
    n="$(basename "$m")"
    cp -a "$m" "$A/usr/share/radiant-dawn/mods/$n"
    echo "   bundled mod $n ($(du -sh "$m" | cut -f1))"
  done
fi

# --- release: the mod builder (docs/port/RELEASE.md) ------------------------------------------
fetch() {   # URL SHA256 OUT
  curl -fsSL --retry 3 -o "$3" "$1"
  [[ "$(sha256sum "$3" | cut -d' ' -f1)" == "$2" ]] || { echo "error: SHA-256 of $1 differs" >&2; exit 1; }
}
if (( RELEASE )); then
  MB="$A/usr/share/radiant-dawn/modbuilder"
  mkdir -p "$MB/tools/mods/button_icons" "$MB/tools/formats" "$MB/fonts"
  PYSRC="${FE10_RELEASE_PYTHON:-}"
  if [[ -z "$PYSRC" ]]; then
    PYSRC="$RTMP/python.tar.gz"
    fetch "$PBS_URL" "$PBS_SHA256" "$PYSRC"
  fi
  if [[ -f "$PYSRC" ]]; then tar -xzf "$PYSRC" -C "$MB"; else cp -a "$PYSRC" "$MB/python"; fi
  PYB="$MB/python/bin/python3"
  [[ -x "$PYB" ]] && PYTHONDONTWRITEBYTECODE=1 "$PYB" -I -c 'import sys; assert sys.version_info[:2] == (3, 11)' ||
    { echo "error: no CPython 3.11 at $PYB" >&2; exit 1; }
  rm -rf "$MB/python/include" "$MB/python/share" "$MB/python/lib/pkgconfig" "$MB/python/lib"/itcl* \
         "$MB/python/lib"/tcl* "$MB/python/lib"/tk* "$MB/python/lib"/lib{tcl,tk}*.so* "$MB/python/lib"/libtcl9tk*.so*
  PYLIB="$MB/python/lib/python3.11"
  rm -rf "$PYLIB/test" "$PYLIB/idlelib" "$PYLIB/tkinter" "$PYLIB/turtledemo" "$PYLIB/lib2to3" "$PYLIB/ensurepip" \
         "$PYLIB"/lib-dynload/_tkinter* "$PYLIB"/config-3.11-x86_64-linux-gnu
  SITE="$PYLIB/site-packages"
  if [[ -n "${FE10_RELEASE_SITE:-}" ]]; then
    for f in "$FE10_RELEASE_SITE"/{PIL,pillow.libs,numpy,numpy.libs,pillow-*.dist-info,numpy-*.dist-info}; do
      [[ -e "$f" ]] && cp -a "$f" "$SITE/"
    done
  else
    PYTHONNOUSERSITE=1 PYTHONDONTWRITEBYTECODE=1 "$PYB" -m pip install -q --disable-pip-version-check --no-cache-dir \
      --only-binary=:all: --target "$SITE" "${PIP_PKGS[@]}"
  fi
  # pip and console scripts (they name this machine's folders)
  rm -rf "$SITE"/pip "$SITE"/pip-*.dist-info "$SITE"/bin "$MB/python/bin"/pip* "$MB/python/bin"/idle* \
         "$MB/python/bin"/pydoc* "$MB/python/bin"/2to3* "$MB/python/bin"/python3*-config
  PYTHONDONTWRITEBYTECODE=1 "$PYB" -I -c 'import PIL.Image, PIL.ImageFont, numpy, sys; print("   mod builder Python:", sys.version.split()[0], "Pillow", PIL.__version__, "numpy", numpy.__version__)'
  # scripts: everything build_all.py runs (tools/mods, its button_icons and the format readers)
  # and the updater (app_update.py)
  cp "$ROOT"/tools/mods/*.py "$ROOT"/tools/mods/*.json "$ROOT/tools/mods/mod_versions.tsv" "$MB/tools/mods/"
  cp "$ROOT"/tools/mods/button_icons/{build_button_icons.py,mapping.tsv,styles.tsv,LICENSE.txt,README.md} "$MB/tools/mods/button_icons/"
  cp -a "$ROOT/tools/mods/button_icons/glyphs" "$MB/tools/mods/button_icons/glyphs"
  cp "$ROOT"/tools/formats/*.py "$MB/tools/formats/"
  # button glyphs (Kenney Input Prompts, CC0) pre-rendered to PNG: no SVG renderer on the player's PC
  cp -a "$ROOT/tools/mods/button_icons/kenney" "$MB/glyphs"
  GPY="${FE10_GLYPH_PYTHON:-python3}"
  PYTHONDONTWRITEBYTECODE=1 "$GPY" "$ROOT/tools/mods/button_icons/prerender.py" "$MB/glyphs" "$MB/tools/mods/button_icons/glyphs" ||
    { echo "error: glyphs not pre-rendered (FE10_GLYPH_PYTHON: a Python with cairosvg)" >&2; exit 1; }
  # texkeys.py's XXH64 helper, prebuilt (the player needs no compiler)
  XXH="$(find "$(dirname "$EXE")/_deps" -maxdepth 3 -name xxhash.h 2>/dev/null | head -1)"
  [[ -n "$XXH" ]] || { echo "error: xxhash.h not found (the Aurora build's _deps)" >&2; exit 1; }
  printf '#define XXH_INLINE_ALL\n#include "xxhash.h"\nunsigned long long fe10_xxh64(const void* p, unsigned long n) { return XXH64(p, n, 0); }\n' > "$RTMP/xxh64.c"
  cc -O2 -shared -fPIC -s -I "$(dirname "$XXH")" -o "$MB/tools/mods/libxxh64.so" "$RTMP/xxh64.c"
  # the C functions of lz10.py and mathfast.py, prebuilt
  cc -O2 -shared -fPIC -s -ffp-contract=off -o "$MB/tools/formats/libfast.so" "$ROOT/tools/formats/lz10_fast.c" -lm
  "$PYB" -B -I -c 'import sys; sys.path.insert(0, sys.argv[1]); import lz10, mathfast; assert lz10.fast_lib() and mathfast.F' "$MB/tools/formats" ||
    { echo "error: libfast.so does not work" >&2; exit 1; }
  # vector fonts for the sharp font (Linux has no Palatino)
  if [[ -n "${FE10_RELEASE_FONTS:-}" ]]; then
    cp "$FE10_RELEASE_FONTS"/{latin.otf,latin-LICENSE.txt,jp.otf,jp-LICENSE.txt} "$MB/fonts/"
  else
    for e in "${FONT_FILES[@]}"; do
      read -r u h n <<<"$e"
      fetch "$u" "$h" "$RTMP/$n"
    done
    PYTHONDONTWRITEBYTECODE=1 "$PYB" -I -c 'import sys, zipfile; open(sys.argv[2], "wb").write(zipfile.ZipFile(sys.argv[1]).read("qpl2_501otf/texgyrepagella-regular.otf"))' \
      "$RTMP/pagella.zip" "$MB/fonts/latin.otf"
    cp "$RTMP"/{latin-LICENSE.txt,jp.otf,jp-LICENSE.txt} "$MB/fonts/"
  fi
  cat > "$MB/fonts/README.txt" <<'TXT'
Fonts for the "Sharp font" mod the game builds from your disc:
  latin.otf  TeX Gyre Pagella Regular 2.501 (GUST e-foundry), GUST Font License: latin-LICENSE.txt
  jp.otf     Noto Sans JP Regular (Noto CJK Sans 2.004, Adobe/Google), SIL Open Font License 1.1: jp-LICENSE.txt
TXT
  # the small ffmpeg for the Blu-ray movies (hd_movies.py)
  FF="${FE10_RELEASE_FFMPEG:-$ROOT/build/ffmpeg-linux}"
  [[ -n "${FE10_RELEASE_FFMPEG:-}" || -x "$FF/ffmpeg" ]] || "$ROOT/tools/ffmpeg/build.sh" -o "$FF"
  mkdir -p "$MB/ffmpeg"
  cp "$FF/ffmpeg" "$FF/LICENSE.txt" "$MB/ffmpeg/"
  "$MB/ffmpeg/ffmpeg" -hide_banner -version >/dev/null || { echo "error: $FF/ffmpeg does not run" >&2; exit 1; }
  # bytecode written by any Python run above holds the build folder: the player's Python writes its own
  find "$MB" -name __pycache__ -type d -prune -exec rm -rf {} +
  echo "   mod builder: $(du -sh "$MB" | cut -f1)"
fi

# icon + desktop entry
if [[ -z "$ICON" ]]; then
  ICON="$ROOT/build/linux_icon.png"
  if [[ ! -f "$ICON" ]]; then
    PY=python3
    [[ -x "$ROOT/build/venv/bin/python3" ]] && "$ROOT/build/venv/bin/python3" -c "import numpy, PIL" 2>/dev/null && PY="$ROOT/build/venv/bin/python3"
    "$PY" -c "import numpy, PIL" 2>/dev/null || { [[ -x "$ROOT/build/venv/bin/pip" ]] && "$ROOT/build/venv/bin/pip" -q install numpy pillow && PY="$ROOT/build/venv/bin/python3"; }
    "$PY" tools/macos/make_icon.py "$ICON"
  fi
fi
python3 - "$ICON" "$A/usr/share/icons/hicolor/256x256/apps/radiant-dawn.png" <<'EOF' 2>/dev/null || cp "$ICON" "$A/usr/share/icons/hicolor/256x256/apps/radiant-dawn.png"
import sys
from PIL import Image
Image.open(sys.argv[1]).convert('RGBA').resize((256, 256), Image.LANCZOS).save(sys.argv[2])
EOF
cp "$A/usr/share/icons/hicolor/256x256/apps/radiant-dawn.png" "$A/radiant-dawn.png"
ln -s radiant-dawn.png "$A/.DirIcon"
cat > "$A/radiant-dawn.desktop" <<'EOF'
[Desktop Entry]
Type=Application
Name=Radiant Dawn
Comment=Fire Emblem: Radiant Dawn, native port (needs your own game disc)
Exec=AppRun
Icon=radiant-dawn
Categories=Game;StrategyGame;
Terminal=false
StartupWMClass=fe10_host
EOF
cp "$A/radiant-dawn.desktop" "$A/usr/share/applications/radiant-dawn.desktop"
cp "$ROOT/tools/linux/AppRun" "$A/AppRun"
chmod 755 "$A/AppRun" "$A/usr/bin/fe10_host"
echo "== folder: $A (start ./AppRun)"

if (( RELEASE )); then
  # no bytes of the game in anything that goes out
  python3 -I "$ROOT/tools/port/check_release.py" --dol "$DOL" --third-party '/usr/lib/(compat/)?[^/]+\.so[.0-9]*$' \
      --third-party '/modbuilder/python/' --third-party '/modbuilder/ffmpeg/ffmpeg$' --third-party '/modbuilder/fonts/[^/]+\.otf$' \
      "$A" ||
    { echo "error: check_release.py found game data in $A: not packaged" >&2; exit 1; }
  # nor the folders (and user name) of the machine it was built on
  python3 -I "$ROOT/tools/port/check_paths.py" "$A" "$ROOT" "${FE10_HOST_HOME:-$HOME}" ||
    { echo "error: paths of this machine in $A: not packaged" >&2; exit 1; }
fi

if (( APPIMAGE )); then
  TOOL="$ROOT/build/tools/appimagetool-x86_64.AppImage"
  if [[ ! -x "$TOOL" ]]; then
    mkdir -p "$ROOT/build/tools"
    curl -fL -o "$TOOL.part" "https://github.com/AppImage/appimagetool/releases/download/1.9.0/appimagetool-x86_64.AppImage"
    chmod 755 "$TOOL.part"
    mv "$TOOL.part" "$TOOL"
  fi
  F="$OUT/Radiant_Dawn-x86_64.AppImage"
  (( RELEASE )) && F="$OUT/ferd-linux-x86_64.AppImage"
  rm -f "$F"
  ARCH=x86_64 APPIMAGE_EXTRACT_AND_RUN=1 "$TOOL" --no-appstream "$A" "$F" >"$OUT/appimagetool.log" 2>&1 ||
    { tail -20 "$OUT/appimagetool.log"; echo "error: appimagetool failed" >&2; exit 1; }
  echo "== AppImage: $F ($(du -h "$F" | cut -f1))"
fi
