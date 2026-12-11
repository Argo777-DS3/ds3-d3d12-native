"""I-0149 T7a's own cameras' premise and the §8 sheet's floor (RESULT-08-T7 « Where T7a stands », lane B's fifth thread), from block Q
(Run-I149T7.ps1: `pt` alone, held, aimed and its eye pinned as block E, two repeats at m30, the Road, m37glass and m37glassoff).

The premise: with the eye pinned, two arms write the same held rows, but what the render reads outside them (the state +0x100, the copies
before the write-back, culling: the module's header) follows each arm's own camera, which T7Hold.own_near prints at the capture and nothing
bars. m37glassoff is m37glass's teleport moved 3 cm along +x (Run-R7aGi's views), its eye pinned to m37glass's (aims.json): its own camera a
few cm from m37glass's, tens of times block E's 0.0 to 0.7 mm. If the pictures of a pair m37glass / m37glassoff differ no more than a
same-view repeat's (the floor: one arm, one view, the runs' own motion), nothing the render reads follows the own camera at that scale at
this view; if they differ more, the tiles past the floor say where. Two limits (the step review's M3, M4): the teleport moves the player's
body 3 cm too (behind the aimed camera, but drawn and traced: its shadow, occlusion, bounce), so a difference above the floor is the own
camera's or the body's, not told apart; and the test is one view (m37glass, looking up about 36 degrees: its bottom tile row is no near
ground), not m30's or the Road's.

The floor: each view's two repeats, the same arm at one game time, measured as block E's maps are (the difference on the fogged specular
pixels, the mask from block E's witness run at that view, --mask-tag) and on the whole frame.

Each pair at each --game: the proven held display picture nearest that time in each run (T7Hold.held_pictures, the view's aim from
aims.json); the held rows' far and near (T7Hold.held_apart: 0 by construction when both eyes pinned), the own cameras at the capture
(T7Hold.own_near, px at 1 m) and their distance in mm, each run's eye_from; the pictures' registration (the 6 x 4 tiles' median shift,
T7Hold.picture_apart's rule over the tiles' shifts, computed once) and the bottom tile row's (the near ground at m30 and the Road, not at
m37glass: above); the difference's mean (signed) and mean |d| on the whole frame and the mask, the bottom row's mean |d| and the largest
tile's (its place); for the premise's pairs, the tiles whose |d| passes 1.5 times the larger of the two floors' at that tile (m37glass's
and m37glassoff's, the same game time). Every pick within --tolerance seconds of the asked time (the mask's too), else the pair is left
out at that time; the mask is block E's witness run at m37glass for m37glassoff (the same pinned eye and aim); a pair's runs on the pixel
shader's programme (no-rt-ser) and, for the premise, alike in their recorded aims and with own cameras at least 10 mm apart at the
capture (else not a premise pair: refused). Observed values only; the reading is the RESULT's.
Usage: python -I Analyse-T7Premise.py --art <evidence/I-0066/artifacts> --tag t7qf1 [--mask-tag t7ee3] [--games 60,70,80,90] [--tolerance 1]
       [--sheet <out.png> --sheet-game 60]
"""
import argparse
import json
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import T7Hold as hold  # noqa: E402

W, H = 1920, 1080


def run(art, tag, r, arm, view):
    return os.path.join(art, f'i149-{tag}r{r}-{arm}-{view}-gi')


MASK_VIEW = {'m37glassoff': 'm37glass'}   # the mask's run: block E's witness at the same pinned eye and aim (the step review's M2)
TOLERANCE = 1.0
PREMISE_MM = 10.0   # a premise pair's own cameras at the capture at least this far apart (the step review's L1)


