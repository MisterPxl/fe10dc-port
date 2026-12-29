#!/bin/bash
# builds bmlineup.cpp into a second program, the running one stays as it is
cd "$(dirname "$0")/../port/build/port-gfx"; bash still2/c.sh 2>&1 | tail -5; bash still2/l.sh 2>&1 | grep -v "^ld: warning"; ls -la still2/fe10_host
