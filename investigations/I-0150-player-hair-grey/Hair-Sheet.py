# I-0150: the hair's sheet and numbers from Run-I150Hair.ps1's runs. Usage:
#   python -I Hair-Sheet.py <tag> <out.png> [arm ...]
# For each arm's run (i150-<tag>-<arm>), each shot (hold-*.png, sweep-*-1.png) cropped round the head (the character stands centred),
# one row an arm; and the dark low-chroma pixels of the crop's upper part (luma < 70, chroma < 30, the top 60 %): mostly the rocks
# above the head, not the hair (the final review's L-1): not a hair measure. The hair's numbers: RESULT's box x 938-968, y 455-472.
import os, sys
import numpy as np
from PIL import Image, ImageDraw
ART = 'C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
tag, out = sys.argv[1], sys.argv[2]
arms = sys.argv[3:] or ['orig', 'rt', 'rtnp', 'pt', 'ptnp']
BOX = (960 - 110, 330, 960 + 110, 550)   # the head round the screen's centre (the Road's save, the camera behind the character)
T = 220
def shots(run):
    d = f'{ART}/{run}'
    if not os.path.isdir(d): return []
    fs = sorted(f for f in os.listdir(d) if f.startswith('hold-') and f.endswith('.png'))
    fs += sorted((f for f in os.listdir(d) if f.startswith('sweep-') and f.endswith('-1.png')), key=lambda f: int(f.split('-')[1]))
    return [os.path.join(d, f) for f in fs]
rows = [(a, shots(f'i150-{tag}-{a}')) for a in arms]
n = max((len(s) for _, s in rows), default=0)
sheet = Image.new('RGB', (T * max(n, 1) + 60, T * len(rows)), (16, 16, 16))
draw = ImageDraw.Draw(sheet)
for r, (arm, fs) in enumerate(rows):
    draw.text((4, r * T + 4), arm, fill=(255, 255, 0))
    for c, f in enumerate(fs):
        im = Image.open(f).convert('RGB')
        crop = im.crop(BOX)
        sheet.paste(crop.resize((T, T), Image.LANCZOS), (60 + c * T, r * T))
        a = np.asarray(crop).astype(float)
        top = a[: int(a.shape[0] * 0.6)]
        y = top @ [0.2126, 0.7152, 0.0722]
        chroma = top.max(-1) - top.min(-1)
        m = (y < 70) & (chroma < 30)
        if m.sum() > 200:
            p = top[m]
            print(f'{arm:6s} {os.path.basename(f):14s} hair px {m.sum():6d} rgb {p.mean(0).round(1)} Y {y[m].mean():.1f} b-r {p[:,2].mean()-p[:,0].mean():+.1f}')
sheet.save(out)
print('sheet', out)
