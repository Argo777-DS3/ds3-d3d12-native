"""I-0149 T7a's rest: a coarse screen for holes in an aimed held view's pictures (the aim step review's M2: AimHeldView turns the held rows,
and whether culling and the effects' sorting follow them was not checked). HYPOTHESIS, not measured: an object culled against the game's own
(unturned) frustum leaves near-black where it stood (it may instead show a path miss, the sky's colour or fog); DS3's sky and halls are
drawn geometry. For each proven held picture of a run (T7Hold.held_pictures, aim 'any': an unaimed run, a control, is read alike), the share
of display pixels whose three channels are all at most --dark, against --bar; and a quarter-size PNG of the last one for the eye (stills
only). A share below the bar does not prove the picture complete (a missing pane under the bar, or one filled by another colour, passes):
it rules out a gross hole; the still is looked at, and the proof stays open (the aimed view against a free camera at that pose).
Usage: python -I Check-I149AimedView.py --folder <run> [--out <png>] [--dark 3] [--bar 0.01]
"""
import argparse
import os
import sys

import numpy as np
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import T7Hold as hold  # noqa: E402

SIZES = {1920 * 1080: (1920, 1080), 1280 * 720: (1280, 720)}   # the display file's pixels (4 bytes each)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--folder', required=True); ap.add_argument('--out', default='')
    ap.add_argument('--dark', type=int, default=3); ap.add_argument('--bar', type=float, default=0.01)
    a = ap.parse_args()
    pics, refusal = hold.held_pictures(a.folder, 'display', aim='any')   # 'any': this check reads any aim; the runner and the sheet hold it to aims.json
    if refusal: sys.exit(f'{os.path.basename(a.folder)}: {refusal}')
    worst, last = 0.0, None
    for p in pics:
        raw = np.fromfile(os.path.join(a.folder, f'world-{p["serial"]}-display.rgba'), np.uint8)
        if raw.size % 4 or raw.size // 4 not in SIZES: sys.exit(f'{p["serial"]}: a display file of {raw.size} bytes, no known size')
        W, H = SIZES[raw.size // 4]
        d = raw.reshape(H, W, 4)[:, :, :3]
        void = float(np.mean(d.max(-1) <= a.dark)); worst = max(worst, void); last = d
        print(f'{p["serial"]} (game {p["game"]:.1f} s): void {100 * void:.4f} %')
    print(f'{os.path.basename(a.folder)}: aim {hold.held_aim(a.folder)}; the largest void {100 * worst:.4f} % against {100 * a.bar:.2f} %: '
          f'{"void below the bar (no gross hole; not a proof)" if worst <= a.bar else "VOID ABOVE THE BAR"}')
    if a.out and last is not None:
        Image.fromarray(last).resize((last.shape[1] // 4, last.shape[0] // 4), Image.LANCZOS).save(a.out)


if __name__ == '__main__':
    main()
