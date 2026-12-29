"""stand.py [ids]: out/id/<id>{A,B,C}.mp4 (20 pictures/s, one loop each) -> site/s/<id>.mp4, three variants one above the other; ends where all loops start again as well as possible"""
import subprocess,sys,os
from concurrent.futures import ThreadPoolExecutor
arm={l.split()[0]:l.split()[3]!="-" for l in open("all.txt")}; CRF=os.environ.get("CRF","27")
L={}
for l in open("idle.cnt"):
    a=l.split(); L[a[1],a[0]]=int(a[-1])
def box(v):
    # what differs between the variants, the two halves and over time is the figure; the ground stays the same
    W,H=111,120; P=[]
    for s in "ABC":
        c=2 if arm[v] else 1
        b=subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-i","out/id/%s%s.mp4"%(v,s),"-vf","select='not(mod(n,12))',scale=%d:%d:flags=area,format=gray"%(W*c,H),"-fps_mode","passthrough","-f","rawvideo","-"],capture_output=True).stdout
        for k in range(len(b)//(W*c*H)):
            f=b[k*W*c*H:(k+1)*W*c*H]
            for j in range(c): P.append(b"".join(f[y*W*c+j*W:y*W*c+(j+1)*W] for y in range(H)))
    on={k for k,z in enumerate(zip(*P)) if max(z)-min(z)>15}
    on={k for k in on if sum(k+o in on for o in (1,-1,W,-W,W+1,W-1,-W+1,-W-1))>=2}
    seen=set(); todo=[k for k in on if 35<k%W<76 and 50<k//W<104]
    while todo:
        k=todo.pop()
        if k in seen: continue
        seen.add(k); todo+=[k+o for o in (1,-1,W,-W,W+1,W-1,-W+1,-W-1,2,-2,2*W,-2*W,2*W+2,2*W-2,-2*W+2,-2*W-2,3,-3,3*W,-3*W) if k+o in on]
    xs=[k%W for k in seen]; ys=[k//W for k in seen]
    x0,x1,y0,y1=min(xs)*4-8,max(xs)*4+12,min(ys)*4-14,max(ys)*4+18
    h=max(y1-y0,(x1-x0)*480/446,230); h=min(h,480); w=h*446/480
    x=min(max((x0+x1-w)/2,0),446-w); y=min(max(y1-h+(h-(y1-y0))*.4,0),480-h)
    return tuple(int(t) for t in (w,h,x,y))
def job(v):
    n=[L[v,s] for s in "ABC"]
    T=min(range(max(40,max(n)),261),key=lambda t:(sum(min(t%k,k-t%k) for k in n)*6+t*.05))
    w,h=(720,388) if arm[v] else (480,516)
    a=[]
    for s in "ABC": a+=["-stream_loop","-1","-i","out/id/%s%s.mp4"%(v,s)]
    B=box(v); cr=("split[l][r];[l]crop=%d:%d:%d:%d[l1];[r]crop=%d:%d:%d:%d[r1];[l1][r1]hstack,"%(B+(B[0],B[1],B[2]+446,B[3])) if arm[v] else "crop=%d:%d:%d:%d,"%B)
    f=";".join("[%d]"%i+cr.replace("[l","[l%d"%i).replace("[r","[r%d"%i)+"scale=%d:%d:flags=lanczos,setsar=1[p%d]"%(w,h,i) for i in range(3))+";[p0][p1][p2]vstack=3,format=yuv420p"
    o="site/s/%s.mp4"%v
    r=subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-y"]+a+["-filter_complex",f,"-frames:v",str(T),"-c:v","libx264","-profile:v","high","-preset","slow","-crf",CRF,"-movflags","+faststart",o])
    print(v,B); return v,T,[min(T%k,k-T%k) for k in n],os.path.getsize(o),r.returncode
if __name__=="__main__":
    os.makedirs("site/s",exist_ok=True); tot=0; bad=[]
    for v,T,d,z,rc in ThreadPoolExecutor(3).map(job,sys.argv[1:] or list(arm)):
        tot+=z
        if rc or max(d)>3: bad.append((v,T,d,rc))
    print("total %.1f MB"%(tot/1e6),"jumps",len(bad),bad[:20])
