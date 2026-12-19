#!/bin/bash
# Stages the sweep scripts in build/oracle (the scripts expect that layout) and copies the port
# build there. Run once, and again after every rebuild of fe10_host.exe.
#   export DOLPHIN_EXE=/path/Dolphin.exe FE10_ISO=/path/RadiantDawn_Rev1.iso FE10_PY=/path/python.exe
#   bash tools/port/oracle/sweeps/setup.sh [build/port-gfx]
. "$(dirname "$0")/env.sh"
B=${1:-build/port-gfx}
O=$FE10_ROOT/build/oracle
mkdir -p "$O/exe" "$O/case"
cp "$HERE"/*.sh "$HERE"/*.py "$HERE"/*.bot "$HERE"/*.txt "$O/"
cp "$FE10_ROOT/$B"/fe10_host.exe "$FE10_ROOT/$B"/*.dll "$O/exe/" || { echo "no build in $B"; exit 1; }
echo "staged in $O. Cases go in $O/case/<name>/FE10_US.dat (name b<hex id> = a base save, others = a preparations save)."
echo "Then: bash build/oracle/turns4.sh <case> <chapter id>   (enemy phases, turns 1-4)"
echo "      bash build/oracle/act.sh <case> <chapter id>      (the bot plays 3 turns, Dolphin replays them)"
echo "Results: build/oracle/x4_<case>.cmp and y_<case>.cmp (same random state + differing values)."
