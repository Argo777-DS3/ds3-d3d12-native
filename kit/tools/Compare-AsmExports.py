"""Compare the instruction streams of two folders of `.asm.txt` exports (the kit's output, an earlier run, or the
maintainers' own `decompiled/`), the formats' columns aside: each row reduced to its address, mnemonic and operands (a
leading bytes column before or after the address dropped, a repeated mnemonic column dropped, spaces collapsed).
Prints, for the files present in both: identical; differing only by the function's bounds (one's rows a subset of the
other's); differing otherwise (with the rows each holds that the other does not). Reads only; writes nothing.
Usage: python -I Compare-AsmExports.py <folder A> <folder B> [--list N]"""
import os
import re
import sys

ADDR = re.compile(r'^(?:0x)?14[0-9a-fA-F]{7}:?$')
HEX = re.compile(r'^[0-9A-Fa-f]+$')


def rows(path):
    toks = []
    with open(path, encoding='utf-8', errors='replace') as f:
        for line in f:
            if line.startswith('#') or not line.strip():
                continue
            tok = line.split()
            if len(tok) > 1 and HEX.fullmatch(tok[0]) and ADDR.fullmatch(tok[1]):   # bytes, then address
                tok = tok[1:]
            toks.append(tok)
    # address, then bytes: a file whose second column is, row after row, as many bytes as the gap to the next address
    def gap_bytes(i):
        t, u = toks[i], toks[i + 1]
        return (len(t) > 2 and ADDR.fullmatch(t[0]) and ADDR.fullmatch(u[0]) and HEX.fullmatch(t[1]) and len(t[1]) % 2 == 0
                and len(t[1]) // 2 == int(u[0].rstrip(':'), 16) - int(t[0].rstrip(':'), 16))
    if len(toks) > 2 and gap_bytes(0) and gap_bytes(1):
        toks = [[t[0]] + t[2:] if len(t) > 2 and HEX.fullmatch(t[1]) else t for t in toks]
    out = []
    for tok in toks:
        if len(tok) > 2 and tok[1] == tok[2]:                                    # a repeated mnemonic column
            tok = [tok[0]] + tok[2:]
        out.append(' '.join(tok))
    return out


def main(argv):
    if len(argv) < 3:
        print(__doc__)
        return 2
    a, b = argv[1], argv[2]
    show = int(argv[argv.index('--list') + 1]) if '--list' in argv else 0
    names = sorted(set(n for n in os.listdir(a) if n.endswith('.asm.txt')) & set(n for n in os.listdir(b) if n.endswith('.asm.txt')))
    same = bounds = 0
    other = []
    for n in names:
        x, y = rows(os.path.join(a, n)), rows(os.path.join(b, n))
        if x == y:
            same += 1
            continue
        sx, sy = set(x), set(y)
        if sx <= sy or sy <= sx:
            bounds += 1
        else:
            other.append((n, len(sx - sy), len(sy - sx)))
    print(f'{len(names)} in both: {same} identical, {bounds} by the bounds only, {len(other)} otherwise')
    for n, ma, mb in other[:show]:
        print(f'  {n}: {ma} rows only in A, {mb} only in B')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv))
