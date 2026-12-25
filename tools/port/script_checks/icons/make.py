"""Writes a campaign with pictures of its own for two items, and the bot script that shows them: in the panel of the map,
the unit window and the list of items.
usage: make.py SAMPLE NEW_CAMPAIGN NEW_BOT_SCRIPT"""
import json
import os
import shutil
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'formats'))
import tpl

sample, out, bot = sys.argv[1:4]
shutil.copytree(sample, out)
OX, OY = 7, 6  # the margin of the flat map


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


def draw(name, side, pixel):
    path = os.path.join(out, 'art', *name.split('/'))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    tpl.write_png(path, side, side, b''.join(bytes(pixel(x, y)) for y in range(side) for x in range(side)))


# One of the size of a cell: a magenta frame around green, with clear corners. A larger one with far more colours than the
# sheet has left: a gradient over cyan.
def knife(x, y):
    if min(x, 23 - x) + min(y, 23 - y) < 4:
        return 0, 0, 0, 0
    return (0, 200, 0, 255) if 6 <= x < 18 and 6 <= y < 18 else (255, 0, 255, 255)


draw('knife.png', 24, knife)
draw('icons/lamp.png', 96, lambda x, y: (0, 230, 230, 255) if y >= 40 else (x * 255 // 95, y * 255 // 39, 255 - x * 255 // 95, 255))

db = load('database.json')
by_id = {i['id']: i for i in db['items']}
by_id['knife']['icon'] = 'knife.png'
by_id['lamp']['icon'] = 'icons/lamp.png'
db['items'].append(dict(by_id['lamp'], id='torch', name='Torch'))  # the same picture for two
save('database.json', db)
unit = {'side': 'player', 'deploy': 'join'}
save('chapters/icons.json', {
    'name': 'Icons', 'radiant': {'map': 'flat', 'x': OX, 'y': OY}, 'map': [['bank'] * 10] * 7,
    'units': [dict(unit, id='u_nell', character='nell', x=0, y=0, items=['knife', 'lamp']),
              dict(unit, id='u_ivo', character='ivo', x=0, y=2, items=['torch']),
              {'id': 'e_watch', 'character': 'watch', 'side': 'enemy', 'x': 9, 'y': 6, 'items': ['hatchet'], 'ai': 'idle'}],
    'victory': {'kind': 'survive', 'turns': 1}, 'defeat': {'kind': 'unit_lost', 'unit': 'u_nell'}, 'events': []})
save('campaign.json', dict(load('campaign.json'), chapters=['icons'], army=['nell', 'ivo'], flags=[]))
for name in os.listdir(os.path.join(out, 'chapters')):
    if name != 'icons.json':
        os.remove(os.path.join(out, 'chapters', name))

STATUS, BACK = 'press 0x600 4 200', 'press 0x200 4 150'
steps = ['wait 7200', 'press 0x200 4 60', 'cursor %d %d' % (OX, OY), 'wait 200', 'log SHOT panel_knife', 'shot']
for name, x, y in ('both', 0, 0), ('lamp', 0, 2), ('disc', 9, 6):
    steps += ['cursor %d %d' % (x + OX, y + OY), 'wait 90', STATUS, 'log SHOT status_' + name, 'shot', BACK]
steps += ['cursor %d %d' % (OX, OY), 'wait 30', 'press 0x100 4 60', 'press 0x100 4 150', 'pick Items', 'wait 60',
          'log SHOT items_both', 'shot', 'wait 10', 'quit']
with open(bot, 'w', encoding='utf-8', newline='\n') as f:
    f.write('\n'.join(steps) + '\n')
