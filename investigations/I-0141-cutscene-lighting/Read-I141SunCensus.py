# I-0141 tranche 31: reads the native sun censuses (native-sun-census-<epoch>.bin, written by the module's NativeSunCensusFollow from
# rt_view.hlsl's `census`) and says, per census and per population (the pixel samples, their bounces' hits), how the lightmapped
# surfaces' baked sun mask (t26.a) stands against a sun ray: the traced sun (direction 0), the view's ShadowParam record Angle
# (direction 1), and a grid of 144 directions (6 rings at 7.5 + 15 r degrees of elevation, 24 azimuths of 15 degrees, y up), the
# direction the bake agrees with best being the one whose mean |t26.a - visibility| is the lowest.
#
# Usage: python Read-I141SunCensus.py <run folder or .bin files...> [--json out.json]
# The run folder is searched for native-sun-census-*.bin; the trace's native_sun_census rows (any *.jsonl or trace file holding them)
# give the instances' model names and the scene clock.
import json, math, os, struct, sys, glob

RINGS, AZIMUTHS = 6, 24
DIRS = 2 + RINGS * AZIMUTHS
INSTANCES = 8192
POP_WORDS = 1024 + 2 * INSTANCES
MAGIC = (0x53335344, 0x31434E55)  # "DS3SUNC1"


