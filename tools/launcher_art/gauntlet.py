#!/usr/bin/env python3
"""Draw the launcher's menu hand (assets/launcher/ui/hand.png): a fluted steel gauntlet with gold borders,
seen in depth. Every plate is a spline, lit as beaten metal. No game file is read.

    python3 tools/launcher_art/gauntlet.py              needs numpy and Pillow"""
import math
import numpy as np
from PIL import Image,ImageDraw
import art as D
from art import noise,blur,sm

W,H=1000,900
GRID=22.   # points are in cursor units, a 40x40 frame, GRID pixels each

def place(x,y):
    return 40+x*GRID,10+y*GRID
Y,X=np.mgrid[0:H,0:W].astype(np.float32)

def spline(P,n=14,closed=True):
    """Catmull-Rom; a point given as (x,y,1) stays a sharp corner"""
    P=[(*place(p[0],p[1]),p[2] if len(p)>2 else 0) for p in P]
    o=[]
    m=len(P)
    for i in range(m if closed else m-1):
        g=lambda k:P[k%m] if closed else P[min(max(k,0),m-1)]
        a,b,c,d=g(i-1),g(i),g(i+1),g(i+2)
        if b[2]:
            a=b
        if c[2]:
            d=c
        for j in range(n):
            t=j/n
            o.append(tuple(.5*((2*b[q])+(-a[q]+c[q])*t+(2*a[q]-5*b[q]+4*c[q]-d[q])*t*t+(-a[q]+3*b[q]-3*c[q]+d[q])*t**3) for q in (0,1)))
    if not closed:
        o.append(P[-1][:2])
    return o

def mask(pts):
    im=Image.new('L',(W*3,H*3))
    ImageDraw.Draw(im).polygon([(x*3,y*3) for x,y in pts],fill=255)
    return np.asarray(im.resize((W,H),Image.LANCZOS)).astype(np.float32)/255

def stroke(pts,w0,w1=None):
    p=D.Pen(W,H)
    w1=w0 if w1 is None else w1
    n=len(pts)
    for i in range(n-1):
        (a,b),(c,d)=pts[i],pts[i+1]
        k=max(1,int(math.hypot(c-a,d-b)))
        for j in range(k):
            t=(i+j/k)/n
            p.dot(a+(c-a)*j/k,b+(d-b)*j/k,w0+(w1-w0)*t)
    return p.get()

def dist(pts):
    """distance from the outline, inside only"""
    d=np.full((H,W),1e9,np.float32)
    P=np.array(pts+[pts[0]],np.float32)
    x0,x1=max(0,int(P[:,0].min())-2),min(W,int(P[:,0].max())+3)
    y0,y1=max(0,int(P[:,1].min())-2),min(H,int(P[:,1].max())+3)
    xs=X[y0:y1,x0:x1]
    ys=Y[y0:y1,x0:x1]
    q=np.full(xs.shape,1e9,np.float32)
    for (ax,ay),(bx,by) in zip(P[:-1],P[1:]):
        vx,vy=bx-ax,by-ay
        L=vx*vx+vy*vy
        if L<1e-6:
            continue
        t=np.clip(((xs-ax)*vx+(ys-ay)*vy)/L,0,1)
        q=np.minimum(q,(xs-ax-vx*t)**2+(ys-ay-vy*t)**2)
    d[y0:y1,x0:x1]=np.sqrt(q)
    return d

