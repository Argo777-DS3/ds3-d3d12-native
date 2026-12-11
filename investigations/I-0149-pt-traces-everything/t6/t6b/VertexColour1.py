# I-0149 T6b (the second step review's M2): how each G-buffer vertex programme of the translucency bodies writes COLOR1.y.
# Input: a folder of fxc /dumpbin listings (DumpVertex.ps1). Output: one line per form, the programmes of any form but a straight copy.
import os,re,sys,collections
D=sys.argv[1]
def sig(t,which):
    sec=t.split('// '+which+' signature:')[1].split('\n//\n//\n')[0] if ('// '+which+' signature:') in t else ''
    out=[]
    for l in sec.split('\n'):
        m=re.match(r'//\s+(\w+)\s+(\d+)\s+([xyzw ]+?)\s+(\d+)\s+\w+\s+\w+\s*([xyzw ]*)',l)
        if m:out.append((m.group(1),int(m.group(2)),int(m.group(4)),m.group(5).replace(' ','')))
    return out
res=collections.Counter();detail=collections.defaultdict(list)
for f in sorted(os.listdir(D)):
    t=open(os.path.join(D,f),encoding='latin1').read()
    ins=[s for s in sig(t,'Input') if s[0]=='COLOR' and s[1]==1]
    outs=[s for s in sig(t,'Output') if s[0]=='COLOR' and s[1]==1]
    if not outs:
        k='no COLOR1 out'+(' (COLOR1 in)' if ins else '');res[k]+=1;detail[k].append(f);continue
    oreg=outs[0][2]
    vin=ins[0][2] if ins else None; used=ins[0][3] if ins else ''
    writes=[l.strip() for l in t.split('\n') if re.match(r'\s*(?!dcl)\w+(_sat)?\s+o%d\.[xyzw]*y'%oreg,l)]
    form=[]
    for w in writes:
        m=re.match(r'mov\s+o%d\.([xyzw]+),\s*v(\d+)\.([xyzw]+)$'%oreg,w)
        if m and vin is not None and int(m.group(2))==vin:
            dm,sw=m.group(1),m.group(3)
            src=sw[dm.index('y')] if len(sw)==len(dm) else sw['xyzw'.index('y')] if len(sw)==4 else sw[-1]
            form.append('copy y<-COLOR1.'+src)
        else: form.append('OTHER: '+re.sub(r'r\d+','r',w))
    k=' | '.join(sorted(set(form)))+('' if 'y' in used else ' [COLOR1.y unread in VS]')
    res[k]+=1;detail[k].append(f)
for k,v in res.most_common():
    print(v,k)
    if k!='copy y<-COLOR1.y':   # the third step review: a mixed key listed too
        for f in detail[k][:40]:print('    ',f)
