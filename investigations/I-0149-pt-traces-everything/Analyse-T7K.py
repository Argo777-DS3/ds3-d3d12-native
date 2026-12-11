# I-0149 T7a's red patch (RESULT-08-T7 block F: T7a's net over the reference's on m30's wet floor, left of the bonfire) split by block K's
# three witnesses (ptwit: T7a, K 6 and the cell's sun visibility; ptwitrefsun: K 6 and each tap's sun traced; ptwitref: K 32 and the sun
# traced), two repeats each; block U the same arms at the Road's held view (--view road). Per pixel net = (red - blue) / (32 green) over
# the frames summed (Read-I149T7Witness.py's), at pixels with at least --min-frames frames, forward-lit (green > 0) and finite in every
# run compared, and whose forward legs' mean luma (green / frames x 4) is at least --floor (block F's largest nets were on near-black legs:
# the measure's denominator, not T7a's).
# Pairs: the sun's share (ptwit - ptwitrefsun, the same K), the taps' share (ptwitrefsun - ptwitref, the same traced sun), the whole
# (ptwit - ptwitref), and each arm against its repeat (the run-to-run floor). For each pair the whole frame's line, and at m30 alone the
# patch's box and a control box (the stones right of the player; the boxes mean nothing at another view): the mean signed difference,
# its p50 and p90 by absolute value, the share above 1 point; and the pair's map (--maps: red where the first is higher, blue lower, from
# 128 at 1 point to 255 at 25).
# Which frames: --frame <serial> reads each run's cumulative sums at that world serial (block K d3's reading). A serial is not a game
# time when the arms' frame rates differ (the reference renders fewer frames a second: K d3's controller frames 2713 against 3682 in
# ptwit r1, a fourth fewer), and the scene the witness sees moves with the game's time. --game <t1>,<t2> reads instead the frames
# summed between two game times: each run's world pictures with world-pictures-game.flag (one at each 10 s of NativeSimulationTime's
# now, the engine's tick deltas summed, for the first 8 steps: the pictures' cap; the medium's wind, dust and motes phase and
# FC_GlobalTime follow it, the effects not) carry a world_picture_time row (serial, game_s, and scene_s the drawn scene's copy, matched
# on when present, its gap to game_s printed); the picture nearest
# each time is taken, after the run's last camera_hold_capture serial if it held its camera, and the sums at t2 minus those at t1 are
# the window's (a pixel whose count does not grow, whose count at t2 is not above the serials between the picks (a restart), or
# with a non-finite leg at either end, left out). A pick more than --tolerance
# seconds from its time is UNMATCHED, said on its run's line and on every pair that uses it.
# Usage: python Analyse-T7K.py --root <I-0066 artifacts> --tag <the block's label part, e.g. t7kd1> (--frame <serial> | --game <t1>,<t2>)
#        [--view m30|road] [--tolerance 1] [--size 1920x1080] [--maps <folder>]
import argparse, os, sys
import numpy as np

PATCH = (160, 740, 700, 960)      # x0, y0, x1, y1 at 1920x1080, m30: block F's red patch on the wet floor (ptwit-vs-ptwitref-2400.png)
CONTROL = (1100, 760, 1500, 960)  # m30: the stones right of the player, blue in block F's map

# The hold's refusals, its proof at each picture and the held views' distance: T7Hold.py, the one copy (the final review's L4), from this
# script's own folder (python -I leaves it off the path).
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import T7Hold as hold  # noqa: E402
hold_refusal, held_view = hold.hold_refusal, hold.held_view


def load(folder, serial, w, h):
    path = os.path.join(folder, f'world-{serial}-gi-mean.rgba32f')
    a = np.fromfile(path, dtype=np.float32)
    if a.size != w * h * 4: sys.exit(f'{path}: {a.size} floats, expected {w * h * 4}')
    return a.reshape(h, w, 4)