class Metal:
    def __init__(s,tint,trim,seed,gloss=1.0,dark=.0):
        s.rgb=np.zeros((H,W,3),np.float32)
        s.a=np.zeros((H,W),np.float32)
        s.tint=np.array(tint,np.float32)
        s.trim=np.array(trim,np.float32)
        s.gloss=gloss
        s.dark=dark
        s.fine=noise(W,H,5,seed,3)-.5
        s.worn=noise(W,H,60,seed+1,6,1,.62)-.5
        s.scr=noise(W,H,5,seed+2,3,14)-.5
    def light(s,h,tint,k=1.0):
        gy,gx=np.gradient(blur(h,1.6))
        nx,ny=-gx*k,-gy*k
        z=1/np.sqrt(1+nx*nx+ny*ny)
        nx*=z
        ny*=z
        df=np.clip(nx*-.42+ny*-.66+z*.62,0,1)
        up=.5-.5*(ny*.95+nx*.42)
        env=.34+.62*sm(.46,.80,up)-.20*np.exp(-((up-.42)/.09)**2)+.26*np.exp(-((up-.10)/.12)**2)
        sp=np.exp(-((nx+.40)**2+(ny+.58)**2)/.030)+.35*np.exp(-((nx+.30)**2+(ny+.42)**2)/.16)
        c=tint*((.16+.70*df)*(.42+.86*env)*(1+s.fine*.22+s.worn*.42+s.scr*.16))[...,None]
        return c+np.array([255,250,238])*(sp*.50*s.gloss*(1+s.worn*.9))[...,None]
    def put(s,m,c,shadow=.62,off=(6,4),r=8):
        k=np.roll(blur(m,r),off,(0,1))*(1-m)
        s.rgb*=(1-shadow*k)[...,None]
        s.rgb=s.rgb*(1-m[...,None])+np.clip(c,0,255)*m[...,None]
        s.a=np.maximum(s.a,m)
    def plate(s,P,R=40,trim=0,ridge=(),flute=(),tint=None,k=1.0,flat=.0,glow=(),**kw):
        """one plate: rounded over R at its edge, an optional gold border, raised ridges and sunk flutes"""
        pts=spline(P)
        m=mask(pts)
        d=dist(pts)*(m>.02)
        q=np.clip(d/R,0,1)
        h=R*np.sqrt(np.clip(1-(1-q)**2,0,1))*(1-flat)
        for r in ridge:
            h=h+blur(stroke(spline(r[0],closed=False),r[1],r[2]),3)*r[3]
        for r in flute:
            h=h-blur(stroke(spline(r[0],closed=False),r[1],r[2]),2)*r[3]
        c=s.light(h,s.tint if tint is None else np.array(tint,np.float32),k)
        for gx_,gy_,rad,amp in glow:   # the part of a dome that faces the viewer
            px,py=place(gx_,gy_)
            e=np.exp(-(((X-px)**2+(Y-py)**2)/(rad*GRID)**2))
            c=c*(1+amp*e)[...,None]+(26*amp*e)[...,None]
        for r in flute:
            c*=(1-.35*blur(stroke(spline(r[0],closed=False),r[1],r[2]),1))[...,None]
        if trim:
            t=sm(trim+1,trim-1,d)
            g=s.light(6*np.sin(np.clip(d/trim,0,1)*math.pi),s.trim,1.1)
            c=c*(1-t[...,None])+g*t[...,None]
            c*=(1-.5*np.exp(-((d-trim)/1.6)**2))[...,None]
        c*=(1-.78*sm(3.4,.4,d))[...,None]
        s.put(m,c,**kw)
    def rivet(s,x,y,r):
        x,y=place(x,y)
        d=np.hypot(X-x,Y-y)
        m=sm(r+.7,r-.7,d)
        s.put(m,s.light(np.sqrt(np.clip(r*r-d*d,0,None)),s.trim,1.0),.8,(2,1),3)
    def out(s,name):
        al=blur(s.a,1)
        ol=np.clip(sm(.04,.45,blur(s.a,4)),0,1)
        rgb=s.rgb*s.a[...,None]+np.array([12,10,9])*(1-s.a[...,None])
        rgb,a=aged(rgb,np.clip(np.maximum(ol*.92,al),0,1))
        i=Image.fromarray(np.dstack([np.clip(rgb,0,255),np.clip(a,0,1)*255]).astype(np.uint8))
        D.write(i.crop((40,10,920,890)),name,.3)

def aged(rgb,a):
    """the finish of the menu bars: soft edges, low contrast, dull metal, rubbed patches and grain"""
    w=np.maximum(blur(a,2),1e-3)
    soft=np.dstack([blur(rgb[...,c]*a,2)/w for c in range(3)])
    wide=np.dstack([blur(rgb[...,c]*a,11)/np.maximum(blur(a,11),1e-3) for c in range(3)])
    c=soft*.88+wide*.12
    l=c.mean(2,keepdims=True)
    c=l+(c-l)*.88
    c=172*(1-np.exp(-c/172*1.12))*.92+9
    c*=np.array([1.03,1.0,.90],np.float32)
    wear=sm(.30,.68,noise(W,H,70,811,6,1,.65))
    g1=noise(W,H,13,812,3)-.5
    g2=noise(W,H,5,813,2)-.5
    c*=((.80+.28*wear)*(1+g1*.24+g2*.13))[...,None]
    return c,sm(.10,.92,blur(a,2))

