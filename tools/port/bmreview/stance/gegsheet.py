"""gegsheet.py OUT IDS: rows map / battle: standing, running x2, hit area x6"""
import sys,json,subprocess
r=[]
for v in sys.argv[2:]:
    for m in "MB":
        J=json.load(open("out/g/%s%s.json"%(v,m))); t=J["t0"]; n=J["n"]
        fs=[20,122,128,134]+[t+k for k in((6,12,18,26,34,44,54,64) if t else (0,0,0,0,0,0,0,0))] if t else [20,60,110,118,122,126,130,134,140,150,170,190]
        fs=sorted(set(min(n-1,f) for f in fs)); o="t/pg/r_%s%s.png"%(v,m)
        subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-y","-i","out/g/%s%s.mp4"%(v,m),"-vf","select='%s',crop=600:380:150:120,scale=200:-1,tile=12x1"%"+".join("eq(n,%d)"%f for f in fs),"-frames:v","1",o]); r.append(o)
subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-y"]+[x for o in r for x in("-i",o)]+["-filter_complex","vstack=%d"%len(r),"-frames:v","1",sys.argv[1]])
