"""I-0138 (2026-11-25): each collision's domain box (hknpCompressedMeshShapeData's mesh tree AABB, object + 0x20) from the
decompressed Havok 2014 packfiles of a map's .hkxbhd/.hkxbdt (recovered read-only by I-0066's Recover-GameDataByName.ps1, outside
the repository). Usage: python Get-HkxDomains.py <folder of .hkx>. The offset is read from the packfile layout, checked by the
boxes holding the player's journal positions of the same map."""
import struct,sys,glob,os
def sections(b):
    # Havok 2014 packfile: header 0x40, then 0x10 padding (contentsVersion etc. -> sectionOffset at 0x3C?)
    nsec=struct.unpack_from('<i',b,0x14)[0]
    off=b.index(b'__classnames__')
    out={}
    for i in range(nsec):
        s=off+i*0x40
        name=b[s:s+20].split(b'\0')[0].decode()
        vals=struct.unpack_from('<7i',b,s+0x14)
        out[name]=vals  # abs start, local, global, virtual, exports, imports, end (relative)
    return out
def objects(b,sec):
    cls=sec['__classnames__'];data=sec['__data__']
    cstart=cls[0];dstart=data[0]
    v0=dstart+data[3];v1=dstart+data[4]
    objs=[]
    for p in range(v0,v1-11,12):
        src,secidx,name=struct.unpack_from('<3i',b,p)
        if src<0:continue
        cname=b[cstart+name:].split(b'\0')[0].decode()
        objs.append((dstart+src,cname))
    return objs
for path in sorted(glob.glob(os.path.join(sys.argv[1],'*.hkx'))):
    b=open(path,'rb').read()
    try:
        sec=sections(b);objs=objects(b,sec)
    except Exception as e:
        print(os.path.basename(path),'ERR',e);continue
    for off,c in objs:
        if c=='hknpCompressedMeshShapeData':
            f=struct.unpack_from('<8f',b,off+0x20)
            print(os.path.basename(path),'domain min %.1f %.1f %.1f  max %.1f %.1f %.1f'%(f[0],f[1],f[2],f[4],f[5],f[6]))
