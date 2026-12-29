"""geggen.py [KEYS]: battle standing, running and attacks for the enemy forms -> gen_g/motions (the mod itself stays as it is)"""
import sys,json; sys.path.insert(0,"../port/tools/mods")
from concurrent.futures import ProcessPoolExecutor
import battle_stances as st, battle_attacks as ba
F="../port/orig/RFEE01/files"; import os; M=os.environ.get("GG","gen_g/motions"); O=json.load(open("t/geg.json")); plan=ba.plans(M)
OPT={"sworder2":"t","mage2_f":"t","mage2_t":"t","mage2_w":"t"}
def one(o):
    k=o["key"]; st.STANCES[k]=("333",o["rate"],OPT.get(k,""))
    try: return k+" "+" ".join(st.build(F,M,k,plan[k][0]))+" | "+(" ".join(ba.build(F,M,M,k,*plan[k])) if o["att"] else "-")
    except Exception as e: return k+" ERROR "+repr(e)
if __name__=="__main__":
    l=[o for o in O.values() if len(sys.argv)<2 or o["key"] in sys.argv[1:]]
    with ProcessPoolExecutor(6) as e:
        for r in e.map(one,l): print(r)
