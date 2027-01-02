"""Verify weather-only pairs from coverage.sh OUT weather 240.

Both replays use the same packet, including the same camera, unit poses, UI
and non-weather particles. The metric measures concentration of RGB change.
It does not measure display timing or the fraction of the game covered.
"""
import argparse
from collections import defaultdict
from pathlib import Path
import re

import numpy as np


PRESETS = ('0', '1', '2', '3', '4', '5', '6', '7', '8', '9', '11', '13', 'fade')
INACTIVE = ('0', '3', '13')


def read(path):
    with path.open('rb') as f:
        if f.readline() != b'P6\n' or f.readline().strip() != b'768 440' or f.readline().strip() != b'255':
            raise ValueError(f'Unexpected image format in {path}')
        return np.frombuffer(f.read(), dtype=np.uint8).reshape(440, 768, 3)[100:365, 20:730]


def distribution(folder, frames):
    previous = read(folder / f'shot_{frames.start-1}.ppm')
    changes = np.zeros((2, 4, *previous.shape[:2]), dtype=np.int32)
    affected = np.zeros(previous.shape[:2], dtype=bool)
    peak_delta = 0
    for frame in frames:
        end = read(folder / f'shot_{frame}.ppm')
        control = previous
        replay = previous
        for i, phase in enumerate(('q1', 'mid', 'q3', 'shot')):
            a = end if i == 3 else read(folder / f'control_{phase}_{frame}.ppm')
            b = end if i == 3 else read(folder / f'{phase}_{frame}.ppm')
            if i != 3:
                delta = np.abs(np.subtract(a, b, dtype=np.int16))
                affected |= delta.any(axis=2)
                peak_delta = max(peak_delta, int(delta.max()))
            changes[0, i] += np.abs(np.subtract(a, control, dtype=np.int16)).sum(axis=2, dtype=np.int32)
            changes[1, i] += np.abs(np.subtract(b, replay, dtype=np.int16)).sum(axis=2, dtype=np.int32)
            control, replay = a, b
        previous = end

    # Use one spatial mask for the whole window and both arms. Per-phase
    # masks would lose changes whenever one sample coincides with the end.
    sums = changes[:, :, affected].sum(axis=2, dtype=np.int64)
    totals = sums.sum(axis=1, keepdims=True)
    return int(affected.sum()), peak_delta, sums / np.maximum(totals, 1)


def check_native(folder, groups):
    native = folder / 'native'
    log = (native / 'log').read_text(errors='replace')
    windows = re.findall(r'fe10-bot: MARK weather_(\w+).*?fe10-bot: shotrange (\d+) count (\d+)', log, re.S)
    if windows != groups:
        raise ValueError('Native and interpolated weather captures are misaligned')
    exact = total = worst = 0
    for kind, start, count in groups:
        for n in range(int(start), int(start)+int(count)):
            name = f'shot_{n}.ppm'
            delta = np.abs(np.subtract(read(native / name), read(folder / name), dtype=np.int16))
            pixels = np.count_nonzero(delta.any(axis=2))
            if pixels > 4 or delta.max() > 2:
                raise ValueError(f'Native endpoint drift in preset {kind} at {n}, {pixels} pixels')
            worst = max(worst, pixels)
            exact += int(pixels == 0)
            total += 1
    print(f'Native endpoint crops identical on {exact}/{total} ticks, maximum differing pixels {worst}')


def trace(log):
    phases = defaultdict(list)
    for n, phase in re.findall(r'^replay: frame (\d+) overlay 0 phase (\S+)', log, re.M):
        phases[int(n)].append(float(phase))
    clouds = {int(n): (int(m), int(t)) for n, m, t in
              re.findall(r'^scroll: frame (\d+) matches (\d+)/(\d+)', log, re.M)}
    draws = {int(n): tuple(map(int, fields)) for n, *fields in re.findall(
        r'^weather: frame (\d+) layers (\d+) streaks (\d+) splashes (\d+) points (\d+) opacity (\d+) wraps (\d+)',
        log, re.M)}
    return phases, clouds, draws


