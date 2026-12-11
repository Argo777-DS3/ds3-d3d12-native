"""I-0149 T7a's camera hold, read from a run's journal: the one copy of the hold's refusals, its proof at each picture and the held views'
distance (the fourth merge's final review M1, L1 to L4), used by Run-I149T7.ps1 (`check`), Analyse-T7K.py, Make-I149T7FogSheet.py,
Make-I149T7Sheet8.py and Check-I149AimedView.py (imported: they put this script's own folder on their path, so `python -I` still finds it).

The proof at each picture (M1; builds from lane B's fourth thread, `build-t7e1` on): each world_picture_time row carries camera-hold's state as
its frame is handed on (hold_capture, hold_calls, hold_serial) and the GI mean's restarts so far (mean_restarts). A run's pictures after its
last capture are taken only if, at every one of them, the capture held is that last capture, the held calls have grown since the picture
before (since the capture for the first), and the last held call came 0 to HOLD_GAP world frames before the picture (the frames in flight
between the camera's update and the picture's hand-over: measured 1 at block E e1's 22 pictures and e3's 76, the gaps printed); the clock (game_s) strictly increasing over the pictures (the step review's M1). With the sums (kind `sums`): every picture's row
carries mean_restarts (else NO RESTART STATE, unless legacy: an older run re-read, the readers' per-pixel check alone, said), and in a held run
no GI mean restart between its first and last picture after the capture (L3; the frames still in flight at a picture are not counted, so
the readers' own per-pixel check stays); in an unheld run (block K: its camera's last restarts land shortly before its first pictures, the
step review's M2) only between the two pictures a reader uses (restarts_between). A run whose camera-hold.flag was refused at setup is
refused (the step review's L3), in hold_refusal (the second step review's L1: every reader). At least MIN_PICTURES pictures after the capture
(L2, as the runner).

The aim (camera-hold-aim.txt, the second step review's M2): a run whose camera_hold row names an aim is refused unless the reader expects one
(aim: a point, its view's in aims.json, or 'any'), and then unless its last capture says aimed (not aim_refused); a reader expecting a
point refuses a run that read none (the file unparseable or never written: AIM NOT READ) or another point. A stale file left by a killed
slot is so refused by every reader expecting no aim or a point, the runner included; an 'any' reader (Check-I149AimedView.py) takes an
unaimed run and an aimed one alike, the latter only with its capture aimed. The aimed views and their points: aims.json, beside this
script, the one table (aim_for, which validates its entry; the runner writes its point and eye, the readers require them). An entry with
an eye (the held position pinned, the module's header) also refuses a last capture whose eye was refused (EYE REFUSED: the captured
position over 5 cm from it) or that carries no distance (NO EYE DISTANCE).

Usage (the runner): python -I T7Hold.py check --folder <run> --kind rgba|display|sums [--against <run>] [--unheld] [--aim "x y z [ex ey ez]"|any]
  prints one JSON line: refusal (null or the reason), pictures (their serials), calls, gaps, restarts, the last capture (its number, serial,
  cause, and the later captures armed by a camera object) and far, near (px) against --against with differ (far above DIFFER_PX) and apart
  (either above APART_PX): the runner's bars, the rows' alone (the readers add the pictures' registration: pair_apart), and own (the
  arms' own cameras at the capture, own_near: null without `captured`, printed, never a bar); --unheld for a
  block that never holds. python -I T7Hold.py selftest --picture <display file>: picture_apart's own check (exit 1 on a failure).
"""
import argparse
import json
import math
import os
import sys

import numpy as np

HOLD_GAP = 3        # world frames between the last held call and a picture's hand-over, at most
MIN_PICTURES = 3    # pictures after the last capture, at least
FILES = {'rgba': 'world-{}.rgba', 'display': 'world-{}-display.rgba', 'sums': 'world-{}-gi-mean.rgba32f'}


def rows(folder, event):
    out = []
    with open(os.path.join(folder, 'startup.jsonl'), encoding='utf-8', errors='replace') as f:
        for line in f:
            if f'"event":"{event}"' in line:
                try:
                    out.append(json.loads(line))
                except ValueError:
                    pass
    return out