def pick(folder, view, t, kind='display'):
    entry = hold.aim_for(view)
    found, refusal = hold.held_pictures(folder, kind, aim=entry['point'] if entry else None)
    if refusal: raise ValueError(f'{os.path.basename(folder)}: {refusal}')
    p = min(found, key=lambda q: abs(q['game'] - t))
    if abs(p['game'] - t) > TOLERANCE: raise ValueError(f'{os.path.basename(folder)}: no {kind} picture within {TOLERANCE:g} s of {t:g} s (nearest {p["game"]:.2f} s)')
    return p['serial'], p['game']


def no_ser(folder):
    """no-rt-ser among the run's flags (baseline.json's effect_flags; Make-I149T7Sheet8's check)."""
    with open(os.path.join(folder, 'baseline.json'), encoding='utf-8-sig') as f:
        return 'no-rt-ser' in str(json.load(f).get('effect_flags', '')).split(',')


def picture(folder, serial):
    return np.fromfile(os.path.join(folder, f'world-{serial}-display.rgba'), np.uint8).reshape(H, W, 4)[:, :, :3].astype(np.int16)


def mask_of(folder, view, t):
    s, g = pick(folder, view, t, 'sums')
    a = np.fromfile(os.path.join(folder, f'world-{s}-gi-mean.rgba32f'), np.float32)
    if a.size != W * H * 4: raise ValueError(f'{folder}: sums of {a.size} floats at {s}')
    a = a.reshape(H, W, 4)
    m = np.isfinite(a[..., 1]) & (a[..., 1] > 0) & (a[..., 3] > 0) & ~((a[..., 0] >= 1e6) & (a[..., 2] >= 1e6))   # Make-I149T7Sheet8.fogged_mask's expression
    return m, g


def tile_shifts(x, y):
    """Each tile's shift (px) as picture_apart reads it (hold._shift, the same tiling and filters), None where it does not count."""
    lx, ly = hold._luma(x), hold._luma(y)
    th, tw = H // hold.TILES_Y, W // hold.TILES_X
    out = np.full((hold.TILES_Y, hold.TILES_X), np.nan)
    for j in range(hold.TILES_Y):
        for i in range(hold.TILES_X):
            u, v = lx[j * th:(j + 1) * th, i * tw:(i + 1) * tw], ly[j * th:(j + 1) * th, i * tw:(i + 1) * tw]
            if u.std() < hold.TILE_STD or v.std() < hold.TILE_STD: continue
            s, peak = hold._shift(u, v)
            if peak >= hold.TILE_PEAK: out[j, i] = s
    return out


def tile_abs(d):
    th, tw = H // hold.TILES_Y, W // hold.TILES_X
    a = np.abs(d).mean(axis=2)
    return np.array([[a[j * th:(j + 1) * th, i * tw:(i + 1) * tw].mean() for i in range(hold.TILES_X)] for j in range(hold.TILES_Y)])


def eye_from(folder):
    c = hold.last_capture(folder)
    return None if c is None else c.get('eye_from')


