"""atkx.py MODE SIZE IDS... : uncut films (stand, walk, menu, attack) of forms, mode A original, M map motions, B battle motions -> out/x/<id><MODE>.mp4 + .txt (first attack picture)"""
import sys,os,re,glob,json,subprocess,atk
RES="2560x1440"; OX=os.environ.get("OUTX","x"); CROPS={"S":"2560,1440,960,540","M":"2560,1440,1120,630","L":"2560,1440,1440,810"}
def lines(v):
    _,p,j,_=atk.A[v][:4]; i=atk.item(v); d=2 if i in atk.RANGE2 else 1; k=atk.kind(v)
    e,keep=(atk.E,atk.K) if k=="attack" else (atk.K,25)
    L=["bmunit %d %d %d %s %s %s %s %d %d %d %d %d"%(atk.U,e,keep,v,p,j,i,atk.SX,atk.SY,atk.EX,atk.SY,atk.A[v][3]=="-")]
    if k=="staff": L+=["sethp %d 5"%atk.K]
    if k=="chant": L+=["poke %d 0x10C 1"%atk.K]
    return L+["wait 40","unit %d"%atk.U,"film gap 0","film %s_x"%v,"wait 60","press 0x100 4 50","cursor %d %d"%(atk.EX-d,atk.SY),"wait 20","press 0x100 4 130","rnglow 2",
      "press 0x100 4 50","press 0x100 4 50","press 0x100 4 50","press 0x100 4 %d"%(760 if atk.size(v)=="L" else 480),"film -","press 0x100 4 60","rnglow 0","ready 1500"]
def run(name,mode,ids):
    b="t/%s.bot"%name; open(b,"w").write("\n".join(["wait 3000","ready 6000","tutno 1"]+[x for v in ids for x in lines(v)]+["quit"])+"\n")
    env={**os.environ,"RES":RES,"CROP":CROPS[atk.size(ids[0])],"ASPECT":os.environ.get("ASPECT","16:9")}
    if mode=="B": env["MOT"]=os.path.abspath(os.environ.get("GEN","gen_b/motions"))
    r=subprocess.run(["./atk.sh",name,"org" if mode=="A" else "mod",b],env=env)
    log=open("runs/%s/run.log"%name,errors="replace").read(); out=["%s rc %d gone %d lost %d"%(name,r.returncode,log.count("is gone"),log.count(" lost ("))]
    os.makedirs("out/"+OX,exist_ok=True)
    seg=re.split(r"(?=fe10-film: v\d+_x_000 )",log)
    for v in ids:
        S=[(int(a),int(b)) for a,b in re.findall(r"fe10-film: %s_x_(\d+) slot (-?\d+)"%v,log)]
        g=next((x for x in seg if x.startswith("fe10-film: %s_x_000"%v)),"")
        seen=sorted(set(re.findall(r"ymu/[^ ]*/((?:bat_att|atk|mag|tack)[^ ./]*)\.ga",g)))
        act=[a for a,b in S if b not in(0,1,27,-1) and a>90]
        if not act: out.append(v+" NO ATTACK "+str(seen)); continue
        t0,last=act[0],max(act); end=min(last+22,len(S)-1); keep=min(last+150,len(S)-1)
        fs=[x for x in ["runs/%s/shots/%s_x_%03d.ppm"%(name,v,i) for i in range(keep+1)]]
        n="runs/%s/%s.txt"%(name,v); open(n,"w").write("".join("file 'shots/%s'\nduration 0.0333333\n"%os.path.basename(x) for x in fs))
        e=subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-y","-r","30","-f","concat","-safe","0","-i",n,"-vf","scale=960:540:flags=area,format=yuv420p","-r","30","-c:v","libx264","-preset","veryfast","-crf","14","out/%s/%s%s.mp4"%(OX,v,mode)],capture_output=True,text=True)
        json.dump({"t0":t0,"end":end,"keep":keep,"n":len(S),"files":seen,"slots":sorted(set(b for _,b in S))},open("out/%s/%s%s.json"%(OX,v,mode),"w"))
        if e.returncode==0:
            for x in fs+glob.glob("runs/%s/shots/%s_x_*.ppm"%(name,v)):
                if os.path.exists(x): os.remove(x)
        out.append("%s%s t0 %d end %d of %d %s %s"%(v,mode,t0,end,len(S),seen,e.stderr[:100]))
    return "\n".join(out)
def main():
    from concurrent.futures import ThreadPoolExecutor
    tag,modes=sys.argv[1:3]; ids=[v for v in (sys.argv[3:] or atk.A) if atk.kind(v)=="attack"]; jobs=[]
    for z in "SML":
        l=[v for v in ids if atk.size(v)==z]; k=3 if z=="L" else 5
        for i in range(0,len(l),k):
            for m in modes: jobs.append(("%s%02d"%(tag,len(jobs)),m,l[i:i+k]))
    with ThreadPoolExecutor(2) as e:
        for r in e.map(lambda j:run(*j),jobs): print(r,flush=True)
    print("alldone")
if __name__=="__main__": main()
