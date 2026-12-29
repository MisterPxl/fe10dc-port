import sys
sys.argv,ARG=sys.argv[:1],sys.argv[1:]
exec(open("survey.py").read().split("c=collections")[0])
import json
I=json.load(open("info.json"))
def tree(sc,W):
    skip=("Finger","Thumb","Index","Middle","Ring","Pinky","hand","Hand","foot","Toe","Leg","thigh","knee","toe")
    out=[]
    def r(i,d):
        while i>=0:
            n=sc.nodes[i]
            if not any(k in n.name for k in skip): out.append("%s%d:%s(%.0f,%.0f,%.0f)"%(">"*d,i,n.name,W[i][0][3],W[i][1][3],W[i][2][3]))
            r(n.child,d+1); i=n.next
    for n in sc.nodes:
        if n.parent<0: r(n.index,0)
    return " ".join(out)
for v in ARG:
    r=I[v]; f=r["moveB"].split("/")[1].split("~")[0]
    for k,d in(("MAP",F+"/ymu/"+f),("BAT",F+"/zu/"+r["zu"])):
        sc=gmodel.GScene(pack.open_file(d+"/pack.cmp").get("skeleton.g")); W=(br.map_world(sc) if k=="MAP" else sc.world_matrices())
        print(v,k,d.split("/")[-1],len(sc.nodes),tree(sc,W)); print()
