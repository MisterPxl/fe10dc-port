"""Measure the River Post HUD in paired 1280x733 captures after the duel."""
import argparse
from pathlib import Path


def read(path):
    with path.open('rb') as f:
        if [f.readline() for _ in range(3)] != [b'P6\n', b'1280 733\n', b'255\n']:
            raise ValueError(f'Unexpected image format: {path}')
        data = f.read()
    if len(data) != 1280 * 733 * 3:
        raise ValueError(f'Incomplete image: {path}')
    return data


def patch(data, x, y, w, h):
    # A single channel suffices for contrast with the dark background.
    return b''.join(data[(row * 1280 + x) * 3:(row * 1280 + x + w) * 3:3]
                    for row in range(y, y + h))


def distance(a, b):
    return sum(abs(x - y) for x, y in zip(a, b))


def displacement(target, sample, x, y, w, h):
    reference = patch(target, x, y, w, h)
    return min(range(-45, 46), key=lambda dx: distance(reference, patch(sample, x - dx, y, w, h)))


def check(folder, frame, rate):
    phases = ('mid',) if rate == 120 else ('q1', 'mid', 'q3')

    def samples(n, prefix=''):
        return [read(folder / f'shot_{n-1}.ppm'),
                *(read(folder / f'{prefix}{phase}_{n}.ppm') for phase in phases),
                read(folder / f'shot_{n}.ppm')]

    # The terrain panel travels 14 logical pixels in this interval.
    regions = {'terrain text': (170, 65, 112, 25), 'icons': (153, 99, 118, 27),
               'objective': (75, 189, 106, 29), 'border': (315, 77, 78, 43)}
    for prefix in ('control_', ''):
        images = samples(frame, prefix)
        for name, box in regions.items():
            shifts = [displacement(images[-1], image, *box) for image in images]
            print(prefix or 'interpolated', name, shifts)
            expected = [29, 0, 0] if prefix else [29, 15, 0]
            if rate == 240:
                expected = [29, 0, 0, 0, 0] if prefix else [29, 22, 15, 7, 0]
            if any(abs(a - b) > 1 for a, b in zip(shifts, expected)):
                raise SystemExit(f'Unexpected {name} displacement at frame {frame}')

    # During each fade these regions are stationary. Check progression
    # without assuming a linear relationship between alpha and RGB.
    for name, n, box in [('portrait', frame - 4, (390, 153, 132, 112)),
                         ('controls', frame + 1, (260, 657, 760, 57))]:
        images = [patch(im, *box) for im in samples(n)]
        values = [distance(images[0], image) for image in images]
        print(name, values)
        if not all(a < b for a, b in zip(values, values[1:])):
            raise SystemExit(f'Non-monotone {name} fade at frame {n}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path)
    parser.add_argument('--frame', type=int, default=10044)
    parser.add_argument('--rate', type=int, choices=(120, 240), default=240)
    args = parser.parse_args()
    check(args.folder, args.frame, args.rate)
