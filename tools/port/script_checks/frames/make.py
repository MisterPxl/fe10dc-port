"""Writes a campaign with black screens and whole pictures, before, on and after its map, and the bot script that reads them.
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


# Pictures with a frame of one colour and a centre of another. When nothing is cut off, look.py finds the four sides.
FRAME, WIDE, TALL, BLUE = (240, 240, 0), (0, 160, 0), (255, 0, 255), (0, 0, 220)


def framed(width, height, centre):
    edge = max(width, height) // 40
    return width, height, lambda x, y: centre if edge <= x < width - edge and edge <= y < height - edge else FRAME


DISC = ['s/f94', 's/fr3', 's/e8h']  # 608 x 760, 1024 x 728 and 1024 x 296
png('cg/full.png', *framed(608, 448, BLUE))
png('cg/wide.png', *framed(960, 320, WIDE))
png('cg/tall.png', *framed(160, 320, TALL))

db = load('database.json')
cast = {'nell': ('PID_EDDIE', 'runner'), 'ivo': ('PID_SOTHE', 'scout'), 'foe': ('PID_GOON', 'warden'), 'who': ('PID_GOON', 'warden')}
db['classes'] += [{'id': 'scout', 'name': 'Scout', 'move': 5, 'base': 'JID_ROGUE'}]
db['characters'] = [dict({'id': m, 'name': m.capitalize(), 'class': c, 'hp': 30, 'base': b}) for m, (b, c) in cast.items()]
db['characters'][-1]['name'] = '??'  # for somebody whom nobody knows yet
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


line('intro', 'black', background='black', music='BGM_EVT_NORMAL1', text='A voice, far away.', wait=400)
line('intro', 'black', text='Nobody stands here, so there is no plate for a name.')
line('intro', 'black', background='black', speaker='who', text='Can you hear me?', wait=400)
line('intro', 'other', speaker='nell', text='Who is there?', side='left')
line('intro', 'full', illustration='cg/full.png', text='The whole picture.', wait=500)
line('intro', 'full', speaker='nell', text='It fills the screen.')
line('intro', 'full', speaker='who', text='Nothing is cut off.')
line('intro', 'full', text='And nobody hides it.')
line('intro', 'wide', illustration='cg/wide.png', text='A wide one.', wait=500)
line('intro', 'tall', illustration='cg/tall.png', text='A tall one.', wait=500)
line('intro', illustration='cg/full.png')  # without a text it stays for a moment
steps += ['wait 100', 'log SHOT silent_full', 'shot', 'wait 250']
for picture in DISC:
    line('intro', 'other', illustration=picture, text='From the disc.', wait=500)
line('intro', 'full', background='cg/full.png', speaker='nell', text='A scene fills its place and cuts.', side='left', wait=500)
steps[-2 - 1] = 'log SHOT cropped_other'
line('start', 'other', speaker='nell', text='The map.', side='left', wait=400)
line('start', 'black', background='black', speaker='who', text='Darkness.', wait=300)
line('start', 'full', illustration='cg/full.png', text='A memory.', wait=300)
steps += ['need 0 40 60000', 'log SHOT map_other', 'shot'] + ['press 0x200 4 40'] * 3 + ['wait 60', 'pick 0x800 End', 'wait 500']
line('victory', 'full', illustration='cg/full.png', speaker='ivo', text='Over.')
steps += ['wait 100']
line('outro', 'black', background='black', text='The end.', wait=600)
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
