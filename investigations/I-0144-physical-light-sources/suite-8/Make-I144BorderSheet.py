"""I-0144 12.1 suite 8 (part border): the place level's fade at the Road's border, from Run-AlphaCast -VideoKeys films (keys.mp4).

Each run teleports twice (the Road's bonfire to the Undead Settlement's start, then back): each teleport is a cut in the film, found as
the frame whose YDIF (signalstats' mean absolute difference from the previous frame) is the largest, then the largest at least 5 s from
the first; the earlier is the first teleport. Frames are taken at fixed offsets after each cut and set side by side, one row a run and a
cut, so the two arms read at the same moments (builds s8a to s8d: the fade the default, rt-fog-mist-step the step; since suite 8's
final review the step the default again, rt-fog-mist-fade the fade); each frame's whole-frame YAVG is printed on it.
Writes <out>/border-<cut>.jpg (one sheet a cut), <out>/border-curves.tsv (t, YAVG, YDIF a run) and prints the cuts' times.

With --one (part border2: a single teleport, no way back) the one cut is the largest YDIF and one sheet border-to-settlement.jpg is written.

Usage: python -I Make-I144BorderSheet.py [--one] <out dir> <run folder> [<run folder> ...]
"""
import os, re, subprocess, sys
from PIL import Image, ImageDraw

OFFSETS = [-0.5, 0.25, 0.5, 1.0, 1.5, 2.0, 2.5, 3.0, 4.0, 6.0]   # seconds after the cut (the fade is 3 s)
WIDTH = 384

def curves(film):
    r = subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-i', film, '-vf',
                        'signalstats,metadata=print:file=-', '-f', 'null', '-'], capture_output=True, text=True, check=True)
    rows, t = [], None
    for line in r.stdout.splitlines():
        m = re.search(r'pts_time:([0-9.]+)', line)
        if m: t = float(m.group(1)); rows.append([t, None, None]); continue
        m = re.match(r'lavfi\.signalstats\.(YAVG|YDIF)=([0-9.]+)', line)
        if m and rows: rows[-1][1 if m.group(1) == 'YAVG' else 2] = float(m.group(2))
    return [r for r in rows if r[1] is not None and r[2] is not None]

def frame(film, t, path):
    subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-y', '-ss', f'{max(t, 0):.3f}', '-i', film, '-frames:v', '1',
                    '-vf', f'scale={WIDTH}:-1', path], check=True)
    return Image.open(path).convert('RGB')

def main():
    args = sys.argv[1:]
    one = bool(args) and args[0] == '--one'
    if one: args = args[1:]
    out, runs = args[0], args[1:]
    os.makedirs(out, exist_ok=True)
    cuts_of, curve_of = {}, {}
    for folder in runs:
        film = os.path.join(folder, 'keys.mp4')
        rows = curves(film); curve_of[folder] = rows
        first = max(rows[1:], key=lambda r: r[2])
        second = first if one else max((r for r in rows[1:] if abs(r[0] - first[0]) >= 5.0), key=lambda r: r[2])
        cuts = [first[0]] if one else sorted([first[0], second[0]])
        cuts_of[folder] = cuts
        print(os.path.basename(folder), 'cuts at', ' '.join(f'{c:.2f}s' for c in cuts), 'YDIF', f'{first[2]:.1f}', f'{second[2]:.1f}', 'film', f'{rows[-1][0]:.1f}s')
    with open(os.path.join(out, 'border-curves.tsv'), 'w', encoding='utf-8') as f:
        f.write('run\tt\tYAVG\tYDIF\n')
        for folder, rows in curve_of.items():
            for t, y, d in rows: f.write(f'{os.path.basename(folder)}\t{t:.3f}\t{y:.2f}\t{d:.2f}\n')
    for k, name in enumerate(['to-settlement'] if one else ['to-settlement', 'to-road']):
        tiles = []
        for folder in runs:
            film = os.path.join(folder, 'keys.mp4'); rows = curve_of[folder]
            row = []
            for dt in OFFSETS:
                t = cuts_of[folder][k] + dt
                im = frame(film, t, os.path.join(out, f'_{os.path.basename(folder)}-{k}-{dt:+.2f}.png'))
                near = min(rows, key=lambda r: abs(r[0] - t))
                ImageDraw.Draw(im).text((4, 2), f'{os.path.basename(folder)[-10:]} {dt:+.2f}s Y{near[1]:.1f}', fill='yellow')
                row.append(im)
            tiles.append(row)
        h = tiles[0][0].height
        sheet = Image.new('RGB', (WIDTH * len(OFFSETS), h * len(tiles)))
        for i, row in enumerate(tiles):
            for j, im in enumerate(row): sheet.paste(im, (j * WIDTH, i * h))
        sheet.save(os.path.join(out, f'border-{name}.jpg'), quality=90)
    for p in os.listdir(out):
        if p.startswith('_') and p.endswith('.png'): os.remove(os.path.join(out, p))

if __name__ == '__main__':
    main()
