"""The picture and the sound of formats/check.sh. usage: check.py OUT_DIR"""
import glob
import math
import os
import struct
import sys

out = sys.argv[1]


def check(name, ok, detail):
    print(('PASS ' if ok else 'FAIL ') + '%s (%s)' % (name, detail))


shots = glob.glob(os.path.join(out, 'play', 'shot_*.ppm'))
share = 0.0
if shots:
    raw = open(shots[0], 'rb').read()
    head, size, _, px = raw.split(b'\n', 3)
    hits = sum(1 for i in range(0, len(px) - 2, 3) if px[i] > 100 and px[i + 2] > 100 and px[i + 1] * 3 < px[i])
    share = 100.0 * hits * 3 / len(px)
check('TPL: the file menu shows the magenta pictures', share > 5, '%.1f %% of the picture' % share)

# WAV written by the port: 32 kHz stereo, 16 bits. Second by second, the amplitude at 1000 Hz (it must
# hold through the loop points) and its share of the energy (the rest is the opening movie's sound).
raw = open(os.path.join(out, 'tone', 'out.wav'), 'rb').read()[44:]
left = [v[0] for v in struct.iter_unpack('<hh', raw[:len(raw) // 4 * 4])]
heard = []
for at in range(0, len(left) - 32000, 32000):
    part = left[at:at + 32000]
    energy = sum(v * v for v in part)
    re = sum(v * math.cos(2 * math.pi * i / 32) for i, v in enumerate(part))
    im = sum(v * math.sin(2 * math.pi * i / 32) for i, v in enumerate(part))
    amplitude = 2 * math.hypot(re, im) / 32000
    if amplitude > 1000:
        heard.append((amplitude, 2 * (re * re + im * im) / 32000 / energy))
heard = heard[1:]   # the sound starts within the first one
level = sorted(a for a, _ in heard)[len(heard) // 2] if heard else 0
check('RSTM: the game plays and loops the 1000 Hz tone', len(heard) >= 8 and all(abs(a / level - 1) < 0.03 and s > 0.5 for a, s in heard),
      '%d seconds, amplitude %s' % (len(heard), ' '.join('%.0f' % a for a, _ in heard)))
