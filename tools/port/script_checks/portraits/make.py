"""Writes a campaign with pictures of its own for two characters, and the bot script that shows them: in balloons, on the
map and in the unit window.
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


def png(name, width, height, kind, rows, extra=b''):
    path = os.path.join(out, 'art', *name.split('/'))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, kind, 0, 0, 0)) + extra +
                chunk(b'IDAT', zlib.compress(b''.join(b'\0' + r for r in rows))) + chunk(b'IEND', b''))


# Heads that no disc has. A small one with a palette, 96 x 80: magenta, a green face, black eyes. One of the full size:
# a cyan face with an orange band across, and a soft edge.
def small(x, y):
    dx, dy = x - 48, y - 40
    if dx * dx + dy * dy > 38 * 38:
        return 0
    if abs(abs(dx) - 14) < 4 and abs(dy + 6) < 4:
        return 3
    return 2 if dx * dx + dy * dy < 28 * 28 else 1


def large(x, y):
    far = ((x - 96) ** 2 + (y - 70) ** 2) ** .5
    return bytes((255, 128, 0) if abs(y - 50) < 10 else (0, 230, 230)) + bytes([max(0, min(255, int((58 - far) * 64)))])


png('nell.png', 96, 80, 3, [bytes(small(x, y) for x in range(96)) for y in range(80)],
    chunk(b'PLTE', bytes((0, 0, 0, 255, 0, 255, 0, 200, 0, 0, 0, 0))) + chunk(b'tRNS', b'\0'))
png('faces/ivo.png', 192, 128, 6, [b''.join(large(x, y) for x in range(192)) for y in range(128)])

db = load('database.json')
cast = {'nell': ('PID_EDDIE', 'runner'), 'ivo': ('PID_SOTHE', 'scout'), 'foe': ('PID_GOON', 'warden')}
db['classes'] += [{'id': 'scout', 'name': 'Scout', 'move': 5, 'base': 'JID_ROGUE'}]
db['characters'] = [dict({'id': m, 'name': m.capitalize(), 'class': c, 'hp': 30, 'base': b}) for m, (b, c) in cast.items()]
db['characters'][0]['portrait'] = 'nell.png'
db['characters'][1]['portrait'] = 'faces/ivo.png'
save('database.json', db)
unit = {'side': 'player', 'deploy': 'join', 'items': ['knife']}
save('chapters/faces.json', {
    'name': 'Faces', 'radiant': {'map': 'flat', 'x': OX, 'y': OY}, 'map': [['bank'] * 10] * 7,
    'units': [dict(unit, id='u_nell', character='nell', x=0, y=0), dict(unit, id='u_ivo', character='ivo', x=0, y=2),
              {'id': 'e_foe', 'character': 'foe', 'side': 'enemy', 'x': 9, 'y': 6, 'items': ['hatchet'], 'ai': 'idle'}],
    'victory': {'kind': 'survive', 'turns': 1}, 'defeat': {'kind': 'unit_lost', 'unit': 'u_nell'},
    'events': [{'on': 'start', 'speaker': 'nell', 'text': 'My own face.', 'side': 'left'},
               {'on': 'start', 'speaker': 'ivo', 'text': 'Mine too.', 'side': 'right'},
               {'on': 'start', 'speaker': 'foe', 'text': 'An axe.', 'side': 'left'}]})
save('campaign.json', dict(load('campaign.json'), chapters=['faces'], army=['nell', 'ivo'], flags=[]))
for name in os.listdir(os.path.join(out, 'chapters')):
    if name != 'faces.json':
        os.remove(os.path.join(out, 'chapters', name))

CONFIRM, STATUS = 'press 0x100 4 200', 'press 0x600 4 200'
steps = ['wait 6600', CONFIRM, 'wait 150', 'log SHOT nell', 'shot', CONFIRM, 'log SHOT ivo', 'shot', CONFIRM, 'log SHOT foe', 'shot', CONFIRM, 'press 0x200 4 60']
for name, y in ('nell', 0), ('ivo', 2):
    steps += ['cursor %d %d' % (OX, y + OY), 'wait 90', 'log SHOT panel_' + name, 'shot', STATUS, 'log SHOT status_' + name, 'shot',
              'press 0x200 4 150']
steps += ['quit']
with open(bot, 'w', encoding='utf-8', newline='\n') as f:
    f.write('\n'.join(steps) + '\n')
