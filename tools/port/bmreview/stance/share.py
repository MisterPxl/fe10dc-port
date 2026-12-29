import sys,json,hashlib,collections; sys.path.insert(0,"../port/tools/mods")
import battle_stances as st, battle_attacks as ba
F="../port/orig/RFEE01/files"; I=json.load(open("info.json")); vk=json.load(open("vkey.json")); P=json.load(open("wahl_kampf_final.json"))
U={l.split("=")[0]:l.split("=",1)[1].split(":")[0] for l in open("build_mod/battle-models/motions/units.txt") if "=" in l and l[0]!="#"}
done={}; 
for v,r in I.items(): done.setdefault(r["key"],v)
open_=[k for k in U if k not in done]
def sig(k):
    o={}
    for w in ba.WEAPONS+("cr","br","no"):
        for a in ("pois","move","att1","att2"):
            try: c=st.clip(F,U[k],w,a)
            except Exception: c=None
            if c: o[w,a]=hashlib.md5(c).hexdigest()
    return o
S={k:sig(k) for k in U}
names={l.split()[0]:l.split()[1][4:] for l in open("all.txt")}
for k in open_:
    best=[]
    for d in done:
        a,b=S[k],S[d]; com=[x for x in a if x in b]
        if not com: continue
        same=[x for x in com if a[x]==b[x]]
        if same: best.append((len(same),len(com),d,names[done[d]],P.get(done[d],{}).get("w") if done[d] in P else next((P[v]["w"] for v in vk if vk[v]["key"]==d),"-"),st.STANCES.get(d,("---",0,""))[0],sorted({w for w,_ in same})))
    best.sort(key=lambda t:-t[0]/t[1]*1000-t[0])
    print(k,U[k],"has",sorted({"%s"%w for w,_ in S[k]}),"|",best[:5] or "NONE")
