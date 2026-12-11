"""I-0144 12.1 (D-0339; Thomas 2026-12-05 17:29/17:30: the far castle veiled at the High Wall, the Road's first view): the arms of the far
veil's series beside the original, per Run-I139Tour row (veil-far-rows.txt): the original (<orig prefix>-<row>-orig), then each native arm
(<prefix>-<row>-nat). Every run borderless (D-0337): its client by scripts/Get-RunClient.ps1 (client.json against client-start.json, in the
shot's coordinates) must be the whole 1920x1080 shot from 0,0, and its shots 1920x1080; a run of the window layout, or another client, is refused.

Per view (arrive, sweep-<i>-1) and run: in the picture's upper half (the far ground and sky over the character), Rec. 709 luma (8-bit) mean,
its 5th percentile (the black level a veil lifts) and the local contrast (the mean of 16x16 blocks' standard deviations, rows 0 to 527); in the far boxes (FAR below) the
mean R, G, B and luma. Writes <out>/far-veil.tsv, <out>/far-boxes.tsv and <out>/sheet-far-<row>.jpg (one row a view, one column a run, each 640x360, its label above).

Usage: python -I Make-I144FarVeil.py <runs folder> <out> <orig prefix> <row,row> <arm label=prefix> [<arm label=prefix> ...]
"""
import json, os, subprocess, sys
import numpy as np
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..', 'scripts'))
from client_box import has_client
REPO = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', '..')

def client(run):
    """The run's client in its shots (Get-RunClient, as Make-I144LavaSheet; the third step review's L4), required at 0,0 1920x1080."""
    if not has_client(run): sys.exit(f'{run}: a run of the window layout before D-0337: this reader takes the whole shot as the client')
    # The paths through the environment, not in the command string (the fourth step review's L5: an apostrophe in a path).
    env = dict(os.environ, I144_RUN_CLIENT=os.path.join(REPO, 'scripts', 'Get-RunClient.ps1'), I144_RUN=run)
    p = subprocess.run(['pwsh', '-NoProfile', '-Command', '& $env:I144_RUN_CLIENT -Run $env:I144_RUN | ConvertTo-Json -Compress'],
                       capture_output=True, text=True, env=env, creationflags=subprocess.CREATE_NO_WINDOW)   # D-0199: hidden
    if p.returncode: sys.exit(f'{run}: Get-RunClient refused: {p.stderr.strip() or p.stdout.strip()}')
    c = json.loads(p.stdout)
    # The client in the shot, the whole client and the render all 1920x1080 at 0,0 (the fourth step review's M1: a client cut by the picture's edge or a render of another size refused).
    if (c['x'], c['y'], c['width'], c['height'], c['client_width'], c['client_height'], c['render_width'], c['render_height']) != (0, 0, 1920, 1080, 1920, 1080, 1920, 1080):
        sys.exit(f'{run}: client {c}: not a borderless 1920x1080 client at 0,0 drawn at 1920x1080')
    return c

A, O, OP, rows = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4].split(',')
arms = [('original', f'{OP}', 'orig')] + [(a.split('=', 1)[0], a.split('=', 1)[1], 'nat') for a in sys.argv[5:]]
views = ['arrive', 'sweep-1-1', 'sweep-2-1', 'sweep-3-1', 'sweep-4-1']
# The far boxes (row, view): (x0, y0, x1, y1) in the 1920x1080 client, picked on i144-s4e's and i144-fv1's shots: the Road's gap behind
# the tree (the castle seen through it), the High Wall's castle beyond the turret and beyond the arch. Their mean R, G, B and luma.
FAR = {('road', 'arrive'): (900, 60, 1260, 450), ('highwall', 'sweep-4-1'): (330, 100, 1000, 480), ('highwall', 'sweep-3-1'): (1100, 120, 1700, 420)}
boxes = ['row\tview\tarm\tR\tG\tB\tluma']
os.makedirs(O, exist_ok=True)

def luma(im):
    a = np.asarray(im.convert('RGB'), dtype=np.float64)
    return 0.2126 * a[..., 0] + 0.7152 * a[..., 1] + 0.0722 * a[..., 2]

out = ['row\tview\tarm\tmean_upper\tp5_upper\tcontrast_upper\tmean_whole']
for row in rows:
    W, H = 640, 360; pad = 18
    sheet = Image.new('RGB', (W * len(arms), (H + pad) * len(views)), 'black'); d = ImageDraw.Draw(sheet)
    for j, (label, prefix, mode) in enumerate(arms):
        run = os.path.join(A, f'{prefix}-{row}-{mode}')
        checked = False
        for i, v in enumerate(views):
            f = os.path.join(run, f'{v}.png')
            d.text((j * W + 4, i * (H + pad) + 3), f'{row} {v} {label}', fill='yellow')
            if not os.path.exists(f):
                out.append(f'{row}\t{v}\t{label}\tmissing\t\t\t'); continue
            im = Image.open(f)
            if not checked: client(run); checked = True   # once a run (the second step review's M3, the third's L4)
            if im.size != (1920, 1080): sys.exit(f'{f}: {im.size}: not a 1920x1080 shot')
            y = luma(im); up = y[:540]
            b = up[:528, :].reshape(528 // 16, 16, 1920 // 16, 16).std(axis=(1, 3)).mean()
            if (row, v) in FAR:
                x0, y0, x1, y1 = FAR[(row, v)]; c = np.asarray(im.convert('RGB'), dtype=np.float64)[y0:y1, x0:x1].reshape(-1, 3).mean(axis=0)
                boxes.append(f'{row}\t{v}\t{label}\t{c[0]:.1f}\t{c[1]:.1f}\t{c[2]:.1f}\t{0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2]:.1f}')
            out.append(f'{row}\t{v}\t{label}\t{up.mean():.1f}\t{np.percentile(up, 5):.1f}\t{b:.2f}\t{y.mean():.1f}')
            sheet.paste(im.convert('RGB').resize((W, H)), (j * W, i * (H + pad) + pad))
    sheet.save(os.path.join(O, f'sheet-far-{row}.jpg'), quality=90)
open(os.path.join(O, 'far-veil.tsv'), 'w', encoding='utf-8', newline='').write('\n'.join(out) + '\n')
open(os.path.join(O, 'far-boxes.tsv'), 'w', encoding='utf-8', newline='').write('\n'.join(boxes) + '\n')
print('\n'.join(boxes))
