#!/usr/bin/env bash
# Builds the optional enhancement mods from YOUR game files (README.md "Enhancement mods").
#
#   tools/linux/make_mods.sh [--files DIR] [--out MODS_DIR] [--only LIST] [--font FILE[,BOLD]] [--venv-only]
#
#   --files  the disc's files/ folder (default: the folder the app uses, from settings.ini
#            [game] root, else orig/RFEE01/files)
#   --out    mods folder (default ~/.local/share/Radiant Dawn/mods ($XDG_DATA_HOME),
#            or $FE10_USER_DIR/mods)
#   --only   comma list of: font, icons, props, models (default: all)
#   --scale  sharp-font resolution, 4 (default) or 8 (4K screens; about 4x the size and memory)
#   --font   your own latin font (TTF/OTF/TTC, "file.ttc#N" picks a face);
#            a second file after a comma is used for the bold variant.
#            Fonts placed in <mods>/fonts/ (regular: *regular*, bold: *bold*) are used too.
#
# Mods (all switchable in the game's mod menu, Select+Start or F1):
#   sharp-font     the game fonts redrawn at 4x from a vector font. Font order: --font,
#                  <mods>/fonts/, an installed TeX Gyre Pagella or URW P052 (Palatino-like),
#                  else TeX Gyre Pagella (GUST Font License) downloaded from CTAN (~0.4 MB).
#                  Japanese glyphs: Noto Sans CJK JP when installed.
#   button-icons   Xbox / PlayStation / Switch button glyphs (Kenney "Input Prompts", CC0,
#                  included in tools/mods/button_icons/kenney). Needs the cairo library.
#   refined-props  round barrels, wheels and columns on the maps (pure Python, ~10 minutes)
#   battle-models  map animations for the "Battle models on the map" option (pure Python,
#                  about an hour for all models)
# Python packages (Pillow, numpy, cairosvg) are installed into build/venv (pip, ~30 MB).
# The output is game data: it stays in the mods folder and must never be shared or committed.
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cd "$ROOT"
FILES=""
USER_DIR="${FE10_USER_DIR:-${XDG_DATA_HOME:-$HOME/.local/share}/Radiant Dawn}"
OUT=""
ONLY="font,icons,props,models"
FONT=""
SCALE="${FE10_FONT_SCALE:-4}"
VENV_ONLY=0
while (( $# )); do
  case "$1" in
    --files) FILES="$(realpath -m "$2")"; shift ;;
    --out) OUT="$(realpath -m "$2")"; shift ;;
    --only) ONLY="$2"; shift ;;
    --font) FONT="$2"; shift ;;
    --scale) SCALE="$2"; shift ;;
    --venv-only) VENV_ONLY=1 ;;
    -h|--help) sed -n '2,28p' "$0"; exit 0 ;;
    *) echo "unknown argument $1" >&2; exit 2 ;;
  esac
  shift
done
OUT="${OUT:-$USER_DIR/mods}"
want() { [[ ",$ONLY," == *",$1,"* ]]; }

# --- Python environment ---------------------------------------------------------------------
PY="${FE10_MODS_PYTHON:-}"
if [[ -z "$PY" ]]; then
  PY="$ROOT/build/venv/bin/python3"
  if ! "$PY" -c "import PIL, numpy, cairosvg" >/dev/null 2>&1; then
    echo "== Python packages -> build/venv"
    python3 -m venv "$ROOT/build/venv"
    "$PY" -m pip install -q --disable-pip-version-check pillow numpy cairosvg
  fi
fi
(( VENV_ONLY )) && { echo "venv ready: $PY"; exit 0; }

# --- game files -------------------------------------------------------------------------------
if [[ -z "$FILES" ]]; then
  root="$(sed -n 's/^root *= *//p' "$USER_DIR/settings.ini" 2>/dev/null | head -1 || true)"
  if [[ -n "$root" && -d "$root/files" ]]; then FILES="$root/files"; else FILES="$ROOT/orig/RFEE01/files"; fi
fi
[[ -d "$FILES/Fonts" && -d "$FILES/window" ]] || { echo "error: $FILES is not Radiant Dawn's files/ folder (--files)" >&2; exit 1; }
echo "game files: $FILES"
echo "mods:       $OUT"
mkdir -p "$OUT"
WORK="$ROOT/build/mods"
mkdir -p "$WORK"

