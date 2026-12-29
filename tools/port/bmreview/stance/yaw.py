"""heading (shoulder line) of standing poses: original vs clip, all forms"""
exec(open("skel.py").read().split("def tree")[0])
import glob,math,sys
def head(sc,a,l,r,mp):
    o=[]
    for f in range(a.start_frame,a.end_frame+1,max(1,(a.end_frame-a.start_frame)//8)):
        w=(br.map_world(sc,a.sample(f)) if mp else sc.world_matrices(a.sample(f))); d=[w[l][k][3]-w[r][k][3] for k in range(3)]
        o.append((d[0],d[2]))
    x=sum(p[0] for p in o); z=sum(p[1] for p in o); return math.degrees(math.atan2(-z,x))   # 0: faces +z, left shoulder at +x
def face(sc,a,mp):
    w0=br.map_world(sc) if mp else sc.world_matrices(); nm=("head","face1","Face_J0","_head_") if mp else ("_head_",)
    h=next((n.index for n in sc.nodes if n.name in nm),None)
    if h is None: return None
    x=z=0
    for f in range(a.start_frame,a.end_frame+1,max(1,(a.end_frame-a.start_frame)//8)):
        p=a.sample(f); w=br.map_world(sc,p) if mp else sc.world_matrices(p); d=br.mul(br.rot(w[h]),br.tr(br.rot(w0[h]))); x+=d[0][2]; z+=d[2][2]
    return math.degrees(math.atan2(x,z))
def mapclip(f,n):
    try: return pack.open_file(F+"/ymu/"+f+"/pack.cmp").get(n)
    except KeyError: return open(F+"/ymu/"+f+"/"+n,"rb").read()
def yaws(v,clip=None):
    r=I[v]; f=r["moveB"].split("/")[1].split("~")[0]; ms=scn("/ymu/"+f); bs=scn("/zu/"+r["zu"]); mi=br.canonical_names(ms); bn={}
    for n in bs.nodes: bn.setdefault(n.name,n.index)
    A=head(ms,gmodel.GAnim(mapclip(f,"wait_1.ga")),mi["shoulder_l"],mi["shoulder_r"],True); o={"A":A}
    for k,p in (("C",clip or "clipC/%s_stand.ga"%v),("Cn","clipC/%sn_stand.ga"%v),("B","motF/%s/wait_1.ga"%r["key"])):
        if os.path.exists(p): o[k]=head(bs,gmodel.GAnim(open(p,"rb").read()),bn["LeftArm"],bn["RightArm"],False)
    return o
def scn(d): return gmodel.GScene(pack.open_file(F+d+"/pack.cmp").get("skeleton.g"))
if __name__=="__main__":
    for v in ARG or sorted(I):
        try: print(v,{k:round(x) for k,x in yaws(v).items()})
        except Exception as e: print(v,"-",repr(e)[:60])
