"""I-0144 tranche 6 (D-0328's witness; Thomas 2026-12-01 18:47: « le plus important c'est le relief et le contraste »):
relief and contrast of stills, beside their mean luma, so that a default that lifts the shade can be told flat or not.

Per still (8-bit sRGB PNG, its client area from (8, 31) to 8 pixels from the right and bottom, then `--crop` more rows dropped on top), on Rec.709 luma of the encoded values (as ffmpeg's YAVG):
  yavg      the mean luma;
  std       the luma's standard deviation (global contrast);
  p5, p95   its 5th and 95th percentiles, and spread = p95 - p5;
  local8, local32   the RMS of luma minus its box mean of radius 8 and 32 pixels (local contrast: the relief at two scales);
  rel8, rel32       those over yavg (local contrast relative to the level: what an exposure change alone keeps).
Usage: python Read-I144Contrast.py OUT.tsv LABEL=path.png [LABEL=path.png ...] [--crop N]
"""
import sys
import numpy as np
from PIL import Image
import os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'scripts'))
from client_box import refuse_client_run


def box_mean(y, r):
    # Box mean of radius r (window 2r+1, edges clamped) through an integral image.
    p = np.pad(y, r + 1, mode='edge')
    c = p.cumsum(0).cumsum(1)
    k = 2 * r + 1
    h, w = y.shape
    s = c[k:k + h, k:k + w] - c[0:h, k:k + w] - c[k:k + h, 0:w] + c[0:h, 0:w]
    return s / (k * k)


def measure(path, crop):
    # The window's client area (the capture's frame and caption out: 8 pixels a side, 31 on top, the RESULT's rule), then `crop` more rows on top.
    refuse_client_run(os.path.dirname(os.path.abspath(path)), 'Read-I144Contrast.py')
    a = np.asarray(Image.open(path).convert('RGB'), dtype=np.float64)[31 + crop:-8, 8:-8]
    y = 0.2126 * a[..., 0] + 0.7152 * a[..., 1] + 0.0722 * a[..., 2]
    m = y.mean()
    out = {'yavg': m, 'std': y.std()}
    out['p5'], out['p95'] = np.percentile(y, [5, 95])
    out['spread'] = out['p95'] - out['p5']
    for r in (8, 32):
        d = y - box_mean(y, r)
        out['local%d' % r] = float(np.sqrt((d * d).mean()))
        out['rel%d' % r] = out['local%d' % r] / m if m > 0 else 0.0
    return out


def main(argv):
    crop = 0
    if '--crop' in argv:
        i = argv.index('--crop')
        crop = int(argv[i + 1])
        argv = argv[:i] + argv[i + 2:]
    out_path, pairs = argv[0], argv[1:]
    keys = ['yavg', 'std', 'p5', 'p95', 'spread', 'local8', 'local32', 'rel8', 'rel32']
    rows = ['label\tpath\t' + '\t'.join(keys)]
    for pair in pairs:
        label, path = pair.split('=', 1)
        v = measure(path, crop)
        rows.append(label + '\t' + path + '\t' + '\t'.join('%.4f' % v[k] for k in keys))
    with open(out_path, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(rows) + '\n')
    print('\n'.join(rows))


if __name__ == '__main__':
    main(sys.argv[1:])
