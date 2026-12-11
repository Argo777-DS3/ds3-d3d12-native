"""I-0149 T6's sheet for Thomas's eye (RESULT-07-T6 « T6's sheet »), from the slots' kept pictures (no new run).

Three rows, each the same crop of one view in several arms (Run-I149T6.ps1's labels), the display picture (lossless world-pictures
readback, the HUD included), the arm's frame named under it:
  1. Firelink, the Shrine Handmaid's candles (`m40chair`, slot 1, build-t6a5, before T6b): the camera drifts through these runs, so
     each arm's frame, set by hand below, is the one whose translucency mask overlaps the `pt` frame's most over the whole frame
     (that overlap printed and written on the sheet, with the display's mean inside the crop's mask).
  2. Firelink, the bonfire view's candle wall (`m40`, slot 2, build-t6b7, the final tree): the camera still; the arms' frames
     differ (the chain's world arrives later), the flames flicker.
  3. The High Wall's yard, the tattered cloth against the sky (`m30`, slot 2): the cloth and the clouds move between frames.
Usage: python -I Make-I149T6Sheet.py <evidence/I-0066/artifacts> <out.png>
"""
import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont

W, H = 1920, 1080
FONT = 'C:/Windows/Fonts/arial.ttf'

# (title, crop x0 y0 x1 y1, scale, [(label, run, frame)])
ROWS = [
    ("Firelink, les bougies de la Servante (m40chair, slot 1, build-t6a5, avant T6b) : la cire plus claire avec T6",
     (700, 620, 1260, 1000), 1.0,
     [("aujourd'hui (chaîne PT)", 'i149-t6sr1-chain-m40chair-gi', 4200),
      ('intégrateur sans T6', 'i149-t6sr1-pt0-m40chair-gi', 3000),
      ('intégrateur avec T6', 'i149-t6sr1-pt-m40chair-gi', 3300),
      ('avec T6, contre-jour non ombré', 'i149-t6sr1-ptopen-m40chair-gi', 3900)]),
    ("Firelink, le mur de bougies vu du feu (m40, slot 2, build-t6b7, arbre final) : caméra fixe ; sans T6 la cire plus sombre",
     (120, 150, 600, 510), 1.0,
     [("aujourd'hui (chaîne PT)", 'i149-t6sbr1-chain-m40-gi', 4500),
      ('intégrateur sans T6', 'i149-t6sbr1-pt0-m40-gi', 3900),
      ('intégrateur avec T6', 'i149-t6sbr1-pt-m40-gi', 3900),
      ('avec T6, lobe lambertien', 'i149-t6s2br1-ptdiff-m40-gi', 3900)]),
    ("Haut Mur, la toile déchirée contre le ciel (m30, slot 2, build-t6b7) : la toile et les nuages bougent",
     (560, 440, 1240, 760), 0.75,
     [("aujourd'hui (chaîne PT)", 'i149-t6sbr1-chain-m30-gi', 3000),
      ('intégrateur sans T6', 'i149-t6sbr1-pt0-m30-gi', 3000),
      ('intégrateur avec T6', 'i149-t6sbr1-pt-m30-gi', 3000),
      ('avec T6, lobe lambertien', 'i149-t6s2br1-ptdiff-m30-gi', 3000)]),
]


def display(art, run, n):
    return np.fromfile(os.path.join(art, run, f'world-{n}-display.rgba'), np.uint8).reshape(H, W, 4)[:, :, :3]


def mask(art, run, n):
    return np.fromfile(os.path.join(art, run, f'world-{n}-gb1.rgba8'), np.uint8).reshape(H, W, 4)[:, :, 1] > 0


def main():
    art, out = sys.argv[1], sys.argv[2]
    big, small = ImageFont.truetype(FONT, 26), ImageFont.truetype(FONT, 20)
    pad, head, foot = 12, 44, 30
    blocks = []
    for title, (x0, y0, x1, y1), scale, arms in ROWS:
        cw, ch = int((x1 - x0) * scale), int((y1 - y0) * scale)
        ref = next(m for m in arms if m[0] == 'intégrateur avec T6')
        rmask = mask(art, ref[1], ref[2])
        row = Image.new('RGB', (pad + len(arms) * (cw + pad), head + ch + foot + pad), (16, 16, 16))
        d = ImageDraw.Draw(row)
        d.text((pad, 8), title, fill=(235, 235, 235), font=big)
        for i, (label, run, n) in enumerate(arms):
            crop = Image.fromarray(display(art, run, n)[y0:y1, x0:x1]).resize((cw, ch), Image.LANCZOS)
            x = pad + i * (cw + pad)
            row.paste(crop, (x, head))
            m = mask(art, run, n)
            # the overlap with the `pt` frame's mask over the whole frame (how well the frames align), the display's mean inside the
            # crop's own mask (the translucent pixels shown) and over the whole crop, on 255
            ov = np.logical_and(m, rmask).sum() / max(1, np.logical_or(m, rmask).sum())
            pix, cm = display(art, run, n)[y0:y1, x0:x1].astype(np.float64), m[y0:y1, x0:x1]
            inside = pix[cm].mean() if cm.any() else float('nan')
            d.text((x, head + ch + 4), f'{label}  (image {n}, recouvrement {ov:.2f}, translucide {inside:.0f})', fill=(220, 220, 220), font=small)
            print(f'{run} frame {n}: mask overlap with {ref[1]} {ref[2]} = {ov:.2f}; crop: inside its mask {inside:.1f}, whole {pix.mean():.1f}')
        blocks.append(row)
    width = max(b.width for b in blocks)
    sheet = Image.new('RGB', (width, sum(b.height for b in blocks)), (16, 16, 16))
    y = 0
    for b in blocks:
        sheet.paste(b, (0, y))
        y += b.height
    sheet.save(out)
    print(out, sheet.size)


if __name__ == '__main__':
    main()
