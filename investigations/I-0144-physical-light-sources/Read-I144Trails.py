"""I-0144 12.1 suite 11: the grains' trails in a run's hold film. 15 fps from hold.mp4 between --from and --to seconds (3 and 7 by default),
the luma of each frame, then per pixel max over time minus median over time; the pixels above 8 counted twice: at the film's own size (the
grains' 0.7 px kept; the column `above8`, its thirds left/centre/right beside it) and with every frame first scaled to 960x540 (`above8_540`,
the counts RESULT-09 gives for runs i144-fg13 and fg14: this script gives their 144 502 and 152 750 at the library; fg12's 935 997 was read at
the film's size over another window: `above8` gives 920 841 over 3 to 7 s). The trails image clip((max - median) * 4) at the film's size goes
to trails-<run>.png. Moving things count too (grains, flames, embers, characters): a grains-off control at the same point tells them apart.
Usage: python -I Read-I144Trails.py <out folder> <run folder> [<run folder> ...] [--from 3] [--to 7]
Prints one TSV row per run; writes <out>/trails.tsv. Refuses, before any work, an existing trails.tsv or trails PNG, two runs of one name, a
window not ending after it starts, a film missing, unreadable or shorter than the window; writes nothing until every run is read."""
import os, subprocess, sys
import numpy as np
from PIL import Image

FFMPEG, FFPROBE = 'ffmpeg', 'ffprobe'
HIDDEN = getattr(subprocess, 'CREATE_NO_WINDOW', 0)   # D-0199: no console window
TAB, NL = chr(9), chr(10)

def probe(film):
    out = subprocess.run([FFPROBE, '-v', 'error', '-select_streams', 'v:0', '-show_entries', 'stream=width,height:format=duration', '-of', 'default=nw=1', film],
                         capture_output=True, text=True, check=True, creationflags=HIDDEN).stdout
    fields = dict(line.split('=', 1) for line in out.split() if '=' in line)
    return int(fields['width']), int(fields['height']), float(fields['duration'])

def frames(film, start, length, size):
    w, h = size
    raw = subprocess.run([FFMPEG, '-v', 'error', '-ss', str(start), '-t', str(length), '-i', film, '-vf', f'fps=15,scale={w}:{h},format=gray', '-f', 'rawvideo', '-'],
                         capture_output=True, check=True, creationflags=HIDDEN).stdout
    n = len(raw) // (w * h)
    if n < 10:
        raise SystemExit(f'{film}: {n} frames only')
    return np.frombuffer(raw[:n * w * h], dtype=np.uint8).reshape(n, h, w)

def hot(stack):
    diff = stack.max(axis=0).astype(np.float32) - np.median(stack, axis=0)
    return diff, diff > 8

def main(argv):
    start, stop, args = 3.0, 7.0, []
    i = 0
    while i < len(argv):
        if argv[i] == '--from':
            start = float(argv[i + 1]); i += 2
        elif argv[i] == '--to':
            stop = float(argv[i + 1]); i += 2
        else:
            args.append(argv[i]); i += 1
    if len(args) < 2:
        raise SystemExit(__doc__)
    if not stop > start >= 0:
        raise SystemExit('--to must end after --from')
    out, runs = args[0], args[1:]
    names = [os.path.basename(os.path.normpath(r)) for r in runs]
    if len(set(names)) != len(names):
        raise SystemExit('two runs of one name')
    table = os.path.join(out, 'trails.tsv')
    if any(os.path.exists(t) for t in [table] + [os.path.join(out, f'trails-{n}.png') for n in names]):
        raise SystemExit(f'{out} already holds a trails.tsv or a trails PNG of these runs')
    sizes = []
    for r in runs:
        film = os.path.join(r, 'hold.mp4')
        if not os.path.isfile(film):
            raise SystemExit(f'{r}: no hold.mp4')
        w, h, duration = probe(film)
        if duration < stop:
            raise SystemExit(f'{film}: {duration:.1f} s, shorter than the window')
        sizes.append((w, h))
    rows, images = [TAB.join(['run', 'frames', 'above8', 'left', 'centre', 'right', 'above8_540', 'mean_luma'])], []
    for run, name, size in zip(runs, names, sizes):
        film = os.path.join(run, 'hold.mp4')
        f = frames(film, start, stop - start, size)
        diff, h = hot(f)
        third = h.shape[1] // 3
        _, h540 = hot(frames(film, start, stop - start, (960, 540)))
        rows.append(TAB.join([name, str(len(f)), str(int(h.sum())), str(int(h[:, :third].sum())), str(int(h[:, third:2 * third].sum())),
                              str(int(h[:, 2 * third:].sum())), str(int(h540.sum())), f'{f.mean():.1f}']))
        print(rows[-1])
        images.append((name, np.clip(diff * 4, 0, 255).astype(np.uint8)))
    os.makedirs(out, exist_ok=True)
    for name, image in images:
        Image.fromarray(image).save(os.path.join(out, f'trails-{name}.png'))
    with open(table, 'w', encoding='utf-8', newline=NL) as fh:
        fh.write(NL.join(rows) + NL)

if __name__ == '__main__':
    main(sys.argv[1:])
