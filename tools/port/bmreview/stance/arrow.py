import json,subprocess,sys
o=[]
for v in sys.argv[1:]:
    f="out/f/%sB"%v; j=json.load(open(f+".json"))
    r=subprocess.run(["ffmpeg","-loglevel","error","-i",f+".mp4","-vf","crop=300:300:560:100,scale=30:30,format=gray","-f","rawvideo","-"],capture_output=True).stdout
    g=[r[i:i+900] for i in range(0,len(r),900)]
    h=next(i for i in range(j["t0"]+15,len(g)-1) if sum(abs(a-b) for a,b in zip(g[i],g[i+1]))>9000)
    p="t/fl_%s.png"%v; o.append(p)
    subprocess.run(["ffmpeg","-loglevel","error","-y","-i",f+".mp4","-vf","select='between(n,%d,%d)',crop=420:170:240:200,scale=420:-1,tile=6x1"%(h-5,h),"-frames:v","1",p])
subprocess.run(["ffmpeg","-loglevel","error","-y"]+sum((["-i",x] for x in o),[])+["-filter_complex","vstack=%d"%len(o),"t/fl.png"])
