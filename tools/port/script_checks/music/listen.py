"""Compares what the game played with the music of make.py: the labels of its trace, and the tones in the recording.
usage: listen.py OUT_DIR"""
import array
import math
import os
import re
import sys
import wave

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'formats'))
from sound_data import SoundData

out = sys.argv[1]


def check(name, ok, seen):
    print('%s %s (%s)' % ('PASS' if ok else 'FAIL', name, seen))


tables = SoundData(os.path.join(out, 'built', 'files', 'Sound', 'sound_data_en.cms'))
wanted = {r['chapter']: r['map'][0] for r in tables.dump('map_bgm')}
playing, seen, marks = None, {}, []
with open(os.path.join(out, 'game.log'), encoding='utf-8', errors='replace') as f:
    for line in f:
        if 'fe10-music:' in line:
            theme = re.search(r'\bA0=(\S+)', line)
            playing = theme and theme.group(1)
        mark = re.search(r'\bMARK (\w+)', line)
        if mark:
            marks.append(mark.group(1))
            seen[mark.group(1)] = playing
check('the bot plays every chapter', marks == ['ford', 'hill', 'night', 'plain', 'end'], ' '.join(marks))
for name, slot in ('ford', 'C0101'), ('hill', 'C0102'), ('night', 'C0103'), ('plain', 'C0104'):
    check('theme of the map ' + name, (seen.get(name) or '').startswith(wanted[slot]), seen.get(name))

with wave.open(os.path.join(out, 'out.wav'), 'rb') as w:
    rate, channels = w.getframerate(), w.getnchannels()
    sound = array.array('h', w.readframes(w.getnframes()))
if sys.byteorder == 'big':
    sound.byteswap()
left = sound[::channels]
STEP = rate // 50  # 20 ms, whole periods of the tones


def pure(at, hertz):
    """How much of the energy of a step one tone holds."""
    part = left[at:at + STEP]
    energy = sum(v * v for v in part)
    if energy < STEP * 100 ** 2:
        return 0
    a = sum(v * math.cos(2 * math.pi * hertz * i / rate) for i, v in enumerate(part))
    b = sum(v * math.sin(2 * math.pi * hertz * i / rate) for i, v in enumerate(part))
    return 2 * (a * a + b * b) / STEP / energy


def runs(hertz):
    """Steps in a row that hold hardly anything else, as (first, last + 1)."""
    found, start = [], None
    for n in range(len(left) // STEP + 1):
        ok = (n + 1) * STEP <= len(left) and pure(n * STEP, hertz) > .98
        if ok and start is None:
            start = n
        if not ok and start is not None:
            found.append((start, n))
            start = None
    return found


longest = max((b - a for a, b in runs(1000)), default=0) / 50
# The loop has 0.9 s. A click at its end, or a return to the intro, cuts the run there.
check('the loop of a WAV file repeats without a break', longest > 2, '%.2f s of one tone' % longest)
steps = [sum(1 for a, b in runs(hertz) if 20 <= b - a <= 26) for hertz in (700, 1500)]
check('a WAV file without a loop starts again', min(steps) >= 2, '%d and %d times' % tuple(steps))
