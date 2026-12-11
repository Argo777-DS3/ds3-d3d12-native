import numpy as np, sys
from PIL import Image
r=np.load('noise.npy')
def N(q,lam):
    c=(q/(8*lam))*64-0.5
    f=np.floor(c);t=c-f;i=f.astype(np.int64)%64;j=(i+1)%64
    out=0
    for dx in (0,1):
        for dy in (0,1):
            for dz in (0,1):
                ii=np.where(dx,j[...,0],i[...,0]);jj=np.where(dy,j[...,1],i[...,1]);kk=np.where(dz,j[...,2],i[...,2])
                w=(t[...,0] if dx else 1-t[...,0])*(t[...,1] if dy else 1-t[...,1])*(t[...,2] if dz else 1-t[...,2])
                out=out+w*r[ii,jj,kk]
    return out
sst=lambda a,b,x:np.clip((x-a)/(b-a),0,1)**2*(3-2*np.clip((x-a)/(b-a),0,1))
D=np.array([0.8,0,0.6])
def zxy(q):return q[...,[2,0,1]]
def ground(x,z):  # synthetic terrain: gentle undulation + a raised platform
    return 0.6*np.sin(x*0.05)+0.4*np.cos(z*0.07)
import json,os
P=dict(SN=0.08,top0=0.2,top1=1.2,SV=0.25,vlo=0.22,vhi=0.42,eh=2.5,etop=7.0,warp=3.0,bl=12.0,fl=4.0,blo=-0.05,bhi=0.25,wl=12.0,dl=4.0,flat=1.8,lreach=70.0,wreach=40.0)
if os.environ.get('SIMP'):P.update(json.loads(os.environ['SIMP']))
CAM=np.array([0,2.6,0])
def dens(p,t,mode,P=P):
    a=np.maximum(p[...,1]-ground(p[...,0],p[...,2]),0)
    if mode=='cur':
        n=(N(p-np.array([.48,.05,.36])*t,6)+0.5*N(zxy(p-1.6*np.array([.48,.05,.36])*t),6/2.7))/1.5
        return 0.03*np.exp(-a/2.5)*(0.1+0.9*sst(-0.1,0.35,n))
    q=p.copy();q[...,1]=3.1
    u=np.clip(0.5+N(q-0.25*t*D,16),0,1);top=P['top0']+P['top1']*u
    Pn=1-sst(top-0.3,top+0.3,a)
    nb=(N(p-0.4*t*D,P['bl'])+0.5*N(zxy(p-0.6*t*D),P['fl']))/1.5
    B=sst(P['blo'],P['bhi'],nb)
    w0=p-0.3*t*D
    wx=N(w0,10);wz=N(zxy(w0)+17.3,10)
    pw=p+P['warp']*np.stack([wx,0.35*wx,wz],-1)
    qs=pw-0.7*t*D;qs=qs*np.array([1,P['flat'],1])
    ns=(N(qs,P['wl'])+0.35*N(zxy(qs),P['dl']))/1.35
    V=sst(P['vlo'],P['vhi'],ns)
    E=np.exp(-a/P['eh'])*(1-sst(P['etop']-4,P['etop'],a))
    dist=np.linalg.norm(p-CAM,axis=-1)
    return P['SN']*Pn*B*np.clip((P['lreach']-dist)/30,0,1)+P['SV']*V*E*np.clip((P['wreach']-dist)/15,0,1)
def render(mode,W=480,H=270,t=0.0,cam=np.array([0,2.6,0]),yaw=0.0,pitch=-0.12,P=P,out='x.png'):
    fov=np.radians(60)
    xs=(np.arange(W)+0.5)/W*2-1;ys=1-(np.arange(H)+0.5)/H*2
    X,Y=np.meshgrid(xs*np.tan(fov/2)*W/H,ys*np.tan(fov/2))
    f=np.array([np.sin(yaw)*np.cos(pitch),np.sin(pitch),np.cos(yaw)*np.cos(pitch)]);rt=np.array([np.cos(yaw),0,-np.sin(yaw)]);up=np.cross(f,rt)
    d=X[...,None]*rt+Y[...,None]*up+f;d/=np.linalg.norm(d,axis=-1,keepdims=True)
    sun=np.array([-0.5,0.35,0.8]);sun/=np.linalg.norm(sun)
    Lsun=np.array([3.0,2.2,1.4]);Lamb=np.array([0.35,0.4,0.5])
    # background: march for ground hit
    T=np.ones((H,W));S=np.zeros((H,W,3));hit=np.zeros((H,W),bool);bg=np.zeros((H,W,3))
    ts=np.concatenate([np.linspace(0.3,20,70),np.linspace(20.5,90,60),np.linspace(92,200,20)])
    prev=0.3
    g=lambda c:0.5+0.5*np.sin(c)  
    for tt in ts:
        dt=tt-prev;prev=tt
        p=cam+d*tt
        gy=ground(p[...,0],p[...,2]);newhit=(p[...,1]<gy)&~hit
        if newhit.any():
            chk=((np.floor(p[...,0]/2)+np.floor(p[...,2]/2))%2)*0.15+0.12
            col=chk[...,None]*(Lsun*0.55+Lamb)
            bg[newhit]=col[newhit];hit|=newhit
        alive=~hit
        if not alive.any():break
        if mode!='none':
            s=dens(p,t,mode,P)*alive
            if mode=='cur':ls=Lsun*0.25*1.0+Lamb
            else:
                tau=0
                for st,w in ((0.6,1.2),(1.8,1.2),(4.2,3.6)):tau=tau+dens(p+st*sun,t,mode,P)*w
                tu=0
                for st,w in ((0.8,1.6),(2.4,1.6)):tu=tu+dens(p+st*np.array([0,1,0]),t,mode,P)*w
                c=(d*sun).sum(-1);hg=lambda gg:(1-gg*gg)/(1+gg*gg-2*gg*c)**1.5
                ph=0.75*hg(0.55)+0.25*hg(-0.15)
                ls=(0.25*ph*np.exp(-tau))[...,None]*Lsun+(0.5+0.5*np.exp(-0.5*tu))[...,None]*Lamb
                ls=ls*0.9
            dT=np.exp(-s*dt)
            S+=(T*(1-dT))[...,None]*ls
            T*=dT
    sky=np.array([0.9,0.7,0.5])*(1-0.3*np.clip(d[...,1],0,1))[...,None]
    bg[~hit]=sky[~hit]
    img=bg*T[...,None]+S
    img=img/(1+img)
    im=Image.fromarray((np.clip(img,0,1)**(1/2.2)*255).astype(np.uint8));im.save(out);return img
if __name__=='__main__':
    m=sys.argv[1];tt=float(sys.argv[2]) if len(sys.argv)>2 else 0
    yaw=float(sys.argv[3]) if len(sys.argv)>3 else 0
    render(m,W=320,H=180,t=tt,yaw=yaw,out=f'sim-{m}-{tt:g}-{yaw:g}.png')
