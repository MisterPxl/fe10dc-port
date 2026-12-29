#!/usr/bin/env python3
"""pool.py JOBS.txt [N=2]: runs job lines (shell commands), N at a time. At most 3 games on this Mac in
total: when others need the slots, my newest runs are paused (SIGSTOP, my own children only)."""
import subprocess,sys,time,os,signal
jobs=[l.strip() for l in open(sys.argv[1]) if l.strip()]; N=min(2,int(sys.argv[2]) if len(sys.argv)>2 else 2)
run=[]   # [Popen, job, paused]
def others():
    out=subprocess.run(["ps","axo","pgid=,comm="],capture_output=True,text=True,errors="replace").stdout
    mine={r[0].pid for r in run}
    return sum(1 for l in out.splitlines() if l.rstrip().endswith("/fe10_host") and int(l.split(None,1)[0]) not in mine)
while jobs or run:
    for r in run[:]:
        if r[0].poll() is not None: run.remove(r); print(time.strftime("%H:%M:%S"),"done",r[0].returncode,r[1],flush=True)
    free=max(0,3-others())
    for i,r in enumerate(run):
        p=i>=free
        if p!=r[2]: os.killpg(r[0].pid,signal.SIGSTOP if p else signal.SIGCONT); r[2]=p
    while jobs and len(run)<min(N,free):
        j=jobs.pop(0); run.append([subprocess.Popen(["nice","-n","10","bash","-c",j],start_new_session=True),j,False]); print(time.strftime("%H:%M:%S"),"start",j,flush=True)
    time.sleep(1)