def window(folder, times, tolerance, w, h, aim=None):
    # The pictures after the hold, each proven held (T7Hold.held_pictures: the held calls grown up to each, no sums restart between them,
    # at least three: the final review's M1, L2, L3); a run that never asked the hold (block K at m30) gives all its timed pictures.
    # legacy: an older run (no restart counts in its rows) re-read with the per-pixel restart check alone, said on its line.
    found, refusal = hold.held_pictures(folder, 'sums', unheld=True, legacy=True, aim=aim)   # aim: the view's (aims.json), or the recorded one
    if refusal:   # this run left out (its pairs say "a run missing"), the others read (the merge's final review L12)
        print(f'{os.path.basename(folder)}: {refusal}: left out'); return None, True
    pics = [(p['serial'], p['game'], p['clock']) for p in found]
    chosen = [min(pics, key=lambda p: abs(p[1] - t)) for t in times]
    unmatched = any(abs(c[1] - t) > tolerance for c, t in zip(chosen, times)) or chosen[0][0] >= chosen[1][0]
    # The GI mean's restarts between the two pictures used (the step review's M2: not over the whole run, whose camera may still restart
    # the sums shortly before its first pictures); an older run's rows have none: the per-pixel check below alone, said.
    by_serial = {p['serial']: p for p in found}
    why = hold.restarts_between(by_serial[chosen[0][0]], by_serial[chosen[1][0]])
    if why and not why.startswith('NO RESTART'):
        print(f'{os.path.basename(folder)}: {why}: left out'); return None, True
    if why: print(f'{os.path.basename(folder)}: {why}: the per-pixel restart check alone')
    window.last = chosen[1][0]   # the later picture: its display picture registers the pair (T7Hold.pair_apart)
    print(f'{os.path.basename(folder)}: serials {chosen[0][0]} and {chosen[1][0]} at game {chosen[0][1]:.2f} and {chosen[1][1]:.2f} s'
          f' (the clock {chosen[0][2] - chosen[0][1]:+.3f} and {chosen[1][2] - chosen[1][1]:+.3f} s ahead of the drawn scene)'
          f'{" UNMATCHED" if unmatched else ""}')
    a0, a1 = load(folder, chosen[0][0], w, h), load(folder, chosen[1][0], w, h)
    bad = ~np.isfinite(a0).all(axis=2) | ~np.isfinite(a1).all(axis=2) | ((a0[..., 0] >= 1e6) & (a0[..., 2] >= 1e6)) | ((a1[..., 0] >= 1e6) & (a1[..., 2] >= 1e6))
    # A restart between the picks (a camera change, a frame gap, an estimator change: the sums start again) leaves at t2 at most the
    # frames drawn since t1: a pixel is kept only if its count at t2 exceeds the serials between the picks (the fifth step review's M2).
    d = a1 - a0; d[..., 3] = np.where(bad | (d[..., 3] <= 0) | (a1[..., 3] <= chosen[1][0] - chosen[0][0]), 0, d[..., 3])
    return d, unmatched

def net(a, min_frames, floor):
    r, g, b, n = a[..., 0], a[..., 1], a[..., 2], a[..., 3]
    ok = (n >= min_frames) & (g > 0) & np.isfinite(g) & ~((r >= 1e6) & (b >= 1e6)) & np.isfinite(r) & np.isfinite(b) & (g * 4 / np.maximum(n, 1) >= floor)   # Read-I149T7Witness.py's exclusions
    return np.where(ok, (r - b) / (32 * np.maximum(g, 1e-30)), 0.0), ok

def stats(d, ok, box=None):
    m = ok.copy()
    if box:
        x0, y0, x1, y1 = box; sel = np.zeros_like(m); sel[y0:y1, x0:x1] = True; m &= sel
    v = d[m]
    if not v.size: return 'no pixel'
    av = np.abs(v)
    return f'{v.size} px, mean {v.mean():+.4f}, |d| p50 {np.percentile(av, 50):.4f} p90 {np.percentile(av, 90):.4f}, above 0.01 {100 * (av > 0.01).mean():.1f} %'

