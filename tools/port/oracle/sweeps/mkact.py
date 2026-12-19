# mkact.py bots            : writes prepA.bot / baseA.bot (army every turn, 3 turns)
# mkact.py dol ERRLOG KIND OUT : Dolphin script that replays the "did" lines
import re,sys
import os
O=os.environ['FE10_ROOT']+'/build/oracle/'
import os
T=int(os.environ.get("T","2"))
def head(k,ext,mark):
    s=open(O+k+ext).read(); i=s.index(mark); return s[:s.index('\n',i)+1]
if sys.argv[1]=='bots':
    for k in('prep','base'):
        b=head(k,'.bot','statedump @OUT@/t1')
        for n in range(1,T+1):
            b+=f"army 0 {1 if len(sys.argv)>2 else 0}\nready 60000\nsettle 400\nshot\nstatedump @OUT@/a{n}.fe10dump a{n}\nnextturn 60000\nready 60000\nsettle 400\nshot\nstatedump @OUT@/t{n+1}.fe10dump t{n+1}\n"
        open(O+k+'A.bot','w',newline='\n').write(b+'quit\n')
else:
    log,k,out=sys.argv[2:5]
    turns={};cur=None
    for l in open(log,errors='replace'):
        m=re.search(r'fe10-bot: army: .*turn (\d+)\)',l)
        if m: cur=turns.setdefault(int(m[1]),[]); continue
        m=re.search(r'fe10-bot: did (\d+ \d+ \d+ \d+ \d+)',l)
        if m and cur is not None: cur.append(m[1]); continue
        m=re.search(r'did canto (\d+)',l)
        if m: cur[-1]+=' '+m[1]
        if 'game over' in l: break
    s=head(k,'.txt','dump @W@/t1')
    for n in sorted(turns):
        for a in turns[n]: s+='act '+a+'\n'
        s+=f"ready\nsettle 5\nshot @W@/a{n}.bmp\ndump @W@/a{n}\nendturn\nturbo 1\nturn {n+1} 300 0x100 0.6\nturbo 0\nready\nsettle 8\nshot @W@/t{n+1}.bmp\ndump @W@/t{n+1}\n"
    open(out,'w',newline='\n').write(s)
