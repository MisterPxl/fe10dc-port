#!/bin/bash
# run.sh NAME MODE(org|mod|bat) LIST [still|film]   one game run over a lineup list, offscreen and silent
W="$(cd "$(dirname "$0")" && pwd)"; O="$W/runs/$1"; rm -rf "${O:?}"; mkdir -p "$O/user" "$O/nand" "$O/shots"
printf '[graphics]\nmsaa = 4\naspect = 4:3\n[rewind]\nenabled = off\n[checkpoints]\nenabled = off\n[map]\ndanger_zone = off\n' > "$O/user/settings.ini"
E=(FE10_LINEUP_TILE=${TILE:-34,41} FE10_LINEUP_FILM_WAY=6 FE10_LINEUP_POSES=1)
[ "$4" = film ] && { E+=(FE10_LINEUP_CURSOR=${CUR2:-30,41} FE10_LINEUP_FILM=${FILM:-48,2} "FE10_LINEUP_FILM_DIRS=${DIRS:-90:1:0:31.3:35.5,0:0:1:33:37.5}"); RES=${RES:-2560x1920}; CROP=${CROP:-2560,1920,640,680}; }
printf 'wait 3000\ncursor %s\nwait 200\nlineup 1 %s\nquit\n' "${CUR:-31 43}" "$W/list.$1" > "$O/lineup.bot"; cp "$3" "$W/list.$1"
if [ "$2" = org ]; then E+=(FE10_BATTLE_MODELS=0); else E+=(FE10_BATTLE_MODELS=1 "FE10_BATTLE_MODELS_MOTIONS=$W/motB"); fi
[ "$2" = bat ] && E+=("FE10_LINEUP_CLIPS=$W/clipC" "FE10_BATTLE_MODELS_MOTIONS=$W/motC")
[ "$2" = fix ] && E+=("FE10_LINEUP_CLIPS=$W/clipF" "FE10_BATTLE_MODELS_MOTIONS=$W/motF")
cd "$W/../port"
exec env "${E[@]}" FE10_USER_DIR="$O/user" FE10_NO_MODS_SETUP=1 FE10_SND_OUT=null FE10_NAND_DIR="$O/nand" FE10_NAND_TEMPLATE="$W/../../../private/saves/ch1_6_pp1" FE10_FAST=1 FE10_OFFSCREEN=${RES:-5120x3840} FE10_LINEUP_CROP=${CROP:-3900,1000,1100,1200} FE10_SHOT_DIR="$O/shots" FE10_BOT="$O/lineup.bot" FE10_AUTOPRESS="${PRESS-830:0x10:5,1230:0x10:5,1600:0x100:5}" FE10_QUIT_FRAME=${QUIT:-400000} ${HOST:-build/port-gfx/fe10_host} orig/RFEE01/files > "$O/run.log" 2>&1