def save_map(path, d, ok):
    mag = np.clip(128 + 127 * (np.log(np.maximum(np.abs(d), 1e-9) / 0.01) / np.log(25)), 128, 255).astype(np.uint8)
    img = np.zeros(d.shape + (3,), np.uint8)
    big = ok & (np.abs(d) >= 0.01)
    img[ok & ~big] = 64
    img[big & (d > 0), 0] = mag[big & (d > 0)]
    img[big & (d < 0), 2] = mag[big & (d < 0)]
    from PIL import Image
    Image.fromarray(img).save(path)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--root', required=True); ap.add_argument('--tag', required=True)
    which = ap.add_mutually_exclusive_group(required=True); which.add_argument('--frame'); which.add_argument('--game')
    ap.add_argument('--view', default='m30'); ap.add_argument('--tolerance', type=float, default=1.0)
    ap.add_argument('--size', default='1920x1080'); ap.add_argument('--min-frames', type=float, default=50)
    ap.add_argument('--floor', type=float, default=1e-3); ap.add_argument('--maps', default='')
    # The APART bar's shift test (the fourth merge's integrity review L2, stored): with --shift 1,2 each compared pair's frame mean again with
    # its second run's map moved by k px right, down and both (np.roll, the edge rows wrapped then dropped), and the change against the
    # unmoved mean: how far a framing gap of k px moves the means the APART pairs keep.
    ap.add_argument('--shift', default='')
    ap.add_argument('--recorded-aim', action='store_true', help='an older slot: each run read with the aim it recorded (said), not aims.json\'s')
    a = ap.parse_args(); w, h = (int(x) for x in a.size.split('x'))
    if any(int(v) <= 0 for v in a.shift.split(',') if v): sys.exit('--shift: positive pixel counts only (a negative one would read wrapped pixels)')
    times = [float(t) for t in a.game.split(',')] if a.game else None
    aim = hold.aim_point(a.view, a.recorded_aim)
    if a.recorded_aim: print('--recorded-aim: the runs read with the aims they recorded, not aims.json\'s; a pair whose recorded aims differ compares nothing')
    if times and (len(times) != 2 or times[0] >= times[1]): sys.exit('--game <t1>,<t2> with t1 < t2')
    runs, unmatched, views, aims, pictures, owns = {}, {}, {}, {}, {}, {}
    for arm in ('ptwit', 'ptwitrefsun', 'ptwitref'):
        for r in (1, 2):
            folder = os.path.join(a.root, f'i149-{a.tag}r{r}-{arm}-{a.view}-gi')
            if not os.path.isdir(folder): continue
            if a.recorded_aim: print(f'{os.path.basename(folder)}: recorded aim {hold.held_aim(folder)}')
            refusal = hold_refusal(folder, aim)   # the view's aim from aims.json, or (--recorded-aim) the one each run recorded
            if refusal: print(f'{os.path.basename(folder)}: {refusal}{"" if refusal.startswith(("AIM", "NOT AIMED")) else " (the runner fails it)"}: left out'); continue
            if not times and hold.asked_hold(folder):   # --frame on a held run: one of its proven held pictures (M1; before the hold: not the held view)
                found, refusal = hold.held_pictures(folder, 'sums', legacy=True, aim=aim)
                if refusal or int(a.frame) not in [p['serial'] for p in found]:
                    print(f'{os.path.basename(folder)}: frame {a.frame} not a proven held picture ({refusal or "not among " + str([p["serial"] for p in found])}): left out'); continue
                if any(p['restarts'] < 0 for p in found):   # legacy said on the reader's line (the second step review's L2)
                    print(f'{os.path.basename(folder)}: NO RESTART STATE (an older build): no restart check on --frame (the sums since the last restart; --min-frames only)')
            if times:
                sums, unmatched[(arm, r)] = window(folder, times, a.tolerance, w, h, aim)
                if sums is None: continue
            else:
                if not hold.asked_hold(folder):   # an unheld run's frame: no picture proof, no restart state read (the third step review's L3)
                    print(f'{os.path.basename(folder)}: unheld, frame {a.frame}: no restart check on --frame (the sums since the last restart; --min-frames only)')
                sums, unmatched[(arm, r)] = load(folder, a.frame, w, h), False
            runs[(arm, r)] = net(sums, a.min_frames, a.floor); views[(arm, r)] = held_view(folder); aims[(arm, r)] = hold.held_aim(folder)
            owns[(arm, r)] = hold.own_view(folder)   # the arm's own camera (pinned eyes: the rows' near is 0 by construction), printed
            pictures[(arm, r)] = hold.display_picture(folder, window.last if times else int(a.frame))
    label = a.frame if a.frame else f'g{a.game.replace(",", "-")}'
    pairs = [('sun share (ptwit - ptwitrefsun)', ('ptwit', 1), ('ptwitrefsun', 1)), ('taps share (ptwitrefsun - ptwitref)', ('ptwitrefsun', 1), ('ptwitref', 1)),
             ('whole (ptwit - ptwitref)', ('ptwit', 1), ('ptwitref', 1))] + [(f'floor {arm} (r1 - r2)', (arm, 1), (arm, 2)) for arm in ('ptwit', 'ptwitrefsun', 'ptwitref')]
    for name, x, y in pairs:
        if x not in runs or y not in runs: print(f'{name}: a run missing'); continue
        d = runs[x][0] - runs[y][0]; ok = runs[x][1] & runs[y][1]
        # the held views of the pair (the merge fixes' step review L4), at the runner's 1080 lines (the fourth step review's L3) and its bars:
        # far above 2 px DIFFER (the pair's own two views; the runner's is against the slot's first arm): nothing of the pair compares; else the
        # largest of far, near and the pictures' registration (T7Hold.pair_apart) above 0.25 px APART (the means compare, not the spreads or
        # the map: only the means are printed, no map); a pair with one held view only does not compare
        if (views[x] is None) != (views[y] is None): print(f'{name}: one run held, the other not: nothing compares'); continue
        if aims[x] != aims[y]: print(f'{name}: aims {aims[x]} and {aims[y]}: nothing compares'); continue
        # the registration on their display pictures at the pictures used (an unheld pair: printed, no bar: the means only)
        far, near, reg, value = hold.pair_apart(views[x], views[y], pictures[x], pictures[y])
        own = hold.own_near(owns[x], owns[y])
        apart = None if far is None else (far, near)
        differ = apart is not None and far > hold.DIFFER_PX
        tag = ' DIFFER: nothing compares' if differ else (' APART: the means only' if value is not None and value > hold.APART_PX else '')
        held = (f' (held views {far:.2f} px apart far, {near:.2f} px at 1 m of depth, registration {"none" if reg is None else f"{reg:.3f} px"}{"" if own is None else f", own cameras at the capture {own:.2f} px at 1 m (printed, not a bar)"}{tag})' if apart is not None
                else f' (unheld, registration {"not measured" if reg is None else f"{reg:.3f} px"}: nothing shows one view, the means only)')
        # an unheld pair: no rows, and the registration's median does not see an eye's translation (T7Hold's header): the means only
        print(f'{name}{" UNMATCHED (a pick off its game time)" if unmatched[x] or unmatched[y] else ""}{held}')
        if differ: continue
        means = value is None or value > hold.APART_PX   # value None: an unheld pair, nothing shows one view
        shown = (lambda t: t.split(', |d|')[0]) if means else (lambda t: t)
        if a.view == 'm30': print(f'  patch   {shown(stats(d, ok, PATCH))}\n  control {shown(stats(d, ok, CONTROL))}')
        print(f'  frame   {shown(stats(d, ok))}')
        for k in [int(v) for v in a.shift.split(',') if v]:   # checked after parse_args (the second step review's L3)
            for name_k, dx, dy in (('right', k, 0), ('down', 0, k), ('both', k, k)):
                ys, yok = np.roll(runs[y][0], (dy, dx), axis=(0, 1)), np.roll(runs[y][1], (dy, dx), axis=(0, 1))
                keep = runs[x][1] & yok; keep[:max(dy, 0)] = False; keep[:, :max(dx, 0)] = False
                base, moved = float(d[ok].mean()), float((runs[x][0] - ys)[keep].mean())
                print(f'  shift {k} px {name_k}: frame mean {moved:+.4f} against {base:+.4f} ({moved - base:+.4f})')
        if a.maps and means: print(f'  no map ({name}: {"nothing shows one view" if value is None else "APART"})')
        if a.maps and not means: save_map(os.path.join(a.maps, f'{a.view}-{x[0]}r{x[1]}-vs-{y[0]}r{y[1]}-{label}.png'), d, ok)

if __name__ == '__main__': main()
