"""gegkey.py: asks the game for the map model of every class + outfit of gegner.py -> t/geg_key.json"""
import json,re,subprocess,os
from concurrent.futures import ThreadPoolExecutor
from gegner import seen,J,P,B
import fe10data
items={i.get("iid"):i for i in fe10data.parse_items(B)}
print(list(items.values())[1])
KIND=[("SWORD","sword"),("LANCE","lance"),("AXE","axe"),("BOW","bow")]
G=[]
for n,((j,a),e) in enumerate(seen.items()):
    jj=[j]+([J[j]["alt_job"]] if J[j].get("alt_job") in J else [])
    for m,x in enumerate(jj): G.append({"id":"e%03d%s"%(n,"t" if m else ""),"jid":x,"pid":e["pid"].most_common(1)[0][0],"items":[i for i,_ in e["it"].most_common()],"army":dict(e["army"]),"maps":sorted(e["maps"]),"n":sum(e["pid"].values()),"ranks":{k:v for k,v in (J[x]["base_ranks"] or {}).items() if v},"nat":J[x]["natural_weapon"]})
json.dump(G,open("t/geg_key0.json","w"),ensure_ascii=False)
def run(k,part):
    b="t/gegkey%d.bot"%k
    open(b,"w").write("\n".join(["wait 3000","ready 6000","tutno 1"]+["bmunit 8 22 1 %s %s %s - 28 35 32 35 0\nwait 3"%(g["id"],g["pid"],g["jid"]) for g in part]+["quit"])+"\n")
    subprocess.run(["./atk.sh","gegkey%d"%k,"mod",b],env={**os.environ,"MOT":os.path.abspath("build_mod/battle-models/motions"),"RES":"640x480"})
    return open("runs/gegkey%d/run.log"%k,errors="replace").read()
with ThreadPoolExecutor(2) as x: L="".join(x.map(lambda k:run(k,G[k::2]),(0,1)))
K=dict(re.findall(r"fe10-lineup: (e\d+t?) key (\S+)",L))
for g in G: g["key"]=K.get(g["id"])
json.dump(G,open("t/geg_key.json","w"),ensure_ascii=False,indent=0)
print(len(G),"units",len(K),"keys",len(set(K.values())),"distinct",[g["id"]+g["jid"]+g["pid"] for g in G if not g["key"]][:20])
