#!/bin/bash
# allst.sh DIR : battle_stances.py for all units, 8 at a time
cd "$(dirname "$0")"; mkdir -p t/st; python3 -c "
import sys;sys.path.insert(0,'../port/tools/mods')
import battle_stances as b
k=sorted(b.STANCES)
for i in range(8): print(','.join(k[i::8]))" > t/st.keys
i=0; while read -r k; do i=$((i+1)); python3 ../port/tools/mods/battle_stances.py $1 --files ../port/orig/RFEE01/files --only "$k" > t/st/$i 2>&1 & done < t/st.keys; wait; grep -l Traceback t/st/*; cat t/st/* | wc -l
