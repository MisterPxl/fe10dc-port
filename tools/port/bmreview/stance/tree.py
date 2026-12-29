import sys;sys.path.insert(0,"../port/tools/mods");import battle_stances as bs
F="../port/orig/RFEE01/files"
for a in sys.argv[1:]:
    s=bs.scene(F,a); print("==",a,len(s.nodes)); w=bs.br.map_world(s) if a.startswith("ymu") else s.world_matrices()
    def dep(i): 
        d=0
        while s.nodes[i].parent>=0: i=s.nodes[i].parent; d+=1
        return d
    print(" ".join("%s%s(%.1f,%.1f,%.1f)"%("|"*0+str(dep(n.index))+":",n.name,w[n.index][0][3],w[n.index][1][3],w[n.index][2][3]) for n in s.nodes))