def grid_direction(k):
    g = k - 2
    e = math.radians(7.5 + 15.0 * (g // AZIMUTHS))
    a = math.radians(15.0 * (g % AZIMUTHS))
    return (math.cos(e) * math.cos(a), math.sin(e), math.cos(e) * math.sin(a))


def az_el(v):
    x, y, z = v
    n = math.sqrt(x * x + y * y + z * z)
    if n < 1e-9:
        return None
    x, y, z = x / n, y / n, z / n
    return (math.degrees(math.atan2(z, x)) % 360.0, math.degrees(math.asin(max(-1.0, min(1.0, y)))))


def angle_between(u, v):
    nu = math.sqrt(sum(c * c for c in u))
    nv = math.sqrt(sum(c * c for c in v))
    if nu < 1e-9 or nv < 1e-9:
        return None
    d = sum(a * b for a, b in zip(u, v)) / (nu * nv)
    return math.degrees(math.acos(max(-1.0, min(1.0, d))))


def read_bin(path):
    data = open(path, 'rb').read()
    head = struct.unpack_from('<12I', data, 0)
    if head[0:2] != MAGIC or head[2] not in (1, 2, 3):
        raise ValueError(f'{path}: not a version 1, 2 or 3 census')
    # Version 2: a 13th word, the occluders' mask (2 the sun casters; share bit 16384: 7, the view's, sun's and local lights' surfaces).
    # Version 3 (16384 only differs): words 1024 + i count the shadows cast on samples lit in the bake by occluder, 13 to 15 their
    # sums; version 2's 16384 census counted there its own suspects by receiver.
    at = 48 if head[2] == 1 else 52
    occluders = 2 if head[2] == 1 else struct.unpack_from('<I', data, 48)[0]
    if head[9] != DIRS or head[10] != INSTANCES or head[11] != POP_WORDS:
        raise ValueError(f'{path}: layout {head[9:12]} is not this reader\'s')
    sun = struct.unpack_from('<4f', data, at)
    alt = struct.unpack_from('<4f', data, at + 16)
    count = 2 * POP_WORDS
    if len(data) != at + 32 + 4 * count:
        raise ValueError(f'{path}: {len(data)} bytes, {at + 32 + 4 * count} expected')
    words = struct.unpack_from(f'<{count}I', data, at + 32)
    return {'version': head[2], 'occluders': occluders, 'epoch': head[3], 'serial': head[4] | (head[5] << 32), 'stride': head[6], 'width': head[7], 'height': head[8],
            'sun': sun, 'alt': alt, 'words': words}


def direction_row(w, k):
    at = 64 + 6 * k
    facing, opened, error, a_open, a_shut, open_low = w[at:at + 6]
    shut = facing - opened
    return {'facing': facing, 'open': opened, 'shut': shut,
            'error': error / 255.0 / facing if facing else None,
            'open_mean_a': a_open / 255.0 / opened if opened else None,
            'shut_mean_a': a_shut / 255.0 / shut if shut else None,
            'open_under_half': open_low,
            'open_under_half_share': open_low / opened if opened else None}


def population(census, p, names):
    w = census['words'][p * POP_WORDS:(p + 1) * POP_WORDS]
    forms = list(w[0:7 if p == 0 else 6])
    histogram = {state: list(w[16 + 16 * i:32 + 16 * i]) for i, state in enumerate(('open', 'shut', 'not_facing'))}
    lightmapped = sum(sum(h) for h in histogram.values())
    rows = [direction_row(w, k) for k in range(DIRS)]
    # The grid's best agreement among the directions that most samples face (at least half the lightmapped samples: a direction
    # few surfaces face agrees trivially).
    floor = lightmapped * 0.5
    grid = [(rows[k]['error'], k) for k in range(2, DIRS) if rows[k]['error'] is not None and rows[k]['facing'] >= floor]
    grid.sort()
    best = []
    for error, k in grid[:5]:
        d = grid_direction(k)
        best.append({'k': k, 'azimuth': round(15.0 * ((k - 2) % AZIMUTHS), 1), 'elevation': 7.5 + 15.0 * ((k - 2) // AZIMUTHS),
                     'error': error, 'facing': rows[k]['facing'], 'open': rows[k]['open'],
                     'open_under_half_share': rows[k]['open_under_half_share'],
                     'to_sun_degrees': angle_between(d, census['sun'][:3]),
                     'to_angle_degrees': angle_between(d, census['alt'][:3]) if census['alt'][3] else None})
    all_mode = census['occluders'] != 2
    lit_mode = all_mode and census['version'] >= 3
    suspects = sorted(((w[1024 + i], 0 if all_mode else w[1024 + INSTANCES + i], i) for i in range(INSTANCES) if not lit_mode and w[1024 + i]), reverse=True)[:12]
    lit = sorted(((w[1024 + i], i) for i in range(INSTANCES) if lit_mode and w[1024 + i]), reverse=True)[:12]
    occluders = sorted(((w[1024 + INSTANCES + i], i) for i in range(INSTANCES) if all_mode and w[1024 + INSTANCES + i]), reverse=True)[:12]
    out = {'forms': forms, 'lightmapped': lightmapped, 'sun': rows[0], 'angle': rows[1] if census['alt'][3] else None,
           'best_grid': best, 'histogram': histogram, 'past_ids': w[11],
           'suspect_instances': [{'id': i, 'model': names.get(i, '?'), 'suspect': s, 'open': o} for s, o, i in suspects]}
    if all_mode:  # the baked shadows (traced sun occluded, t26.a under 1/2) by their nearest occluder; word 12 past the ids
        out['occluders'] = [{'id': i, 'model': names.get(i, '?'), 'shadowed': n} for n, i in occluders]
        out['occluder_past_ids'] = w[12]
    if lit_mode:  # the shadows they cast on surfaces lit in the bake (t26.a from 0.9), by nearest occluder; 13 self, 14 past the ids, 15 all
        out['lit_shadowed'] = {'all': w[15], 'self': w[13], 'past_ids': w[14],
                               'by_occluder': [{'id': i, 'model': names.get(i, '?'), 'lit_shadowed': n} for n, i in lit]}
    if p == 0:
        out['gb1'] = {'match': w[7], 'compared': w[8], 'mean_error': w[9] / 255.0 / w[8] if w[8] else None}
    else:
        out['below'] = w[10]
    return out


def names_from_rows(folder, epoch):
    names, clock = {}, None
    for path in glob.glob(os.path.join(folder, '**', '*'), recursive=True):
        if not os.path.isfile(path) or os.path.getsize(path) > 2_000_000_000 or path.endswith(('.bin', '.rgba', '.png')):
            continue
        try:
            with open(path, encoding='utf-8', errors='replace') as f:
                for line in f:
                    if '"native_sun_census"' not in line:
                        continue
                    try:
                        row = json.loads(line)
                    except ValueError:
                        continue
                    if row.get('epoch') != epoch or not row.get('taken'):
                        continue
                    for pop in ('pixels', 'hits'):
                        for t in row.get(pop, {}).get('top', []) + row.get(pop, {}).get('occluders_top', []):  # 16384, version 3: top names the over-occluders
                            names[t['id']] = t['model']
                    clock = {k: v for k, v in row.items() if k.startswith(('scene_', 'cutscene'))}
        except OSError:
            continue
    return names, clock


def main(argv):
    out_json = None
    if '--json' in argv:
        i = argv.index('--json')
        out_json = argv[i + 1]
        argv = argv[:i] + argv[i + 2:]
    files = []
    for a in argv:
        files += sorted(glob.glob(os.path.join(a, '**', 'native-sun-census-*.bin'), recursive=True)) if os.path.isdir(a) else [a]
    report = []
    for path in files:
        census = read_bin(path)
        names, clock = names_from_rows(os.path.dirname(path), census['epoch'])
        entry = {'file': path, 'epoch': census['epoch'], 'occluders': census['occluders'], 'serial': census['serial'], 'stride': census['stride'],
                 'extent': [census['width'], census['height']], 'clock': clock,
                 'sun': {'vector': census['sun'][:3], 'az_el': az_el(census['sun'][:3])},
                 'angle': {'vector': census['alt'][:3], 'az_el': az_el(census['alt'][:3]), 'read': bool(census['alt'][3]),
                           'to_sun_degrees': angle_between(census['sun'][:3], census['alt'][:3])},
                 'pixels': population(census, 0, names), 'hits': population(census, 1, names)}
        report.append(entry)
        print(f"== {os.path.basename(path)}  epoch {entry['epoch']}  serial {entry['serial']}  occluders {entry['occluders']}  clock {clock}")
        print(f"   traced sun az/el {entry['sun']['az_el']}  Angle az/el {entry['angle']['az_el']} (read {entry['angle']['read']}, "
              f"{entry['angle']['to_sun_degrees']} deg from the sun)")
        for pop in ('pixels', 'hits'):
            p = entry[pop]
            s = p['sun']
            print(f"   {pop}: forms {p['forms']} lightmapped {p['lightmapped']}"
                  + (f"  GB1.z match {p['gb1']['match']}/{p['gb1']['compared']}" if pop == 'pixels' else f"  below {p['below']}"))
            for label, r in (('sun', s), ('Angle', p['angle'])):
                if r:
                    print(f"     {label}: facing {r['facing']} open {r['open']} shut {r['shut']} open mean a {r['open_mean_a']} "
                          f"shut mean a {r['shut_mean_a']} open & a<1/2 {r['open_under_half']} ({r['open_under_half_share']}) error {r['error']}")
            for b in p['best_grid']:
                print(f"     grid az {b['azimuth']} el {b['elevation']}: error {b['error']:.4f} facing {b['facing']} open {b['open']} "
                      f"open&a<1/2 {b['open_under_half_share']} ({b['to_sun_degrees']} deg from the sun, {b['to_angle_degrees']} from the Angle)")
            for t in p['suspect_instances'][:6]:
                print(f"     suspect {t['model']} (id {t['id']}): {t['suspect']}" + ('' if entry['occluders'] != 2 else f" of {t['open']} open"))
            for t in p.get('occluders', [])[:8]:
                print(f"     occluder {t['model']} (id {t['id']}): {t['shadowed']} baked shadows")
            if 'lit_shadowed' in p:
                l = p['lit_shadowed']
                print(f"     lit in the bake and shadowed: {l['all']} (own instance {l['self']}, past ids {l['past_ids']})")
                for t in l['by_occluder'][:8]:
                    print(f"     over-occluder {t['model']} (id {t['id']}): {t['lit_shadowed']}")
    if out_json:
        with open(out_json, 'w', encoding='utf-8') as f:
            json.dump(report, f, indent=1)
    return 0 if files else 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