def measure(fa, fb, view_a, view_b, t, mask, premise=False):
    for f in (fa, fb):
        if not no_ser(f): raise ValueError(f'{os.path.basename(f)}: not on the pixel shader\'s programme (no-rt-ser off)')
    if premise and str(hold.held_aim(fa)) != str(hold.held_aim(fb)): raise ValueError(f'aims not alike: {hold.held_aim(fa)} against {hold.held_aim(fb)}')
    sa, ga = pick(fa, view_a, t); sb, gb = pick(fb, view_b, t)
    x, y = picture(fa, sa), picture(fb, sb)
    d = y - x
    va, vb = hold.held_view(fa), hold.held_view(fb)
    far, near = hold.held_apart(va, vb)
    oa, ob = hold.own_view(fa), hold.own_view(fb)
    own = hold.own_near(oa, ob)
    own_mm = None if oa is None or ob is None else float(np.linalg.norm(oa[12:15] - ob[12:15]) * 1000)
    if premise and not (own_mm is not None and own_mm >= PREMISE_MM): raise ValueError(f'not a premise pair: own cameras {own_mm} mm apart at the capture (under {PREMISE_MM:g})')
    ts = tile_shifts(x, y)   # picture_apart's rule over these (the median when at least half count, the largest): the 24 correlations once (the step review's L3)
    counted = ts[np.isfinite(ts)]
    enough = 2 * counted.size >= ts.size
    reg = (float(np.median(counted)) if enough else None, int(counted.size), ts.size, float(counted.max()) if enough else None)
    near_row = ts[-1][np.isfinite(ts[-1])]
    ta = tile_abs(d)
    j, i = np.unravel_index(np.argmax(ta), ta.shape)
    m = mask
    return {'serials': (sa, sb), 'games': (ga, gb), 'far': far, 'near': near, 'own_px': own, 'own_mm': own_mm,
            'eye_from': (eye_from(fa), eye_from(fb)), 'reg': reg[0], 'reg_counted': reg[1], 'reg_largest': reg[3],
            'near_row_shift': (float(np.median(near_row)) if near_row.size else None, int(near_row.size)),
            'mean': float(d.mean()), 'abs': float(np.abs(d).mean()),
            'mask_mean': (float(d[m].mean()) if m is not None and m.any() else None), 'mask_abs': (float(np.abs(d)[m].mean()) if m is not None and m.any() else None),
            'mask_share': (float(m.mean()) if m is not None else None),
            'near_abs': float(ta[-1].mean()), 'largest_tile': (float(ta[j, i]), int(j), int(i)), 'tiles_abs': ta, 'tile_shifts': ts, 'd': d, 'x': x, 'y': y}


def fmt(v, n=3):
    return 'none' if v is None else f'{v:.{n}f}'


def line(name, r):
    return (f'{name}: serials {r["serials"][0]}/{r["serials"][1]} at game {r["games"][0]:.2f}/{r["games"][1]:.2f} s; rows {r["far"]:.3f} px far, '
            f'{r["near"]:.3f} at 1 m; own cameras at the capture {fmt(r["own_px"], 2)} px at 1 m ({fmt(r["own_mm"], 1)} mm), eye_from '
            f'{fmt(r["eye_from"][0], 4)}/{fmt(r["eye_from"][1], 4)} m; registration median {fmt(r["reg"])} px ({r["reg_counted"]} tiles), largest tile '
            f'{fmt(r["reg_largest"])}, the bottom row\'s median {fmt(r["near_row_shift"][0])} ({r["near_row_shift"][1]} tiles); difference mean '
            f'{r["mean"]:+.3f} |{r["abs"]:.3f}| of 255 on the frame, on the mask {fmt(r["mask_mean"])} |{fmt(r["mask_abs"])}| ('
            f'{fmt(None if r["mask_share"] is None else 100 * r["mask_share"], 1)} %); the bottom row |{r["near_abs"]:.3f}|, the largest tile '
            f'|{r["largest_tile"][0]:.3f}| at row {r["largest_tile"][1]} column {r["largest_tile"][2]}')


