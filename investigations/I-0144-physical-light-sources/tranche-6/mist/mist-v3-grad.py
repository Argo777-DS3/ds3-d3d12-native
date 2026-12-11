# D-0339 F3 v3, the step review of e1a86e201 (fresh Opus): the 64^3 noise rebuilt as rt_fog.h RtFogNoiseValues builds it, R8-quantised; its per-axis gradient a lattice cell (p99 1.82, max 3.01). Writes mist-v3-noise-rtfog.npy (cwd) for mist-v3-jac.py.
import numpy as np
M=0xFFFFFFFF
def hsh(x,y,z):
    h=(0x9E3779B1^((x*0x85EBCA6B)&M)^((y*0xC2B2AE35)&M)^((z*0x27D4EB2F)&M))&M
    h^=h>>15;h=(h*0x2C1B3C6D)&M;h^=h>>12;h=(h*0x297A2D39)&M;h^=h>>15;return h
P=8;S=64
# gradient table per hash%12 per the switch in rt_fog.h
T={0:(1,1,0),1:(-1,1,0),2:(1,-1,0),3:(-1,-1,0),4:(1,0,1),5:(-1,0,1),6:(1,0,-1),7:(-1,0,-1),8:(0,1,1),9:(0,-1,1),10:(0,1,-1),11:(0,-1,-1)}
g=np.zeros((P,P,P,3))
for a in range(P):
  for b in range(P):
    for c in range(P):
      g[a,b,c]=T[hsh(a,b,c)%12]
def fade(t):return t*t*t*(t*(t*6-15)+10)
raw=np.zeros((S,S,S))
idx=np.arange(S)*P/S
for zi in range(S):
  z=idx[zi];fz=int(np.floor(z));rz=z-fz;iz=fz%P;jz=(iz+1)%P
  for yi in range(S):
    y=idx[yi];fy=int(np.floor(y));ry=y-fy;iy=fy%P;jy=(iy+1)%P
    x=idx;fx=np.floor(x).astype(int);rx=x-fx;ix=fx%P;jx=(ix+1)%P
    def gr(ax,ay,az,dx,dy,dz):
      gg=g[ax,ay,az];return gg[...,0]*dx+gg[...,1]*dy+gg[...,2]*dz
    u,v,w=fade(rx),fade(ry),fade(rz)
    L=lambda a,b,t:a+(b-a)*t
    x00=L(gr(ix,iy,iz,rx,ry,rz),gr(jx,iy,iz,rx-1,ry,rz),u);x10=L(gr(ix,jy,iz,rx,ry-1,rz),gr(jx,jy,iz,rx-1,ry-1,rz),u)
    x01=L(gr(ix,iy,jz,rx,ry,rz-1),gr(jx,iy,jz,rx-1,ry,rz-1),u);x11=L(gr(ix,jy,jz,rx,ry-1,rz-1),gr(jx,jy,jz,rx-1,ry-1,rz-1),u)
    raw[xi:=slice(None),yi,zi]=L(L(x00,x10,v),L(x01,x11,v),w)
n=raw-raw.mean();n/=np.abs(n).max()
# stored as R8_UNORM: (n+1)/2 rounded
q8=np.round((n+1)/2*255)/255;n8=2*q8-1
np.save("mist-v3-noise-rtfog.npy",n)
for name,arr in (("float",n),("r8",n8)):
  dx=(np.roll(arr,-1,0)-arr)*S/P;dy=(np.roll(arr,-1,1)-arr)*S/P;dz=(np.roll(arr,-1,2)-arr)*S/P
  comp=np.abs(np.stack([dx,dy,dz]))
  print(name,"axis |dn/dlattice| p99",np.quantile(comp,0.99),"max",comp.max())
  # norm at texel corners (forward differences)
  nrm=np.sqrt(dx**2+dy**2+dz**2)
  print(name,"norm p99",np.quantile(nrm,0.99),"max",nrm.max())
