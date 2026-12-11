"""Bridge br4 views: YAVG per frame (ffmpeg signalstats, under the 32-row title bar), arm differences,
contact sheet, crop sheet, shaft rows from startup.jsonl. Read-only on the evidence runs."""
import glob, json, os, re, subprocess, sys
import numpy as np
from PIL import Image, ImageDraw

RUNS = "C:/Users/User/Desktop/DS3_evidences/I-0066/artifacts/i144-br4-peak-bridge-"
OUT = "C:/Users/User/Desktop/DS3_evidences/I-0144/artifacts/tranche-6/"
FF = glob.glob(os.path.expandvars("%LOCALAPPDATA%/Microsoft/WinGet/Packages/**/ffmpeg.exe"), recursive=True)[0]
ARMS = ["orig", "default", "rt", "rtnoshaft", "pt"]
STEPS = ["step-%d" % i for i in range(8, 15)]
FRAMES = STEPS + ["hold-3"]
W, H = 1920, 1080

def path(a, f): return "%s%s/%s.png" % (RUNS, a, f)

def yavg(p):
    r = subprocess.run([FF, "-hide_banner", "-c:v", "mjpeg", "-i", p, "-vf",
        "crop=iw:ih-32:0:32,signalstats,metadata=print:key=lavfi.signalstats.YAVG:file=-", "-f", "null", "-"],
        capture_output=True, creationflags=0x08000000, text=True)
    m = re.search(r"YAVG=([0-9.]+)", r.stdout + r.stderr)
    return float(m.group(1)) if m else float("nan")

def luma(p):  # 8-bit gray under the title bar, via ffmpeg
    r = subprocess.run([FF, "-hide_banner", "-loglevel", "error", "-c:v", "mjpeg", "-i", p, "-vf",
        "crop=iw:ih-32:0:32,format=gray", "-f", "rawvideo", "-"], capture_output=True, creationflags=0x08000000)
    return np.frombuffer(r.stdout, np.uint8).astype(np.float64).reshape(-1)

def diff(a, b, f):
    d = luma(path(a, f)) - luma(path(b, f))
    return float(np.abs(d).mean()), float(d.mean())

rows = []
for a in ARMS:
    for f in FRAMES:
        rows.append(("yavg", a, f, "%.3f" % yavg(path(a, f)), "", ""))
best = (None, -1)
for f in STEPS:
    for x, y in (("rt", "rtnoshaft"), ("orig", "default"), ("rt", "pt")):
        ab, sg = diff(x, y, f)
        rows.append(("diff", "%s-%s" % (x, y), f, "", "%.3f" % ab, "%.3f" % sg))
        if (x, y) == ("rt", "rtnoshaft") and ab > best[1]: best = (f, ab)
os.makedirs(OUT + "contrast", exist_ok=True)
with open(OUT + "contrast/br4-views.tsv", "w", newline="") as fh:
    fh.write("kind\tarm_or_pair\tframe\tYAVG\tmean_abs_luma_diff\tmean_signed_luma_diff\n")
    for r in rows: fh.write("\t".join(r) + "\n")

# contact sheet
TW, TH, LW, TOP = 384, 210, 90, 24
sheet = Image.new("RGB", (LW + TW * 7, TOP + TH * 5), (20, 20, 20))
d = ImageDraw.Draw(sheet)
for j, f in enumerate(STEPS): d.text((LW + j * TW + 6, 6), f, fill=(255, 255, 255))
for i, a in enumerate(ARMS):
    d.text((6, TOP + i * TH + TH // 2), a, fill=(255, 255, 255))
    for j, f in enumerate(STEPS):
        im = Image.open(path(a, f)).convert("RGB").crop((0, 32, W, H)).resize((TW, TH), Image.LANCZOS)
        sheet.paste(im, (LW + j * TW, TOP + i * TH))
sheet.save(OUT + "sheet-bridge-br4.png")

# crop sheet at the step of the largest rt-rtnoshaft abs diff (960x540 central region, under the bar)
f = best[0]
cs = Image.new("RGB", (960, 540 * 5))
for i, a in enumerate(ARMS):
    im = Image.open(path(a, f)).convert("RGB")
    x0, y0 = (W - 960) // 2, 32 + (H - 32 - 540) // 2
    cs.paste(im.crop((x0, y0, x0 + 960, y0 + 540)), (0, i * 540))
cs.save(OUT + "crop-bridge-br4-maxdiff.png")
print("crop step", f, best[1])

# shaft rows (fields are numeric 0/1: top-level "enable" in native rows, slot[].enable in the reference keeper)
def on(j):
    for k in (j, *[x for x in j.get("slot", []) if isinstance(x, dict)]):
        for f in ("enable", "enabled"):
            if k.get(f) is True or (isinstance(k.get(f), int) and not isinstance(k.get(f), bool) and k.get(f) == 1): return True
    return False
def last_rows(a):
    ev = ["reference_shaft_keeper"] if a == "orig" else ["native_shaft_slot"]
    en, last, cnt = None, None, 0
    sy = sr = None
    for line in open(path(a, "startup").replace("startup.png", "startup.jsonl"), encoding="utf-8", errors="replace"):
        try: j = json.loads(line)
        except Exception: continue
        e = j.get("event")
        if e in ev and on(j):
            cnt += 1; last = line.strip()
        if e == "native_yebis_shafts_state": sy = line.strip()
        if e == "native_rt_sun_light": sr = line.strip()
    print("ARM", a, "count", cnt)
    print(" last enabled:", (last or "NONE")[:400])
    if a != "orig":
        print(" yebis_shafts_state:", (sy or "NONE")[:300])
        print(" rt_sun_light:", (sr or "NONE")[:300])
for a in ARMS: last_rows(a)
