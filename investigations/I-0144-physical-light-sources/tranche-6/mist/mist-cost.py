import json,glob,statistics,sys
# the runs' glob as the first argument (the final review's L5; default the mistcost runs'), run from the artifacts folder: python mist-cost.py 'i144-mcr1-*'
for d in sorted(glob.glob(sys.argv[1] if len(sys.argv)>1 else 'i144-mc[12]-*')):
    rows=[json.loads(l) for l in open(d+'/startup.jsonl',encoding='utf-8',errors='replace') if '"event":"native_rt_gpu"' in l]
    rows=[r for r in rows if 'zones' in r and r['zones']['frame'][0]>100]
    last=rows[-6:]
    def m(z): return statistics.median(r['zones'][z][1] for r in last)/1000
    print(f"{d:32s} n={len(rows):2d} frame {m('frame'):6.2f} fog {m('rt_fog'):5.2f} apply {m('rt_fog_apply'):5.2f} reflect {m('rt_reflect'):6.2f} serials {[r['serial'] for r in last][0]}-{last[-1]['serial']}")
