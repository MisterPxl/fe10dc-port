#!/bin/zsh
# Lot E2 in-game check (.cmb host builtins; docs/port/DOMAIN_SERVICES_PLAN.md).
# usage: tools/port/script_checks/e2/check.sh OUT_DIR MODE [END_FRAME]
#   Copies this mod to OUT_DIR.mod/e2, builds files/Scripts/C0101.cmb and res/expected.luau with
#   build_cmb.py from the local disc extract (cmb.py's writer and reader), then runs run_lot.sh
#   (Rev 0 timing). The prologue's chapter start runs the patched Startup.
#   Mode 1 ends with Mod_Fail raising, which stops the mod; the lines after it come from game.log.
set -e
ROOT=${0:A:h:h:h:h:h}
OUT=${1:?OUT_DIR}; MODE=${2:?MODE}; END=${3:-8000}
DISC=${FE10_DISC:-$ROOT/orig/RFEE01/files}
rm -rf "$OUT.mod"; mkdir -p "$OUT.mod"
cp -R "$ROOT/tools/port/script_checks/e2" "$OUT.mod/e2"
rm -f "$OUT.mod/e2/check.sh" "$OUT.mod/e2/build_cmb.py"
python3 -I "$ROOT/tools/port/script_checks/e2/build_cmb.py" "$DISC" "$OUT.mod/e2" >&2
"$ROOT/tools/port/script_checks/run_lot.sh" "$OUT.mod/e2" "$OUT" "$MODE" "$END"
LOG="$OUT/game.log"
grep -q "fe10: .cmb call of an unknown builtin" "$LOG" && echo "FAIL unknown handle reached the host" || echo "PASS no unknown handle"
if [[ $MODE == 1 ]]; then
  n=$(grep -c "error: stopped: builtin Mod_Fail: .*deliberate failure of the E2 check" "$LOG" || true)
  [[ $n == 1 ]] && echo "PASS Mod_Fail stopped the mod once" || echo "FAIL Mod_Fail stop lines: $n"
  n=$(grep -c "builtin Mod_Report: its mod has stopped; the .cmb call returned 0" "$LOG" || true)
  [[ $n == 1 ]] && echo "PASS later call of the stopped mod logged once" || echo "FAIL stopped-mod lines: $n"
  grep -q "info: PASS report 6" "$LOG" && echo "FAIL report 6 ran after the stop" || echo "PASS no report after the stop"
fi
