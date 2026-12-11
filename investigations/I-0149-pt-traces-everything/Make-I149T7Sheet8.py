"""I-0149 DESIGN-T7 §8's sheet for T7a (RESULT-08-T7 « Where T7a stands »): one row a witness view (a wet floor in fog, a glass pane, a
reflective floor under the banks), each with today's picture (`pt`: DS3's forward fog on the specular legs), T7a's (`ptmed`: the medium on
them), the reference arm's (`ptref`: K 32 and each tap's sun traced, DESIGN-T7 §2.3 (a)), and two differences x 8 on the fogged specular pixels:
T7a against today and the reference against T7a (grey 128 = none, brighter above, darker below; outside them a flat dark
grey). Those pixels (« reflets embrumés » on the sheet): the ones whose forward legs FogLeg fogged in the witness run `ptwit` at the same held view (its sums' green, the
forward leg, above 0 at the picture used: Read-I149T7Witness.py's reading), a separate run, so the mask is that run's frame, not the
pictured one. Every lit specular leg counts, not a mirror alone (72 to 97 % of the frame at block E e3's views; the final review at
the merge, M2): DESIGN-T7 §8's mirror would need a cut by roughness (open). The cost is not measured here: the footer carries --cost (RESULT-08-T7 « Blocks G and D »: 0.45 to 0.67 ms at m30, with SER: the pictured runs are -NoSer, the Road's and m37's cost unmeasured).

The runs are block E's (Run-I149T7.ps1: the camera held, the pictures at game times); each arm's picture is the proven held one nearest
--game (T7Hold.held_pictures: after the last capture, the view written back up to each, at least three). A pair whose held views are
APART (the largest of the rows' far and near and the pictures' registration above --view-gap, 0.25 px: T7Hold.pair_apart) gets no difference map (the means only, printed); DIFFER (above 2 px far) drops the view's row. Each map's
own pair is measured (T7a against today: pt and ptmed; the reference against T7a: ptmed and ptref) and the mask's run (ptwit) against both
of the map's runs (the second step review's M1). The four runs' aims (camera-hold-aim.txt) must be alike, each capture aimed where one is
asked; each run's aim the one aims.json gives its view (T7Hold.aim_for: none for a view without an entry), the title's words that entry's
(the third step review's L2). Every run on the pixel shader's
programme (no-rt-ser on, M3), else the row is dropped.
Usage: python -I Make-I149T7Sheet8.py --art <evidence/I-0066/artifacts> --tag <block E's label part, e.g. t7ee1> --views m30,road,m37glass
       --game 60 --out <out.png> [--cost "0.45 à 0.67 ms à m30 (blocs G et D)"] [--view-gap 0.25] [--tolerance 1] [--recorded-aim]
--recorded-aim: an older slot read with the aims its runs recorded (each printed first; the four alike), not aims.json's.
"""
import argparse
import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import T7Hold as hold  # noqa: E402

W, H = 1920, 1080
FONT = 'C:/Windows/Fonts/arial.ttf'
SCALE = 0.25
TITLES = {'m30': 'Haut Mur, la cour du feu : sol mouillé dans la brume', 'road': 'La Route des Sacrifices, la vue d\'arrivée : sol sous les bancs',
          'm37glass': 'Anor Londo, la salle aux vitraux', 'woods': 'Bois de la Crucifixion, son feu',
          'farron': 'Farron, la vue de la sauvegarde', 'm51glass': 'La Ville des Annelés, le vitrail'}


def pick(folder, kind, t, aim):
    found, refusal = hold.held_pictures(folder, kind, aim=aim)
    if refusal:
        raise ValueError(f'{os.path.basename(folder)}: {refusal}')
    p = min(found, key=lambda q: abs(q['game'] - t))
    return hold.held_view(folder), p['serial'], p['game']


def no_ser(folder):
    """no-rt-ser among the run's flags (baseline.json's effect_flags, Run-StartupTrace's record; the module logs no row for it)."""
    import json
    with open(os.path.join(folder, 'baseline.json'), encoding='utf-8-sig') as f:
        return 'no-rt-ser' in str(json.load(f).get('effect_flags', '')).split(',')


def display(folder, serial):
    return np.fromfile(os.path.join(folder, f'world-{serial}-display.rgba'), np.uint8).reshape(H, W, 4)[:, :, :3].astype(np.int16)


def fogged_mask(folder, serial):
    a = np.fromfile(os.path.join(folder, f'world-{serial}-gi-mean.rgba32f'), np.float32)
    if a.size != W * H * 4:
        raise ValueError(f'{folder}: sums of {a.size} floats at {serial}')
    a = a.reshape(H, W, 4)
    g = a[..., 1]
    return np.isfinite(g) & (g > 0) & (a[..., 3] > 0) & ~((a[..., 0] >= 1e6) & (a[..., 2] >= 1e6))


