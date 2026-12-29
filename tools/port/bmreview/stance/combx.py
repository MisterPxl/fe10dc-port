"""combx.py IDS... : map motions above, battle motions below, both fights start together -> site4/k/<id>.mp4, poster site4/p/<id>.jpg; refuses equal motion files or equal pictures"""
import sys,os,json,subprocess,atk
from concurrent.futures import ThreadPoolExecutor
ff=["nice","ffmpeg","-nostdin","-loglevel","error","-y"]
def gray(f,t0):
    r=subprocess.run(["ffmpeg","-loglevel","error","-ss","%.3f"%(t0/30),"-i",f,"-t","2.5","-vf","crop=960:470:0:0,scale=96:47:flags=area,format=gray","-f","rawvideo","-"],capture_output=True).stdout
    return [r[i:i+4512] for i in range(0,len(r)-4511,4512)]
PP="240:270"
R3={"v001","v006","v007","v008","v082","v089","v090"}
NEW=set(open("t/redo.txt").read().split())|{"v012"}
def src(v,m):   # second round: battle clips from out/y; v012 has a new map clip (scarf) instead
    if v=="v001" and m=="M": return "out/fm/v001M"   # with the new collar
    if v in R3 and m=="B": return "out/f/"+v+"B"   # third round: flying arrows, Micaiah's cape; filmed with the mod as built
    return "out/%s/%s"%("y",v+"B") if v in NEW and m==("M" if v=="v012" else "B") else "out/x/%s%s"%(v,m)
def one(v):
    try: J=[json.load(open(src(v,m)+".json")) for m in "MB"]
    except OSError: return v+" MISSING"
    if not J[1]["files"] or any("bat_att" not in x for x in J[1]["files"]) or any("bat_att" in x for x in J[0]["files"]) or not J[0]["files"]: return v+" SAME MOTION FILES %s %s"%(J[0]["files"],J[1]["files"])
    f=[src(v,m)+".mp4" for m in "MB"]; o="site4/k/%s.mp4"%v
    a,b=gray(f[0],J[0]["t0"]),gray(f[1],J[1]["t0"]); n=min(len(a),len(b))
    q=sum(sum(1 for x,y in zip(a[i],b[i]) if abs(x-y)>14) for i in range(n))/n
    t=min(j["t0"] for j in J); s=[j["t0"]-t for j in J]; L=min(max(j["end"]-k for j,k in zip(J,s)),min(j["keep"]-k for j,k in zip(J,s)))
    if not(os.path.exists(o) and os.path.getmtime(o)>max(map(os.path.getmtime,f))):
        g=";".join("[%d]trim=start_frame=%d,setpts=PTS-STARTPTS[a%d];[a%d][%d]overlay=14:%d[c%d]"%(i,s[i],i,i,i+2,480 if False else 14,i) for i in(0,1))+";[c0][c1]vstack,trim=end_frame=%d,format=yuv420p"%(L+1)
        r=subprocess.run(ff+["-i",f[0],"-i",f[1],"-i","t/labM.png","-i","t/labB.png","-filter_complex",g,"-an","-c:v","libx264","-preset","slow","-crf","32","-g","30","-movflags","+faststart",o],capture_output=True,text=True)
        if r.returncode: return v+" "+r.stderr[:300]
        subprocess.run(ff+["-ss","%.2f"%((t+14)/30),"-i",o,"-frames:v","1","-vf","scale=480:-1","-q:v","6","t/posters/%s.jpg"%v])
        subprocess.run(ff+["-i","t/posters/%s.jpg"%v,"-vf","scale="+PP,"-q:v","12","t/pp/%s.jpg"%v])
    json.dump({"u":round(t/30,2),"q":round(q,1),"l":L+1},open("out/x/%s.json"%v,"w"))
    return "%s diff %.0f u %.1f len %.1f"%(v,q,t/30,L/30)
if __name__=="__main__":
    with ThreadPoolExecutor(3) as e:
        for r in e.map(one,[v for v in (sys.argv[1:] or atk.A) if atk.kind(v)=="attack"]): print(r)
    L=os.listdir("site4/k"); print(len(L),"clips",sum(os.path.getsize("site4/k/"+x) for x in L)/1e6,"MB")
