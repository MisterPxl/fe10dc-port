"""poke.py: how much of the arm sticks through the thief's cloak: islands of arm pixels inside cloak, per frame and share"""
import sys,time; sys.path.insert(0,"t"); from cv import *
import battle_attacks as ba
from concurrent.futures import ProcessPoolExecutor
ZU=ba.plans("gen_j/motions")["thief1"][0]
def raw(n): # the clips before cloth_in
    k=st.CLOTH_IN.pop("thief1")
    try:
        import tempfile,shutil; d=tempfile.mkdtemp(dir="t"); shutil.copytree("gen_j/motions/thief1",d+"/thief1"); shutil.copy("gen_j/motions/units.txt",d)
        st.STANCES["thief1"]=("333",1.3,""); st.build(F,d,"thief1",ZU); ba.build(F,d,d,"thief1",ZU,ba.plans(d)["thief1"][1])
        r={x:open(d+"/thief1/%s.ga"%x,"rb").read() for x in n}
    finally: st.CLOTH_IN["thief1"]=k
    return r
def kind(r):
    if not r: return 0
    c=a=0
    for v in r[2]:
        for n,w in v[2]:
            if "Mant" in V.N[n]: c+=w
            elif re.search("Arm|Hand|Shoulder|hand",V.N[n]): a+=w
    return 2 if c>1.5 else 1 if a>1.5 else 0
import re
W=H=130; SC=9
def score(p,yaws=(30,120,180,240,330),el=35):
    q=br.pos(V.S.world_matrices(p)[V.N.index("Hips")]); tot=0
    for y in yaws:
        im,buf=view(p,W,H,SC,el,y,(q[0],q[1]-.5,q[2])); memo={}; K=[]
        for z,r in buf:
            i=id(r)
            if i not in memo: memo[i]=kind(r)
            K.append(memo[i])
        for j,k in enumerate(K):
            if k!=1: continue
            if all(any(K[j+d*s]==2 for s in range(1,9) if 0<=j+d*s<W*H) for d in (1,-1,W,-W)): tot+=1
    return tot
def one(j):
    n,t,data=j; 
    if not getattr(one,"l",0): load(ZU); one.l=1
    return n,t,[score(gmodel.GAnim(d).sample(t)) for d in data]
if __name__=="__main__":
    t0=time.time(); names=["bat_stand_any","bat_move_any","bat_att1_kn","bat_att2_kn"]; R=raw(names); load(ZU); bs=V.S
    SH=(0.0,.12,.2,.3); J=[]
    for n in names:
        data=[]
        for s in SH: st.CLOTH_IN["thief1"]=(r"thiMant",{"bat_":s},.35); data.append(st.cloth_in("thief1",bs,R[n],n) if s else R[n])
        e=gmodel.GAnim(R[n]).end_frame
        J+=[(n,t,data) for t in range(0,e+1,{"bat_stand_any":15,"bat_move_any":3}.get(n,4))]
    print(len(J),time.time()-t0,flush=True)
    T=[0]*4
    with ProcessPoolExecutor(6) as ex:
        for n,t,s in ex.map(one,J): print(n,t,s,flush=True); T=[a+b for a,b in zip(T,s)]
    print('sum',T); print(time.time()-t0)
