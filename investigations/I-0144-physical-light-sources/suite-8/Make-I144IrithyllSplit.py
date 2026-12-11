"""I-0144 12.1 suite 8 (part irithyll): Irithyll's distance hazier than D-0320's, the default's two terms apart.

For the front and the back view: the original (5a's i144-f5b-irithyll-orig[-back], another build and day: a guide), the default (d36),
without the local lights in the medium (nolocal), without the place's reference (noplace) and D-0320's pair (sky: both off), all four
on one build; hold 2 each on the sheet; the whole frame's, the upper and the lower half's luma (Rec. 709 on the 8-bit values) of the
three holds' mean in irithyll-luma.json and printed. A run whose client is not the full 1920 x 1080 frame from (0, 0) is refused.

Usage: python -I Make-I144IrithyllSplit.py <runs folder> <prefix of the runs, e.g. i144-ir1> <output folder>
"""
import json, os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'scripts'))
from client_box import refuse_client_run, has_client, read_client
import numpy as np
from PIL import Image, ImageDraw, ImageFont

A, P, O = sys.argv[1].rstrip('/\\'), sys.argv[2], sys.argv[3]
os.makedirs(O, exist_ok=True)
arms = [('orig', 'Original (5a, autre build)'), ('d36', 'Défaut (D-0335 + D-0336)'), ('nolocal', 'Sans lumières locales (no-rt-fog-local)'),
        ('noplace', 'Sans référence du lieu (no-rt-fog-place)'), ('sky', 'D-0320 (les deux retirés)')]
font = lambda s: ImageFont.truetype('C:/Windows/Fonts/arial.ttf', s)

def folder(arm, back):
    b = '-back' if back else ''
    return os.path.join(A, f'i144-f5b-irithyll-orig{b}' if arm == 'orig' else f'{P}-irithyll-{arm}{b}')

def stats(run):
    c = read_client(run) if has_client(run) else None   # D-0337: a borderless run whose client fills the shot from (0, 0) at 1920 x 1080, or the earlier layout; any other refused
    if has_client(run) and not (c and all(c['client'][k] == n for k, n in (('x', 0), ('y', 0), ('width', 1920), ('height', 1080))) and c['screen']['x'] == 0 and c['screen']['y'] == 0):
        refuse_client_run(run, 'Make-I144IrithyllSplit.py')
    H = np.stack([np.asarray(Image.open(os.path.join(run, f'hold-{i}.png')).convert('RGB'), dtype=np.float64) for i in (1, 2, 3)])
    assert H.shape[1:3] == (1080, 1920), (run, H.shape)
    m = H.mean(axis=0); L = 0.2126 * m[..., 0] + 0.7152 * m[..., 1] + 0.0722 * m[..., 2]
    return dict(whole=round(float(L.mean()), 2), upper=round(float(L[:540].mean()), 2), lower=round(float(L[540:].mean()), 2))

table = {}
for back in (False, True):
    view = 'back' if back else 'front'
    table[view] = {arm: stats(folder(arm, back)) for arm, _ in arms}
    img = Image.new('RGB', (1920, 70 + 540 * 3), (20, 20, 20)); d = ImageDraw.Draw(img)
    d.text((20, 12), f'Irithyll, vue {"arrière" if back else "avant"} (hold 2)', font=font(44), fill=(255, 255, 255))
    for i, (arm, label) in enumerate(arms):
        im = Image.open(os.path.join(folder(arm, back), 'hold-2.png')).convert('RGB').resize((960, 540), Image.LANCZOS)
        x, y = (i % 2) * 960, 70 + (i // 2) * 540; img.paste(im, (x, y))
        s = table[view][arm]; text = f'{label}  Y {s["whole"]:.1f} (haut {s["upper"]:.1f}, bas {s["lower"]:.1f})'
        bb = d.textbbox((x + 10, y + 8), text, font=font(24)); d.rectangle((bb[0] - 6, bb[1] - 4, bb[2] + 6, bb[3] + 4), fill=(0, 0, 0))
        d.text((x + 10, y + 8), text, font=font(24), fill=(255, 255, 255))
    img.save(os.path.join(O, f'sheet-irithyll-split-{view}.jpg'), quality=90)
json.dump(table, open(os.path.join(O, 'irithyll-luma.json'), 'w', encoding='utf-8'), indent=1)
for view, rows in table.items():
    for arm, s in rows.items(): print(view, arm, s['whole'], s['upper'], s['lower'])
