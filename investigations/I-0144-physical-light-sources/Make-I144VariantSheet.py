# I-0144 12.1 step 2 (m32's veils split by their terms): one row a cutscene hold, its share-variant shots side by side (Run-I144Veils,
# cutscene-hold-<h>-v<bits>-<i>.png: the hold with the variant's bits' terms left out; v0 the whole picture), each tile labelled with its
# variant and its whole-picture Rec. 709 luma (8-bit). Every run must be D-0337's full-screen layout (client 1920x1080 at 0,0, read by
# scripts/client_box.py), so the shots are uncropped.
# Usage: python -I Make-I144VariantSheet.py <out.jpg> <scene>:<hold>[,<hold>...] <run>:<bits>[:<label>] [<run>:<bits>[:<label>] ...]
#   runs as names under evidence/I-0066/artifacts, <run> with {s} replaced by the scene (i144-vls-c{s}-nat:96:'Natif sans ambiante').
import glob, os, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont
REPO = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')
sys.path.insert(0, os.path.join(REPO, 'scripts'))
from client_box import has_client, read_client
A = os.path.join(REPO, 'evidence', 'I-0066', 'artifacts')
if len(sys.argv) < 4: sys.exit('usage: <out.jpg> <scene>:<hold>[,<hold>...] <run>:<bits>[:<label>] ...')
OUT = sys.argv[1]
if os.path.exists(OUT): os.remove(OUT)   # a refused rerun leaves no older sheet
scene, holds = sys.argv[2].split(':'); holds = [int(h) for h in holds.split(',')]
cols = []
for a in sys.argv[3:]:
    p = a.split(':', 2); cols.append((p[0].replace('{s}', scene), p[1], p[2] if len(p) > 2 else f'v{p[1]}'))
for run, _, _ in {(c[0], 0, 0) for c in cols}:
    d = os.path.join(A, run)
    if not os.path.isdir(d): sys.exit(f'{run}: no such run')
    if os.path.exists(os.path.join(d, 'chain-refused.txt')): sys.exit(f'{run}: refused by its runner\'s chain')
    if not has_client(d): sys.exit(f'{run}: a run of the window layout before D-0337')
    c = read_client(d)
    if (c['client']['x'], c['client']['y'], c['client']['width'], c['client']['height']) != (0, 0, 1920, 1080):
        sys.exit(f'{run}: its client is not 1920x1080 at 0,0 ({c["client"]}): this sheet does not crop')
tw, th = 480, 270
f = ImageFont.truetype('C:/Windows/Fonts/arial.ttf', 15)
img = Image.new('RGB', (len(cols) * tw, len(holds) * th), (20, 20, 20)); dr = ImageDraw.Draw(img)
for r, h in enumerate(holds):
    for k, (run, bits, label) in enumerate(cols):
        g = glob.glob(os.path.join(A, run, f'cutscene-hold-{h}-v{bits}-*.png'))
        if len(g) != 1:
            dr.text((k * tw + 5, r * th + 4), f'{label}, hold {h}: {len(g)} shots, none shown', font=f, fill=(255, 80, 80)); continue
        im = Image.open(g[0]).convert('RGB')
        if im.size != (1920, 1080): sys.exit(f'{g[0]}: {im.size}, not 1920x1080')
        a = np.asarray(im, dtype=np.float64); y = (0.2126 * a[..., 0] + 0.7152 * a[..., 1] + 0.0722 * a[..., 2]).mean()
        img.paste(im.resize((tw, th), Image.LANCZOS), (k * tw, r * th))
        dr.text((k * tw + 5, r * th + 4), f'{scene} hold {h}, {label}: {y:.1f}', font=f, fill=(255, 255, 0))
img.save(OUT, quality=90)
print(OUT, len(holds), 'holds', len(cols), 'columns')
