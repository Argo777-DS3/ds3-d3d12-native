import pickle,collections,re,statistics as S
rows,used,allk=pickle.load(open('rows.pkl','rb'))
out=[]
P=out.append
def fm(x,d=3):return '' if x is None else ('%.'+str(d)+'g')%x
def dist(vals):
    c=collections.Counter(round(x,3) for x in vals);return ', '.join('%g x%d'%(k,n) for k,n in sorted(c.items(),key=lambda t:-t[1])[:8])
for r in rows:
    r['posv']=int(round(r['v']*(r['c1share'] or 0))) if r['pos'] else 0
tot=len(rows)
P('# T6 census: GB1.y (translucency) and SSS materials of the unpacked copy\n')
P('Source: `materials.tsv` (%d materials, %d FLVERs read: chr chrbnd, parts partsbnd, map mapbnd). All figures OBSERVED from the files unless marked INFERRED.\n'%(tot,len(set((r['container_path'],r['flver']) for r in rows))))
P('Method (OBSERVED): FLVER materials read with SoulsFormats 1.0.1; MTD (shader .spx, g_SSSWidth/g_SSSStrength/g_SSSStrength_UseCAParam) read from `mtd/allmaterialbnd.mtdbnd.dcx` (512 MTDs, matched by path under `/mtd/`, else basename); GX05 = first float of the GX05 item, GX15 = 3 floats; colours read from the vertex-colour members of each vertex group\'s layout, `Index` 0 or 1 (Colors are bytes /255). Families whose G-buffer programme uses `FC_TranslucencyScale`: from fxc /dumpbin of all 676 `*Gbuf*.ppo` in I0063-cache (a programme counts as "writes o1.y nonzero" when its cbMatDynParam table does not mark FC_TranslucencyScale `[unused]`; `mul o1.y, r, l(0.1)` seen in the used ones; `_[A]` twins use `movc o1.xyzw`). `gbuf_o1y.tsv` has the per-programme result.\n')
P('Definitions: expected GB1.y = 0.1 * GX05 * COLOR1.y, with COLOR1 = vertex colour semantic index 1 (INFERRED mapping COLOR1 <- VertexColor index 1; in the data, nearly all map FLVERs have only index 1 present). A material counts as "GB1.y > 0" when its family writes it, GX05 exists and its COLOR1 G max > 0 (expected max > 0.0005). Materials with no GX05: expected value not computed (the native sets FC_TranslucencyScale only from GX05, INFERRED default 0 when absent). Per-material vertex counts are the first vertex group of each mesh.\n')
# a
P('## a. Families writing o1.y\n')
fam=collections.defaultdict(list)
for r in rows:
    if r['tr']=='used':fam[r['fam']].append(r)
usedfam=sorted(used)
P('Programme families with FC_TranslucencyScale used in the G-buffer programme (OBSERVED, %d keys incl. Cloth/Phantom/Bloody twins): '%len(used)+', '.join(usedfam)+'.\n')
P('Not writing it (OBSERVED, `[unused]`): all MultiBlend*, FourBlend, BloodBlend, RockBlend, Grass*, SkinIbl(+_Bloody), plain ColDifSpcBumpIbl(+EmiIbl, _Bloody, _Df), BlendIbl, Col/ColDif/Emi, SAT_Equip*, SSSLightmap, WaterBump*, Hair...: see gbuf_o1y.tsv. Note SkinSSSIbl_Bloody, FgFaceSSSIbl_Bloody, HairSSSIbl*, SSSIbl*, SSSEmiIblGlow*, ColDifSpcBumpTrIbl*, Slime, Veill_Curtain use it; SAT_Equip_SSS does not.\n')
P('Families met in the census (material count, with GX05, GX05 values, with COLOR1, COLOR1.G max over materials / share of materials with G max > 0.01, expected GB1.y max):\n')
P('| family | materials | GX05 present | GX05 values | COLOR1 present | COLOR1.G max: median / max | materials G>0.01 | expected GB1.y max (mean of mats>0 / max) | GB1.y>0 mats |')
P('|---|---|---|---|---|---|---|---|---|')
for k,l in sorted(fam.items(),key=lambda x:-len(x[1])):
    g=[r['g5'] for r in l if r['g5'] is not None]
    cm=[r['c1max'] for r in l if r['hasc1']]
    gp=[r for r in l if r['hasc1'] and r['c1max']>0.01]
    ex=[r['ex_max'] for r in l if r['ex_max']]
    P('| %s | %d | %d | %s | %d | %s / %s | %d | %s / %s | %d |'%(k,len(l),len(g),dist(g),len(cm),fm(S.median(cm)) if cm else '',fm(max(cm)) if cm else '',len(gp),fm(S.mean([e for e in ex if e>0.0005])) if [e for e in ex if e>0.0005] else '',fm(max(ex)) if ex else '',sum(r['pos'] for r in l)))
