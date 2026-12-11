"""I-0149 T5b's sheets for Thomas (the cards' default: RESULT « T5b »).

still: the runs' world display pictures (1920x1080 RGBA, Run-R7aGi's `world-<frame>-display.rgba`) of one frame side by side at half
       size, two a row, each labelled with its run, then the same box of each enlarged 2x (the puddle under the bonfire by default).
cast:  Run-AlphaCast's shots (`cast-<k>-<ms>.png`): one row a run, one column a cast and delay, each at a quarter size, labelled.

Usage:
  python -I Make-T5bSheet.py still <out.png> <frame> <run dir> [<run dir> ...] [--box x0,y0,x1,y1]
  python -I Make-T5bSheet.py cast <out.png> <k:ms,k:ms,...> <run dir> [<run dir> ...]
A missing picture is drawn grey with « missing » (never left out silently).
"""
import os
import sys

import numpy as np
from PIL import Image, ImageDraw

W, H = 1920, 1080


def label(img, text):
    d = ImageDraw.Draw(img)
    d.rectangle([0, 0, 8 * len(text) + 10, 18], fill=(0, 0, 0))
    d.text((5, 3), text, fill=(255, 255, 255))
    return img


def missing(w, h, text):
    img = Image.new('RGB', (w, h), (64, 64, 64))
    return label(img, f'{text}: missing')


def display(run, frame):
    p = os.path.join(run, f'world-{frame}-display.rgba')
    if not os.path.exists(p) or os.path.getsize(p) != W * H * 4:
        return None
    return Image.fromarray(np.fromfile(p, np.uint8).reshape(H, W, 4)[:, :, :3])


def still(out, frame, runs, box):
    cells, crops = [], []
    for run in runs:
        name = os.path.basename(run.rstrip('/\\'))
        img = display(run, frame)
        if img is None:
            cells.append(missing(W // 2, H // 2, name)); crops.append(missing(2 * (box[2] - box[0]), 2 * (box[3] - box[1]), name)); continue
        cells.append(label(img.resize((W // 2, H // 2), Image.LANCZOS), f'{name} frame {frame}'))
        crops.append(label(img.crop(box).resize((2 * (box[2] - box[0]), 2 * (box[3] - box[1])), Image.NEAREST), name))
    rows = (len(cells) + 1) // 2
    cw, ch = crops[0].size
    per = max(W // cw, 1)   # the crops wrapped into rows (none left out: the fix review's L4)
    crop_rows = (len(crops) + per - 1) // per
    sheet = Image.new('RGB', (max(W, cw), rows * H // 2 + crop_rows * ch), (0, 0, 0))
    for i, c in enumerate(cells):
        sheet.paste(c, ((i % 2) * W // 2, (i // 2) * H // 2))
    for i, c in enumerate(crops):
        sheet.paste(c, ((i % per) * cw, rows * H // 2 + (i // per) * ch))
    sheet.save(out)


def cast(out, shots, runs):
    tw, th = W // 4, H // 4
    sheet = Image.new('RGB', (tw * len(shots), th * len(runs)), (0, 0, 0))
    for r, run in enumerate(runs):
        name = os.path.basename(run.rstrip('/\\'))
        for c, (k, ms) in enumerate(shots):
            p = os.path.join(run, f'cast-{k}-{ms}.png')
            if os.path.exists(p):
                img = label(Image.open(p).convert('RGB').resize((tw, th), Image.LANCZOS), f'{name} cast {k} {ms} ms')
            else:
                img = missing(tw, th, f'{name} cast {k} {ms} ms')
            sheet.paste(img, (c * tw, r * th))
    sheet.save(out)


def main():
    args = sys.argv[1:]
    box = (500, 840, 640, 1000)
    if '--box' in args:
        i = args.index('--box'); box = tuple(int(v) for v in args[i + 1].split(',')); del args[i:i + 2]
        if not (0 <= box[0] < box[2] <= W and 0 <= box[1] < box[3] <= H): raise SystemExit('--box outside the picture')
    if len(args) < 4 or args[0] not in ('still', 'cast'): raise SystemExit(__doc__)
    if args[0] == 'still':
        still(args[1], int(args[2]), args[3:], box)
    else:
        shots = [tuple(int(v) for v in s.split(':')) for s in args[2].split(',')]
        cast(args[1], shots, args[3:])
    print(args[1])


if __name__ == '__main__':
    main()
