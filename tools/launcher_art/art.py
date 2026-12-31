#!/usr/bin/env python3
"""Draw the launcher's artwork (assets/launcher/ui). Everything is computed here: noise, curves and
lighting. No game file is read, so the pictures ship with the launcher and are there before a disc is.

    python3 tools/launcher_art/art.py [NAME ...]        needs numpy and Pillow, about 10 s

Sizes: 1 dp of the launcher is 3 px in most pictures. port/ui/launcher.rcss names the parts of each
picture in pixels (@spritesheet), so a picture that changes size changes there too.
gauntlet.py draws the menu hand."""
import math
import sys
from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw

OUT=Path(__file__).resolve().parents[2]/'assets/launcher/ui'


def lerp(a,b,t):
    return a+(b-a)*t

def sm(a,b,x):
    t=np.clip((x-a)/(b-a),0,1)
    return t*t*(3-2*t)

def noise(w,h,cell,seed,oct=4,ax=1.0,gain=.5):
    r=np.random.default_rng(seed)
    o=np.zeros((h,w),np.float32)
    amp=1
    tot=0
    for i in range(oct):
        c=max(cell/2**i,1.0)
        gw=max(int(w/(c*ax))+3,4)
        gh=max(int(h/c)+3,4)
        g=Image.fromarray(r.random((gh,gw)).astype(np.float32))
        o+=amp*np.asarray(g.resize((w,h),Image.BICUBIC))
        tot+=amp
        amp*=gain
    return o/tot

def box1(a,r):
    r=max(1,int(round(r)))
    p=np.pad(a,((r+1,r),(0,0)),"edge").astype(np.float64)
    c=p.cumsum(0)
    n=2*r+1
    return ((c[n:]-c[:-n])/n).astype(np.float32)

def blur(a,r):
    if r<1:
        return .25*a+.125*(np.roll(a,1,0)+np.roll(a,-1,0)+np.roll(a,1,1)+np.roll(a,-1,1))+.0625*(np.roll(a,(1,1),(0,1))+np.roll(a,(-1,-1),(0,1))+np.roll(a,(1,-1),(0,1))+np.roll(a,(-1,1),(0,1)))
    for _ in range(3):
        a=box1(box1(a,r).T,r).T
    return a

class Pen:
    SS=2
    def __init__(s,w,h):
        s.w,s.h=w,h
        s.im=Image.new('L',(w*s.SS,h*s.SS))
        s.d=ImageDraw.Draw(s.im)
    def dot(s,x,y,r):
        k=s.SS
        s.d.ellipse([(x-r)*k,(y-r)*k,(x+r)*k,(y+r)*k],fill=255)
    def poly(s,p):
        s.d.polygon([(x*s.SS,y*s.SS) for x,y in p],fill=255)
    def line(s,p,w):
        s.d.line([(x*s.SS,y*s.SS) for x,y in p],fill=255,width=int(w*s.SS),joint='curve')
    def curl(s,x,y,a,L,k0,k1,w0,w1,p=2.0,ball=0,sg=1):
        """a stroke whose curvature grows from k0 to k1: opens as a stem, closes as a volute"""
        n=int(L/1.0)
        pts=[]
        for i in range(n):
            t=i/n
            pts.append((x,y,a))
            s.dot(x,y,max(.6,lerp(w0,w1,t)*(.35+.65*math.sin(math.pi*min(1,t*1.15+.12)))))
            a+=sg*(k0+(k1-k0)*t**p)
            x+=math.cos(a)
            y+=math.sin(a)
        if ball:
            s.dot(x,y,ball)
        return pts
    def leaf(s,x,y,a,L,w,bend=.5):
        l=[]
        r=[]
        for i in range(41):
            t=i/40
            b=a+bend*t
            q=w*math.sin(math.pi*t**.7)*(1-t*.25)
            l.append((x-math.sin(b)*q,y+math.cos(b)*q))
            r.append((x+math.sin(b)*q*.55,y-math.cos(b)*q*.55))
            x+=math.cos(b)*L/40
            y+=math.sin(b)*L/40
        s.poly(l+r[::-1])
    def get(s):
        return np.asarray(s.im.resize((s.w,s.h),Image.LANCZOS)).astype(np.float32)/255

def relief(m,r=2.2):
    h=blur(m,r)*.65+blur(m,r*2.6)*.35
    gy,gx=np.gradient(h)
    return (gx*.6+gy)*r*2.2

def save(rgb,a,name):
    image=Image.fromarray(np.dstack([np.clip(rgb,0,255),np.clip(a,0,1)*255]).astype(np.uint8))
    write(image,name,SCALE.get(name,.75))

