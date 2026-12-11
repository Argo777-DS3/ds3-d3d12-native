"""I-0149 T7a's thick-fog sheet for Thomas's eye (RESULT-08-T7 « Where T7a stands »: a still view in thick fog, DESIGN-T7 §8).

One row a view: the integrator with DS3's forward fog on its specular legs (`pt`), with the medium on them (`ptmed`,
rt-path-medium.flag), and their difference x 4 (grey 128 = none; brighter with the medium above, darker below). The runs are block T's
with the camera held (camera-hold.flag) and the pictures at game times (world-pictures-game.flag): in each run the picture nearest the
game time asked, after the run's last camera_hold_capture, is taken (its world_picture_time row), so that the two arms are compared at one
game time (the medium's wind, dust and motes phase follow it; the effects and the GPU particles do not). Before the pictures, the two
runs' held views (camera_hold_capture's twenty floats) are compared in pixels (T7Hold.held_apart, the runner's too) and their pictures
registered (T7Hold.pair_apart: the largest of the three): the gap is printed and written under the row, and a gap above --view-gap (0.25 px) marks the row « cadrages différents » (the difference
is then not only the medium's) and draws no difference map (the means only, the final review's L2). The pictures are the run's proven
held ones (T7Hold.py: the view written back up to each, at least three after the capture; the final review's M1).
Usage: python -I Make-I149T7FogSheet.py --art <evidence/I-0066/artifacts> --tag <block T's label part, e.g. t7td9>
       --views woods,farronsw --game 60 --out <out.png> [--view-gap 0.25] [--tolerance 1] [--arms pt,ptmed] [--recorded-aim]
--recorded-aim: an older slot read with the aims its runs recorded (both printed; alike, else the row is dropped), not aims.json's.
"""
import argparse
import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont

W, H = 1920, 1080
FONT = 'C:/Windows/Fonts/arial.ttf'
SCALE = 0.3
TITLES = {'farronsw': 'Marais de Farron (téléport, caméra tenue)', 'woods': 'Bois de la Crucifixion, son feu (sa sauvegarde, caméra tenue)', 'roadwoods': 'Bois de la Crucifixion, la Route (téléport, caméra tenue)',
          'roadtp': 'La Route, le départ (téléport, caméra tenue)', 'road': 'La Route, la vue d\'arrivée (caméra tenue)',
          'farron': 'Farron, la vue de la sauvegarde (caméra tenue)'}


# The hold's refusals, its proof at each picture and the held views' distance: T7Hold.py, the one copy (the final review's L4), from this
# script's own folder (python -I leaves it off the path).
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import T7Hold as hold  # noqa: E402


def pick(folder, t, aim=None):
    """The held view and the picture nearest game time t among the run's proven held pictures (T7Hold.held_pictures: after the last
    capture, the held calls grown up to each, at least three; the final review's M1, L2): (view floats, serial, game time)."""
    found, refusal = hold.held_pictures(folder, 'display', aim=aim)   # aim: the view's in aims.json
    if refusal:
        raise ValueError(f'{folder}: {refusal}')
    p = min(found, key=lambda q: abs(q['game'] - t))
    return hold.held_view(folder), p['serial'], p['game']


def display(folder, serial):
    return np.fromfile(os.path.join(folder, f'world-{serial}-display.rgba'), np.uint8).reshape(H, W, 4)[:, :, :3]


