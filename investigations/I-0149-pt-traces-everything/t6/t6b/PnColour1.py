# I-0149 T6b (the third and fourth step reviews): the PN (tessellated) G-buffer forms' COLOR1 from the vertex to the pixel programme.
# For every PN vertex listing (a `_PN` in its name): the output written from the input COLOR1 by one plain `mov` with the identity
# swizzle, and its semantic. For every PN body with a hull and a domain listing: the hull's control-point phase copying that
# semantic by one plain identity `mov` into the register the domain reads, nothing else writing it; the domain's COLOR1 output built
# as w0·cp[i0] + w1·cp[i1] + w2·cp[i2] of that register, each cp a distinct control point with the identity swizzle, each weight a
# distinct component of vDomain replicated (the patch's barycentrics: linear over the triangle). Any other form prints FAIL.
# Arguments: the folder of the vertex listings, the folder of the hull and domain listings.
import os,re,sys
V,P=sys.argv[1],sys.argv[2]
def load(p):return open(p,encoding='latin1').read()
def sig(t,which):
    if '// '+which+' signature:' not in t:return []
    sec=t.split('// '+which+' signature:')[1].split('\n//\n//\n')[0];out=[]
    for l in sec.split('\n'):
        m=re.match(r'//\s+(\w+)\s+(\d+)\s+([xyzw ]+?)\s+(\d+)\s+\w+\s+\w+',l)
        if m:out.append((m.group(1),int(m.group(2)),int(m.group(4))))
    return out
def code(t):return [l.strip() for l in t.split('\n') if re.match(r'\s*[a-z]',l) and not l.strip().startswith(('dcl','vs_','hs_','ds_','ret'))]
def dest(l):
    m=re.match(r'(\w+)\s+([a-z]+\d+)\.',l);return (m.group(1),m.group(2)) if m else (None,None)
fails=0
def verdict(ok,text):
    global fails
    if not ok:fails+=1
    return ('ok   ' if ok else 'FAIL ')+text
# the vertex programmes
pnv={}
for f in sorted(x for x in os.listdir(V) if '_PN' in x and x.endswith('.vpo.asm')):
    t=load(os.path.join(V,f));lines=code(t)
    cin=[s for s in sig(t,'Input') if s[0]=='COLOR' and s[1]==1]
    if not cin:print('none '+f+': no COLOR1 input (no t: Veill_Curtain)');continue
    reads=[l for l in lines if re.search(r'\bv%d\.'%cin[0][2],l)]
    copy=[l for l in reads if re.fullmatch(r'mov o(\d+)\.xyzw, v%d\.xyzw'%cin[0][2],l)]
    ok=len(copy)==1
    reg=int(re.match(r'mov o(\d+)',copy[0]).group(1)) if ok else None
    if ok:ok=[dest(l)[1] for l in lines].count('o%d'%reg)==1   # nothing else writes that output
    sem=[s for s in sig(t,'Output') if s[2]==reg]
    pnv[f[:-len('.vpo.asm')]]=sem[0][:2] if ok and sem else None
    print(verdict(ok and bool(sem),f+': '+(' ; '.join(reads) or 'COLOR1 unread')+' -> '+str(sem[0][:2] if sem else None)))
# the hull and domain programmes
for d in sorted(f for f in os.listdir(P) if f.endswith('.dpo.asm') and 'gxflver' in f.lower()):
    base=d[:-len('.dpo.asm')];sem=pnv.get(base)
    if not sem:print(verdict(False,base+': no vertex copy above'));continue
    ht=load(os.path.join(P,base+'.hpo.asm'))
    hin=[s for s in sig(ht,'Input') if s[:2]==sem]
    phase=ht.split('hs_control_point_phase')[1].split('hs_fork_phase')[0].split('hs_join_phase')[0] if 'hs_control_point_phase' in ht else ''
    hl=code(phase);hmov=[l for l in hl if hin and re.fullmatch(r'mov o(\d+)\.xyzw, v\[[^\]]+\]\[%d\]\.xyzw'%hin[0][2],l)]
    ok=len(hmov)==1;hreg=int(re.match(r'mov o(\d+)',hmov[0]).group(1)) if ok else None
    if ok:ok=[dest(l)[1] for l in hl].count('o%d'%hreg)==1
    hout=[s for s in sig(ht,'Output') if s[2]==hreg]
    print(verdict(ok and bool(hout),base+' hull: '+(' ; '.join(hmov) or 'no plain copy')+' -> '+str(hout[0][:2] if hout else None)))
    if not (ok and hout):continue
    dt=load(os.path.join(P,d));dl=code(dt)
    dcp=[s for s in sig(dt,'Input') if s[:2]==hout[0][:2]]   # the control point the domain reads at the hull's semantic
    dc=[s for s in sig(dt,'Output') if s[0]=='COLOR' and s[1]==1]
    if not dcp or not dc:print(verdict(False,base+' domain: no COLOR1 output or control point')),None;continue
    k=dcp[0][2];out='o%d'%dc[0][2]
    writes=[n for n,l in enumerate(dl) if dest(l)[1]==out]
    terms=[];chain=[];ok=len(writes)==1
    n=writes[0] if ok else -1;acc=None
    while ok and n>=0:
        l=dl[n];chain.append(l)
        m=re.fullmatch(r'(mul|mad)\s+([a-z]+\d+)\.xyzw, (.+)',l)
        if not m:ok=False;break
        ops=[o.strip() for o in m.group(3).split(',')]
        cps=[o for o in ops if re.fullmatch(r'vicp\[\d\]\[%d\]\.xyzw'%k,o)]
        ws=[o for o in ops if re.fullmatch(r'vDomain\.([xyz])\1\1\1',o)]
        rest=[o for o in ops if o not in cps and o not in ws]
        if len(cps)!=1 or len(ws)!=1:ok=False;break
        terms.append((int(re.match(r'vicp\[(\d)\]',cps[0]).group(1)),ws[0][-1]))
        if m.group(1)=='mul':
            ok=not rest;break
        if len(rest)!=1 or not re.fullmatch(r'r\d+\.xyzw',rest[0]):ok=False;break
        acc=rest[0].split('.')[0]
        prev=[p for p in range(n) if dest(dl[p])[1]==acc]
        if not prev:ok=False;break
        between=[p for p in range(prev[-1]+1,n) if re.search(r'\b%s\.'%acc,dl[p])]
        if between:ok=False;break   # the accumulator touched between its write and its use
        n=prev[-1]
    ok=ok and len(terms)==3 and sorted(t[0] for t in terms)==[0,1,2] and sorted(t[1] for t in terms)==['x','y','z']
    print(verdict(ok,base+' domain: '+' ; '.join(reversed(chain))))
print('FAIL' if fails else 'ALL OK',fails)
