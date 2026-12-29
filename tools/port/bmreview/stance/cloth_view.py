import sys,math,collections; sys.path.insert(0,"../port/tools/mods")
import battle_stances as st, battle_retarget as br
from battle_retarget import gmodel
sys.path.insert(0,"../port/tools/formats")
from tpl import TPL
from propview import write_png
F="../port/orig/RFEE01/files"
pk=st.pack.open_file(F+"/zu/micU/pack.cmp"); M=gmodel.GModel(pk.get("body.gs")); S=gmodel.GScene(pk.get("skeleton.g"))
T=[im.decode() for im in TPL(open(F+"/zu/micU/micU.tpl","rb").read()).images]
N=[n.name for n in S.nodes]
def pose(raw,t,off={}):
    p=gmodel.GAnim(raw).sample(t)
    for name,d in off.items():
        i=N.index(name); m=S.nodes[i].local_matrix(); q=p.setdefault(i,{"flags":0,"values":{}}); q["flags"]|=0x20
        for k in range(3): q["values"][6+k]=q["values"].get(6+k,m[k][3])+d[k]
    return p
def tris(p):
    env=M.envelope.skinned(S,p) if M.envelope else None
    W=S.world_matrices(p); sk=S.skin_matrices(W)
    for mi,me in enumerate(M.meshes):
        mat=M.materials[me.material]; tx=T[mat.layers[0].texture] if mat.layers else None
        for tri in me.triangles():
            o=[]
            for v in tri:
                if me.uses_envelope: q=env[v["pos"]][0]; inf=M.envelope.vertices[v["pos"]]["influences"]; m=sk[me.node] if 0<=me.node<len(sk) else None
                else:
                    q=M.positions[v["pos"]]; n=me.palette[v.get("pnmtx",0)//3] if me.palette else me.node; inf=[(n,1.0)]; m=sk[n]
                if m: q=gmodel.mat_apply(m,q)
                o.append((q,M.texcoords[v["tex0"]] if "tex0" in v and M.texcoords else (0,0),inf))
            yield mi,mat.name,tx,o
def view(p,W,H,sc,el,yaw,cen,only=None):
    e=math.radians(el); y0=math.radians(yaw); buf=[(-1e9,None)]*(W*H); im=bytearray(b"\x40\x60\x40"*(W*H))
    def pr(q):
        x,y,z=(q[i]-cen[i] for i in range(3)); x,z=x*math.cos(y0)-z*math.sin(y0),x*math.sin(y0)+z*math.cos(y0)
        return W/2+z*sc, H/2-(y*math.cos(e)+x*math.sin(e))*sc, y*math.sin(e)-x*math.cos(e)
    for mi,mn,tx,o in tris(p):
        a,b,c=(pr(v[0]) for v in o); d=(b[0]-a[0])*(c[1]-a[1])-(c[0]-a[0])*(b[1]-a[1])
        if abs(d)<1e-6: continue
        for py in range(max(0,int(min(a[1],b[1],c[1]))),min(H-1,int(max(a[1],b[1],c[1]))+1)+1):
            for px in range(max(0,int(min(a[0],b[0],c[0]))),min(W-1,int(max(a[0],b[0],c[0]))+1)+1):
                u=((px-a[0])*(c[1]-a[1])-(c[0]-a[0])*(py-a[1]))/d; v=((b[0]-a[0])*(py-a[1])-(px-a[0])*(b[1]-a[1]))/d
                if u<0 or v<0 or u+v>1: continue
                z=a[2]+u*(b[2]-a[2])+v*(c[2]-a[2]); k=py*W+px
                if z<=buf[k][0]: continue
                col=(200,200,200)
                if tx:
                    w,h,D=tx; s=(1-u-v)*o[0][1][0]+u*o[1][1][0]+v*o[2][1][0]; t=(1-u-v)*o[0][1][1]+u*o[1][1][1]+v*o[2][1][1]
                    j=(int(t%1*h)%h*w+int(s%1*w)%w)*4; 
                    if D[j+3]<100: continue
                    col=D[j:j+3]
                buf[k]=(z,(mi,mn,o)); im[k*3:k*3+3]=bytes(col)
    return im,buf
def bones(buf,W,box):
    c=collections.Counter(); m=collections.Counter()
    for y in range(box[1],box[3]):
        for x in range(box[0],box[2]):
            r=buf[y*W+x][1]
            if r:
                m[r[1]+str(r[0])]+=1
                for v in r[2]:
                    for n,w in v[2]: c[N[n]]+=w/3
    return m.most_common(6),[(a,round(b)) for a,b in c.most_common(10)]
