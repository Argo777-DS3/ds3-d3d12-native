import struct, zlib, json, re, sys
R="C:/Users/User/Tools/DS3-Decompilation/third-party/darkscript3-3.6.3/Resources/ds3-common.emedf.json"
txt=re.sub(r'^\s*//.*$','',open(R,encoding='utf-8-sig').read(),flags=re.M)
D=json.loads(txt)
INS={}
for c in D['main_classes']:
    for i in c['instrs']:
        INS[(c['index'],i['index'])]=(c['name'],i['name'],[a['type'] for a in i['args']],[a['name'] for a in i['args']])
def dcx(b):
    if b[:4]==b'DCX\0':
        off=struct.unpack('>I',b[0x14:0x18])[0]
        return zlib.decompress(b[off+0x4C-0x4C+ 0x4C:]) if False else zlib.decompress(b[0x4C:])
    return b
SZ={0:1,1:2,2:4,3:1,4:2,5:4,6:4,8:4}
FM={0:'B',1:'H',2:'I',3:'b',4:'h',5:'i',6:'f',8:'I'}
def parse(path):
    b=dcx(open(path,'rb').read())
    assert b[:4]==b'EVD\0',b[:8]
    ec,eo,ic,io=struct.unpack_from('<4q',b,0x10); ao=struct.unpack_from('<q',b,0x78)[0]
    evs=[]
    for e in range(ec):
        p=eo+e*0x30
        eid,n,ioff,pn,poff,rest=struct.unpack_from('<5qi',b,p)
        ins=[]
        for k in range(n):
            q=io+ioff+k*0x20
            bank,idx,alen,aoff=struct.unpack_from('<iiqq',b,q)
            raw=b[ao+aoff:ao+aoff+alen]
            ins.append((bank,idx,raw))
        evs.append((eid,rest,ins))
    return evs
def fmt(bank,idx,raw):
    k=(bank,idx)
    if k not in INS: return f"{bank}[{idx}] raw={raw.hex()}"
    cn,nm,ts,an=INS[k]
    vals=[];o=0
    for t in ts:
        s=SZ[t]
        if o%s: o+=s-o%s
        if o+s>len(raw): vals.append('?');continue
        vals.append(struct.unpack_from('<'+FM[t],raw,o)[0]);o+=s
    return f"{bank}[{idx}] {nm}("+', '.join(f"{n}={v}" for n,v in zip(an,vals))+")"
if __name__=='__main__':
    for eid,rest,ins in parse(sys.argv[1]):
        print(f"EVENT {eid} rest={rest}")
        for i,(a,b_,r) in enumerate(ins): print(f"  [{i}] {fmt(a,b_,r)}")
