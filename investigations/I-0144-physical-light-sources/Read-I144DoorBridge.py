# I-0144 12.1 (RESULT-17): part doorbridge110's figures.
# python Read-I144DoorBridge.py <prefix>   (e.g. i144-r5)
# Farron (d35's view, hold-1..3): the three holds' mean luma (PIL L, of 255) of the whole frame, the upper and lower half and the
# doorway's box (x 14 to 236, y 200 to 640, RESULT-07's box; a borderless frame, so the box sits about 32 px from the old title-bar
# runs': compare inside this run only), and the doorway's green over red.
# The Peak bridge (step-1..14): each step's luma, whole frame, and the lower half's (the base).
import sys, os
from PIL import Image, ImageStat
root = 'C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
pre = sys.argv[1]

def luma(img, box=None):
    im = img.crop(box) if box else img
    return ImageStat.Stat(im.convert('L')).mean[0]

print('Farron: arm, whole, upper, lower, doorway, doorway G/R (three holds\' mean)')
for arm in ('110o', '110d', '110m', '110p'):
    d = f'{root}/{pre}-farron-{arm}'
    vals = []
    for h in (1, 2, 3):
        p = f'{d}/hold-{h}.png'
        if not os.path.exists(p):
            continue
        im = Image.open(p).convert('RGB'); w, hgt = im.size
        door = im.crop((14, 200, 236, 640)); r, g, b = ImageStat.Stat(door).mean
        vals.append((luma(im), luma(im, (0, 0, w, hgt // 2)), luma(im, (0, hgt // 2, w, hgt)), luma(door), g / max(r, 1e-6)))
    if vals:
        m = [sum(v[i] for v in vals) / len(vals) for i in range(5)]
        print(f'{arm}\t' + '\t'.join(f'{x:.1f}' if i < 4 else f'{x:.2f}' for i, x in enumerate(m)) + f'\t(n={len(vals)})')
    else:
        print(f'{arm}\tmissing')

print('Bridge: arm, steps 1..14 whole luma; then steps 13, 14 lower half')
for arm in ('bridge-110o', 'bridge-110d', 'bridge-110m', 'bridge-110p'):
    d = f'{root}/{pre}-peak-{arm}'
    row, low = [], []
    for k in range(1, 15):
        p = f'{d}/step-{k}.png'
        if not os.path.exists(p):
            row.append(float('nan')); continue
        im = Image.open(p).convert('RGB'); w, hgt = im.size
        row.append(luma(im))
        if k in (13, 14):
            low.append(luma(im, (0, hgt // 2, w, hgt)))
    print(f'{arm}\t' + ' '.join(f'{x:.1f}' for x in row) + '\t| low 13,14: ' + ' '.join(f'{x:.1f}' for x in low))