def write(image,name,scale):
    """reduce to the shipped size; fewer levels per channel (the grain hides it) keep the files small"""
    image=image.resize((round(image.width*scale),round(image.height*scale)),Image.LANCZOS)
    if image.getchannel('A').getextrema()[0]==255:
        image=image.convert('RGB').quantize(256,Image.Quantize.MEDIANCUT,dither=Image.Dither.NONE)
    else:
        pixels=np.asarray(image).copy()
        pixels[pixels[...,3]==0]=0
        pixels[...,:3]&=0xF8
        pixels[...,:3]|=pixels[...,:3]>>5
        image=Image.fromarray(pixels)
    OUT.mkdir(parents=True,exist_ok=True)
    path=OUT/f'{name}.png'
    image.save(path,optimize=True)
    print(f'{path.name} {image.width}x{image.height} {path.stat().st_size//1024} KB')

def over(rgb,col,m):
    return rgb+(np.asarray(col,np.float32)-rgb)*np.clip(m,0,1)[...,None]

def bez(p,P,w0,w1):
    for i in range(401):
        t=i/400
        c=((1-t)**3,3*t*(1-t)**2,3*t*t*(1-t),t**3)
        p.dot(sum(k*q[0] for k,q in zip(c,P)),sum(k*q[1] for k,q in zip(c,P)),lerp(w0,w1,t))

def volute(p,cx,cy,R,a0,dr,turns,w0,w1,ball):
    n=900
    for i in range(n):
        t=i/n
        r=R*(.2+.8*(1-t)**1.25)
        a=a0+dr*t*turns*2*math.pi
        x,y=cx+r*math.cos(a),cy+r*math.sin(a)
        p.dot(x,y,lerp(w0,w1,t))
    p.dot(x,y,ball)

def flourish(p,cx,cy,u,sg):
    """half of a scroll sprig: two volutes rolling away from each other, three leaves; sg = down or up"""
    P=lambda x,y:(cx+x,cy+y*sg)
    q=math.pi/2*sg
    bez(p,[P(0,1),P(60,2),P(120,9),P(176,9)],4.6,5.0)
    volute(p,*P(176,45),36,-q,sg,1.75,5.0,2.2,6)
    bez(p,[P(150,9),P(120,7),P(100,12),P(72,16)],2.6,4.0)
    volute(p,*P(72,42),26,-q,-sg,1.6,4.0,2.0,5)
    p.leaf(*P(190,10),.10*sg,118,10,.22*sg)
    p.leaf(*P(213,41),.35*sg,62,8,-.45*sg)
    p.leaf(*P(128,13),1.45*sg,58,8,-.7*sg)
    p.leaf(*P(44,40),2.4*sg,34,6,.6*sg)

