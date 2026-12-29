"""walkfin.py [ids]: out/w2/<id>{A,B,C}.mp4 -> site/w/<id>.mp4 (560x1944)"""
import subprocess,sys,os
from concurrent.futures import ThreadPoolExecutor
ids=sys.argv[1:] or [l.split()[0] for l in open("all.txt")]; CRF=os.environ.get("CRF","27")
def job(v):
    o="site/w/%s.mp4"%v; a=[]
    for s in "ABC": a+=["-i","out/w2/%s%s.mp4"%(v,s)]
    r=subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-y"]+a+["-filter_complex","vstack=3:shortest=1,format=yuv420p","-c:v","libx264","-profile:v","high","-preset","slow","-crf",CRF,"-movflags","+faststart",o])
    return v,r.returncode,os.path.getsize(o) if os.path.exists(o) else 0
if __name__=="__main__":
    os.makedirs("site/w",exist_ok=True); R=list(ThreadPoolExecutor(3).map(job,ids)); print("total %.1f MB"%(sum(r[2] for r in R)/1e6),"bad",[r for r in R if r[1] or r[2]<20000])
