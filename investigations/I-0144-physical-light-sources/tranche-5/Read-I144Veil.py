"""I-0144 5c.3: the veil series' pictures read (luma means, differences between pairs, amplified difference pictures, sheets,
the top third's mean colour of the sky views). python Read-I144Veil.py [prefix]; hold 3's still, the client area (8, 31)-(1920, 1080);
the top third (8, 31)-(1920, 380). Writes evidence/I-0144/artifacts/tranche-5/veil-v1/."""
import json, os, subprocess, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'scripts'))
from client_box import refuse_client_run
import numpy as np
from PIL import Image

A = r'C:\Users\User\Desktop\DS3_evidences\I-0066\artifacts'
OUT = r'C:\Users\User\Desktop\DS3_evidences\I-0144\artifacts\tranche-5\veil-v1'
SHEET = r'C:\Users\User\Desktop\DS3 Decompilation\.claude\worktrees\frosty-lichterman-6d54f4\investigations\I-0144-physical-light-sources\Make-I144Sheet.py'
CROP = (8, 31, 8 + 1912, 31 + 1049)
os.makedirs(OUT, exist_ok=True)


def pic(run, shot):
    refuse_client_run(os.path.join(A, run), 'Read-I144Veil.py')
    return os.path.join(A, run, f'hold-{shot}.png')


def load(run, shot):
    im = Image.open(pic(run, shot)).convert('RGB').crop(CROP)
    return np.asarray(im).astype(np.float32)


def luma(x):
    return 0.2126 * x[..., 0] + 0.7152 * x[..., 1] + 0.0722 * x[..., 2]


def diff(ra, rb, shot, name):
    a, b = load(ra, shot), load(rb, shot)
    d = np.abs(luma(a) - luma(b))
    top = d[: d.shape[0] // 3]
    img = np.clip(np.abs(a - b) * 4, 0, 255).astype(np.uint8)
    p = os.path.join(OUT, name + '.png')
    full = Image.open(pic(ra, shot)).convert('RGB'); full.paste(Image.fromarray(img), (CROP[0], CROP[1])); full.save(p)
    return {'a': ra, 'b': rb, 'shot': shot, 'mean_abs_luma': round(float(d.mean()), 3), 'top_third_mean_abs_luma': round(float(top.mean()), 3),
            'share_gt8': round(float((d > 8).mean()), 4), 'luma_a': round(float(luma(a).mean()), 2), 'luma_b': round(float(luma(b).mean()), 2), 'picture': p}


def main():
    pre = sys.argv[1] if len(sys.argv) > 1 else 'i144-v1'
    shot = 3
    rows = []
    views = [('highwall', ''), ('highwall', '-back'), ('irithyll', ''), ('irithyll', '-back')]
    for place, back in views:
        r = lambda t: f'{pre}-{place}-{t}{back}'
        rows.append(diff(r('fog'), r('fogvs'), shot, f'{place}{back}-fogvs-minus-fog'))
        rows.append(diff(r('orig'), r('fog'), shot, f'{place}{back}-fog-minus-orig'))
        rows.append(diff(r('orig'), r('fogvs'), shot, f'{place}{back}-fogvs-minus-orig'))
    for place in ('farron', 'firelink', 'irithyll'):
        r = lambda t: f'{pre}-{place}-{t}'
        rows.append(diff(r('fog'), r('fogvw'), shot, f'{place}-fogvw-minus-fog'))
    rows.append(diff(f'{pre}-irithyll-fog', f'{pre}-irithyll-fogvb', shot, 'irithyll-fogvb-minus-fog'))
    # M3: the default against the same views' runs of builds before 5c.3, and the spread of two such runs.
    refs = [('highwall', f'{pre}-highwall-fog', 'i144-cv1-highwall-fog'), ('highwall spread', 'i144-fw1-highwall-fog', 'i144-cv1-highwall-fog'),
            ('firelink', f'{pre}-firelink-fog', 'i144-cv1-firelink-fog'), ('firelink spread', 'i144-fw1-firelink-fog', 'i144-cv1-firelink-fog'),
            ('irithyll', f'{pre}-irithyll-fog', 'i144-sp4-irithyll-fog'), ('irithyll spread', 'i144-sk3-irithyll-fog', 'i144-sp4-irithyll-fog'),
            ('farron', f'{pre}-farron-fog', 'i144-sp4-farron-fog'), ('irithyll back', f'{pre}-irithyll-fog-back', 'i144-f5b-irithyll-fog-back')]
    m3 = []
    for name, a, b in refs:
        if os.path.exists(pic(a, shot)) and os.path.exists(pic(b, shot)):
            x = diff(b, a, shot, 'm3-' + name.replace(' ', '-'))
            x['view'] = name
            m3.append(x)
    json.dump({'pairs': rows, 'm3': m3}, open(os.path.join(OUT, 'read.json'), 'w'), indent=1)
    for x in rows + m3:
        print(x.get('view', ''), os.path.basename(x['picture']), x['mean_abs_luma'], x['top_third_mean_abs_luma'], x['share_gt8'], x['luma_a'], x['luma_b'])
    # sheets: per sky view orig | fog | fogvs | x4 difference; the water: fog | fogvw | x4 difference per place.
    crop = '1912:1048:8:31'
    cells = []
    for place, back in views:
        r = lambda t: f'{pre}-{place}-{t}{back}'
        cells += [f'{place}{back} original|{pic(r("orig"), shot)}|{crop}', f'{place}{back} default|{pic(r("fog"), shot)}|{crop}',
                  f'{place}{back} sky veil|{pic(r("fogvs"), shot)}|{crop}', f'sky veil minus default x4|{os.path.join(OUT, place + back + "-fogvs-minus-fog.png")}|{crop}']
    subprocess.run([sys.executable, SHEET, '--out', os.path.join(OUT, 'veil-sky-sheet.png'), '--cols', '4', '--tile', '640'] + sum([['--cell', c] for c in cells], []), check=True)
    cells = []
    for place in ('farron', 'firelink', 'irithyll'):
        r = lambda t: f'{pre}-{place}-{t}'
        cells += [f'{place} original|{pic(r("orig"), shot)}|{crop}' if os.path.exists(pic(r('orig'), shot)) else f'{place} both veils|{pic(r("fogvb"), shot)}|{crop}',
                  f'{place} default|{pic(r("fog"), shot)}|{crop}', f'{place} water veil|{pic(r("fogvw"), shot)}|{crop}',
                  f'water veil minus default x4|{os.path.join(OUT, place + "-fogvw-minus-fog.png")}|{crop}']
    subprocess.run([sys.executable, SHEET, '--out', os.path.join(OUT, 'veil-water-sheet.png'), '--cols', '4', '--tile', '640'] + sum([['--cell', c] for c in cells], []), check=True)


def top_third(pre='i144-v1'):
    for place, back in [('highwall', ''), ('highwall', '-back'), ('irithyll', ''), ('irithyll', '-back')]:
        cols = []
        for t in ('orig', 'fog', 'fogvs'):
            x = np.asarray(Image.open(pic(f'{pre}-{place}-{t}{back}', 3)).convert('RGB').crop((8, 31, 1920, 380))).astype(np.float32)
            cols.append(x.reshape(-1, 3).mean(0).round(1).tolist())
        print('top third', place + back, 'original, default, sky veil', cols)


main()
top_third(sys.argv[1] if len(sys.argv) > 1 else 'i144-v1')
