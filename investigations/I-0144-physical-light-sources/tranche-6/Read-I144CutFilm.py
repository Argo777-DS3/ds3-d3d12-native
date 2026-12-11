"""I-0144 12.1 (the veils' final review M1): the first frames of play after a cutscene's end, from Run-AlphaCast -VideoCutscene films.

For each run folder (evidence/I-0066/artifacts/<run>): cutscene.mp4, its clock pair cutscene.clock.json (QPC ms and UTC read together),
ffmpeg's report cutscene.ffmpeg.txt (gdigrab's first frame, « start: » in seconds since 1970, UTC) and the module's journal
startup.jsonl (witness_cutscene_clock rows, GetTickCount64 ms). The cutscene's end: its last Play_Wait call, placed from the last row
with playing true (a play row every 30 calls) and the first stopped row (a schedule row, written about 1 s after the last Play_Wait call:
04_updates_and_test_tools.inc holds the schedule caller off for 1 s, and its call count is the last Play_Wait call's plus one) at the play
rows' rate of ms a call (the runners' second step review's H1), the last two play rows' (the third's M1), at most the stopped row less
1000 ms (the hold), refused when the stopped row is not 984 to 1100 ms after it. Ticks go on the film's clock by the clock pair's own tick
(`tick_ms`, Start-Recorder writes it since that review's M2); a film without it takes the offset read now (tick edges), refused unless
filmed in this boot (its boot instant, unix less QPC, within 5 s of now's; the third's M2). A film whose end does not lie inside it with 5 s of play after is refused (M1).

Per frame: signalstats' YAVG (the mean luma, limited range) and YDIF (the mean absolute difference from the previous frame) over the
whole film (the window's client, borderless). Writes <out>/<run>-film.tsv (t from the film's start, t from the end, YAVG, YDIF), and
<out>/film-curves.png (both runs aligned on their end) and <out>/film-stills.jpg (frames at fixed times from the end).

Usage: python -I Read-I144CutFilm.py <out dir> <run folder> [<run folder> ...]
"""
import ctypes, json, os, re, subprocess, sys, time

def tick_to_qpc_offset():
    """Now's tick -> QPC offset (ms), the tick and QPC (ms): 20 tick edges, each QPC read right after GetTickCount64 changed, the
    smallest QPC - tick kept (the tick just raised: the offset of a tick's first instant; a tick read at a random phase lags it by 0 to
    about 16 ms, so a journal's tick maps to its period's start). The third step review's M1: one sample drew 438 to 454 ms. A newer film's
    clock pair (tick_ms) is one sample at a random phase: its ticks map 0 to 16 ms later than this path's (the fourth's L4), within the
    margins the readings quote."""
    k = ctypes.windll.kernel32
    k.GetTickCount64.restype = ctypes.c_ulonglong
    f = ctypes.c_longlong(); c = ctypes.c_longlong()
    k.QueryPerformanceFrequency(ctypes.byref(f))
    best = None
    for _ in range(20):
        t0 = k.GetTickCount64()
        while True:
            t = k.GetTickCount64(); k.QueryPerformanceCounter(ctypes.byref(c))
            if t != t0: break
        q = 1000.0 * c.value / f.value
        if best is None or q - t < best[0]: best = (q - t, t, q)
    return best

def segments(journal):
    """Each play segment: (first play tick, last play row (call, tick), the rate in ms a call, the first stopped row (call, tick, src)).
    Play rows are the Play_Wait caller's (src play, playing true; the fourth step review's L3: a schedule row may carry playing true too).
    The rate: from the last play row back to the latest play row at least 30 calls before it (the module writes a play row every 30 calls
    and change rows between: two rows a few calls apart quantise the rate by the tick's 16 ms; the fourth's L1), None without one."""
    segs = []; cur = None
    with open(journal, encoding='utf-8', errors='replace') as fh:
        for line in fh:
            if '"witness_cutscene_clock"' not in line: continue
            r = json.loads(line)
            if r.get('playing') and r.get('src') == 'play':
                if cur is None: cur = {'first': (r['call'], r['tick']), 'rows': []}
                cur['rows'].append((r['call'], r['tick']))
            elif not r.get('playing') and cur is not None:
                c1, t1 = cur['rows'][-1]
                back = [x for x in cur['rows'] if x[0] <= c1 - 30]
                rate = (t1 - back[-1][1]) / (c1 - back[-1][0]) if back else None
                segs.append((cur['first'][1], (c1, t1), rate, (r['call'], r['tick'], r.get('src')))); cur = None
    return segs

def film_start_unix(report):
    with open(report, encoding='utf-8', errors='replace') as fh:
        for line in fh:
            m = re.search(r'start: ([0-9]+\.[0-9]+)', line)
            if m: return float(m.group(1))
    return None

