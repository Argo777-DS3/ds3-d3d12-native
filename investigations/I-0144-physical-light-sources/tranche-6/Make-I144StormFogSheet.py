# I-0144 tranche 6's rest, hold 4's veil: 32000010 in its storm state, one row a hold: the original (I-0141 tranche 23's
# i141-t23a-c32000010-orig, its world not frozen in the hold), the native by default (i144-storm-a's base shot after variant 32768, the
# traced fog of D-0320), the native with no-rt-fog (i144-storm-nf's same shot, DS3's composite fog back) and the native with no-ffx-draw
# (i144-storm-nx's same shot, the traced fog on, the effects not drawn), each under its 32-row title
# bar cut, a third of full size, labelled with its whole-capture luma (YAVG below the bar, as Compare-I141HoldVariants).
# Usage: Make-I144StormFogSheet.py <out.png> <hold> [<hold> ...]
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
sheet=Image.new('RGB',(4*W,len(holds)*H))
for r,h in enumerate(holds):
    tiles=[(os.path.join(A,'i141-t23a-c32000010-orig','cutscene-hold-%d.png'%h),'hold %d, the original'%h),
           (os.path.join(A,'i144-storm-a','cutscene-hold-%d-v0-1.png'%h),'native, traced fog (default)'),
           (os.path.join(A,'i144-storm-nf','cutscene-hold-%d-v0-1.png'%h),'native, no-rt-fog'),
           (os.path.join(A,'i144-storm-nx','cutscene-hold-%d-v0-1.png'%h),'native, no-ffx-draw')]
    for c,(p,label) in enumerate(tiles):
        im=Image.open(p).convert('RGB');im=im.crop((0,32,im.width,im.height)).resize((W,H))
        text='%s, luma %.1f'%(label,luma(p))
        d=ImageDraw.Draw(im);d.rectangle((0,0,len(text)*10+12,28),fill=(0,0,0));d.text((6,3),text,font=font,fill=(255,255,255))
        sheet.paste(im,(c*W,r*H))
sheet.save(out)
