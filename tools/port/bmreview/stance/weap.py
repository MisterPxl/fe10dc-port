import json,os,sys,re,collections
M="gen/mods/battle-models/motions/"
d=json.load(open("t/items.json")); d=d.get("items",d) if isinstance(d,dict) else d
if len(sys.argv)<2: print(collections.Counter(i["type"] for i in d)); 
def pick(ty,rng):
    for i in d:
        if i["type"]==ty and (i["range_max"]>1)==rng and "FORGE" not in i["iid"] and i["uses"]>0: return i["iid"][4:]
W={"sw":pick("sword",0),"ms":pick("sword",1),"sp":pick("lance",0),"ja":pick("lance",1),"ax":pick("axe",0),"ha":pick("axe",1),"bw":pick("bow",1),"bg":pick("ballista",1),"kn":pick("knife",0),"kt":pick("knife",1),"rd":pick("rod",1) or pick("staff",1) or "LIVE"}
if len(sys.argv)<2: print(W)
I=json.load(open("info.json")); L={}
for l in open("all.txt"):
    v,p,j,i=l.split()[:4]; k=I[v]["key"]
    if not os.path.isdir(M+k): continue
    c={f[10:-3] for f in os.listdir(M+k) if f.startswith("bat_stand_")}|{f[9:-3] for f in os.listdir(M+k) if f.startswith("bat_move_")}
    for w in sorted(c&set(W)):
        if W[w]: L[v+w]=(p,j,W[w],k,w)
if len(sys.argv)<2:
    R=[(a,)+b[:3] for a,b in L.items()]; h=len(R)//2
    for n,x in (("w1",R[:h]),("w2",R[h:])): open("jw/"+n,"w").writelines(" ".join(q)+"\n" for q in x)
    print(len(R))
else:
    ok=0; al={"ms":"sw","ja":"sp","ha":"ax","kt":"kn"}
    for r in tuple(sys.argv[1:]):
        for m in re.finditer(r"fe10-lineup: (\S+) key (\S+) wait (\S+) move (\S+)",open("runs/%s/run.log"%r,errors="replace").read()):
            p,j,it,k,w=L.pop(m[1]); g=[]
            for what,got in (("bat_stand_",m[3]),("bat_move_",m[4])):
                have=[f for f in os.listdir(M+k) if f.startswith(what)]
                e=next((what+c+".ga" for c in (w,al.get(w,w),"any") if what+c+".ga" in have),None)
                gf=got.rsplit("/",1)[1] if "/" in got else got
                g.append(gf==e if e else not gf.startswith("bat_"))
            if all(g): ok+=1
            else: print("WRONG",m[0])
    print(ok,"right; not shown",list(L))