P('\nExpected GB1.y range overall (OBSERVED arithmetic): GX05 is 1.0 on almost every material; the maximum is 0.1 for GX05 = 1 and COLOR1.G = 1 (723 DOL map materials have a G max of 1.0), higher 0.15 / 0.25 / 0.5 on the TrIbl and SSSIbl materials with GX05 1.5 / 2.5 / 5 (see b and c). Materials with GX05 = 0 (118 SkinSSSIbl_Bloody) give 0.\n')
allpos=[r for r in rows if r['pos']]
vals=sorted(r['ex_max'] for r in allpos)
P('Materials with expected GB1.y max > 0: %d (chr %d, parts %d, map %d); max %s, median of the maxima %s. Mean GB1.y over those materials\' vertices where G>0.01 is not computed (only c1 mean over all vertices, in the tsv).\n'%(len(allpos),sum(r['kind']=='chr' for r in allpos),sum(r['kind']=='parts' for r in allpos),sum(r['kind']=='map' for r in allpos),fm(vals[-1]),fm(S.median(vals))))
other_used=[r for r in rows if r['tr']=='used' and not r['pos']]
P('Family writes it but expected 0: %d materials (no GX05: %d; COLOR1.G is 0 on every vertex: %d; GX05 = 0: %d).\n'%(len(other_used),sum(r['g5'] is None for r in other_used),sum(r['g5'] is not None and r['g5']>0 and r['hasc1'] and r['c1max']<=0.0005 for r in other_used),sum(r['g5']==0 for r in other_used)))
# b
P('## b. Materials with expected GB1.y > 0, grouped by name kind\n')
kw=[('leaves/foliage',r'leaf|leaves|grass|tree|vine|ivy|plant|branch|bush|moss|root|flower|weed|foliage|\u8449|\u8349|\u6728|\u82d4|\u82b1|\u6839|\u8537|\u67af'),
('candles/wax',r'candle|wax|taper|kyandoru|\u30ed\u30a6\u30bd\u30af|\u8721|\u8736|\u30ad\u30e3\u30f3\u30c9\u30eb|\u8721\u71ed|\u71ed'),
('banners/cloth',r'banner|flag|cloth|curtain|drape|tapestry|fabric|sheet|carpet|rug|cape|robe|\u5e03|\u65d7|\u30ab\u30fc\u30c6\u30f3|\u30de\u30f3\u30c8|\u5e55|\u7d68\u6bef|\u30b7\u30fc\u30c4|\u8863'),
('skin/body',r'skin|face|body|hair|head|eye|hand|arm|leg|flesh|corpse|\u9854|\u8089|\u9aea|\u9ad8|\u76ae|\u624b|\u8db3|\u982d|\u80f4')]
def kind(r):
    s=(r['mat_name']+' '+r['mtd']).lower()
    for n,p in kw:
        if re.search(p,s):return n
    if r['kind']!='map' and r['sss']:return 'skin/body'
    return 'other'
for r in allpos:r['k']=kind(r)
# area label
def label(r):
    if r['kind']=='map':return r['area'][:6]
    return re.sub(r'\.(chrbnd|partsbnd)\.dcx$','',r['container'])
P('Kind assigned from material/MTD names only (INFERRED; most map material names are numeric or generic, so "other" is large). Counts: material rows / estimated vertices with G>0.01 (verts x share).\n')
P('| kind | materials | est. vertices G>0.01 | max expected GB1.y | map areas / chars (most vertices) |')
P('|---|---|---|---|---|')
bykind=collections.defaultdict(list)
for r in allpos:bykind[r['k']].append(r)
for n in ['leaves/foliage','candles/wax','banners/cloth','skin/body','other']:
    l=bykind.get(n,[]);ac=collections.Counter()
    for r in l:ac[label(r)]+=r['posv']
    P('| %s | %d | %d | %s | %s |'%(n,len(l),sum(r['posv'] for r in l),fm(max([r['ex_max'] for r in l]) if l else None),', '.join('%s(%d)'%x for x in ac.most_common(8))))
