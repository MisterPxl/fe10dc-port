"""gegfilm.py TAG MODES [IDS]: like atkx.py for the enemy forms of gegset.py -> out/g/<id><M|B>.mp4; forms that cannot attack stand, walk and stand again"""
import sys,json,os,re,glob,subprocess
O=json.load(open("t/geg.json"))
import atk
atk.A={l.split()[0]:l.split() for l in open("t/geg_all.txt")}
atk.size=lambda v:"L" if O[v]["key"].startswith("dragon") else "M" if O[v]["key"].startswith(("knight","p_kn","d_kn","bea_","bird_","soldier2","soldier3","armor","zelgius")) else "S"
kind=atk.kind; atk.kind=lambda v:"attack" if O[v]["att"] else "stand"
os.environ.setdefault("OUTX","g"); os.environ.setdefault("GEN","gen_g/motions"); OUT="out/"+os.environ["OUTX"]+"/"
MM=os.environ.get("MOT",os.path.abspath("build_mod/battle-models/motions"))
import atkx
def lines(v):
    if atk.kind(v)=="attack": return LN(v)
    _,p,j,i=atk.A[v]
    return ["bmunit %d %d %d %s %s %s %s %d %d %d %d 0"%(atk.U,atk.E,atk.K,v,p,j,i,atk.SX,atk.SY,atk.EX,atk.SY),"wait 40","unit %d"%atk.U,"film gap 0","film %s_x"%v,"wait 60","press 0x100 4 50","cursor %d %d"%(atk.EX-1,atk.SY),"wait 20",
      "press 0x100 4 200","film -","press 0x200 4 40","press 0x200 4 40","press 0x200 4 60","ready 1500"]
LN=atkx.lines; atkx.lines=lines
def stand(name,mode,ids):
    r=RUN(name,mode,ids) if atk.kind(ids[0])=="attack" else None
    if r: return r
    b="t/%s.bot"%name; open(b,"w").write("\n".join(["wait 3000","ready 6000","tutno 1"]+[x for v in ids for x in lines(v)]+["quit"])+"\n")
    env={**os.environ,"RES":atkx.RES,"CROP":atkx.CROPS[atk.size(ids[0])],"ASPECT":"16:9","MOT":os.path.abspath(os.environ["GEN"]) if mode=="B" else MM}
    q=subprocess.run(["./atk.sh",name,"mod",b],env=env); log=open("runs/%s/run.log"%name,errors="replace").read(); out=["%s rc %d gone %d"%(name,q.returncode,log.count("is gone"))]
    for v in ids:
        n=len(glob.glob("runs/%s/shots/%s_x_*.ppm"%(name,v)))
        if n<60: out.append(v+" SHORT %d"%n); continue
        g=next((x for x in re.split(r"(?=fe10-film: v\d+_x_000 )",log) if x.startswith("fe10-film: %s_x_000"%v)),"")
        e=subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-y","-r","30","-start_number","0","-i","runs/%s/shots/%s_x_%%03d.ppm"%(name,v),"-vf","scale=960:540:flags=area,format=yuv420p","-c:v","libx264","-preset","veryfast","-crf","14",OUT+"%s%s.mp4"%(v,mode)],capture_output=True,text=True)
        json.dump({"t0":0,"end":n-1,"keep":n-1,"n":n,"files":sorted(set(re.findall(r"ymu/[^ ]*/([^ ./]*)\.ga",g)))},open(OUT+"%s%s.json"%(v,mode),"w"))
        for x in glob.glob("runs/%s/shots/%s_x_*.ppm"%(name,v)): os.remove(x)
        out.append("%s%s %d %s"%(v,mode,n,e.stderr[:100]))
    return "\n".join(out)
RUN=atkx.run
def main():
    from concurrent.futures import ThreadPoolExecutor
    tag,modes=sys.argv[1:3]; ids=sys.argv[3:] or list(atk.A); jobs=[]; os.makedirs(OUT,exist_ok=True)
    for z in "SML":
        for a in("attack","stand"):
            l=[v for v in ids if atk.size(v)==z and atk.kind(v)==a]; k=3 if z=="L" else 5
            for i in range(0,len(l),k):
                for m in modes: jobs.append(("%s%02d"%(tag,len(jobs)),m,l[i:i+k]))
    with ThreadPoolExecutor(2) as e:
        for r in e.map(lambda j:stand(*j),jobs): print(r,flush=True)
    print("alldone")
if __name__=="__main__": main()
