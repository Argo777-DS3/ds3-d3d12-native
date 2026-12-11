"""I-0145: the player's spells joined to the FLVER models their effects draw, read-only.

Spell (Magic row) -> FXR ids: CastSfx1-3; refId1-4 by refCategory (1 Bullet, 2 SpEffect); a Bullet gives sfxIdBullet, sfxIdHit,
sfxIdFlick and leads on to hitBulletId, bulletEmitter_bulletId, spEffectIdForShooter, spEffectId0-4; a SpEffect gives its
vfxId..vfxId7 (SpEffectVfxParam: midstSfxId, initSfxId, finishSfxId) and leads on to replace/cycle/atkOccurrence SpEffects.
FXR -> the FXRs it draws inside it (action 132 in a Proxy node, fxr-refs.tsv), closed transitively.
FXR -> models and lights: Get-FxrModels.ps1's fxr-models.tsv (action 605) and fxr-lights.tsv (action 609).
Model -> materials: I-0113's gx-census.tsv rows of the ffxbnd resource binders (s<model:05d>.flver).
Not walked: BehaviorParam_PC, refCategory 0 references, Magic.sfxVariationId, the cast animations' effect events.
Usage: python -I Join-SpellModels.py <folder with params/ and scan/> <gx-census.tsv> <out folder> [<effects folder>]
  -> spell-models.tsv (one row per spell, FXR reached, drawing FXR, model), model-emitters.tsv (one row per model and drawing
     FXR; whether that FXR has a 609, and whether the closure of an effect reaching it does), spell-fxrs.tsv (per spell: the FXRs reached, those found in no bank, those whose closure holds a 609).
"""
import csv
import os
import sys
from collections import defaultdict

if len(sys.argv) not in (4, 5):
    sys.exit('usage: Join-SpellModels.py <folder with params/ and scan/> <gx-census.tsv> <out folder> [<effects folder>]')
ev, census_path, out = sys.argv[1], sys.argv[2], sys.argv[3]
effects_dir = sys.argv[4] if len(sys.argv) == 5 else r'C:\Users\User\.codex\I0033-assets\effects'  # Get-FxrModels' -EffectsDir
os.makedirs(out, exist_ok=True)


def table(name):
    with open(os.path.join(ev, 'params', name + '.tsv'), encoding='utf-8-sig', newline='') as f:
        r = csv.reader(f, delimiter='\t')
        h = next(r)
        return {int(row[0]): dict(zip(h, row)) for row in r}


magic, bullet, speff, vfx = table('Magic'), table('Bullet'), table('SpEffectParam'), table('SpEffectVfxParam')


def ids(row, fields):
    out_ = []
    for k in fields:
        try:
            v = int(row.get(k, '-1'))
        except ValueError:
            continue
        if v > 0:
            out_.append(v)
    return out_


def walk_spell(m):
    """Returns {fxr id: set of paths} reached from one Magic row through its params (not yet the proxies)."""
    found = defaultdict(set)
    for v in ids(m, ['CastSfx1', 'CastSfx2', 'CastSfx3']):
        found[v].add('cast')
    todo = []
    for k in range(1, 5):
        cat, ref = m.get('refCategory%d' % k, '0'), ids(m, ['refId%d' % k])
        if ref and cat == '1':
            todo.append(('B', ref[0], 'bullet %d' % ref[0]))
        elif ref and cat == '2':
            todo.append(('S', ref[0], 'speffect %d' % ref[0]))
    seen = set()
    while todo:
        kind, i, path = todo.pop()
        if (kind, i) in seen:
            continue
        seen.add((kind, i))
        if len(seen) > 500:
            raise RuntimeError('param walk over 500 rows from Magic %s' % m['id'])
        if kind == 'B' and i in bullet:
            b = bullet[i]
            for f, v in (('sfxIdBullet', 'flight'), ('sfxIdHit', 'hit'), ('sfxIdFlick', 'flick')):
                for x in ids(b, [f]):
                    found[x].add('%s %s' % (path, v))
            for x in ids(b, ['hitBulletId', 'bulletEmitter_bulletId']):
                todo.append(('B', x, 'bullet %d' % x))
            for x in ids(b, ['spEffectIdForShooter'] + ['spEffectId%d' % n for n in range(5)]):
                todo.append(('S', x, 'speffect %d' % x))
        elif kind == 'S' and i in speff:
            s = speff[i]
            for x in ids(s, ['vfxId'] + ['vfxId%d' % n for n in range(1, 8)]):
                if x in vfx:
                    for f, v in (('midstSfxId', 'midst'), ('initSfxId', 'init'), ('finishSfxId', 'finish')):
                        for y in ids(vfx[x], [f]):
                            found[y].add('%s vfx %d %s' % (path, x, v))
            for x in ids(s, ['replaceSpEffectId', 'cycleOccurrenceSpEffectId', 'atkOccurrenceSpEffectId']):
                todo.append(('S', x, 'speffect %d' % x))
    return found


