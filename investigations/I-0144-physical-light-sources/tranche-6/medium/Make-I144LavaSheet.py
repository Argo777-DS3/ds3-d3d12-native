# I-0144 12.1 (step 3's left: the lava as a source): Run-I144Fog -Part lava's runs (<prefix>-<place>-<arm>, -<arm>-free, -<arm>-emis4,
# -<arm>-orig; Usage below), the player placed by -Teleport (every arm at the same point and turn, the third step review's M1) and the camera turned by its LookSweepAfter (n steps of dx,
# `seconds` shots a step: after-<i>-<s>.png). Per run and step the settled shot (after-<i>-<seconds>.png) cropped to the run's client (D-0337's layout:
# scripts/Get-RunClient.ps1; a run of the earlier window layout, or a client smaller than its render, refused), its Rec. 709 luma
# (8-bit values) whole and in its lower half (the ground the lava would light), and a sheet: one row a step, the four arms side by side.
# An arm whose folder is missing is left out (the check run alone, -Only <prefix>-<place>-<arm>); the default arm is required. A run
# whose journal does not hold one applied teleport at its -Teleport point (alphacast-args.json, within 1 m) is refused: its shots would be
# the bonfire's (the step review's H1). The module journals no position while it holds the player, so a death in the hold (i144-lv0, both
# modes: YOU DIED, the respawn) leaves the same journal as a live player: a run is read only when <output folder>/seen-alive.txt names it
# (one run name a line, written by the person who looked at its teleported.png and after-<i>-<s>.png; the second step review's H1).
# Usage: python -I Make-I144LavaSheet.py <runs folder> <output folder> <prefix> [<place> [<arm>]]: the runs <prefix>-<place>-<arm>, -<arm>-free,
# -<arm>-emis4, -<arm>-orig; place 'smouldering' and arm 'lava' by default (the first tries), 'demonruins' and 'lava7', 'lava14' or 'lavaroom'
# for the census' points (the runners' step review's M2, 2026-12-05); one output folder a place and arm (its sheet-lava.jpg and
# lava-luma.json are rewritten each time).
import io, json, os, subprocess, sys
import numpy as np
from PIL import Image, ImageDraw, ImageFont
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'scripts'))
from client_box import has_client
REPO = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..')
A = sys.argv[1].rstrip('/\\') + '/'; O = sys.argv[2].rstrip('/\\') + '/'; P = sys.argv[3]
PL = sys.argv[4] if len(sys.argv) > 4 else 'smouldering'; B = sys.argv[5] if len(sys.argv) > 5 else 'lava'
arms = [(B, 'Natif'), (f'{B}-free', 'Natif, lumieres libres coupees'), (f'{B}-emis4', 'Natif, emission x4'), (f'{B}-orig', 'Original')]

for old in ('sheet-lava.jpg', 'lava-luma.json'):   # the sixth step review's L5: a refused rerun leaves no older sheet behind
    if os.path.exists(O + old): os.remove(O + old)

def client(run):
    if os.path.exists(f'{run}/chain-refused.txt'): sys.exit(f'{run}: refused by its runner\'s chain (chain-refused.txt: {open(f"{run}/chain-refused.txt", encoding="utf-8-sig").read().strip()})')   # the seventh step review's L4
    if not os.path.exists(f'{run}/alphacast-args.json'): sys.exit(f'{run}: no alphacast-args.json (a run killed before its end)')   # the sixth step review's L4: before the layout
    if not has_client(run): sys.exit(f'{run}: a run of the window layout before D-0337: this reader crops by the client')
    p = subprocess.run(['pwsh', '-NoProfile', '-Command', f"& '{REPO}/scripts/Get-RunClient.ps1' -Run '{run}' | ConvertTo-Json -Compress"],
                       capture_output=True, text=True, creationflags=subprocess.CREATE_NO_WINDOW)   # D-0199: hidden
    if p.returncode: sys.exit(f'{run}: Get-RunClient refused: {p.stderr.strip() or p.stdout.strip()}')   # the fifth step review's L5
    c = json.loads(p.stdout)
    args = json.load(open(f'{run}/alphacast-args.json', encoding='utf-8-sig'))
    point = [float(v) for v in args['Teleport'].split()[:3]]   # L5: the run's own point
    tp = [json.loads(l) for l in open(f'{run}/startup.jsonl', encoding='utf-8', errors='replace') if '"event":"witness_teleport",' in l]
    if len(tp) != 1 or not tp[0].get('applied') or sum((a - b) ** 2 for a, b in zip(tp[0]['to'], point)) > 1.0:
        sys.exit(f'{run}: not one teleport applied at its point {point} ({tp}): its shots are not the place\'s')
    c['point'] = point; c['turn'] = args.get('LookSweepAfter'); c['save'] = args.get('SaveCopySha256')
    if os.path.basename(run) not in SEEN: sys.exit(f'{run}: not in {O}seen-alive.txt (a death in the hold is not in the journal: look at its shots first)')
    if c['width'] < c['render_width'] or c['height'] < c['render_height']:
        sys.exit(f'{run}: its client {c["width"]}x{c["height"]} is cut (render {c["render_width"]}x{c["render_height"]})')
    return c

