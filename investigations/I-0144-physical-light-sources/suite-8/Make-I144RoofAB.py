"""I-0144 12.1 suite 8 (part roofab, the roof step review's M4): the default path after the roof pre-pass's rework against the build before it.

For each place (the Road's bonfire, Firelink), the runs ab-old-1, ab-old-2 (-MainBuild, the build before the pre-pass) and ab-new-1, ab-new-2 (this build), the
default each: the three holds' mean picture of each run, its whole-frame luma (Rec. 709 on the 8-bit values) and, for each pair of runs, the mean absolute
difference of their luma pictures. The same build's pair (old-1 / old-2, new-1 / new-2) is the noise floor between two launches; the four cross pairs (old / new)
are the rework's difference plus that noise. Writes roofab.json and roofab-<place>.jpg (the four runs' hold 2 and the |old-1 - new-1| luma difference x 8),
prints the table. A run whose client is not the full 1920 x 1080 frame from (0, 0) is refused.

Usage: python -I Make-I144RoofAB.py <runs folder> <prefix of the runs, e.g. i144-ra1> <output folder>
"""
import itertools, json, os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'scripts'))
from client_box import refuse_client_run, has_client, read_client
import numpy as np
from PIL import Image, ImageDraw, ImageFont

A, P, O = sys.argv[1].rstrip('/\\'), sys.argv[2], sys.argv[3]
os.makedirs(O, exist_ok=True)
ARMS = ['ab-old-1', 'ab-old-2', 'ab-new-1', 'ab-new-2']
font = lambda s: ImageFont.truetype('C:/Windows/Fonts/arial.ttf', s)

def luma_of(run):
    c = read_client(run) if has_client(run) else None   # D-0337, as Make-I144IrithyllSplit.py
    if has_client(run) and not (c and all(c['client'][k] == n for k, n in (('x', 0), ('y', 0), ('width', 1920), ('height', 1080))) and c['screen']['x'] == 0 and c['screen']['y'] == 0):
        refuse_client_run(run, 'Make-I144RoofAB.py')
    H = np.stack([np.asarray(Image.open(os.path.join(run, f'hold-{i}.png')).convert('RGB'), dtype=np.float64) for i in (1, 2, 3)])
    assert H.shape[1:3] == (1080, 1920), (run, H.shape)
    m = H.mean(axis=0)
    return 0.2126 * m[..., 0] + 0.7152 * m[..., 1] + 0.0722 * m[..., 2]

table = {}
for place in ('road', 'firelink'):
    runs = {arm: os.path.join(A, f'{P}-{place}-{arm}') for arm in ARMS}
    L = {arm: luma_of(run) for arm, run in runs.items()}
    pairs = {f'{a}/{b}': round(float(np.abs(L[a] - L[b]).mean()), 3) for a, b in itertools.combinations(ARMS, 2)}
    noise = [pairs['ab-old-1/ab-old-2'], pairs['ab-new-1/ab-new-2']]
    cross = [v for k, v in pairs.items() if ('old' in k.split('/')[0]) != ('old' in k.split('/')[1])]
    table[place] = dict(whole={arm: round(float(L[arm].mean()), 2) for arm in ARMS}, mad=pairs, noise_max=max(noise), cross_max=max(cross), cross_min=min(cross))
    img = Image.new('RGB', (1920, 60 + 540 * 3), (20, 20, 20)); d = ImageDraw.Draw(img)
    d.text((20, 10), f'{place}: avant le pré-calcul du toit (old) contre après (new), défaut; bas droite |old-1 - new-1| x 8', font=font(34), fill=(255, 255, 255))
    for i, arm in enumerate(ARMS):
        im = Image.open(os.path.join(runs[arm], 'hold-2.png')).convert('RGB').resize((960, 540), Image.LANCZOS)
        x, y = (i % 2) * 960, 60 + (i // 2) * 540; img.paste(im, (x, y))
        d.text((x + 10, y + 8), f'{arm}  Y {table[place]["whole"][arm]:.2f}', font=font(26), fill=(255, 255, 0))
    diff = np.clip(np.abs(L['ab-old-1'] - L['ab-new-1']) * 8, 0, 255).astype(np.uint8)
    img.paste(Image.fromarray(diff).convert('RGB').resize((960, 540), Image.LANCZOS), (960, 60 + 2 * 540))
    d.text((970, 68 + 2 * 540), f'bruit (même build) {max(noise):.3f}, croisé {min(cross):.3f} à {max(cross):.3f}', font=font(26), fill=(255, 255, 0))
    img.save(os.path.join(O, f'roofab-{place}.jpg'), quality=90)
json.dump(table, open(os.path.join(O, 'roofab.json'), 'w', encoding='utf-8'), indent=1)
for place, t in table.items():
    print(place, 'whole', t['whole'], 'noise max', t['noise_max'], 'cross', t['cross_min'], 'to', t['cross_max'])
