#!/bin/bash
# play.sh NAME SAVE BOT [PRESS] : a real map with the mod's own motions, silent, no window
W="$(cd "$(dirname "$0")" && pwd)"; O="$W/runs/$1"; rm -rf "${O:?}"; mkdir -p "$O/shots" "$O/user"; rm -rf "$O/nand"; cd "$W/../port"
exec env FE10_BATTLE_MODELS=1 "FE10_BATTLE_MODELS_MOTIONS=${MOT:-$W/gen/mods/battle-models/motions}" FE10_TRACE_DVD=1 FE10_USER_DIR="$O/user" FE10_NO_MODS_SETUP=1 FE10_SND_OUT=null FE10_NAND_DIR="$O/nand" FE10_NAND_TEMPLATE="$W/../../../private/saves/$2" FE10_FAST=1 FE10_OFFSCREEN=1280x960 FE10_SHOT_DIR="$O/shots" FE10_BOT="$3" FE10_AUTOPRESS="${4:-830:0x10:5,1230:0x10:5,1600:0x100:5}" FE10_QUIT_FRAME=${QUIT:-60000} build/port-gfx/fe10_host orig/RFEE01/files > "$O/run.log" 2>&1