def hand():
    """ the cuff is near, the back of the hand bulges, the finger points away.
    Drawn far to near in the 40x40 frame of a menu cursor, tip at the upper right."""
    m=Metal((184,186,196),(250,206,112),41,1.0)
    far=(158,161,172)
    mid=(172,175,186)
    # index, foreshortened: three short blunt plates, the far one first
    m.plate([(34.0,2.2),(36.4,1.0),(38.3,1.2),(38.7,2.9),(37.4,4.3),(34.8,5.5)],30,8,glow=[(36.6,2.6,1.6,.40)],tint=far,shadow=.4)
    m.plate([(30.4,3.6,1),(34.0,1.9,1),(35.5,3.4,1),(35.2,5.4,1),(32.0,7.0,1)],34,8,ridge=[([(31.6,5.0),(33.4,4.2),(35.2,3.5)],4,3,9)],tint=mid)
    m.plate([(26.0,5.0,1),(30.6,3.1,1),(32.5,4.8,1),(32.3,7.4,1),(28.6,9.2,1)],38,9,ridge=[([(28.0,6.9),(30.2,5.8),(32.3,4.9)],5,3,11)],tint=mid)
    # folded fingers turn under, only their knuckle plates show past the hand
    m.plate([(29.6,14.4,1),(33.4,14.6),(34.5,16.2,1),(33.6,18.2),(30.6,18.8,1)],30,7,tint=far)
    m.plate([(29.8,10.6,1),(33.6,10.6),(34.9,12.6,1),(34.2,14.8),(30.4,15.2,1)],32,7,tint=mid)
    m.plate([(29.0,7.0,1),(32.4,6.9),(34.0,8.9,1),(33.3,11.0),(29.8,11.4,1)],32,7,tint=mid)
    # thumb, standing up behind the hand
    m.plate([(18.9,4.6),(20.2,2.5),(22.0,2.2),(22.6,3.6),(21.8,6.2),(19.6,7.2)],30,8,tint=far)
    m.plate([(16.4,8.0,1),(19.2,5.2,1),(21.8,6.4,1),(20.6,10.6,1),(16.0,13.0,1)],36,8,glow=[(18.4,8.4,2.2,.35)],tint=mid)
    # edge of the palm, in shade
    m.plate([(21.4,20.6,1),(27.0,18.0),(32.6,15.8,1),(32.9,18.6),(28.2,21.4),(23.0,23.8,1)],34,7,tint=(124,126,136))
    # back of the hand: a high dome, flutes opening from the wrist
    m.plate([(15.2,13.6,1),(17.6,9.8),(21.4,6.8),(25.6,5.2),(29.0,6.4,1),(31.0,9.6),(31.9,13.2),(31.4,16.6,1),(27.6,19.2),(22.6,21.6,1),(19.6,17.6)],150,10,k=.80,glow=[(25.4,12.8,5.6,1.05),(20.6,10.6,3.2,.25)],
        ridge=[([(20.0,16.4),(24.2,12.2),(28.6,8.4)],8,4,24)],flute=[([(18.4,14.2),(20.6,11.0),(23.6,8.0)],4,2,11),([(19.0,15.4),(22.0,11.8),(25.8,8.0)],4,2,10),([(21.2,17.6),(25.4,14.2),(30.0,11.8)],4,2,10),([(22.0,19.0),(26.0,16.4),(30.4,14.6)],4,2,11)])
    m.plate([(25.0,5.0,1),(28.4,4.7),(31.0,7.0,1),(29.4,9.4),(26.0,10.0,1),(26.4,7.4)],40,9,glow=[(28.6,6.9,2.2,.45)],ridge=[([(26.8,7.6),(28.8,7.0),(30.6,6.8)],5,3,11)])
    # wrist lames, each one nearer and wider
    u=(.735,-.678)
    v=(.678,.735)
    for i in range(3):
        cx,cy=19.1-u[0]*1.45*i,18.0-u[1]*1.45*i
        hw=5.3+.35*i
        q=lambda a,b:(cx+u[0]*a+v[0]*b,cy+u[1]*a+v[1]*b)
        m.plate([(*q(.1,-hw),1),(*q(1.5,-hw*.5),0),(*q(2.1,0),1),(*q(1.5,hw*.5),0),(*q(.1,hw),1),(*q(-1.7,hw+.1),1),(*q(-.5,hw*.5),0),(*q(.2,0),1),(*q(-.5,-hw*.5),0),(*q(-1.7,-hw-.1),1)],26,6)
    # cuff, nearest: flares towards the viewer and ends in a pointed rim
    m.plate([(12.6,15.2,1),(9.6,16.4),(6.0,18.2,1),(6.6,21.8),(6.4,26.2,1),(10.6,28.0),(15.6,31.0,1),(17.8,28.2),(20.6,25.6,1),(18.6,22.4),(16.8,20.0,1),(14.6,17.4)],76,12,glow=[(11.6,22.6,4.6,.75),(8.0,19.6,2.6,.35)],
        ridge=[([(7.4,25.4),(11.8,22.0),(16.2,20.6)],8,4,22)],flute=[([(7.4,20.0),(10.6,18.4),(13.4,17.4)],4,2,11),([(7.6,22.6),(11.0,20.2),(14.8,18.8)],4,2,10),([(10.4,27.0),(13.6,23.6),(17.4,21.8)],4,2,10),([(14.2,29.2),(16.0,26.0),(19.0,23.8)],4,2,11)])
    for x,y in ((17.4,13.4),(23.6,20.0),(12.0,16.8),(18.8,25.6)):
        m.rivet(x,y,8)
    m.out('hand')

if __name__=='__main__':
    hand()
