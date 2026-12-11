# I-0144 12.1, the place in motion (Farron's final review's M4): Run-I144Fog -Part pansteps. Each run turns the camera 16 times by 250 mouse units and
# shoots 1 s and 2 s after each turn (sweep-<i>-<s>.png); fog_place smooths the place over 1 s, so a reference that follows the view shows as a change
# between the two shots that the original (no place) does not have. Per run and step: the client's Rec. 709 luma (8-bit values; the shots are the window's top-left 1920x1080, its 31-row title bar (white in the original, dark natively) and 8-column frame left out)
# and blue over red at each shot; per arm the steps' mean |luma(s2) - luma(s1)| and the largest, against the original's (its own motion: fire, embers).
# A sheet per place: the 16 views at s = 2 for the three arms (rows), and the luma of both shots per step (a chart under them); pan-luma.json.
# Usage: python -I Make-I144PanSheets.py <runs folder> <output folder> <prefix>
import sys, json
import os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'scripts'))
from client_box import refuse_client_run
import numpy as np
from PIL import Image, ImageDraw, ImageFont
A=sys.argv[1].rstrip('/\\')+'/'; O=sys.argv[2].rstrip('/\\')+'/'; P=sys.argv[3]
arms=[('orig','Original'),('d36','Défaut (M2 par canal)'),('lvl','Bras « niveau seul »')]
titles={'farron':'Donjon de Farron, un panoramique par pas (16 x 250, environ six pas par tour)','cathedral':'Cathédrale du Profond, un panoramique par pas (16 x 250, environ six pas par tour)'}
colours={'orig':(230,230,230),'d36':(90,170,255),'lvl':(255,170,60)}
font=lambda s:ImageFont.truetype('C:/Windows/Fonts/arial.ttf',s)
def read(path):
    a=np.asarray(Image.open(path).convert('RGB'),dtype=np.float64)[31:,8:]
    L=0.2126*a[...,0]+0.7152*a[...,1]+0.0722*a[...,2]
    return float(L.mean()),float(a[...,2].mean()/max(a[...,0].mean(),1e-9))
out={}
for place in titles:
    runs={v:f'{A}{P}-{place}-{v}-turn/' for v,_ in arms}
    for v in runs: refuse_client_run(runs[v], 'Make-I144PanSheets.py')
    data={v:[[read(f'{runs[v]}sweep-{i}-{s}.png') for s in (1,2)] for i in range(1,17)] for v,_ in arms}
    summ={}
    for v,_ in arms:
        d=[abs(x[1][0]-x[0][0]) for x in data[v]]; r=[abs(x[1][1]-x[0][1]) for x in data[v]]
        summ[v]=dict(mean_dluma=float(np.mean(d)),max_dluma=float(np.max(d)),max_step=int(np.argmax(d))+1,mean_dbr=float(np.mean(r)),
                     luma_s2=[round(x[1][0],2) for x in data[v]],luma_s1=[round(x[0][0],2) for x in data[v]],br_s2=[round(x[1][1],4) for x in data[v]])
    out[place]=summ
    tw,th=240,135
    img=Image.new('RGB',(8*tw,70+3*(2*th+40)+440),(20,20,20)); d=ImageDraw.Draw(img); d.text((20,14),titles[place],font=font(36),fill=(255,255,255))
    for k,(v,label) in enumerate(arms):
        y0=70+k*(2*th+40); d.text((10,y0+4),label,font=font(26),fill=colours[v])
        for i in range(16):
            im=Image.open(f'{runs[v]}sweep-{i+1}-2.png').convert('RGB').resize((tw,th),Image.LANCZOS); img.paste(im,((i%8)*tw,y0+36+(i//8)*th))
    # the chart: luma per step, s1 dotted (small marks) and s2 (line), each arm in its colour
    cy=70+3*(2*th+40)+20; ch=360; cx0,cx1=80,8*tw-40
    allv=[x for v,_ in arms for x in summ[v]['luma_s1']+summ[v]['luma_s2']]; lo,hi=min(allv)-2,max(allv)+2
    d.rectangle((cx0,cy,cx1,cy+ch),outline=(120,120,120))
    X=lambda i:cx0+(cx1-cx0)*(i+0.5)/16; Y=lambda l:cy+ch-(l-lo)/(hi-lo)*ch
    for g in np.linspace(lo,hi,5): d.text((10,Y(g)-12),f'{g:.0f}',font=font(20),fill=(160,160,160))
    for v,_ in arms:
        pts=[(X(i),Y(l)) for i,l in enumerate(summ[v]['luma_s2'])]; d.line(pts,fill=colours[v],width=3)
        for i,l in enumerate(summ[v]['luma_s1']): d.ellipse((X(i)-4,Y(l)-4,X(i)+4,Y(l)+4),outline=colours[v])
    d.text((cx0,cy+ch+10),'Luma par pas : trait = 2 s après le pas, rond = 1 s après ; écart moyen |2 s - 1 s| : '+
           '  '.join(f"{v} {summ[v]['mean_dluma']:.2f} (max {summ[v]['max_dluma']:.2f})" for v,_ in arms),font=font(22),fill=(255,255,255))
    img.save(O+f'sheet-pan-{place}.jpg',quality=92)
json.dump(out,open(O+'pan-luma.json','w'),indent=1)
for place,summ in out.items():
    for v,s in summ.items(): print(place,v,f"mean|d| {s['mean_dluma']:.2f} max {s['max_dluma']:.2f} at step {s['max_step']} mean|dbr| {s['mean_dbr']:.4f}")
