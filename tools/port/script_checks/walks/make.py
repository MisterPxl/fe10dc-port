"""Writes a campaign whose units walk in the dialogue, and the bot scripts that play it.
usage: make.py talks|carried|closed|walled SAMPLE NEW_CAMPAIGN SCRIPT_FOLDER"""
import json
import os
import shutil
import sys

mode, sample, out, bots = sys.argv[1:5]
shutil.copytree(sample, out)
OX, OY = 7, 6  # the margin of the flat map


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


weapons = {'nell': ['knife'], 'ivo': ['knife'], 'wren': ['hatchet'], 'chief': ['knife'], 'foe': ['hatchet']}


def member(who, x, y):
    return {'id': 'u_' + who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': x, 'y': y, 'items': weapons.get(who, [])}


def foe(who, x, y, side='enemy', ai='idle'):
    return {'id': 'e_' + who, 'character': who, 'side': side, 'x': x, 'y': y, 'items': weapons.get(who, []), 'ai': ai}


def line(on, speaker, text, side=None, flag=None):
    return dict({'on': on, 'speaker': speaker, 'text': text}, **({'side': side} if side else {}), **({'if': flag} if flag else {}))


def walk(on, *units, **more):
    return dict({'on': on, 'walk': [dict({'unit': u, 'x': x, 'y': y}, **({'leave': True} if leave else {})) for u, x, y, *leave in units]}, **more)


steps = []


def act(x, y, to_x, to_y, *after):
    steps.extend(['cursor %d %d' % (x + OX, y + OY), 'wait 30', 'press 0x100 4 60'])
    if (x, y) != (to_x, to_y):
        steps.append('cursor %d %d' % (to_x + OX, to_y + OY))
    steps.extend(['wait 20', 'press 0x100 4 150', 'shot'])
    steps.extend(after)


def script(name):
    with open(os.path.join(bots, name + '.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('\n'.join(steps) + '\n')
    steps.clear()


def read(pages, pause=250):
    """Waits for each page, takes its picture and goes on."""
    for _ in range(pages):
        steps.extend(['wait %d' % pause, 'shot', 'press 0x100 4 60'])


db = load('database.json')
cast = {'nell': ('PID_EDDIE', 'runner', 30), 'ivo': ('PID_SOTHE', 'scout', 30), 'wren': ('PID_NOYCE', 'axeman', 30),
        'chief': ('PID_ISAIYA', 'runner', 30), 'foe': ('PID_GOON', 'warden', 30), 'guest': ('PID_LAURA', 'healer', 20),
        'loner': ('PID_GOON', 'warden', 30)}
db['classes'] += [{'id': i, 'name': i.capitalize(), 'move': 5, 'base': b}
                  for i, b in (('scout', 'JID_ROGUE'), ('axeman', 'JID_FIGHTER'), ('healer', 'JID_PRIEST_F'))]
db['characters'] = [dict({'id': m, 'name': m.capitalize(), 'class': c, 'hp': hp, 'base': b}, **({'skills': []} if c != 'warden' else {}))
                    for m, (b, c, hp) in cast.items()]
for i in db['items']:
    if i['id'] in ('knife', 'hatchet'):
        i.update(might=1, hit=255)
db['terrain'].append({'id': 'rock', 'name': 'Rock', 'radiant': 'cliff'})
save('database.json', db)



def chapter(name, terrain, units, victory, moments, events, **more):
    save('chapters/%s.json' % name, {
        'name': name.capitalize(), 'radiant': {'map': 'flat', 'x': OX, 'y': OY}, 'map': terrain, 'units': units, 'victory': victory,
        'defeat': {'kind': 'unit_lost', 'unit': 'u_nell'}, 'moments': moments, 'events': events, **more})


NEVER, ALWAYS = {'if': 'never'}, {'unless': 'never'}
start = ['wait 5830', 'drawn 1', 'press 0x100 4 30', 'press 0x100 4 30', 'wait 500']  # the first page waits for a button
control = ['need 0 40 60000'] + ['press 0x200 4 40'] * 3 + ['wait 60']
battle_save = ['drawn 0', 'wait 60', 'cursor 9 14', 'wait 30', 'press 0x100 4 60', 'pick Battle Save', 'wait 200'] + ['press 0x8 4 60', 'press 0x100 4 300'] * 3
for old in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', old))
if mode == 'talks':
    # Column 2 is closed for three rows: from (0, 1) to (5, 1) a unit goes around it, over the tile where Ivo stands.
    terrain = [['bank'] * 12 for _ in range(9)]
    for y in range(3):
        terrain[y][2] = 'rock'
    units = [member('nell', 0, 1), member('ivo', 0, 3), member('wren', 0, 5),
             foe('chief', 9, 1), foe('foe', 9, 3), foe('guest', 9, 5, 'ally'), foe('loner', 9, 7, 'other')]
    moments = [
        {'id': 'dusk', 'on': 'turn', 'turn': 2},
        {'id': 'gate', 'on': 'area', 'x': 1, 'y': 6, 'width': 2, 'height': 2},
        {'id': 'plead', 'on': 'talk', 'unit': 'u_ivo', 'with': 'e_foe'},
        {'id': 'duel', 'on': 'battle', 'unit': 'e_chief'}]
    events = [
        line('start', 'nell', 'START one', 'left'), walk('start', ('u_nell', 5, 1)),
        line('start', 'ivo', 'START two', 'right'), walk('start', ('u_ivo', 5, 3), ('e_foe', 7, 3), ('e_guest', 7, 5), ('e_loner', 7, 8)),
        line('start', 'foe', 'START three'), walk('start', ('u_wren', 5, 5), **NEVER), line('start', 'nell', 'START four', 'left'),
        line('gate', 'wren', 'GATE one', 'left'), walk('gate', ('u_wren', 4, 7), **ALWAYS), line('gate', 'wren', 'GATE two', 'left'),
        line('plead', 'ivo', 'PLEAD one', 'left'), walk('plead', ('e_foe', 9, 3)), line('plead', 'foe', 'PLEAD two', 'right'),
        walk('plead', ('u_ivo', 5, 4)), line('plead', 'ivo', 'PLEAD three', 'left'),
        line('duel', 'chief', 'DUEL one', 'right'), walk('duel', ('e_loner', 9, 7)), line('duel', 'chief', 'DUEL two', 'right'),
        line('dusk', 'guest', 'DUSK one', 'right'), walk('dusk', ('e_guest', 11, 5, True), ('u_wren', 4, 8, True)), line('dusk', 'nell', 'DUSK two', 'left'),
        line('victory', 'nell', 'WON one', 'left'), walk('victory', ('u_nell', 5, 5)), line('victory', 'nell', 'WON two', 'left')]
    chapter('walks', terrain, units, {'kind': 'survive', 'turns': 2}, moments, events)
    # The next chapter: whoever left the map is still in the army.
    chapter('after', [['bank'] * 8] * 5, [{'id': 'u_' + who, 'character': who, 'side': 'player', 'deploy': 'forced', 'x': x, 'y': 0}
                                          for x, who in enumerate(('nell', 'ivo', 'wren'))],
            {'kind': 'survive', 'turns': 2}, [], [walk('start', ('u_wren', 2, 3)), line('start', 'wren', 'AFTER', 'left')])
    chapters = ['walks', 'after']

    steps += start + ['log MARK start', 'shot', 'press 0x100 4 30', 'shot', 'wait 30', 'shot', 'wait 30', 'shot', 'wait 150', 'shot',
                      'press 0x100 4 30', 'shot', 'wait 150', 'shot'] + control + ['dump']
    act(0, 5, 1, 6, 'pick Wait')  # Wren enters the area, and is sent on from there
    read(2)
    steps += ['wait 100', 'dump']
    act(5, 3, 6, 3, 'pick Talk', 'press 0x100 4 60')  # both sides of a talk walk
    read(3)
    # The button that takes a move back: the talk has been, and Ivo stays where it sent him, with his menu open.
    steps += ['wait 100', 'shot', 'press 0x200 4 100', 'press 0x200 4 100', 'shot', 'dump', 'pick Wait', 'wait 60']
    act(5, 1, 8, 1, 'pick Attack', *['press 0x100 4 60'] * 3)
    read(2)
    # That was everybody, so the turn ends by itself.
    steps += ['wait 900', 'log MARK turn 2', 'wait 700']
    steps += ['shot', 'press 0x100 4 30', 'shot', 'wait 150', 'shot', 'press 0x100 4 60', 'wait 60', 'shot', 'dump'] + battle_save + ['log MARK saved', 'dump', 'drawn 1']
    rest = ['pick 0x800 End', 'wait 900']
    steps += rest
    read(2)
    steps += ['wait 300', 'press 0x2 4 60', 'press 0x100 4 90', 'press 0x8 4 60', 'press 0x100 4 400', 'press 0x100 4 200'] + control + ['shot', 'log MARK after', 'dump', 'quit']
    script('talks')
    steps += ['wait 2600', 'log MARK resumed', 'shot', 'dump', 'drawn 1', 'cursor 9 14', 'wait 30', 'press 0x100 4 60'] + rest
    read(2)
    steps += ['wait 100', 'quit']
    script('resumed')
    # PLUS ends the talk at the start of the chapter, before anybody has moved.
    steps += start + ['log MARK skip', 'press 0x10 4 200', 'shot', 'dump', 'quit']
    script('skip')
    # The same while the first unit walks.
    steps += start + ['press 0x100 4 40', 'log MARK skip', 'press 0x10 4 200', 'shot', 'dump', 'quit']
    script('midway')
else:
    # Wren carries Nell. The talk of turn 2 sends both away: Nell stays with Wren, who walks with her and does not leave.
    # The foe is sent out of a corner whose door nobody has opened, and stays. closed and walled do not build.
    units = [member('nell', 0, 1), member('ivo', 0, 3), member('wren', 0, 5), foe('chief', 9, 1), foe('foe', 11, 8)]
    events = [line('dusk', 'ivo', 'DUSK one', 'left'), walk('dusk', ('u_nell', 5, 1)), line('dusk', 'ivo', 'DUSK two', 'left'),
              walk('dusk', ('u_wren', 4, 4, True), ('e_foe', 9, 7)), line('dusk', 'ivo', 'DUSK three', 'left')]
    if mode != 'carried':
        events = [walk('start', ('e_foe', 9, 7) if mode == 'walled' else ('e_chief', 10, 8))]
    terrain = [['bank'] * 12 for _ in range(9)]
    terrain[8][10] = 'rock'
    chapter('carried', terrain, units, {'kind': 'survive', 'turns': 3}, [{'id': 'dusk', 'on': 'turn', 'turn': 2}] if mode == 'carried' else [], events,
            places=[{'kind': 'door', 'x': 11, 'y': 7}])
    chapters = ['carried']
    steps += ['wait 5830'] + control
    act(0, 5, 0, 2, 'pick Rescue', 'press 0x100 4 200')
    steps += ['shot', 'dump', 'drawn 1', 'cursor 9 14', 'wait 30', 'press 0x100 4 60', 'pick 0x800 End', 'wait 900']
    read(3)
    steps += ['wait 100', 'shot', 'dump', 'quit']
    script('carried')
save('campaign.json', dict(load('campaign.json'), chapters=chapters, army=['nell', 'ivo', 'wren'], flags=['never']))
