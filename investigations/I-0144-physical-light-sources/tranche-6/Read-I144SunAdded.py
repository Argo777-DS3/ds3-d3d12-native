# I-0144 tranche 6's rest (32000010's hold 9, the caster's identity): the models D-0316's rule adds to the traced sun's casters
# (native_sun_added_model rows, rt-sun-added-names.flag: one a model and cut, the cut -1 outside the cutscene's clock), with whether
# the row falls before or after the cutscene was handed (witness_cutscene "handed" true). For each: the model, its kind (0 a map item, 1 a character's part,
# 2 a draw entity), classes, category, the region box's centre and sides (metres), its distance from the camera of that row, and the
# skipped rows (native_sun_added_skipped) when the skip arm ran. Usage: python -I Read-I144SunAdded.py <startup.jsonl> [<out.tsv>]
import json, math, sys

def main(path, out=None):
    rows, handed_at, skipped = [], None, []
    with open(path, encoding='utf-8', errors='replace') as f:
        for n, line in enumerate(f):
            if '"event":"witness_cutscene"' in line and handed_at is None:
                try:
                    r = json.loads(line)
                except ValueError:
                    continue
                if r.get('handed'):
                    handed_at = n
            elif '"event":"native_sun_added_model"' in line:
                rows.append((n, json.loads(line)))
            elif '"event":"native_sun_added_skipped"' in line:
                skipped.append(json.loads(line))
    lines = ['phase\tcut\tline\tmodel\tkind\tclasses\tcategory\tsuppressed\tcentre_x\tcentre_y\tcentre_z\tside_x\tside_y\tside_z\tdistance\teye']
    for n, r in rows:
        b, e = r['box'], r['eye']
        c = [(b[k] + b[k + 3]) / 2 for k in range(3)]
        s = [b[k + 3] - b[k] for k in range(3)]
        # box_ok false: a corner not read, not finite or past 1e7 m, or the camera replaced by zeros (the native row's one flag
        # for both, its second step review's M1): no centre, side or distance is read from such a row.
        if not r.get('box_ok', True) or not any(b):
            c, s = [float('nan')] * 3, [float('nan')] * 3
        d = math.dist(c, e) if r.get('box_ok', True) and any(b) else float('nan')
        phase = 'cut' if handed_at is not None and n > handed_at else 'before'
        lines.append('\t'.join([phase, str(r.get('cut', '')), str(n), r['model'], str(r['kind']), r['classes'], r['category'], str(r['suppressed']).lower()] +
                               [f'{v:.1f}' for v in c + s] + [f'{d:.1f}', ' '.join(f'{v:.1f}' for v in e)]))
    for r in skipped:
        lines.append(f"skipped\t\t\t{r['model']}\t{r['kind']}\t\t{r['category']}")
    text = '\n'.join(lines) + '\n'
    if out:
        open(out, 'w', encoding='utf-8', newline='\n').write(text)
    sys.stdout.write(f'handed at line {handed_at}; {len(rows)} models, {sum(1 for n, _ in rows if handed_at is not None and n > handed_at)} after it; {len(skipped)} skipped\n')
    sys.stdout.write(text)

if __name__ == '__main__':
    main(*sys.argv[1:3])
