#!/usr/bin/env python3
"""I-0144 12.1 suite 9, part walkfade: each run's keys.mp4 read for a jump of the whole picture at a still camera.

  python -I Read-I144WalkJump.py <out folder> <artifacts folder> <run> [<run> ...]

Each film is decoded whole at 480x270 grey (60 frames/s, ffmpeg); per frame the whole frame's mean luma (0-255), its top, middle
and bottom thirds' and the mean |frame-to-frame change| (motion). Written to <out folder>: walkfade.json (per run: the largest jump
of the whole mean, its time; still_jump, the largest jump where the motion stayed under 0.6 for the 15 frames before, its time
still_jump_t (s), still_around the whole mean every 12 frames from 6 frames before it; per_s the whole mean at each second 10 to
23), walkfade-curves.npz (the curves) and walkfade-curves.png (black the whole, blue the top third, green the middle, orange the
bottom, grey the motion x8). The sheet walkfade-snap.jpg: each run's frames 0.1 s before and 0.1 s after its still jump, by
  ffmpeg -ss <still_jump_t - 0.1> -i keys.mp4 -vf "select='eq(n,0)+eq(n,12)',scale=640:360,tile=2x1" -frames:v 1, stacked.
"""
import subprocess, sys, json, os
import numpy as np
from PIL import Image, ImageDraw

outdir = sys.argv[1]
root = sys.argv[2]
runs = sys.argv[3:]
out = {}
curves = {}
for r in runs:
    film = os.path.join(root, r, 'keys.mp4')
    p = subprocess.run(['ffmpeg', '-hide_banner', '-loglevel', 'error', '-i', film, '-vf', 'scale=480:270,format=gray',
                        '-f', 'rawvideo', '-'], capture_output=True,
                       creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))   # D-0199
    f = np.frombuffer(p.stdout, dtype=np.uint8).reshape(-1, 270, 480).astype(np.float32)
    n = len(f)
    whole = f.mean(axis=(1, 2))
    sky = f[:, :90, :].mean(axis=(1, 2))
    mid = f[:, 90:180, :].mean(axis=(1, 2))
    low = f[:, 180:, :].mean(axis=(1, 2))
    motion = np.r_[0, np.abs(np.diff(f, axis=0)).mean(axis=(1, 2))]
    curves[r] = dict(whole=whole, sky=sky, mid=mid, low=low, motion=motion)
    # biggest single-frame jump in whole luma (excluding first 1 s)
    dw = np.abs(np.diff(whole))
    k = int(np.argmax(dw[60:]) + 60)
    out[r] = dict(frames=n, whole_mean=float(whole.mean()), max_jump=float(dw[k]), max_jump_frame=k,
                  max_jump_t=k / 60.0, around=[round(float(x), 2) for x in whole[max(0, k - 10):k + 11]])
    # the still frames: a change of the picture with no camera motion around it (the mist's step or fade)
    still = np.array([motion[max(0, j - 15):j - 1].max() < 0.6 if j > 16 else False for j in range(1, n)])
    dws = np.where(still, dw, 0)
    ks = int(np.argmax(dws))
    out[r]['still_jump'] = float(dws[ks]); out[r]['still_jump_t'] = ks / 60.0
    out[r]['still_around'] = [round(float(x), 2) for x in whole[max(0, ks - 6):ks + 200:12]]
    out[r]['per_s'] = {str(t): round(float(whole[t * 60]), 2) for t in range(10, 24) if t * 60 < n}
open(os.path.join(outdir, 'walkfade.json'), 'w').write(json.dumps(out, indent=1))
print(json.dumps(out, indent=1))
np.savez(os.path.join(outdir, 'walkfade-curves.npz'), **{f'{r}__{k}': v for r, c in curves.items() for k, v in c.items()})
# plot
W, H = 1400, 220 * len(runs)
img = Image.new('RGB', (W, H), 'white')
d = ImageDraw.Draw(img)
cols = dict(whole=(0, 0, 0), sky=(30, 90, 200), mid=(30, 150, 60), low=(200, 80, 30), motion=(150, 150, 150))
for i, r in enumerate(runs):
    y0 = i * 220
    d.text((5, y0 + 2), r, fill=(0, 0, 0))
    c = curves[r]
    n = len(c['whole'])
    for k, col in cols.items():
        v = c[k] * (8 if k == 'motion' else 1)
        pts = [(10 + j * (W - 20) / n, y0 + 210 - min(200, max(0, float(v[j]) * 200 / 160))) for j in range(n)]
        d.line(pts, fill=col, width=1)
img.save(os.path.join(outdir, 'walkfade-curves.png'))
