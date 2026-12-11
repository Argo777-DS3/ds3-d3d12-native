"""I-0149 T6's picture readings and sheets (RESULT « T6 »).

For each view and each arm of a block (Run-I149T6.ps1's labels i149-t6<block><tag>r1-<arm>-<view>-gi): the display pictures from
frame `first` on, each with its own G-buffer's GB1.y (world-<n>-gb1.rgba8, green): the translucent pixels' mask (GB1.y > 0). Read:
the mean of the display's RGB (on 255) inside the mask and over the whole picture, averaged over the frames; and the sheet: the last
common frame of every arm side by side, cropped to the mask's box (grown by `pad`) and whole, the mask's outline drawn on the first.

Usage: python -I Analyse-T6.py <evidence/I-0066/artifacts> <block, e.g. s> <tag or -> <arms, comma list> <views, comma list> <out dir> [first]
"""
import glob
import os
import sys

import numpy as np
from PIL import Image, ImageDraw

W, H = 1920, 1080


def frames(run, first):
    out = []
    for f in glob.glob(os.path.join(run, 'world-*-display.rgba')):
        n = int(os.path.basename(f).split('-')[1])
        if n >= first and os.path.exists(os.path.join(run, f'world-{n}-gb1.rgba8')):
            # a loading screen (the display's mean under 10: dark, the item text; slot 2's chain at m40, frame 3900) is no picture of the view
            if np.fromfile(f, np.uint8).reshape(H, W, 4)[:, :, :3].mean() < 10:
                print(f'  {os.path.basename(run)}: frame {n} a loading screen, left out')
                continue
            out.append(n)
    return sorted(out)


def display(run, n):
    return np.fromfile(os.path.join(run, f'world-{n}-display.rgba'), np.uint8).reshape(H, W, 4)[:, :, :3]


def mask(run, n):
    return np.fromfile(os.path.join(run, f'world-{n}-gb1.rgba8'), np.uint8).reshape(H, W, 4)[:, :, 1] > 0


def main():
    root, block, tag, arms, views, out = sys.argv[1:7]
    first = int(sys.argv[7]) if len(sys.argv) > 7 else 1800
    tag = '' if tag == '-' else tag
    os.makedirs(out, exist_ok=True)
    lines = [f'Block {block}{tag}: mean display RGB on 255, inside GB1.y > 0 / whole picture, frames {first} on']
    for view in views.split(','):
        runs = {a: os.path.join(root, f'i149-t6{block}{tag}r1-{a}-{view}-gi') for a in arms.split(',')}
        common = None
        for a, run in runs.items():
            ns = set(frames(run, first)) if os.path.isdir(run) else set()
            common = ns if common is None else common & ns
            if not ns:
                lines.append(f'  {view} {a}: no pictures')
                continue
            inside, whole, share = [], [], []
            for n in sorted(ns):
                d, m = display(run, n).astype(np.float64), mask(run, n)
                whole.append(d.mean())
                share.append(m.mean())
                if m.any():
                    inside.append(d[m].mean())
            lines.append(f'  {view} {a}: {len(ns)} pictures, mask {np.mean(share) * 100:.2f} %, inside '
                         f'{np.mean(inside) if inside else float("nan"):.1f}, whole {np.mean(whole):.1f}')
        if not common:
            continue
        n = max(common)
        m = mask(next(iter(runs.values())), n)
        ys, xs = np.nonzero(m)
        pad = 60
        box = (max(xs.min() - pad, 0), max(ys.min() - pad, 0), min(xs.max() + pad, W), min(ys.max() + pad, H)) if xs.size else (0, 0, W, H)
        crops, wholes = [], []
        for a, run in runs.items():
            img = Image.fromarray(display(run, n))
            c = img.crop(box)
            scale = 480 / max(c.width, c.height)
            c = c.resize((max(int(c.width * scale), 1), max(int(c.height * scale), 1)), Image.LANCZOS)
            dc = ImageDraw.Draw(c)
            dc.rectangle((0, 0, 120, 18), fill=(0, 0, 0))
            dc.text((4, 3), a, fill=(255, 255, 255))
            crops.append(c)
            w = img.resize((480, 270), Image.LANCZOS)
            dw = ImageDraw.Draw(w)
            dw.rectangle((0, 0, 120, 18), fill=(0, 0, 0))
            dw.text((4, 3), a, fill=(255, 255, 255))
            wholes.append(w)
        mk = Image.fromarray((m * 255).astype(np.uint8)).resize((480, 270))
        cw = sum(c.width for c in crops)
        ch = max(c.height for c in crops)
        sheet = Image.new('RGB', (max(cw, 480 * (len(wholes) + 1)), ch + 270), (0, 0, 0))
        x = 0
        for c in crops:
            sheet.paste(c, (x, 0))
            x += c.width
        for i, w in enumerate(wholes):
            sheet.paste(w, (480 * i, ch))
        sheet.paste(mk.convert('RGB'), (480 * len(wholes), ch))
        path = os.path.join(out, f'sheet-t6{block}{tag}-{view}-{n}.png')
        sheet.save(path)
        lines.append(f'  {view}: sheet {os.path.basename(path)} (frame {n}, box {box})')
    with open(os.path.join(out, f'readings-t6{block}{tag}.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')
    print('\n'.join(lines))


if __name__ == '__main__':
    main()
