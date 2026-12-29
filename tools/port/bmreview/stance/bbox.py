"""bbox.py RUN... : per id the box (0..1) of what changes between the 8 directions, and edge hits"""
import sys,os,subprocess,json,glob
from concurrent.futures import ProcessPoolExecutor
w,h=110,120
def one(a):
    r,i=a[:2]; L=.36*w if len(a)>2 and a[2] else 0
    b=subprocess.run(["ffmpeg","-loglevel","error","-start_number","0","-i","runs/%s/shots/%s_0_%%d.ppm"%(r,i),"-vf","scale=%d:%d:flags=area"%(w,h),"-f","rawvideo","-pix_fmt","gray","-"],capture_output=True).stdout
    n=w*h; f=[b[k*n:k*n+n] for k in range(len(b)//n)]
    d=[max(p)-min(p) for p in zip(*f)]
    th=20 if len(a)>2 and a[2] else 14
    on={k for k,v in enumerate(d) if v>th and k%w>=L}
    if L:   # only what hangs together with the figure in the middle: the rock at the top right flickers with the camera
        seen=set(); todo=[k for k in on if .42*w<k%w<.58*w and .35*h<k//w<.72*h]
        while todo:
            k=todo.pop()
            if k in seen: continue
            seen.add(k); todo+=[k+o for o in (1,-1,w,-w,w+1,w-1,-w+1,-w-1,2,-2,2*w,-2*w) if k+o in on]
        on=seen
    xs=[k%w for k in on]; ys=[k//w for k in on]
    return r,i,len(f),(min(xs),min(ys),max(xs)+1,max(ys)+1) if xs else None
if __name__=="__main__":
    jobs=[(r,i) for r in sys.argv[1:] for i in sorted({os.path.basename(x).split("_")[0] for x in glob.glob("runs/%s/shots/*.ppm"%r)})]
    out={}
    with ProcessPoolExecutor(4) as e:
        for r,i,n,b in e.map(one,jobs,chunksize=8): out[r+"/"+i]=b; (b is None or n!=8 or min(b[:2])<1 or b[2]>w-1 or b[3]>h-1) and print(r,i,n,b)
    old=json.load(open("bbox.json")) if os.path.exists("bbox.json") else {}
    old.update(out); json.dump(old,open("bbox.json","w"))
