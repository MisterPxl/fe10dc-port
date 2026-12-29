"""clipF: the battle clips the review picked (picks.json); motF: the mod's motions with the corrected folders (fx1)"""
import json,os,shutil
P=json.load(open("picks.json")); shutil.rmtree("clipF",ignore_errors=True); os.makedirs("clipF"); n=0
for v,d in P.items():
    want=[(v+"_stand",(d["a"] or d["b"])==3),(v+"n_stand",d["b"]==3),(v+"_move",d["r"]==3),(v+"n_move",d["r"]==3)]
    for f,ok in want:
        for src in ("clipX","clipC"):
            p="%s/%s.ga"%(src,f)
            if ok and os.path.exists(p): shutil.copy(p,"clipF/"); n+=1; break
print(n,"clips")