def hold_refusal(folder, aim=None):
    """The hold's refusals read from the run's journal: a camera_hold_armed row naming a capture after the last one (the view freed, no
    capture since: a teleport, a new camera object, or the clock gone back after the capture, L1), a witness teleport applied after the last
    capture (block T d10b's roadwoods), the hold asked (its start row) and never captured, a capture row without its serial (a build older
    than the armed row). A hold row that does not parse (a crashed run's last line) refuses the run (JOURNAL). The reason, or None (also for a
    run without the hold). Then the setup's refusal of camera-hold.flag and the aim (the module's header)."""
    cap_line, tele_line, last_cap, armed, on, aimed_at = -1, -1, None, [], False, None
    try:
        with open(os.path.join(folder, 'startup.jsonl'), encoding='utf-8', errors='replace') as f:
            for i, line in enumerate(f):
                if '"event":"camera_hold_capture"' in line: cap_line, last_cap = i, json.loads(line)
                elif '"event":"witness_teleport","applied":true' in line: tele_line = i
                elif '"event":"camera_hold_armed"' in line: armed.append(json.loads(line))
                elif '"event":"camera_hold","on":true' in line:
                    r = json.loads(line); on = True
                    aimed_at = (r['aim'] + (r.get('eye') or [])) if r.get('aim') else None   # the point, then the eye when pinned
    except ValueError:
        return 'JOURNAL (a hold row that does not parse)'
    except OSError:
        return 'NO JOURNAL'
    if hold_flag_refused(folder): return 'HOLD REFUSED AT SETUP (camera-hold.flag on false)'
    if last_cap is None: return 'HOLD NONE (the hold asked, no capture)' if on else None
    if 'serial' not in last_cap or 'capture' not in last_cap: return 'NO SERIAL (a build older than the armed row)'
    late = [r for r in armed if int(r['capture']) > int(last_cap['capture'])]
    if late: return f'RE-ARMED after the last capture (serial {late[0].get("serial")}, by {late[0].get("armed")})'
    if tele_line > cap_line: return 'TELEPORT-AFTER-HOLD'
    if aimed_at is not None:
        if aim is None: return f'AIMED at {aimed_at} (camera-hold-aim.txt read; this reader expects no aim: a stale file?)'
        if aim != 'any' and (len(aimed_at) != len(aim) or max(abs(float(x) - float(y)) for x, y in zip(aimed_at, aim)) > 0.01): return f'AIM {aimed_at}, not the one asked {aim}'
        if last_cap.get('aim_refused'): return 'AIM REFUSED (the capture kept its view: the point near the vertical, or rows without the signs)'
        if not last_cap.get('aimed'): return 'NOT AIMED (the capture row says neither aimed nor aim_refused)'
        if len(aimed_at) == 6:   # the eye pinned: only within the module's bar of the captured position (eye_from)
            if last_cap.get('eye_refused'): return f'EYE REFUSED (the captured position {last_cap.get("eye_from")} m from the eye: not pinned)'
            if last_cap.get('eye_from') is None: return 'NO EYE DISTANCE (the capture row has no eye_from)'
    elif aim not in (None, 'any'): return 'AIM NOT READ (no aim in the camera_hold row: the file unparseable or not written)'
    return None


def parse_point(text):
    """'x y z' (the point) or 'x y z ex ey ez' (the point and the eye) as finite floats, else ValueError."""
    p = [float(v) for v in str(text).split()]   # the bar tested on float32 as the module does, the same verdict for the runner's repr texts (a text over 17 digits may round twice here)
    if len(p) not in (3, 6) or not all(math.isfinite(v) and abs(float(np.float32(v))) < 1e5 for v in p): raise ValueError(f'aim {text!r}: three or six finite values under 1e5 "x y z [ex ey ez]"')
    return p