def main():
    global TOLERANCE
    ap = argparse.ArgumentParser()
    ap.add_argument('--art', required=True); ap.add_argument('--tag', required=True); ap.add_argument('--mask-tag', default='')
    ap.add_argument('--games', default='60,70,80,90'); ap.add_argument('--sheet', default=''); ap.add_argument('--sheet-game', type=float, default=60.0)
    ap.add_argument('--tolerance', type=float, default=TOLERANCE)
    a = ap.parse_args()
    TOLERANCE = a.tolerance
    games = [float(g) for g in a.games.split(',')]
    pairs = [(f'floor {v}', (1, v), (2, v), False) for v in ('m30', 'road', 'm37glass', 'm37glassoff')]
    pairs += [(f'premise m37glass r{p} / m37glassoff r{q}', (p, 'm37glass'), (q, 'm37glassoff'), True) for p in (1, 2) for q in (1, 2)]
    kept, done = {}, {}
    for name, (ra, va), (rb, vb), premise in pairs:
        fa, fb = run(a.art, a.tag, ra, 'pt', va), run(a.art, a.tag, rb, 'pt', vb)
        for t in games:
            mask, mask_note = None, 'no mask asked'
            if a.mask_tag:   # the mask's run at the view's pinned eye (m37glassoff: m37glass's); without it the frame and tiles still measured (M2)
                mview = MASK_VIEW.get(va, va)
                try:
                    mask, mg = mask_of(run(a.art, a.mask_tag, 1, 'ptwit', mview), mview, t); mask_note = f'mask ptwit {mview} at game {mg:.2f} s'
                except (ValueError, OSError) as e:
                    mask_note = f'no mask ({e})'
            try:
                r = measure(fa, fb, va, vb, t, mask, premise)
            except (ValueError, OSError) as e:
                print(f'{name} at {t:g} s: left out: {e}'); continue
            text = line(f'{name} at {t:g} s', r) + f'; {mask_note}'
            if premise:   # the tiles past the floors (1.5 x the larger of m37glass's and m37glassoff's floors at that tile, the same time)
                floors = [done.get((f'floor {v}', t)) for v in ('m37glass', 'm37glassoff')]
                floors = [f['tiles_abs'] for f in floors if f is not None]
                if floors:
                    bar = 1.5 * np.maximum.reduce(floors)
                    past = np.argwhere(r['tiles_abs'] > bar)
                    text += (f'; tiles past 1.5 x the floor ({len(floors)} floor(s)): {len(past)} of {r["tiles_abs"].size}'
                             + (' at ' + ', '.join(f'r{j}c{i} |{r["tiles_abs"][j, i]:.2f}| against {bar[j, i] / 1.5:.2f}' for j, i in past) if len(past) else ''))
                else:
                    text += '; no floor at this time (tiles not compared)'
            print(text)
            done[(name, t)] = r
            if t == a.sheet_game: kept[name] = r
    if a.sheet and kept:
        from PIL import Image, ImageDraw, ImageFont
        font, big = ImageFont.truetype('C:/Windows/Fonts/arial.ttf', 16), ImageFont.truetype('C:/Windows/Fonts/arial.ttf', 22)
        sc, pad, head, foot = 0.25, 10, 40, 30
        cw, ch = int(W * sc), int(H * sc)
        small = lambda p: Image.fromarray(np.clip(p, 0, 255).astype(np.uint8)).resize((cw, ch), Image.LANCZOS)
        rows = []
        for name, r in kept.items():
            diff = np.clip(128 + 8 * r['d'], 0, 255)
            row = Image.new('RGB', (pad + 3 * (cw + pad), head + ch + foot), (16, 16, 16)); dr = ImageDraw.Draw(row)
            title = name.replace('floor', 'plancher (même bras, deux passages)').replace('premise', 'prémisse (œil fixé, corps à 3 cm)')
            dr.text((pad, 8), f'{title} ; jeu {r["games"][0]:.1f}/{r["games"][1]:.1f} s ; caméras propres à la capture {fmt(r["own_mm"], 1)} mm', fill=(235, 235, 235), font=big)
            for k, (img, text) in enumerate(((small(r['x']), 'premier'), (small(r['y']), 'second'),
                                             (small(diff), f'second − premier x8 : |{r["abs"]:.2f}| image, |{r["near_abs"]:.2f}| rangée basse, |{r["largest_tile"][0]:.2f}| plus grande tuile'))):
                row.paste(img, (pad + k * (cw + pad), head)); dr.text((pad + k * (cw + pad), head + ch + 4), text, fill=(220, 220, 220), font=font)
            rows.append(row)
        sheet = Image.new('RGB', (max(r.width for r in rows), sum(r.height for r in rows)), (16, 16, 16))
        top = 0
        for r in rows: sheet.paste(r, (0, top)); top += r.height
        sheet.save(a.sheet); print(a.sheet, sheet.size)


if __name__ == '__main__':
    main()
