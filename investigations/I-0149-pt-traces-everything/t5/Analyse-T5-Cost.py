"""I-0149 T5's cost (blocks EG and EGB, RESULT « T5 » and « T5b »): each measured run's GPU zones (`native_rt_gpu`, 1920x1080, either
level), the first 600-frame window dropped (the load), each zone's mean weighted by its windows' frames.

Usage: python -I Analyse-T5-Cost.py <evidence/I-0066/artifacts> <glob, e.g. i149-t5egp5r*-*>
"""
import glob
import json
import os
import sys

ZONES = ['frame', 'rt_reflect', 'rt_fog', 'rt_cache', 'rt_lights', 'dlss']


def main():
    base, pattern = sys.argv[1], sys.argv[2]
    for d in sorted(glob.glob(os.path.join(base, pattern))):
        p = os.path.join(d, 'startup.jsonl')
        if not os.path.exists(p):
            continue
        rows = []
        for line in open(p, encoding='utf-8', errors='replace'):
            if '"native_rt_gpu"' not in line:
                continue
            try:
                r = json.loads(line)
            except ValueError:
                continue
            if r.get('width') == 1920 and r.get('height') == 1080:
                rows.append(r)
        rows = rows[1:]
        out = [os.path.basename(d), f"level {rows[0].get('level') if rows else '-'}", f'windows {len(rows)}']
        for z in ZONES:
            w = [(r['zones'][z][0], r['zones'][z][1]) for r in rows if z in r['zones'] and r['zones'][z][0] > 0]
            n = sum(k for k, _ in w)
            out.append(f'{z} {sum(k * m for k, m in w) / n:.0f}' if n else f'{z} -')
        print('  '.join(out))


if __name__ == '__main__':
    main()
