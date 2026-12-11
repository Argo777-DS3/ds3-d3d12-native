# I-0144 12.1 step 3 (lane A, D-0333, D-0334): 34010010's four held moments (p5, p35, p65, p95: run-c34-split.ps1's holds 0 to 3; the
# original i138-t10-c34010010-orig's holds 0, 3, 6, 9) for the traced fog's medium proposals. One row a moment; the columns: the original, then
# each spec `label=run:bit` (the run's shot of that share bit at the hold, the last of that bit; bit 0 the base). Tiles the game window
# (1270 x 700 at 5, 40 of the 1920 x 1080 capture, the runs without graphics levels), labelled with that crop's luma (YAVG).
# Usage: Make-I144MediumSheet.py <out.png> <label=run:bit> [...]
import sys,os,re,subprocess,glob
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'scripts'))
from client_box import refuse_client_run
from PIL import Image,ImageDraw,ImageFont
A='C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
CROP=(5,40,1275,740)
out,specs=sys.argv[1],sys.argv[2:]
ff=next(iter(glob.glob(os.path.expandvars(r'%LOCALAPPDATA%\Microsoft\WinGet\Packages\**\ffmpeg.exe'),recursive=True)),None) or sys.exit('no ffmpeg')
def luma(p):
    r=subprocess.run([ff,'-hide_banner','-c:v','mjpeg','-i',p,'-vf','crop=1270:700:5:40,signalstats,metadata=print:key=lavfi.signalstats.YAVG','-f','null','-'],capture_output=True,creationflags=0x08000000)
    m=re.search(r'YAVG=([0-9.]+)',r.stderr.decode(errors='replace'))
    if not m:sys.exit('no luma for: '+p)
    return float(m.group(1))
def shot(run,bit,hold):
    found=[]
    for p in glob.glob(os.path.join(A,run,'cutscene-hold-%d-v%d-*.png'%(hold,bit))):
        m=re.search(r'-v%d-(\d+)\.png$'%bit,p)
        if m:found.append((int(m.group(1)),p))
    if not found:sys.exit('missing shot: %s hold %d bit %d'%(run,hold,bit))
    return max(found)[1]
moments=[(0,0,'p5'),(1,3,'p35'),(2,6,'p65'),(3,9,'p95')]
columns=[]
for spec in specs:
    label,rest=spec.split('=',1);run,bit=rest.rsplit(':',1);columns.append((label,run,int(bit)))
for _,run,_ in columns: refuse_client_run(os.path.join(A,run),'Make-I144MediumSheet.py')
def tiles(split,orig,moment):
    t=[(os.path.join(A,'i138-t10-c34010010-orig','cutscene-hold-%d.png'%orig),'%s original'%moment)]
    t+=[(shot(run,bit,split),label) for label,run,bit in columns]
    return t
for row in moments:
    for p,_ in tiles(*row):
        if not os.path.isfile(p):sys.exit('missing shot: '+p)
W,H=(CROP[2]-CROP[0])//2,(CROP[3]-CROP[1])//2
cols=1+len(columns)
sheet=Image.new('RGB',(cols*W,len(moments)*H))
font=ImageFont.truetype('C:/Windows/Fonts/arial.ttf',18)
for r,row in enumerate(moments):
    for c,(p,label) in enumerate(tiles(*row)):
        im=Image.open(p).convert('RGB').crop(CROP).resize((W,H))
        y=luma(p);text='%s, luma %.1f'%(label,y);print(row[2],label,'%.1f'%y)
        d=ImageDraw.Draw(im);d.rectangle((0,0,len(text)*9+12,26),fill=(0,0,0));d.text((6,3),text,font=font,fill=(255,255,255))
        sheet.paste(im,(c*W,r*H))
sheet.save(out)
