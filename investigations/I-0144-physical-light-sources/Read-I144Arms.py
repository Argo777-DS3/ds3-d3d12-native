#!/usr/bin/env python3
"""I-0144 12.1 (RESULT-17): a census96 ring's arms against the original, step by step.

For each run folder (the first the reference), the twelve steps' shot 1 (sweep-<k>-1.png): the whole picture's mean luma (PIL's L, of
255, the figure RESULT-15 and -16 use) and the mean of Rec. 709 luminance on the sRGB-decoded picture (linear, x 1000), then each arm's
difference from the first run. The HUD's corners are not masked (the same in every arm).

  python Read-I144Arms.py <orig run> <arm run> [<arm run> ...]
"""
import os, sys
import numpy as np
from PIL import Image


def read(folder, step):
    im = Image.open(os.path.join(folder, f"sweep-{step}-1.png")).convert("RGB")
    l = np.asarray(im.convert("L"), dtype=np.float64).mean()
    c = np.asarray(im, dtype=np.float64) / 255
    c = np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)
    return l, 1000 * (0.2126 * c[..., 0] + 0.7152 * c[..., 1] + 0.0722 * c[..., 2]).mean()


def main():
    runs = sys.argv[1:]
    if len(runs) < 2:
        raise SystemExit(__doc__)
    names = [os.path.basename(r.rstrip("/\\")) for r in runs]
    table = {r: [read(r, k) for k in range(1, 13)] for r in runs}
    print("step\t" + "\t".join(names))
    for k in range(12):
        print(f"{k + 1}\t" + "\t".join(f"{table[r][k][0]:.1f}/{table[r][k][1]:.1f}" for r in runs))
    print("mean\t" + "\t".join(f"{np.mean([v[0] for v in table[r]]):.1f}/{np.mean([v[1] for v in table[r]]):.1f}" for r in runs))
    base = table[runs[0]]
    print("diff\t" + "\t".join(f"{np.mean([v[0] - b[0] for v, b in zip(table[r], base)]):+.1f}" for r in runs))


if __name__ == "__main__":
    main()
