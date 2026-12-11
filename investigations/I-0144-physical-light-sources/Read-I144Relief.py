#!/usr/bin/env python3
"""I-0144 5h: the relief of a play run's stills (Thomas 2026-12-01 00:36: the flat look), measured, not judged by eye.

For each run folder given, every still matching --stills (hold-*.png by default) is read as luma (Rec. 709 weights on the sRGB
values, 0 to 255; the window's caption cut by --top pixels). Two numbers a still:
  mean   the frame's mean luma (YAVG's scale);
  relief the local contrast: the root mean square of log2((Y + 1) / (blur(Y) + 1)), blur a box of --box pixels (a separable
         mean), over the pixels whose blur is above --floor (the near-black sky and holes left out). In stops: how far a pixel
         stands from its neighbourhood, so a frame lit evenly (flat) reads low and one with shaded sides and modelled forms high,
         whatever its overall level.
Output, a TSV on stdout: run, still, mean, relief; then one row per run on stderr: the stills counted, the means of both and
their ranges (largest minus smallest), which say how far two runs can be told apart.

  python Read-I144Relief.py <run folder> [<run folder> ...]
"""
import argparse, glob, os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'scripts'))
from client_box import refuse_client_run
import numpy as np
from PIL import Image


def box(a, n):
    """A separable n x n mean (edges by replication)."""
    k = n // 2
    p = np.pad(a, k, mode="edge")
    c = np.cumsum(np.cumsum(p, axis=0), axis=1)
    c = np.pad(c, ((1, 0), (1, 0)))
    h, w = a.shape
    return (c[n:n + h, n:n + w] - c[:h, n:n + w] - c[n:n + h, :w] + c[:h, :w]) / (n * n)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--stills", default="hold-*.png")
    ap.add_argument("--top", type=int, default=30, help="pixels cut at the top (the caption)")
    ap.add_argument("--box", type=int, default=33)
    ap.add_argument("--floor", type=float, default=4.0)
    ap.add_argument("runs", nargs="+")
    a = ap.parse_args()
    for run in a.runs:
        stills = sorted(glob.glob(os.path.join(run, "**", a.stills), recursive=True))
        means, reliefs = [], []
        for path in stills:
            refuse_client_run(os.path.dirname(os.path.abspath(path)), 'Read-I144Relief.py')   # D-0337: --top cuts the earlier window's caption
            rgb = np.asarray(Image.open(path).convert("RGB"), dtype=np.float64)[a.top:]
            y = rgb[..., 0] * 0.2126 + rgb[..., 1] * 0.7152 + rgb[..., 2] * 0.0722
            b = box(y, a.box)
            keep = b > a.floor
            d = np.log2((y + 1) / (b + 1))[keep]
            relief = float(np.sqrt(np.mean(d * d))) if d.size else float("nan")
            means.append(float(y.mean())); reliefs.append(relief)
            print(f"{os.path.basename(run.rstrip('/\\'))}\t{os.path.basename(path)}\t{y.mean():.2f}\t{relief:.4f}")
        if stills:
            print(f"{os.path.basename(run.rstrip('/\\'))}\tstills {len(stills)}\tmean {np.mean(means):.2f} (range {np.ptp(means):.2f})"
                  f"\trelief {np.mean(reliefs):.4f} (range {np.ptp(reliefs):.4f})", file=sys.stderr)
        else:
            print(f"{run}\tno stills", file=sys.stderr)


if __name__ == "__main__":
    main()
