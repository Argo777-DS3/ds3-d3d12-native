# I-0144 tranche 6's rest (the final review's M3): step 13 (the view toward the sun) of the five bridge arms, each the 960x540 region
# x 720-1680, y 32-572 of the frame (the sun's disc and the haze round it; the default's sun turned by D-0329, no disc in its view), labelled, stacked: crop-bridge-br4.png.
import os
from PIL import Image, ImageDraw
A='C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
arms=[('orig','the original'),('default','the default (sun turned 45, D-0329, disc out of view)'),('rt','RT, authored sun'),('rtnoshaft','RT, authored sun, no screen shafts'),('pt','PT, authored sun')]
tiles=[]
for k,label in arms:
    im=Image.open(os.path.join(A,'i144-br4-peak-bridge-%s'%k,'step-13.png')).convert('RGB').crop((720,32,1680,572))
    d=ImageDraw.Draw(im);d.rectangle((0,0,420,28),fill=(0,0,0));d.text((6,6),label,fill=(255,255,255))
    tiles.append(im)
out=Image.new('RGB',(960,540*len(tiles)))
for i,t in enumerate(tiles):out.paste(t,(0,540*i))
out.save('C:/Users/User/Desktop/DS3_evidences/I-0144/artifacts/tranche-6/crop-bridge-br4.png');print('ok')