def aim_for(view):
    """aims.json's entry for a view ({'point': [x, y, z] or with the eye [x, y, z, ex, ey, ez] parsed, 'text': the file's line, 'title': ...}),
    or None: the one table of the aimed held views (its 'eye', optional: the held position pinned, so that every arm holds one view); ValueError
    on an entry without a valid point or eye, or a title."""
    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'aims.json'), encoding='utf-8') as f:
        e = json.load(f).get(view)
    if e is None: return None
    if not isinstance(e, dict) or not isinstance(e.get('title'), str) or not e['title']: raise ValueError(f'aims.json {view}: no title')
    point, eye = parse_point(e.get('point', '')), (parse_point(e['eye']) if 'eye' in e else [])
    if len(point) != 3 or len(eye) not in (0, 3): raise ValueError(f'aims.json {view}: point three values, eye three values when given')
    return {'point': point + eye, 'text': ' '.join(repr(v) for v in point + eye), 'title': e['title']}


def aim_point(view, recorded=False):
    """The aim a reader expects at a view (aim_for's point, then its eye), or None; recorded: 'any' (an older slot re-read with the aim each run
    recorded: the reader prints each run's held_aim and refuses a pair whose recorded aims differ)."""
    if recorded: return 'any'
    e = aim_for(view)
    return e['point'] if e else None


def held_aim(folder):
    """The aim the run's camera_hold row names (the point, then the eye when pinned), or None."""
    r = rows(folder, 'camera_hold')
    return (r[-1]['aim'] + (r[-1].get('eye') or [])) if r and r[-1].get('aim') else None


def last_capture(folder):
    caps = rows(folder, 'camera_hold_capture')
    return caps[-1] if caps else None


def asked_hold(folder):
    """The hold asked in this run (its start row camera_hold on)."""
    return bool(rows(folder, 'camera_hold'))


def hold_flag_refused(folder):
    """camera-hold.flag asked and refused at setup (its native_test_flag row, on false)."""
    return any(r.get('flag') == 'camera-hold.flag' and r.get('on') is False for r in rows(folder, 'native_test_flag'))


def restarts_between(first, second):
    """None when the GI mean did not restart between two pictures (dicts of held_pictures), else the reason; NO RESTART STATE when a row
    has none (an older build)."""
    if first['restarts'] < 0 or second['restarts'] < 0: return 'NO RESTART STATE (a build older than the pictures\' restart counts)'
    if first['restarts'] != second['restarts']: return f'SUMS RESTARTED between {first["serial"]} and {second["serial"]} (restarts {first["restarts"]} to {second["restarts"]})'
    return None


