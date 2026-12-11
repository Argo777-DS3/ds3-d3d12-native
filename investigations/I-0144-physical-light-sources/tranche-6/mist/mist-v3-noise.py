import numpy as np
M=0xFFFFFFFF
def h(x,y,z):
    x=x.astype(np.uint64);y=y.astype(np.uint64);z=z.astype(np.uint64)
    v=(0x9E3779B1^((x*0x85EBCA6B)&M)^((y*0xC2B2AE35)&M)^((z*0x27D4EB2F)&M))&M
    v^=v>>15; v=(v*0x2C1B3C6D)&M; v^=v>>12; v=(v*0x297A2D39)&M; v^=v>>15; return v
G=np.array([[1,1,0],[-1,1,0],[1,-1,0],[-1,-1,0],[1,0,1],[-1,0,1],[1,0,-1],[-1,0,-1],[0,1,1],[0,-1,1],[0,1,-1],[0,-1,-1]],float)
S=64;P=8;step=P/S
i=np.arange(S)*step
X,Y,Z=np.meshgrid(i,i,i,indexing='ij')
fx,fy,fz=np.floor(X),np.floor(Y),np.floor(Z);rx,ry,rz=X-fx,Y-fy,Z-fz
ix,iy,iz=(fx%P).astype(int),(fy%P).astype(int),(fz%P).astype(int)
fade=lambda t:t*t*t*(t*(t*6-15)+10)
def grad(gx,gy,gz,dx,dy,dz):
    g=G[(h(gx,gy,gz)%12).astype(int)];return g[...,0]*dx+g[...,1]*dy+g[...,2]*dz
u,v,w=fade(rx),fade(ry),fade(rz)
lerp=lambda a,b,t:a+(b-a)*t
jx,jy,jz=(ix+1)%P,(iy+1)%P,(iz+1)%P
x00=lerp(grad(ix,iy,iz,rx,ry,rz),grad(jx,iy,iz,rx-1,ry,rz),u);x10=lerp(grad(ix,jy,iz,rx,ry-1,rz),grad(jx,jy,iz,rx-1,ry-1,rz),u)
x01=lerp(grad(ix,iy,jz,rx,ry,rz-1),grad(jx,iy,jz,rx-1,ry,rz-1),u);x11=lerp(grad(ix,jy,jz,rx,ry-1,rz-1),grad(jx,jy,jz,rx-1,ry-1,rz-1),u)
r=lerp(lerp(x00,x10,v),lerp(x01,x11,v),w);r-=r.mean();r/=np.abs(r).max()
np.save('noise.npy',r.astype(np.float32))
print('std',r.std(),'q',np.quantile(r,[.05,.1,.25,.5,.75,.9,.95]))
