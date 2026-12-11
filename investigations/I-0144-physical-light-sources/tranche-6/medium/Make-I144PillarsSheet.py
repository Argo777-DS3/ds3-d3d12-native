# I-0144 12.1, the emissive sources (I-0145's one candidate): Run-I140Spells -Families pillars, Divine Pillars of Light cast three times at
# Firelink Shrine natively then in the original (<prefix>-pillars-nat, <prefix>-pillars-orig). The pillars stand about 2.5 to 6 s after
# the press, past the runner's last shot (3000 ms), so the film is read: casts.mp4 (the game window, 1296x758; its client 1280x720 at 8,31),
# each cast's press at the runner's « cast k ... video_ms=n » row (the runs' log). Per mode and cast, at 10 frames a second from 2.5 to
# 6.5 s after the press: the client's Rec. 709 luma (8-bit values), the share of pixels over 200 and from 90 to 200, and the character's
# back (x 590-690, y 330-540 of the client: the third-person camera keeps it there, checked on the sheet; a pillar falling on it is
# counted too). The pillars fall at random places, so the moments pair by the press, not by the pillars.
# A sheet: per cast the client at 3.2, 4.0 and 4.8 s after the press, the native left and the original right; pillars-luma.json.
# A run of the new layout (D-0337: borderless, the original unframed; scripts/client_box.py's has_client) is cropped by its film's
# client (scripts/Get-RunClient.ps1 -Film casts.mp4), refused when the two modes' clients differ in size or a client is smaller
# than its render (a cut window); the back's box then scaled from the 1280x720 client. The fifth argument names the family
# (pillars by default, pillars-graves at the Untended Graves) and the sheet's place; the files take the family's name.
# Usage: python -I Make-I144PillarsSheet.py <runs folder> <runs log> <output folder> <prefix> [family]
import sys, json, re, subprocess, io
import os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'scripts'))
from client_box import has_client
import numpy as np
from PIL import Image, ImageDraw, ImageFont
A=sys.argv[1].rstrip('/\\')+'/'; LOG=sys.argv[2]; O=sys.argv[3].rstrip('/\\')+'/'; P=sys.argv[4]
F=sys.argv[5] if len(sys.argv)>5 else 'pillars'
if F not in ('pillars','pillars-graves'): sys.exit(f'{F}: pillars or pillars-graves')
PLACE={'pillars':'Sanctuaire de Lige Feu','pillars-graves':'Tombes abandonnées'}[F]
modes=[('nat','Natif'),('orig','Original')]
REPO=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','..','..')
def client(v):
    run=f'{A}{P}-{F}-{v}'
    if not has_client(run): return dict(x=8,y=31,width=1280,height=720)   # the window layout before D-0337
    c=json.loads(subprocess.run(['pwsh','-NoProfile','-Command',f"& '{REPO}/scripts/Get-RunClient.ps1' -Run '{run}' -Film casts.mp4 | ConvertTo-Json -Compress"],
        capture_output=True,text=True,check=True,creationflags=subprocess.CREATE_NO_WINDOW).stdout)   # D-0199: hidden
    if c['width']<c['render_width'] or c['height']<c['render_height']: sys.exit(f'{run}: its client {c["width"]}x{c["height"]} is cut (render {c["render_width"]}x{c["render_height"]})')
    return c
box={v:client(v) for v,_ in modes}
if len({(c['width'],c['height']) for c in box.values()})!=1: sys.exit(f'the two modes\' clients differ: {box}')
sx,sy=box['nat']['width']/1280,box['nat']['height']/720   # the back's box scaled per axis (a client off 16:9 too)
back=(round(590*sx),round(330*sy),round(690*sx),round(540*sy))
font=lambda s:ImageFont.truetype('C:/Windows/Fonts/arial.ttf',s)
press={}; run=None
for line in open(LOG,encoding='utf-8',errors='replace'):
    m=re.match(r'[0-9]{2}:[0-9]{2}:[0-9]{2} (\S+) \(',line.strip())   # a run's start line: this family's run, or another's (its casts not ours)
    if m: run=m.group(1)[len(f'{P}-{F}-'):] if m.group(1) in (f'{P}-{F}-nat',f'{P}-{F}-orig') else None
    m=re.match(r'cast ([0-9]+) \S+ video_ms=([0-9]+)',line.strip())
    if m and run: press[(run,int(m.group(1)))]=int(m.group(2))/1000
assert len(press)==6,press
def frame(v,t):
    b=subprocess.run(['ffmpeg','-v','error','-ss',f'{t:.3f}','-i',f'{A}{P}-{F}-{v}/casts.mp4','-frames:v','1','-vf',f"crop={box[v]['width']}:{box[v]['height']}:{box[v]['x']}:{box[v]['y']}:exact=1",'-f','image2pipe','-vcodec','png','-'],capture_output=True,check=True,creationflags=subprocess.CREATE_NO_WINDOW).stdout
    return Image.open(io.BytesIO(b)).convert('RGB')
def Y(im): a=np.asarray(im,dtype=np.float64); return 0.2126*a[...,0]+0.7152*a[...,1]+0.0722*a[...,2]
out={}; tw=640; th=round(tw*box['nat']['height']/box['nat']['width']); picks=(3.2,4.0,4.8)   # L6: the client's aspect
img=Image.new('RGB',(2*tw,50+3*len(picks)*(th+6)),(20,20,20)); d=ImageDraw.Draw(img)
d.text((12,10),f'Divine Pillars of Light, {PLACE} : natif (gauche), original (droite), 3,2 / 4,0 / 4,8 s après chaque lancer',font=font(22),fill=(255,255,255))
for k in (1,2,3):
    for c,(v,label) in enumerate(modes):
        ys=[Y(frame(v,press[(v,k)]+2.5+i/10)) for i in range(41)]
        out[f'{v}-{k}']=dict(press_s=press[(v,k)],mean=float(np.mean([y.mean() for y in ys])),peak=float(max(y.mean() for y in ys)),
            over200=float(np.mean([(y>200).mean() for y in ys])),mid=float(np.mean([((y>90)&(y<=200)).mean() for y in ys])),
            back=[round(float(y[back[1]:back[3],back[0]:back[2]].mean()),1) for y in ys])
        for r,t in enumerate(picks):
            im=frame(v,press[(v,k)]+t); y0=50+((k-1)*len(picks)+r)*(th+6)
            img.paste(im.resize((tw,th),Image.LANCZOS),(c*tw,y0)); d.text((c*tw+8,y0+6),f'{label}, lancer {k}, {t:.1f} s',font=font(18),fill=(255,255,0))
img.save(O+f'sheet-{F}.jpg',quality=92)
json.dump(out,open(O+f'{F}-luma.json','w'),indent=1)
for key,s in out.items(): print(key,f"mean {s['mean']:.1f} peak {s['peak']:.0f} >200 {100*s['over200']:.1f}% 90-200 {100*s['mid']:.1f}% back max {max(s['back']):.0f} median {np.median(s['back']):.0f}")
