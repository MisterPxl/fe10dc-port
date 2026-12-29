"""enc.py RUN SUFFIX: every attack film of a run -> out/atk/<id><SUFFIX>.mp4 (walk, change of form, attack one after the other), then the raw pictures go"""
import sys,os,glob,re,subprocess
from concurrent.futures import ThreadPoolExecutor
run,suf=sys.argv[1:]; S="runs/%s/shots/"%run; os.makedirs("out/atk",exist_ok=True)
F={}
for f in sorted(glob.glob(S+"v*_*_*.ppm")):
    m=re.match(r"(v\d+)_([wta])_",os.path.basename(f)); F.setdefault(m[1],{}).setdefault(m[2],[]).append(f)
def job(v):
    p=F[v]; L=[x for k in "wta" for x in p.get(k,[])]
    n=S+v+".txt"; open(n,"w").write("".join("file '%s'\nduration 0.0333333\n"%os.path.basename(x) for x in L))
    o="out/atk/%s%s.mp4"%(v,suf)
    r=subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-y","-r","30","-f","concat","-safe","0","-i",n,"-vf","scale=720:620:flags=area,format=yuv420p","-r","30","-c:v","libx264","-preset","fast","-crf","16",o])
    if r.returncode==0:
        for x in L: os.remove(x)
    return "%s%s w%d t%d a%d"%(v,suf,len(p.get("w",[])),len(p.get("t",[])),len(p.get("a",[])))
for r in ThreadPoolExecutor(3).map(job,sorted(F)): print(r)
