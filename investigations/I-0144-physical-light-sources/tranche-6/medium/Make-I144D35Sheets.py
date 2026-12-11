# I-0144 12.1 step 3 (the final review's M2): the sheets of Run-I144Fog -Part d35. For each of 5a's seven views: the original (5a's
# i144-f5b-*-orig), D-0320's reference on today's build (i144-d35-*-sky: no-rt-fog-place, no-rt-fog-local) and D-0335 + D-0336's default
# (i144-d35-*-d36), hold 2 each; the whole frame's, the upper and the lower half's luma (Rec. 709 on the 8-bit values) of the three holds' mean in a table.
# 12.1, Farron's doorway: an optional third argument, the prefix of a later default's runs (Run-I144Fog -Part d35d), adds them as a fourth arm ('fix'),
# the sheets then named sheet-d35fix-*.jpg and the table d35fix-luma.json.
# Usage: python Make-I144D35Sheets.py <runs folder> <output folder> [<later prefix>]
import sys, json, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'scripts'))
from client_box import refuse_client_run, has_client, read_client
import numpy as np
from PIL import Image, ImageDraw, ImageFont
A=sys.argv[1].rstrip('/\\')+'/'; O=sys.argv[2].rstrip('/\\')+'/'
views=[('road',''),('road','-back'),('irithyll',''),('irithyll','-back'),('firelink',''),('cathedral',''),('farron','')]
titles={('road',''):'Route des Sacrifices',('road','-back'):'Route des Sacrifices, vue arrière',('irithyll',''):'Irithyll',('irithyll','-back'):'Irithyll, vue arrière',
        ('firelink',''):'Sanctuaire de Lige Feu',('cathedral',''):'Cathédrale du Profond',('farron',''):'Donjon de Farron'}
arms=[('orig','Original'),('sky','D-0320 (ciel ouvert, borne 1)'),('d36','Défaut D-0335 + D-0336 (M2, lumières locales)')]
fix=sys.argv[3] if len(sys.argv)>3 else ''
if fix: arms.append(('fix','Après : M2 pondéré par le brouillard vu'))
name='d35fix' if fix else 'd35'
font=lambda s:ImageFont.truetype('C:/Windows/Fonts/arial.ttf',s)
def folder(p,v,b): return A+(f'i144-f5b-{p}-orig{b}/' if v=='orig' else f'{fix}-{p}-d36{b}/' if v=='fix' else f'i144-d35-{p}-{v}{b}/')
def luma(a): return 0.2126*a[...,0]+0.7152*a[...,1]+0.0722*a[...,2]
def stats(p,v,b):
    run=folder(p,v,b).rstrip('/');c=read_client(run) if has_client(run) else None
    # D-0337: whole frames of the earlier 1920x1080 layout; a borderless run whose client fills the shot from its corner (0, 0, 1920 x 1080) has that layout too, any other refused
    if has_client(run) and not (c and all(c['client'][k]==n for k,n in (('x',0),('y',0),('width',1920),('height',1080))) and c['screen']['x']==0 and c['screen']['y']==0):
        refuse_client_run(run,'Make-I144D35Sheets.py')
    H=np.stack([np.asarray(Image.open(folder(p,v,b)+f'hold-{i}.png').convert('RGB'),dtype=np.float64) for i in (1,2,3)])
    assert H.shape[1:3]==(1080,1920),(p,v,b,H.shape)
    L=luma(H.mean(axis=0))
    return dict(whole=float(L.mean()),lower=float(L[540:].mean()),upper=float(L[:540].mean()))
table={}
for p,b in views:
    st={v:stats(p,v,b) for v,_ in arms}; table[p+b]=st
    img=Image.new('RGB',(1920,1080+70+(290 if fix else 0)),(20,20,20)); d=ImageDraw.Draw(img)
    d.text((20,12),titles[(p,b)],font=font(44),fill=(255,255,255))
    for i,(v,label) in enumerate(arms):
        im=Image.open(folder(p,v,b)+'hold-2.png').convert('RGB').resize((960,540),Image.LANCZOS)
        x,y=(i%2)*960,70+(i//2)*540; img.paste(im,(x,y))
        bb=d.textbbox((x+10,y+8),label,font=font(28)); d.rectangle((bb[0]-6,bb[1]-4,bb[2]+6,bb[3]+4),fill=(0,0,0)); d.text((x+10,y+8),label,font=font(28),fill=(255,255,255))
    x,y=(0,1150) if fix else (960,610)
    d.text((x+20,y+20),'Luma moyenne (3 prises)',font=font(30),fill=(255,255,255))
    d.text((x+20,y+70),f"{'':<10}{'image':>10}{'haut':>10}{'bas':>10}",font=font(26),fill=(200,200,200))
    for j,(v,label) in enumerate(arms):
        s=st[v]; d.text((x+20,y+110+j*40),f"{v:<10}{s['whole']:>10.1f}{s['upper']:>10.1f}{s['lower']:>10.1f}",font=font(26),fill=(255,255,255))
    img.save(O+f'sheet-{name}-{p}{b}.jpg',quality=92)
json.dump(table,open(O+f'{name}-luma.json','w'),indent=1)
for k,st in table.items(): print(k,' '.join(f"{v}={st[v]['whole']:.1f}/{st[v]['lower']:.1f}" for v,_ in arms))
