# I-0149 T6: the transmission lobe's furnace through the shader's own sampler (rt_path.hlsli PathTransmitSample, PathTransmitPdf,
# PathTransmitLobe, transcribed): the mean of f_t |N.l| / (pdf) over the draws kept beyond the plane (g.l < 0, N = g) against lobe.txt's
# tau(v) / t (the design review's ask: "a furnace of the shader's own sampler"). Both lobes: DS3's (Phong 32 about -v) and the
# Lambertian test tool's (cosine about -N).
import numpy as np
rng=np.random.default_rng(6)
def basis(a):
    t=np.cross(a,[0,0,1]) if abs(a[2])<0.999 else np.cross(a,[1,0,0]);t/=np.linalg.norm(t);return t,np.cross(a,t)
def run(nv,diffuse,n=2_000_000):
    N=np.array([0,0,1.0]);v=np.array([np.sqrt(1-nv*nv),0,nv]);u=rng.random((n,2))
    if diffuse:
        t,b=basis(-N);s=np.sqrt(u[:,0]);phi=2*np.pi*u[:,1];z=np.sqrt(1-u[:,0])
        l=np.outer(s*np.cos(phi),t)+np.outer(s*np.sin(phi),b)+np.outer(z,-N)
    else:
        t,b=basis(-v);c=u[:,0]**(1/33);s=np.sqrt(np.maximum(1-c*c,0));phi=2*np.pi*u[:,1]
        l=np.outer(s*np.cos(phi),t)+np.outer(s*np.sin(phi),b)+np.outer(c,-v)
    l/=np.linalg.norm(l,axis=1)[:,None];kept=l@N<0;nl=np.abs(l@N)
    if diffuse:f=(20/33)*np.maximum(-(l@N),0)/np.pi;pdf=np.maximum(-(l@N),0)/np.pi   # the value max(-N.l, 0) (the second step review M-a)
    else:
        bb=max(nv+1,0)*0.5;cosa=np.clip(l@(-v),0,1);f=10/np.pi*cosa**32*bb*bb*nl;pdf=33/(2*np.pi)*cosa**32
    w=np.where(kept&(pdf>0),f/np.where(pdf>0,pdf,1),0);return w.mean(),kept.mean()
for nv in (1.0,0.9,0.7,0.5,0.3,0.1,0.02):
    a,ka=run(nv,False);d,kd=run(nv,True)
    print(f"N.v {nv:4.2f}  DS3 lobe tau/t {a:.4f} (kept {ka:.3f})  Lambertian tau/t {d:.4f} (20/33 = {20/33:.4f})")
