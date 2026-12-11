#!/usr/bin/env python3
"""I-0144 12.1 suite 10: the ColorGrading keys' fade, its start and end in a run's film time.

  python -I Read-I144FadeTime.py <run folder>   (a run of I-0066/artifacts with keys.mp4 and keys.clock.json)

native_yebis_globals rows (one a collect): the first collect whose ColorGrading weight (grading_globals' word 4, the blended
block's weight; the rows without it: the Setting Info key's weight, equal to it in every row of i144-ws1, i144-wt2 and
i144-wb1) leaves 0 and the first back at 0; their tick by the native_frame_times rows (tick_ms, interpolated by journal line),
minus keys.clock.json's tick_ms: seconds of the film. A run without a fade, or a row past the last tick, says so.
"""
import json, struct, sys
run = sys.argv[1]
t0 = json.load(open(run + '/keys.clock.json'))['tick_ms']
ticks = []; calls = []
for i, l in enumerate(open(run + '/startup.jsonl', encoding='utf-8', errors='replace')):
    if '"native_frame_times"' in l:
        ticks.append((i, json.loads(l)['tick_ms']))
    elif '"native_yebis_globals"' in l:
        r = json.loads(l)
        g = r.get('grading_globals')
        w = struct.unpack('<f', bytes.fromhex(g[4])[::-1])[0] if g and len(g) > 4 else r['keys'][0][4]
        calls.append((i, r['call'], w))


def tick_at(i):
    for (a, ta), (b, tb) in zip(ticks, ticks[1:]):
        if a <= i <= b:
            return ta + (tb - ta) * (i - a) / (b - a)
    return None


start = end = None; prev = None
for i, c, w in calls:
    if prev and prev[2] == 0 and w > 0 and start is None: start = (c, tick_at(i))
    if prev and prev[2] > 0 and w == 0 and start and end is None: end = (c, tick_at(i))
    prev = (i, c, w)


def film(at):
    return 'film s %.2f' % ((at[1] - t0) / 1000) if at and at[1] is not None else 'film s unknown (past the last tick)'


if not start:
    print(run, 'no fade of the ColorGrading weight')
else:
    print(run, 'fade start call', start[0], film(start), 'end call', end[0] if end else 'none', film(end) if end else '')
