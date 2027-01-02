"""Audit 240 Hz PPM captures, including missed replays. Requires NumPy.

Example: python3 tiles.py build/shots-240/1 9527 9835 --csv tiles.csv
The two frame numbers are inclusive endpoints. Gaps fail the check. A high
score alone does not establish that motion follows the correct trajectory.
"""
import argparse
import csv
from pathlib import Path

import numpy as np


def read(path):
    with path.open('rb') as f:
        if f.readline() != b'P6\n':
            raise ValueError(f'Expected binary PPM: {path}')
        w, h = map(int, f.readline().split())
        if f.readline() != b'255\n' or w < 32 or h < 18:
            raise ValueError(f'Unexpected format: {path}')
        return np.frombuffer(f.read(), dtype=np.uint8).reshape(h, w, 3)


def measure(folder, start, end, threshold, prefix=''):
    previous = read(folder / f'shot_{start}.ppm')
    h, w, _ = previous.shape
    # Crop up to 31 columns and 17 rows symmetrically for equally sized tiles.
    tw, th = w // 32, h // 18
    x, y = (w % 32) // 2, (h % 18) // 2

    def tiles(a):
        return a[y:y+18*th, x:x+32*tw].reshape(18, th, 32, tw, 3)

    for n in range(start+1, end+1):
        steps = []
        for phase in ('q1', 'mid', 'q3', 'shot'):
            name = prefix + phase if phase != 'shot' else phase
            current = read(folder / f'{name}_{n}.ppm')
            if current.shape != previous.shape:
                raise ValueError(f'Resolution changed on frame {n}')
            change = np.abs(np.subtract(current, previous, dtype=np.int16))
            steps.append(tiles(change).sum(axis=(1, 3, 4), dtype=np.int32))
            previous = current
        steps = np.array(steps)
        total = steps.sum(axis=0)
        moving = total >= threshold * (tw*th*3)
        jumps = (steps > .8 * total) & moving
        yield n, moving, jumps, total


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path)
    parser.add_argument('start', type=int)
    parser.add_argument('end', type=int)
    parser.add_argument('--threshold', type=float, default=2.0,
                        help='minimum mean total absolute RGB change per channel (0-255)')
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--paired', action='store_true',
                       help='require fewer jumps than same-packet controls on shared moving tiles')
    group.add_argument('--controls', action='store_true', help='use control_* intermediate captures')
    parser.add_argument('--csv', type=Path)
    args = parser.parse_args()
    if args.start >= args.end or not args.threshold > 0:
        parser.error('Expected an increasing frame range and a positive threshold')
    rows = []
    shared = improved = regressed = 0
    inputs = args.folder, args.start, args.end, args.threshold
    if args.paired:
        controls = measure(*inputs, 'control_')
    for frame, moving, jumps, total in measure(*inputs, 'control_' if args.controls else ''):
        if args.paired:
            _, base_motion, base_jumps, _ = next(controls)
            both = base_motion & moving
            was = base_jumps.any(axis=0)
            now = jumps.any(axis=0)
            shared += int(both.sum())
            improved += int((both & was & ~now).sum())
            regressed += int((both & now & ~was).sum())
        rows.append((frame, int(moving.sum()), *map(int, jumps.sum(axis=(1, 2))), int(total.sum())))
    if args.csv:
        with args.csv.open('w', newline='') as f:
            writer = csv.writer(f)
            writer.writerow(('frame', 'moving', 'first', 'second', 'third', 'last', 'rgb_change'))
            writer.writerows(rows)
    _, moving, first, second, third, last, _ = map(int, np.sum(rows, axis=0))
    print(f'{len(rows)} intervals, {moving} moving tiles, steps over 80%: {first}, {second}, {third}, {last}')
    if not moving:
        raise SystemExit('No motion measured')
    print(f'Distributed motion: {100*(moving-first-second-third-last)/moving:.2f}%')
    if args.paired:
        print(f'{shared} shared moving tiles, {improved} jumps removed, {regressed} introduced')
        if improved <= regressed:
            raise SystemExit('No net reduction in jumps versus controls')
    print('Largest concentrations (frame, tiles):',
          sorted(((r[0], sum(r[2:6])) for r in rows), key=lambda x: -x[1])[:10])


if __name__ == '__main__':
    main()
