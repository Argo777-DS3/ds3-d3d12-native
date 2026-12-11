"""I-0144 12.1, D-0339 F5/F6 (Thomas 2026-12-05 18:30, 18:33): the dust and its grains beside the original, per row.
One sheet a row (sheet-<name>-<row>.jpg): one line a view, one column a run (each 960x540, its label and its luma above); with --crop, a
crop at full resolution of each column (crop-<name>-<row>.png). The whole picture's luma means (Rec. 709, 8-bit) into <name>-luma.tsv.
Each run's shots must be 1920x1080 (the runs borderless, D-0337).

Usage: python -I Make-I144DustSheet.py <runs folder> <out> <name> <row,row> <view,view> <label=run pattern> [...] [--crop row:view:x0,y0,x1,y1 ...]
A run pattern holds {r} for the row (i144-fs5-{r}-nat); one --crop a row. The first sheets (2026-12-05 21:10):
  <runs folder> <out> dust chapel,dungeon arrive,sweep-2-1 "original=i144-fs5-{r}-orig" "native, no dust=i144-fs2-{r}-nat" "dust 2, grains x1=i144-fs3-{r}-nat"
  "dust 2, grains x16=i144-fs5-{r}-nat" --crop chapel:sweep-2-1:150,250,850,850 --crop dungeon:arrive:600,450,1300,1050
"""
import os, sys
import numpy as np
from PIL import Image, ImageDraw

args = sys.argv[1:]
crops = {}
while '--crop' in args:
    i = args.index('--crop')
    if i + 1 >= len(args): sys.exit('--crop without its row:view:x0,y0,x1,y1')
    parts = args[i + 1].split(':')
    if len(parts) != 3: sys.exit(f'--crop {args[i + 1]}: not row:view:x0,y0,x1,y1')
    r, v, box = parts
    try: x0, y0, x1, y1 = (int(x) for x in box.split(','))
    except ValueError: sys.exit(f'--crop {args[i + 1]}: the box is not four integers')
    if not (0 <= x0 < x1 <= 1920 and 0 <= y0 < y1 <= 1080): sys.exit(f'--crop {args[i + 1]}: the box is not inside 1920x1080')
    if r in crops: sys.exit(f'--crop {r} twice')
    crops[r] = (v, (x0, y0, x1, y1)); del args[i:i + 2]
A, O, name, rows, views = args[0], args[1], args[2], args[3].split(','), args[4].split(',')
if set(crops) - set(rows): sys.exit(f'--crop for rows not drawn: {sorted(set(crops) - set(rows))}')
cols = [tuple(c.split('=', 1)) for c in args[5:]]
if not cols: sys.exit('no column')
os.makedirs(O, exist_ok=True)

def shot(pat, r, v):
    f = os.path.join(A, pat.format(r=r), f'{v}.png')
    if not os.path.exists(f): return None
    im = Image.open(f).convert('RGB')
    if im.size != (1920, 1080): sys.exit(f'{f}: {im.size}: not a 1920x1080 shot')
    return im

tsv = ['row\tview\tcolumn\tluma']
W, H, pad = 960, 540, 22
for r in rows:
    s = Image.new('RGB', (W * len(cols), (H + pad) * len(views)), 'black'); d = ImageDraw.Draw(s)
    for i, v in enumerate(views):
        for j, (label, pat) in enumerate(cols):
            im = shot(pat, r, v)
            if im is None:
                tsv.append(f'{r}\t{v}\t{label}\tmissing'); d.text((j * W + 6, i * (H + pad) + 4), f'{r} {v}: {label} (missing)', fill='yellow'); continue
            a = np.asarray(im, dtype=np.float64); y = (0.2126 * a[..., 0] + 0.7152 * a[..., 1] + 0.0722 * a[..., 2]).mean()
            tsv.append(f'{r}\t{v}\t{label}\t{y:.1f}')
            d.text((j * W + 6, i * (H + pad) + 4), f'{r} {v}: {label} (luma {y:.1f})', fill='yellow')
            s.paste(im.resize((W, H)), (j * W, i * (H + pad) + pad))
    s.save(os.path.join(O, f'sheet-{name}-{r}.jpg'), quality=90)
    if r in crops:
        v, (x0, y0, x1, y1) = crops[r]
        c = Image.new('RGB', ((x1 - x0) * len(cols), (y1 - y0) + pad), 'black'); d = ImageDraw.Draw(c)
        for j, (label, pat) in enumerate(cols):
            im = shot(pat, r, v)
            if im is not None: c.paste(im.crop((x0, y0, x1, y1)), (j * (x1 - x0), pad))
            d.text((j * (x1 - x0) + 6, 4), f'{r} {v}: {label}, ' + ('full resolution' if im is not None else 'missing'), fill='yellow')
        c.save(os.path.join(O, f'crop-{name}-{r}.png'))
open(os.path.join(O, f'{name}-luma.tsv'), 'w', encoding='utf-8', newline='').write('\n'.join(tsv) + '\n')
print('\n'.join(tsv))
