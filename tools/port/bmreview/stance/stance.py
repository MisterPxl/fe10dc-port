import sys,os,math,statistics
exec(open("WORK/survey.py").read().split("c=collections")[0])
from battle_retarget import gmodel
def pts(sc,a,step=1.0):
    """node positions per frame"""
    out=[]; f=a.start_frame
    while f<=a.end_frame:
        w=sc.world_matrices(a.sample(f)); out.append([(m[0][3],m[1][3],m[2][3]) for m in w]); f+=step
    return out
def stance(sc,a,skip=()):
    P=pts(sc,a); n=len(sc.nodes)
    if len(P)<4: return None
    # candidate nodes: move forward/back, reach close to the lowest level, are not the root
    cand=[]
    for i in range(n):
        nm=sc.nodes[i].name.lower()
        if any(k in nm for k in ("mant","cape","cloth","weapon","tail","_hand","_cam","skirt","robe","kage","shadow","hair","root","all")): continue
        ys=[p[i][1] for p in P]; zs=[p[i][2] for p in P]
        if max(zs)-min(zs)>1.0: cand.append((min(ys),i,max(ys)-min(ys),max(zs)-min(zs)))
    if not cand: return None
    lo=min(c[0] for c in cand); H=max(p[i][1] for p in P[:1] for i in range(n))-lo
    c=[i for y,i,_,_ in cand if y<lo+0.06*H]
    v=[]
    for k in range(len(P)-1):
        best=min(c,key=lambda i:P[k][i][1]+P[k+1][i][1])
        v.append(-(P[k+1][best][2]-P[k][best][2]))
    v.sort()
    return statistics.median(v), lo, H, [sc.nodes[i].name for i in c][:6]
if __name__=="__main__":
    for spec in sys.argv[1:]:
        kind,m,name=spec.split(":")
        d=F+"/"+kind+"/"+m
        pk=pack.open_file(d+"/pack.cmp"); sc=gmodel.GScene(pk.get("skeleton.g"))
        if kind=="ymu":
            try: b=pk.get(name)
            except KeyError: b=open(d+"/"+name,"rb").read()
        else:
            w,n=name.split("/"); b=pack.Pack(open(d+"/"+w+".pak","rb").read()).get(n)
        a=gmodel.GAnim(b); r=stance(sc,a)
        print(spec,a.start_frame,a.end_frame,r and "%.3f u/f lo %.2f H %.1f %s -> tile/f map %.4f"%(r[0],r[1],r[2],r[3],r[0]*.06))