# --- sharp font ----------------------------------------------------------------------------------
if want font; then
  REG="" BOLD=""
  if [[ -n "$FONT" ]]; then
    REG="${FONT%%,*}"; [[ "$FONT" == *,* ]] && BOLD="${FONT#*,}"
  elif userfonts="$(ls "$OUT/fonts/"*.{ttf,otf,ttc,TTF,OTF,TTC} 2>/dev/null)"; [[ -n "$userfonts" ]]; then
    REG="$(grep -i -v bold <<<"$userfonts" | head -1 || true)"
    BOLD="$(grep -i bold <<<"$userfonts" | head -1 || true)"
    [[ -n "$REG" ]] || REG="$BOLD"
  elif PAL="$(fc-match -f '%{file}' 'TeX Gyre Pagella:style=Regular' 2>/dev/null)"; [[ "$PAL" == *agella* ]]; then
    REG="$PAL"; BOLD="$(fc-match -f '%{file}' 'TeX Gyre Pagella:style=Bold')"
  elif PAL="$(fc-match -f '%{file}' 'P052:style=Roman' 2>/dev/null)"; [[ "$PAL" == *P052* ]]; then
    REG="$PAL"; BOLD="$(fc-match -f '%{file}' 'P052:style=Bold')"
  else
    G="$WORK/fonts"
    mkdir -p "$G"
    for f in texgyrepagella-regular.otf texgyrepagella-bold.otf; do
      [[ -s "$G/$f" ]] || { echo "downloading $f (TeX Gyre Pagella, GUST Font License) from CTAN"; \
        curl -fsSL -o "$G/$f" "https://mirrors.ctan.org/fonts/tex-gyre/opentype/$f"; }
    done
    REG="$G/texgyrepagella-regular.otf"; BOLD="$G/texgyrepagella-bold.otf"
  fi
  [[ -n "$REG" && -f "${REG%%#*}" ]] || { echo "error: font $REG not found" >&2; exit 1; }
  [[ -n "$BOLD" && -f "${BOLD%%#*}" ]] || BOLD="$REG"
  JP="$(fc-match -f '%{file}' 'Noto Sans CJK JP:style=Regular' 2>/dev/null || true)"
  [[ "$JP" == *CJK* && -f "$JP" ]] || JP="${REG}"
  name="$(basename "${REG%%#*}")"; name="${name%.*}"; name="${name%[-_ ][Rr]egular}"
  [[ "$name" == texgyrepagella ]] && name="TeX Gyre Pagella"
  echo "== sharp-font ${SCALE}x: $REG (bold: $BOLD)"
  T="$WORK/sharp-font"
  rm -rf "$T"; mkdir -p "$T"
  for v in "Regular|$REG" "Bold|$BOLD"; do
    var=${v%%|*}; font=${v#*|}
    for f in alpha alpha_w bigkana bigkana_w ruby system system_w talk talk_w; do
      "$PY" tools/mods/font_build.py "$FILES/Fonts/$f.cms" "$T/$var" "$JP" --latin "$font" --scale "$SCALE" >/dev/null
    done
  done
  # the Ancient Language script (fe_font): traced from the game's own glyphs
  "$PY" tools/mods/font_trace.py "$FILES/Fonts" "$T/Regular" "$T/Bold" >/dev/null
  cat > "$T/mod.ini" <<INI
[mod]
name = Sharp Font
description = Game fonts redrawn at ${SCALE}x ($name; Japanese in $(basename "$JP"))
default = on
variants = Regular, Bold
labels = $name, $name Bold
INI
  "$PY" -B tools/mods/mod_versions.py stamp "$T"
  rm -rf "$OUT/sharp-font"; mv "$T" "$OUT/sharp-font"
fi

# --- texture keys (button icons) ----------------------------------------------------------
if want icons; then
  echo "== button-icons"
  "$PY" tools/mods/texkeys.py --files "$FILES" "$WORK/texkeys_window.tsv" window/ >/dev/null
  "$PY" tools/mods/extract_textures.py --files "$FILES" "$WORK/src" window/icon window/ctrlinfo >/dev/null
  T="$WORK/button-icons"
  rm -rf "$T"
  "$PY" tools/mods/button_icons/build_button_icons.py --kenney tools/mods/button_icons/kenney \
      --keys "$WORK/texkeys_window.tsv" --src "$WORK/src" --out "$T"
  "$PY" -B tools/mods/mod_versions.py stamp "$T"
  rm -rf "$OUT/button-icons"; mv "$T" "$OUT/button-icons"
fi

# --- refined props ---------------------------------------------------------------------------
if want props; then
  echo "== refined-props (about 10 minutes)"
  T="$WORK/refined-props"
  rm -rf "$T"
  "$PY" tools/mods/refined_props.py "$FILES" "$T" >/dev/null
  "$PY" -B tools/mods/mod_versions.py stamp "$T"
  rm -rf "$OUT/refined-props"; mv "$T" "$OUT/refined-props"
fi

# --- battle models on the map ---------------------------------------------------------------
if want models; then
  echo "== battle-models (about an hour)"
  T="$WORK/battle-models"
  rm -rf "$T"; mkdir -p "$T"
  only=(); [[ -n "${FE10_MODELS_ONLY:-}" ]] && only=(--only "$FE10_MODELS_ONLY")   # (tests: a few models)
  "$PY" tools/mods/battle_retarget.py "$T/motions" --files "$FILES" ${only[@]+"${only[@]}"} >/dev/null
  cat > "$T/mod.ini" <<INI
[mod]
name = Battle Models: Map Animations
description = Poses and animations of the map models, carried over to the battle models (setting Graphics > Battle models on the map). Built with tools/mods/battle_retarget.py.
INI
  "$PY" -B tools/mods/mod_versions.py stamp "$T"
  rm -rf "$OUT/battle-models"; mv "$T" "$OUT/battle-models"
fi
echo "done: $OUT"
