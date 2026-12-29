"""chk.py GEN [IDS] : numbers of the converted attacks: feet that slide more than in the battle scene, joins, loop, reach"""
import sys,json
from slip import *
from concurrent.futures import ProcessPoolExecutor
G=sys.argv[1]
def one(v):
    k=K[v]; zu,sc=plan[k["key"]]; bs=st.scene(F,"zu/"+zu); w=k["w"]; ws=(w,) if w!="any" else("br","cr"); N=len(bs.nodes)
    op=lambda a:open("%s/%s/bat_%s_%s.ga"%(G,k["key"],a,w),"rb").read()
    pos=lambda W:[[br.pos(m) for m in x] for x in W]; pd=lambda A,B:sum(math.dist(x,y) for x,y in zip(A,B))/N*sc
    try: _,Wg,_,hip,ft=track(bs,op("ready"))
    except OSError: return v+" NO READY"
    guard=pos(Wg); hand=next((n.index for n in bs.nodes if n.name=="_r_hand_"),hip); T={}; o=[]
    for a in("att1","att2"):
        try: r=op(a)
        except OSError: continue
        raw=next((c for c in(st.clip(F,zu,x,a) for x in ws) if c),None) or st.clip(F,zu,ws[0],"att1")
        W=track(bs,r)[1]; Wr=track(bs,raw)[1]; P=pos(W); ev={i:f for f,e in reversed(st.event_sets(r)) for i,_ in e}; T[a]=(P,ev)
        s=slips(W,ft,sc); s0=slips(Wr,ft,sc); hit=ev.get(0,ev.get(2,ev.get(0x12,0)))
        z=[(p[hip][2]-guard[0][hip][2])*sc for p in P]
        sp=lambda M:[0]+[math.hypot(br.pos(y[hip])[0]-br.pos(x[hip])[0],br.pos(y[hip])[2]-br.pos(x[hip])[2])*sc for x,y in zip(M,M[1:])]
        vis=lambda q,M:sum(a for a,h in zip(q,sp(M)) if h<.45 and a>.05)
        jump=max(max(math.dist(p[i],q[i]) for i in (hip,)+tuple(ft)) for p,q in zip(P,P[1:]))*sc
        o.append("%s n%3d hit%3d VIS %4.1f (raw %4.1f) end %.2f loop %s hand %.1f z %.1f..%.1f jump %.1f"%(a,len(W),hit,vis(s,W),vis(s0,Wr),min(pd(P[-1],g) for g in guard[::6]),"%.2f"%pd(P[ev[3]],P[ev[4]]) if 3 in ev and 4 in ev else "-",max(p[hand][2] for p in P[max(0,hit-3):hit+4])*sc,min(z),max(z),jump))
    if "att2" in T:
        a,b=T["att1"],T["att2"]; o.append("chain %s->%s %.2f"%(a[1].get(5),b[1].get(6),pd(a[0][a[1].get(5,-1)],b[0][b[1].get(6,0)])))
    return "%s %-8s %-13s "%(v,atk.A[v][1][4:12],k["key"])+"\n      ".join(o)
if __name__=="__main__":
    P=json.load(open("wahl_kampf_1226.json"))
    with ProcessPoolExecutor(6) as e:
        for r in e.map(one,sys.argv[2:] or [v for v in P if P[v]["w"]!="karte"]): print(r)
