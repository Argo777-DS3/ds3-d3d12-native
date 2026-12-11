# I-0149 T4, H6 (DESIGN §7): the water layer under RR, from the bursts of blocks WH (still) and WM (moving): a copy of T2's
# Analyse-T2-H1.py (itself I-0148's Analyse-H1-S7.py), its blocks scaled to the picture (8 x 6) and each run's motion added: the mean
# absolute frame-to-frame change of Y over the burst (a WM burst that did not move reads as a still one). Arms: ptnodiel (DS3's t55),
# pt (the traced t55), pthalf (rt-path-water-half, the positive control: path_water's texels kept with probability ½, weighted 2). --roi the water's region.
# Each run's frame rate near its burst (the mean of the 120-frame native_frame_times window holding its middle, not the burst's own;
# nan when none). Still mode prints, before its blocks, the largest step of all its runs and of each arm (each run's on its line).
# --moving (block WM): --still required (no default: set it above the largest step of WH's still bursts at the same view and frame
# cap, 30 frames a second, with a margin: the arms' own maximum, pthalf's added noise apart; it is written in the output), a run
# marked INVALID in every table unless it has a burst window row and its burst is whole (serials first to first+31; a run without
# the row or under 16 frames listed and « absent » in the tables, not analysed) and its motion and every one of its first three and last three steps reach
# --still (a turn that missed part of the burst: which edge is named); no block comparison (a moving
# burst's std is the picture's own change); instead each arm's first valid run's frames 0, 15, 31 over each --roi side by side
# (trail-<view>-<roi>.png), for the eye. Motion over consecutive serials only; the default control box scaled to --size.
# Usage: python -I Analyse-T4-H6.py <out folder> --view <name> --base pt --runs <arm>=<run>[,<run>...] ... [--roi name=x:y:w:h ...]
#        [--control x:y:w:h] [--size 1920x1080]
import argparse, json, os, sys
import numpy as np

ap = argparse.ArgumentParser()
ap.add_argument('out'); ap.add_argument('--view', required=True)
ap.add_argument('--runs', nargs='+', required=True); ap.add_argument('--roi', nargs='*', default=[])
ap.add_argument('--control', default='');ap.add_argument('--moving', action='store_true');ap.add_argument('--still', type=float); ap.add_argument('--base', default='pt'); ap.add_argument('--size', default='1920x1080')
a = ap.parse_args()
if a.moving and a.still is None:
    ap.error('--moving needs --still (from the still bursts of WH at the same view, arms and frame cap)')
W, H = (int(v) for v in a.size.split('x'))
if not a.control:
    a.control = f'{W*1620//1920}:{H*975//1080}:{W*270//1920}:{H*60//1080}'   # a still part of the HUD at 1920x1080, scaled

