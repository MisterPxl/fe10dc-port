import json,re,os,subprocess
I=json.load(open("info.json")); C=json.load(open("lineup/versions.json")); arm={l.split()[0]:l.split()[3]!="-" for l in open("all.txt")}; D=[]; ks=set(); order=[]
FLYKEY=re.compile(r"^(d_kn|p_kn|bird|tibarn|nesara|vize|janaff|vulci|nealuchi|rieusion|learne|rafiel|erincia_p)")
for c in C:
    k=re.sub(r"[^a-z]","",c["name"].lower()); n=k; j=2
    while k in ks: k=n+str(j); j+=1
    ks.add(k); vs=[]
    for v in c["v"]:
        i=v["id"]; r=I[i]; t=[]; fly=bool(FLYKEY.match(r["key"]))
        if r.get("newC"): t.append("Im jetzigen Mod hat diese Form noch kein Kampfmodell, darum sieht 2 aus wie 1.")
        if i=="v041": t.append("Bei 3 fehlt eine Laufanimation: Der Reiher gleitet reglos über den Boden. Das müsste ich erst noch bauen, falls du 3 beim Laufen möchtest.")
        elif "move" not in r: t.append("Hat im Kampf keine eigene %s, darum bewegt sich 3 dabei wie 2."%("Fluganimation" if fly else "Laufanimation"))
        else: t.append("Hat im Kampf eine eigene %s, 3 nutzt sie."%("Fluganimation" if fly else "Laufanimation"))
        if not r.get("newC") and not os.path.exists("motB/%s/wait_1.ga"%r["key"]): t.append("Steht schon im jetzigen Mod mit der Kampfanimation, darum ist das Stehen bei 2 und 3 gleich.")
        vs.append({"i":i,"j":v["job"],"k":r["key"],"w":int(arm[i]),"t":t})
    J=[v["j"] for v in vs]
    for n,v in enumerate(vs):
        if J.count(v["j"])>1: v["j"]+=" (Menschengestalt)" if J.index(v["j"])==n else " (verwandelt)"
    D.append({"n":c["name"],"k":k,"v":vs}); order.append(vs[0]["i"])
os.makedirs("site",exist_ok=True)
def page(): open("site/index.html","w").write(open("page.src.html").read().replace("/*DATA*/",json.dumps(D,ensure_ascii=False,separators=(",",":")).replace("<","\\u003c").replace('},{"n"','},\n{"n"')))
print(len(D),sum(len(c["v"]) for c in D),[c["n"] for c in D])
if all(os.path.exists("out/th/%s.png"%v) for v in order):
    os.makedirs("out/tn",exist_ok=True)
    for n,v in enumerate(order): subprocess.run(["cp","out/th/%s.png"%v,"out/tn/%03d.png"%n])
    subprocess.run(["ffmpeg","-loglevel","error","-y","-start_number","0","-i","out/tn/%03d.png","-vf","tile=9x8","-frames:v","1","out/thumbs.png"],check=True)
    subprocess.run(["cwebp","-quiet","-q","82","out/thumbs.png","-o","site/thumbs.webp"],check=True)

miss=[]; F={}
for c in D:
    for v in c["v"]:   # one file per form: the six MP4s one after the other, their sizes go into the page
        F[v["i"]]=[]; v["z"]=[]
        for s in "ABC":
            for d in ("mv","id"):
                p="out/%s/%s%s.mp4"%(d,v["i"],s)
                x=open(p,"rb").read() if os.path.exists(p) else b""
                if not x: miss.append(p)
                F[v["i"]].append(x); v["z"].append(len(x))
        if not os.path.exists("site/p/%s.webp"%v["i"]): miss.append(v["i"]+".webp")
os.makedirs("site/d",exist_ok=True)
for i,x in F.items(): open("site/d/%s.mp4"%i,"wb").write(b"".join(x))
page()
print("missing",len(miss),miss[:5])