P('\nTop 40 (name, family) groups of those materials by estimated G>0.01 vertices (materials in the group, vertices, GX05 range, COLOR1.G max, expected GB1.y max, where):\n')
P('| # | kind | material name | family | mats | verts G>0.01 | GX05 | c1 G max | exp. max | where |')
P('|---|---|---|---|---|---|---|---|---|---|')
agg=collections.defaultdict(list)
for r in allpos:agg[(r['mat_name'],r['fam'])].append(r)
top=sorted(agg.items(),key=lambda x:-sum(r['posv'] for r in x[1]))[:40]
for i,((n,f),l) in enumerate(top,1):
    ac=collections.Counter()
    for r in l:ac[label(r)]+=r['posv']
    g=sorted(set(r['g5'] for r in l))
    P('| %d | %s | %s | %s | %d | %d | %s | %s | %s | %s |'%(i,l[0]['k'],n.replace('|','/'),f.replace('GXFlver_ColDifSpcBump',"CDSB_"),len(l),sum(r['posv'] for r in l),'/'.join('%g'%x for x in g),fm(max(r['c1max'] for r in l)),fm(max(r['ex_max'] for r in l)),', '.join(a for a,_ in ac.most_common(5))))
for n in ['candles/wax','banners/cloth','leaves/foliage']:
    P('\nAll groups of kind %s by vertices (top 12):\n'%n)
    g2=collections.defaultdict(list)
    for r in bykind.get(n,[]):g2[(r['mat_name'],r['fam'])].append(r)
    for (nm,f),l in sorted(g2.items(),key=lambda x:-sum(r['posv'] for r in x[1]))[:12]:
        ac=collections.Counter()
        for r in l:ac[label(r)]+=r['posv']
        P('- %s [%s]: %d mats, %d verts G>0.01, GX05 %s, exp max %s, %s'%(nm,f.replace('GXFlver_',''),len(l),sum(r['posv'] for r in l),'/'.join('%g'%x for x in sorted(set(r['g5'] for r in l))),fm(max(r['ex_max'] for r in l)),', '.join(a for a,_ in ac.most_common(5))))
# non-DOL / TrIbl list
P('\nCharacter and parts materials with GB1.y > 0 (all %d, by container):\n'%sum(r['kind']!='map' for r in allpos))
cp=collections.defaultdict(list)
for r in allpos:
    if r['kind']!='map':cp[r['container']].append(r)
for c,l in sorted(cp.items()):
    P('- %s: '%c+'; '.join('%s [%s] GX05 %g c1G max %s exp %s'%(r['mat_name'],r['fam'].replace('GXFlver_',''),r['g5'],fm(r['c1max']),fm(r['ex_max'])) for r in l[:6]))
# c
P('\n## c. SSS materials (g_SSSWidth in the MTD and GX15 present = profile)\n')
sm=[r for r in rows if r['sss']]
sw=[r for r in rows if r['sss_width']!='' and r['gx15']=='']
P('Materials with g_SSSWidth and GX15: %d (chr %d, parts %d, map %d). With g_SSSWidth but no GX15 (no profile): %d. With GX15 but no g_SSSWidth: %d.\n'%(len(sm),sum(r['kind']=='chr' for r in sm),sum(r['kind']=='parts' for r in sm),sum(r['kind']=='map' for r in sm),len(sw),sum(r['gx15']!='' and r['sss_width']=='' for r in rows)))
P('Shader families of the SSS materials: '+', '.join('%s x%d'%x for x in collections.Counter(r['fam'] for r in sm).most_common())+'.\n')
P('g_SSSWidth values: '+dist([float(r['sss_width'].split(',')[0]) for r in sm])+'. UseCAParam values: '+', '.join('%s x%d'%x for x in collections.Counter(r['sss_use_ca'] for r in sm).most_common())+'. g_SSSStrength (MTD): '+', '.join('%s x%d'%x for x in collections.Counter(r['sss_strength'] for r in sm).most_common(6))+'. GX15 (strength): '+', '.join('%s x%d'%x for x in collections.Counter(r['gx15'] for r in sm).most_common(8))+'.\n')
P('SSS materials that also have expected GB1.y > 0: %d of %d (family writes o1.y: %d; GX05 = 0: %d).\n'%(sum(r['pos'] for r in sm),len(sm),sum(r['tr']=='used' for r in sm),sum(r['g5']==0 for r in sm)))
P('By container (characters cXXXX / parts), first 40 by vertices: width | GX15 | MTD strength | UseCA | family | GX05 | GB1.y>0\n')
bc=collections.defaultdict(list)
for r in sm:bc[r['container']].append(r)
for c,l in [t for t in sorted(bc.items(),key=lambda x:-sum(r['v'] for r in x[1])) if not t[0].startswith(('fc_','fg_'))][:16]:
    P('- %s (%d mats, %d verts): '%(c.replace('.dcx',''),len(l),sum(r['v'] for r in l))+'; '.join('%s %s|%s|%s|%s|%s|g5=%s|%s'%(r['mat_name'],r['sss_width'],r['gx15'],r['sss_strength'],r['sss_use_ca'],r['fam'].replace('GXFlver_',''),r['g5'] if r['g5'] is not None else '-', 'Y' if r['pos'] else 'n') for r in l[:3]))
