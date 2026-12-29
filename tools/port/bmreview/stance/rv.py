"""rv.py OUT.png IDS... : review sheet, per form original over mod, 12 pictures (same moments), cropped around the fight"""
import sys,subprocess,tempfile,os
from concurrent.futures import ThreadPoolExecutor
o,ids=sys.argv[1],sys.argv[2:]; T=tempfile.mkdtemp()
def n(f): return int(subprocess.run(["ffprobe","-v","error","-count_packets","-select_streams","v","-show_entries","stream=nb_read_packets","-of","csv=p=0",f],capture_output=True,text=True).stdout)
def row(k):
    i,(v,m)=k; f="out/atk/%s%s.mp4"%(v,m); N=n(f)
    subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-y","-i",f,"-vf","select='lt(mod(n*12+6,%d),12)',crop=470:330:110:140,scale=225:-1,tile=12x1"%N,"-frames:v","1","-fps_mode","vfr","%s/%d.png"%(T,i)],check=True)
R=[(v,m) for v in ids for m in "AM"]
list(ThreadPoolExecutor(6).map(row,enumerate(R)))
subprocess.run(["ffmpeg","-nostdin","-loglevel","error","-y","-start_number","0","-i",T+"/%d.png","-vf","tile=1x%d"%len(R),"-frames:v","1",o],check=True)
