#!/usr/bin/env bash
# Adds "Radiant Dawn" with its icon to the desktop's application menu (~/.local/share/applications).
#
#   tools/linux/install_desktop.sh [PATH]
#
# PATH: the AppImage or the package folder's AppRun (default: dist/Radiant_Dawn-x86_64.AppImage,
# else dist/Radiant Dawn/AppRun). A moved AppImage needs this again (or: AppImage --install-desktop).
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
T="${1:-}"
if [[ -z "$T" ]]; then
  if [[ -f "$ROOT/dist/Radiant_Dawn-x86_64.AppImage" ]]; then T="$ROOT/dist/Radiant_Dawn-x86_64.AppImage"
  else T="$ROOT/dist/Radiant Dawn/AppRun"; fi
fi
T="$(realpath "$T")"
[[ -x "$T" ]] || { echo "error: $T not found or not executable (tools/linux/package.sh)" >&2; exit 1; }
exec "$T" --install-desktop