def held_pictures(folder, kind, unheld=False, legacy=False, aim=None):
    """The pictures after the run's last capture whose file of this kind exists, each proven held (above): (pictures, refusal). pictures:
    dicts serial, game (the drawn scene's time, else the clock's), clock, calls, gap, restarts. refusal: None, or the reason (also when the
    run holds nothing: NOT HELD). unheld: a run that never asked the hold (block K at m30) gives all its timed pictures (at least
    MIN_PICTURES, the sums' restarts checked alike) instead of NOT HELD."""
    refusal = hold_refusal(folder, aim)
    if refusal: return [], refusal
    cap = last_capture(folder)
    if cap is None and not (unheld and not asked_hold(folder)): return [], 'NOT HELD (no camera_hold_capture row: camera-hold.flag?)'
    after, number = (int(cap['serial']), int(cap['capture'])) if cap is not None else (-1, None)
    pics = []
    for r in rows(folder, 'world_picture_time'):
        s = int(r['serial'])
        if s <= after or not os.path.exists(os.path.join(folder, FILES[kind].format(s))): continue
        if number is not None and 'hold_calls' not in r: return [], 'NO HOLD STATE (a build older than the hold\'s picture rows)'
        scene = float(r.get('scene_s', -1))
        pics.append({'serial': s, 'game': scene if scene >= 0 else float(r['game_s']), 'clock': float(r['game_s']), 'capture': int(r.get('hold_capture', 0)),
                     'calls': int(r.get('hold_calls', 0)), 'gap': s - int(r.get('hold_serial', s)), 'restarts': int(r.get('mean_restarts', -1))})
    pics.sort(key=lambda p: p['serial'])
    if len(pics) < MIN_PICTURES: return pics, f'FEWER THAN {MIN_PICTURES} PICTURES after the last capture ({len(pics)} with their {kind} file)'
    for p, q in zip(pics, pics[1:]):
        if not q['clock'] > p['clock']: return pics, f'CLOCK NOT INCREASING at {q["serial"]} ({q["clock"]:.3f} s after {p["clock"]:.3f} s)'
    if kind == 'sums' and not legacy and any(p['restarts'] < 0 for p in pics): return pics, 'NO RESTART STATE (a build older than the pictures\' restart counts)'
    before = 0
    for p in (pics if number is not None else []):   # an unheld run: no hold to prove
        if p['capture'] != number: return pics, f'NOT HELD AT {p["serial"]} (capture {p["capture"]} held, the last is {number})'
        if p['calls'] <= before: return pics, f'HOLD STOPPED BEFORE {p["serial"]} (held calls {p["calls"]}, {before} at the picture before)'
        if not 0 <= p['gap'] <= HOLD_GAP: return pics, f'HOLD GAP AT {p["serial"]} (the last held call {p["gap"]} world frames before, above {HOLD_GAP})'
        before = p['calls']
    if kind == 'sums' and number is not None and (why := restarts_between(pics[0], pics[-1])) and not (legacy and why.startswith('NO RESTART')):
        return pics, why
    return pics, None


def held_view(folder):
    cap = last_capture(folder)
    return np.array(cap['view'], np.float64) if cap else None


def own_view(folder):
    """The arm's own camera at its capture, for print (never a bar): the held view's rows with the captured position (the capture row's
    `captured`, logged when an eye is asked), None without it. With the eye pinned both arms' held rows carry the eye, so held_apart's near
    reads 0 by construction (the final review at the merge, M1): what the render reads outside the held rows follows each arm's own camera
    (the module's header: the state +0x100, culling), and that camera's position AT THE CAPTURE is this one: written once, on the pictures' clock
    (block E e3: about 24 to 28 s before pictures at game 60 s at m30 and the Road, 8.5 to 9.6 s at m37glass, captured after its
    teleport); the own camera keeps moving under the hold (its per-call lerps) and its position at the pictures is not
    logged (the step review of these answers, M3). Its rotation is not logged: the held rows' (aimed) stand in, so own_near is the
    positions' parallax at 1 m from the aimed view. The row logs %.4f: a 0.1 mm quantum per coordinate, 0.12 to 0.18 px at 1 m an
    axis at block E e3's views (half the APART bar or more), so each printed own_near carries about one such step of uncertainty."""
    cap = last_capture(folder)
    if not cap or not cap.get('captured'): return None
    v = np.array(cap['view'], np.float64); v[12:15] = cap['captured']
    return v


def own_near(own_a, own_b):
    """The arms' own cameras' parallax at 1 m of depth in px (own_view), or None; printed beside the bar, not in it: whether a camera
    millimetres apart changes anything the render reads outside the held rows is a premise, not shown (the final review's M1)."""
    return None if own_a is None or own_b is None else held_apart(own_a, own_b)[1]


