#!/bin/bash
# act.sh CASE CH : the bot plays 3 turns on the port (army), Dolphin replays the same actions; y_CASE_{p,d}, y_CASE.cmp
cd "${FE10_ROOT:?source env.sh}"; n=y_$1; k=prep; [[ $1 = b* ]] && k=base; kd=$k; [ $1 = b11 ] && kd=base11
PY="${FE10_PY:-python3}"; O=build/oracle; rm -f $O/${n}_d/*.raw
[ -f build/oracle/case/$1/FE10_US.dat ] || { echo "no case $1"; exit 1; }
if [ -z "$DOLONLY" ]; then rm -f $O/${n}_p/*.fe10dump; bash $O/port.sh ${n}_p $O/case/$1 $O/${k}A.bot > $O/$n.port 2>&1; fi
$PY $O/mkact.py dol $O/${n}_p/err.log $kd $O/$n.txt
timeout ${DTO:-1500} bash $O/dol.sh ${n}_d $O/case/$1 $O/$n.txt $2 > /dev/null 2>&1
for t in t1 a1 t2 a2 t3; do echo "== $1 $t"; [ -f $O/${n}_d/$t.mem1.raw ] && $PY tools/port/oracle/oracle.py compare $O/${n}_d/$t.mem1.raw+$O/${n}_d/$t.mem2.raw $O/${n}_p/$t.fe10dump --ignore 'gamestate.cursor' --ignore 'gamestate.raw?0x9*' --ignore 'mind*' 2>&1 | grep -vE '^(dolphin|port|notes)' | cut -c1-200 || echo "no dolphin dump"; done > $O/$n.cmp
rm -rf $O/${n}_d/user $O/${n}_p/bin
echo "$1 $(cat $O/$n.port | tr '\n' ' ') | acts $(grep -c '^act' $O/$n.txt) | $(grep -oE '[0-9]+ differ|no dolphin dump|No such file' $O/$n.cmp | tr '\n' ' ') | $(grep -cE 'same state' $O/$n.cmp) rng ok | $(grep -a FAILED $O/${n}_d.log | head -1 | cut -c1-110)"
