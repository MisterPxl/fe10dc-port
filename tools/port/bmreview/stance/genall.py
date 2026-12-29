"""genall.py OUT [KEYS]: battle_attacks.py in 6 parallel parts (default: every form not chosen as map)"""
import sys,json,subprocess
from concurrent.futures import ThreadPoolExecutor
K=json.load(open("vkey.json")); P=json.load(open("wahl_kampf_1226.json"))
keys=sys.argv[2:] or sorted({K[v]["key"] for v in P if P[v]["w"]!="karte"})
def one(l): r=subprocess.run(["python3","../port/tools/mods/battle_attacks.py","gen/mods/battle-models/motions",sys.argv[1],"--files","../port/orig/RFEE01/files","--only",",".join(l)],capture_output=True,text=True); return r.stderr[-900:]
with ThreadPoolExecutor(6) as e:
    for r in e.map(one,[keys[i:i+3] for i in range(0,len(keys),3)]):
        if r: print(r)
print(len(keys),"keys")