def view_apart_px(a, b, height=1080, depths=(1.0, 100.0)):
    """A 5 x 5 grid of the picture's points (corners and edges included) at the given depths (along the view axis) in view a (camera_hold_capture's
    twenty floats: the rows right, up, forward and the position of a 4x4 matrix, then the lens's vertical field of view in radians, its aspect,
    near and far), projected through both views; the largest distance between the two, in pixels (inf when one falls behind a view)."""
    a, b = np.asarray(a, np.float64), np.asarray(b, np.float64)
    ta = np.array([np.tan(max(a[16], 1e-3) / 2) * max(a[17], 1e-3), np.tan(max(a[16], 1e-3) / 2)])
    tb = np.array([np.tan(max(b[16], 1e-3) / 2) * max(b[17], 1e-3), np.tan(max(b[16], 1e-3) / 2)])
    width, most = height * max(a[17], 1e-3), 0.0
    for gx in (-1, -0.5, 0, 0.5, 1):
        for gy in (-1, -0.5, 0, 0.5, 1):
            for depth in depths:
                p = a[12:15] + depth * (a[8:11] + gx * ta[0] * a[0:3] + gy * ta[1] * a[4:7])
                seen = []
                for m, t in ((a, ta), (b, tb)):   # through both views (a's rows, rounded in the log, are not exactly orthonormal)
                    r = p - m[12:15]; cz = r @ m[8:11]
                    if cz <= 1e-6: return float('inf')
                    seen.append(((r @ m[0:3]) / (cz * t[0]) * width / 2, (r @ m[4:7]) / (cz * t[1]) * height / 2))
                most = max(most, float(np.hypot(seen[1][0] - seen[0][0], seen[1][1] - seen[0][1])))
    return most


def held_apart(a, b, height=1080):
    """Two distances, each the larger of both directions (the grid samples one view's picture): far, the points at 100 m of depth (rotation
    and lens); near, at 1 m of depth (a near object's parallax; no depth of the picture is logged)."""
    one = lambda d: max(view_apart_px(a, b, height, d), view_apart_px(b, a, height, d))
    return one((100.0,)), one((1.0,))


DIFFER_PX = 2.0     # far: above it nothing of a pair compares (the runner fails the arm)
APART_PX = 0.25     # far or near (or, measured, the pictures' registration): above it the means compare, not the per-pixel spreads or maps

# The pictures' registration, an added check, never a relief: the APART bar reads the rows' far and near (held_apart) and, when both
# pictures are given and enough tiles count, the registration too (pair_apart: the largest of the three); an unheld pair (no rows): no
# bar at all (below). It catches a rotation or a lens change of the pictures the rows would not show; it does not see a
# translation (below), so not a pinned eye's own cameras either (own_near, printed, not a bar); nor a near object's parallax confined to part of a tile (its tile locks on the
# background: a 120 px block moved 3 px read 0.08 px, the step review's probe), which the rows' near covers for an unpinned pair. Measured on block E e1 at
# m37glass (unpinned) with the largest tile: 0.022 px pt against ptmed, 0.036 ptmed against ptref, 0.11 to 0.13 against ptwit.
# The registration is the tiles' common shift, their median (block E e3, 2026-12-08, the step review of the floor: the largest tile is
# one tile's own motion, not the camera's): between a run's consecutive proven held pictures (one camera, the scene moving) the largest
# tile read 0.02 to 0.11 px at m37glass, 0.09 to 1.26 px at the Road and 0.20 to 145 px at m30 (one sky tile locked on a wrong peak;
# the other tiles mostly near 0.01, a few up to 0.6), the median 0.00 to 0.02 px at all three; between e3's arms at one game time the
# median 0.000 to 0.022 px (the eye pinned), e1's unpinned arms 0.000 to 0.014. A camera's rotation or a lens change moves every textured
# tile, so it moves the median; one moving tile (a light sheet, smoke, a mislock) does not. An eye's translation moves only the near
# tiles (the distant ones still), which the median does not see: the rows' near covers it for an unpinned held pair (a pinned eye's rows are alike by
# construction, so neither sees the arms' own cameras: own_near prints them at the capture, not a bar), and an unheld pair (no rows)
# gets no registration bar at all (pair_apart: the means only, nothing shows one view; its registration still printed). picture_apart
# also returns the largest tile (the selftest reads it), never a bar. Its accuracy is measured on textured pictures (the selftest's
# uniform shifts within 0.02 px on e1's and e3's pt); on weakly textured ones (thick fog) rounding to 8 bits pulls the sub-pixel peak
# toward 0 (the step review's probe: a whole-picture 0.25 px shift read 0.225 at farron, 0.15 at m37glass in block L d4's fog): there it
# under-reads, and the rows (far, near) are the bar that holds (an unpinned pair's).
# picture_apart(a, b): two display pictures (H x W x 3) cut into TILES_X x TILES_Y tiles; in each tile with texture (luminance standard
# deviation at least TILE_STD in both) the normalised cross-power's correlation, evaluated on a 0.01 px grid within one pixel of its integer
# peak (a matrix DFT, Guizar-Sicairos' upsampling: a parabola locks toward whole pixels), gives the shift; a tile whose fine peak is under
# TILE_PEAK (a moving effect, content changed) is not counted; the result: the median shift over the counted tiles (the registration),
# None when fewer than half count, and the largest. Finer tiles were tried (16 x 12, 24 x 16): the light sheets' motion between runs then reads 4 to 30 px, so a finer grid
# cannot tell an effect's motion from a camera's.
TILES_X, TILES_Y, TILE_STD, TILE_PEAK = 6, 4, 2.0, 0.2


