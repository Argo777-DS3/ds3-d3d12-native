# I-0144 12.1, the level-only arm: the sheets of Run-I144Fog -Part level. For each of d35's seven views: the original (5a's i144-f5b-*-orig),
# D-0320 (i144-d35-*-sky, an earlier build: its arm untouched by fog_place), the default (<prefix>-*-d36) and the level-only arm (<prefix>-*-lvl, rt-fog-place-level),
# the last two from one build; hold 2 each on the sheet; per arm the whole frame's and the upper half's luma (Rec. 709 on the 8-bit values) and blue over red
# (the channels' means) of the three holds' mean, in the sheet's table and in level-luma.json.
# Usage: python -I Make-I144LevelSheets.py <runs folder> <output folder> <prefix>
import sys, json, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'scripts'))
from client_box import refuse_client_run
import numpy as np
from PIL import Image, ImageDraw, ImageFont
A=sys.argv[1].rstrip('/\\')+'/'; O=sys.argv[2].rstrip('/\\')+'/'; P=sys.argv[3]
views=[('road',''),('road','-back'),('irithyll',''),('irithyll','-back'),('firelink',''),('cathedral',''),('farron','')]
titles={('road',''):'Route des Sacrifices',('road','-back'):'Route des Sacrifices, vue arrière',('irithyll',''):'Irithyll',('irithyll','-back'):'Irithyll, vue arrière',
        ('firelink',''):'Sanctuaire de Lige Feu',('cathedral',''):'Cathédrale du Profond',('farron',''):'Donjon de Farron'}
arms=[('orig','Original'),('sky','D-0320 (ciel ouvert)'),('d36','Défaut (M2 par canal)'),('lvl','Bras « niveau seul »')]
font=lambda s:ImageFont.truetype('C:/Windows/Fonts/arial.ttf',s)
def folder(p,v,b): return A+(f'i144-f5b-{p}-orig{b}/' if v=='orig' else f'i144-d35-{p}-sky{b}/' if v=='sky' else f'{P}-{p}-{v}{b}/')
def stats(p,v,b):
    refuse_client_run(folder(p,v,b).rstrip('/'),'Make-I144LevelSheets.py')   # D-0337: the crop below is the earlier window's
    H=np.stack([np.asarray(Image.open(folder(p,v,b)+f'hold-{i}.png').convert('RGB'),dtype=np.float64) for i in (1,2,3)])
    assert H.shape[1:3]==(1080,1920),(p,v,b,H.shape)
    M=H.mean(axis=0)[31:,8:]; h=M.shape[0]//2   # the game's client: the window's 31-row title bar (white in the original, dark natively) and 8-column frame left out (the integrity review's H1)
    L=0.2126*M[...,0]+0.7152*M[...,1]+0.0722*M[...,2]; U=M[:h]
    return dict(whole=float(L.mean()),upper=float(L[:h].mean()),lower=float(L[h:].mean()),
                br_whole=float(M[...,2].mean()/max(M[...,0].mean(),1e-9)),br_upper=float(U[...,2].mean()/max(U[...,0].mean(),1e-9)))
table={}
for p,b in views:
    st={v:stats(p,v,b) for v,_ in arms}; table[p+b]=st
    img=Image.new('RGB',(1920,1080+70+260),(20,20,20)); d=ImageDraw.Draw(img)
    d.text((20,12),titles[(p,b)],font=font(44),fill=(255,255,255))
    for i,(v,label) in enumerate(arms):
        im=Image.open(folder(p,v,b)+'hold-2.png').convert('RGB').resize((960,540),Image.LANCZOS)
        x,y=(i%2)*960,70+(i//2)*540; img.paste(im,(x,y))
        bb=d.textbbox((x+10,y+8),label,font=font(28)); d.rectangle((bb[0]-6,bb[1]-4,bb[2]+6,bb[3]+4),fill=(0,0,0)); d.text((x+10,y+8),label,font=font(28),fill=(255,255,255))
    x,y=0,1150
    d.text((x+20,y+10),'Moyenne des 3 prises : luma (image, haut) ; bleu / rouge (image, haut)',font=font(28),fill=(255,255,255))
    for j,(v,label) in enumerate(arms):
        s=st[v]; yy=y+55+j*48; d.text((x+20,yy),label,font=font(28),fill=(255,255,255))
        for k,(val,fmt) in enumerate(((s['whole'],'.1f'),(s['upper'],'.1f'),(s['br_whole'],'.3f'),(s['br_upper'],'.3f'))): d.text((x+520+k*150,yy),format(val,fmt),font=font(28),fill=(255,255,255))
    img.save(O+f'sheet-level-{p}{b}.jpg',quality=92)
json.dump(table,open(O+'level-luma.json','w'),indent=1)
for k,st in table.items(): print(k,' '.join(f"{v}:{s['whole']:.1f}/{s['upper']:.1f}/{s['br_whole']:.3f}/{s['br_upper']:.3f}" for v,s in st.items()))
