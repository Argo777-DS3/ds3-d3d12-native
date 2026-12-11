#!/usr/bin/env python3
"""I-0144 step 10: a play run's stills read by region (the runs of Run-I144Step10.ps1's lantern and ambient parts).

For each run folder given, every still matching --stills (a glob, the hold's periodic shots hold-*.png by default) is read on the
full-size picture by one ffmpeg chain (crop + signalstats, Read-I144Shares.py's): the means of luma and of the two chroma planes
(YAVG, UAVG, VAVG, of 255) of each named region and of the frame. Output, a TSV on stdout: run, still, region, YAVG, UAVG, VAVG;
then one row per run and region on stderr: the stills counted, the mean and the range (largest minus smallest) of YAVG over them.

  python Read-I144Stills.py --region body=260:520:830:330 <run folder> [<run folder> ...]

A region is name=w:h:x:y (ffmpeg's crop). The stills of a play view are not one frozen moment (the mist, the flames and the idle
animation move): the range over a run's stills says how far two runs' means can be told apart.
The built-in « frame » row is the whole still (the window's caption and border included).
"""
import argparse, glob, os, re, subprocess, sys


def stats(path, crop):
    chain = (f"crop={crop}," if crop else "") + "signalstats,metadata=print:file=-"
    out = subprocess.run(["ffmpeg", "-hide_banner", "-loglevel", "error", "-i", path, "-vf", chain, "-f", "null", "-"],
                         capture_output=True, text=True, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))   # D-0199
    text = out.stdout + out.stderr
    got = []
    for key in ("YAVG", "UAVG", "VAVG"):
        m = re.search(rf"signalstats\.{key}=([0-9.]+)", text)
        if not m:
            raise SystemExit(f"no {key} for {path} ({crop})")
        got.append(float(m.group(1)))
    return got


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--stills", default="hold-*.png")
    ap.add_argument("--region", action="append", default=[], help="name=w:h:x:y")
    ap.add_argument("runs", nargs="+")
    a = ap.parse_args()
    regions = [("frame", "")]
    for r in a.region:
        name, crop = r.split("=", 1)
        if not re.fullmatch(r"\d+:\d+:\d+:\d+", crop) or name == "frame":   # « frame » is the whole picture's row
            raise SystemExit(f"region {r}")
        regions.append((name, crop))
    print("run\tstill\tregion\tYAVG\tUAVG\tVAVG")
    for run in a.runs:
        name = os.path.basename(os.path.normpath(run))
        stills = sorted(glob.glob(os.path.join(run, a.stills)), key=lambda s: [int(t) if t.isdigit() else t for t in re.split(r"(\d+)", os.path.basename(s))])
        if not stills:
            raise SystemExit(f"no still {a.stills} in {run}")
        levels = {}
        for s in stills:
            for rname, crop in regions:
                y, u, v = stats(s, crop)
                print(f"{name}\t{os.path.basename(s)}\t{rname}\t{y:.4f}\t{u:.4f}\t{v:.4f}")
                levels.setdefault(rname, []).append(y)
        for rname, _ in regions:
            lv = levels[rname]
            print(f"{name}\t{rname}\tstills {len(lv)}\tmean {sum(lv) / len(lv):.2f}\trange {max(lv) - min(lv):.2f}", file=sys.stderr)


if __name__ == "__main__":
    main()
