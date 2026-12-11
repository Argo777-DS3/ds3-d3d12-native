# I-0141 tranche 30: reads a stencil plane the module wrote (reference-stencil-<epoch>.pgm, 04b's reference_stencil: the original's
# depth-stencil at its first composite draw, 10CC20) and writes a coloured picture of it as a PPM: class 0x10 (bit 0x10 set: GB1.z on the
# ambient, the sun unmasked) red; the rest by value, 0 black, 8 dark grey, 9 light grey, 12 and 13 green, any other value blue. The
# values' meanings are the repository's records, not read here (STUDY-R7-GI §4c and DECALS-NATIVE: the G-buffer's reference built from
# 1 the decal receiver, |8 its pass type 6, |4 the SSS skin, |2; 0 no G-buffer draw, INFERRED the sky). Prints the values' counts, the
# class-0x10 count and its bounding box. Pure Python (no numpy, no PIL on this PC); ffmpeg turns the PPM into a PNG or blends it over a
# shot. A truncated file is refused (the step review's L7).
# Usage: python -I Read-I141Stencil.py <plane.pgm> [<out.ppm>]
import sys


def read_pgm(path):
    data = open(path, 'rb').read()
    fields, pos = [], 0
    while len(fields) < 4:
        while data[pos:pos + 1].isspace():
            pos += 1
        if pos >= len(data):
            raise SystemExit(f'{path}: truncated header')
        if data[pos:pos + 1] == b'#':
            while data[pos:pos + 1] not in (b'\n', b''):
                pos += 1
            continue
        start = pos
        while pos < len(data) and not data[pos:pos + 1].isspace():
            pos += 1
        fields.append(data[start:pos])
    if pos >= len(data):
        raise SystemExit(f'{path}: truncated header')
    try:
        w, h, depth = int(fields[1]), int(fields[2]), int(fields[3])
    except ValueError:
        raise SystemExit(f'{path}: a header field not a number')
    if fields[0] != b'P5' or depth != 255:
        raise SystemExit(f'{path}: not an 8-bit P5 picture')
    if w <= 0 or h <= 0:
        raise SystemExit(f'{path}: an empty picture ({w}x{h})')
    plane = data[pos + 1:pos + 1 + w * h]
    if len(plane) != w * h:
        raise SystemExit(f'{path}: {len(plane)} bytes for {w}x{h}')
    return w, h, plane


def colour(v):
    if v & 0x10:
        return (255, 0, 0)
    return {0: (0, 0, 0), 8: (90, 90, 90), 9: (170, 170, 170), 12: (0, 200, 0), 13: (120, 255, 120)}.get(v, (40, 80, 255))


def main():
    if len(sys.argv) < 2:
        raise SystemExit(__doc__ if __doc__ else 'usage: Read-I141Stencil.py <plane.pgm> [<out.ppm>]')
    w, h, plane = read_pgm(sys.argv[1])
    counts = [0] * 256
    for v in plane:
        counts[v] += 1
    box = [w, h, -1, -1]
    for y in range(h):
        row = plane[y * w:(y + 1) * w]
        if any(v & 0x10 for v in row):
            xs = [x for x, v in enumerate(row) if v & 0x10]
            box = [min(box[0], xs[0]), min(box[1], y), max(box[2], xs[-1]), max(box[3], y)]
    bit10 = sum(c for v, c in enumerate(counts) if v & 0x10)
    print(f'{sys.argv[1]}: {w}x{h}, class 0x10 {bit10} pixels ({100.0 * bit10 / (w * h):.2f} %)'
          + (f', box x {box[0]}..{box[2]} y {box[1]}..{box[3]}' if bit10 else ''))
    print('values: ' + ', '.join(f'{v} (0x{v:02X}): {c}' for v, c in enumerate(counts) if c))
    if len(sys.argv) > 2:
        table = [bytes(colour(v)) for v in range(256)]
        with open(sys.argv[2], 'wb') as out:
            out.write(f'P6\n{w} {h}\n255\n'.encode())
            out.write(b''.join(table[v] for v in plane))


if __name__ == '__main__':
    main()
