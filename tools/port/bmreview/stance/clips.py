#!/usr/bin/env python3
"""Battle clips for variant C + film list with speeds. Needs the keys in runs/sB*/run.log."""
import re,glob,json,collections,shutil
import sys; sys.argv=sys.argv[:1]
exec(open("WORK/stance.py").read().split("if __name__")[0])
import battle_retarget as br
W="WORK/"; out=W+"clipC/"; os.makedirs(out,exist_ok=True)
key={}
for f in glob.glob(W+"runs/sB*/run.log")+glob.glob(W+"runs/p_mod/run.log"):
    for l in open(f,errors="replace"):
        m=re.match(r"fe10-lineup: (\S+) key (.*) wait (\S+) move (\S+)",l)
        if m: key[m[1]]=(m[2].strip(),m[4])
plan={}
for l in open(W+"motC/units.txt",encoding="utf-8"):
    m=re.match(r"([^=#]+)=([^:]+):([a-zA-Z0-9_]*)\*([\d.]+)",l)
    if m: plan[m[1]]=(m[2],m[3],float(m[4]))
speed={}
for f in glob.glob(W+"runs/w_*/run.log"):
    c=collections.Counter()
    for l in open(f,errors="replace"):
        if l.startswith("fe10-pos"):
            a=l.split(); x,y=abs(float(a[5])),abs(float(a[6]))
            if min(x,y)<.001 and .02<max(x,y)<.3: c[round(max(x,y),3)]+=1
    if c: speed[f.split("/w_")[1].split("/")[0]]=c.most_common(1)[0][0]
jid={l.split()[1]:l.split()[0] for l in open(W+"jidv.txt")}; bj={j:v for v,j in jid.items()}
P1={"IRONSWORD":"sw","IRONLANCE":"sp","IRONAXE":"ax","IRONBOW":"bw","IRONKNIFE":"kn","LIVE":"rd","-":"cr"}
FLY=("dkn","pkn","bir","hawk","crow","tibar","naesa","egret","rieus","learn","erinc")
def ga(z,w,n):
    p=F+"/zu/%s/%s.pak"%(z,w)
    if not os.path.exists(p): return None
    try: return pack.Pack(open(p,"rb").read()).get("%s_%s.ga"%(n,w))
    except KeyError: return None
def scene(d): return gmodel.GScene(pack.open_file(d+"/pack.cmp").get("skeleton.g"))
def mapstance(folder,mv):
    d=F+"/ymu/"+folder; sc=scene(d); n=mv.split("/")[-1]
    try: b=pack.open_file(d+"/pack.cmp").get(n)
    except KeyError: b=open(d+"/"+n,"rb").read()
    a=gmodel.GAnim(b); idx=[x.index for x in sc.nodes if x.name in ("_s1_","_s2_") or re.match(r"(foot|toe|hand)_[lr]$",x.name)]
    if not idx: return None
    P=[]
    for f in range(a.start_frame,a.end_frame+1):
        w=br.map_world(sc,a.sample(f)); P.append([(m[0][3],m[1][3],m[2][3]) for m in w])
    lo=min(p[i][1] for p in P for i in idx); H=12
    c=[i for i in idx if min(p[i][1] for p in P)<lo+.1*H]
    v=sorted(-(P[k+1][b][2]-P[k][b][2]) for k in range(len(P)-1) for b in [min(c,key=lambda i:P[k][i][1]+P[k+1][i][1])])
    return statistics.median(v)
info={}; film=[]
rows=[l.split()[:4] for l in open(W+"all.txt")]
for v,pid,j,it in rows:
    sp=speed.get(jid.get(v) and v or bj.get(j,v)) or speed.get(bj.get(j)) or 0.083
    sp={0.083:1/12,0.042:1/24,0.111:1/9}.get(sp,sp)
    r={"speed":sp,"rate":1.0}; info[v]=r
    k,mv=key.get(v,("",""))
    if not k and mv.split("/")[1] in plan: k=mv.split("/")[1]; r["newC"]=1
    r["key"]=k; r["moveB"]=mv
    if k in plan:
        z,w0,sc=plan[k]; r["zu"]=z; w=P1.get(it,"mg")
        order=[w,w0,"cr","sw","sp","ax","mg","bw","kn","rd","no"]
        for x in order:
            b=ga(z,x,"pois")
            if b: open(out+v+"_stand.ga","wb").write(b); r["stand"]=x; break
        if it!="-":
            b=ga(z,"no","pois")
            if b: open(out+v+"n_stand.ga","wb").write(b); r["bare"]="no"
        if os.path.exists(out+v+"_move.ga"): os.remove(out+v+"_move.ga")
        for x in (w,"no") if w!="mg" else (w,"rd","no"):
            b=ga(z,x,"move")
            if b:
                open(out+v+"_move.ga","wb").write(b); r["move"]=x
                a=gmodel.GAnim(b); r["frames"]=a.end_frame-a.start_frame
                if not z.startswith(FLY):
                    s=stance(scene(F+"/zu/"+z),a)
                    try: o=mapstance(mv.split("/")[1].split("~")[0],mv)
                    except Exception as e: o=None; r["err"]=str(e)
                    r["bat"]=s and round(s[0]*sc,3); r["map"]=o and round(o,3)
                    # game speed in model units per frame; no slower a step than the original, no wilder than one loop in 20 (armour 30) frames
                    if s and s[0]>.02:
                        need=sp/.06/(s[0]*sc); low=max(1,o/(s[0]*sc)) if o and o>.05 else 1
                        r["rate"]=round(max(1,min(need,max(low,r["frames"]/(30 if sp<.05 else 20)))),2); r["slipC"]=round(1-r["rate"]*s[0]*sc/(sp/.06),2)
                    if o and o>.05: r["slipA"]=round(1-o/(sp/.06),2)
                break
json.dump(info,open(W+"info.json","w"),indent=0)
open(W+"filmC.txt","w").write("".join("%s %s %s %s %.5f %.3f\n"%(v,p,j,i,info[v]["speed"],info[v]["rate"]) for v,p,j,i in rows))
open(W+"filmAB.txt","w").write("".join("%s %s %s %s %.5f 1.0\n"%(v,p,j,i,info[v]["speed"]) for v,p,j,i in rows))
if __name__=="__main__":
    for v,r in info.items():
        if r.get("zu"): print(v,{k:x for k,x in r.items() if k!="moveB"})
    print("no key",[v for v in info if not info[v]["key"]])
