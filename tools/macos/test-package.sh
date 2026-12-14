#!/bin/zsh -f
# Run a built app with a disposable profile. No build tools or game files are bundled here.
set -euo pipefail

disc=""
if [[ ${1:-} == --smoke ]]; then
    [[ $# -ge 2 && -f "$2/sys/main.dol" && -d "$2/files" ]] || {
        echo "Pass an extracted RFEE01 folder after --smoke." >&2
        exit 2
    }
    disc=${2:A}
    shift 2
fi
if (( $# > 1 )); then
    echo "Usage: $0 [--smoke EXTRACTED_DISC] [APP_BUNDLE]" >&2
    exit 2
fi
app=${1:-"${0:A:h:h:h}/dist/Radiant Dawn.app"}
app=${app:A}
host="$app/Contents/MacOS/fe10_host"
dtk="$app/Contents/Helpers/dtk"
[[ -x "$host" && -x "$dtk" ]] || { echo "Incomplete app at $app" >&2; exit 1; }
export PATH=/usr/bin:/bin:/usr/sbin:/sbin
codesign --verify --deep --strict "$app"
scratch=$(mktemp -d "${TMPDIR:-/tmp}/fe10-qa.XXXXXXXX")
profile="$scratch/profile"
mkdir -p "$scratch/home/Library" "$scratch/tmp" "$scratch/work" "$profile"
cd "$scratch/work"
echo "Test profile and logs are under $scratch"
clean=(/usr/bin/env -i PATH="$PATH" HOME="$scratch/home" TMPDIR="$scratch/tmp/"
       FE10_USER_DIR="$profile" FE10_NAND_DIR="$profile/nand")
"${clean[@]}" "$dtk" --version
if [[ -z "$disc" ]]; then
    echo "Set up your disc, play, return to the launcher from F1, play again and quit."
    exec "${clean[@]}" "$host"
fi

# First boot exercises disc validation and persistence without the native picker.
"${clean[@]}" FE10_DISC="$disc" FE10_FAST=1 FE10_CLOSE_FRAME=150 FE10_SND_OUT=null \
    "$host" >"$scratch/first.log" 2>&1
grep -F "calling the game's main" "$scratch/first.log"
grep -F "window closed" "$scratch/first.log"
grep -Fq 'root = ' "$profile/settings.ini"
cat >>"$profile/settings.ini" <<'INI'

[launcher]
direct_launch = on
mute = on
[graphics]
fullscreen = off
resolution = 1
INI

# Leave FE10_DISC and automated-run flags unset so the real launcher owns the session.
log="$scratch/return.log"
"${clean[@]}" FE10_TRACE_LAUNCHER=1 FE10_TRACE_MENU=1 FE10_SND_OUT=null \
    FE10_CLOSE_FRAME=520 FE10_MENU_PAGE="Return to launcher" \
    SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1 FE10_VPAD=xbox \
    FE10_VPAD_PRESS='100:guide:5;165:dpdown:5;210:south:5' "$host" >"$log" 2>&1 &
launcher=$!
function stop_launcher() {
    kill "$launcher" 2>/dev/null || true
    wait "$launcher" 2>/dev/null || true
}
trap stop_launcher EXIT
for attempt in {1..120}; do
    sleep 1
    kill -0 "$launcher" 2>/dev/null || break
    if awk '/calling the game.*main/ { boot = 1 }
            boot && /back at launcher \(game exit 42\)/ { returned = 1 }
            returned && /fe10-launcher: focus play$/ { ok = 1 }
            END { exit !ok }' "$log"; then
        echo "Game returned to Play. Stopping the test launcher."
        exit 0
    fi
done
echo "No confirmed return to Play. Check $log" >&2
exit 1