def burst(run):
    first = None
    with open(os.path.join(run, 'startup.jsonl'), encoding='utf-8', errors='replace') as f:
        for line in f:
            if '"world_burst_window"' in line:
                first = json.loads(line)['from']
    if first is None:
        if a.moving:   # listed INVALID, not analysed (the seventh review's M1: a game closed before the release)
            return None, 0, [], None, None, float('nan'), float('nan'), (float('nan'), float('nan')), float('nan')
        raise SystemExit(f'{run}: no world_burst_window row')
    ys, missing, serials = [], [], []
    for s in range(first, first + 32):
        p = os.path.join(run, f'world-{s}.rgba')
        if not os.path.exists(p):
            missing.append(s); continue
        px = np.fromfile(p, dtype=np.uint8).reshape(H, W, 4)[:, :, :3].astype(np.float32)
        ys.append(px[:, :, 0] * 0.2126 + px[:, :, 1] * 0.7152 + px[:, :, 2] * 0.0722); serials.append(s)
    if len(ys) < 16:
        if a.moving:   # listed INVALID, not analysed (the sixth review's L2)
            return first, len(ys), missing, None, None, float('nan'), float('nan'), (float('nan'), float('nan')), float('nan')
        raise SystemExit(f'{run}: {len(ys)} burst frames (missing {missing[:5]}...)')
    st = np.stack(ys).std(axis=0)
    rate = float('nan')   # the frame rate near the burst: the mean of the native_frame_times window (120 frames) holding its middle
    with open(os.path.join(run, 'startup.jsonl'), encoding='utf-8', errors='replace') as f:
        for line in f:
            if '"native_frame_times"' in line:
                r = json.loads(line)
                if r['frame'] - r['frames'] <= first + 16 <= r['frame']:
                    rate = 1000.0 / r['ms_mean_stdev'][0]
    steps = [np.abs(ys[k + 1] - ys[k]).mean() for k in range(len(ys) - 1) if serials[k + 1] == serials[k] + 1]   # consecutive serials only
    motion = float(np.mean(steps)) if steps else float('nan')
    whole = not missing   # every serial from first to first+31: the edges' steps are the burst's own
    head = min(steps[:3]) if whole else float('nan'); tail = min(steps[-3:]) if whole else float('nan')   # each step, not their mean: a turn from the first frame to the last
    return first, len(ys), missing, st, np.stack(ys).mean(axis=0), motion, rate, (float(head), float(tail)), (float(max(steps)) if steps else float('nan'))

def box(spec):
    x, y, w, h = (int(v) for v in spec.split(':')); return slice(y, y + h), slice(x, x + w)

regions = [('whole', (slice(0, H), slice(0, W)))] + [(r.split('=')[0], box(r.split('=')[1])) for r in a.roi] + [('control', box(a.control))]
modes = {}
for spec in a.runs:
    m, rs = spec.split('='); modes[m] = [r for r in rs.split(',') if r]
lines = [f'H6, view {a.view}: each pixel\'s std of Y over the burst (32 frames), mean | median over the region, per run' + (f'; moving, --still {a.still}' if a.moving else '')]
res, firsts, valid, tops, arm_tops = {}, {}, {}, [], {}
for m, rs in modes.items():
    for r in rs:
        first, n, missing, st, mean, motion, rate, (head, tail), top = burst(r)
        res[(m, r)] = st; firsts[r] = first; tops.append(top); arm_tops.setdefault(m, []).append(top)
        why = [] if not a.moving else (['no burst window row'] if first is None else ['not whole (' + str(len(missing)) + ' frames missing)'] if missing else ['still overall'] * (not motion >= a.still) + ['still at its start'] * (not head >= a.still) + ['still at its end'] * (not tail >= a.still))
        valid[r] = not why
        if st is None:
            lines.append(f'{m:10s} {os.path.basename(r)} burst from {first}, {n} frames: INVALID (' + ', '.join(why) + '), not analysed'); continue
        lines.append(f'{m:10s} {os.path.basename(r)} burst from {first}, {n} frames{" (missing " + str(len(missing)) + ")" if missing else ""}, mean Y {mean.mean():.2f}, motion {motion:.2f} (least of the first three steps {head:.2f}, of the last three {tail:.2f}, largest step {top:.2f}), ' + (f'{rate:.1f} frames/s (the mean of the 120-frame window holding the burst' + chr(39) + 's middle, not the burst' + chr(39) + 's own)' if rate == rate else 'no frame-times window') + ('' if valid[r] else ' INVALID (' + ', '.join(why) + ('' if missing else ': the turn missed part of the burst') + ')'))
lines.append('')
for name, (ys, xs) in regions:
    lines.append(f'[{name}]')
    for m, rs in modes.items():
        vals = [(f'{res[(m, r)][ys, xs].mean():.3f}', f'{float(np.median(res[(m, r)][ys, xs])):.3f}') if res[(m, r)] is not None else ('absent', 'absent') for r in rs]
        marks = ['' if valid[r] else ' INVALID' for r in rs]   # one entry per run, in --runs order: a run not analysed reads « absent »
        lines.append(f'  {m:10s} mean ' + ', '.join(v[0] + k for v, k in zip(vals, marks)) + '  | median ' + ', '.join(v[1] + k for v, k in zip(vals, marks)))
