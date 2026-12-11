#!/usr/bin/env python3
"""I-0144 12.1 suite 12: the native G-buffer witness files of the lava's arms read by region (RESULT-14, run i144-lv5).

The files are world-pictures.flag's and gbuffer-pictures.flag's (world-N.rgba, -hdr.rgba16f, -gb0.rgba16f, -gb1/2/3.rgba8,
-gb4.r11g11b10, -gb5.rgba16f, -glow.r11g11b10), as investigations/I-0113-open-gaps/Convert-GBuffer.py reads them, with GB5 (the
emissive) and the glow added. Each file's extent comes from its size and the presented picture's aspect ratio (the G-buffer at
the render extent in DLSS's scaled modes); a region is given in the presented picture's pixels and scaled to each file.
Output, a TSV on stdout: folder, serial, file, region, the four channels' means, and the share of the region's pixels whose
first three channels are all finite. With --png, each file also as a PNG beside it (HDR kinds x / (1 + x)).

  python -I Read-I144LavaGb.py --size 2560x1440 --region lava=500:300:1300:100 <folder>[:serial] [...] > gb.tsv

A folder without :serial is read at each serial it holds. Nothing is written but stdout and, with --png, the PNGs.
"""
import argparse, glob, os, re

import numpy as np

KINDS = (('.rgba', 'rgba8'), ('-hdr.rgba16f', 'rgba16f'), ('-gb0.rgba16f', 'rgba16f'), ('-gb1.rgba8', 'rgba8'),
         ('-gb2.rgba8', 'rgba8'), ('-gb3.rgba8', 'rgba8'), ('-gb4.r11g11b10', 'r11'), ('-gb5.rgba16f', 'rgba16f'),
         ('-glow.r11g11b10', 'r11'))


def small(bits, mbits):   # unsigned float with a 5-bit exponent (R11G11B10), inf for exponent 31
    e = (bits >> mbits).astype(np.int32); m = (bits & ((1 << mbits) - 1)).astype(np.float64)
    v = np.where(e == 0, m / (1 << mbits) * 2.0 ** -14, (1 + m / (1 << mbits)) * np.exp2(e.astype(np.float64) - 15))
    return np.where(e == 31, np.inf, v)


def read(path, aspect, kind):
    b = np.fromfile(path, dtype=np.uint8)
    pixels = b.size // (8 if kind == 'rgba16f' else 4)
    guess = (pixels / aspect) ** 0.5
    for h in sorted(range(1, int(guess) + 3), key=lambda k: abs(k - guess)):
        if pixels % h == 0 and abs(pixels // h / h - aspect) < 0.01:
            w = pixels // h; break
    else:
        raise SystemExit(path + ': no extent of the picture aspect ratio')
    if kind == 'rgba8':
        return b[:w * h * 4].reshape(h, w, 4).astype(np.float64) / 255
    if kind == 'rgba16f':
        return b[:w * h * 8].view('<f2').reshape(h, w, 4).astype(np.float64)
    v = b[:w * h * 4].view('<u4').reshape(h, w)
    return np.stack((small(v & 2047, 6), small((v >> 11) & 2047, 6), small(v >> 22, 5), np.ones((h, w))), axis=-1)


def png(path, px, hdr):
    from PIL import Image
    c = px[..., :3]
    c = np.where(np.isfinite(c), c, 1.0)
    if hdr:
        c = np.clip(c, 0, None); c = c / (1 + c)
    Image.fromarray((np.clip(c, 0, 1) * 255 + 0.5).astype(np.uint8), 'RGB').save(path)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--size', required=True, help='the presented picture, WxH')
    ap.add_argument('--region', action='append', default=[], help='name=w:h:x:y in the presented picture')
    ap.add_argument('--png', action='store_true')
    ap.add_argument('folders', nargs='+')
    a = ap.parse_args()
    m = re.fullmatch(r'(\d+)x(\d+)', a.size)
    if not m:
        raise SystemExit('--size WxH')
    W, H = int(m.group(1)), int(m.group(2))
    regions = [('frame', (W, H, 0, 0))]
    for r in a.region:
        name, _, crop = r.partition('=')
        g = re.fullmatch(r'(\d+):(\d+):(\d+):(\d+)', crop)
        if not re.fullmatch(r'[A-Za-z0-9_-]+', name) or not g or name == 'frame':
            raise SystemExit(f'region {r}: name=w:h:x:y')
        rw, rh, rx, ry = (int(v) for v in g.groups())
        if rw < 1 or rh < 1 or rx + rw > W or ry + rh > H:
            raise SystemExit(f'region {r}: outside the picture')
        regions.append((name, (rw, rh, rx, ry)))
    print('folder\tserial\tfile\tregion\tc0\tc1\tc2\tc3\tfinite')
    for item in a.folders:
        folder, _, serial = item.rpartition(':') if re.search(r':\d+$', item) else (item, '', '')
        serials = [serial] if serial else sorted({re.match(r'world-(\d+)', os.path.basename(p)).group(1)
                                                   for p in glob.glob(os.path.join(glob.escape(folder), 'world-*.*'))
                                                   if re.match(r'world-\d+', os.path.basename(p))}, key=int)
        for s in serials:
            for suffix, kind in KINDS:
                path = os.path.join(folder, 'world-' + s + suffix)
                if not os.path.exists(path):
                    continue
                px = read(path, W / H, kind)
                if a.png:
                    png(path + '.png', px, kind != 'rgba8' and suffix not in ('-gb0.rgba16f',))
                h, w = px.shape[:2]
                for name, (rw, rh, rx, ry) in regions:
                    x0, x1 = rx * w // W, max(rx * w // W + 1, (rx + rw) * w // W)
                    y0, y1 = ry * h // H, max(ry * h // H + 1, (ry + rh) * h // H)
                    cell = px[y0:y1, x0:x1].reshape(-1, 4)
                    ok = np.isfinite(cell[:, :3]).all(axis=1)
                    mean = cell[ok].mean(axis=0) if ok.any() else np.full(4, np.nan)
                    print('\t'.join([os.path.basename(os.path.normpath(folder)), s, suffix.lstrip('-.'), name]
                                    + ['%.4g' % v for v in mean] + ['%.3f' % ok.mean()]))


if __name__ == '__main__':
    main()
