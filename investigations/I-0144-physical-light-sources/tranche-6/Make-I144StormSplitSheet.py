# I-0144 12.1 (lane A), the King's blade and hold 4's veil by effect family: one row a moment of 32000010's storm state (p86: cut 5,
# 14.56; p95: cut 5, 140.2), the original (i141-t23a-c32000010-orig, its holds 4 and 6), i144-storm-fc's base shot (every family drawn,
# its holds 4 and 6), then each split run's shot (one family off: run-storm-split.ps1, its holds 0 and 1), then i144-storm-fcx's (no
# effect drawn). Tiles a third of the capture below the 32-row bar, labelled with the whole capture's luma (YAVG below the bar).
# Usage: Make-I144StormSplitSheet.py <out.png> <split run> [<split run> ...]
import sys,os,re,subprocess,glob
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'scripts'))
from client_box import refuse_client_run
from PIL import Image,ImageDraw,ImageFont
A='C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
out,splits=sys.argv[1],sys.argv[2:]
ff=next(iter(glob.glob(os.path.expandvars(r'%LOCALAPPDATA%\Microsoft\WinGet\Packages\**\ffmpeg.exe'),recursive=True)),None) or sys.exit('no ffmpeg')
def luma(p):
    r=subprocess.run([ff,'-hide_banner','-c:v','mjpeg','-i',p,'-vf','crop=iw:ih-32:0:32,signalstats,metadata=print:key=lavfi.signalstats.YAVG','-f','null','-'],capture_output=True,creationflags=0x08000000)
    m=re.search(r'YAVG=([0-9.]+)',r.stderr.decode(errors='replace'))
    if not m:sys.exit('no luma for: '+p)
    return float(m.group(1))
for s in splits: refuse_client_run(os.path.join(A,s),'Make-I144StormSplitSheet.py')
rows=[(4,0,'p86'),(6,1,'p95')]   # (the 8-hold runs' hold, the split runs' hold, the moment)
def tiles(full,split,moment):
    t=[(os.path.join(A,'i141-t23a-c32000010-orig','cutscene-hold-%d.png'%full),'%s, the original'%moment),
       (os.path.join(A,'i144-storm-fc','cutscene-hold-%d-v0-1.png'%full),'all drawn')]
    t+=[(os.path.join(A,s,'cutscene-hold-%d.png'%split),re.sub(r'[0-9]+$','',s.rsplit('-',1)[-1])+' off') for s in splits]
    t.append((os.path.join(A,'i144-storm-fcx','cutscene-hold-%d-v0-1.png'%full),'none drawn'))
    return t
for full,split,moment in rows:
    for p,_ in tiles(full,split,moment):
        if not os.path.isfile(p):sys.exit('missing shot: '+p)
first=Image.open(tiles(*rows[0])[0][0])
W,H=first.width//3,(first.height-32)//3
cols=len(tiles(*rows[0]))
sheet=Image.new('RGB',(cols*W,len(rows)*H))
font=ImageFont.truetype('C:/Windows/Fonts/arial.ttf',20)
for r,row in enumerate(rows):
    for c,(p,label) in enumerate(tiles(*row)):
        im=Image.open(p).convert('RGB');im=im.crop((0,32,im.width,im.height)).resize((W,H))
        text='%s, luma %.1f'%(label,luma(p));print(row[2],label,'%.1f'%luma(p))
        d=ImageDraw.Draw(im);d.rectangle((0,0,len(text)*10+12,28),fill=(0,0,0));d.text((6,3),text,font=font,fill=(255,255,255))
        sheet.paste(im,(c*W,r*H))
sheet.save(out)