if a.moving:   # the trail for the eye: each arm's first valid run, frames 0, 15, 31 over each roi
    from PIL import Image
    os.makedirs(a.out, exist_ok=True)
    for name, (ys, xs) in regions[1:-1] or regions[:1]:
        rows = []
        for m, rs in modes.items():
            r = next((r for r in rs if valid[r]), None)
            if r is None:
                lines.append(f'  {m}: no valid run for the trail'); continue
            tiles = []
            for k in (0, 15, 31):
                q = os.path.join(r, f'world-{firsts[r] + k}.rgba')
                if not os.path.exists(q):
                    lines.append(f'  {m}: {os.path.basename(r)} frame {k} missing, a black tile')
                px = np.fromfile(q, dtype=np.uint8).reshape(H, W, 4)[ys, xs, :3] if os.path.exists(q) else np.zeros((ys.stop - ys.start, xs.stop - xs.start, 3), np.uint8)
                tiles.append(px)
            rows.append(np.concatenate(tiles, axis=1))
        if rows:
            Image.fromarray(np.concatenate(rows, axis=0)).save(os.path.join(a.out, f'trail-{a.view}-{name}.png'))
            lines.append(f'trail-{a.view}-{name}.png: rows ' + ', '.join(m for m in modes if any(valid[r] for r in modes[m])) + '; columns frames 0, 15, 31')
    out = os.path.join(a.out, f'h6-moving-{a.view}.txt')
    open(out, 'w', encoding='utf-8').write('\n'.join(lines) + '\n'); print('\n'.join(lines)); sys.exit(0)
# blocks (still bursts)
lines.append(f'\nthe largest step of all these runs (for WM' + chr(39) + f's --still, at the same frame cap): {np.nanmax(tops):.3f}; per arm: ' + ', '.join(f'{m} {np.nanmax(v):.3f}' for m, v in arm_tops.items()))
ctrl = [res[k][box(a.control)].mean() for k in res]
cspread = max(ctrl) - min(ctrl)
lines.append(f'\nthe control region\'s mean std across all runs: {min(ctrl):.3f} to {max(ctrl):.3f} (spread {cspread:.3f})')
base = a.base
for m in modes:
    if m == base:
        continue
    lines.append(f'\nblocks where {m} differs from {base} (every repeat beyond every other, by more than the control\'s spread):')
    count = 0
    for by in range(6):
        for bx in range(8):
            bh, bw = H // 6, W // 8
            sl = (slice(by * bh, by * bh + bh), slice(bx * bw, bx * bw + bw))
            bv = [res[(base, r)][sl].mean() for r in modes[base]]
            mv = [res[(m, r)][sl].mean() for r in modes[m]]
            if min(mv) > max(bv) + cspread or max(mv) < min(bv) - cspread:
                count += 1
                lines.append(f'  ({by},{bx}: y{by*bh}-{by*bh+bh}, x{bx*bw}-{bx*bw+bw}) {base} ' + ', '.join(f'{v:.3f}' for v in bv) + f' | {m} ' + ', '.join(f'{v:.3f}' for v in mv))
    lines.append(f'  {count} of 48 blocks')
os.makedirs(a.out, exist_ok=True)
out = os.path.join(a.out, f'h6-{a.view}.txt')
open(out, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
print('\n'.join(lines))
# a sheet: each mode's first repeat's std map (x8, clipped 0-255) side by side
maps = [np.clip(res[(m, modes[m][0])] * 8, 0, 255).astype(np.uint8) for m in modes]
sheet = np.concatenate(maps, axis=1)
try:
    from PIL import Image
    Image.fromarray(sheet).save(os.path.join(a.out, f'sheet-h6-{a.view}.png'))
except ImportError:
    sheet.tofile(os.path.join(a.out, f'sheet-h6-{a.view}.gray'))
