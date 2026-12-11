# I-0149 T4: the GPU zones of the measured runs (native_rt_gpu, PT level, 1920x1080), the first window dropped, each zone's mean weighted by its windows' frames. Args: runs folder, glob.
import json,sys,glob,os
base=sys.argv[1] if len(sys.argv)>1 else "evidence/I-0066/artifacts"
zones=["frame","rt_reflect","rt_water","rt_fog","rt_cache","dlss","rt_path_water","rt_path_glass","rt_path_crystal"]
for d in sorted(glob.glob(base+"/"+(sys.argv[2] if len(sys.argv)>2 else "i149-t4wgcr1-*"))):
    rows=[]
    p=d+"/startup.jsonl"
    if not os.path.exists(p):continue
    for line in open(p,encoding="utf-8",errors="replace"):
        if '"native_rt_gpu"' not in line:continue
        try:r=json.loads(line)
        except Exception:continue
        if r.get("level")!="pt" or r.get("width")!=1920 or r.get("height")!=1080:continue
        rows.append(r)
    rows=rows[1:]  # drop the first window (load)
    print(os.path.basename(d),"windows",len(rows),"serials",[r["serial"] for r in rows][:1],"..",[r["serial"] for r in rows][-1:])
    for z in zones:
        w=[(r["zones"][z][0],r["zones"][z][1]) for r in rows if z in r["zones"] and r["zones"][z][0]>0]   # (frames, mean) per window
        v=[m for _,m in w];n=sum(k for k,_ in w)
        mean=sum(k*m for k,m in w)/n if n else 0   # weighted by each window's frames (the final review's L8)
        print(f"  {z:16s} n={n:6d} mean={mean:9.1f} min={min(v) if v else 0:9.1f} max={max(v) if v else 0:9.1f}")
    st=[l for l in open(p,encoding="utf-8",errors="replace") if '"native_rt_path_state"' in l]
    if st:print("  path_state:",st[-1].strip()[:400])
