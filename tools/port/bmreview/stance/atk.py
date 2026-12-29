"""atk.py OUT.bot LIST...: bot script for the attack films (ids of all.txt)"""
import sys,json
sys.path.insert(0,"../port/tools/formats"); import fe10data
J={j["jid"]:j for j in fe10data.parse_jobs(fe10data.load("../port/orig/RFEE01/files/FE10Data.cms"))}
A={l.split()[0]:l.split() for l in open("all.txt")}
U,E,K=8,22,1; SX,SY,EX=28,35,32
RANGE2={"IRONBOW","FIRE","THUNDER","WIND","LIGHT","WORM"}
HERON={"JID_PRINCEEGRET_RA","JID_EGRET_RA","JID_PRINCESSEGRET","JID_EGRET_LE","JID_PRINCEEGRET","JID_EGRET"}
def item(v):
    i=A[v][3]; j=J[A[v][2]]
    if i=="LIVE" and "light" in j["base_ranks"]: return "LIGHT"
    if i=="-" and j["natural_weapon"]: return j["natural_weapon"][4:]
    return i
def kind(v):
    j=A[v][2]
    if j in HERON: return "chant"
    if item(v)=="LIVE": return "staff"
    if A[v][3]=="-" and "SID_LYCANTHROPE" not in J[j]["skills"]: return "shift"
    return "attack"
BIG=set(open("big.ids").read().split())|set(open("mid.ids").read().split())
def size(v):
    if 128<=int(v[1:])<=131 or 138<=int(v[1:])<=141: return "L"
    return "M" if v in BIG or kind(v)=="shift" or "%s"%v[:1]+"%03d"%(int(v[1:])+1) in BIG and A.get("v%03d"%(int(v[1:])+1),[0,0])[1]==A[v][1] and A[v][3]=="-" else "S"
CROP={"S":"2560,1920,720,620","M":"2560,1920,960,826","L":"2560,1920,1300,1120"}
def lines(v):
    _,p,j,_=A[v][:4]; i=item(v); d=2 if i in RANGE2 else 1; k=kind(v)
    e,keep=(E,K) if k in("attack","shift") else (K,25)
    L=["bmunit %d %d %d %s %s %s %s %d %d %d %d %d"%(U,e,keep,v,p,j,i,SX,SY,EX,SY,A[v][3]=="-")]
    if k=="staff": L+=["sethp %d 5"%K]
    if k=="chant": L+=["poke %d 0x10C 1"%K]
    L+=["wait 40","unit %d"%U,"press 0x100 4 50","cursor %d %d"%(EX-d,SY),"wait 20",
      "film gap %d"%d,"film %s_w"%v,"press 0x100 4 130","film -","rnglow 2"]
    if k=="shift": L+=["film %s_t"%v,"pick Shift","wait 230","film -"]
    return L+["press 0x100 4 50","film %s_a"%v,"press 0x100 4 50","press 0x100 4 50","press 0x100 4 %d"%(760 if size(v)=="L" else 480),"film -","press 0x100 4 60","rnglow 0","ready 1500"]
if __name__=="__main__":
    ids=sys.argv[2:] or list(A)
    open(sys.argv[1],"w").write("\n".join(["wait 3000","ready 6000","tutno 1"]+[x for v in ids for x in lines(v)]+["quit"])+"\n")
