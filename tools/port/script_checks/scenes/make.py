"""Writes a campaign with scenes in front of a picture, before and after its map, and the bot script that reads them.
usage: make.py SAMPLE NEW_CAMPAIGN NEW_BOT_SCRIPT"""
import json
import os
import shutil
import struct
import sys
import zlib

sample, out, bot = sys.argv[1:4]
shutil.copytree(sample, out)
OX, OY = 7, 6  # the margin of the flat map


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


def chunk(tag, data):
    return struct.pack('>I', len(data)) + tag + data + struct.pack('>I', zlib.crc32(tag + data))


def png(name, width, height, colour):
    path = os.path.join(out, 'art', *name.split('/'))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    rows = b''.join(b'\0' + b''.join(bytes(colour(x, y)) for x in range(width)) for y in range(height))
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 6, 0, 0, 0)) +
                chunk(b'IDAT', zlib.compress(rows)) + chunk(b'IEND', b''))


# A head that no disc has, magenta, 96 x 80, with a green band where the eyes stand and a dark one where the mouth stands. The
# frames: a mouth is cyan when it opens and orange when it does so with a smile, closed eyes are red.
CLEAR, MAGENTA, GREEN, CYAN, ORANGE, RED, DARK = ((0, 0, 0, 0), (255, 0, 255, 255), (0, 200, 0, 255), (0, 230, 230, 255),
                                                   (255, 128, 0, 255), (220, 0, 0, 255), (40, 40, 40, 255))
EYES, MOUTH = (32, 24, 32, 12), (32, 48, 32, 16)  # x, y and the size of a frame
inside = lambda x, y, r: r[0] <= x < r[0] + r[2] and r[1] <= y < r[1] + r[3]
png('nell.png', 96, 80, lambda x, y: GREEN if inside(x, y, EYES) else DARK if inside(x, y, MOUTH) else MAGENTA if 16 <= x < 80 and y >= 8 else CLEAR)
png('nell-mouth.png', 32, 96, lambda x, y: (CYAN, CYAN, DARK, ORANGE, ORANGE, DARK)[y // 16])
png('nell-eyes.png', 32, 36, lambda x, y: (GREEN, GREEN, RED)[y // 12])
png('views/hall.png', 240, 160, lambda x, y: (240, 240, 0, 255))
png('views/night.png', 304, 148, lambda x, y: (0, 0, 220, 255))

db = load('database.json')
cast = {'nell': ('PID_EDDIE', 'runner'), 'ivo': ('PID_SOTHE', 'scout'), 'foe': ('PID_GOON', 'warden')}
db['classes'] += [{'id': 'scout', 'name': 'Scout', 'move': 5, 'base': 'JID_ROGUE'}]
db['characters'] = [dict({'id': m, 'name': m.capitalize(), 'class': c, 'hp': 30, 'base': b}) for m, (b, c) in cast.items()]
db['characters'][0].update(portrait='nell.png', mouth={'picture': 'nell-mouth.png', 'x': MOUTH[0], 'y': MOUTH[1]},
                           eyes={'picture': 'nell-eyes.png', 'x': EYES[0], 'y': EYES[1]})
save('database.json', db)
unit = {'side': 'player', 'deploy': 'join', 'items': ['knife']}
events, steps = [], ['wait 6110', 'press 0x100 4 60', 'wait 100']


def line(on, *seen, **fields):
    """One line of the dialogue. `seen`: the colours that show on the screen once it is read, or none for no picture."""
    events.append(dict(fields, on=on))
    if 'text' not in fields:
        return
    steps.append('wait %d' % (300 if 'background' in fields else 200))  # the picture fades first
    if seen:
        steps.extend(['log SHOT %s%d_%s' % (on, len(events), ''.join(seen)), 'shot'])
    steps.append('press 0x100 4 60')


line('intro', background='views/hall.png', music='BGM_EVT_NORMAL1')
line('intro', speaker='ivo', side='left')
line('intro', 'yellow', text='Once, by the river.')
line('intro', 'yellow', 'magenta', speaker='nell', text='I stand on the far right.', side='far-right')
line('intro', 'yellow', 'magenta', 'red', speaker='nell', text='Now with my eyes closed.', eyes='closed')
line('intro', 'yellow', speaker='ivo', text='She is darker while I speak.')
line('intro', speaker='nell', leave=True)
line('intro', 'yellow', speaker='nell', text='A voice from outside.')
line('intro', 'blue', background='views/night.png', speaker='nell', text='Another place, and still a voice.')
line('intro', 'blue', 'magenta', speaker='nell', text='And here I am.', side='mid-left', mood='smile')
line('intro', 'other', background='s/f94', speaker='ivo', text='A picture of the disc.', side='right')
line('start', 'magenta', speaker='nell', text='The map.', side='left')
line('start', 'magenta', 'red', speaker='nell', text='A balloon can do it too.', side='left', eyes='closed')
steps += ['need 0 40 60000'] + ['press 0x200 4 40'] * 3 + ['wait 60', 'pick 0x800 End', 'wait 500']
line('victory', 'other', speaker='ivo', text='Over.', side='right')
steps += ['wait 100']
line('outro', 'blue', 'magenta', background='views/night.png', music='BGM_EVT_NORMAL2', speaker='nell', text='Good night.', side='center')
steps += ['wait 600', 'quit']

save('chapters/tale.json', {
    'name': 'Tale', 'radiant': {'map': 'flat', 'x': OX, 'y': OY}, 'map': [['bank'] * 10] * 7,
    'units': [dict(unit, id='u_nell', character='nell', x=0, y=0), dict(unit, id='u_ivo', character='ivo', x=0, y=2),
              {'id': 'e_foe', 'character': 'foe', 'side': 'enemy', 'x': 9, 'y': 6, 'items': ['hatchet'], 'ai': 'idle'}],
    'victory': {'kind': 'survive', 'turns': 1}, 'defeat': {'kind': 'unit_lost', 'unit': 'u_nell'}, 'events': events})
save('campaign.json', dict(load('campaign.json'), chapters=['tale'], army=['nell', 'ivo'], flags=[]))
for name in os.listdir(os.path.join(out, 'chapters')):
    if name != 'tale.json':
        os.remove(os.path.join(out, 'chapters', name))
with open(bot, 'w', encoding='utf-8', newline='\n') as f:
    f.write('\n'.join(steps) + '\n')
