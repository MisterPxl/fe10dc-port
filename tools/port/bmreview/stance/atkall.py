"""atkall.py MODES IDS... : attack films of all forms (or IDS), original (A) and mod (M), two games at once"""
import sys,os,subprocess
from concurrent.futures import ThreadPoolExecutor
import atk
modes=sys.argv[1]; ids=sys.argv[2:] or list(atk.A); jobs=[]
for z in "SML":
    l=[v for v in ids if atk.size(v)==z]; n=6 if z=="L" else 10
    for i in range(0,len(l),n):
        for m in modes: jobs.append((z,m,l[i:i+n]))
def job(k):
    n,(z,m,l)=k; name="P%s%02d"%(m,n)
    b="t/%s.bot"%name; open(b,"w").write("\n".join(["wait 3000","ready 6000","tutno 1"]+[x for v in l for x in atk.lines(v)]+["quit"])+"\n")
    r=subprocess.run(["./atk.sh",name,"org" if m=="A" else "mod",b],env={**os.environ,"CROP":atk.CROP[z]})
    log=open("runs/%s/run.log"%name,errors="replace").read()
    e=subprocess.run(["python3","enc.py",name,m],capture_output=True,text=True)
    return "%s rc %d %s lost %d gone %d\n%s"%(name,r.returncode,l,log.count(" lost ("),log.count("is gone"),e.stdout+e.stderr)
with ThreadPoolExecutor(2) as ex:
    for r in ex.map(job,enumerate(jobs)): print(r,flush=True)
print("alldone")
