"""result.py: corrected forms, original over new: site/f/s/<id>.mp4 standing, site/f/w/<id>.mp4 walking, site/f/p/<id>.webp eight directions"""
import json,os,sys,subprocess
from concurrent.futures import ThreadPoolExecutor
src=open("stand.py").read().split("def job")[0].replace('for s in "ABC"','for s in "AF"'); sv=sys.argv; exec(src)
import sheet; from bbox import one,w as BW,h as BH
P=json.load(open("picks.json")); IDS=sv[1:] or [v for v in P if P[v]["t"]]+["v050"]
ff=["ffmpeg","-nostdin","-loglevel","error","-y"]
X=["-c:v","libx264","-profile:v","high","-preset","slow","-crf","24","-movflags","+faststart"]
for d in "swp": os.makedirs("site/f/"+d,exist_ok=True)
sheet.RUN["F"]=["FsB","FsS"]
def srcF(i,s):
    if s!="F": return sheet.src(i,s)
    return next((r for r in ("FsB","FsS") if os.path.exists("runs/%s/shots/%s_0_7.ppm"%(r,i))),None)
def job(v):
    n=[L[v,s] for s in "AF"]; a=[]
    T=min(range(max(40,max(n)),261),key=lambda t:(sum(min(t%k,k-t%k) for k in n)*6+t*.05))
    w,h=(720,388) if arm[v] else (480,516); B=box(v)
    for s in "AF": a+=["-stream_loop","-1","-i","out/id/%s%s.mp4"%(v,s)]
    f=";".join("[%d]"%i+("split[l%d][r%d];[l%d]crop=%d:%d:%d:%d[a%d];[r%d]crop=%d:%d:%d:%d[b%d];[a%d][b%d]hstack,"%((i,i,i)+B+(i,i)+(B[0],B[1],B[2]+446,B[3])+(i,i,i)) if arm[v] else "crop=%d:%d:%d:%d,"%B)+"scale=%d:%d:flags=lanczos,setsar=1[p%d]"%(w,h,i) for i in (0,1))
    subprocess.run(ff+a+["-filter_complex",f+";[p0][p1]vstack,format=yuv420p","-frames:v",str(T)]+X+["site/f/s/%s.mp4"%v],check=True)
    subprocess.run(ff+["-i","out/w2/%sA.mp4"%v,"-i","out/w2/%sF.mp4"%v,"-filter_complex","vstack=shortest=1,format=yuv420p"]+X+["site/f/w/%s.mp4"%v],check=True)
    ids=[v]+([v+"n"] if arm[v] else []); big=v in sheet.big; W,H=(2220,2250) if big else (1100,1200)
    bs=[b for i in ids for s in "AF" for b in [one((srcF(i,s),i,big))[3]] if b]
    if big: bs=[(max(0,BW-b[2]-2),)+b[1:] for b in bs]
    x0=min(b[0] for b in bs)*W/BW; x1=max(b[2] for b in bs)*W/BW; y0=min(b[1] for b in bs)*H/BH; y1=max(b[3] for b in bs)*H/BH
    cw=min(max(x1-x0,(y1-y0)/1.1,420)*1.06,W,H/1.1); ch=cw*1.1; x=min(max((x0+x1-cw)/2,0),W-cw); y=min(max((y0+y1-ch)/2,0),H-ch); rows=[]
    for s in "AF":
        for i in ids:
            o="out/sh/r%s%s.png"%(i,s); rows.append(o)
            subprocess.run(ff+["-start_number","0","-i","runs/%s/shots/%s_0_%%d.ppm"%(srcF(i,s),i),"-vf","crop=%d:%d:%d:%d,scale=270:297:flags=area,tile=8x1"%(cw,ch,x,y),"-frames:v","1",o],check=True)
    subprocess.run(ff+[z for o in rows for z in ("-i",o)]+["-filter_complex","vstack=%d"%len(rows),"out/sh/r%s.png"%v],check=True)
    subprocess.run(["cwebp","-quiet","-q","80","-m","5","out/sh/r%s.png"%v,"-o","site/f/p/%s.webp"%v],check=True)
    for o in rows+["out/sh/r%s.png"%v]: os.remove(o)
    return "%s %d %s"%(v,T,B)
os.makedirs("out/sh",exist_ok=True)
for r in ThreadPoolExecutor(4).map(job,IDS): print(r)
