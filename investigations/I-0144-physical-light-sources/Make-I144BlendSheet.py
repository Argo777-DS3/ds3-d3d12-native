#!/usr/bin/env python3
"""I-0144 12.1 suite 10, part walkblend: the sheet of the walked Road -> m31 border, the LUT switch against the blend (i144-wb1: grading-lut-blend.flag, then
opt-in; the blend play's default since 2026-12-07) and the original (part walkorig).

  python -I Make-I144BlendSheet.py <out.jpg> <artifacts folder> <t0> <t1> <step> <label>=<run> [<label>=<run> ...]

Each run's keys.mp4 at the film times t0, t0+step, ... up to t1 (seconds), 384x216 each, one row a run, its label and the time on
each frame; under the rows, each run's whole-frame mean luma (0-255, 480x270 grey, as Read-I144WalkJump.py) against the film
time from t0 - 3 to t1 + 3, one colour a run, the frames' times marked. ffmpeg runs hidden (D-0199).
"""
import subprocess, sys, os
import numpy as np
from PIL import Image, ImageDraw

out, root, t0, t1, step = sys.argv[1], sys.argv[2], float(sys.argv[3]), float(sys.argv[4]), float(sys.argv[5])
runs = [a.split('=', 1) for a in sys.argv[6:]]
hidden = getattr(subprocess, 'CREATE_NO_WINDOW', 0)
times = []
t = t0
while t <= t1 + 1e-6:
    times.append(round(t, 3)); t += step
W, H, LABEL = 384, 216, 150
COLOURS = [(220, 60, 60), (40, 120, 220), (40, 160, 60), (200, 130, 20), (140, 60, 180)]


def frame(film, at):
    p = subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-ss', f'{at:.3f}', '-i', film, '-frames:v', '1',
                        '-vf', f'scale={W}:{H}', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-'], capture_output=True, creationflags=hidden)
    if len(p.stdout) != W * H * 3:
        return Image.new('RGB', (W, H), (60, 0, 0))
    return Image.frombuffer('RGB', (W, H), p.stdout)


def whole(film):
    p = subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-i', film, '-vf', 'scale=480:270,format=gray',
                        '-f', 'rawvideo', '-'], capture_output=True, creationflags=hidden)
    f = np.frombuffer(p.stdout, dtype=np.uint8).reshape(-1, 270, 480).astype(np.float32)
    return f.mean(axis=(1, 2))


PH = 360
sheet = Image.new('RGB', (LABEL + W * len(times), H * len(runs) + PH + 30), (24, 24, 24))
draw = ImageDraw.Draw(sheet)
curves = []
for row, (label, run) in enumerate(runs):
    film = os.path.join(root, run, 'keys.mp4')
    draw.text((8, row * H + 8), label, fill=(255, 255, 255))
    draw.text((8, row * H + 26), run[-28:], fill=(170, 170, 170))
    for col, at in enumerate(times):
        sheet.paste(frame(film, at), (LABEL + col * W, row * H))
        draw.text((LABEL + col * W + 6, row * H + 6), f'{at:.2f} s', fill=(255, 255, 0))
    curves.append(whole(film))
# The curves: film time t0 - 3 .. t1 + 3 (60 frames/s), luma 20 .. 80.
top = H * len(runs) + 20
x0, x1 = LABEL, sheet.width - 20
a, b = t0 - 3, t1 + 3
lo, hi = 20.0, 80.0
X = lambda s: x0 + (s - a) / (b - a) * (x1 - x0)
Y = lambda v: top + PH - (min(max(v, lo), hi) - lo) / (hi - lo) * PH
for v in range(int(lo), int(hi) + 1, 10):
    draw.line([(x0, Y(v)), (x1, Y(v))], fill=(60, 60, 60)); draw.text((x0 - 30, Y(v) - 6), str(v), fill=(170, 170, 170))
for at in times:
    draw.line([(X(at), top), (X(at), top + PH)], fill=(80, 80, 40))
for s in range(int(np.ceil(a)), int(b) + 1):
    draw.text((X(s) - 6, top + PH + 2), str(s), fill=(170, 170, 170))
for k, c in enumerate(curves):
    n = np.arange(len(c)) / 60.0
    pts = [(X(s), Y(v)) for s, v in zip(n, c) if a <= s <= b]
    if len(pts) > 1:
        draw.line(pts, fill=COLOURS[k % len(COLOURS)], width=2)
    draw.text((8, top + 10 + 18 * k), runs[k][0], fill=COLOURS[k % len(COLOURS)])
draw.text((8, top + PH - 14), 'mean luma / film s', fill=(170, 170, 170))
sheet.save(out, quality=88)
print(out, sheet.size)
