"""I-0144 12.1 suite 9 (Compile-I144Dxil.ps1's folders): compares two folders of DXIL programmes: byte-identical, else the multiset of their computing instructions (dxc -dumpbin, SSA names
and labels normalised, comments, phi, branch and label lines left out). Equal multisets with different bytes: the same operations, placed
in other blocks. Prints one line per programme."""
import collections, hashlib, os, re, subprocess, sys

DXC = r'C:/Program Files (x86)/Windows Kits/10/bin/10.0.28000.0/x64/dxc.exe'

def ops(path):
    text = subprocess.run([DXC, '-dumpbin', path], capture_output=True, text=True, check=True).stdout
    body = text.split('define void', 1)[1] if 'define void' in text else text
    out = collections.Counter()
    for line in body.splitlines():
        line = line.split(';', 1)[0].strip()
        if not line or line.startswith(('br ', 'ret', '}')) or ' = phi ' in line or line.startswith('switch'):
            continue
        out[re.sub(r'%[0-9]+', '%N', line)] += 1
    return out

def main(a, b):
    worst = 0
    for name in sorted(os.listdir(a)):
        pa, pb = os.path.join(a, name), os.path.join(b, name)
        if not os.path.exists(pb):
            print(f'{name}: MISSING'); worst = 2; continue
        if hashlib.sha256(open(pa, 'rb').read()).digest() == hashlib.sha256(open(pb, 'rb').read()).digest():
            print(f'{name}: IDENTICAL'); continue
        oa, ob = ops(pa), ops(pb)
        if oa == ob:
            print(f'{name}: SAME-OPS ({sum(oa.values())} instructions, blocks placed otherwise)')
        else:
            worst = 2
            print(f'{name}: DIFFERENT ({sum((oa - ob).values())} only before, {sum((ob - oa).values())} only after)')
            for k, v in list((oa - ob).items())[:8]: print(f'   - {v} x {k}')
            for k, v in list((ob - oa).items())[:8]: print(f'   + {v} x {k}')
    return worst

if __name__ == '__main__':
    sys.exit(main(sys.argv[1], sys.argv[2]))
