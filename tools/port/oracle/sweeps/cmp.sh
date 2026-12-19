cd "${FE10_ROOT:?source env.sh}"; export PYTHONIOENCODING=utf-8
for t in t1 t2; do echo "== $1 $t"; "${FE10_PY:-python3}" tools/port/oracle/oracle.py compare build/oracle/$1_d/$t.mem1.raw+build/oracle/$1_d/$t.mem2.raw build/oracle/$1_p/$t.fe10dump --ignore 'gamestate.cursor' --ignore 'gamestate.raw?0x9*' --ignore 'mind*' | grep -vE '^(dolphin|port|notes)' | cut -c1-200; done