pp=collections.Counter(); pw=collections.defaultdict(set)
for r in sm:
    if r['kind']=='parts':
        pp[re.match(r'[a-z]+_[a-z]?',r['container']).group(0)]+=1
P('\nParts SSS materials by container prefix (materials): '+', '.join('%s %d'%x for x in pp.most_common())+'. The fc_* face/head parts use SkinSSSIbl_Bloody (width 0.012, GX15 1,1,1, MTD strength 0.48,0.41,0.28), GX05 1.0 but COLOR1.G is ~0 (only %d of %d such materials have G>0.01, max 0.0627, so GB1.y <= 0.0063).'%(sum(1 for r in sm if r['fam']=='GXFlver_SkinSSSIbl_Bloody' and r['hasc1'] and r['c1max']>0.01),sum(1 for r in sm if r['fam']=='GXFlver_SkinSSSIbl_Bloody')))
fg=[r for r in sm if 'FgFace' in r['fam'] or re.match(r'fg_|fg',r['container'])]
P('\nFace parts (FgFace family or fg_* containers) among SSS materials: %d materials, in %d containers; widths %s; GX15 %s; GB1.y>0: %d.\n'%(len(fg),len(set(r['container'] for r in fg)),dist([float(r['sss_width'].split(',')[0]) for r in fg]) if fg else '',', '.join('%s x%d'%x for x in collections.Counter(r['gx15'] for r in fg).most_common(4)),sum(r['pos'] for r in fg)))
mp=[r for r in sm if r['kind']=='map']
P('Map SSS materials (%d): '%len(mp)+', '.join('%s %s %s'%(r['container'][:20],r['mat_name'],r['fam'].replace('GXFlver_','')) for r in mp[:8])+'\n')
# d
P('## d. Map areas: map-piece materials with expected GB1.y > 0\n')
P('Area = prefix mXX of the map folder; vertices = est. vertices with COLOR1.G > 0.01 (verts x share); top five map pieces (container = mXX_YY_00_00_NNNNNN, model name mNNNNNN) by that count; all numbers OBSERVED/derived.\n')
want=['m30','m31','m33','m37','m40','m45','m50','m51','m34','m35','m38','m39','m41']
mapr=[r for r in rows if r['kind']=='map']
for a in want+sorted(set(r['area'][:3] for r in mapr)-set(want)):
    l=[r for r in mapr if r['area'][:3]==a]
    if not l:continue
    pl=[r for r in l if r['pos']]
    P('- **%s**: %d map materials, %d with GB1.y > 0 (%d distinct map pieces), est. %d vertices; top pieces: '%(a,len(l),len(pl),len(set(r['container'] for r in pl)),sum(r['posv'] for r in pl))+(', '.join('%s (%d mats, %d verts, mat %s, exp max %s)'%(c[:12]+' m'+c.split('.')[0][13:],n,v,nm,fm(e)) for c,n,v,nm,e in [(c,len(x),sum(r['posv'] for r in x),max(x,key=lambda r:r['posv'])['mat_name'],max(r['ex_max'] for r in x)) for c,x in sorted(((c,[r for r in pl if r['container']==c]) for c in set(r['container'] for r in pl)),key=lambda t:-sum(r['posv'] for r in t[1]))[:5]])))
    subs=collections.Counter(r['area'] for r in pl)
    P('  - sub-areas: '+', '.join('%s %d'%x for x in sorted(subs.items())))
open('SUMMARY.md','w',encoding='utf-8',newline='\n').write('\n'.join(out)+'\n')
print(len('\n'.join(out).split()))
