import sys, os, numpy as np
from PIL import Image, ImageDraw, ImageFont
# usage: LABELS=a,b,c,d mistsheet2.py <out.jpg> <still,...> place=orig,default,normal,strong ...
A=r'C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
out=sys.argv[1]; stills=sys.argv[2].split(','); rows=[a.split('=',1) for a in sys.argv[3:]]
labels=os.environ.get('LABELS','Original,Defaut actuel,Brume normale,Brume forte').split(',')
tw,th,pad=640,360,24
f=ImageFont.truetype('C:/Windows/Fonts/arial.ttf',16)
n=len(rows)*len(stills)
cols=max(len(runs.split(',')) for _,runs in rows)   # the widest row's runs (4 before 2026-12-06's three-run sheets)
sheet=Image.new('RGB',(tw*cols,(th+pad)*n),'black'); d=ImageDraw.Draw(sheet); r=0
for place,runs in rows:
    runs=runs.split(',')
    for st in stills:
        for j,run in enumerate(runs):
            p=os.path.join(A,run,st); im=Image.open(p).convert('RGB')
            a=np.asarray(im,dtype=np.float64); l=(0.2126*a[...,0]+0.7152*a[...,1]+0.0722*a[...,2]).mean()
            sheet.paste(im.resize((tw,th)),(j*tw,r*(th+pad)+pad))
            d.text((j*tw+6,r*(th+pad)+3),f'{place} {st[:-4]} - {labels[j]} - luma {l:.1f}',fill='yellow',font=f)
            print(place,st,labels[j],run,f'{l:.1f}')
        r+=1
sheet.save(out,quality=88)
