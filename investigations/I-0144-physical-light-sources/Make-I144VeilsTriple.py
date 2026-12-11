# I-0144 12.1 step 2 (m32's veils): 32000020's holds side by side, the native (i144-vlx), the original (i144-vlu) and the original
# without its effects (i144-vlf, reference-no-ffx-draw), each run's cutscene-hold-<k>.png (each run's client files must give the client 1920x1080
# at 0,0, its whole capture: all three borderless), the whole client's Rec. 709 luma on each tile: veils/sheet-vlf-32000020.jpg.
# Each tile is labelled with its run's flags beyond the cutscene runner's base (baseline.json's effect_flags: i144-vlx ran without the auto
# exposure, its factor 0 in every row of the default runs i144-vl-c32000010-nat and -c32000020-nat). A hold enters only when all three
# runs' release rows for it say « shot », drift 0, the same cut and frame within 0.05 (the second step review's M2); each run's client
# read by client_box.read_client (its two files agree), the screen, the client and the picture all 1920x1080 at 0,0 (L1).
# Usage: python -I Make-I144VeilsTriple.py [hold ...]   (default 1 3 4 5 7 9)
import json, os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'scripts'))
from client_box import read_client
import numpy as np
from PIL import Image, ImageDraw, ImageFont
A = 'C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/'
O = 'C:/Users/User/Desktop/DS3_evidences/I-0144/artifacts/veils/'
runs = [('i144-vlx-c32000020-nat', 'Natif'), ('i144-vlu-c32000020-orig', 'Original'), ('i144-vlf-c32000020-orig', 'Original sans ses effets')]
holds = [int(h) for h in sys.argv[1:]] or [1, 3, 4, 5, 7, 9]
BASE = {'Native': {'test-no-ai', 'hold-world-freeze', 'hold-sky-time', 'borderless'},   # each mode's flags Run-I144Veils and Run-AlphaCast -Borderless add (L6: per mode)
        'Reference': {'test-no-ai', 'hold-world-freeze', 'hold-sky-time', 'reference-share-variant'}}
label = {}
for run, lab in runs:
    line = read_client(f'{A}{run}')
    if not line: sys.exit(f'{run}: no client file')
    c, sc = line['client'], line['screen']
    if (c['x'], c['y'], c['width'], c['height']) != (0, 0, 1920, 1080) or (sc['x'], sc['y'], sc['width'], sc['height']) != (0, 0, 1920, 1080):
        sys.exit(f'{run}: client {c} on screen {sc}, not the whole 1920x1080 capture')
    if not os.path.exists(f'{A}{run}/alphacast-args.json'): sys.exit(f'{run}: no alphacast-args.json (a run killed before its end)')
    mode = json.load(open(f'{A}{run}/alphacast-args.json', encoding='utf-8-sig'))['BootstrapMode']
    fl = [f for f in json.load(open(f'{A}{run}/baseline.json', encoding='utf-8-sig')).get('effect_flags', '').replace(';', ',').split(',') if f and f not in BASE[mode]]
    label[run] = lab + (f' [{", ".join(fl)}]' if fl else '')
def released(run):
    r = {}
    for l in open(f'{A}{run}/startup.jsonl', encoding='utf-8', errors='replace'):
        if '"event":"witness_cutscene_hold"' in l and '"phase":"release"' in l: e = json.loads(l); r[e['index']] = e
    return r
rel = {run: released(run) for run, _ in runs}
def same(h):
    e = [rel[run].get(h) for run, _ in runs]
    return all(x and x.get('why') == 'shot' and x.get('drift') == 0 for x in e) and len({x['cut'] for x in e}) == 1 and max(x['frame'] for x in e) - min(x['frame'] for x in e) <= 0.05
bad = [h for h in holds if not same(h)]
if bad: sys.exit(f'holds {bad}: not the same held frame in the three runs (release « shot », drift 0, cut and frame)')
tw, th = 640, 360
f = ImageFont.truetype('C:/Windows/Fonts/arial.ttf', 18)
img = Image.new('RGB', (3 * tw, len(holds) * th), (0, 0, 0)); d = ImageDraw.Draw(img)
for r, h in enumerate(holds):
    row = []
    for c, (run, lab) in enumerate(runs):
        im = Image.open(f'{A}{run}/cutscene-hold-{h}.png').convert('RGB')
        if im.size != (1920, 1080): sys.exit(f'{run} hold {h}: picture {im.size}')
        a = np.asarray(im, dtype=np.float64); y = (0.2126 * a[..., 0] + 0.7152 * a[..., 1] + 0.0722 * a[..., 2]).mean()
        row.append(round(float(y), 1))
        img.paste(im.resize((tw, th), Image.LANCZOS), (c * tw, r * th))
        d.text((c * tw + 8, r * th + 6), f'{label[run]}, hold {h}: {y:.1f}', font=f, fill=(255, 255, 0))
    print(h, row)
img.save(O + 'sheet-vlf-32000020.jpg', quality=90)
