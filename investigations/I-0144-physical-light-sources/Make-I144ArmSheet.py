#!/usr/bin/env python3
"""I-0144 12.1 (RESULT-17): a sheet of census96 rings' arms side by side, one row a step (shot 1), each tile labelled.

  python Make-I144ArmSheet.py <out.jpg> <steps, e.g. 2,6,10> <label>=<run folder> [<label>=<run folder> ...]
"""
import os, sys
from PIL import Image, ImageDraw


def main():
    out, steps, arms = sys.argv[1], [int(s) for s in sys.argv[2].split(",")], [a.split("=", 1) for a in sys.argv[3:]]
    w, h = 640, 360
    sheet = Image.new("RGB", (w * len(arms), h * len(steps)))
    draw = ImageDraw.Draw(sheet)
    for i, s in enumerate(steps):
        for j, (label, folder) in enumerate(arms):
            sheet.paste(Image.open(os.path.join(folder, f"sweep-{s}-1.png")).convert("RGB").resize((w, h)), (w * j, h * i))
            text = f"{label}, step {s}"
            draw.rectangle((w * j + 4, h * i + h - 26, w * j + 12 + 7 * len(text), h * i + h - 6), fill=(0, 0, 0))
            draw.text((w * j + 8, h * i + h - 22), text, fill=(255, 255, 255))
    sheet.save(out, quality=88)


if __name__ == "__main__":
    main()
