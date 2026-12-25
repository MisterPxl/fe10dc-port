"""Counts the colours of the maps of make.py in the screenshots of a run.
usage: look.py GAME_LOG SHOT_FOLDER"""
import glob
import itertools
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from shots import look

colours = {'yellow': (240, 240, 0), 'blue': (0, 0, 220), 'magenta': (255, 0, 255)}
# The name of a shot ends with the colours that it shows.
wanted = {''.join(c): c for n in range(len(colours) + 1) for c in itertools.permutations(colours, n)}
look(sys.argv[1], sys.argv[2], colours, wanted, 25, 4)

# The routes, whose colours grow brighter and darker: what crosses the white part of the map in the upper quarter of the screen.
shots = sorted(glob.glob(os.path.join(sys.argv[2], 'shot_*.ppm')), key=lambda p: int(re.findall(r'\d+', os.path.basename(p))[-1]))
for number, name, routes in (1, 'before the routes', (False, False)), (5, 'the blue route', (True, False)), (6, 'both routes', (True, True)):
    with open(shots[number], 'rb') as f:
        raw = f.read()
    head = re.match(rb'P6\s+(\d+)\s+(\d+)\s+255\s', raw)
    w, h = int(head[1]), int(head[2])
    blue = red = 0
    for y in range(0, h // 4, 2):
        row = raw[head.end() + 3 * w * y:][:3 * w]
        pixels = [row[x:x + 3] for x in range(0, 3 * w, 6)]
        white = [i for i, p in enumerate(pixels) if min(p) > 250]
        for r, g, b in pixels[white[0]:white[-1]] if white else ():
            blue += b - r > 60
            red += r - b > 60
    print('%s %s: blue %d, red %d' % ('PASS' if (blue > 200, red > 200) == routes else 'FAIL', name, blue, red))