def bar(name,dark,light,vein,gold,w=1720,h=232,seed=5,on=True,sprig=True,fig_c=(74,104,52),ink_c=(116,124,90)):
    u=4
    Y,X=np.mgrid[0:h,0:w].astype(np.float32)
    # worn, printed-looking cloth: an even ground, fine crackle, a faint woven figure and grain
    n=noise(w,h,150,seed,6,1.3,.6)
    wx=noise(w,h,110,seed+1,5,1.4,.6)
    wear=noise(w,h,26,seed+15,5,1,.65)
    rgb=np.asarray(dark,np.float32)+(np.asarray(light,np.float32)-dark)*sm(.25,.8,n)[...,None]
    rgb=over(rgb,[40,34,18],sm(.52,.72,noise(w,h,130,seed+4,4,1.2))*.28)
    def vein_at(c,sd,wd):   # level line of a noise field, same width everywhere
        q=noise(w,h,c,sd,5,1.15,.55)-.5
        gy,gx=np.gradient(q)
        return sm(wd,0,np.abs(q)/(np.hypot(gx,gy)+2.5e-4))
    crack=vein_at(170,seed+2,3.4)*sm(.38,.60,wx)+vein_at(95,seed+3,2.8)*sm(.44,.64,wx[::-1])*.65+vein_at(60,seed+5,2.4)*sm(.48,.68,n)*.45
    crack*=.25+.9*sm(.35,.65,wear)
    rgb=over(rgb,vein,blur(crack,1)*.46+blur(crack,6)*.42)
    f=np.cos(X*math.pi/86)+np.cos((Y-h/2)*math.pi/58)   # ogee lattice, two rules per cell
    fig=np.exp(-(f/.085)**2)+.7*np.exp(-((np.abs(f)-1.05)/.07)**2)
    rgb=over(rgb,fig_c,blur(fig,1)*.34*(.35+.65*sm(.3,.6,wear)))
    g1=noise(w,h,7,seed+9,3,1,.7)-.5
    g2=noise(w,h,2.2,seed+10,2)-.5
    rgb*=(1+g1*.55+g2*.42)[...,None]
    rgb+=((g1*8+g2*8))[...,None]*np.array([.9,1,.75])
    e=np.minimum(Y,h-Y)
    rgb*=(.5+.5*sm(10,80,e))[...,None]
    rgb*=(.72+.28*sm(60,330,np.minimum(X,w-X)))[...,None]
    p=Pen(w,h)
    for sg in (1,-1):
        flourish(p,26*u,h/2,u,sg)
    p.leaf(26*u+232,h/2,0,96,7,0)
    p.dot(26*u,h/2,10)
    m=p.get()*sprig
    m=np.maximum(m,m[:,::-1])
    # the sprig is printed, not raised: flat sage ink, soft edge, rubbed away in places
    fat=sm(.30,.80,blur(m,1))
    soft=blur(fat,1)*.72+blur(fat,5)*.28
    ink=soft*(.66+.40*sm(.34,.62,wear))*(1+g1*.7)
    rgb*=(1-.22*blur(m,9))[...,None]
    rgb=over(rgb,ink_c,ink*.60)
    g=np.asarray(gold,np.float32)
    # rails: a low, rubbed bead; the metal is worn like the ground, so it does not outshine it
    rub=.74+.34*sm(.3,.7,wear)
    for y0 in (13,h-13):
        t=(Y-y0)/4.6
        b=blur(sm(1.15,.7,np.abs(t)),1)
        lit=.40+.34*np.sqrt(np.clip(1-t*t,0,1))*np.clip(.75-.4*t,0,1.2)
        rgb*=(1-.5*sm(16,4,np.abs(Y-y0)))[...,None]
        k=(b*.88)[...,None]
        rgb=rgb*(1-k)+g*(lit*rub*(1+g1*.35))[...,None]*k
    a=sm(4,6.5,e)
    # end posts
    cw=74
    q=Pen(cw,h)
    c=cw/2
    for s in (1,-1):
        for sx in (1,-1):
            volute(q,c+sx*11.5,h/2+s*46,11.5,math.pi if sx>0 else 0,sx*s,1.35,2.6,1.6,2.8)
        bez(q,[(c,h/2+s*20),(c,h/2+s*30),(c,h/2+s*40),(c,h/2+s*46)],2.4,2.6)
        q.leaf(c,h/2+s*56,s*math.pi/2,34,5.5,0)
    q.poly([(c,h/2-19),(c+13,h/2),(c,h/2+19),(c-13,h/2)])
    mm=q.get()
    YY,XX=np.mgrid[0:h,0:cw].astype(np.float32)
    dx=np.minimum(XX,cw-XX)
    dy=np.minimum(YY,h-YY)
    ch=np.minimum(np.minimum(dx,dy),(dx+dy-13)/1.414)
    post=np.zeros((h,cw,3),np.float32)+np.array([20,17,13],np.float32)
    post+=(noise(cw,h,18,3,3)-.5)[...,None]*16
    fr=sm(1.5,3.5,ch)*sm(11.5,9.5,ch)
    hgt=np.sin(np.clip((ch-2)/9,0,1)*math.pi)
    gy,gx=np.gradient(hgt)
    pw=(.66+.5*sm(.3,.7,noise(cw,h,24,31,5,1,.65)))*(1+(noise(cw,h,5,32,3)-.5)*.5)
    post=over(post,g*.60*pw[...,None],blur(fr,1))
    post+=((gx+gy*1.2)*.75)[...,None]*g*fr[...,None]
    post=over(post,g*.60*pw[...,None],blur(mm,1)*.8)
    post+=(relief(mm,2)*.55)[...,None]*g
    pa=sm(.5,2.5,ch)
    for x0,P,A in ((0,post,pa),(w-cw,post[:,::-1],pa[:,::-1])):
        rgb[:,x0:x0+cw]=P
        a[:,x0:x0+cw]=A
    sh=np.ones(w,np.float32)
    xs=np.arange(w)
    sh*=1-.6*np.where(xs>=cw,np.exp(-(xs-cw)/12),0)
    sh*=1-.6*np.where(xs<w-cw,np.exp(-(w-cw-xs)/12),0)
    rgb*=sh[None,:,None]
    if not on:
        l=rgb.mean(2,keepdims=True)
        rgb=(l*.86+rgb*.14)*np.array([.70,.67,.62])
    save(rgb,a,name)

def slot(name,dark,light,vein,seed,sprig=False):
    """a save slot: a longer bar, with the sprig only when it is empty, in the colour of its state"""
    bar(name,dark,light,vein,G,w=2940,h=252,seed=seed,sprig=sprig,fig_c=[c*1.9+6 for c in light],ink_c=(112,100,74))

