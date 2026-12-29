import json,sys,math,re,atk
sys.path.insert(0,"../port/tools/mods")
import battle_attacks as ba, battle_stances as st, battle_retarget as br
from battle_retarget import gmodel
F="../port/orig/RFEE01/files"; plan=ba.plans("gen/mods/battle-models/motions"); K=json.load(open("vkey.json"))
def feet(bs):
    f=[n.index for n in bs.nodes if re.fullmatch(r"_[lr]foot2?_",n.name)]
    return f or [n.index for n in bs.nodes if re.search("ToeBase1?$",n.name)] or [n.index for n in bs.nodes if n.name.endswith("Foot")]
def track(bs,raw):
    a=gmodel.GAnim(raw); W=[bs.world_matrices(a.sample(t)) for t in range(a.start_frame,a.end_frame+1)]
    cam=next((n.index for n in bs.nodes if n.name=="_cam_"),None); hip=next(n.index for n in bs.nodes if n.name in("Hips","_waist"))
    return a,W,cam,hip,feet(bs)
def slips(W,ft,sc):
    """per frame: smallest horizontal way of a foot near the ground (map units)"""
    P=[[br.pos(w[i]) for i in ft] for w in W]; lo=[min(p[k][1] for p in P) for k in range(len(ft))]; out=[0]
    for a,b in zip(P,P[1:]):
        d=[math.hypot(b[k][0]-a[k][0],b[k][2]-a[k][2])*sc for k in range(len(ft)) if (a[k][1]-lo[k])*sc<.5 and (b[k][1]-lo[k])*sc<.5]
        out.append(min(d) if d else 0)
    return out
if __name__=="__main__":
    for v in sys.argv[1:]:
        k=K[v]; zu,sc=plan[k["key"]]; bs=st.scene(F,"zu/"+zu)
        for a in("att1","att2"):
            w=k["w"]; raw=next((c for c in(st.clip(F,zu,x,a) for x in((w,) if w!="any" else("cr","br"))) if c),None)
            if not raw: continue
            an,W,cam,hip,ft=track(bs,raw); an2,W2,_,_,_=track(bs,open("gen_b/motions/%s/bat_%s_%s.ga"%(k["key"],a,w),"rb").read())
            hit=next((f for want in(0,2,0x12) for f,ev in st.event_sets(raw) if any(i==want for i,_ in ev)),0)-an.start_frame
            z=lambda W,n:[br.pos(x[n])[2]*sc for x in W]; X=lambda W,n:[br.pos(x[n])[0]*sc for x in W]
            h=z(W,hip); h2=z(W2,hip); n=len(W); s=slips(W,ft,sc); s2=slips(W2,ft,sc); q=range(0,n,max(1,n//14))
            print(v,a,zu,"n",n,"hit",hit,"slip raw %.1f ours %.1f"%(sum(s),sum(s2)),"feet",len(ft))
            print("   rawz",*["%.0f"%(h[i]-h[0]) for i in q],"| end %.1f x %.1f"%(h[-1]-h[0],X(W,hip)[-1]-X(W,hip)[0]),"\n   ourz",*["%.0f"%(h2[i]-h2[0]) for i in q],"| hit raw %.1f ours %.1f"%(h[hit]-h[0],h2[hit]-h2[0]))
