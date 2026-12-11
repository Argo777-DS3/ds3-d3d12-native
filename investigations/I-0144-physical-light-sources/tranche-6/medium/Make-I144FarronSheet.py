# I-0144 12.1, Farron's doorway (the d35 departure): the sheet of Run-I144Fog -Part farron. Six arms of 5a's Farron view, hold 2 each: the original (5a's
# i144-f5b-farron-orig), D-0320's reference (i144-d35-farron-sky), then on <before> (main's fog_place, the area mean) and <after> (the fog-weighted place) the default
# (d36: M2 and the local lights) and M2 alone (m2: no-rt-fog-local). The table: the whole frame's luma (Rec. 709 on the 8-bit values) of the three holds' mean, and the doorway's
# (the box DOOR, full-size pixels) luma and its mean green over red (the cyan: the original's doorway is grey). A second sheet: the doorway at full size, the six arms side by side.
# Usage: python Make-I144FarronSheet.py <runs folder> <output folder> <before prefix> <after prefix>
import sys, json
import os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'scripts'))
from client_box import refuse_client_run
import numpy as np
from PIL import Image, ImageDraw, ImageFont
A=sys.argv[1].rstrip('/\\')+'/'; O=sys.argv[2].rstrip('/\\')+'/'; before=sys.argv[3]; after=sys.argv[4]
DOOR=(14,200,236,640)   # x0, y0, x1, y1 of the left doorway in the 1920x1080 hold
arms=[('i144-f5b-farron-orig','Original'),('i144-d35-farron-sky','D-0320 (ciel ouvert, borne 1)'),
      (f'{before}-farron-d36','Avant : M2 + lumières locales (défaut de main)'),(f'{before}-farron-m2','Avant : M2 seul'),
      (f'{after}-farron-d36','Après : M2 pondéré + lumières locales'),(f'{after}-farron-m2','Après : M2 pondéré seul')]
font=lambda s:ImageFont.truetype('C:/Windows/Fonts/arial.ttf',s)
def luma(a): return 0.2126*a[...,0]+0.7152*a[...,1]+0.0722*a[...,2]
def holds(run):
    refuse_client_run(A+run,'Make-I144FarronSheet.py')
    H=np.stack([np.asarray(Image.open(A+run+f'/hold-{i}.png').convert('RGB'),dtype=np.float64) for i in (1,2,3)])
    assert H.shape[1:3]==(1080,1920),(run,H.shape); return H.mean(axis=0)
table={}
for run,_ in arms:
    M=holds(run); x0,y0,x1,y1=DOOR; D=M[y0:y1,x0:x1]
    table[run]=dict(whole=float(luma(M).mean()),door=float(luma(D).mean()),door_g_over_r=float(D[...,1].mean()/max(D[...,0].mean(),1e-6)),door_b_over_r=float(D[...,2].mean()/max(D[...,0].mean(),1e-6)))
img=Image.new('RGB',(1920,70+3*540+260),(20,20,20)); d=ImageDraw.Draw(img)
d.text((20,12),'Donjon de Farron, la porte de gauche',font=font(44),fill=(255,255,255))
for i,(run,label) in enumerate(arms):
    im=Image.open(A+run+'/hold-2.png').convert('RGB').resize((960,540),Image.LANCZOS)
    x,y=(i%2)*960,70+(i//2)*540; img.paste(im,(x,y))
    bb=d.textbbox((x+10,y+8),label,font=font(28)); d.rectangle((bb[0]-6,bb[1]-4,bb[2]+6,bb[3]+4),fill=(0,0,0)); d.text((x+10,y+8),label,font=font(28),fill=(255,255,255))
y=70+3*540+15
d.text((20,y),'Luma moyenne (3 prises) : image entière, porte ; teinte de la porte (vert/rouge, bleu/rouge)',font=font(28),fill=(255,255,255))
for j,(run,label) in enumerate(arms):
    s=table[run]; d.text((20+(j%2)*960,y+45+(j//2)*60),f"{label[:34]:<36} {s['whole']:6.1f} {s['door']:6.1f}   {s['door_g_over_r']:.2f} {s['door_b_over_r']:.2f}",font=font(24),fill=(255,255,255))
img.save(O+'sheet-farron-door.jpg',quality=92)
x0,y0,x1,y1=DOOR; w,h=x1-x0,y1-y0
crop=Image.new('RGB',(6*w+5*10,h+60),(20,20,20)); dc=ImageDraw.Draw(crop)
for i,(run,label) in enumerate(arms):
    crop.paste(Image.open(A+run+'/hold-2.png').convert('RGB').crop(DOOR),(i*(w+10),60))
    dc.text((i*(w+10)+4,8),label.split(' : ')[0] if ' : ' in label else label.split(' (')[0],font=font(22),fill=(255,255,255))
    if ' : ' in label: dc.text((i*(w+10)+4,32),label.split(' : ')[1][:22],font=font(18),fill=(200,200,200))
crop.save(O+'crop-farron-door.png')
json.dump(table,open(O+'farron-door-luma.json','w'),indent=1)
for run,_ in arms: s=table[run]; print(run,f"whole={s['whole']:.1f} door={s['door']:.1f} g/r={s['door_g_over_r']:.2f} b/r={s['door_b_over_r']:.2f}")
