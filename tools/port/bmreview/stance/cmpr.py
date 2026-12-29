"""cmpr.py: the mod's running clips (motG bat_move_any) against the reviewed ones (clipF) at the reviewed rate: every joint"""
import json,sys,os
from concurrent.futures import ProcessPoolExecutor
sys.path.insert(0,"../port/tools/mods")
import battle_stances as bs
from battle_retarget import gmodel
P=json.load(open("picks.json")); I=json.load(open("info.json"))
def one(v):
    k=I[v]["key"]
    for w in ("any","sw","sp","ax","rd","kn","no"):
        r=cmp1(v,w)
        if len(r)<5 or r[2]=="max 0.000": return (w,)+r
    return ("DIFF",)+r
def cmp1(v,w):
    k=I[v]["key"]; ch,rate,_=bs.STANCES[k]
    g="motG/%s/bat_move_%s.ga"%(k,w); c="clipF/%s_move.ga"%v
    if not os.path.exists(c): c="clipC/%s_move.ga"%v
    if not os.path.exists(g): return v,k,"no clip",ch,rate
    if not os.path.exists(c): return v,k,"no reviewed clip"
    a,b=gmodel.GAnim(open(g,"rb").read()),gmodel.GAnim(open(c,"rb").read())
    sc=bs.scene("../port/orig/RFEE01/files","zu/"+I[v]["zu"]); n=a.end_frame; L=b.end_frame-b.start_frame; m=0
    for f in range(0,n+1,3):
        x,y=sc.world_matrices(a.sample(f)),sc.world_matrices(b.sample(b.start_frame+L*f/n))
        for i in range(len(x)): m=max(m,max(abs(x[i][r][3]-y[i][r][3]) for r in range(3)))
    raw=open(g,"rb").read(); mp=bs.map_clip("../port/orig/RFEE01/files",k.split("~")[0],"move_1.ga")
    st=lambda r:[f for f,e in bs.event_sets(r) if any(i==0x32 for i,_ in e)]
    return v,k,"max %.3f"%m,"cycle %d (reviewed %.1f)"%(n,L/rate),"steps",st(raw),"map",st(mp),gmodel.GAnim(mp).end_frame
if __name__=="__main__":
    V=[v for v in sorted(P) if P[v]["r"]==3]
    with ProcessPoolExecutor(8) as ex:
        for r in ex.map(one,V): print(*r)
