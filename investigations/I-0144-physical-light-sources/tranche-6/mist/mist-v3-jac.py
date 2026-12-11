# D-0339 F3 v3, the step review of e1a86e201: the wisps warp Jacobian diag(1,FLAT,1)(I + WARP [grad wx; WARP_Y grad wx; grad wz]) sampled at 2 million points (spectral norm p99 2.24, max 2.59; the height row max 2.36), under the squeeze 2.88. Run mist-v3-grad.py first (same cwd).
import numpy as np
n=np.load("mist-v3-noise-rtfog.npy")
q8=np.round((n+1)/2*255)/255;n=2*q8-1
S=64
def tri(u):  # u: (...,3) in texture periods, wrap; texel centres at (i+0.5)/S
    t=u*S-0.5;f=np.floor(t);r=t-f;i=f.astype(int)
    out=0
    for a in (0,1):
      for b in (0,1):
        for c in (0,1):
          w=(r[...,0] if a else 1-r[...,0])*(r[...,1] if b else 1-r[...,1])*(r[...,2] if c else 1-r[...,2])
          out=out+w*n[(i[...,0]+a)%S,(i[...,1]+b)%S,(i[...,2]+c)%S]
    return out
WARP=3.0;WY=0.35;WL=10.0;SH=17.3;FLAT=1.8;PER=8
rng=np.random.default_rng(1)
N=2_000_000
p=rng.uniform(0,PER*WL,(N,3))
def qmap(p):
    wx=tri(p/(PER*WL));
    pz=np.stack([p[:,2],p[:,0],p[:,1]],-1)+SH
    wz=tri(pz/(PER*WL))
    q=p+WARP*np.stack([wx,WY*wx,wz],-1);q[:,1]*=FLAT;return q
h=1e-3
J=np.zeros((N,3,3))
for k in range(3):
    e=np.zeros(3);e[k]=h
    J[:,:,k]=(qmap(p+e)-qmap(p-e))/(2*h)
s=np.linalg.norm(J,ord=2,axis=(1,2))
print("spectral norm of J: p50",np.quantile(s,.5),"p99",np.quantile(s,.99),"p99.9",np.quantile(s,.999),"max",s.max())
yrow=np.linalg.norm(J[:,1,:],axis=1)
print("y row norm: p99",np.quantile(yrow,.99),"max",yrow.max())
print("share above 2.88:",(s>2.88).mean())
print("claimed squeeze",FLAT*(1+WARP*2.0/WL))
