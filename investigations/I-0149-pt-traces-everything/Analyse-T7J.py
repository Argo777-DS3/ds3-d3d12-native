# I-0149 T7a, block S's bright blots (RESULT-08-T7: near ash flakes, larger in the medium's arms?) counted in block J's stills at m30
# (pt and ptmed, two repeats each, the same slot and build). Each world picture (world-<frame>.rgba, 1920x1080) is cut in 20-pixel
# blocks of luma; a block is a blot where the run rises above the largest of the other three runs at that frame by more than --rise (of 255),
# close to RESULT-08-T7's method on block S (each arm has three comparators; here one of them the same arm's other repeat, so a blot the medium
# draws in both repeats at one block would hide: each run is also printed against the other arm's runs alone). Frames: 1800 to 3000 by
# default, block S's stills (1500 the load's fade; 3300 and 3600 exist in 120 s runs, give them with --frames).
# Prints per run and frame the blots and the largest rise with its block, then per arm the blots over its pictures, both ways.
# Usage: python Analyse-T7J.py --root <I-0066 artifacts> --tag <label part, e.g. t7jd1> [--rise 30] [--frames 1800,2100,2400,2700,3000]
import argparse, os
import numpy as np

def blocks(path):
    a = np.fromfile(path, dtype=np.uint8).reshape(1080, 1920, 4)[:, :, :3].astype(np.float32) @ np.array([0.2126, 0.7152, 0.0722], np.float32)
    return a.reshape(54, 20, 96, 20).mean(axis=(1, 3))

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--root', required=True); ap.add_argument('--tag', required=True)
    ap.add_argument('--rise', type=float, default=30); ap.add_argument('--frames', default='1800,2100,2400,2700,3000')
    a = ap.parse_args()
    runs = [f'i149-{a.tag}r{r}-{arm}-m30-gi' for arm in ('pt', 'ptmed') for r in (1, 2)]
    total = {}
    for f in a.frames.split(','):
        pics = {r: blocks(os.path.join(a.root, r, f'world-{f}.rgba')) for r in runs if os.path.exists(os.path.join(a.root, r, f'world-{f}.rgba'))}
        if len(pics) < 3: print(f, 'fewer than three pictures'); continue
        for r, v in pics.items():
            d = v - np.max(np.stack([u for q, u in pics.items() if q != r]), axis=0); n = int((d > a.rise).sum()); i = np.unravel_index(np.argmax(d), d.shape)
            arm = r.split('-')[2]; total.setdefault(arm, [0, 0, 0]); total[arm][0] += n; total[arm][2] += 1
            other = [u for q, u in pics.items() if q.split('-')[2] != r.split('-')[2]]
            n2 = int((v - np.max(np.stack(other), axis=0) > a.rise).sum()) if other else -1
            total[arm][1] += max(n2, 0)
            print(f'{f} {r}: {n} blots, largest +{d.max():.1f} at ({i[1] * 20}, {i[0] * 20}); against the other arm alone {n2}')
    for arm, (n, n2, pictures) in total.items(): print(f'{arm}: {n} blots over {pictures} pictures; {n2} against the other arm alone')

if __name__ == '__main__': main()
