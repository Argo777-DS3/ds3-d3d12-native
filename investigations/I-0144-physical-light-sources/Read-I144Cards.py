# I-0144 12.1 (RESULT-17), D-0348's final review M2: part cards112's figures.
# python Read-I144Cards.py <prefix>   (e.g. i144-r7)
# Each place (farron, cathedral, irithyll) and arm (112o the original, 112d the default, 112p rt-fog-sun-cards-pass): the three holds' mean luma (PIL L, of 255)
# of the whole frame, its upper and lower halves, and at Farron the doorway's box (x 14 to 236, y 200 to 640, Read-I144DoorBridge.py's) with its green over red.
import sys, os
from PIL import Image, ImageStat
root = 'C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts'
pre = sys.argv[1]


def luma(img, box=None):
    im = img.crop(box) if box else img
    return ImageStat.Stat(im.convert('L')).mean[0]


print('place arm: whole, upper, lower[, doorway, doorway G/R] (three holds\' mean)')
for place in ('farron', 'cathedral', 'irithyll'):
    for arm in ('112o', '112d', '112p'):
        d = f'{root}/{pre}-{place}-{arm}'
        vals = []
        for h in (1, 2, 3):
            p = f'{d}/hold-{h}.png'
            if not os.path.exists(p):
                continue
            im = Image.open(p).convert('RGB'); w, hgt = im.size
            row = [luma(im), luma(im, (0, 0, w, hgt // 2)), luma(im, (0, hgt // 2, w, hgt))]
            if place == 'farron':
                door = im.crop((14, 200, 236, 640)); r, g, b = ImageStat.Stat(door).mean
                row += [luma(door), g / max(r, 1e-6)]
            vals.append(row)
        if vals:
            m = [sum(v[i] for v in vals) / len(vals) for i in range(len(vals[0]))]
            print(f'{place} {arm}\t' + '\t'.join(f'{x:.2f}' if i == 4 else f'{x:.1f}' for i, x in enumerate(m)) + f'\t(n={len(vals)})')
        else:
            print(f'{place} {arm}\tmissing')
