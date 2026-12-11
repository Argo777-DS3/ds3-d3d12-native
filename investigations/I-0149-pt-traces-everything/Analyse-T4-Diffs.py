# I-0149 T4: per look, the before (ptnodiel) and after (pt) arms' pixel differences (max over RGB, HUD rows skipped), and x4 difference pictures. Run from the checkout's root.
import sys,os
from PIL import Image,ImageChops
import numpy as np
A="evidence/I-0066/artifacts"
O="evidence/I-0149/artifacts/t4/diffs"
os.makedirs(O,exist_ok=True)
for pre,view in [("i149-t4gac","m37glass"),("i149-t4cfc","m45friede"),("i149-t4wfc","m33farron"),("i149-t4crc","m33lizard"),("i149-t4wac","m30water"),("i149-t4gac","m51glass")]:
    a=f"{A}/{pre}r1-ptnodiel-{view}";b=f"{A}/{pre}r1-pt-{view}"
    for name in ["teleported.png"]+[f"after-{i}-2.png" for i in range(1,7)]:
        pa,pb=os.path.join(a,name),os.path.join(b,name)
        if not(os.path.exists(pa) and os.path.exists(pb)):continue
        x=np.asarray(Image.open(pa).convert("RGB"),dtype=np.int16);y=np.asarray(Image.open(pb).convert("RGB"),dtype=np.int16)
        if x.shape!=y.shape:print(view,name,"shape",x.shape,y.shape);continue
        d=np.abs(x-y).max(axis=2)
        h=d[60:-60,:]  # skip HUD rows roughly
        print(f"{view:10s} {name:16s} mean={h.mean():5.2f} >16:{(h>16).mean()*100:5.2f}% >48:{(h>48).mean()*100:5.2f}%")
        Image.fromarray(np.clip(d*4,0,255).astype(np.uint8)).save(f"{O}/{pre}-{view}-{name[:-4]}-diff.png")
# The regions' means (rows y0:y1, columns x0:x1 of the 1920x1080 pictures): the glass and a control beside it.
for pre,view,look,regions in [("i149-t4gac","m37glass",3,{"panes":(300,450,860,1010),"rose":(80,200,880,1000),"pillar (control)":(300,450,1100,1160)}),
                              ("i149-t4cfc","m45friede",5,{"window":(200,420,620,745),"wall (control)":(200,420,780,880)})]:
    for arm in ["base","ptnodiel","pt"]:
        x=np.asarray(Image.open(f"{A}/{pre}r1-{arm}-{view}/after-{look}-2.png").convert("RGB"),dtype=float)
        print(view,"look",look,arm," ".join(f"{k}={x[a:b,c:d].mean(axis=(0,1)).round(1).tolist()}" for k,(a,b,c,d) in regions.items()))
