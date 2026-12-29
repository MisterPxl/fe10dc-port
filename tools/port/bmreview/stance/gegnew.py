"""gegnew.py IDS: before (out/g B) above, the built mod (out/f M) below -> site5/n/<id>.mp4, poster t/pg/n_<id>.jpg"""
import sys,json,subprocess,os
from concurrent.futures import ThreadPoolExecutor
ff=["nice","ffmpeg","-nostdin","-loglevel","error","-y"]; O=json.load(open("t/geg.json"))
A,N=os.environ.get('PAIR','g f').split(); X='' if N=='f' else N   # which films: above, below
def one(v):
    f=["out/%s/%s%s"%(A,v,"B" if A=="g" else "M"),"out/%s/%sM"%(N,v)]; J=[json.load(open(x+".json")) for x in f]
    t=min(j["t0"] for j in J); s=[j["t0"]-t for j in J]; L=min(max(j["end"]-k for j,k in zip(J,s)),min(j["keep"]-k for j,k in zip(J,s)))
    g=";".join("[%d]trim=start_frame=%d,setpts=PTS-STARTPTS[c%d]"%(i,s[i],i) for i in(0,1))+";[c0][c1]vstack,trim=end_frame=%d,format=yuv420p"%(L+1)
    r=subprocess.run(ff+["-i",f[0]+".mp4","-i",f[1]+".mp4","-filter_complex",g,"-an","-c:v","libx264","-preset","slow","-crf","30","-g","30","-movflags","+faststart","site5/n/%s%s.mp4"%(v,X)],capture_output=True,text=True)
    subprocess.run(ff+["-ss","%.2f"%((t+14)/30),"-i","site5/n/%s%s.mp4"%(v,X),"-frames:v","1","-vf","scale=240:270","-q:v","12","t/pg/n_%s%s.jpg"%(v,X)])
    json.dump({"u":round(t/30,2)},open("out/%s/%s.n.json"%(N,v),"w")); return "%s %s len %.1f %s"%(v,O[v]["key"],L/30,r.stderr[:200])
if __name__=="__main__":
    with ThreadPoolExecutor(3) as e:
        for r in e.map(one,sys.argv[1:]): print(r)
