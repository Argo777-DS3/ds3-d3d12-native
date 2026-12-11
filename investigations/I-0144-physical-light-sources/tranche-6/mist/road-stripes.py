# The Road's banks in froxel-column stripes (I-0144 12.1, the final review's H1): for each frame given, the box 600,360-900,540 of a
# 1920x1080 hold frame, its luma (Rec. 709) averaged per pixel column, the residual after a 25-px moving average (the slow gradient
# out), its standard deviation (the stripes) and the box's mean luma. Usage: python -I road-stripes.py <png> [<png> ...]
import sys
import numpy as np
from PIL import Image
for path in sys.argv[1:]:
    a=np.asarray(Image.open(path).convert('RGB'),dtype=np.float64)
    y=0.2126*a[...,0]+0.7152*a[...,1]+0.0722*a[...,2]
    box=y[360:540,600:900]
    col=box.mean(axis=0)
    k=25;pad=np.pad(col,(k//2,k//2),mode='edge');smooth=np.convolve(pad,np.ones(k)/k,mode='valid')
    print(f"{np.std(col-smooth):.2f}\t{box.mean():.1f}\t{path}")
