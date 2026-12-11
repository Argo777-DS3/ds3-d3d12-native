"""I-0149 T7a's sheet for Thomas's eye (RESULT-08-T7 « T7a's sheet »), from the slots' kept pictures (no new run).

One row a view: the integrator with DS3's forward fog on its specular legs (`pt`), with the medium on them (`ptmed`,
rt-path-medium.flag), their difference x 4 (grey 128 = none; brighter with the medium above, darker below) and, where block W ran
there, the witness's map (Read-I149T7Witness.py: red FogLeg brighter than DS3's leg, blue darker, grey under 1 %, black no leg).
The display pictures (lossless world-pictures readback, the HUD included), the same frame number in both arms.
  1. The High Wall's yard (`m30`, block S, build-t7a9, without SER): still camera.
  2. Firelink's bonfire view (`m40`, block S): still camera, indoors.
  3. Farron Keep's swamp (`farronsw`, the teleport to invasion point 12_200, block T, build-t7b4, without SER): the camera sits in a
     tree's roots and settles differently in each run, so the two arms' framings differ: the difference is not the medium's there.
Usage: python -I Make-I149T7Sheet.py <evidence/I-0066/artifacts> <evidence/I-0149/artifacts> <out.png>
"""
import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont

W, H = 1920, 1080
FONT = 'C:/Windows/Fonts/arial.ttf'
SCALE = 0.3

# (title, pt run, ptmed run, frame, witness map or None)
ROWS = [
    ("Haut Mur, la cour du feu (m30) : caméra fixe",
     'i149-t7snr1-pt-m30-gi', 'i149-t7snr1-ptmed-m30-gi', 3000, 't7w-m30-map.png'),
    ("Firelink, vue du feu (m40) : caméra fixe, intérieur",
     'i149-t7snr1-pt-m40-gi', 'i149-t7snr1-ptmed-m40-gi', 3000, None),
    ("Marais de Farron (téléport) : la caméra dans les racines, cadrages différents d'un run à l'autre (l'écart n'est pas celui du milieu)",
     'i149-t7ttpr1-pt-farronsw-gi', 'i149-t7ttpr1-ptmed-farronsw-gi', 3000, 't7w-farronsw-map.png'),
]


def display(art, run, n):
    return np.fromfile(os.path.join(art, run, f'world-{n}-display.rgba'), np.uint8).reshape(H, W, 4)[:, :, :3]


def small(a):
    return Image.fromarray(a).resize((int(W * SCALE), int(H * SCALE)), Image.LANCZOS)


def main():
    art, i149, out = sys.argv[1], sys.argv[2], sys.argv[3]
    big, label = ImageFont.truetype(FONT, 22), ImageFont.truetype(FONT, 18)
    pad, head, foot = 10, 40, 28
    cw, ch = int(W * SCALE), int(H * SCALE)
    blocks = []
    for title, pt, med, n, wmap in ROWS:
        a, b = display(art, pt, n).astype(np.int16), display(art, med, n).astype(np.int16)
        diff = np.clip(128 + 4 * (b - a), 0, 255).astype(np.uint8)
        tiles = [(small(a.astype(np.uint8)), f'brouillard de DS3 sur les reflets (pt, image {n})'),
                 (small(b.astype(np.uint8)), f'milieu sur les reflets (ptmed, image {n})'),
                 (small(diff), f'écart x4 (moyen {np.abs(b - a).mean():.2f} / 255)')]
        if wmap:
            tiles.append((Image.open(os.path.join(i149, wmap)).convert('RGB').resize((cw, ch), Image.NEAREST),
                          'témoin : rouge plus clair, bleu plus sombre'))
        row = Image.new('RGB', (pad + 4 * (cw + pad), head + ch + foot + pad), (16, 16, 16))
        d = ImageDraw.Draw(row)
        d.text((pad, 8), title, fill=(235, 235, 235), font=big)
        for i, (tile, text) in enumerate(tiles):
            x = pad + i * (cw + pad)
            row.paste(tile, (x, head))
            d.text((x, head + ch + 4), text, fill=(220, 220, 220), font=label)
        print(f'{pt} / {med} frame {n}: mean |diff| {np.abs(b - a).mean():.2f}, signed {(b - a).mean():+.2f}')
        blocks.append(row)
    sheet = Image.new('RGB', (max(b.width for b in blocks), sum(b.height for b in blocks)), (16, 16, 16))
    y = 0
    for b in blocks:
        sheet.paste(b, (0, y))
        y += b.height
    sheet.save(out)
    print(out, sheet.size)


if __name__ == '__main__':
    main()
