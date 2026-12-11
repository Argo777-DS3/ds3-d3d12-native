# Ported mechanically from bcdec.h (iOrange/bcdec, MIT/public domain) bcdec_bc6h_half, unsigned path.
PART=[[128, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 129], [128, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 129], [128, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 0, 1, 1, 129], [128, 0, 0, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 1, 1, 129], [128, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 1, 129], [128, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 129], [128, 0, 0, 1, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 129], [128, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 1, 1, 129], [128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 129], [128, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 129], [128, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 129], [128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 129], [128, 0, 0, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 129], [128, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 129], [128, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 129], [128, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 129], [128, 0, 0, 0, 1, 0, 0, 0, 1, 1, 1, 0, 1, 1, 1, 129], [128, 1, 129, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0], [128, 0, 0, 0, 0, 0, 0, 0, 129, 0, 0, 0, 1, 1, 1, 0], [128, 1, 129, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0], [128, 0, 129, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0], [128, 0, 0, 0, 1, 0, 0, 0, 129, 1, 0, 0, 1, 1, 1, 0], [128, 0, 0, 0, 0, 0, 0, 0, 129, 0, 0, 0, 1, 1, 0, 0], [128, 1, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 129], [128, 0, 129, 1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0], [128, 0, 0, 0, 1, 0, 0, 0, 129, 0, 0, 0, 1, 1, 0, 0], [128, 1, 129, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 0], [128, 0, 129, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 1, 0, 0], [128, 0, 0, 1, 0, 1, 1, 1, 129, 1, 1, 0, 1, 0, 0, 0], [128, 0, 0, 0, 1, 1, 1, 1, 129, 1, 1, 1, 0, 0, 0, 0], [128, 1, 129, 1, 0, 0, 0, 1, 1, 0, 0, 0, 1, 1, 1, 0], [128, 0, 129, 1, 1, 0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 0]]
ABITS=[[10,7,11,11,11,9,8,8,8,6,10,11,12,16],[5,6,5,4,4,5,6,5,5,6,10,9,8,4],[5,6,4,5,4,5,5,6,5,6,10,9,8,4],[5,6,4,4,5,5,5,5,6,6,10,9,8,4]]
W3=[0,9,18,27,37,46,55,64]
W4=[0,4,9,13,17,21,26,30,34,38,43,47,51,55,60,64]