def stats(film):
    r = subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-i', film, '-vf',
                        'signalstats,metadata=mode=print:file=-', '-f', 'null', '-'], capture_output=True, text=True, check=True)
    rows = []; cur = None
    for line in r.stdout.splitlines():
        m = re.match(r'frame:\s*(\d+)\s+pts:\s*\S+\s+pts_time:\s*(-?[0-9.]+)', line)
        if m: cur = {'t': float(m.group(2))}; rows.append(cur); continue
        m = re.match(r'lavfi\.signalstats\.(YAVG|YDIF)=([0-9.]+)', line)
        if m and cur is not None: cur[m.group(1)] = float(m.group(2))
    return rows

def main():
    out = sys.argv[1]; runs = sys.argv[2:]
    os.makedirs(out, exist_ok=True)
    now_off, now_tick, now_qpc = tick_to_qpc_offset()
    now_boot = time.time() - now_qpc / 1000.0   # this boot's instant (UTC seconds), from QPC
    series = []
    for folder in runs:
        run = os.path.basename(os.path.normpath(folder))
        clock = json.load(open(os.path.join(folder, 'cutscene.clock.json'), encoding='utf-8-sig'))
        start = film_start_unix(os.path.join(folder, 'cutscene.ffmpeg.txt'))
        if start is None: sys.exit(f'{run}: no first-frame time in cutscene.ffmpeg.txt')
        if 'tick_ms' in clock: off = clock['qpc_ms'] - clock['tick_ms']; how = 'the clock pair'
        else:
            # The third step review's M2: an older film takes now's offset only when it was filmed in this boot (its boot instant, unix - qpc, within 5 s of now's).
            film_boot = clock['unix'] - clock['qpc_ms'] / 1000.0
            if abs(film_boot - now_boot) > 5: sys.exit(f'{run}: filmed in another boot ({film_boot - now_boot:+.0f} s) and no tick_ms in its clock pair: no offset')
            off = now_off; how = 'read now, this boot'
        def film_t(tick): return (tick + off - clock['qpc_ms']) / 1000.0 + clock['unix'] - start
        rows = stats(os.path.join(folder, 'cutscene.mp4'))
        if not rows: sys.exit(f'{run}: no frame read')
        last_t = rows[-1]['t']
        segs = [g for g in segments(os.path.join(folder, 'startup.jsonl')) if 0 <= film_t(g[0]) <= last_t]
        if not segs: sys.exit(f'{run}: no cutscene starts inside the film')
        t_first, (ca, ta), rate, (cb, tb, src) = segs[-1]
        if src != 'schedule': sys.exit(f'{run}: the row after play at call {cb} is not a schedule row ({src})')   # the third step review's L1, the chosen segment only (the fourth's L3)
        if rate is None or not 5 <= rate <= 100: sys.exit(f'{run}: no play rate from its last two play rows ({rate})')
        # The last Play_Wait call (the second step review's H1): the last play row plus the calls to the stopped row less one at the last two
        # play rows' rate (the third's M1: the segment's mean carried the scene's start stall), at most the stopped row less 1000 ms (the module
        # holds the schedule caller off 1 s after the last Play_Wait call: 04_updates_and_test_tools.inc). The gap to the stopped row outside
        # 984 to 1060 ms is refused (the hold less a tick, the row's tick lagging the call's entry by one; the hold plus a tick and two frames of
        # 20 ms, the schedule call after it; the fourth step review's L1, L2): then the stopped row is not that call plus one.
        estimate = ta + (cb - 1 - ca) * rate
        end_tick = min(estimate, tb - 1000)
        if not 984 <= tb - estimate <= 1060: sys.exit(f'{run}: the stopped row {tb - estimate:.0f} ms after the estimated last Play_Wait call (984 to 1060 expected)')
        a, b = film_t(ta), film_t(end_tick)
        if b + 5 > last_t: sys.exit(f'{run}: the end at {b:.2f} s leaves under 5 s of play in a {last_t:.2f} s film')
        with open(os.path.join(out, f'{run}-film.tsv'), 'w', encoding='utf-8', newline='') as fh:
            fh.write(f'# end at {b:.3f} s of the film (the last Play_Wait call: last play row {a:.3f} s + {cb - 1 - ca} calls at {rate:.1f} ms, {estimate - end_tick:.0f} ms taken off by the hold\'s bound; the stopped row {film_t(tb):.3f} s); offset tick->qpc {off:.1f} ms ({how})\n')
            fh.write('t\tt_from_end\tYAVG\tYDIF\n')
            for r in rows: fh.write(f"{r['t']:.3f}\t{r['t']-b:.3f}\t{r.get('YAVG',0):.2f}\t{r.get('YDIF',0):.2f}\n")
        print(f'{run}: {len(rows)} frames, last play row {a:.2f} s, end {b:.2f} s')
        series.append((run, a, b, rows, os.path.join(folder, 'cutscene.mp4')))
    # Window means from the end (the last Play_Wait call): the numbers the RESULT quotes.
    wins = [(-10, -5), (-5, -1), (-1, 0), (0, 0.5), (0.5, 1), (1, 2), (2, 3), (3, 5), (5, 10), (10, 20), (20, 40)]
    with open(os.path.join(out, 'film-windows.tsv'), 'w', encoding='utf-8', newline='') as fh:
        fh.write('run\tfrom\tto\tframes\tYAVG\tYDIF\n')
        for run, a, b, rows, _ in series:
            for lo, hi in wins:
                sel = [r for r in rows if lo <= r['t'] - b < hi]
                if sel:
                    fh.write(f"{run}\t{lo}\t{hi}\t{len(sel)}\t{sum(r.get('YAVG',0) for r in sel)/len(sel):.2f}\t{sum(r.get('YDIF',0) for r in sel)/len(sel):.2f}\n")
    # The curves (PIL): YAVG above, YDIF below, -15 to +50 s from the end, one colour a run; a grey line at the end (the third step review's L2).
    from PIL import Image, ImageDraw
    W, H, L, T0, T1 = 1400, 820, 60, -15.0, 50.0
    img = Image.new('RGB', (W, H), 'white'); d = ImageDraw.Draw(img)
    panels = [('YAVG', 20, 400, 16.0, 235.0), ('YDIF', 420, 800, 0.0, 30.0)]
    def X(t): return L + (t - T0) / (T1 - T0) * (W - L - 20)
    colours = [(31, 119, 180), (214, 39, 40), (44, 160, 44), (148, 103, 189)]
    for name, top, bot, lo, hi in panels:
        d.rectangle([L, top, W - 20, bot], outline='black')
        for s in range(int(T0), int(T1) + 1, 5):
            d.line([X(s), top, X(s), bot], fill=(225, 225, 225)); d.text((X(s) - 8, bot + 2), f'{s}', fill='black')
        d.text((4, top + 4), name, fill='black'); d.text((4, top + 20), f'{hi:g}', fill='black'); d.text((4, bot - 14), f'{lo:g}', fill='black')
        for k, (run, a, b, rows, _) in enumerate(series):
            if name == 'YAVG' and k == 0: d.line([X(0), top + 1, X(0), bot - 1], fill=(160, 160, 160))
        for k, (run, a, b, rows, _) in enumerate(series):
            pts = [(X(r['t'] - b), bot - (min(hi, max(lo, r.get(name, 0))) - lo) / (hi - lo) * (bot - top)) for r in rows if T0 <= r['t'] - b <= T1]
            if len(pts) > 1: d.line(pts, fill=colours[k % 4], width=1)
            if name == 'YAVG': d.text((L + 10, top + 10 + 14 * k), run, fill=colours[k % 4])
    img.save(os.path.join(out, 'film-curves.png'))
    from PIL import Image, ImageDraw
    times = [-2, -0.5, 0.25, 0.5, 1, 1.5, 2, 3, 5, 10, 20, 35]
    tiles = []
    for run, a, b, rows, film in series:
        for dt in times:
            p = os.path.join(out, f'_{run}_{dt}.png')
            subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-y', '-ss', f'{max(0.0, b + dt):.3f}', '-i', film,
                            '-frames:v', '1', '-vf', 'scale=480:270', p], check=True)
            if not os.path.exists(p): Image.new('RGB', (480, 270)).save(p)   # past the film's end: a black tile
            im = Image.open(p).convert('RGB'); ImageDraw.Draw(im).rectangle([0, 0, 200, 16], fill='black')
            ImageDraw.Draw(im).text((4, 2), f'{run[5:8]} {dt:+g}s', fill='yellow'); im.save(p)   # ffmpeg's drawtext crashed here (no font)
            tiles.append(p)
    cols = len(times)
    args = ['ffmpeg', '-hide_banner', '-loglevel', 'error', '-y']
    for p in tiles: args += ['-i', p]
    xs = []
    for i in range(len(tiles)):
        xs.append(f"{'+'.join(['w0'] * (i % cols)) or '0'}_{'+'.join(['h0'] * (i // cols)) or '0'}")
    args += ['-filter_complex', f"xstack=inputs={len(tiles)}:layout={'|'.join(xs)}", os.path.join(out, 'film-stills.jpg')]
    subprocess.run(args, check=True)
    for p in tiles: os.remove(p)

if __name__ == '__main__':
    main()