def paper(name,w=2224,h=1880,seed=21,base=None,frame=True,light=1.0,rips=30):
    Y,X=np.mgrid[0:h,0:w].astype(np.float32)
    d=np.minimum(np.minimum(X,w-1-X),np.minimum(Y,h-1-Y)) if base is None else base(X,Y,w,h)
    rag=16+34*noise(w,h,170,seed,3)+20*(noise(w,h,46,seed+1,3)-.5)+9*(noise(w,h,13,seed+2,3)-.5)
    r=np.random.default_rng(seed+3)
    per=2*(w+h)
    tear=np.zeros((h,w),np.float32)
    xi=noise(w,h,30,seed+4,3)-.5
    for i in range(rips):   # small rips, denser on a few stretches, none regular
        side=r.integers(4)
        L=(w if side<2 else h)
        c=r.uniform(.05,.95)*L
        dep=r.uniform(14,70)*(1 if r.random()<.75 else 1.35)
        wd=r.uniform(5,20)
        sl=r.uniform(-.5,.5)
        al,inn=((X,Y),(X,h-1-Y),(Y,X),(Y,w-1-X))[side]
        tear=np.maximum(tear,np.clip(1-np.abs(al-c-sl*inn+xi*22)/(wd*np.clip(1-inn/dep/1.6,.05,1)),0,1)*dep*(inn<dep*1.7))
    d=d-rag-tear*.85
    a=sm(-1.2,1.2,d)
    n1=noise(w,h,520,seed+5,4)
    n2=noise(w,h,140,seed+6,6,1,.62)
    n3=noise(w,h,5,seed+7,3)
    fib=noise(w,h,4,seed+8,2,9)
    cx=(X/w-.5)*2
    cy=(Y/h-.5)*2
    rad=np.sqrt((np.abs(cx)**2.6+np.abs(cy)**2.6))
    t=np.clip(1.04-rad*.62+(n1-.5)*.55,0,1)
    rgb=np.array([112,86,52],np.float32)+(np.array([199,173,124],np.float32)-[112,86,52])*t[...,None]
    rgb*=(1+(n2-.5)*.24+(noise(w,h,26,seed+13,4)-.5)*.20+(n3-.5)*.26+(fib-.5)*.12)[...,None]
    st=(sm(.52,.78,noise(w,h,300,seed+11,6,1,.62))*.24+sm(.60,.80,noise(w,h,60,seed+12,5,1,.6))*.16)
    rgb=over(rgb,[108,70,36],st)
    for _ in range(9): # faint drop marks
        x,y,R=r.uniform(.1,.9)*w,r.uniform(.1,.9)*h,r.uniform(9,30)
        q=np.hypot(X-x,Y-y)/R+(n2-.5)*.5
        rgb*=(1+-.07*np.exp(-((q-1)/.2)**2)-.03*sm(1,.9,q))[...,None]
    for ang,off,k in ((.05,.34,.045),(1.52,.63,.04)): # old folds
        q=(X/w-.5)*math.sin(ang)*w+(Y/h-off if ang<1 else 0)*h*math.cos(ang) if ang<1 else X-off*w+(n1-.5)*60
        q=q+(n2-.5)*16
        rgb*=(1+k*np.tanh(q/5)*np.exp(-np.abs(q)/70))[...,None]
    ed=np.maximum(d,0)
    rgb=over(rgb,[62,40,20],.72*np.exp(-ed/42)+.30*np.exp(-ed/130))
    rgb=over(rgb,[22,14,8],np.exp(-(ed/5)**2)*.95)
    gy,gx=np.gradient(blur(sm(0,26,d),3))
    rgb+=((gx+gy)*-900)[...,None]*np.array([.9,.8,.6])*(d>5)[...,None]*.6
    rgb*=light
    if not frame:
        return save(rgb,a,name)
    # printed frame: two rules that bow inward around a corner device
    p=Pen(w,h)
    I=100
    R=112
    def corner(fx,fy):
        q=lambda x,y:(x if fx else w-x, y if fy else h-y)
        return q
    def rule(ins,R,wd):
        pts=[]
        for (fx,fy,rev) in ((1,1,0),(0,1,1),(0,0,0),(1,0,1)):
            q=corner(fx,fy)
            arc=[q(ins+R*math.sin(b),ins+R*math.cos(b)) for b in np.linspace(math.pi*0,math.pi/2,40)]
            pts+=arc[::-1] if rev else arc
        p.line(pts+[pts[0],pts[1]],wd)
    rule(I,R,8)
    rule(I+20,R+4,3)
    one=Pen(330,330)
    c0=I+2
    dg=math.pi/4
    one.poly([(c0+4,c0-10),(c0+22,c0+22),(c0-10,c0+4),(c0-16,c0-16)])
    for s in (1,-1):
        one.curl(c0-6,c0-6,dg-s*1.02,112,.002,.125,5.6,2.6,2.4,5.6,s)
        one.leaf(c0+6,c0+6,dg-s*.55,46,8,s*.5)
    one.leaf(c0+12,c0+12,dg,40,7,0)
    m=p.get()
    k=one.get()
    m[:330,:330]=np.maximum(m[:330,:330],k)
    m[:330,-330:]=np.maximum(m[:330,-330:],k[:,::-1])
    m[-330:,:330]=np.maximum(m[-330:,:330],k[::-1])
    m[-330:,-330:]=np.maximum(m[-330:,-330:],k[::-1,::-1])
    wear=.55+.45*sm(.30,.55,n2)
    rgb=over(rgb,[70,47,24],m*.66*wear)
    rgb-=(relief(m,2.0)*95*wear)[...,None]*np.array([1,.88,.66])
    save(rgb,a,name)

