import sys,json,math; sys.path.insert(0,"t"); sys.path.insert(0,"../port/tools/mods")
from concurrent.futures import ProcessPoolExecutor
import battle_stances as st, battle_retarget as br
from battle_retarget import gmodel
F="../port/orig/RFEE01/files"; I=json.load(open("info.json")); vk=json.load(open("vkey.json")); P=json.load(open("wahl_kampf_final.json"))
U={l.split("=")[0]:l.split("=",1)[1].split(":")[0] for l in open("build_mod/battle-models/motions/units.txt") if "=" in l and l[0]!="#"}
names={l.split()[0]:l.split()[1][4:] for l in open("all.txt")}
done={}
for v,r in sorted(I.items()): done.setdefault(r["key"],[]).append(v)
W=("sw","sp","ax","bw","ja","ha","kn","mg","rd","cr","br","no")
B=("Spine","Spine1","Spine2","Head","LeftArm","RightArm","LeftForeArm","RightForeArm","LeftUpLeg","RightUpLeg","LeftLeg","RightLeg")
def feat(k):
    try: sc=st.scene(F,"zu/"+U[k])
    except Exception as e: return k,{}
    ix={n.name:n.index for n in sc.nodes}; use=[b for b in B if b in ix]; o={}
    for w in W:
        for a in ("pois","move","att1","att2"):
            c=st.clip(F,U[k],w,a)
            if not c: continue
            g=gmodel.GAnim(c); n=g.end_frame-g.start_frame; R=[]
            for q in range(6):
                m=sc.world_matrices(g.sample(g.start_frame+n*q/5.0)); R.append({b:[m[ix[b]][r][0] for r in range(3)]+[m[ix[b]][r][1] for r in range(3)] for b in use})
            o[w+" "+a]=(n,R)
    return k,o
def nrm(v): l=math.sqrt(sum(x*x for x in v)) or 1; return [x/l for x in v]
def diff(a,b):
    if abs(a[0]-b[0])>2: return 99
    s=[]
    for x,y in zip(a[1],b[1]):
        for j in set(x)&set(y):
            for r in (slice(0,3),slice(3,6)): s.append(math.degrees(math.acos(max(-1,min(1,sum(p*q for p,q in zip(nrm(x[j][r]),nrm(y[j][r]))))))))
    return sum(s)/len(s) if s else 99
if __name__=="__main__":
    with ProcessPoolExecutor(8) as e: S=dict(e.map(feat,U))
    dec={}
    for k,vs in done.items():
        w=next((P[v]["w"] for v in vk if vk[v]["key"]==k and v in P),None); dec[k]=(names[vs[0]],vs[0],w,st.STANCES.get(k,("---",0,""))[0])
    out={}
    for k in U:
        if k in done: continue
        r=[]
        for d in done:
            if d not in S: continue
            c=[x for x in S[k] if x in S[d]]
            q={x:diff(S[k][x],S[d][x]) for x in c}
            r.append((sorted(x for x in q if q[x]<4),d,dec[d],{x:round(q[x],1) for x in q if q[x]<12}))
        g={}
        for a in("pois","move","att"):
            l=[(d,)+t for s,d,t,q in r if any(x.split()[1].startswith(a) and x.split()[0]!="no" for x in s)]
            g[a]=[(x[1],x[3] if a=="att" else x[4]) for x in l]
        out[k]=g; print(k,U[k],{a:(x[:9],len(x)) for a,x in g.items()})
    json.dump(out,open("t/share2.json","w"))
