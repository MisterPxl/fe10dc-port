#!/bin/bash
# atk.sh NAME org|mod BOT : attack films in the real map, silent, no window
W="$(cd "$(dirname "$0")" && pwd)"; O="$W/runs/$1"; rm -rf "${O:?}"; mkdir -p "$O/shots" "$O/user"; cd "$W/../port"
printf '[graphics]\nmsaa = 4\naspect = 4:3\n[rewind]\nenabled = off\n[checkpoints]\nenabled = off\n[map]\ndanger_zone = off\n[battle]\nanims = map\n' > "$O/user/settings.ini"
M=(FE10_BATTLE_MODELS=0); [ "$2" = mod ] && M=(FE10_BATTLE_MODELS=1 "FE10_BATTLE_MODELS_MOTIONS=${MOT:-$W/gen/mods/battle-models/motions}")
exec env "${M[@]}" FE10_USER_DIR="$O/user" FE10_NO_MODS_SETUP=1 FE10_SND_OUT=null FE10_NAND_DIR="$O/nand" FE10_NAND_TEMPLATE="$W/../../../private/saves/ch1_6_pp1" FE10_TRACE_DVD=1 FE10_FILM_FOLLOW=1 FE10_FAST=1 FE10_OFFSCREEN=${RES:-2560x1920} FE10_LINEUP_CROP=${CROP:-2560,1920,720,620} FE10_SHOT_DIR="$O/shots" FE10_BOT="$W/$3" FE10_AUTOPRESS="830:0x10:5,1230:0x10:5,1600:0x100:5" FE10_QUIT_FRAME=${QUIT:-400000} build/port-gfx/fe10_host orig/RFEE01/files > "$O/run.log" 2>&1
