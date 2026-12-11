# I-0144 tranche 6's rest: 32000010 in its storm state (the King revived, the ceremony played), one row a hold: the original (I-0141 tranche
# 23's i141-t23a-c32000010-orig, the same holds '... p15 p35 p55 p75 p86 p90 p95 p99' but its world not frozen in the hold), the native under
# D-0330 (i144-storm-a's base shot after variant 32768) and under D-0316's rule given back to the cutscene (its variant 32768 shot, the same
# frame), each under its 32-row title bar cut, a third of full size, labelled with its whole-capture luma (YAVG below the bar, as
# Compare-I141HoldVariants). Usage: Make-I144StormSheet.py <out.png> <hold> [<hold> ...]
import sys,os,re,subprocess,glob
from PIL import Image,ImageDraw,ImageFont
A='C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
out,holds=sys.argv[1],[int(h) for h in sys.argv[2:]]
ff=next(iter(glob.glob(os.path.expandvars(r'%LOCALAPPDATA%\Microsoft\WinGet\Packages\**\ffmpeg.exe'),recursive=True)),None) or sys.exit('no ffmpeg')
def luma(p):
    r=subprocess.run([ff,'-hide_banner','-c:v','mjpeg','-i',p,'-vf','crop=iw:ih-32:0:32,signalstats,metadata=print:key=lavfi.signalstats.YAVG','-f','null','-'],capture_output=True,creationflags=0x08000000)
    return float(re.search(r'YAVG=([0-9.]+)',r.stderr.decode(errors='replace')).group(1))
font=ImageFont.truetype('C:/Windows/Fonts/arial.ttf',20)
W,H=640,349
sheet=Image.new('RGB',(3*W,len(holds)*H))
for r,h in enumerate(holds):
    tiles=[(os.path.join(A,'i141-t23a-c32000010-orig','cutscene-hold-%d.png'%h),'hold %d, the original'%h),
           (os.path.join(A,'i144-storm-a','cutscene-hold-%d-v0-1.png'%h),'D-0330 (original casters)'),
           (os.path.join(A,'i144-storm-a','cutscene-hold-%d-v32768-0.png'%h),'D-0316 in the cutscene')]
    for c,(p,label) in enumerate(tiles):
        im=Image.open(p).convert('RGB');im=im.crop((0,32,im.width,im.height)).resize((W,H))
        text='%s, luma %.1f'%(label,luma(p))
        d=ImageDraw.Draw(im);d.rectangle((0,0,len(text)*10+12,28),fill=(0,0,0));d.text((6,3),text,font=font,fill=(255,255,255))
        sheet.paste(im,(c*W,r*H))
sheet.save(out)
