# I-0144 suite 12: read the GILM cube DDS files (BC6H_UF16, 128x128, 7 mips, 6 faces), write per-cube statistics (TSV + JSON) and tone-mapped previews. Read-only on the DDS.
import sys, os, json, glob, struct
import numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import bc6h
RAW, OUT = sys.argv[1], sys.argv[2]
FACES = ['+X', '-X', '+Y', '-Y', '+Z', '-Z']
def face_dirs(n):
    u = (2 * (np.arange(n) + 0.5) / n - 1)[None, :].repeat(n, 0)
    v = (2 * (np.arange(n) + 0.5) / n - 1)[:, None].repeat(n, 1)
    o = np.ones_like(u)
    d = [np.stack([o, -v, -u], -1), np.stack([-o, -v, u], -1), np.stack([u, o, v], -1),
         np.stack([u, -o, -v], -1), np.stack([u, -v, o], -1), np.stack([-u, -v, -o], -1)]
    return [x / np.linalg.norm(x, axis=-1, keepdims=True) for x in d]
def solid(n):
    u = (2 * (np.arange(n) + 0.5) / n - 1)[None, :].repeat(n, 0); v = (2 * (np.arange(n) + 0.5) / n - 1)[:, None].repeat(n, 1)
    return (1 + u * u + v * v) ** -1.5
rows, js = [], {}
for p in sorted(glob.glob(os.path.join(RAW, '*.dds'))):
    name = os.path.basename(p)[:-4]; b = open(p, 'rb').read()
    h, w, mips = struct.unpack_from('<III', b, 12)[0], struct.unpack_from('<I', b, 16)[0], struct.unpack_from('<I', b, 28)[0]
    dxgi, dim, misc, arr = struct.unpack_from('<IIII', b, 128)
    assert dxgi == 95 and arr == 6 and w == h
    data = b[148:]; per = sum(max(1, (w >> m + 3) // 4) ** 2 * 16 if False else (max(1, ((w >> m) + 3) // 4)) ** 2 * 16 for m in range(mips))
    assert len(data) == per * 6, (len(data), per)
    faces = []
    for f in range(6):
        fd = data[f * per:(f + 1) * per]
        faces.append(bc6h.decode_bc6h_uf16(fd[:(w // 4) ** 2 * 16], w, h))
    F = np.stack(faces)  # 6,h,w,3
    D = np.stack(face_dirs(w)); S = solid(w)[None, :, :, None]
    # oracle: Pillow's own BC6H decoder (8-bit, first face) against floor(x*255)
    im = np.array(Image.open(p)).astype(int); chk = int(np.abs(np.floor(np.clip(F[0], 0, 1) * 255 + 1e-4).astype(int) - im).max())
    ent = {'name': name, 'dxgi_format': 'BC6H_UF16 (95)', 'size': f'{w}x{h}', 'mips': mips, 'faces': 6, 'bytes': len(b), 'pillow_face0_max_8bit_diff': chk}
    for f in range(6):
        m = F[f].reshape(-1, 3).mean(0); ent['face' + FACES[f]] = [float(x) for x in m]
    lo, up = D[..., 1] < 0, D[..., 1] > 0
    wt = np.broadcast_to(S, F.shape[:-1] + (1,))[..., 0]
    for nm, msk in (('lower_y<0', lo), ('upper_y>0', up)):
        ent['mean_' + nm] = [float(x) for x in F[msk].mean(0)]
        ent['solidangle_mean_' + nm] = [float(x) for x in (F[msk] * wt[msk][:, None]).sum(0) / wt[msk].sum()]
    ent['mean_all'] = [float(x) for x in F.reshape(-1, 3).mean(0)]
    ent['solidangle_mean_all'] = [float(x) for x in (F * wt[..., None]).reshape(-1, 3).sum(0) / wt.sum()]
    lum = F @ np.array([0.2126, 0.7152, 0.0722]); i = np.unravel_index(np.argmax(lum), lum.shape)
    ent['brightest_face'] = FACES[i[0]]; ent['brightest_xy'] = [int(i[2]), int(i[1])]
    ent['brightest_rgb'] = [float(x) for x in F[i]]; ent['brightest_dir'] = [float(x) for x in D[i]]
    ent['max_rgb_per_channel'] = [float(x) for x in F.reshape(-1, 3).max(0)]
    js[name] = ent
    rows.append(ent)
    # previews: x/(1+x) of the raw values (dark), and the same after scaling so the cube max is 1 (shown as 'normmax')
    for tag, sc in (('tm', 1.0), ('tm_x%g' % 0, None)):
        pass
    for tag, sc in (('tonemap', 1.0), ('tonemap_normmax', 1.0 / max(float(F.max()), 1e-9))):
        strip = np.concatenate(list(F * sc), axis=1); t = strip / (1 + strip)
        Image.fromarray((np.clip(t, 0, 1) * 255 + .5).astype(np.uint8)).save(os.path.join(OUT, f'{name}_{tag}.png'))
    np.save(os.path.join(OUT, f'{name}_mip0.npy'), F.astype(np.float32)) if '--npy' in sys.argv else None
hdr = ['name', 'format', 'size', 'mips'] + ['face' + f + '_' + c for f in FACES for c in 'RGB']
for k in ('mean_lower_y<0', 'mean_upper_y>0', 'solidangle_mean_lower_y<0', 'solidangle_mean_upper_y>0', 'mean_all', 'solidangle_mean_all', 'brightest_rgb', 'brightest_dir', 'max_rgb_per_channel'):
    hdr += [k + '_' + c for c in ('RGB' if 'dir' not in k else 'XYZ')]
hdr += ['brightest_face', 'brightest_xy', 'pillow_face0_max_8bit_diff']
L = ['\t'.join(hdr)]
for e in rows:
    c = [e['name'], e['dxgi_format'], e['size'], str(e['mips'])]
    for f in FACES: c += ['%.7g' % x for x in e['face' + f]]
    for k in ('mean_lower_y<0', 'mean_upper_y>0', 'solidangle_mean_lower_y<0', 'solidangle_mean_upper_y>0', 'mean_all', 'solidangle_mean_all', 'brightest_rgb', 'brightest_dir', 'max_rgb_per_channel'):
        key = k if k in e else k
        c += ['%.7g' % x for x in e[key.replace('mean_lower', 'mean_lower') if key in e else key]]
    c += [e['brightest_face'], '%d,%d' % tuple(e['brightest_xy']), str(e['pillow_face0_max_8bit_diff'])]
    L.append('\t'.join(c))
open(os.path.join(OUT, 'gilm_cubes.tsv'), 'w', newline='').write('\r\n'.join(L) + '\r\n')
json.dump(js, open(os.path.join(OUT, 'gilm_cubes.json'), 'w'), indent=1)
print(len(rows), 'cubes')
