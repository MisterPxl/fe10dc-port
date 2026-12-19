# Source this file (or let setup.sh do it) before the sweep scripts.
# FE10_ROOT  repository root (default: three levels above this file's tools/port/oracle/sweeps)
# FE10_PY    Python with the repo's requirements (default: python3)
# DOLPHIN_EXE, FE10_ISO  Dolphin and the RFEE01 Rev 1 image the oracle compares against
HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
if [ -z "$FE10_ROOT" ]; then
  case "$HERE" in
    */build/oracle) FE10_ROOT=$(cd "$HERE/../.." && pwd) ;;
    *) FE10_ROOT=$(cd "$HERE/../../../.." && pwd) ;;
  esac
fi
export FE10_ROOT FE10_PY DOLPHIN_EXE FE10_ISO