def decode_block(blk):
    st=[int.from_bytes(blk,'little')]
    def rb(n):
        v=st[0]&((1<<n)-1); st[0]>>=n; return v
    def rbr(n):
        v=rb(n); r=0
        for _ in range(n):
            r=(r<<1)|(v&1); v>>=1
        return r
    r=[0]*4;g=[0]*4;b=[0]*4
    mode=rb(2)
    if mode>1: mode|=rb(3)<<2
    partition=0

    if mode == 0b00:
        g[2] |= rb(1) << 4
        b[2] |= rb(1) << 4
        b[3] |= rb(1) << 4
        r[0] |= rb(10)
        g[0] |= rb(10)
        b[0] |= rb(10)
        r[1] |= rb(5)
        g[3] |= rb(1) << 4
        g[2] |= rb(4)
        g[1] |= rb(5)
        b[3] |= rb(1)
        g[3] |= rb(4)
        b[1] |= rb(5)
        b[3] |= rb(1) << 1
        b[2] |= rb(4)
        r[2] |= rb(5)
        b[3] |= rb(1) << 2
        r[3] |= rb(5)
        b[3] |= rb(1) << 3
        partition = rb(5)
        mode = 0
    elif mode == 0b01:
        g[2] |= rb(1) << 5
        g[3] |= rb(1) << 4
        g[3] |= rb(1) << 5
        r[0] |= rb(7)
        b[3] |= rb(1)
        b[3] |= rb(1) << 1
        b[2] |= rb(1) << 4
        g[0] |= rb(7)
        b[2] |= rb(1) << 5
        b[3] |= rb(1) << 2
        g[2] |= rb(1) << 4
        b[0] |= rb(7)
        b[3] |= rb(1) << 3
        b[3] |= rb(1) << 5
        b[3] |= rb(1) << 4
        r[1] |= rb(6)
        g[2] |= rb(4)
        g[1] |= rb(6)
        g[3] |= rb(4)
        b[1] |= rb(6)
        b[2] |= rb(4)
        r[2] |= rb(6)
        r[3] |= rb(6)
        partition = rb(5)
        mode = 1
    elif mode == 0b00010:
        r[0] |= rb(10)
        g[0] |= rb(10)
        b[0] |= rb(10)
        r[1] |= rb(5)
        r[0] |= rb(1) << 10
        g[2] |= rb(4)
        g[1] |= rb(4)
        g[0] |= rb(1) << 10
        b[3] |= rb(1)
        g[3] |= rb(4)
        b[1] |= rb(4)
        b[0] |= rb(1) << 10
        b[3] |= rb(1) << 1
        b[2] |= rb(4)
        r[2] |= rb(5)
        b[3] |= rb(1) << 2
        r[3] |= rb(5)
        b[3] |= rb(1) << 3
        partition = rb(5)
        mode = 2
    elif mode == 0b00110:
        r[0] |= rb(10)
        g[0] |= rb(10)
        b[0] |= rb(10)
        r[1] |= rb(4)
        r[0] |= rb(1) << 10
        g[3] |= rb(1) << 4
        g[2] |= rb(4)
        g[1] |= rb(5)
        g[0] |= rb(1) << 10
        g[3] |= rb(4)
        b[1] |= rb(4)
        b[0] |= rb(1) << 10
        b[3] |= rb(1) << 1
        b[2] |= rb(4)
        r[2] |= rb(4)
        b[3] |= rb(1)
        b[3] |= rb(1) << 2
        r[3] |= rb(4)
        g[2] |= rb(1) << 4
        b[3] |= rb(1) << 3
        partition = rb(5)
        mode = 3
    elif mode == 0b01010:
        r[0] |= rb(10)
        g[0] |= rb(10)
        b[0] |= rb(10)
        r[1] |= rb(4)
        r[0] |= rb(1) << 10
        b[2] |= rb(1) << 4
        g[2] |= rb(4)
        g[1] |= rb(4)
        g[0] |= rb(1) << 10
        b[3] |= rb(1)
        g[3] |= rb(4)
        b[1] |= rb(5)
        b[0] |= rb(1) << 10
        b[2] |= rb(4)
        r[2] |= rb(4)
        b[3] |= rb(1) << 1
        b[3] |= rb(1) << 2
        r[3] |= rb(4)
        b[3] |= rb(1) << 4
        b[3] |= rb(1) << 3
        partition = rb(5)
        mode = 4
    elif mode == 0b01110:
        r[0] |= rb(9)
        b[2] |= rb(1) << 4
        g[0] |= rb(9)
        g[2] |= rb(1) << 4
        b[0] |= rb(9)
        b[3] |= rb(1) << 4
        r[1] |= rb(5)
        g[3] |= rb(1) << 4
        g[2] |= rb(4)
        g[1] |= rb(5)
        b[3] |= rb(1)
        g[3] |= rb(4)
        b[1] |= rb(5)
        b[3] |= rb(1) << 1
        b[2] |= rb(4)
        r[2] |= rb(5)
        b[3] |= rb(1) << 2
        r[3] |= rb(5)
        b[3] |= rb(1) << 3
        partition = rb(5)
        mode = 5
    elif mode == 0b10010:
        r[0] |= rb(8)
        g[3] |= rb(1) << 4
        b[2] |= rb(1) << 4
        g[0] |= rb(8)
        b[3] |= rb(1) << 2
        g[2] |= rb(1) << 4
        b[0] |= rb(8)
        b[3] |= rb(1) << 3
        b[3] |= rb(1) << 4
        r[1] |= rb(6)
        g[2] |= rb(4)
        g[1] |= rb(5)
        b[3] |= rb(1)
        g[3] |= rb(4)
        b[1] |= rb(5)
        b[3] |= rb(1) << 1
        b[2] |= rb(4)
        r[2] |= rb(6)
        r[3] |= rb(6)
        partition = rb(5)
        mode = 6
    elif mode == 0b10110:
        r[0] |= rb(8)
        b[3] |= rb(1)
        b[2] |= rb(1) << 4
        g[0] |= rb(8)
        g[2] |= rb(1) << 5
        g[2] |= rb(1) << 4
        b[0] |= rb(8)
        g[3] |= rb(1) << 5
        b[3] |= rb(1) << 4
        r[1] |= rb(5)
        g[3] |= rb(1) << 4
        g[2] |= rb(4)
        g[1] |= rb(6)
        g[3] |= rb(4)
        b[1] |= rb(5)
        b[3] |= rb(1) << 1
        b[2] |= rb(4)
        r[2] |= rb(5)
        b[3] |= rb(1) << 2
        r[3] |= rb(5)
        b[3] |= rb(1) << 3
        partition = rb(5)
        mode = 7
    elif mode == 0b11010:
        r[0] |= rb(8)
        b[3] |= rb(1) << 1
        b[2] |= rb(1) << 4
        g[0] |= rb(8)
        b[2] |= rb(1) << 5
        g[2] |= rb(1) << 4
        b[0] |= rb(8)
        b[3] |= rb(1) << 5
        b[3] |= rb(1) << 4
        r[1] |= rb(5)
        g[3] |= rb(1) << 4
        g[2] |= rb(4)
        g[1] |= rb(5)
        b[3] |= rb(1)
        g[3] |= rb(4)
        b[1] |= rb(6)
        b[2] |= rb(4)
        r[2] |= rb(5)
        b[3] |= rb(1) << 2
        r[3] |= rb(5)
        b[3] |= rb(1) << 3
        partition = rb(5)
        mode = 8
    elif mode == 0b11110:
        r[0] |= rb(6)
        g[3] |= rb(1) << 4
        b[3] |= rb(1)
        b[3] |= rb(1) << 1
        b[2] |= rb(1) << 4
        g[0] |= rb(6)
        g[2] |= rb(1) << 5
        b[2] |= rb(1) << 5
        b[3] |= rb(1) << 2
        g[2] |= rb(1) << 4
        b[0] |= rb(6)
        g[3] |= rb(1) << 5
        b[3] |= rb(1) << 3
        b[3] |= rb(1) << 5
        b[3] |= rb(1) << 4
        r[1] |= rb(6)
        g[2] |= rb(4)
        g[1] |= rb(6)
        g[3] |= rb(4)
        b[1] |= rb(6)
        b[2] |= rb(4)
        r[2] |= rb(6)
        r[3] |= rb(6)
        partition = rb(5)
        mode = 9
    elif mode == 0b00011:
        r[0] |= rb(10)
        g[0] |= rb(10)
        b[0] |= rb(10)
        r[1] |= rb(10)
        g[1] |= rb(10)
        b[1] |= rb(10)
        mode = 10
    elif mode == 0b00111:
        r[0] |= rb(10)
        g[0] |= rb(10)
        b[0] |= rb(10)
        r[1] |= rb(9)
        r[0] |= rb(1) << 10
        g[1] |= rb(9)
        g[0] |= rb(1) << 10
        b[1] |= rb(9)
        b[0] |= rb(1) << 10
        mode = 11
    elif mode == 0b01011:
        r[0] |= rb(10)
        g[0] |= rb(10)
        b[0] |= rb(10)
        r[1] |= rb(8)
        r[0] |= rbr(2) << 10
        g[1] |= rb(8)
        g[0] |= rbr(2) << 10
        b[1] |= rb(8)
        b[0] |= rbr(2) << 10
        mode = 12
    elif mode == 0b01111:
        r[0] |= rb(10)
        g[0] |= rb(10)
        b[0] |= rb(10)
        r[1] |= rb(4)
        r[0] |= rbr(6) << 10
        g[1] |= rb(4)
        g[0] |= rbr(6) << 10
        b[1] |= rb(4)
        b[0] |= rbr(6) << 10
        mode = 13
    else:
        return [[0,0,0]]*16
    return finish(r,g,b,mode,partition,st[0])


