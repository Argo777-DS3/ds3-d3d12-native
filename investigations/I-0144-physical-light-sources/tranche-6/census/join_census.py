# I-0144 emissive census: join material TSVs (Scan-MapMaterials.ps1) with MSB placement TSVs (Dump-MsbPlacements.ps1, one <map>.tsv per map).
# usage: join_census.py <materials.tsv[,more.tsv]> <placements_dir> <regex over material name|mtd|textures> <out.tsv> (the regex is matched ignoring case)
# World bbox = 8 corners of the FLVER header bbox, scaled, rotated (Y, then X, then Z; the order is INFERRED, only Y is non-zero for nearly all pieces), translated.
# Nearest bonfire: same map's Bonfire rows (objects o0001xx), distance in the MSB frame (3D, metres).
import sys,csv,re,math,os
mats,pdir,rx,out=sys.argv[1:5]
rx=re.compile(rx,re.I)
rows=[]
for f in mats.split(','): rows+=list(csv.DictReader(open(f,encoding='utf-8'),delimiter='\t'))
hits={}; bb={}
for r in rows:
    k=(r['map'],r['bnd']); bb[k]=(r['bbmin'],r['bbmax'])
    if rx.search(r['material']+' '+r['mtd']+' '+r['textures']): hits.setdefault(k,[]).append(r)
def rot(v,rx_,ry,rz):
    x,y,z=v
    a=math.radians(ry);x,z=x*math.cos(a)+z*math.sin(a),-x*math.sin(a)+z*math.cos(a)
    a=math.radians(rx_);y,z=y*math.cos(a)-z*math.sin(a),y*math.sin(a)+z*math.cos(a)
    a=math.radians(rz);x,y=x*math.cos(a)-y*math.sin(a),x*math.sin(a)+y*math.cos(a)
    return x,y,z
cache={}
def plc(m):
    if m not in cache:
        p=os.path.join(pdir,m+'.tsv'); cache[m]=list(csv.DictReader(open(p,encoding='utf-8'),delimiter='\t')) if os.path.exists(p) else None
    return cache[m]
w=csv.writer(open(out,'w',encoding='utf-8',newline=''),delimiter='\t',lineterminator='\n')
w.writerow(['map','piece','part','origin_xyz','roty','scale','world_bbox_min','world_bbox_max','centre','matched_materials','nearest_bonfire_to_origin','dist_origin_m','nearest_bonfire_to_centre','dist_centre_m'])
unplaced=[]
f1=lambda t:','.join('%.1f'%c for c in t)
for (m,b),ms in sorted(hits.items()):
    pl=plc(m)
    mats_s='|'.join(sorted({r['material']+' ['+r['mtd'].split(chr(92))[-1]+']' for r in ms}))
    if pl is None: unplaced.append((m,b,'no MSB placements')); continue
    bon=[p for p in pl if p['kind']=='Bonfire']
    mn,mx=[tuple(map(float,s.split(','))) for s in bb[(m,b)]]
    parts=[p for p in pl if p['kind']=='MapPiece' and p['model']=='m'+b]
    if not parts: unplaced.append((m,b,'no MapPiece part with this model')); w.writerow([m,b,'(none)','','','','','','',mats_s,'','','','']); continue
    for p in parts:
        pos=tuple(float(p[k]) for k in 'xyz'); rr=tuple(float(p[k]) for k in ('rx','ry','rz')); sc=tuple(float(p[k]) for k in ('sx','sy','sz'))
        cs=[]
        for cx in (mn[0],mx[0]):
            for cy in (mn[1],mx[1]):
                for cz in (mn[2],mx[2]):
                    v=rot((cx*sc[0],cy*sc[1],cz*sc[2]),*rr); cs.append((pos[0]+v[0],pos[1]+v[1],pos[2]+v[2]))
        lo=[min(c[i] for c in cs) for i in range(3)]; hi=[max(c[i] for c in cs) for i in range(3)]; ce=[(lo[i]+hi[i])/2 for i in range(3)]
        def near(pt):
            if not bon: return '(no bonfire object in this MSB)',''
            q=min(bon,key=lambda q:math.dist(pt,(float(q['x']),float(q['y']),float(q['z']))))
            return q['name']+'#'+q['entity'],'%.1f'%math.dist(pt,(float(q['x']),float(q['y']),float(q['z'])))
        n1,d1=near(pos); n2,d2=near(ce)
        w.writerow([m,b,p['name'],f1(pos),p['ry'],p['sx'],f1(lo),f1(hi),f1(ce),mats_s,n1,d1,n2,d2])
if unplaced: print('unplaced:',unplaced[:20],len(unplaced))
