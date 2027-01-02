"""Measure movement in the first base, both shops and battle preparations."""
import argparse
from pathlib import Path
from statistics import median

# Reuse the fixed-resolution PPM helpers, including when started with python -I.
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
from panels import distance, patch, read


def events(folder):
    section = None
    frames = {}
    for line in (folder / 'log').read_text(errors='replace').splitlines():
        if line.startswith('fe10-bot: MARK '):
            section = line.split()[2]
        elif line.startswith('menu: frame '):
            words = line.split()
            dx, dy = float(words[12]), float(words[14])
            if ((section == 'base_move' and dx == -16) or
                    (section in ('armory', 'supplies') and dy == -28) or
                    (section == 'prep' and dy == -33)):
                # The command queue drains one frame after the sample.
                frames.setdefault(section, int(words[2]) + 1)
    return frames


def remaining(images, box, vertical):
    x, y, w, h = box
    target = patch(images[-1], *box)

    def offset(image):
        def score(d):
            region = (x, y-d, w, h) if vertical else (x-d, y, w, h)
            return distance(target, patch(image, *region))
        return min(range(-3, 46), key=score)
    return [offset(image) for image in images]


def marker_y(image):
    # The bright edge of the left arrow moves over the dark menu surround.
    pixels = patch(image, 410, 130, 42, 145)
    return median(i // 42 for i, value in enumerate(pixels) if value > 180)


def check(folder, rate):
    frames = events(folder)
    phases = ('mid',) if rate == 120 else ('q1', 'mid', 'q3')
    for section in ('base_move', 'armory', 'supplies', 'prep'):
        if section not in frames:
            raise SystemExit(f'Missing movement in {section}')
        n = frames[section]
        for prefix in ('control_', ''):
            images = [read(folder / f'shot_{n-1}.ppm'),
                      *(read(folder / f'{prefix}{p}_{n}.ppm') for p in phases),
                      read(folder / f'shot_{n}.ppm')]
            if section == 'prep':
                ys = [marker_y(im) for im in images]
                shifts = [ys[-1] - y for y in ys]
                bounds = (50, 58)
                if not prefix:
                    levels = [max(patch(im, 566, 217, 139, 26)) for im in images]
                    print('Reposition text', levels)
                    if any(a >= b for a, b in zip(levels, levels[1:])):
                        raise SystemExit('Selection brightness did not increase')
            elif section == 'base_move':
                shifts = remaining(images, (191, 209, 94, 34), False)
                border = remaining(images, (401, 201, 60, 54), False)
                if any(abs(a-b) > 1 for a, b in zip(shifts, border)):
                    raise SystemExit('Text and frame moved separately')
                bounds = (32, 35)
            else:
                shifts = remaining(images, (464, 250, 42, 37), True)
                bounds = (12, 34)  # hand bounce varies with the clock
            print(section, n, prefix or 'interpolated', shifts)
            if not bounds[0] <= shifts[0] <= bounds[1]:
                raise SystemExit(f'Unexpected displacement in {section}')
            for i, step in enumerate(shifts[1:], 1):
                expected = 0 if prefix else shifts[0] * (1 - i/(len(shifts)-1))
                if abs(step - expected) > 3:
                    raise SystemExit(f'Unexpected phase {i} in {section}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path)
    parser.add_argument('--rate', type=int, choices=(120, 240), default=240)
    args = parser.parse_args()
    check(args.folder, args.rate)