def wood(w,h,seed,ax=14):
    q=noise(w,h,26,seed,5,ax,.6)
    k=noise(w,h,5,seed+1,3,ax*1.5)
    z=noise(w,h,300,seed+2,4,2)
    return np.array([30,22,14],np.float32)*(.55+.9*z[...,None])*(.72+.55*q[...,None])*(.85+.3*k[...,None])

def frieze(name,w=3840,h=138,seed=71):
    """carved strip under the title: dark wood, worn metal rails, a wave scroll that fades towards the middle"""
    Y,X=np.mgrid[0:h,0:w].astype(np.float32)
    rgb=wood(w,h,seed,9)
    e=np.minimum(Y,h-Y)
    rgb*=(.45+.55*sm(8,50,e))[...,None]
    p=Pen(w//2,h)
    c=h/2
    step=172
    x=70
    i=0
    while x<w//2-60:
        sg=1 if i%2 else -1
        big=max(.55,1-i*.035)
        R=33*big
        volute(p,x+step*.45,c+sg*9,R,-math.pi/2*sg,sg,1.55,4.6*big,1.8,5*big)
        bez(p,[(x-step*.42,c-sg*20),(x-step*.1,c-sg*52*big),(x+step*.12,c+sg*(9)-sg*R*1.35),(x+step*.45,c+sg*9-sg*R)],2.2,4.6*big)
        p.leaf(x+step*.62,c-sg*22,-.35*sg,58*big,8*big,.8*sg)
        p.leaf(x+step*.05,c-sg*34,-.95*sg,30*big,6,.4*sg)
        x+=step
        i+=1
    m=p.get()
    m=np.concatenate([m,m[:,::-1]],1)
    fade=.30+.70*sm(500,60,np.minimum(X,w-X))
    wear=noise(w,h,24,seed+5,5,1,.65)
    m=blur(m,1)*fade*(.6+.5*sm(.3,.65,wear))
    rgb*=(1-.5*blur(m,6))[...,None]
    rgb=over(rgb,[122,108,80],m*.55)
    rgb+=(relief(m,2)*30)[...,None]*np.array([1,.92,.72])
    for y0 in (9,h-9):
        t=(Y-y0)/4.2
        b=blur(sm(1.2,.6,np.abs(t)),1)
        rgb*=(1-.5*sm(14,4,np.abs(Y-y0)))[...,None]
        k=(b*.9)[...,None]
        rgb=rgb*(1-k)+np.array([132,120,98])*((.62-.28*t)*(.72+.4*sm(.3,.7,wear)))[...,None]*k
    save(rgb,sm(2,5,e),name)

def plate(name,c0,c1,rim,w=704,h=128,seed=81):
    Y,X=np.mgrid[0:h,0:w].astype(np.float32)
    dx=np.minimum(X,w-1-X)
    dy=np.minimum(Y,h-1-Y)
    d=np.minimum(np.minimum(dx,dy),(dx+dy-22)/1.414)
    n=noise(w,h,60,seed,5,1.6,.6)
    g1=noise(w,h,6,seed+1,3)-.5
    rgb=np.asarray(c0,np.float32)+(np.asarray(c1,np.float32)-c0)*(sm(.2,.85,n*.6+.45*(1-Y/h)))[...,None]
    f=np.abs(np.sin(X*math.pi/52+np.sin(Y*math.pi/32)*.9))
    rgb*=(1+g1*.7+(sm(.12,0,f)*.22))[...,None]
    rgb*=(.6+.4*sm(10,34,d))[...,None]
    for a,b,k in ((3,9,1.0),(14,17,.6)):
        q=sm(a-1.2,a+1,d)*sm(b+1.2,b-1,d)
        hgt=np.sin(np.clip((d-a)/(b-a),0,1)*math.pi)
        gy,gx=np.gradient(hgt)
        rgb=over(rgb,np.asarray(rim,np.float32)*(.7+.5*n[...,None]),q*k)
        rgb+=((gx+gy*1.2)*.6)[...,None]*np.asarray(rim)*q[...,None]
    rgb=over(rgb,[8,7,6],sm(4,1,d))
    save(rgb,sm(-.5,1,d),name)

def ribbon_shape(X,Y,w,h):
    t=X/w
    c=h*(.50-.10*sm(.70,1,t))
    hw=h*(.47-.41*sm(.70,.99,t)**.9)
    hw=np.where(Y>c,hw*(1-.35*sm(.60,.82,t)),hw)
    jag=np.interp(X[0],np.linspace(0,w,29),np.random.default_rng(12).uniform(-1,1,29))
    jb=np.interp(X[0],np.linspace(0,w,41),np.random.default_rng(5).uniform(-1,1,41))
    hw=hw+np.where(Y>c,jag,jb)*h*.15*sm(.50,.72,t)*sm(.90,.76,t)
    return np.minimum(np.minimum(hw-np.abs(Y-c)+14,X*1.0),(w-X)*.6)

def page(name,w=3840,h=2160,seed=91):
    """background of the settings: stained leather"""
    Y,X=np.mgrid[0:h,0:w].astype(np.float32)
    n1=noise(w,h,900,seed,4)
    n2=noise(w,h,170,seed+1,6,1,.62)
    n3=noise(w,h,6,seed+2,3)
    st=sm(.55,.8,noise(w,h,420,seed+3,6,1,.62))
    cx=(X/w-.47)*2
    cy=(Y/h-.55)*2
    rad=np.sqrt(np.abs(cx)**2.4+np.abs(cy)**2.6)
    t=np.clip(1.10-rad*.86+(n1-.5)*.45,0,1)
    rgb=np.array([15,11,7],np.float32)+(np.array([112,90,62],np.float32)-[15,11,7])*t[...,None]
    rgb*=(1+(n2-.5)*.34+(noise(w,h,40,seed+8,4,1,.6)-.5)*.34+(n3-.5)*.42)[...,None]
    rgb*=(1-.30*st)[...,None]
    save(rgb,np.ones((h,w)),name)

def world(name,w=3840,h=2160,seed=204):
    """background chart of an invented land: two coasts around an inner sea, drawn in brown ink"""
    r=np.random.default_rng(seed)
    lw,lh=w//4,h//4
    Y,X=np.mgrid[0:lh,0:lw].astype(np.float32)
    U=X/lw
    V=Y/lh
    f=np.full((lh,lw),-.62,np.float32)
    for cx,cy,rx,ry,k in ((.17,.42,.17,.36,1.15),(.33,.80,.17,.17,1.0),(.70,.24,.24,.20,1.1),(.84,.58,.13,.30,1.1),(.49,.20,.10,.12,.7),(.55,.62,.055,.075,.95),(.46,.50,.03,.05,.8),(.66,.88,.08,.06,.85)):
        f+=k*np.exp(-(((U-cx)/rx)**2+((V-cy)/ry)**2)**1.15)
    f+=(noise(lw,lh,260,seed+1,8,1,.60)-.5)*2.9
    up=lambda a:np.asarray(Image.fromarray(a.astype(np.float32)).resize((w,h),Image.BICUBIC))
    F=up(f)
    land=sm(-.004,.012,F)
    fs=blur(f,5)
    def level(a,l,wd):
        gy,gx=np.gradient(a)
        return sm(wd,wd*.35,np.abs(a-l)/(np.hypot(gx,gy)+1e-4))
    n1=noise(w,h,700,seed+2,4)
    n2=noise(w,h,150,seed+3,6,1,.62)
    n3=noise(w,h,6,seed+4,3)
    t=np.clip(.62+(n1-.5)*.8,0,1)
    rgb=np.array([48,37,23],np.float32)+(np.array([92,74,48],np.float32)-[48,37,23])*t[...,None]
    sea=np.array([37,31,22],np.float32)*(.8+.45*n1[...,None])
    rgb=sea+(rgb-sea)*land[...,None]
    sh=up(blur(sm(0,.02,f),7))
    rgb*=(1-.42*sh*(1-land))[...,None]
    ink=level(F,.004,3.6)*1.0
    FS=up(fs)
    for q,(l,k) in enumerate(((-.05,.42),(-.10,.30),(-.16,.20),(-.23,.12))):
        ink=np.maximum(ink,level(FS,l,1.9)*k*(1-land))
    im=Image.new('L',(w*2,h*2))
    d=ImageDraw.Draw(im)
    hl=Image.new('L',(w*2,h*2))
    dh=ImageDraw.Draw(hl)
    def ln(p,wd,c=255,dd=d):
        dd.line([(x*2,y*2) for x,y in p],fill=c,width=max(1,int(wd*2)),joint='curve')
    at=lambda a,x,y:a[min(lh-1,max(0,int(y/4))),min(lw-1,max(0,int(x/4)))]
    gy,gx=np.gradient(blur(f,9))
    mt=noise(lw,lh,120,seed+6,3,1.6)
    fo=noise(lw,lh,90,seed+7,3)
    used=[]
    # rivers run down the smoothed ground until they meet the sea
    for _ in range(60):
        x,y=r.uniform(.04,.96)*w,r.uniform(.06,.94)*h
        if at(fs,x,y)<.30 or any(math.hypot(x-a,y-b)<260 for a,b in used):
            continue
        p=[(x,y)]
        a=None
        for i in range(700):
            g=np.array([-at(gx,x,y),-at(gy,x,y)])
            a0=math.atan2(g[1],g[0])
            a=a0 if a is None else a+math.atan2(math.sin(a0-a),math.cos(a0-a))*.10
            b=a+.8*math.sin(i*.17+_)*.9
            x+=math.cos(b)*5
            y+=math.sin(b)*5
            p.append((x,y))
            if at(f,x,y)<.0 or not(0<x<w and 0<y<h):
                break
        else:
            continue
        if len(p)>45:
            used.append(p[0])
            for i in range(len(p)-1):
                ln(p[i:i+2],1.6+3.4*i/len(p),235)
            if len(used)>13:
                break
    def clear(x,y,R):
        return not any(math.hypot(x-a,y-b)<R for a,b in pts)
    pts=[]
    spots=[]
    for _ in range(14000):
        x,y=r.uniform(0,w),r.uniform(0,h)
        if at(f,x,y)>.16 and at(mt,x,y)>.60 and clear(x,y,r.uniform(46,78)):
            pts.append((x,y))
            spots.append((y,x,'m'))
    nm=len(pts)
    for _ in range(9000):
        x,y=r.uniform(0,w),r.uniform(0,h)
        if at(f,x,y)>.09 and at(fo,x,y)>.58 and at(mt,x,y)<.55 and clear(x,y,27):
            pts.append((x,y))
            spots.append((y,x,'t'))
    towns=[]
    for _ in range(4000):
        x,y=r.uniform(.05,.95)*w,r.uniform(.1,.92)*h
        if at(f,x,y)>.16 and at(f,x-55,y-50)>.05 and at(f,x+55,y-50)>.05 and clear(x,y,70) and not any(math.hypot(x-a,y-b)<430 for a,b in towns):
            towns.append((x,y))
            spots.append((y,x,'c'))
        if len(towns)>11:
            break
    for a in towns: # tracks to the nearest neighbour, only over land
        for b in sorted(towns,key=lambda q:math.hypot(q[0]-a[0],q[1]-a[1]))[1:3]:
            L=math.hypot(b[0]-a[0],b[1]-a[1])
            k=r.uniform(-.16,.16)
            P=[(a[0]+(b[0]-a[0])*s_+(b[1]-a[1])*k*math.sin(math.pi*s_),a[1]+(b[1]-a[1])*s_-(b[0]-a[0])*k*math.sin(math.pi*s_)) for s_ in np.linspace(.06,.94,int(L/9))]
            if L<900 and all(at(f,*q)>.01 for q in P):
                for i in range(0,len(P)-1,3):
                    ln(P[i:i+2],2.2,150)
    for y,x,k in sorted(spots):
        if k=='m':
            z=r.uniform(.8,1.45)
            hh=44*z
            ww=33*z
            j=r.uniform(-6,6)
            L=[(x-ww,y),(x-ww*.55,y-hh*.42),(x-ww*.3,y-hh*.55),(x+j,y-hh)]
            R=[(x+j,y-hh),(x+ww*.28,y-hh*.62),(x+ww*.62,y-hh*.30),(x+ww,y)]
            d.polygon([(a*2,b*2) for a,b in L+R[1:]],fill=0)
            dh.polygon([(a*2,b*2) for a,b in L+[(x+j*.4,y-hh*.3),(x+3,y)]],fill=120)
            ln(L,2.3,215)
            ln(R,3.4,250)
            for q in range(1,5):
                u=q/5
                ln([(x+j+(ww-j)*u,y-hh*(1-u)+3),(x+j*.6+(ww-j)*u*.52,y-hh*(1-u)*.52+q*2.0)],1.5,175)
        elif k=='t':
            z=r.uniform(.8,1.2)
            R=11*z
            d.ellipse([(x-R)*2,(y-R*2.1)*2,(x+R)*2,(y-R*.3)*2],fill=0,outline=205,width=4)
            d.arc([(x-R*.7)*2,(y-R*1.9)*2,(x+R*.8)*2,(y-R*.5)*2],-50,80,fill=170,width=5)
            ln([(x,y-R*.3),(x,y+3)],2.4,205)
        else:
            z=1.25
            B=lambda a,b,c,e:d.rectangle([(x+a*z)*2,(y+b*z)*2,(x+c*z)*2,(y+e*z)*2],fill=0,outline=255,width=5)
            B(-34,-22,34,0)
            B(-40,-38,-22,0)
            B(22,-38,40,0)
            B(-11,-54,11,0)
            for a,b,q in ((-31,-38,11),(31,-38,11),(0,-54,14)):
                d.polygon([((x+(a-q)*z)*2,(y+b*z)*2),((x+a*z)*2,(y+(b-22)*z)*2),((x+(a+q)*z)*2,(y+b*z)*2)],fill=255)
            d.rectangle([(x-5*z)*2,(y-13*z)*2,(x+5*z)*2,y*2],fill=255)
    # compass star in the inner sea
    cx,cy,R=.915*w,.835*h,128
    for q in range(16):
        a=q*math.pi/8
        L=R*(1 if q%4==0 else .66 if q%2==0 else .40)
        ww=R*(.10 if q%2==0 else .05)
        tip=(cx+math.sin(a)*L,cy-math.cos(a)*L)
        l=(cx-math.cos(a)*ww,cy-math.sin(a)*ww)
        rr=(cx+math.cos(a)*ww,cy+math.sin(a)*ww)
        ln([l,tip,rr],2)
        d.polygon([(cx*2,cy*2),(tip[0]*2,tip[1]*2),(rr[0]*2,rr[1]*2)],fill=230)
    for q,wd in ((.50,2.0),(.545,4.0),(1.12,2.0)):
        d.ellipse([(cx-R*q)*2,(cy-R*q)*2,(cx+R*q)*2,(cy+R*q)*2],outline=220,width=int(wd*2))
    ink=np.maximum(ink,np.asarray(im.resize((w,h),Image.LANCZOS)).astype(np.float32)/255)
    hi=np.asarray(hl.resize((w,h),Image.LANCZOS)).astype(np.float32)/255
    rgb*=(1+.30*hi)[...,None]
    wear=sm(.25,.6,n2)
    rgb=over(rgb,[15,10,6],blur(ink,1)*(.42+.36*wear))
    rgb*=(1+(n2-.5)*.62+(noise(w,h,40,seed+9,4,1,.6)-.5)*.30+(n3-.5)*.36)[...,None]
    YY,XX=np.mgrid[0:h,0:w].astype(np.float32)
    vg=np.sqrt((np.abs(XX/w-.5)*1.9)**2.6+(np.abs(YY/h-.5)*1.9)**2.6)
    rgb*=(1.02-.72*sm(.35,1.15,vg))[...,None]
    save(rgb,np.ones((h,w)),name)
G=[214,186,118]
# One plate in three lengths. A nine-patch shrinks its middle to the button: much more across than down,
# and the GPU takes a blurred mipmap for it, so each length is for buttons of about its own shape.
PLATES={'-on':([34,50,62],[76,98,112],[176,164,128]),'-off':([11,12,15],[27,28,33],[104,94,70])}
GREEN=([14,32,12],[26,50,23],[134,158,132])
SCALE={'paper':.65,'sheet':.5,'frieze':2/3,'map':.5,'page':.5}
JOBS={'bar-on':lambda:bar('bar-on',*GREEN,G),
      'bar-off':lambda:bar('bar-off',*GREEN,G,on=False),
      'plain-on':lambda:bar('plain-on',*GREEN,G,sprig=False),
      'plain-off':lambda:bar('plain-off',*GREEN,G,on=False,sprig=False),
      'slot':lambda:slot('slot',[13,17,27],[27,34,50],[132,146,176],47),
      'slot-green':lambda:slot('slot-green',[14,32,12],[28,54,25],[134,158,132],41),
      'slot-red':lambda:slot('slot-red',[30,13,11],[54,25,21],[172,136,122],53),
      'slot-empty':lambda:slot('slot-empty',[27,22,14],[44,37,24],[104,92,66],59,sprig=True),
      **{name+state:lambda name=name,w=w,state=state:plate(name+state,*PLATES[state],w=w)
         for name,w in (('chip',224),('plate',400),('wide',704)) for state in PLATES},
      'frieze':lambda:frieze('frieze'),
      'ribbon':lambda:paper('ribbon',1680,240,seed=133,base=ribbon_shape,frame=False,light=.93,rips=3),
      'paper':lambda:paper('paper'),
      'sheet':lambda:paper('sheet',3440,1500,seed=77,rips=38),
      'page':lambda:page('page'),
      'map':lambda:world('map')}

if __name__=='__main__':
    for name in sys.argv[1:] or JOBS:
        JOBS[name]()