def _luma(a):
    return np.asarray(a, np.float64)[..., :3] @ np.array([0.2126, 0.7152, 0.0722])


def _shift(x, y):
    th, tw = x.shape
    w = np.hanning(th)[:, None] * np.hanning(tw)[None, :]
    q = np.fft.fft2((x - x.mean()) * w) * np.conj(np.fft.fft2((y - y.mean()) * w)); q /= np.abs(q) + 1e-12
    r = np.fft.ifft2(q).real
    iy, ix = np.unravel_index(np.argmax(r), r.shape)
    # The sub-pixel peak by the correlation evaluated on a 0.01 px grid within one pixel of the integer peak (the header); its fine peak
    # filters the tile (the integer grid's falls with a sub-pixel shift itself: a half-pixel diagonal halved it, the step review's M1).
    cy, cx = (iy - th if iy > th / 2 else iy), (ix - tw if ix > tw / 2 else ix)
    fine = np.arange(-1.0, 1.0001, 0.01)
    ey = np.exp(2j * np.pi * np.outer(cy + fine, np.fft.fftfreq(th)))   # rows: candidate dy
    ex = np.exp(2j * np.pi * np.outer(np.fft.fftfreq(tw), cx + fine))   # columns: candidate dx
    c = (ey @ q @ ex).real / (th * tw)
    jy, jx = np.unravel_index(np.argmax(c), c.shape)
    return float(np.hypot(cy + fine[jy], cx + fine[jx])), float(c.max())


def picture_apart(a, b):
    """The pictures' registration (above): (the counted tiles' median shift in px or None, counted tiles, all tiles, the largest tile's
    shift or None)."""
    x, y = _luma(a), _luma(b)
    if x.shape != y.shape: return None, 0, TILES_X * TILES_Y, None
    th, tw = x.shape[0] // TILES_Y, x.shape[1] // TILES_X
    shifts = []
    for j in range(TILES_Y):
        for i in range(TILES_X):
            u, v = x[j * th:(j + 1) * th, i * tw:(i + 1) * tw], y[j * th:(j + 1) * th, i * tw:(i + 1) * tw]
            if u.std() < TILE_STD or v.std() < TILE_STD: continue
            s, peak = _shift(u, v)
            if peak >= TILE_PEAK: shifts.append(s)
    n = TILES_X * TILES_Y
    enough = 2 * len(shifts) >= n
    return (float(np.median(shifts)) if enough else None), len(shifts), n, (max(shifts) if enough else None)


def pair_apart(view_a, view_b, pic_a=None, pic_b=None):
    """A pair's distances: far and near from the held rows (held_apart; None when a view is missing), the pictures' registration (None
    unless both pictures are given and enough tiles count), and the value the APART bar reads: the largest of far, near and the
    registration when measured; without rows (an unheld pair) None: the registration's median does not see an eye's translation (the
    header), so nothing shows one view."""
    far, near = held_apart(view_a, view_b) if view_a is not None and view_b is not None else (None, None)
    reg = picture_apart(pic_a, pic_b)[0] if pic_a is not None and pic_b is not None else None
    if reg is not None: reg *= 1080.0 / np.asarray(pic_a).shape[0]   # at the rows' 1080 lines (held_apart's), whatever the pictures' size
    value = max(v for v in (far, near, reg) if v is not None) if far is not None else None
    return far, near, reg, value


