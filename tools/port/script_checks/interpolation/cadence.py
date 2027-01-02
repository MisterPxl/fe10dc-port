"""Check interpolation phases and consecutive PPM images.

Example: python3 cadence.py build/shot-run 144 9520 9669
Use --trace-only with a windowed run. This checks planned and recorded
phases, never monitor scanout. Some packets only carry a full-screen fade.
"""
import argparse
from collections import Counter, defaultdict
from pathlib import Path
import re


def expected(rate, frame):
    # Independent reference, enumerating absolute deadlines in (frame-1,frame].
    span = rate * (1000 if rate % 60 == 0 else 1001)
    lo, hi = (frame - 1) * span, frame * span
    phases = [(i * 60000 - lo) * 4 / span
              for i in range(lo // 60000 + 1, (hi - 1) // 60000 + 1)]
    return phases, int(hi % 60000 == 0)


def check(folder, rate, start, end, trace_only=False):
    log = folder / 'log'
    if not log.exists():
        log = folder / 'game.log'
    plans = {}
    groups = defaultdict(list)
    for line in log.read_text(errors='replace').splitlines():
        if line.startswith('cadence: frame '):
            n, hz, count, endpoint = map(int, line.split()[2::2])
            if hz != rate:
                raise ValueError(f'Host used {hz} Hz')
            plans[n] = (count, endpoint)
        match = re.fullmatch(r'(pose|palette|view|ui|replay): frame (\d+) .* phase ([0-9.e+-]+)', line)
        if match:
            name, n, phase = match.groups()
            groups[int(n), name].append(float(phase))
    stats = Counter()
    for n in range(start, end + 1):
        phases, endpoint = expected(rate, n)
        streams = {key: groups[n, key] for key in ('view', 'pose', 'palette', 'ui', 'replay') if (n, key) in groups}
        if streams and rate % 60 and n not in plans:
            raise ValueError(f'Missing cadence trace at {n}')
        if n in plans:
            stats['planned'] += 1
            stats['requested'] += plans[n][0]
        if n in plans and plans[n] != (len(phases), endpoint):
            raise ValueError(f'Incorrect cadence at {n}')
        if n in plans and not streams:
            stats['unconfirmed'] += 1
        for key, values in streams.items():
            if len(values) != len(phases) or any(abs(a-b) > 1e-6 for a, b in zip(values, phases)):
                raise ValueError(f'{n} {key} expected {phases}, got {values}')
            stats[key] += 1
        if streams:
            stats['replayed'] += 1
            stats['samples'] += len(phases)
        if trace_only:
            continue
        names = {120: ['mid'], 240: ['q1', 'mid', 'q3']}.get(rate)
        if names is None:
            names = [f'sample{i+1}' for i in range(len(phases))]
        images = [folder / f'{name}_{n}.ppm' for name in names]
        endpoint_bytes = (folder / f'shot_{n}.ppm').read_bytes()
        if not endpoint_bytes.startswith(b'P6\n') or len(endpoint_bytes) < 16:
            raise ValueError(f'Invalid image at {n}')
        data = {endpoint_bytes}
        for path in images:
            image = path.read_bytes()
            if len(image) != len(endpoint_bytes):
                raise ValueError(f'Unexpected image size in {path}')
            data.add(image)
        if len(data) == len(images) + 1:
            stats['distinct'] += 1
    if not stats['replayed'] or (not trace_only and not stats['distinct']):
        raise ValueError('No verified motion')
    print(f'{rate} Hz, {end-start+1} ticks, {dict(stats)}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('folder', type=Path)
    parser.add_argument('rate', type=int)
    parser.add_argument('start', type=int)
    parser.add_argument('end', type=int)
    parser.add_argument('--trace-only', action='store_true', help='check a trace without reading images')
    args = parser.parse_args()
    if not 90 <= args.rate <= 240 or not 1 <= args.start < args.end:
        parser.error('Choose an increasing frame range and a rate from 90 to 240')
    check(args.folder, args.rate, args.start, args.end, args.trace_only)
