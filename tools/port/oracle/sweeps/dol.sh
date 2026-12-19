#!/bin/bash
# dol.sh NAME SAVE_DATA_DIR SCRIPT : one Dolphin run, output build/oracle/NAME
cd "${FE10_ROOT:?source env.sh}"
mkdir -p build/oracle/$1; rm -f build/oracle/$1/*.bmp; sed "s/@CH@/$4/;s/@R@/${RNG:-0x4671 0xba26 0x65ec}/" $3 > build/oracle/$1/script.txt
"${FE10_PY:-python3}" tools/port/oracle/dolphin_win.py --dolphin "${DOLPHIN_EXE:?set DOLPHIN_EXE}" \
 --game "${FE10_ISO:?set FE10_ISO}" --save "$2" --work build/oracle/$1 $DOLARGS build/oracle/$1/script.txt 2>&1 | tee build/oracle/$1.log
