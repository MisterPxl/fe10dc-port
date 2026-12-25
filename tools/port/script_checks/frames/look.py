"""Checks what the screenshots of a run of make.py show: black screens and whole pictures.
usage: look.py GAME_LOG SHOT_FOLDER"""
import glob
import os
import re
import sys

log, folder = sys.argv[1:3]
with open(log, encoding='utf-8', errors='replace') as f:
    names = [a or b for a, b in re.findall(r'MARK SHOT (\w+)|fe10-bot: SHOT (\w+)', f.read())]
shots = sorted(glob.glob(os.path.join(folder, 'shot_*.ppm')), key=lambda p: int(re.findall(r'\d+', os.path.basename(p))[-1]))
print('%s %d screenshots, %d expected' % ('PASS' if shots and len(shots) == len(names) else 'FAIL', len(shots), len(names)))
FRAME, CENTRE = (240, 240, 0), {'full': (0, 0, 220), 'wide': (0, 160, 0), 'tall': (255, 0, 255)}
SIZE = {'full': (608, 448), 'wide': (608, 608 * 320 / 960), 'tall': (448 * 160 / 320, 448)}  # on a screen of 608 x 448
for name, path in zip(names, shots):
    with open(path, 'rb') as f:
        raw = f.read()
    head = re.match(rb'P6\s+(\d+)\s+(\d+)\s+255\s', raw)
    w, h = int(head[1]), int(head[2])
    pane = min(w, h * 4 / 3)  # in 16:9 the picture keeps its shape, between the ornaments of the game

    def at(x, y):
        """The colour of a place on the screen of 608 x 448."""
        i = head.end() + 3 * (min(h - 1, int(y * h / 448)) * w + min(w - 1, int((w - pane) / 2 + x * pane / 608)))
        return raw[i:i + 3]

    like = lambda got, want: all(abs(a - b) < 24 for a, b in zip(got, want))
    kind = name.split('_')[-1]
    # Above the window of the text, whose top is at 290 in the scenes with portraits.
    dark = [like(at(x, y), (0, 0, 0)) for x in range(4, 608, 12) for y in range(2, 270, 12)]
    if kind == 'black':
        good, what = all(dark), '%d of %d places black' % (sum(dark), len(dark))
    elif kind == 'other':
        blue = sum(like(at(x, y), CENTRE['full']) for x in range(4, 608, 12) for y in range(2, 270, 12))
        bottom = like(at(304, 443), FRAME)
        good, what = not all(dark) and not bottom, '%d places black, %d of the picture' % (sum(dark), blue)
    else:
        across, down = SIZE[kind]
        left, top = (608 - across) / 2, (448 - down) / 2
        edge = max(across, down) / 40 / 2
        # The four sides of the frame, each at its middle. In 16:9 the ornaments fade into the first pixels from both sides.
        inside = w * 3 > h * 4 + 9 and across == 608
        sides = {'top': (left + across / 2, top + edge), 'bottom': (left + across / 2, top + down - edge)}
        sides.update({} if inside else {'left': (left + edge, 200), 'right': (left + across - edge, 200)})
        if kind == 'wide':  # its lower side lies under the window
            del sides['bottom']
        missing = [k for k, p in sides.items() if not like(at(*p), FRAME)]
        beyond = [(304, top / 2), (304, 448 - top / 2)] if top > 9 else [(left / 2, 200), (608 - left / 2, 200)] if left > 9 else []
        middle = like(at(304, 200), CENTRE[kind])
        good, what = not missing and middle and all(max(at(*p)) < 100 for p in beyond), 'sides missing: %s, centre %s' % (missing or 'none', middle)
    print('%s %s: %s' % ('PASS' if good else 'FAIL', name, what))
