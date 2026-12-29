"""comb.py IDS... : original over mod in one clip -> site2/v/<id>.mp4 (4 at once)"""
import sys,os,subprocess
from concurrent.futures import ThreadPoolExecutor
def dur(f): return float(subprocess.run(["ffprobe","-v","error","-show_entries","format=duration","-of","csv=p=0",f],capture_output=True,text=True).stdout or 0)
def one(v):
    a,b=["out/atk/%s%s.mp4"%(v,m) for m in "AM"]; o="site2/v/%s.mp4"%v
    if not(os.path.exists(a) and os.path.exists(b)): return v+" MISSING"
    if os.path.exists(o) and os.path.getmtime(o)>max(os.path.getmtime(a),os.path.getmtime(b)): return None
    x,y=dur(a),dur(b); m=max(x,y)
    f="[0]tpad=stop_mode=clone:stop_duration=%.3f[a];[1]tpad=stop_mode=clone:stop_duration=%.3f[b];[a][b]vstack,trim=0:%.3f,format=yuv420p"%(m-x+.1,m-y+.1,m)
    r=subprocess.run(["nice","ffmpeg","-loglevel","error","-y","-i",a,"-i",b,"-filter_complex",f,"-an","-c:v","libx264","-preset","slow","-crf","25","-g","30","-movflags","+faststart",o],capture_output=True,text=True)
    return "%s %.1f %.1f %s"%(v,x,y,r.stderr[:200]) if r.returncode or abs(x-y)>.25 else None
ids=sys.argv[1:] or [l.split()[0] for l in open("all.txt")]
with ThreadPoolExecutor(4) as e:
    for r in e.map(one,ids):
        if r: print(r)
print(sum(os.path.getsize("site2/v/"+f) for f in os.listdir("site2/v"))/1e6,"MB",len(os.listdir("site2/v")))
