# I-0144 tranche 6's rest (12.1 step 1), the traced fog's share on 32000010's storm effects at one held moment: one row a hold, the
# original (I-0141 tranche 23's i141-t23a-c32000010-orig, its world not frozen in the hold), then for each of two native runs (each
# its world frozen in the hold) its base shot (v0-1) and its share-bit-33554432 shot (v33554432-0: DS3's composite fog in the traced
# fog's place, the same held moment). Tiles a third of the capture's size under the 32-row title bar cut, labelled with the whole capture's
# luma (YAVG below the bar, as Compare-I141HoldVariants).
# Usage: Make-I144StormFcSheet.py <out.png> <run with effects> <run without effects> <hold> [<hold> ...]
import sys,os,re,subprocess,glob
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'scripts'))
from client_box import refuse_client_run
from PIL import Image,ImageDraw,ImageFont
A='C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
out,fx,nfx,holds=sys.argv[1],sys.argv[2],sys.argv[3],[int(h) for h in sys.argv[4:]]
ff=next(iter(glob.glob(os.path.expandvars(r'%LOCALAPPDATA%\Microsoft\WinGet\Packages\**\ffmpeg.exe'),recursive=True)),None) or sys.exit('no ffmpeg')
def luma(p):
    r=subprocess.run([ff,'-hide_banner','-c:v','mjpeg','-i',p,'-vf','crop=iw:ih-32:0:32,signalstats,metadata=print:key=lavfi.signalstats.YAVG','-f','null','-'],capture_output=True,creationflags=0x08000000)
    m=re.search(r'YAVG=([0-9.]+)',r.stderr.decode(errors='replace'))
    if not m:sys.exit('no luma for: '+p)
    return float(m.group(1))
font=ImageFont.truetype('C:/Windows/Fonts/arial.ttf',20)
for r in (fx,nfx): refuse_client_run(os.path.join(A,r),'Make-I144StormFcSheet.py')
p0=os.path.join(A,fx,'cutscene-hold-%d-v0-1.png'%holds[0])
if not os.path.isfile(p0):sys.exit('missing shot: '+p0)
first=Image.open(p0)
W,H=first.width//3,(first.height-32)//3   # a third of the capture below its bar, its own aspect
sheet=Image.new('RGB',(5*W,len(holds)*H))
for r,h in enumerate(holds):
    tiles=[(os.path.join(A,'i141-t23a-c32000010-orig','cutscene-hold-%d.png'%h),'hold %d, the original'%h),
           (os.path.join(A,fx,'cutscene-hold-%d-v0-1.png'%h),'effects, traced fog'),
           (os.path.join(A,fx,'cutscene-hold-%d-v33554432-0.png'%h),'effects, DS3 fog'),
           (os.path.join(A,nfx,'cutscene-hold-%d-v0-1.png'%h),'no effects, traced fog'),
           (os.path.join(A,nfx,'cutscene-hold-%d-v33554432-0.png'%h),'no effects, DS3 fog')]
    for c,(p,label) in enumerate(tiles):
        if not os.path.isfile(p):sys.exit('missing shot: '+p)
        im=Image.open(p).convert('RGB');im=im.crop((0,32,im.width,im.height)).resize((W,H))
        text='%s, luma %.1f'%(label,luma(p))
        d=ImageDraw.Draw(im);d.rectangle((0,0,len(text)*10+12,28),fill=(0,0,0));d.text((6,3),text,font=font,fill=(255,255,255))
        sheet.paste(im,(c*W,r*H))
sheet.save(out)
