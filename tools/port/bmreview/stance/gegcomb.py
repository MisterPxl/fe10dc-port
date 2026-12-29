"""gegcomb.py [IDS]: map motions above, battle motions below -> site5/k/<id>.mp4, small poster t/pg/<id>.jpg; refuses clips in which both halves played the same motion files"""
import sys,os,json,subprocess
from concurrent.futures import ThreadPoolExecutor
O=json.load(open("t/geg.json")); ff=["nice","ffmpeg","-nostdin","-loglevel","error","-y"]
def gray(f,s,d):
    r=subprocess.run(["ffmpeg","-loglevel","error","-ss","%.3f"%s,"-i",f,"-t",str(d),"-vf","crop=960:470:0:0,scale=96:47:flags=area,format=gray","-f","rawvideo","-"],capture_output=True).stdout
    return [r[i:i+4512] for i in range(0,len(r)-4511,4512)]
def df(a,b): n=min(len(a),len(b)); return sum(sum(1 for x,y in zip(a[i],b[i]) if abs(x-y)>14) for i in range(n))/max(1,n)
def one(v):
    f=["out/g/%s%s"%(v,m) for m in "MB"]
    try: J=[json.load(open(x+".json")) for x in f]
    except OSError: return v+" MISSING"
    if O[v]["att"] and (not J[1]["files"] or any("bat_att" not in x for x in J[1]["files"]) or not J[0]["files"] or any("bat_att" in x for x in J[0]["files"])): return v+" MOTION FILES %s %s"%(J[0]["files"],J[1]["files"])
    f=[x+".mp4" for x in f]; t=min(j["t0"] for j in J); s=[j["t0"]-t for j in J]
    L=min(max(j["end"]-k for j,k in zip(J,s)),min(j["keep"]-k for j,k in zip(J,s)))
    st=df(gray(f[0],0,1.5),gray(f[1],0,1.5)); at=df(gray(f[0],J[0]["t0"]/30,2.5),gray(f[1],J[1]["t0"]/30,2.5)) if O[v]["att"] else -1
    g=";".join("[%d]trim=start_frame=%d,setpts=PTS-STARTPTS[a%d];[a%d][%d]overlay=14:14[c%d]"%(i,s[i],i,i,i+2,i) for i in(0,1))+";[c0][c1]vstack,trim=end_frame=%d,format=yuv420p"%(L+1)
    r=subprocess.run(ff+["-i",f[0],"-i",f[1],"-i","t/labM.png","-i","t/labB.png","-filter_complex",g,"-an","-c:v","libx264","-preset","slow","-crf","31","-g","30","-movflags","+faststart","site5/k/%s.mp4"%v],capture_output=True,text=True)
    if r.returncode: return v+" "+r.stderr[:300]
    subprocess.run(ff+["-ss","%.2f"%((t+14)/30 if O[v]["att"] else 5.6),"-i","site5/k/%s.mp4"%v,"-frames:v","1","-vf","scale=240:270","-q:v","12","t/pg/%s.jpg"%v])
    json.dump({"u":round((t if O[v]["att"] else 150)/30,2)},open("out/g/%s.json"%v,"w"))
    return "%s %s %s stand %.0f attack %.0f len %.1f"%(v,O[v]["key"],O[v]["c"],st,at,L/30)
if __name__=="__main__":
    with ThreadPoolExecutor(4) as e:
        for r in e.map(one,sys.argv[1:] or O): print(r)
