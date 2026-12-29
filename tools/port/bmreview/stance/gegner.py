"""gegner.py: every unit placed by a chapter that is not in the review yet, one line per class + outfit -> t/geg_all.txt (id pid jid item chapters)"""
import sys,glob,os,collections
sys.path.insert(0,"../port/tools/formats"); import dispos,fe10data
B=fe10data.load("../port/orig/RFEE01/files/FE10Data.cms")
J={j["jid"]:j for j in fe10data.parse_jobs(B)}; P={p["pid"]:p for p in fe10data.parse_persons(B)}
IT=set(i["iid"] for i in fe10data.parse_items(B)) if "iid" in fe10data.parse_items(B)[0] else None
seen=collections.OrderedDict()
for f in sorted(glob.glob("../port/orig/RFEE01/files/zmap/*/dispos_*.bin")):
    m=os.path.basename(os.path.dirname(f))
    for g in dispos.parse(f)["groups"]:
        for u in g["units"]:
            p,j=P.get(u["pid"]),u["jid"] or (P.get(u["pid"]) or {}).get("job")
            if not p or j not in J: continue
            a=tuple(p["anims"]); k=(j,a if any(a) else (), )
            e=seen.setdefault(k,{"pid":collections.Counter(),"it":collections.Counter(),"maps":set(),"army":collections.Counter()})
            e["pid"][u["pid"]]+=1; e["maps"].add(m); e["army"][u["army"]&7]+=1
            for i in u["items"]: e["it"][i]+=1
if __name__=="__main__":
    print(len(seen))
    for k,e in seen.items(): print(k[0],k[1],e["pid"].most_common(2),e["it"].most_common(4),dict(e["army"]),len(e["maps"]))
