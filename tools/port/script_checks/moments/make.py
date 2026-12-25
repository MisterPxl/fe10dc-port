"""Writes a campaign that tries the moments of the dialogue and the portraits, and the bot script that plays it.
usage: make.py talks|fights|struck|falls|lost SAMPLE NEW_CAMPAIGN NEW_BOT_SCRIPT"""
import json
import os
import shutil
import sys

mode, sample, out, bot = sys.argv[1:5]
shutil.copytree(sample, out)
OX, OY = 7, 6  # the margin of the flat map


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


weapons = {'nell': ['knife'], 'wren': ['hatchet'], 'chief': ['knife'], 'foe': ['hatchet']}


def member(who, x, y):
    return {'id': 'u_' + who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': x, 'y': y, 'items': weapons.get(who, [])}


def foe(who, x, y, side='enemy', ai='idle'):
    return {'id': 'e_' + who, 'character': who, 'side': side, 'x': x, 'y': y, 'items': weapons.get(who, []), 'ai': ai}


def line(on, speaker, text, side=None, flag=None):
    return dict({'on': on, 'speaker': speaker, 'text': text}, **({'side': side} if side else {}), **({'if': flag} if flag else {}))


steps = ['wait 5830', 'need 0 40 60000'] + ['press 0x200 4 40'] * 3 + ['wait 120', 'shot']


def act(x, y, to_x, to_y, *after):
    steps.extend(['cursor %d %d' % (x + OX, y + OY), 'wait 30', 'press 0x100 4 60'])
    if (x, y) != (to_x, to_y):
        steps.append('cursor %d %d' % (to_x + OX, to_y + OY))
    steps.extend(['wait 20', 'press 0x100 4 150', 'shot'])
    steps.extend(after)


def read(pages, pause=250):
    """Waits for each page, takes its picture and goes on."""
    for _ in range(pages):
        steps.extend(['wait %d' % pause, 'shot', 'press 0x100 4 60'])


def stay():
    """After a talk the unit may still act."""
    steps.extend(['wait 150', 'shot', 'pick Wait', 'wait 60'])


db = load('database.json')
# Persons of the disc with a portrait of their own, each with the class it has there.
cast = {'nell': ('PID_EDDIE', 'runner', 30), 'ivo': ('PID_SOTHE', 'scout', 30), 'wren': ('PID_NOYCE', 'axeman', 30),
        'chief': ('PID_ISAIYA', 'runner', 30), 'foe': ('PID_GOON', 'warden', 30), 'guest': ('PID_LAURA', 'healer', 20)}
db['classes'] += [{'id': i, 'name': i.capitalize(), 'move': 5, 'base': b}
                  for i, b in (('scout', 'JID_ROGUE'), ('axeman', 'JID_FIGHTER'), ('healer', 'JID_PRIEST_F'))]
db['characters'] = [dict({'id': m, 'name': m.capitalize(), 'class': c, 'hp': hp, 'base': b}, **({'skills': []} if c != 'warden' else {}))
                    for m, (b, c, hp) in cast.items()]
for i in db['items']:
    if i['id'] in ('knife', 'hatchet'):
        i.update(might=1, hit=255)
knife = next(i for i in db['items'] if i['id'] == 'knife')
hatchet = next(i for i in db['items'] if i['id'] == 'hatchet')
if mode == 'falls':
    db['items'].append(dict(hatchet, id='maul', name='Maul', might=60))
    weapons['wren'] = ['maul']
elif mode == 'lost':
    db['items'].append(dict(knife, id='maul', name='Maul', might=60))
save('database.json', db)

long = ('This one is long enough for two balloons: it goes on about the river, the bridge, the mill and the road, '
        'then about the weather, and it stops here.')
if mode == 'talks':
    units = [foe('foe', 3, 0), foe('guest', 2, 2, 'ally')]
    moments = [
        {'id': 'dusk', 'on': 'turn', 'turn': 2},
        {'id': 'gate', 'on': 'area', 'x': 1, 'y': 5, 'width': 2, 'height': 2},
        {'id': 'plead', 'on': 'talk', 'unit': 'u_nell', 'with': 'e_foe'},
        {'id': 'greet', 'on': 'talk', 'unit': 'u_ivo', 'with': 'e_guest'},
        {'id': 'pals', 'on': 'talk', 'unit': 'u_nell', 'with': 'u_ivo'}]
    events = [
        line('start', 'nell', 'START one', 'left'), line('start', 'ivo', 'START two', 'right'),
        line('dusk', 'nell', 'DUSK one', 'left'), line('dusk', 'ivo', long, 'right'), line('dusk', 'ivo', 'DUSK same balloon', 'right'),
        line('dusk', 'wren', 'DUSK takes the left side', 'left'), line('dusk', 'ivo', 'DUSK changes side', 'left'),
        line('dusk', 'nell', 'DUSK never', 'left', 'never'), line('dusk', 'wren', 'DUSK plain window'),
        line('gate', 'wren', 'GATE', 'right'),
        line('plead', 'nell', 'PLEAD', 'left'), line('plead', 'foe', 'PLEAD no', 'right'),
        line('greet', 'ivo', 'GREET', 'left'), line('greet', 'guest', 'GREET back', 'right'),
        line('pals', 'ivo', 'PALS', 'left'), line('victory', 'nell', 'WON', 'left')]
    # Turn 1. Wren enters the area, Ivo talks to the guest, Nell to the enemy. Then nobody is left and the turn ends.
    act(0, 4, 1, 5, 'pick Wait')
    read(1)
    act(0, 2, 1, 2, 'pick Talk', 'press 0x100 4 60')
    read(2)
    stay()
    act(0, 0, 2, 0, 'pick Talk', 'press 0x100 4 60')
    read(2)
    stay()
    steps += ['wait 300']
    # Turn 2: the lines of a turn. Then Wren is still in the area, and Ivo starts the talk that names Nell first.
    read(7)
    steps += ['wait 200', 'log MARK quiet']
    act(1, 5, 2, 5, 'pick Wait')
    steps += ['wait 200', 'shot', 'log MARK loud']
    act(1, 2, 2, 1, 'pick Talk', 'press 0x100 4 60')
    read(1)
    stay()
    steps += ['pick 0x800 End', 'wait 500']
elif mode == 'falls':
    # Nell only hurts the chief, who says nothing. Wren kills the foe, who leaves a lamp, and then the chief, whose loss is the victory.
    units = [dict(foe('chief', 2, 2)), dict(foe('foe', 3, 5), items=['hatchet', 'lamp'], drop='lamp')]
    moments = [{'id': 'foe_falls', 'on': 'death', 'unit': 'e_foe'}, {'id': 'chief_falls', 'on': 'death', 'unit': 'e_chief'}]
    events = [line('foe_falls', 'foe', 'FOE falls', 'right'), line('foe_falls', 'wren', 'FOE never', 'left', 'never'), line('foe_falls', 'wren', 'FOE answer', 'left'),
              line('chief_falls', 'chief', 'CHIEF falls', 'right'), line('victory', 'nell', 'WON', 'left')]
    attack = ['pick Attack'] + ['press 0x100 4 60'] * 3
    act(0, 0, 1, 2, *attack)
    steps += ['wait 900', 'shot', 'log MARK hurt']
    act(0, 4, 2, 5, *attack)
    read(2, 700)
    steps += ['wait 300', 'shot', 'press 0x100 4 60', 'wait 200', 'log MARK items', 'dump', 'pick 0x800 End', 'wait 700']
    act(2, 5, 2, 3, *attack)
    read(1, 700)
    steps += ['wait 900']
elif mode == 'lost':
    # The chief kills Nell in his phase: her words, then those of the defeat.
    units = [dict(foe('chief', 1, 0, ai='hold'), items=['maul'])]
    moments = [{'id': 'nell_falls', 'on': 'death', 'unit': 'u_nell'}]
    events = [line('nell_falls', 'nell', 'NELL falls', 'left'), line('defeat', 'ivo', 'LOST', 'right')]
    steps += ['cursor %d %d' % (4 + OX, 3 + OY), 'wait 30', 'pick 0x800 End', 'wait 300']
    read(2, 700)
elif mode == 'struck':
    # The chief attacks, from his tile: his words come first all the same.
    units = [foe('chief', 1, 0, ai='hold')]
    moments = [{'id': 'duel', 'on': 'battle', 'unit': 'e_chief', 'with': 'u_nell'}]
    events = [line('duel', 'chief', 'DUEL', 'right'), line('victory', 'nell', 'WON', 'left')]
    away = ['cursor %d %d' % (4 + OX, 3 + OY), 'wait 30']  # an empty tile with others around, for the map menu
    steps += away + ['pick 0x800 End', 'wait 300']
    read(1)
    steps += ['wait 900'] + away + ['pick 0x800 End', 'wait 1500']
else:
    # The chief has words for Nell, and others for anybody else.
    units = [foe('chief', 2, 2)]
    moments = [{'id': 'taunt', 'on': 'battle', 'unit': 'e_chief'}, {'id': 'duel', 'on': 'battle', 'unit': 'e_chief', 'with': 'u_nell'}]
    events = [line('taunt', 'chief', 'TAUNT', 'right'), line('duel', 'chief', 'DUEL', 'right'), line('duel', 'nell', 'DUEL back', 'left'),
              line('victory', 'nell', 'WON', 'left')]
    attack = ['pick Attack'] + ['press 0x100 4 60'] * 3
    act(0, 0, 1, 2, *attack)
    read(2)
    steps += ['wait 700', 'shot', 'log MARK others']
    act(0, 4, 2, 3, *attack)
    read(1)
    steps += ['wait 700', 'shot', 'pick 0x800 End', 'wait 500', 'log MARK again']
    act(1, 2, 1, 2, *attack)
    steps += ['wait 700', 'shot']
    act(2, 3, 2, 3, *attack)
    steps += ['wait 700', 'shot', 'pick 0x800 End', 'wait 500']
steps += ['shot', 'press 0x100 4 400', 'press 0x100 4 400', 'shot', 'quit']
save('chapters/moments.json', {
    'name': 'Moments', 'radiant': {'map': 'flat', 'x': OX, 'y': OY}, 'map': [['bank'] * 10] * 7,
    'units': [member('nell', 0, 0), member('ivo', 0, 2 if mode == 'talks' else 6), member('wren', 0, 4)] + units,
    'victory': {'kind': 'boss', 'unit': 'e_chief'} if mode == 'falls' else {'kind': 'survive', 'turns': 2}, 'defeat': {'kind': 'unit_lost', 'unit': 'u_nell'}, 'moments': moments, 'events': events})

save('campaign.json', dict(load('campaign.json'), chapters=['moments'], army=['nell', 'ivo', 'wren'], flags=['never']))
for name in os.listdir(os.path.join(out, 'chapters')):
    if name != 'moments.json':
        os.remove(os.path.join(out, 'chapters', name))
with open(bot, 'w', encoding='utf-8', newline='\n') as f:
    f.write('\n'.join(steps) + '\n')
