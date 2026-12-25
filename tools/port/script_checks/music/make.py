"""Writes a campaign whose chapters have music, and the bot script that plays through them: a WAV file with an intro and a
loop, music of the disc, a WAV file without a loop, and a chapter that names none.
usage: make.py SAMPLE NEW_CAMPAIGN NEW_BOT_SCRIPT"""
import array
import json
import math
import os
import shutil
import struct
import sys
import wave

sample, out, bot = sys.argv[1:4]
shutil.copytree(sample, out)
OX, OY = 7, 6  # the margin of the flat map


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


def song(name, rate, channels, parts, loop=None):
    """Tones one after the other: (samples, Hz)."""
    path = os.path.join(out, 'art', *name.split('/'))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    data = array.array('h')
    for n, hertz in parts:
        for i in range(n):
            data.extend([int(16000 * math.sin(2 * math.pi * hertz * i / rate))] * channels)
    if sys.byteorder == 'big':
        data.byteswap()
    with wave.open(path, 'wb') as w:
        w.setnchannels(channels)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(data.tobytes())
    if loop:
        body = struct.pack('<9I', 0, 0, 0, 0, 0, 0, 0, 1, 0) + struct.pack('<6I', 0, 0, loop[0], loop[1], 0, 0)
        with open(path, 'r+b') as f:
            f.seek(0, 2)
            f.write(b'smpl' + struct.pack('<I', len(body)) + body)
            size = f.tell()
            f.seek(4)
            f.write(struct.pack('<I', size - 8))


# 0.4 s of 441 Hz, then 1000 Hz without a break: the loop holds whole periods. Its first sample is inside a block.
song('ford.wav', 44100, 2, [(17600, 441), (44100, 1000)], (17600 + 441, 17600 + 441 * 91 - 1))
# Half a second of 700 Hz and of 1500 Hz, again and again.
song('songs/night.wav', 32000, 1, [(16000, 700), (16000, 1500)])

chapters = []
steps = ['wait 5830', 'need 0 40 60000']
CLOSE = ['press 0x200 4 40'] * 3 + ['wait 120']  # the goals of the chapter, on screen since it started


def chapter(name, deploy, music):
    unit = {'id': 'u_nell', 'character': 'nell', 'side': 'player', 'deploy': deploy, 'x': 0, 'y': 0}
    if deploy == 'join':
        unit['items'] = ['knife']
    save('chapters/%s.json' % name, dict({
        'name': name.capitalize(), 'radiant': {'map': 'flat', 'x': OX, 'y': OY}, 'map': [['bank'] * 10] * 7,
        'units': [unit, {'id': 'e_watch', 'character': 'watch', 'side': 'enemy', 'x': 9, 'y': 6, 'items': ['hatchet'], 'ai': 'idle'}],
        'victory': {'kind': 'survive', 'turns': 1}, 'defeat': {'kind': 'unit_lost', 'unit': 'u_nell'},
        'events': [{'on': 'victory', 'speaker': 'nell', 'text': 'Done.'}]}, **({'music': music} if music else {})))
    if chapters:  # from the text of the last victory to this map, without a save
        steps.extend(['pick 0x800 End', 'wait 900'] + ['press 0x100 4 400'] * 2 +
                     ['press 0x2 4 60', 'press 0x100 4 90', 'press 0x8 4 60', 'press 0x100 4 400', 'press 0x100 4 200',
                      'need 1 40 6000', 'need 0 40 2500'])
    steps.extend(CLOSE + ['wait 1200', 'log MARK ' + name])
    chapters.append(name)


chapter('ford', 'join', 'ford.wav')
chapter('hill', 'forced', 'BGM_MAP04')
chapter('night', 'forced', 'songs/night.wav')
chapter('plain', 'forced', None)
steps += ['log MARK end', 'quit']
save('campaign.json', dict(load('campaign.json'), chapters=chapters, army=['nell'], flags=[]))
for name in os.listdir(os.path.join(out, 'chapters')):
    if name[:-5] not in chapters:
        os.remove(os.path.join(out, 'chapters', name))
with open(bot, 'w', encoding='utf-8', newline='\n') as f:
    f.write('\n'.join(steps) + '\n')
