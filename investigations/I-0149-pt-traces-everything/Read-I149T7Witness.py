# I-0149 T7a's positive witness (rt-path-medium-witness.flag with rt-gi-mean.flag, Run-I149T7's arm ptwit): reads one
# `world-<frame>-gi-mean.rgba32f` (per pixel the sums over the still camera's frames of the integrator's light, here the witness alone:
# rgb, and the frames in a; raw rows of 16 bytes at the render extent, before RR and the composite) and tells whether and where FogLeg
# changes a leg. The witness's colour (rt_reflect.hlsl's PathMediumWitness): red the luma of FogLeg minus DS3's forward leg x 8 where it
# rises, blue its drop x 8 where it falls, green the forward leg's luma / 4; a pixel's sums mix its frames' legs, so
# net = (red - blue) / (32 green) is the mean signed change relative to DS3's leg (FogLeg's per-leg draw noise averaging down: what tells
# a change) and gross = (red + blue) / (32 green) the mean absolute one (that noise in it). A non-finite leg is (1e6, 0, 1e6): pixels with
# red and blue both at 1e6 or above are counted apart and left out. Prints the pixels with frames, those with a fogged leg (green, red or
# blue above 0), the net and gross changes' percentiles over them (net by its absolute value, with the shares rising, falling and
# unchanged), the shares of |net| above 1 %, 5 % and 25 %, the forward-lit pixels' net change together (sum red - sum blue over 32 sum
# green; the yellow pixels' sums printed apart, the magenta ones left out); writes a PNG map (--png): red where net rises, blue where it
# falls, from 128 at 1 % to 255 at 50 % and above; dark grey (64) a fogged pixel with |net| under 1 %; yellow a fogged pixel whose
# forward legs were black (no relative change); magenta a non-finite leg; black no fogged leg or fewer frames than --min-frames.
# --against <file.rgba32f>: a second witness of the same still view (DESIGN-T7 §2.3 (a): the reference arm's, ptwitref, against ptwit's):
# per pixel counted and forward-lit in both, the difference of their nets (this file's net minus the other's: T7a's leg against the
# reference's, each relative to DS3's forward leg), its percentiles by absolute value, the shares above 1 %, 5 % and 25 %, and the
# forward-lit pixels' nets together in each; --against-png maps it (red where this file's net is higher, blue lower, as above).
# Only a pair whose runs drew on the pixel shader alone is compared (their startup.jsonl: the integrator's state rows, no SER row on,
# no path_ser dispatch); a run with SER on, a run without the rows, or a file away from its run's journal stops it.
# Standard library only (python -I).
# Usage: python -I Read-I149T7Witness.py <file.rgba32f> --size WxH [--min-frames 50] [--png out.png] [--against other.rgba32f [--against-png out.png]]
import argparse, array, json, math, os, struct, sys, zlib

SENTINEL = 1e6

