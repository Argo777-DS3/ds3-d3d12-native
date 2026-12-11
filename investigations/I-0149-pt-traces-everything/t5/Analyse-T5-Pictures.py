"""I-0149 T5's picture readings (RESULT « T5 », its reviews at the merge).

1. The flag off against main (the final review's M6): blocks EG (the branch's module, `rtgpu`, `ptgpu`, rt-effects absent) and EGB
   (main's module, the same arms), the High Wall's bonfire (m30), 1920x1080, the same still camera. For display pictures 2100 to 3600
   of each pair of runs: the mean absolute difference on 255 over the RGB channels and the share of pixels whose largest channel
   differs by more than 8; the pairs: main against the branch (repeat 1 with 1, 2 with 2) and each module's two repeats (the noise).
2. The witness's streak box (the final review's M2): the mean of the display pictures 1800 to 3600 of a run inside the box x 500..639,
   y 840..999 (the puddle under the bonfire's flame, `t5/sheets/sheet-e-bonfire-pt.png`) and over the whole picture.

Usage: python -I Analyse-T5-Pictures.py <evidence/I-0066/artifacts> <output.txt>
"""
import glob
import os
import sys

import numpy as np

W, H = 1920, 1080
BOX = (slice(840, 1000), slice(500, 640))   # rows y 840..999, columns x 500..639


def picture(run, frame):
    return np.fromfile(os.path.join(run, f'world-{frame}-display.rgba'), np.uint8).reshape(H, W, 4)[:, :, :3].astype(np.int16)


def frames(run, first):
    out = []
    for f in glob.glob(os.path.join(run, 'world-*-display.rgba')):
        n = int(os.path.basename(f).split('-')[1])
        if n >= first:
            out.append(n)
    return sorted(out)


def main():
    root, output = sys.argv[1], sys.argv[2]
    lines = []
    lines.append('1. The flag off against main: mean |difference| on 255 / share of pixels over 8, display pictures 2100..3600')
    for level in ('rt', 'pt'):
        pairs = [(f'egbr1-{level}gpu', f'egr1-{level}gpu', 'main r1 vs branch r1'), (f'egbr2-{level}gpu', f'egr2-{level}gpu', 'main r2 vs branch r2'),
                 (f'egbr1-{level}gpu', f'egbr2-{level}gpu', 'main r1 vs main r2'), (f'egr1-{level}gpu', f'egr2-{level}gpu', 'branch r1 vs branch r2')]
        for a, b, label in pairs:
            ra, rb = os.path.join(root, f'i149-t5{a}-m30-gi'), os.path.join(root, f'i149-t5{b}-m30-gi')
            cells = []
            for n in range(2100, 3601, 300):
                d = np.abs(picture(ra, n) - picture(rb, n))
                cells.append(f'{n}: {d.mean():.2f}/{(d.max(axis=2) > 8).mean() * 100:.1f}%')
            lines.append(f'  {level.upper()} {label}: ' + ', '.join(cells))
    lines.append('2. The streak box (x 500..639, y 840..999) and the whole picture, mean of the display pictures 1800..3600')
    for run in ('er1-pt', 'ebr1-pteff', 'evr1-ptwit', 'eer1-pteff', 'ever1-ptwit', 'er1-rt', 'ebr1-rteff', 'evr1-rtwit', 'ever1-rtwit'):
        path = os.path.join(root, f'i149-t5{run}-m30-gi')
        ns = frames(path, 1800)
        if not ns:
            lines.append(f'  {run}: no pictures')
            continue
        box = np.mean([picture(path, n)[BOX].mean() for n in ns])
        whole = np.mean([picture(path, n).mean() for n in ns])
        lines.append(f'  {run}: {len(ns)} pictures, box {box:.1f}, whole {whole:.1f}')
    with open(output, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')
    print('\n'.join(lines))


if __name__ == '__main__':
    main()
