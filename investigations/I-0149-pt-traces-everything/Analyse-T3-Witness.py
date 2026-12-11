# I-0149 T3's witness run (Run-I149T3.ps1, block Q): the display pictures' luminance (Rec. 709 weights, levels of 255) by region,
# arm against arm at picture 3600, and each run's own pictures against each other (the control: the frames' own changes).
# Usage: python Analyse-T3-Witness.py <runs folder: evidence/I-0066/artifacts> <output .txt>
import glob, os, sys
import numpy as np

W, H = 1920, 1080   # D-0337: borderless 1920x1080 on the ASUS (the runner's -Sizes 1280x720 asks the window; the picture is the screen's)
REGIONS = {   # rows, columns of the m40chair view (the Shrine Handmaid's chair, the camera held still)
    'whole': (slice(0, 1080), slice(0, 1920)),
    'arch_top': (slice(60, 300), slice(500, 1300)),
    'candles': (slice(820, 1000), slice(800, 1200)),
    'right_wall': (slice(300, 800), slice(1500, 1900)),
}


def luma(path):
    a = np.fromfile(path, np.uint8).reshape(H, W, 4)[..., :3].astype(np.float32)
    return 0.2126 * a[..., 0] + 0.7152 * a[..., 1] + 0.0722 * a[..., 2]


def pictures(folder):
    files = glob.glob(os.path.join(folder, 'world-*-display.rgba'))
    return {int(os.path.basename(f).split('-')[1]): f for f in files}


def compare(a, b):
    return ' '.join('%s %+.2f/%.2f' % (k, a[s].mean() - b[s].mean(), np.abs(a[s] - b[s]).mean()) for k, s in REGIONS.items())


def main():
    root, out = sys.argv[1], sys.argv[2]
    lines = ['region: mean difference / mean |difference| (levels of 255)']
    view = 'm40chair'
    arms = ['high', 'medium', 'low', 'highrr', 'lowrr']
    runs = {arm: pictures(os.path.join(root, 'i149-t3qr1-%s-%s-gi' % (arm, view))) for arm in arms}
    for x, y in [('high', 'low'), ('high', 'medium'), ('low', 'medium'), ('highrr', 'lowrr'), ('high', 'highrr')]:
        lines.append('%s %s vs %s @3600: %s' % (view, x, y, compare(luma(runs[x][3600]), luma(runs[y][3600]))))
    for arm in arms:   # the control: one run's own pictures
        frames = sorted(runs[arm])
        means = ' '.join('%d %.2f' % (n, luma(runs[arm][n]).mean()) for n in frames if n >= 3000)
        lines.append('%s %s own pictures, whole mean: %s' % (view, arm, means))
        r, c = REGIONS['candles']
        candles = ' '.join('%d %.2f' % (n, luma(runs[arm][n])[r, c].mean()) for n in frames if n >= 3000)
        lines.append('%s %s own pictures, candles mean: %s' % (view, arm, candles))
        lines.append('%s %s 3300 vs 3600: %s' % (view, arm, compare(luma(runs[arm][3300]), luma(runs[arm][3600]))))
    for arm in ['high', 'low', 'highrr', 'lowrr']:   # m30: the pictures each run has (its camera may have turned)
        lines.append('m30 %s pictures: %s' % (arm, sorted(pictures(os.path.join(root, 'i149-t3qr1-%s-m30-gi' % arm)))))
    with open(out, 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(lines) + '\n')
    print('\n'.join(lines))


if __name__ == '__main__':
    main()
