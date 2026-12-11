#!/bin/zsh
# Copies the player's saves and settings to a timestamped folder OUTSIDE the app and its user
# folder before an app update:
#   ~/Library/Application Support/Radiant Dawn Backups/<date-time>/   (nand/, settings.ini, ...)
# The user folder itself (~/Library/Application Support/Radiant Dawn) is never touched by
# make_app.sh (the app bundle holds no saves); this is the safety net on top.
# Sourced or run: prints the backup folder. Exit 1 when saves exist but could not be copied
# (the caller must then stop before replacing anything).
set -euo pipefail
USER_DIR="${FE10_USER_DIR:-$HOME/Library/Application Support/Radiant Dawn}"
BACKUPS="${FE10_BACKUP_DIR:-$HOME/Library/Application Support/Radiant Dawn Backups}"
[[ -d "$USER_DIR" ]] || { echo "no user folder yet, nothing to back up"; exit 0; }
# nothing changed since the newest backup (same saves and settings): keep that one, no new copy
last=$(ls -1d "$BACKUPS"/*(N/) 2>/dev/null | sort | tail -1)
if [[ -n "$last" ]]; then
  same=1
  for item in nand settings.ini rewind_uses.txt read_text.bin; do
    if [[ -e "$USER_DIR/$item" || -e "$last/$item" ]]; then
      diff -rq "$USER_DIR/$item" "$last/$item" >/dev/null 2>&1 || { same=0; break; }
    fi
  done
  if (( same )); then echo "saves unchanged since the last backup: $last"; exit 0; fi
fi
dst="$BACKUPS/$(date +%Y%m%d-%H%M%S)"
mkdir -p "$dst"
n=0
for item in nand settings.ini rewind_uses.txt read_text.bin; do
  [[ -e "$USER_DIR/$item" ]] || continue
  cp -cR "$USER_DIR/$item" "$dst/$item" || { echo "error: could not back up $item to $dst" >&2; exit 1; }
  n=$((n + 1))
done
if (( n == 0 )); then rmdir "$dst"; echo "nothing to back up"; exit 0; fi
# verify the save files arrived (same size)
if [[ -d "$USER_DIR/nand" ]]; then
  diff -rq "$USER_DIR/nand" "$dst/nand" >/dev/null || { echo "error: backup of nand differs from the original" >&2; exit 1; }
fi
# keep the newest 30 backups
for old in $(ls -1d "$BACKUPS"/*(N/) | sort | awk -v n=30 '{a[NR]=$0} END{for(i=1;i<=NR-n;i++)print a[i]}'); do rm -rf "$old"; done
echo "saves backed up: $dst"
