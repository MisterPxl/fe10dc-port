import sys,re
F=[];h=None
for l in open("runs/%s/run.log"%sys.argv[1],errors="replace"):
    if l.startswith("POSE actor"): h=l.split(); F.append((h[4],float(h[6]),float(h[8]),{}))
    elif l.startswith("POSE ") and F: p=l.split(); F[-1][3][int(p[1])]=[float(x) for x in p[2:]]
ns=[int(x) for x in sys.argv[4:]]
for i in range(int(sys.argv[2]),int(sys.argv[3])):
    a,t,w,m=F[i]; print(i,a[-6:],t,w,*["%d:%s"%(n,",".join("%.2f"%m[n][k] for k in (0,4,8,1,5,9))) for n in ns if n in m])
