# I-0144 tranche 6's rest: 32000010's hold sheet, the original (I-0141 tranche 35's i141-t35sky-orig1), tranche 35's native
# (i141-t35sky-nat1), the default and rt-sun-masked of Run-I144Hold9's second series (i144-h9b), each under its 32-row title bar cut,
# at half size, labelled. Usage: Make-I144Hold9Sheet.py <hold> <out.png>
import sys,os
from PIL import Image,ImageDraw,ImageFont
A='C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
hold,out=int(sys.argv[1]),sys.argv[2]
tiles=[('i141-t35sky-orig1','the original (tranche 35)'),('i141-t35sky-nat1','native, tranche 35'),('i144-h9b-base','default (D-0316: every caster, no mask)'),('i144-h9b-sunmasked','rt-sun-masked (original casters + GB1.z mask)')]
font=ImageFont.truetype('C:/Windows/Fonts/arial.ttf',26)
sheet=Image.new('RGB',(1920,1048))
for i,(run,label) in enumerate(tiles):
    im=Image.open(os.path.join(A,run,'cutscene-hold-%d.png'%hold)).convert('RGB')
    im=im.crop((0,32,im.width,im.height)).resize((960,524))
    d=ImageDraw.Draw(im);d.rectangle((0,0,len(label)*14+16,36),fill=(0,0,0));d.text((8,4),label,font=font,fill=(255,255,255))
    sheet.paste(im,((i%2)*960,(i//2)*524))
sheet.save(out)
