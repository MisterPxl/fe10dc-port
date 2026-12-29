import sys,glob,subprocess,os
from concurrent.futures import ThreadPoolExecutor
run,suf,lst=sys.argv[1:]; S="runs/%s/shots/"%run
ids=[l.split()[0] for l in open(lst) if l.strip()]; big=open("big.ids").read().split(); mid=open("mid.ids").read().split()
def job(v):
    c="800:860:0:0" if v in big else "560:602:120:110" if v in mid else "400:430:200:235"
    src=[i for i in (v,v+"n") if i in ids]; n=[len(glob.glob(S+i+"_w0_*.ppm")) for i in src]
    if min(n)<2: return "%s%s frames %s"%(v,suf,n)
    # length where both loops start again (at most 200 pictures = 10 s)
    T=min(range(min(200,max(n)),201),key=lambda t:(sum(min(t%k,k-t%k) for k in n),t)) if len(n)>1 else n[0]
    a=[]; f=[]
    for j,i in enumerate(src):
        a+=["-stream_loop","-1","-framerate","20","-i",S+i+"_w0_%03d.ppm"]; f.append("[%d]crop=%s,scale=446:480:flags=lanczos[p%d]"%(j,c,j))
    f=";".join(f)+(";[p0][p1]hstack" if len(src)>1 else ";[p0]null")+",format=yuv420p"
    o="out/id/%s%s.mp4"%(v,suf)
    r=subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-y"]+a+["-filter_complex",f,"-frames:v",str(T),"-c:v","libx264","-preset","slow","-crf","25","-movflags","+faststart",o])
    open("idle.cnt","a").write("%s %s %s %d\n"%(suf,v,n,T)); return "" if r.returncode==0 and os.path.getsize(o)>5000 else v+suf+" encode"
bad=[x for x in ThreadPoolExecutor(3).map(job,[i for i in ids if not i.endswith("n")]) if x]
print(*bad,sep="\n",end=""); sys.exit(bool(bad))
