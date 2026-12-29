"""compose.py: per id one crop for A,B,C -> out/st/<id><S>.webp (8 directions, 8x1 rows: A with/without weapon, B, C) -> site/p/<id>.webp"""
import glob,os,json,subprocess,sys
from concurrent.futures import ProcessPoolExecutor
from bbox import one,w,h
RUN={"A":["LA","sA0","sA1","sA2","sA3"],"B":["LB","sB0","sB1","sB2","sB3"],"C":["LCn","LC","Csn"]+sorted(os.path.basename(x) for x in glob.glob("runs/Csm_*"))}
big={l.split()[0] for l in open("big.txt")}
def src(i,s):
    for r in RUN[s]:
        if (i in big)!=(r[0]=="L"): continue
        if os.path.exists("runs/%s/shots/%s_0_7.ppm"%(r,i)): return r
def job(v):
    ids=[v]+([v+"n"] if armed[v] else []); W,H=(2220,2250) if v in big else (1100,1200); bs=[]; miss=[]
    for i in ids:
        for s in "ABC":
            r=src(i,s)
            if not r: miss.append(i+s); continue
            b=one((r,i,v in big))[3]; b and bs.append(b)
    if miss: return v,"missing "+",".join(miss)
    # (the crystal of the map cursor stands at the left: the width comes from the right half, a turning figure is as wide to both sides)
    if v in big: bs=[(max(0,w-b[2]-2),)+b[1:] for b in bs]
    x0=min(b[0] for b in bs)*W/w; x1=max(b[2] for b in bs)*W/w; y0=min(b[1] for b in bs)*H/h; y1=max(b[3] for b in bs)*H/h
    cut=[n for n,c in(("l",x0<2),("t",y0<2),("r",x1>W-2),("b",y1>H-2)) if c]
    cw=max(x1-x0,(y1-y0)/1.1,420)*1.06; cw=min(cw,W,H/1.1); ch=cw*1.1
    x=min(max((x0+x1-cw)/2,0),W-cw); y=min(max((y0+y1-ch)/2,0),H-ch)
    rows=[]
    for s in "ABC":
        for i in ids:
            o="out/sh/%s%s.png"%(i,s); rows.append(o); subprocess.run(["ffmpeg","-loglevel","error","-y","-start_number","0","-i","runs/%s/shots/%s_0_%%d.ppm"%(src(i,s),i),"-vf","crop=%d:%d:%d:%d,scale=270:297:flags=area,tile=8x1"%(cw,ch,x,y),"-frames:v","1",o],check=True)
    subprocess.run(["ffmpeg","-loglevel","error","-y"]+[z for o in rows for z in ("-i",o)]+["-filter_complex","vstack=%d"%len(rows),"out/sh/%s.png"%v],check=True)
    subprocess.run(["cwebp","-quiet","-q","80","-m","5","out/sh/%s.png"%v,"-o","site/p/%s.webp"%v],check=True)
    for o in rows+["out/sh/%s.png"%v]: os.remove(o)
    return v,("cut "+"".join(cut) if cut else "")
armed={l.split()[0]:l.split()[3]!="-" for l in open("all.txt")}
if __name__=="__main__":
    os.makedirs("out/sh",exist_ok=True); os.makedirs("site/p",exist_ok=True)
    vs=sys.argv[1:] or list(armed)
    with ProcessPoolExecutor(4) as e:
        for v,m in e.map(job,vs):
            if m: print(v,m)
