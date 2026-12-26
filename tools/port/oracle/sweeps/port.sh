#!/bin/bash
# port.sh NAME CASE SCRIPT : one port run, output build/oracle/NAME
R=${FE10_ROOT:?source env.sh}; S=$R/build/oracle/$1; cd $R
rm -rf "$S/nand" "$S/user"; mkdir -p $S/shots $S/bin; cp build/oracle/exe/* $S/bin/
sed "s#@OUT@#$S#g;s/@R@/${RNG:-0x4671 0xba26 0x65ec}/" $3 > $S/script.bot
mkdir -p $S/user; printf "[map]\nbattle_models_on_map = off\n" > $S/user/settings.ini
env FE10_BOT=$S/script.bot FE10_USER_DIR=$S/user FE10_NAND_DIR=$S/nand FE10_NAND_TEMPLATE=$R/$2 FE10_OFFSCREEN=1280x830 FE10_RENDER_EVERY=8 \
 FE10_FAST=1 FE10_SND_OUT=null FE10_SHOT_DIR=$S/shots FE10_QUIT_FRAME=400000 FE10_AUTOPRESS="830:0x10:5,1230:0x10:5,1600:0x100:5,2000:0x100:5" $PENV \
 timeout ${TO:-900} $S/bin/fe10_host.exe > $S/out.log 2> $S/err.log
echo "port $1 exit $?"
