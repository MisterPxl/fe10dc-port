"""Counts colours in the screenshots of a run: is a made-up picture on the screen? The bot script writes `log SHOT <name>`
before each `shot`."""
import glob
import os
import re


def look(log, folder, colours, wanted, least, step, free=()):
    """colours: name to RGB. wanted: from the part of the shot's name after the last _ to the colours that it shows, with
    more than `least` pixels of the grid of `step`. No other colour may be there, but those of `free`."""
    with open(log, encoding='utf-8', errors='replace') as f:
        names = [a or b for a, b in re.findall(r'MARK SHOT (\w+)|fe10-bot: SHOT (\w+)', f.read())]
    shots = sorted(glob.glob(os.path.join(folder, 'shot_*.ppm')), key=lambda p: int(re.findall(r'\d+', os.path.basename(p))[-1]))
    print('%s %d screenshots, %d expected' % ('PASS' if shots and len(shots) == len(names) else 'FAIL', len(shots), len(names)))
    for name, path in zip(names, shots):
        with open(path, 'rb') as f:
            raw = f.read()
        head = re.match(rb'P6\s+(\d+)\s+(\d+)\s+255\s', raw)
        w, h = int(head[1]), int(head[2])
        count = dict.fromkeys(colours, 0)
        for y in range(0, h, step):
            row = raw[head.end() + 3 * w * y:][:3 * w]
            for x in range(0, 3 * w, 3 * step):
                for colour, rgb in colours.items():
                    if abs(row[x] - rgb[0]) < 16 and abs(row[x + 1] - rgb[1]) < 16 and abs(row[x + 2] - rgb[2]) < 16:
                        count[colour] += 1
        seen = wanted.get(name.split('_')[-1], ())
        good = all((count[c] > least) == (c in seen) for c in colours if c in seen or c not in free)
        print('%s %s: %s' % ('PASS' if good else 'FAIL', name, ', '.join('%s %d' % c for c in count.items())))
