#!/usr/bin/env python3
"""I-0144 12.1 suite 11: the lava's shots read by region, the original's run against the native's (RESULT-13, run i144-lv4).

For each run folder given, every after-<step>-<shot>.png (Run-AlphaCast's turn) is read at its full size: the mean sRGB (0 to
255) of the whole frame and of each named region, and the frame's lava-orange share (a pixel with R >= 140, R - G >= 50 and
G >= B: bright, red over green, not purple). Output, a TSV on stdout: run, shot, region, R, G, B, and the share as region
'orange'. The shots are taken at fixed delays after each look key, not on the game's clock (the original arm keeps none in this
runner): two runs' shots of the same name are not the same moment of the lava's animation (D-0299), so read the runs' spreads, not
pairs.

  python Read-I144Lava.py --region lava=500:300:1300:100 <run folder> [<run folder> ...] > lava.tsv

A region is name=w:h:x:y (as ffmpeg's crop), in the shots' pixels. Nothing is written but stdout.
"""
import argparse, glob, os, re, sys

import numpy as np
from PIL import Image


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--region", action="append", default=[], help="name=w:h:x:y")
    ap.add_argument("runs", nargs="+")
    a = ap.parse_args()
    regions = []
    for r in a.region:
        name, _, crop = r.partition("=")
        m = re.fullmatch(r"(\d+):(\d+):(\d+):(\d+)", crop)
        if not re.fullmatch(r"[A-Za-z0-9_-]+", name) or not m or int(m.group(1)) < 1 or int(m.group(2)) < 1:
            raise SystemExit(f"region {r}: name=w:h:x:y, w and h at least 1")
        if name in ("frame", "orange") or name in (n for n, _ in regions):
            raise SystemExit(f"region {name}: a built-in or repeated name")
        regions.append((name, tuple(int(v) for v in m.groups())))
    names = [os.path.basename(os.path.normpath(run)) for run in a.runs]
    if len(set(names)) != len(names):
        raise SystemExit("two run folders of the same name")
    shots = []
    for run in a.runs:
        found = sorted(glob.glob(os.path.join(glob.escape(run), "after-*-*.png")),
                       key=lambda p: [int(v) for v in re.findall(r"\d+", os.path.basename(p))])
        if not found:
            raise SystemExit(f"no after-*-*.png in {run}")
        shots += [(os.path.basename(os.path.normpath(run)), p) for p in found]
    rows = []
    for run, path in shots:
        img = np.asarray(Image.open(path).convert("RGB"), dtype=np.float64)
        h, w, _ = img.shape
        shot = os.path.splitext(os.path.basename(path))[0]
        rows.append((run, shot, "frame", *img.reshape(-1, 3).mean(0)))
        for name, (cw, ch, x, y) in regions:
            if x + cw > w or y + ch > h:
                raise SystemExit(f"region {name} outside {path} ({w}x{h})")
            rows.append((run, shot, name, *img[y:y + ch, x:x + cw].reshape(-1, 3).mean(0)))
        r, g, b = img[..., 0], img[..., 1], img[..., 2]
        share = float(((r >= 140) & (r - g >= 50) & (g >= b)).mean())
        rows.append((run, shot, "orange", share, share, share))
    out = ["run\tshot\tregion\tR\tG\tB"]
    out += [f"{run}\t{shot}\t{reg}\t{x:.4f}\t{y:.4f}\t{z:.4f}" if reg == "orange" else
            f"{run}\t{shot}\t{reg}\t{x:.1f}\t{y:.1f}\t{z:.1f}" for run, shot, reg, x, y, z in rows]
    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
