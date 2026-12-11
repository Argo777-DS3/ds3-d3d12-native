# I-0144 12.1 step 3 (lane A, D-0333, D-0334): the Peak bridge with the traced fog's medium proposals. Columns: the original (i144-br4's orig arm,
# the same chain of hops and camera ring), then each `label=run` given (Run-I144Fog -Part bridgem2's arms); rows: the ring's steps 8 to 14.
# Tiles the frame under the 32-row title bar at a quarter size, labelled with that region's luma (YAVG). With -crop, step 13 (the view toward
# the sun and the statues) at full size, the region x 720-1680, y 32-572 as Make-I144BridgeCrop.py, the columns side by side.
# Usage: Make-I144BridgeMediumSheet.py <out.png> [-crop <crop.png>] <label=run> [...]
import sys,os,re,subprocess,glob
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'scripts'))
from client_box import refuse_client_run
from PIL import Image,ImageDraw,ImageFont
A='C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
args=sys.argv[1:];out=args.pop(0);crop_out=None
if args and args[0]=='-crop':args.pop(0);crop_out=args.pop(0)
cols=[('original','i144-br4-peak-bridge-orig')]+[tuple(s.split('=',1)) for s in args]
ff=next(iter(glob.glob(os.path.expandvars(r'%LOCALAPPDATA%\Microsoft\WinGet\Packages\**\ffmpeg.exe'),recursive=True)),None) or sys.exit('no ffmpeg')
def luma(p):
    r=subprocess.run([ff,'-hide_banner','-c:v','mjpeg','-i',p,'-vf','crop=iw:ih-32:0:32,signalstats,metadata=print:key=lavfi.signalstats.YAVG','-f','null','-'],capture_output=True,creationflags=0x08000000)
    m=re.search(r'YAVG=([0-9.]+)',r.stderr.decode(errors='replace'))
    if not m:sys.exit('no luma for: '+p)
    return float(m.group(1))
for _,run in cols: refuse_client_run(os.path.join(A,run),'Make-I144BridgeMediumSheet.py')
steps=list(range(8,15))
for _,run in cols:
    for s in steps:
        p=os.path.join(A,run,'step-%d.png'%s)
        if not os.path.isfile(p):sys.exit('missing shot: '+p)
font=ImageFont.truetype('C:/Windows/Fonts/arial.ttf',16)
W,H=480,262
sheet=Image.new('RGB',(W*len(cols),H*len(steps)))
for r,s in enumerate(steps):
    for c,(label,run) in enumerate(cols):
        p=os.path.join(A,run,'step-%d.png'%s);im=Image.open(p).convert('RGB');im=im.crop((0,32,im.width,im.height)).resize((W,H))
        y=luma(p);text='step %d %s, luma %.1f'%(s,label,y);print(s,label,'%.1f'%y)
        d=ImageDraw.Draw(im);d.rectangle((0,0,len(text)*8+10,22),fill=(0,0,0));d.text((5,2),text,font=font,fill=(255,255,255))
        sheet.paste(im,(c*W,r*H))
sheet.save(out)
if crop_out:
    tiles=[]
    for label,run in cols:
        im=Image.open(os.path.join(A,run,'step-13.png')).convert('RGB').crop((720,32,1680,572))
        d=ImageDraw.Draw(im);d.rectangle((0,0,len(label)*9+12,24),fill=(0,0,0));d.text((6,3),label,font=font,fill=(255,255,255))
        tiles.append(im)
    half=(len(tiles)+1)//2
    big=Image.new('RGB',(960*2,540*half))
    for i,t in enumerate(tiles):big.paste(t,(960*(i%2),540*(i//2)))
    big.save(crop_out)