def png(path, w, h, rows):
    def chunk(kind, data):
        c = struct.pack('>I', len(data)) + kind + data
        return c + struct.pack('>I', zlib.crc32(kind + data) & 0xffffffff)
    raw = b''.join(b'\x00' + bytes(r) for r in rows)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0)) +
                chunk(b'IDAT', zlib.compress(raw, 6)) + chunk(b'IEND', b''))

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('file'); ap.add_argument('--size', required=True); ap.add_argument('--min-frames', type=float, default=50)
    ap.add_argument('--png', default=''); ap.add_argument('--against', default=''); ap.add_argument('--against-png', default='')
    a = ap.parse_args()
    w, h = (int(x) for x in a.size.lower().split('x'))
    size = os.path.getsize(a.file)
    if size != w * h * 16:
        sys.exit(f'{a.file}: {size} bytes, not {w}x{h}x16 = {w * h * 16}: another --size')
    data = array.array('f')
    with open(a.file, 'rb') as f:
        data.fromfile(f, w * h * 4)
    if sys.byteorder != 'little':
        data.byteswap()
    counted = fogged = nonfinite = black_forward = 0
    nets = []; gross = []; rise = fall = 0; over = [0, 0, 0]
    sum_r = sum_g = sum_b = 0.0; yellow_r = yellow_b = 0.0
    rows = [bytearray(3 * w) for _ in range(h)]
    def put(i, px):
        rows[i // w][3 * (i % w):3 * (i % w) + 3] = px
    for i in range(w * h):
        r, g, b, n = data[4 * i], data[4 * i + 1], data[4 * i + 2], data[4 * i + 3]
        if not (n >= a.min_frames) or not all(math.isfinite(x) for x in (r, g, b)):
            continue
        counted += 1
        if r >= SENTINEL and b >= SENTINEL:
            nonfinite += 1; put(i, b'\xff\x00\xff'); continue
        if not (r > 0 or g > 0 or b > 0):
            continue
        fogged += 1
        if g <= 0:
            black_forward += 1; yellow_r += r; yellow_b += b; put(i, b'\xc0\xc0\x00'); continue
        sum_r += r; sum_g += g; sum_b += b
        net = (r - b) / (32 * g); nets.append(abs(net)); gross.append((r + b) / (32 * g)); rise += net > 0; fall += net < 0
        for k, t in enumerate((0.01, 0.05, 0.25)):
            over[k] += abs(net) > t
        if abs(net) < 0.01:
            put(i, b'\x40\x40\x40')
        else:
            v = int(128 + 127 * min((abs(net) - 0.01) / 0.49, 1)); put(i, bytes((v, 0, 0)) if net > 0 else bytes((0, 0, v)))
    nets.sort(); gross.sort()
    def pct(x, p):
        return x[min(len(x) - 1, int(p * len(x)))] if x else float('nan')
    print(f'pixels with at least {a.min_frames:g} frames: {counted} of {w * h}')
    print(f'with a fogged leg: {fogged} ({100 * fogged / max(counted, 1):.1f} %); forward legs black: {black_forward}; non-finite legs (left out): {nonfinite}')
    if nets:
        m = len(nets)
        print(f'|net| change: p50 {pct(nets, 0.5):.4f}, p90 {pct(nets, 0.9):.4f}, p99 {pct(nets, 0.99):.4f}, max {nets[-1]:.4f}; rising at {100 * rise / m:.1f} %, falling at {100 * fall / m:.1f} %, unchanged at {100 * (m - rise - fall) / m:.1f} % of them')
        print(f'gross change (per-leg noise in it): p50 {pct(gross, 0.5):.4f}, p90 {pct(gross, 0.9):.4f}, p99 {pct(gross, 0.99):.4f}')
        print(f'|net| above 1 %: {100 * over[0] / m:.1f} %, above 5 %: {100 * over[1] / m:.1f} %, above 25 %: {100 * over[2] / m:.1f} % (of {m})')
        print(f'forward-lit pixels together, net change: {(sum_r - sum_b) / (32 * sum_g):+.4f}')
    if black_forward:
        print(f'forward legs black ({black_forward} pixels): summed red {yellow_r:.4g}, blue {yellow_b:.4g} (luma x 8 over their frames; no relative figure)')
    if a.png:
        png(a.png, w, h, rows); print(f'map: {a.png}')
    if a.against:
        against(a, w, h, data)

def load(path, w, h):
    size = os.path.getsize(path)
    if size != w * h * 16:
        sys.exit(f'{path}: {size} bytes, not {w}x{h}x16 = {w * h * 16}: another --size')
    data = array.array('f')
    with open(path, 'rb') as f:
        data.fromfile(f, w * h * 4)
    if sys.byteorder != 'little':
        data.byteswap()
    return data

def net_of(data, i, min_frames):
    # The pixel's net change and its sums, or None: fewer frames, not finite, a non-finite leg, or no forward-lit leg.
    r, g, b, n = data[4 * i], data[4 * i + 1], data[4 * i + 2], data[4 * i + 3]
    if not (n >= min_frames) or not all(math.isfinite(x) for x in (r, g, b)) or (r >= SENTINEL and b >= SENTINEL) or not (g > 0):
        return None
    return (r - b) / (32 * g), r, g, b

def programme(path):
    # The integrator's programme over the run that wrote `path`, from startup.jsonl in the file's own folder (the module writes both there):
    # 'SER on' when any native_rt_ser row says on or the last native_rt_path_state row counts a path_ser dispatch (path_ser may have drawn
    # some of its frames, whatever the rows' sampling), 'pixel shader' when the integrator ran (a native_rt_path_state row) with SER off
    # throughout, None without a state row.
    last = None; ser = False
    journal = os.path.join(os.path.dirname(os.path.abspath(path)), 'startup.jsonl')
    if os.path.isfile(journal):
        with open(journal, encoding='utf-8', errors='replace') as f:
            for line in f:
                if '"event":"native_rt_path_state"' in line or '"event":"native_rt_ser"' in line:
                    try:
                        row = json.loads(line)
                    except ValueError:
                        continue
                    if row.get('event') == 'native_rt_ser':
                        ser = ser or bool(row.get('on'))
                    else:
                        last = row.get('dispatches', last)
    if last is None:
        return None
    return 'SER on' if ser or last > 0 else 'pixel shader'

def against(a, w, h, data):
    # Only a pair whose runs both drew every frame on the pixel shader (SER off throughout: block F under -NoSer) is compared; else exit 1.
    mine, theirs = programme(a.file), programme(a.against)
    if mine != 'pixel shader' or theirs != 'pixel shader':
        sys.exit(f'--against: {a.file} ran with {mine}, {a.against} with {theirs} (None: no native_rt_path_state row in startup.jsonl beside it): '
                 'a pair must have run on the pixel shader alone (block F under -NoSer)')
    other = load(a.against, w, h)
    diffs = []; over = [0, 0, 0]; higher = lower = 0; only_one = 0
    sums = [0.0] * 6
    rows = [bytearray(3 * w) for _ in range(h)]
    for i in range(w * h):
        x = net_of(data, i, a.min_frames); y = net_of(other, i, a.min_frames)
        if x is None or y is None:
            only_one += (x is None) != (y is None); continue
        d = x[0] - y[0]; diffs.append(abs(d)); higher += d > 0; lower += d < 0
        for k, t in enumerate((0.01, 0.05, 0.25)):
            over[k] += abs(d) > t
        for k in range(3):
            sums[k] += x[1 + k]; sums[3 + k] += y[1 + k]
        if abs(d) < 0.01:
            px = b'\x40\x40\x40'
        else:
            v = int(128 + 127 * min((abs(d) - 0.01) / 0.49, 1)); px = bytes((v, 0, 0)) if d > 0 else bytes((0, 0, v))
        rows[i // w][3 * (i % w):3 * (i % w) + 3] = px
    diffs.sort()
    def pct(p):
        return diffs[min(len(diffs) - 1, int(p * len(diffs)))] if diffs else float('nan')
    m = len(diffs)
    print(f'against {a.against}: pixels forward-lit in both: {m}; in one of them only: {only_one}')
    if m:
        print(f'|net - net_against|: p50 {pct(0.5):.4f}, p90 {pct(0.9):.4f}, p99 {pct(0.99):.4f}, max {diffs[-1]:.4f}; higher at {100 * higher / m:.1f} %, lower at {100 * lower / m:.1f} %')
        print(f'|net - net_against| above 1 %: {100 * over[0] / m:.1f} %, above 5 %: {100 * over[1] / m:.1f} %, above 25 %: {100 * over[2] / m:.1f} %')
        print(f'those pixels together, net change: this file {(sums[0] - sums[2]) / (32 * sums[1]):+.4f}, the other {(sums[3] - sums[5]) / (32 * sums[4]):+.4f}')
    if a.against_png:
        png(a.against_png, w, h, rows); print(f'map against: {a.against_png}')

if __name__ == '__main__':
    main()