def small(a):
    return Image.fromarray(a).resize((int(W * SCALE), int(H * SCALE)), Image.LANCZOS)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--art', required=True); ap.add_argument('--tag', required=True); ap.add_argument('--views', required=True)
    ap.add_argument('--game', type=float, required=True); ap.add_argument('--out', required=True)
    ap.add_argument('--view-gap', type=float, default=hold.APART_PX); ap.add_argument('--tolerance', type=float, default=1.0)
    ap.add_argument('--recorded-aim', action='store_true')   # an older slot read with the aims its runs recorded (said)
    ap.add_argument('--arms', default='pt,ptmed')   # the two arms compared (the tool's check on other blocks' runs)
    a = ap.parse_args()
    big, label = ImageFont.truetype(FONT, 22), ImageFont.truetype(FONT, 18)
    pad, head, foot = 10, 40, 52
    cw, ch = int(W * SCALE), int(H * SCALE)
    blocks, dropped = [], []
    for view in a.views.split(','):
        arms = a.arms.split(',')
        if len(arms) != 2: sys.exit('--arms <first>,<second>')
        pt, med = (os.path.join(a.art, f'i149-{a.tag}r1-{arm}-{view}-gi') for arm in arms)
        try:
            want = hold.aim_point(view, a.recorded_aim)
            if a.recorded_aim:
                got = [hold.held_aim(pt), hold.held_aim(med)]; print(f'{view}: --recorded-aim: the aims the runs recorded ({got[0]}, {got[1]}), not aims.json\'s')
                if got[0] != got[1]: raise ValueError(f'recorded aims differ: {got}')
            (v0, s0, g0), (v1, s1, g1) = pick(pt, a.game, want), pick(med, a.game, want)
            x, y = display(pt, s0).astype(np.int16), display(med, s1).astype(np.int16)   # inside: a short file drops the row (the third step review's L5)
        except (ValueError, OSError) as e: print(f'{view}: left out: {e}'); dropped.append(view); continue   # a refused view loses its row, not the sheet
        # far (100 m of depth) and near (1 m of depth) from the held rows, and the pictures' registration: the APART bar reads the largest
        # of the three (T7Hold.pair_apart)
        far, near, reg, gap = hold.pair_apart(v0, v1, x, y)
        own = hold.own_near(hold.own_view(pt), hold.own_view(med))   # the arms' own cameras, printed (not a bar)
        if far > hold.DIFFER_PX:   # the runner's DIFFER (it fails such an arm): no row
            print(f'{view}: left out: held views {far:.2f} px apart far (above 2 px, DIFFER): the pictures do not compare'); dropped.append(view); continue
        off = [f'{arm} {g:.2f} s' for arm, g in ((arms[0], g0), (arms[1], g1)) if abs(g - a.game) > a.tolerance]
        same = gap <= min(a.view_gap, hold.APART_PX)   # never above the APART bar (the step review's L6)
        # APART (the final review's L2): the means compare, not the pixels: no difference map, a grey tile saying so.
        diff = np.clip(128 + 4 * (y - x), 0, 255).astype(np.uint8) if same else np.full(x.shape, 64, np.uint8)
        tiles = [(small(x.astype(np.uint8)), (f'brouillard de DS3 sur les reflets (pt, jeu {g0:.1f} s)' if arms[0] == 'pt' else f'{arms[0]}, jeu {g0:.1f} s')),
                 (small(y.astype(np.uint8)), (f'milieu sur les reflets (ptmed, jeu {g1:.1f} s)' if arms[1] == 'ptmed' else f'{arms[1]}, jeu {g1:.1f} s')),
                 (small(diff), f'écart x4 (moyen {np.abs(y - x).mean():.2f} / 255)' if same else f'cadrages écartés : pas de carte (signé {(y - x).mean():+.2f} / 255)')]
        row = Image.new('RGB', (pad + 3 * (cw + pad), head + ch + foot + pad), (16, 16, 16))
        d = ImageDraw.Draw(row)
        d.text((pad, 8), TITLES.get(view, view) + ('' if same else ' : cadrages différents, l\'écart n\'est pas celui du milieu'),
               fill=(235, 235, 235), font=big)
        for i, (tile, text) in enumerate(tiles):
            px = pad + i * (cw + pad)
            row.paste(tile, (px, head))
            d.text((px, head + ch + 4), text, fill=(220, 220, 220), font=label)
        d.text((pad, head + ch + 26), f'vues tenues : écart {far:.2f} px au loin, {near:.2f} px à 1 m' + (f', recalage des images {reg:.3f} px' if reg is not None else ', recalage non mesuré')
               + ('' if own is None else f' ; caméras propres à la capture {own:.2f} px à 1 m (hors barre)') + (f' ; hors temps : {", ".join(off)}' if off else ''),
               fill=(180, 180, 180), font=label)
        print(f'{view}: {arms[0]} serial {s0} at {g0:.2f} s, {arms[1]} serial {s1} at {g1:.2f} s, held views {far:.2f} px apart far, {near:.2f} px at 1 m of depth, registration {"none" if reg is None else f"{reg:.3f} px"}{"" if own is None else f", own cameras at the capture {own:.2f} px at 1 m (printed, not a bar)"}'
              f'{" DIFFERENT FRAMINGS" if not same else ""}{" UNMATCHED " + ", ".join(off) if off else ""};'
              + (f' mean |diff| {np.abs(y - x).mean():.2f},' if same else '') + f' signed {(y - x).mean():+.2f}')   # no spread on an APART row (the second step review's L4)
        blocks.append(row)
    if not blocks: sys.exit('no view left')
    if dropped:   # the views left out named on the sheet (the fourth review's L2)
        note = Image.new('RGB', (blocks[0].width, 36), (16, 16, 16))
        ImageDraw.Draw(note).text((pad, 8), 'vues laissées de côté (refusées) : ' + ', '.join(dropped), fill=(235, 160, 160), font=label)
        blocks.append(note)
    sheet = Image.new('RGB', (max(b.width for b in blocks), sum(b.height for b in blocks)), (16, 16, 16))
    top = 0
    for b in blocks:
        sheet.paste(b, (0, top))
        top += b.height
    sheet.save(a.out)
    print(a.out, sheet.size)


if __name__ == '__main__':
    main()
