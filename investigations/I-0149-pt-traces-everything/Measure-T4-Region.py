# I-0149 T4: the luma Y' (Rec. 709 weights on the sRGB values, 0-255; not ffmpeg's YAVG) and its 90th percentile over a box of each
# named screenshot. The box must fit every picture (refused otherwise) and hold the same content in each: a camera-look run's
# pictures do not align between runs (the swamp's figures withdrawn for that, the step review's M2).
# Usage: python -I Measure-T4-Region.py x:y:w:h <png> [<png> ...]
import sys
import numpy as np
from PIL import Image
x, y, w, h = (int(v) for v in sys.argv[1].split(':'))
for p in sys.argv[2:]:
    im = np.asarray(Image.open(p).convert('RGB')).astype(float)
    if x < 0 or y < 0 or x + w > im.shape[1] or y + h > im.shape[0]:
        raise SystemExit(f'{p}: the box {w}x{h} at {x},{y} does not fit its {im.shape[1]}x{im.shape[0]} picture')
    v = im[y:y + h, x:x + w] @ [0.2126, 0.7152, 0.0722]
    print(f"{p}: mean luma Y' {v.mean():.1f}, p90 {np.percentile(v, 90):.1f} over {w}x{h} at {x},{y}")
