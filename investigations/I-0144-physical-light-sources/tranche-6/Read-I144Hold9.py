# I-0144 tranche 6's rest: 32000010's ten clear holds per arm of Run-I144Hold9.ps1, YAVG of the whole frame under the 32-row title bar
# (as I-0141 tranche 35's gaps.py and cutfill/variants.py). Usage: Read-I144Hold9.py <prefix> <out.tsv> [arms...]
import sys,subprocess,re,glob,os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'scripts'))
from client_box import refuse_client_run
ff=glob.glob(os.path.expandvars(r'%LOCALAPPDATA%\Microsoft\WinGet\Packages\**\ffmpeg.exe'),recursive=True)[0]
A='C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
def full(p):
    if not os.path.exists(p):return float('nan')
    r=subprocess.run([ff,'-hide_banner','-i',p,'-vf','crop=iw:ih-32:0:32,signalstats,metadata=print:key=lavfi.signalstats.YAVG','-f','null','-'],capture_output=True,creationflags=0x08000000)
    m=re.search(r'YAVG=([0-9.]+)',r.stderr.decode(errors='replace'));return float(m.group(1)) if m else float('nan')
prefix,out=sys.argv[1],sys.argv[2];arms=sys.argv[3:] or ['base','nofog','nocover','nolocal']
for a in arms: refuse_client_run(os.path.join(A,'%s-%s'%(prefix,a)),'Read-I144Hold9.py')
v={a:[full(os.path.join(A,'%s-%s'%(prefix,a),'cutscene-hold-%d.png'%k)) for k in range(10)] for a in arms}
rows=['hold\t'+'\t'.join(arms)]+['%d\t'%k+'\t'.join('%.1f'%v[a][k] for a in arms) for k in range(10)]
open(out,'w',newline='\n').write('\n'.join(rows)+'\n');print('\n'.join(rows))
