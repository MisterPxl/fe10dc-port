# Shared setup of the in-game check scripts (sourced; bash 3.2 and later, macOS and Git Bash).
#   ROOT  checkout, HOST  fe10_host (FE10_HOST=<path> overrides), DISC  extract (FE10_DISC),
#   PY    Python 3 command, PROLOGUE  input from New Game to the prologue map.
# Windows paths are written with a drive letter (cygpath -m): they also go into files that native
# programs read (bot scripts), where Git Bash does not convert them.
abspath() {   # absolute path of $1, which need not exist
  if command -v cygpath > /dev/null; then cygpath -am "$1"
  else case $1 in /*) printf '%s\n' "$1" ;; *) printf '%s\n' "$PWD/$1" ;; esac; fi
}
ROOT=$(abspath "$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)")
CHECKS=$ROOT/tools/port/script_checks
if [[ -z ${FE10_HOST:-} ]]; then
  for h in "$ROOT/build/ci-gfx/fe10_host" "$ROOT/build/port-gfx/fe10_host.exe" "$ROOT/build/port-gfx/fe10_host"; do
    [[ -f $h ]] && { FE10_HOST=$h; break; }
  done
fi
HOST=$(abspath "${FE10_HOST:-$ROOT/build/ci-gfx/fe10_host}"); export FE10_HOST=$HOST
DISC=$(abspath "${FE10_DISC:-$ROOT/orig/RFEE01/files}"); export FE10_DISC=$DISC
# No sound comes out of the computer; FE10_SND_OUT=device lets one hear a check.
export FE10_SND_OUT=${FE10_SND_OUT-null}
# the Windows "python3" may be the Store stub: take the first command that runs
PY=python3; "$PY" -c "" > /dev/null 2>&1 || PY=python
py() { "$PY" -X utf8 -I "$@" | tr -d '\r'; return "${PIPESTATUS[0]}"; }
# Remote held sideways: 0x100 = 2 (confirm), 0x10 = PLUS. NEWGAME: the title screen to a new game.
# PROLOGUE: then 2 every 70 frames through the prologue and its tutorial maps, for the runs without
# a bot. A bot script does that part itself with
#   wait 5830
#   untilmenu 0x100 70 4 Wait
# (the fourth unit menu is Micaiah's on the real map; the first three are the tutorial's): how long
# the tutorials take depends on the machine, so a fixed frame sometimes pressed on into that menu.
NEWGAME="3350:0x10:5,3850:0x100:5,4200:0x100:5,4600:0x100:5,5000:0x100:5,5400:0x100:5"
PROLOGUE=$NEWGAME
for ((f=5900; f<29080; f+=70)); do PROLOGUE="$PROLOGUE,$f:0x100:5"; done