def small(a):
    return Image.fromarray(a.astype(np.uint8)).resize((int(W * SCALE), int(H * SCALE)), Image.LANCZOS)


def diff_tile(x, y, mask, same):
    if not same:
        return np.full(x.shape, 64, np.uint8)
    d = np.clip(128 + 8 * (y - x), 0, 255)
    d[~mask] = 40
    return d.astype(np.uint8)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--art', required=True); ap.add_argument('--tag', required=True); ap.add_argument('--views', required=True)
    ap.add_argument('--game', type=float, required=True); ap.add_argument('--out', required=True)
    ap.add_argument('--recorded-aim', action='store_true')   # an older slot: each run read with the aim it recorded (the four alike), said
    ap.add_argument('--cost', default=''); ap.add_argument('--view-gap', type=float, default=hold.APART_PX); ap.add_argument('--tolerance', type=float, default=1.0)
    a = ap.parse_args()
    big, label = ImageFont.truetype(FONT, 22), ImageFont.truetype(FONT, 16)
    pad, head, foot = 10, 40, 70
    cw, ch = int(W * SCALE), int(H * SCALE)
    blocks, dropped = [], []
    for view in a.views.split(','):
        run = lambda arm: os.path.join(a.art, f'i149-{a.tag}r1-{arm}-{view}-gi')
        try:
            entry = None if a.recorded_aim else hold.aim_for(view); want = 'any' if a.recorded_aim else (entry['point'] if entry else None)   # inside: a bad entry drops the row
            if a.recorded_aim:   # each run's recorded aim before any refusal (the step review's M1)
                print(f'{view}: --recorded-aim: the aims the runs recorded (alike, checked below), not the aims.json entry: '
                      + ', '.join(f'{arm} {hold.held_aim(run(arm))}' for arm in ('pt', 'ptmed', 'ptref', 'ptwit')))
            (vt, st, gt), (vm, sm, gm), (vr, sr, gr) = pick(run('pt'), 'display', a.game, want), pick(run('ptmed'), 'display', a.game, want), pick(run('ptref'), 'display', a.game, want)
            vw, sw, gw = pick(run('ptwit'), 'sums', a.game, want)
            aims = {arm: hold.held_aim(run(arm)) for arm in ('pt', 'ptmed', 'ptref', 'ptwit')}
            if len({str(v) for v in aims.values()}) != 1: raise ValueError(f'aims not alike: {aims}')
            ser = [arm for arm in ('pt', 'ptmed', 'ptref', 'ptwit') if not no_ser(run(arm))]
            if ser: raise ValueError(f'not on the pixel shader\'s programme (no-rt-ser off): {", ".join(ser)}')
            x, y, z = display(run('pt'), st), display(run('ptmed'), sm), display(run('ptref'), sr)   # inside: a short file drops the row (L9)
            mask = fogged_mask(run('ptwit'), sw)
        except (ValueError, OSError) as e:
            print(f'{view}: left out: {e}'); dropped.append(view); continue
        # each pair a map or the mask covers, measured on its own (the second step review's M1)
        xw = hold.display_picture(run('ptwit'), sw)   # the mask run's own picture at its serial, for its registration
        pics = {'pt': (vt, x), 'ptmed': (vm, y), 'ptref': (vr, z), 'ptwit': (vw, xw)}
        # each pair a map or the mask covers: the rows' far, near and the pictures' registration (T7Hold.pair_apart: the bar reads the
        # largest of the three)
        gaps = {f'{p}-{q}': hold.pair_apart(pics[p][0], pics[q][0], pics[p][1], pics[q][1])
                for p, q in (('pt', 'ptmed'), ('ptmed', 'ptref'), ('pt', 'ptwit'), ('ptmed', 'ptwit'), ('ptref', 'ptwit'))}
        owns = {arm: hold.own_view(run(arm)) for arm in pics}   # the arms' own cameras (a pinned eye: the rows' near 0 by construction), printed
        own = {k: hold.own_near(owns[k.split('-')[0]], owns[k.split('-')[1]]) for k in gaps}
        far = max(g[0] for g in gaps.values())
        if far > hold.DIFFER_PX:
            print(f'{view}: left out: held views up to {far:.2f} px apart far (DIFFER)'); dropped.append(view); continue
        bar = min(a.view_gap, hold.APART_PX)   # never above the APART bar
        same1 = max(gaps[k][3] for k in ('pt-ptmed', 'pt-ptwit', 'ptmed-ptwit')) <= bar
        same2 = max(gaps[k][3] for k in ('ptmed-ptref', 'ptmed-ptwit', 'ptref-ptwit')) <= bar
        same = same1 and same2
        m_tm, m_rm = (np.abs(y - x)[mask].mean() if mask.any() else float('nan')), (np.abs(z - y)[mask].mean() if mask.any() else float('nan'))
        s_tm, s_rm = ((y - x)[mask].mean() if mask.any() else float('nan')), ((z - y)[mask].mean() if mask.any() else float('nan'))
        off = [f'{arm} {g:.1f} s' for arm, g in (('pt', gt), ('ptmed', gm), ('ptref', gr), ('ptwit', gw)) if abs(g - a.game) > a.tolerance]
        tiles = [(small(x), f"aujourd'hui (pt, jeu {gt:.1f} s)"), (small(y), f'T7a, le milieu (ptmed, jeu {gm:.1f} s)'),
                 (small(z), f'référence (ptref, jeu {gr:.1f} s)'),
                 (small(diff_tile(x, y, mask, same1)), f'T7a − aujourd\'hui x8 (reflets embrumés : {s_tm:+.2f}' + (f', |{m_tm:.2f}|)' if same1 else ', écartés)')),
                 (small(diff_tile(y, z, mask, same2)), f'référence − T7a x8 (reflets embrumés : {s_rm:+.2f}' + (f', |{m_rm:.2f}|)' if same2 else ', écartés)'))]
        row = Image.new('RGB', (pad + len(tiles) * (cw + pad), head + ch + foot), (16, 16, 16))
        d = ImageDraw.Draw(row)
        d.text((pad, 8), TITLES.get(view, view) + (f' ({entry["title"]})' if entry else '')
               + ('' if same else ' : cadrages écartés, carte retirée (moyennes seules)')
               + (f' ; caméras propres à la capture au-delà de {hold.APART_PX:.2f} px (prémisse ouverte)'.replace('.', ',') if any(o is not None and o > hold.APART_PX for o in own.values()) else ''),
               fill=(235, 235, 235), font=big)
        for i, (tile, text) in enumerate(tiles):
            px = pad + i * (cw + pad)
            row.paste(tile, (px, head))
            d.text((px, head + ch + 4), text, fill=(220, 220, 220), font=label)
        gap_text = ', '.join(f'{n} {g[0]:.2f} px loin / {g[1]:.2f} px à 1 m / ' + (f'recalage {g[2]:.3f} px' if g[2] is not None else 'recalage non mesuré')
                             + ('' if own[n] is None else f' / caméras propres à la capture {own[n]:.2f} px à 1 m') for n, g in gaps.items())
        # the sheet's line short (the printed line keeps every pair): the largest of each measure over the pairs, the unmeasured said
        regs = [g[2] for g in gaps.values() if g[2] is not None]
        short = (f'{max(g[0] for g in gaps.values()):.2f} px loin, {max(g[1] for g in gaps.values()):.2f} px à 1 m entre les bras'
                 + (f' ; recalage des images ≤ {max(regs):.3f} px' if regs else '') + (f' ; recalage non mesuré pour {len(gaps) - len(regs)} paire(s)' if len(regs) < len(gaps) else '')
                 + (f' ; caméras propres à la capture ≤ {max(o for o in own.values() if o is not None):.2f} px à 1 m (hors barre)' if any(o is not None for o in own.values()) else ''))
        d.text((pad, head + ch + 26), f'vues tenues : {short} ; reflets embrumés : {100 * mask.mean():.1f} % de l\'image (ptwit, jeu {gw:.1f} s)'
               + (f' ; hors temps : {", ".join(off)}' if off else ''), fill=(180, 180, 180), font=label)
        if a.cost:
            d.text((pad, head + ch + 46), f'coût du milieu : {a.cost}', fill=(180, 180, 180), font=label)
        print(f'{view}: pt {st} ({gt:.2f} s), ptmed {sm} ({gm:.2f} s), ptref {sr} ({gr:.2f} s), ptwit {sw} ({gw:.2f} s); aim {aims["pt"]}; held views: {gap_text}'
              f'{"" if same1 else " T7a-today APART: no map"}{"" if same2 else " reference-T7a APART: no map"}; fogged specular pixels {100 * mask.mean():.1f} %; '
              f'on them T7a - today {s_tm:+.3f}' + (f' (|{m_tm:.3f}|)' if same1 else '') + f', reference - T7a {s_rm:+.3f}' + (f' (|{m_rm:.3f}|)' if same2 else '')
              + f' of 255{"; UNMATCHED " + ", ".join(off) if off else ""}')
        blocks.append(row)
    if not blocks:
        sys.exit('no view left')
    if dropped:
        note = Image.new('RGB', (blocks[0].width, 36), (16, 16, 16))
        ImageDraw.Draw(note).text((pad, 8), 'vues laissées de côté (refusées) : ' + ', '.join(dropped), fill=(235, 160, 160), font=label)
        blocks.append(note)
    sheet = Image.new('RGB', (max(b.width for b in blocks), sum(b.height for b in blocks)), (16, 16, 16))
    top = 0
    for b in blocks:
        sheet.paste(b, (0, top)); top += b.height
    sheet.save(a.out)
    print(a.out, sheet.size)


if __name__ == '__main__':
    main()