def sext(v,bits): 
    return v-(1<<bits) if v&(1<<(bits-1)) else v
def unq(val,bits):
    if bits>=15: return val
    if val==0: return 0
    if val==(1<<bits)-1: return 0xFFFF
    return ((val<<16)+0x8000)>>bits
import numpy as _np
def finish(r,g,b,mode,partition,bits):
    nump=0 if mode>=10 else 1
    a0=ABITS[0][mode]
    # unsigned: no sign-extension of base; deltas are sign extended (mode!=9,10 when unsigned? C: only if (mode!=9&&mode!=10)||isSigned)
    if mode not in (9,10):
        for i in range(1,(nump+1)*2):
            r[i]=sext(r[i],ABITS[1][mode]);g[i]=sext(g[i],ABITS[2][mode]);b[i]=sext(b[i],ABITS[3][mode])
        for i in range(1,(nump+1)*2):
            m=(1<<a0)-1
            r[i]=(r[i]+r[0])&m;g[i]=(g[i]+g[0])&m;b[i]=(b[i]+b[0])&m
    for i in range((nump+1)*2):
        r[i]=unq(r[i],a0);g[i]=unq(g[i],a0);b[i]=unq(b[i],a0)
    out=[]
    w=W4 if mode>=10 else W3
    for i in range(4):
        for j in range(4):
            ps=(128 if (i|j)==0 else 0) if mode>=10 else PART[partition][i*4+j]
            ib=4 if mode>=10 else 3
            if ps&0x80: ib-=1
            ps&=1
            idx=bits&((1<<ib)-1); bits>>=ib
            e=ps*2
            px=[]
            for c in (r,g,b):
                v=(c[e]*(64-w[idx])+c[e+1]*w[idx]+32)>>6
                px.append((v*31)>>6)
            out.append(px)
    return out

def decode_bc6h_uf16(data,w,h):
    # returns float32 array (h,w,3) for one mip
    bw=max(1,(w+3)//4); bh=max(1,(h+3)//4)
    img=_np.zeros((bh*4,bw*4,3),_np.uint16)
    for by in range(bh):
        for bx in range(bw):
            o=(by*bw+bx)*16
            px=decode_block(data[o:o+16])
            a=_np.array(px,_np.uint16).reshape(4,4,3)
            img[by*4:by*4+4,bx*4:bx*4+4]=a
    return img[:h,:w].view(_np.float16).astype(_np.float32)