def base_of(i):
    """The player row a Magic row belongs to: the rows 4000000 above the player's (5xxxxxx to 7xxxxxx, unnamed, their use not
    read) and the unnamed sub-rows (3730100, row 3730000's magicId0..3) take the name of the nearest named row below them."""
    return i - 4000000 if i >= 4000000 else i


def spell_name(i):
    b = base_of(i)
    for c in (b, b - b % 1000, b - b % 10000, b - b % 100000):
        if c in magic and magic[c]['name']:
            return magic[c]['name']
    return '[row %d]' % i


def name_of(i):
    n = spell_name(i)
    return n if magic.get(i, {}).get('name') == n else '%s [row %d]' % (n, i)


def school(i):
    return {1: 'sorcery', 2: 'pyromancy', 3: 'miracle'}.get(base_of(i) // 1000000, 'other')


BANK_ORDER = ['commoneffects', 'dlc1', 'dlc2']
EMISSIVE = ('_e.', '_em', '_glow', '_add')


def read(name):
    with open(os.path.join(ev, 'scan', name), encoding='utf-8-sig', newline='') as f:
        return list(csv.DictReader(f, delimiter='\t'))


# Player spell effects live in commoneffects, dlc1 and dlc2 (no reached id is in two of them); an id found only in a map bank
# is taken from there.
def bank_rank(b):
    return (BANK_ORDER.index(b) if b in BANK_ORDER else len(BANK_ORDER), b)


models, lights, refs = defaultdict(list), {}, defaultdict(list)
for r in read('fxr-models.tsv'):
    models[(r['bank'], int(r['fxr']))].append(r)
for r in read('fxr-lights.tsv'):
    lights[(r['bank'], int(r['fxr']))] = r
for r in read('fxr-refs.tsv'):
    refs[(r['bank'], int(r['fxr']))].append(int(r['ref']))
present = defaultdict(set)  # fxr id -> the banks whose extracted folder holds it
for bd in os.listdir(effects_dir):
    bank = bd.replace('frpg_sfxbnd_', '').replace('_effect', '')
    for fn in os.listdir(os.path.join(effects_dir, bd)):
        if fn.endswith('.fxr'):
            present[int(fn[1:-4])].add(bank)


def bank_for(fx, prefer=None):
    bs = present.get(fx, set())
    if prefer in bs:
        return prefer
    return sorted(bs, key=bank_rank)[0] if bs else None


def closure(fx):
    """[(bank, fxr, via)] for fx and every FXR its proxies draw, transitively; via is the proxy chain."""
    b0 = bank_for(fx)
    if b0 is None:
        return []
    out_, todo, seen = [], [(b0, fx, '')], set()
    while todo:
        b, i, via = todo.pop()
        if (b, i) in seen:
            continue
        seen.add((b, i))
        out_.append((b, i, via))
        for r in refs.get((b, i), []):
            rb = bank_for(r, b)
            if rb is not None:
                todo.append((rb, r, (via + ' ' if via else '') + 'proxy %d' % r))
    return out_


mtds = defaultdict(set)  # (bank, model) -> MTD names
with open(census_path, encoding='utf-8', newline='') as f:
    for line in f:
        p = line.rstrip('\r\n').split('`t')
        if len(p) < 5 or '_resource.ffxbnd' not in p[1] or not p[2].lower().startswith('s'):
            continue
        bank = p[1].split('frpg_sfxbnd_')[1].split('_resource')[0]
        try:
            mid = int(p[2][1:].split('.')[0])
        except ValueError:
            continue
        mtds[(bank, mid)].add(p[4])


def model_mtds(bank, mid):
    for b in [bank] + BANK_ORDER:
        if (b, mid) in mtds:
            return b, sorted(mtds[(b, mid)])
    return '', []


def marks_of(ms, blend):
    m = []
    if any(e in x for x in ms for e in EMISSIVE):
        m.append('emissive-mtd')
    if blend == '4':
        m.append('additive')
    elif blend in ('0', '7'):
        m.append('additive?')  # « seemingly identical to Add? » in the schema, not confirmed
    return m


rows, summary = [], []
per_model = defaultdict(lambda: {'spells': set(), 'mtds': '', 'blends': set(), 'lit': False, 'closure_lit': False})
for mid_, m in sorted(magic.items()):
    reached = walk_spell(m)
    missing = sorted(fx for fx in reached if fx not in present)
    lit = sorted(fx for fx in reached if any((b, i) in lights for b, i, _ in closure(fx)))
    summary.append([mid_, name_of(mid_), school(mid_), len(reached), ','.join(map(str, sorted(reached))),
                    ','.join(map(str, missing)), ','.join(map(str, lit))])
    for fx, paths in sorted(reached.items()):
        cl = closure(fx)
        lit_any = any((b, i) in lights for b, i, _ in cl)
        for b, i, via in cl:
            for d in models.get((b, i), []):
                mid = int(d['model'])
                mb, ms = model_mtds(b, mid)
                own = (b, i) in lights
                mk = marks_of(ms, d['blend']) + (['fxr-light'] if own else []) + (['closure-light'] if lit_any and not own else [])
                rows.append([mid_, name_of(mid_), school(mid_), fx, ';'.join(sorted(paths)), via, b, i, mid, d['blend'], d['bloom'],
                             d['rgbMultiplier'], mb, ','.join(ms), ','.join(mk), lights[(b, i)]['lights'] if own else '0'])
                k = per_model[(mb or b, mid, b, i)]
                k['spells'].add(spell_name(mid_)); k['mtds'] = ','.join(ms); k['blends'].add(d['blend']); k['lit'] = own
                k['closure_lit'] = k['closure_lit'] or lit_any

with open(os.path.join(out, 'spell-models.tsv'), 'w', encoding='utf-8', newline='') as f:
    w = csv.writer(f, delimiter='\t', lineterminator='\n')
    w.writerow(['magic', 'spell', 'school', 'fxr', 'reached_by', 'via', 'draw_bank', 'draw_fxr', 'model', 'blend', 'bloom',
                'rgbMultiplier', 'model_bank', 'mtds', 'marks', 'draw_fxr_lights'])
    w.writerows(rows)
with open(os.path.join(out, 'model-emitters.tsv'), 'w', encoding='utf-8', newline='') as f:
    w = csv.writer(f, delimiter='\t', lineterminator='\n')
    w.writerow(['model_bank', 'model', 'draw_bank', 'draw_fxr', 'mtds', 'blends', 'draw_fxr_has_609', 'reached_closure_has_609', 'spells'])
    for (mb, mid, b, i), k in sorted(per_model.items()):
        w.writerow([mb, 's%05d' % mid, b, i, k['mtds'], ','.join(sorted(k['blends'])), 'yes' if k['lit'] else 'no',
                    'yes' if k['closure_lit'] else 'no', '; '.join(sorted(k['spells']))])
with open(os.path.join(out, 'spell-fxrs.tsv'), 'w', encoding='utf-8', newline='') as f:
    w = csv.writer(f, delimiter='\t', lineterminator='\n')
    w.writerow(['magic', 'spell', 'school', 'fxrs', 'fxr_ids', 'fxr_ids_in_no_bank', 'fxrs_with_light_in_closure'])
    w.writerows(summary)
player = [i for i in magic if i < 4000000]
spells_with = {spell_name(r[0]) for r in rows if r[0] < 4000000}
print('magic=%d player_rows=%d player_spells=%d spells_with_models=%d rows=%d models=%d model_fxr_pairs=%d missing_ids=%d' % (
    len(magic), len(player), len({spell_name(i) for i in player}), len(spells_with), len(rows),
    len({(k[0], k[1]) for k in per_model}), len(per_model), len({x for s in summary for x in s[5].split(',') if x})))
