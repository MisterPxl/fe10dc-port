#!/bin/bash
# regen.sh OUT key[,key]... : battle_retarget for some units, in parallel
cd "$(dirname "$0")"; o=$1; shift; mkdir -p $o.log
for k in "$@"; do python3 ../port/tools/mods/battle_retarget.py $o.$k --only $k > $o.log/$k 2>&1 & done; wait
mkdir -p $o; for k in "$@"; do cp -R $o.$k/. $o/ 2>/dev/null; cat $o.$k/units.txt >> $o.log/units; rm -rf "${o:?}.$k"; done; grep -h "trails\|motions\|Error\|rror:" $o.log/[a-z]*