def check_trace(recording, kind, frames):
    phases, clouds, draws = recording
    wind = kind in ('9', '11')
    snow = kind in ('7', '8', '9')
    rain = kind in ('4', '5', '6', 'fade')
    shadow = kind in ('1', '2')
    seams = fades = 0
    for n in frames:
        if phases[n] != [1, 2, 3]:
            raise ValueError(f'Unexpected phases at {n}: {phases[n]}')
        matched, total = clouds.get(n, (0, 0))
        layers, streaks, splashes, points, opacity, wraps = draws.get(n, (0,)*6)
        if (matched != total or bool(total) != shadow or layers != 2 * wind or
                (streaks < 8 if rain else streaks != 0) or splashes != int(rain) or
                (points < 100 if snow else points != 0) or (kind != 'fade' and opacity)):
            raise ValueError(f'Preset {kind}, tick {n}, scroll {matched}/{total}, draws {draws.get(n)}')
        seams += wraps
        fades += opacity >= 8
    if wind and not seams:
        raise ValueError(f'Preset {kind} did not cross a texture seam')
    if kind == 'fade' and fades != 48:
        raise ValueError(f'Expected two 24-tick rain fades, got {fades} changes')
    return seams, fades


def check_map(folder, kind):
    """Two captures of a loaded terrain with the weather selected by its own flags."""
    log = (folder / 'log').read_text(errors='replace')
    windows = re.findall(r'fe10-bot: shotrange (\d+) count (\d+)', log)
    if [int(c) for _, c in windows] != [52, 100]:
        raise ValueError(f'Missing stationary or moving window in {folder}')
    recording = trace(log)
    cursor = {int(n) for n in re.findall(r'^motion: frame (\d+) cursor 0 ', log, re.M)}
    for index, (start, count) in enumerate(windows):
        frames = range(int(start)+2, int(start)+int(count))
        check_trace(recording, kind, frames)
        moved = len(cursor.intersection(frames))
        if (index == 0 and moved) or (index == 1 and moved < 8):
            raise ValueError(f'Unexpected cursor motion in {folder} at {start}')
        pixels, _, (control, replay) = distribution(folder, frames)
        # Camera motion dominates both arms during the pan. Check reduced
        # concentration only with the camera still.
        if pixels < 100 or replay.max() >= .4 or (index == 0 and replay.max() >= control.max()):
            raise ValueError(f'Missing or concentrated map weather in {folder} at {start}')
        print(f'{folder.name}  kind {kind}  {len(frames)} intervals, {moved} moving, '
              f'{pixels} pixels, peak share {control.max():.1%} to {replay.max():.1%}')


def check(folder):
    log = (folder / 'log').read_text(errors='replace')
    groups = re.findall(r'fe10-bot: MARK weather_(\w+).*?fe10-bot: shotrange (\d+) count (\d+)', log, re.S)
    if tuple(g[0] for g in groups) != PRESETS:
        raise ValueError('Missing or reordered weather preset')
    check_native(folder, groups)
    recording = trace(log)
    for kind, start, count in groups:
        if int(count) != (70 if kind == 'fade' else 42):
            raise ValueError(f'Wrong capture length for {kind}')
        # One history tick and one endpoint precede the measured intervals.
        frames = range(int(start)+2, int(start)+int(count))
        seams, fades = check_trace(recording, kind, frames)
        pixels, peak, (control, replay) = distribution(folder, frames)
        if kind in INACTIVE:
            # Independent passes on Metal can differ by rounding at one edge.
            if pixels > 4 or peak > 2:
                raise ValueError(f'Unexpected correction in preset {kind}, {pixels} pixels, peak {peak}')
            print(f'{kind:>4}  inactive, {pixels} differing pixels, max channel difference {peak}')
            continue
        print(f'{kind:>4}  {pixels:6} pixels, control {control.round(4)}, replay {replay.round(4)}, '
              f'wraps {seams}, fade ticks {fades}')
        if pixels < 100 or control[0] < .4 or replay.max() >= control.max() or replay.max() >= .4:
            raise ValueError(f'Missing or concentrated weather motion in preset {kind}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path)
    parser.add_argument('--map-kind', choices=('1', '2', '4', '7', '9'))
    args = parser.parse_args()
    if args.map_kind:
        check_map(args.folder, args.map_kind)
    else:
        check(args.folder)