SEEN = {l.strip() for l in open(O + 'seen-alive.txt', encoding='utf-8-sig') if l.strip()} if os.path.exists(O + 'seen-alive.txt') else set()
arms = [(a, l) for a, l in arms if os.path.isdir(f'{A}{P}-{PL}-{a}')]
if not arms or arms[0][0] != B: sys.exit(f'{A}{P}-{PL}-{B}: no such run (the default arm is required)')
runs = {a: f'{A}{P}-{PL}-{a}' for a, _ in arms}
box = {a: client(r) for a, r in runs.items()}
if len({(c['width'], c['height'], c['render_width'], c['render_height']) for c in box.values()}) != 1: sys.exit(f'the arms\' clients or render sizes differ: {box}')
p0 = box[B]['point']
if any(sum((a - b) ** 2 for a, b in zip(c['point'], p0)) > 1.0 or c['turn'] != box[B]['turn'] or c['save'] != box[B]['save'] for c in box.values()): sys.exit(f'the arms\' points, turns or saves differ: {box}')
# The seventh step review's M1: the steps asked (LookSweepAfter's n), each step's settled shot (its `seconds`), every gap marked.
tn = (box[B]['turn'] or '').split(',')
if len(tn) < 3 or int(tn[0]) < 1 or int(tn[2]) < 1: sys.exit(f'{runs[B]}: its LookSweepAfter {box[B]["turn"]!r} asks no step or no shot')   # the eighth step review's L3
steps = list(range(1, int(tn[0]) + 1)); settled = int(tn[2]); dx = int(tn[1])
# The eighth step review's M1: Pilot-Game's look (Pilot-Game.ps1, -Action look) moves max(1, [int](|X|/20)) chunks of 20 ([int] rounds half
# to even, as Python's round), nothing for X 0; the sign kept (a left turn negative).
moved = (20 * max(1, round(abs(dx) / 20)) if dx else 0) * (1 if dx >= 0 else -1)
if not any(os.path.exists(f'{r}/after-{i}-{settled}.png') for r in runs.values() for i in steps): sys.exit(f'no arm holds a settled shot (after-<i>-{settled}.png): no sheet')   # L3

def shot(a, i):
    p = f'{runs[a]}/after-{i}-{settled}.png'
    if not os.path.exists(p): return None
    c = box[a]; im = Image.open(p).convert('RGB')
    return im.crop((c['x'], c['y'], c['x'] + c['width'], c['y'] + c['height']))

def luma(im):
    a = np.asarray(im, dtype=np.float64); y = 0.2126 * a[..., 0] + 0.7152 * a[..., 1] + 0.0722 * a[..., 2]
    return round(float(y.mean()), 1), round(float(y[y.shape[0] // 2:].mean()), 1)

font = lambda s: ImageFont.truetype('C:/Windows/Fonts/arial.ttf', s)
tw = 480; th = round(tw * box[B]['height'] / box[B]['width'])
img = Image.new('RGB', (len(arms) * tw, 40 + len(steps) * (th + 4)), (20, 20, 20)); d = ImageDraw.Draw(img)
d.text((10, 8), f'La lave (m38, {p0[0]:.1f} {p0[1]:.1f} {p0[2]:.1f}) : {len(steps)} pas de {moved} unites', font=font(20), fill=(255, 255, 255))
out = {}
for r, i in enumerate(steps):
    for c, (a, label) in enumerate(arms):
        im = shot(a, i); y0 = 40 + r * (th + 4)
        if im is None:   # M1: a gap is named, never a dark tile
            out[f'{a}-{i}'] = None; d.text((c * tw + 6, y0 + 4), f'{label}, pas {i}: plan pose manquant', font=font(15), fill=(255, 80, 80)); continue
        out[f'{a}-{i}'] = dict(zip(('whole', 'lower'), luma(im)))
        img.paste(im.resize((tw, th), Image.LANCZOS), (c * tw, y0))
        d.text((c * tw + 6, y0 + 4), f'{label}, pas {i}', font=font(15), fill=(255, 255, 0))
img.save(O + 'sheet-lava.jpg', quality=92)
json.dump(out, open(O + 'lava-luma.json', 'w'), indent=1)
for k, v in out.items(): print(k, v)
