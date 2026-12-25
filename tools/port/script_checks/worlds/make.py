"""Writes a campaign with scenes on world maps, before and after its map, and the bot script that reads them.
usage: make.py SAMPLE NEW_CAMPAIGN NEW_BOT_SCRIPT"""
import json
import os
import shutil
import struct
import sys
import zlib

sample, out, bot = sys.argv[1:4]
shutil.copytree(sample, out)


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
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 2, 0, 0, 0)) +
                chunk(b'IDAT', zlib.compress(rows)) + chunk(b'IEND', b''))


# A sea with two towns, squares of 24 pixels in colours that no map of the disc has.
# White between them lies under the routes: look.py looks for these there.
SEA, YELLOW, MAGENTA, BLUE, WHITE = (60, 90, 90), (240, 240, 0), (255, 0, 255), (0, 0, 220), (255, 255, 255)
WEST, EAST = (120, 60), (380, 100)
near = lambda x, y, town: abs(x - town[0]) < 12 and abs(y - town[1]) < 12
png('maps/sea.png', 480, 320, lambda x, y: YELLOW if near(x, y, WEST) else MAGENTA if near(x, y, EAST) else WHITE if 170 <= x < 330 and y < 130 else SEA)
png('maps/night.png', 240, 160, lambda x, y: BLUE)

db = load('database.json')
cast = {'nell': ('PID_EDDIE', 'runner'), 'ivo': ('PID_SOTHE', 'scout'), 'foe': ('PID_GOON', 'warden')}
db['classes'] += [{'id': 'scout', 'name': 'Scout', 'move': 5, 'base': 'JID_ROGUE'}]
db['characters'] = [dict({'id': m, 'name': m.capitalize(), 'class': c, 'hp': 30, 'base': b}) for m, (b, c) in cast.items()]
save('database.json', db)
unit = {'side': 'player', 'deploy': 'join', 'items': ['knife']}
events, steps = [], ['wait 6110', 'press 0x100 4 60', 'wait 100']


def line(on, *seen, wait=200, **fields):
    """One line of the dialogue. `seen`: the colours that show on the screen once it is read, or none for no picture."""
    events.append(dict(fields, on=on))
    if 'text' not in fields:
        return
    steps.append('wait %d' % wait)
    if seen:
        steps.extend(['log SHOT %s%d_%s' % (on, len(events), ''.join(seen)), 'shot'])
    steps.append('press 0x100 4 60')


at = lambda town, **more: dict(more, x=town[0], y=town[1])
line('intro', 'yellow', 'magenta', map='maps/sea.png', music='BGM_EVT_NORMAL1', text='Two towns by the sea.', wait=400)
line('intro', 'yellow', 'magenta', marks=[at(WEST, color='red'), at(EAST, color='blue')], text='One in the west, one in the east.')
line('intro', 'yellow', view=at(WEST, height=130), text='This is the west.', wait=400)
line('intro', 'yellow', speaker='nell', text='I live here.', side='left')
line('intro', 'magenta', view=at(EAST, height=130), marks=[], speaker='ivo', text='And I live there.', side='right', wait=400)
line('intro', view={'x': 240, 'y': 160, 'height': 270})
line('intro', 'yellow', 'magenta', route={'points': [at(WEST), {'x': 250, 'y': 60}, at(EAST)], 'color': 'blue'}, speaker='nell',
     text='I am on my way.', wait=600)
line('intro', speaker='ivo', leave=True)
line('intro', 'yellow', 'magenta', route={'points': [at(EAST), at(WEST)], 'color': 'red'}, marks=[at(EAST, color='green')],
     text='He goes to meet her.', wait=500)
line('intro', 'blue', background='maps/night.png', speaker='nell', text='Then the night came.', side='center', wait=500)
line('intro', 'other', map='tellius', view={'x': 512, 'y': 380, 'height': 760}, marks=[{'x': 340, 'y': 190, 'color': 'yellow'}],
     text='The map of the disc.', wait=500)
line('start', 'other', speaker='nell', text='The map.', side='left', wait=400)
steps += ['need 0 40 60000'] + ['press 0x200 4 40'] * 3 + ['wait 60', 'pick 0x800 End', 'wait 500']
line('victory', 'other', speaker='ivo', text='Over.', side='right')
steps += ['wait 100']
line('outro', 'blue', map='maps/night.png', speaker='nell', text='Good night.', side='center', wait=600)
steps += ['wait 600', 'quit']

save('chapters/tale.json', {
    'name': 'Tale', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 10] * 7,
    'units': [dict(unit, id='u_nell', character='nell', x=0, y=0), dict(unit, id='u_ivo', character='ivo', x=0, y=2),
              {'id': 'e_foe', 'character': 'foe', 'side': 'enemy', 'x': 9, 'y': 6, 'items': ['hatchet'], 'ai': 'idle'}],
    'victory': {'kind': 'survive', 'turns': 1}, 'defeat': {'kind': 'unit_lost', 'unit': 'u_nell'}, 'events': events})
save('campaign.json', dict(load('campaign.json'), chapters=['tale'], army=['nell', 'ivo'], flags=[]))
for name in os.listdir(os.path.join(out, 'chapters')):
    if name != 'tale.json':
        os.remove(os.path.join(out, 'chapters', name))
with open(bot, 'w', encoding='utf-8', newline='\n') as f:
    f.write('\n'.join(steps) + '\n')