def display_picture(folder, serial):
    """A run's display picture at a serial (H x W x 3 uint8, its size from the file), or None when absent or of no known size."""
    p = os.path.join(folder, f'world-{serial}-display.rgba')
    if not os.path.exists(p): return None
    raw = np.fromfile(p, np.uint8)
    side = {1920 * 1080 * 4: (1080, 1920), 1280 * 720 * 4: (720, 1280)}.get(raw.size)
    return raw.reshape(*side, 4)[..., :3] if side else None


def selftest(a, view=None):
    """picture_apart's own check: the picture against itself moved by known fractions of a pixel (Fourier shifts, rounded to 8 bits like a
    display picture), each read within 0.02 px; one tile's content moved 3 px: the median unmoved (within 0.02 px) and the largest tile
    reading it (within 0.05 px); three quarters of the textured tiles moved 0.5 px read above APART_PX, and pair_apart's value None
    without rows, at least the registration with the picture's own held view (view: its run's, None to skip); 13 flat tiles of 24, a flat
    picture and a picture against noise give None. A textured picture is the measure's domain: on a weakly textured one (thick fog) the
    uniform shifts under-read and fail (the header's limit; block T d4's farron 3600: 0.1 read 0.065, 0.25 read 0.225).
    (label, expected, measured, passed)."""
    out = []
    ky, kx = np.fft.fftfreq(a.shape[0])[:, None], np.fft.fftfreq(a.shape[1])[None, :]
    for dx, dy in ((0.0, 0.0), (0.1, 0.0), (0.25, 0.0), (0.0, 0.5), (0.5, 0.5), (1.0, 1.0)):
        moved = np.stack([np.fft.ifft2(np.fft.fft2(a[..., c].astype(np.float64)) * np.exp(-2j * np.pi * (kx * dx + ky * dy))).real for c in range(3)], -1)
        moved = np.clip(np.round(moved), 0, 255).astype(np.uint8)
        got, want = picture_apart(a, moved)[0], float(np.hypot(dx, dy))
        out.append((f'shift ({dx}, {dy})', want, got, got is not None and abs(got - want) <= 0.02))
    # one tile's content moved 3 px (the rest still): the common shift must stay (a mean or the largest fails), the largest must see it
    th, tw = a.shape[0] // TILES_Y, a.shape[1] // TILES_X
    tile = lambda k: (slice((k // TILES_X) * th, (k // TILES_X + 1) * th), slice((k % TILES_X) * tw, (k % TILES_X + 1) * tw))
    # three quarters of the textured tiles moved 0.5 px (the rest still): the median must read it above the bar (a minimum or a low
    # quantile fails); skipped (said) when fewer than half the tiles are textured
    half = np.stack([np.fft.ifft2(np.fft.fft2(a[..., c].astype(np.float64)) * np.exp(-2j * np.pi * kx * 0.5)).real for c in range(3)], -1)
    half = np.clip(np.round(half), 0, 255).astype(np.uint8); most = a.copy(); lum = _luma(a)
    textured = [k for k in range(TILES_X * TILES_Y) if lum[tile(k)].std() >= TILE_STD]
    if 2 * len(textured) >= TILES_X * TILES_Y:
        moved_k = textured[:(3 * len(textured) + 3) // 4]
        for k in moved_k: most[tile(k)] = half[tile(k)]
        got = picture_apart(a, most)[0]
        out.append((f'{len(moved_k)} of {len(textured)} textured tiles moved 0.5 px', 0.5, got, got is not None and got > APART_PX))
        # the pair's value (pair_apart): no rows, None whatever the registration; the picture's own held view on both sides, the
        # registration itself (far and near 0)
        got = pair_apart(None, None, a, most)[3]; out.append(('pair_apart without rows', None, got, got is None))
        if view is not None:
            r = pair_apart(view, view, a, most); out.append(('pair_apart with rows (value, registration)', (0.5, 0.5), (r[3], r[2]),
                                                             r[3] is not None and r[2] is not None and r[3] >= r[2] > APART_PX))
    else: out.append(('majority moved: fewer than half the tiles textured, skipped', None, None, True))
    # 13 of 24 tiles flat in both: under half count, None
    sparse = a.copy()
    for k in range(13): sparse[tile(k)] = 128
    got = picture_apart(sparse, sparse)[0]; out.append(('13 of 24 tiles flat', None, got, got is None))
    one = a.copy(); one[th:2 * th, tw:2 * tw] = np.roll(a, 3, axis=1)[th:2 * th, tw:2 * tw]
    r = picture_apart(a, one); got = (r[0], r[3])
    out.append(('one tile moved 3 px (median, largest)', (0.0, 3.0), got, got[0] is not None and got[0] <= 0.02 and got[1] is not None and abs(got[1] - 3.0) <= 0.05))
    flat = np.full_like(a, 128)
    got = picture_apart(flat, flat)[0]; out.append(('flat', None, got, got is None))
    noise = np.random.default_rng(1).integers(0, 256, a.shape, dtype=np.uint8)
    got = picture_apart(a, noise)[0]; out.append(('against noise', None, got, got is None))
    return out


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    c = sub.add_parser('check'); c.add_argument('--folder', required=True); c.add_argument('--kind', choices=sorted(FILES), required=True)
    t = sub.add_parser('selftest'); t.add_argument('--picture', required=True)   # a display file: picture_apart against known shifts
    c.add_argument('--against', default=''); c.add_argument('--unheld', action='store_true')
    c.add_argument('--aim', default='', help='"x y z [ex ey ez]": the point (and eye) the runner wrote; any: an aim or none; absent: no aim')
    a = ap.parse_args()
    if a.cmd == 'selftest':
        raw = np.fromfile(a.picture, np.uint8)
        side = {1920 * 1080 * 4: (1080, 1920), 1280 * 720 * 4: (720, 1280)}.get(raw.size)
        if side is None: ap.error(f'{a.picture}: {raw.size} bytes, no known size')
        results = selftest(raw.reshape(*side, 4)[..., :3], held_view(os.path.dirname(os.path.abspath(a.picture))))
        for label, want, got, passed in results: print(f'{label}: expected {want}, measured {got if got is None else tuple(None if g is None else round(g, 4) for g in got) if isinstance(got, tuple) else round(got, 4)}: {"pass" if passed else "FAIL"}')
        sys.exit(0 if all(r[3] for r in results) else 1)
    try: aim = None if not a.aim else ('any' if a.aim == 'any' else parse_point(a.aim))
    except ValueError as e: ap.error(f'--aim: {e}')
    pics, refusal = held_pictures(a.folder, a.kind, unheld=a.unheld, aim=aim)
    out = {'refusal': refusal, 'pictures': [p['serial'] for p in pics], 'calls': [p['calls'] for p in pics], 'gaps': [p['gap'] for p in pics],
           'restarts': sorted({p['restarts'] for p in pics}), 'far': None, 'near': None, 'aim': held_aim(a.folder)}
    cap = last_capture(a.folder)
    if cap is not None: out.update(capture=int(cap.get('capture', 0)), capture_serial=int(cap.get('serial', -1)), armed=cap.get('armed'),
                                   objects=sum(1 for r in rows(a.folder, 'camera_hold_capture')[1:] if r.get('armed') == 'object'))   # a camera change after the first
    if a.against:
        v, w = held_view(a.folder), held_view(a.against)
        if v is not None and w is not None:
            out['far'], out['near'] = held_apart(w, v)
            out['differ'], out['apart'] = out['far'] > DIFFER_PX, max(out['far'], out['near']) > APART_PX
        out['own'] = own_near(own_view(a.against), own_view(a.folder))   # the own cameras at the capture, printed by the runner, not a bar
    print(json.dumps(out))


if __name__ == '__main__':
    main()
