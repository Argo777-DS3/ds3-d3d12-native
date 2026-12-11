#!/usr/bin/env python3
"""I-0144, D-0319's walking run (Run-I144Step10.ps1 -Part walk): a run's film read for a light that pulses.

For each run folder given, its casts.mp4 (or --film's name) is decoded once at 480x270 grey (ffmpeg) from --start for --dur seconds, and each named
region's mean luma (0-255, on the reduced frame) is followed frame by frame: its mean, its standard deviation, its smallest and
largest values, the mean of |frame-to-frame change| and the count of changes over 1 step (give a span where the character
stands: a steady light gives a flat curve there). A map of each pixel's mean |frame-to-frame change| over the span is written
next to the film (flicker-map-<start>-<dur>.png, black 0, white 1.5 steps or more).

  python -I Read-I144Walk.py --start 90.5 --dur 12 --region wall=320:190:130:60 <run folder> [<run folder> ...]

A region is name=x:y:w:h on the 480x270 frame (x4 for the 1920x1080 film). Two runs are never the same frames: compare the
curves' shapes (flat or pulsing), not frame by frame.
"""
import argparse, os, subprocess, sys

import numpy as np
from PIL import Image


def frames(film, start, dur):
    out = subprocess.run(["ffmpeg", "-hide_banner", "-loglevel", "error", "-ss", str(start), "-t", str(dur), "-i", film,
                          "-vf", "scale=480:270,format=gray", "-f", "rawvideo", "-"], capture_output=True,
                         creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))   # D-0199
    if out.returncode or not out.stdout:
        raise SystemExit(f"ffmpeg failed on {film}: {out.stderr.decode(errors='replace')[:300]}")
    return np.frombuffer(out.stdout, dtype=np.uint8).reshape(-1, 270, 480).astype(np.float32)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("runs", nargs="+")
    ap.add_argument("--start", type=float, required=True)
    ap.add_argument("--dur", type=float, required=True)
    ap.add_argument("--region", action="append", default=[])
    ap.add_argument("--film", default="casts.mp4")   # 12.1 suite 9 (walkfade): keys.mp4, -VideoKeys' film
    a = ap.parse_args()
    regions = []
    for r in a.region:
        name, rect = r.split("=", 1)
        x, y, w, h = (int(t) for t in rect.split(":"))
        if w <= 0 or h <= 0 or x < 0 or y < 0 or x + w > 480 or y + h > 270:
            raise SystemExit(f"region outside the 480x270 frame: {r}")
        regions.append((name, x, y, w, h))
    print("run\tregion\tframes\tmean\tstd\tmin\tmax\tmean_abs_change\tchanges_over_1")
    for run in a.runs:
        f = frames(os.path.join(run, a.film), a.start, a.dur)
        if len(f) < 3:
            raise SystemExit(f"{run}: under 3 frames in the span")
        for name, x, y, w, h in [("frame", 0, 0, 480, 270)] + regions:
            v = f[:, y:y + h, x:x + w].mean(axis=(1, 2))
            d = np.abs(np.diff(v))
            print(f"{os.path.basename(os.path.normpath(run))}\t{name}\t{len(v)}\t{v.mean():.2f}\t{v.std():.3f}\t{v.min():.2f}\t{v.max():.2f}\t{d.mean():.3f}\t{int((d > 1).sum())}")
        m = np.abs(np.diff(f, axis=0)).mean(axis=0)
        Image.fromarray(np.clip(m / 1.5 * 255, 0, 255).astype(np.uint8)).save(os.path.join(run, f"flicker-map-{a.start:g}-{a.dur:g}.png"))


if __name__ == "__main__":
    main()
