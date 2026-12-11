# I-0144 12.1 (the lava's views, step 4's sky before the eclipse): the look sweep of one or more runs side by side (Run-I144Fog parts
# lavaviews and noeclipse: -LookSweep "12,120,2", sweep-<i>-<s>.png; every run's LookSweep must agree, the fifth step review's M2), one column a run, one row a step, each step's last shot cropped to
# its run's client (D-0337: scripts/Get-RunClient.ps1, hidden; a run of the earlier window layout or a cut client refused; the runs'
# clients and render sizes must agree), its Rec. 709 luma (8-bit) whole and in its lower half on the tile and in <out>/<name>.json.
# Usage: python -I Make-I144SweepSheet.py <out folder> <name> <run> [<run> ...]   (runs as folders or names under evidence/I-0066/artifacts)
import json, os, subprocess, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont
REPO = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..')
sys.path.insert(0, os.path.join(REPO, 'scripts'))
from client_box import has_client
O = sys.argv[1].rstrip('/\\') + '/'; NAME = sys.argv[2]
runs = [r if os.path.isdir(r) else os.path.join(REPO, 'evidence', 'I-0066', 'artifacts', r) for r in sys.argv[3:]]
for ext in ('.jpg', '.json'):   # the sixth step review's L5 (the seventh's L2: before any refusal): a refused rerun leaves no older sheet behind
    if os.path.exists(O + NAME + ext): os.remove(O + NAME + ext)
if not runs: sys.exit('no run given')

def client(run):
    if os.path.exists(f'{run}/chain-refused.txt'): sys.exit(f'{run}: refused by its runner\'s chain (chain-refused.txt: {open(f"{run}/chain-refused.txt", encoding="utf-8-sig").read().strip()})')   # the seventh step review's L4
    if not os.path.exists(f'{run}/alphacast-args.json'): sys.exit(f'{run}: no alphacast-args.json (a run killed before its end)')   # L4: before the layout
    sweep = json.load(open(f'{run}/alphacast-args.json', encoding='utf-8-sig')).get('LookSweep')
    if not has_client(run): sys.exit(f'{run}: a run of the window layout before D-0337: this reader crops by the client')
    p = subprocess.run(['pwsh', '-NoProfile', '-Command', f"& '{REPO}/scripts/Get-RunClient.ps1' -Run '{run}' | ConvertTo-Json -Compress"],
                       capture_output=True, text=True, creationflags=subprocess.CREATE_NO_WINDOW)   # D-0199: hidden
    if p.returncode: sys.exit(f'{run}: Get-RunClient refused: {p.stderr.strip() or p.stdout.strip()}')   # the fifth step review's L5
    c = json.loads(p.stdout); c['sweep'] = sweep
    if c['width'] < c['render_width'] or c['height'] < c['render_height']:
        sys.exit(f'{run}: its client {c["width"]}x{c["height"]} is cut (render {c["render_width"]}x{c["render_height"]})')
    return c

box = {r: client(r) for r in runs}
if len({(c['width'], c['height'], c['render_width'], c['render_height']) for c in box.values()}) != 1: sys.exit(f'the runs\' clients or render sizes differ: {box}')
if len({c['sweep'] for c in box.values()}) != 1 or not box[runs[0]]['sweep']: sys.exit(f'the runs\' look sweeps differ or are missing: { {os.path.basename(r): c["sweep"] for r, c in box.items()} }')
def last(run, i):
    shots = sorted((int(n.split('-')[2].split('.')[0]), n) for n in os.listdir(run) if n.startswith(f'sweep-{i}-') and n.endswith('.png'))
    return os.path.join(run, shots[-1][1]) if shots else None
# The sixth step review's L2: the steps asked (the sweep's n), a step without its settled shot (the last of its `seconds`) marked.
sw = box[runs[0]]['sweep'].split(','); steps = list(range(1, int(sw[0]) + 1)); settled = int(sw[2])
if not steps: sys.exit(f'the sweep {box[runs[0]]["sweep"]} asks no step')
c0 = box[runs[0]]; tw = 480; th = round(tw * c0['height'] / c0['width'])
f = ImageFont.truetype('C:/Windows/Fonts/arial.ttf', 15)
img = Image.new('RGB', (len(runs) * tw, 30 + len(steps) * (th + 4)), (20, 20, 20)); d = ImageDraw.Draw(img)
d.text((6, 6), f'{NAME} : balayage {c0["sweep"]}', font=f, fill=(255, 255, 255))   # L5: short, n,dx,seconds[,dy]
out = {}
for r, i in enumerate(steps):
    for k, run in enumerate(runs):
        p = last(run, i); name = os.path.basename(run.rstrip('/\\'))
        if not p:   # the fifth step review's L6: a short sweep shows
            out[f'{name}-{i}'] = None; d.text((k * tw + 6, 30 + r * (th + 4) + 4), f'{name}, pas {i}: manquant', font=f, fill=(255, 80, 80)); continue
        if int(os.path.basename(p).split('-')[2].split('.')[0]) < settled:   # L2: only an early shot of the step
            out[f'{name}-{i}'] = None; d.text((k * tw + 6, 30 + r * (th + 4) + 4), f'{name}, pas {i}: plan pose manquant', font=f, fill=(255, 80, 80)); continue
        c = box[run]; im = Image.open(p).convert('RGB').crop((c['x'], c['y'], c['x'] + c['width'], c['y'] + c['height']))
        a = np.asarray(im, dtype=np.float64); y = 0.2126 * a[..., 0] + 0.7152 * a[..., 1] + 0.0722 * a[..., 2]
        out[f'{name}-{i}'] = {'shot': os.path.basename(p), 'whole': round(float(y.mean()), 1), 'lower': round(float(y[y.shape[0] // 2:].mean()), 1)}
        img.paste(im.resize((tw, th), Image.LANCZOS), (k * tw, 30 + r * (th + 4)))
        d.text((k * tw + 6, 30 + r * (th + 4) + 4), f'{name}, pas {i}: {out[f"{name}-{i}"]["whole"]}', font=f, fill=(255, 255, 0))
os.makedirs(O, exist_ok=True)
img.save(O + NAME + '.jpg', quality=90)
json.dump(out, open(O + NAME + '.json', 'w'), indent=1)
print(O + NAME + '.jpg', len(steps), 'steps', len(runs), 'runs')
