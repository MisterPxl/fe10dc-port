exec(open("skel.py").read().split("def tree")[0])
import re
for v in ARG:
    r=I[v]; f=r["moveB"].split("/")[1].split("~")[0]
    ms=gmodel.GScene(pack.open_file(F+"/ymu/"+f+"/pack.cmp").get("skeleton.g")); W=br.map_world(ms)
    bs=gmodel.GScene(pack.open_file(F+"/zu/"+r["zu"]+"/pack.cmp").get("skeleton.g")); B=bs.world_matrices()
    def ch(sc,W,i):
        o=[]
        while i>=0: o.append(i); i=sc.nodes[i].child
        return o
    std=re.compile(r"^(body|chest|head|shoulder|arm|hand|thigh|knee|foot|toe|_|all)",re.I)
    print(v,r["name"] if "name" in r else "",f,"MAP:"," | ".join(ms.nodes[ms.nodes[n.index].parent].name+">"+",".join("%s(%.0f %.0f %.0f)"%((ms.nodes[k].name,)+tuple(W[k][j][3] for j in range(3))) for k in ch(ms,W,n.index)) for n in ms.nodes if n.parent>0 and std.match(ms.nodes[n.parent].name) and not std.match(n.name)))
    std2=re.compile(r"^(Hips|Spine|Neck|_|all|Left(Shoulder|Arm|Fore|Hand|Up|Leg|Foot|Toe)|Right(Shoulder|Arm|Fore|Hand|Up|Leg|Foot|Toe))")
    print("   BAT",r["zu"]," | ".join(bs.nodes[n.parent].name+">"+"%s..%s x%d (%.1f %.1f %.1f)->(%.1f %.1f %.1f)"%((n.name,bs.nodes[ch(bs,B,n.index)[-1]].name,len(ch(bs,B,n.index)))+tuple(B[n.index][j][3] for j in range(3))+tuple(B[ch(bs,B,n.index)[-1]][j][3] for j in range(3))) for n in bs.nodes if n.parent>0 and std2.match(bs.nodes[n.parent].name) and (not std2.match(n.name) or "Armor" in n.name) and "Hand" not in bs.nodes[n.parent].name ))
