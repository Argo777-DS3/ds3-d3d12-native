# I-0144 suite 12: from the full gparam TSVs (Get-GparamValues-Invariant2.ps1) pick the Env Map rows and the LightSet fields that mention ambient/env/diffuse/spec/hemi/sky (+ giOcclusion, Fog colour excluded).
import sys, os, re, csv, glob
src, out = sys.argv[1], sys.argv[2]
envrows, lights = [], []
pat = re.compile(r'ambient|env|diff|spec|hemi|sky|gi', re.I)
for f in sorted(glob.glob(os.path.join(src, '*.tsv'))):
    fn = os.path.basename(f)[:-4]
    for ln in open(f, encoding='utf-8-sig'):
        if ln.startswith('#') or ln.startswith('group\t'): continue
        c = ln.rstrip('\r\n').split('\t')
        if len(c) < 7: continue
        g, p, t, i, fl, hx, p1 = c[:7]
        if g == 'Env Map': envrows.append([fn, i, p1.strip(), p, fl])
        elif g == 'LightSet' and (pat.search(p) or pat.search(p1)): lights.append([fn, i, p1.strip(), p, t, fl, hx])
w = lambda n, h, r: open(os.path.join(out, n), 'w', newline='').write('\r\n'.join('\t'.join(x) for x in [h] + r) + '\r\n')
w('gparam_envmap_rows.tsv', ['file', 'value_id', 'param_name1', 'param_name2', 'value'], envrows)
w('gparam_lightset_env_rows.tsv', ['file', 'value_id', 'param_name1', 'param_name2', 'type', 'value', 'hex'], lights)
print(len(envrows), len(lights))
