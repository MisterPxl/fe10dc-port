"""shy.py OUTDIR OUT.png MODE STEP IDS: one row block per form, every STEP-th frame of the fight"""
import sys,json,subprocess
d,o,m,st=sys.argv[1:5]; st=int(st); f=["ffmpeg","-nostdin","-loglevel","error","-y"]; g=[]; ids=sys.argv[5:]; inp=[]
for i,v in enumerate(ids):
    j=json.load(open("out/%s/%s%s.json"%(d,v,m))); a,b=j["t0"]-4,j["end"]+8; n=max(st,(b-a)//24+1)
    inp+=["-i","out/%s/%s%s.mp4"%(d,v,m)]
    g.append("[%d]select='between(n,%d,%d)*not(mod(n-%d,%d))',crop=520:380:220:90,scale=208:-2,tile=12x2,setpts=PTS-STARTPTS[a%d]"%(i,a,a+n*24-1,a,n,i))
x=";".join(g)+(";"+"".join("[a%d]"%i for i in range(len(ids)))+"vstack=%d[o]"%len(ids) if len(ids)>1 else ";[a0]null[o]")
print(subprocess.run(f+inp+["-filter_complex",x,"-map","[o]","-frames:v","1",o],capture_output=True,text=True).stderr)
