"""Counts the colours of the pictures of make.py in the screenshots of a run.
usage: look.py GAME_LOG SHOT_FOLDER"""
import glob
import os
import re
import sys

log, folder = sys.argv[1:3]
with open(log, encoding='utf-8', errors='replace') as f:
    names = re.findall(r'MARK SHOT (\w+)|fe10-bot: SHOT (\w+)', f.read())
names = [a or b for a, b in names]
shots = sorted(glob.glob(os.path.join(folder, 'shot_*.ppm')), key=lambda p: int(re.findall(r'\d+', os.path.basename(p))[-1]))
print('%s %d of 7 screenshots' % ('PASS' if len(shots) == len(names) == 7 else 'FAIL', len(shots)))
colours = {'magenta': (255, 0, 255), 'green': (0, 200, 0), 'cyan': (0, 230, 230), 'orange': (255, 128, 0)}
wanted = {'nell': ('magenta', 'green'), 'ivo': ('cyan', 'orange')}
for name, path in zip(names, shots):
    with open(path, 'rb') as f:
        raw = f.read()
    head = re.match(rb'P6\s+(\d+)\s+(\d+)\s+255\s', raw)
    w, h = int(head[1]), int(head[2])
    count = dict.fromkeys(colours, 0)
    for y in range(0, h, 4):  # one pixel of 16 is enough
        row = raw[head.end() + 3 * w * y:][:3 * w]
        for x in range(0, 3 * w, 12):
            for colour, rgb in colours.items():
                if abs(row[x] - rgb[0]) < 16 and abs(row[x + 1] - rgb[1]) < 16 and abs(row[x + 2] - rgb[2]) < 16:
                    count[colour] += 1
    who = name.split('_')[-1]
    good = all((count[c] > 60) == (c in wanted.get(who, ())) for c in colours)
    print('%s %s: %s' % ('PASS' if good else 'FAIL', name, ', '.join('%s %d' % c for c in count.items())))
