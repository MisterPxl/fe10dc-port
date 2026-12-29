"""cmpo.py: standing pictures of the mod itself (runs O1-O3) against the reviewed picks"""
import json,os,sys
from concurrent.futures import ProcessPoolExecutor
import sheet
P=json.load(open("picks.json")); I=json.load(open("info.json")); arm={l.split()[0]:l.split()[3]!="-" for l in open("all.txt")}
FS={"FsS","FsB","FsT"}
def rd(p):
    b=open(p,"rb").read(); w,h=map(int,b[3:20].split(b"\n")[0].split()); return w,h,b[-w*h*3:]
def diff(q):
    a,b=rd(q[0]),rd(q[1])
    if a[0]==b[0]==2220:   # without the map cursor at the left
        a,b=[(w,h,b''.join(p[y*w*3+1650:(y+1)*w*3] for y in range(0,2050,3))) for w,h,p in (a,b)]
    if a[:2]!=b[:2]: return 999
    x,y=a[2][1::21],b[2][1::21]   # green of every 7th pixel
    return round(100*sum(abs(i-j)>40 for i,j in zip(x,y))/len(x),2)
def ref(i,c):
    for r in ("FsT","FsB","FsS"):
        if os.path.exists("runs/%s/shots/%s_0_7.ppm"%(r,i)): return r
    return sheet.src(i,"ABC"[c-1])
if __name__=="__main__":
    J=[];bad=[]
    for v in P:
        for i,c in ((v,P[v]["a"] or P[v]["b"]),)+(((v+"n",P[v]["b"]),) if arm[v] else ()):
            o=next((r for r in ("O4","O1","O2","O3") if os.path.exists("runs/%s/shots/%s_0_7.ppm"%(r,i))),None); r=ref(i,c)
            if not o or not r: bad.append((i,"missing",o,r)); continue
            for d in (0,3,6): J.append((i,c,I[v]["key"],r,"runs/%s/shots/%s_0_%d.ppm"%(o,i,d),"runs/%s/shots/%s_0_%d.ppm"%(r,i,d)))
    with ProcessPoolExecutor(6) as ex: R=list(ex.map(diff,[j[4:] for j in J],chunksize=8))
    m={}
    for j,x in zip(J,R): m.setdefault(j[:4],[]).append(x)
    print(len(m),"compared,",sum(max(x)<=.3 for x in m.values()),"equal"); [print(*k,x) for k,x in m.items() if max(x)>.3]; print("missing",[b[0] for b in bad])
