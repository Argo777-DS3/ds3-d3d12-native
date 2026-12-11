#!/usr/bin/env python3
"""I-0144: a sheet of stills in a grid, each tile captioned, by one ffmpeg call.

  python Make-I144Sheet.py --out sheet.png --cols 4 --tile 960 \
      --cell "original|<run>/hold-3.png|1912:1049:8:31" --cell "native|<run>/hold-3.png|1912:1049:8:31" ...

A cell is caption|picture|crop (crop w:h:x:y, ffmpeg's, optional). The cells fill the grid row by row; every tile is scaled to
--tile pixels wide. The runs' pictures are screen shots of 1920x1080: a window with its caption shows its client area from
(8, 31), so 1912:1049:8:31 gives the client area of a run made before D-0337 in both modes; a run with client.json (the native
borderless since D-0337) holds its client from (0, 0): its crop comes from scripts/Get-RunClient.ps1.
The cells of one row must share one aspect ratio (ffmpeg's hstack refuses mixed heights); apostrophes are dropped from captions.
The captions are drawn by ffmpeg's drawtext (Arial); the pictures are JPEG under a .png name (Pilot-Game's shots).
"""
import argparse, subprocess, sys


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--cols", type=int, required=True)
    ap.add_argument("--tile", type=int, default=960)
    ap.add_argument("--cell", action="append", required=True, help="caption|picture|crop")
    a = ap.parse_args()
    cells = []
    for c in a.cell:
        parts = c.split("|")
        if len(parts) not in (2, 3):
            raise SystemExit(f"cell {c}")
        cells.append((parts[0], parts[1], parts[2] if len(parts) == 3 else ""))
    if len(cells) % a.cols:
        raise SystemExit(f"{len(cells)} cells do not fill rows of {a.cols}")
    args = ["ffmpeg", "-hide_banner", "-loglevel", "error", "-y"]
    for _, path, _ in cells:
        args += ["-i", path]
    chains = []
    for i, (caption, _, crop) in enumerate(cells):
        text = caption.replace("%", "%%").replace("\\", "").replace(":", r"\:").replace("'", "").replace(",", r"\,")
        chain = f"[{i}:v]" + (f"crop={crop}," if crop else "") + f"scale={a.tile}:-2,drawtext=fontfile='C\\:/Windows/Fonts/arial.ttf':text='{text}':x=12:y=12:fontsize=26:fontcolor=white:box=1:boxcolor=black@0.6:boxborderw=6[t{i}]"
        chains.append(chain)
    rows = len(cells) // a.cols
    for r in range(rows):
        ins = "".join(f"[t{r * a.cols + c}]" for c in range(a.cols))
        chains.append(f"{ins}hstack=inputs={a.cols}[r{r}]" if a.cols > 1 else f"{ins}null[r{r}]")
    ins = "".join(f"[r{r}]" for r in range(rows))
    chains.append(f"{ins}vstack=inputs={rows}[out]" if rows > 1 else f"{ins}null[out]")
    args += ["-filter_complex", ";".join(chains), "-map", "[out]", "-frames:v", "1", a.out]
    done = subprocess.run(args, capture_output=True, text=True, creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))   # D-0199
    if done.returncode:
        sys.stderr.write(done.stderr)
        raise SystemExit(done.returncode)
    print(a.out)


if __name__ == "__main__":
    main()
