#!/usr/bin/env python3
"""I-0144 tranche 1 step 7: a held moment's share variants read by region.

For each run folder given, every cutscene-hold-<k>*.png of the hold asked is read on the full-size still by one ffmpeg chain
(crop + signalstats, the chain of tranche 1's regions.tsv): the luma mean (YAVG, of 255) of each named region and of the frame.
Output, a TSV on stdout: run, still, variant bits (the base shots 0), region, YAVG. Then, per run and region, a summary on stderr:
the base (the mean of the variant-0 shots and the hold's first picture), each variant's level and its share (base - variant).

  python Read-I144Shares.py --hold 0 --region balustrade=640:400:0:660 <run folder> [<run folder> ...]

A region is name=w:h:x:y (ffmpeg's crop). The shares are differences of displayed luma: after the tone curve they do not add up.
"""
import argparse, glob, os, re, subprocess, sys


def yavg(path, crop):
    chain = (f"crop={crop}," if crop else "") + "signalstats,metadata=print:key=lavfi.signalstats.YAVG:file=-"
    out = subprocess.run(["ffmpeg", "-hide_banner", "-loglevel", "error", "-i", path, "-vf", chain, "-f", "null", "-"],
                         capture_output=True, text=True, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))   # D-0199
    m = re.search(r"YAVG=([0-9.]+)", out.stdout + out.stderr)
    if not m:
        raise SystemExit(f"no YAVG for {path} ({crop})")
    return float(m.group(1))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--hold", type=int, default=0)
    ap.add_argument("--region", action="append", default=[], help="name=w:h:x:y")
    ap.add_argument("runs", nargs="+")
    a = ap.parse_args()
    regions = [("frame", "")]
    for r in a.region:
        name, crop = r.split("=", 1)
        if not re.fullmatch(r"\d+:\d+:\d+:\d+", crop):
            raise SystemExit(f"region {r}")
        regions.append((name, crop))
    print("run\tstill\tvariant\tregion\tYAVG")
    for run in a.runs:
        name = os.path.basename(os.path.normpath(run))
        # hold k alone: cutscene-hold-<k>.png and cutscene-hold-<k>-v<bits>-<n>.png, never hold 1x under --hold 1 (step review L5)
        stills = sorted(s for s in glob.glob(os.path.join(run, f"cutscene-hold-{a.hold}*.png"))
                        if re.fullmatch(rf"cutscene-hold-{a.hold}(-.*)?\.png", os.path.basename(s)))
        if not stills:
            raise SystemExit(f"no still of hold {a.hold} in {run}")
        levels = {}
        for s in stills:
            m = re.search(r"-v(\d+)-(\d+)\.png$", s)
            bits = int(m.group(1)) if m else 0
            for rname, crop in regions:
                y = yavg(s, crop)
                print(f"{name}\t{os.path.basename(s)}\t{bits}\t{rname}\t{y:.4f}")
                levels.setdefault(rname, {}).setdefault(bits, []).append(y)
        for rname, _ in regions:
            lv = levels[rname]
            if 0 not in lv:
                print(f"{name}\t{rname}\tno base shot (variant 0): no share", file=sys.stderr)
                continue
            base = sum(lv[0]) / len(lv[0])
            spread = max(lv[0]) - min(lv[0])
            parts = [f"base {base:.2f} (n {len(lv[0])}, range {spread:.2f})"]
            for bits in sorted(b for b in lv if b):
                v = sum(lv[bits]) / len(lv[bits])
                parts.append(f"v{bits} {v:.2f} (share {base - v:+.2f})")
            print(f"{name}\t{rname}\t" + "; ".join(parts), file=sys.stderr)


if __name__ == "__main__":
    main()
