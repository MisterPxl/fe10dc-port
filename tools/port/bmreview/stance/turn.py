"""clipX: standing battle clips turned to the original's facing (chest like the map model, face straight ahead)"""
import sys; sys.argv=["yaw.py"]
import re
exec(open("yaw.py").read().split('if __name__')[0])
os.makedirs("clipX",exist_ok=True)
def ry(d):
    a=math.radians(d); return [[math.cos(a),0,math.sin(a)],[0,1,0],[-math.sin(a),0,math.cos(a)]]
import os as _o; V=_o.environ.get("V","").split() or "v004 v005 v019 v042 v046 v094 v127".split()
def one(v,q):
    r=I[v]; f=r["moveB"].split("/")[1].split("~")[0]; ms=scn("/ymu/"+f); bs=scn("/zu/"+r["zu"]); mi=br.canonical_names(ms); bn={}
    for n in bs.nodes: bn.setdefault(n.name,n.index)
    g=lambda *k: next(bn[x] for x in k if x in bn)
    hip,nk,hd,L,R=g("Hips","_waist"),g("Neck","_neck"),bn["_head_"],g("LeftArm","_l_arm"),g("RightArm","_r_arm")
    A=head(ms,gmodel.GAnim(mapclip(f,"wait_1.ga")),mi["shoulder_l"],mi["shoulder_r"],True)
    an=gmodel.GAnim(open("clipC/%s_stand.ga"%q,"rb").read()); C=head(bs,an,L,R,False); turn=A-C; H=face(bs,an,False)+turn
    s,e=an.start_frame,an.end_frame; ch={}; fl={}
    for t in range(s,e+1):
        p=an.sample(t); W=bs.world_matrices(p); par=lambda i:bs.nodes[i].parent
        for i,d in p.items():
            fl[i]=d["flags"]
            for k,x in d["values"].items(): ch.setdefault(i,{}).setdefault(k,[]).append(x)
        Rw={i:br.rot(W[i]) for i in (hip,par(hip),nk,par(nk),hd,par(hd))}; T=ry(turn)
        new={hip:br.mul(T,Rw[hip]),nk:br.mul(ry(-H/2),br.mul(T,Rw[nk])),hd:br.mul(ry(-H),br.mul(T,Rw[hd]))}
        prw={hip:Rw[par(hip)],nk:br.mul(T,Rw[par(nk)]),hd:new[nk] if par(hd)==nk else br.mul(ry(-H/2),br.mul(T,Rw[par(hd)]))}
        for i in new:
            E=br.track_euler(bs.nodes[i],br.mul(br.tr(prw[i]),new[i])); fl[i]=fl.get(i,0)|0x10
            c=ch.setdefault(i,{})
            for k in range(3):
                l=c.setdefault(3+k,[]); l[t-s:]=[E[k]]
        # the hips' way over the ground turns too
        P=br.pos(W[par(hip)]); po=br.pos(W[hip]); assert max(abs(x) for x in P)<1e-3
        n=br.mul_v(T,po); c=ch[hip]; fl[hip]|=0x20
        for k in range(3): c.setdefault(6+k,[])[t-s:]=[n[k]]
    tr=[(i,fl[i],{k:(br.unwrap(x) if 3<=k<6 else x) for k,x in c.items()}) for i,c in sorted(ch.items())]
    assert all(len(x)==e-s+1 for _,_,c in tr for x in c.values())
    raw=br.write_ga(an,tr,s,e); open("clipX/%s_stand.ga"%q,"wb").write(raw)
    z=gmodel.GAnim(raw); wa,wz=bs.world_matrices(an.sample(s+5)),bs.world_matrices(z.sample(s+5)); ft=max((n.index for n in bs.nodes if n.name=="LeftFoot" or re.match(r"_l_(foot|ankle|toe|leg|knee)",n.name)),default=nk)
    ex=br.mul_v(ry(turn),br.pos(wa[ft])); print(q,"turn %.0f chest now %.0f (orig %.0f) face %.0f foot err %.3f"%(turn,head(bs,z,L,R,False),A,face(bs,z,False),max(abs(a-b) for a,b in zip(ex,br.pos(wz[ft])))))
for v in V:
    for q in (v,v+"n"): one(v,q)
