"""Writes a campaign that tries victories and defeats, and the bot script that plays it.
usage: make.py wins|lost|late|limit|ally SAMPLE NEW_CAMPAIGN NEW_BOT_SCRIPT"""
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


def member(who, deploy, x, y, turn=None):
    u = {'id': 'u_' + who, 'character': who, 'side': 'player', 'deploy': deploy, 'x': x, 'y': y}
    if deploy == 'join':
        u['items'] = ['knife']
    if turn:
        u['turn'] = turn
    return u


def foe(who, x, y, ai='idle'):
    return {'id': 'e_' + who, 'character': who, 'side': 'enemy', 'x': x, 'y': y, 'items': ['hatchet'], 'ai': ai}


def chapter(name, units, victory, **defeat):
    save('chapters/%s.json' % name, {
        'name': name.capitalize(), 'radiant': {'map': 'flat', 'x': OX, 'y': OY}, 'map': [['bank'] * 10] * 7, 'units': units,
        'victory': victory, 'defeat': dict({'kind': 'unit_lost', 'unit': 'u_nell'}, **defeat),
        'events': [{'on': 'victory', 'speaker': 'nell', 'text': 'Done.'}, {'on': 'defeat', 'speaker': 'nell', 'text': 'Lost.'}]})
    chapters.append(name)


chapters, steps = [], ['wait 5830', 'need 0 40 60000']
CLOSE = ['press 0x200 4 40'] * 3 + ['wait 120']  # the goals of the chapter, on screen since it started


def act(x, y, to_x, to_y, entry):
    steps.extend(['cursor %d %d' % (x + OX, y + OY), 'wait 30', 'press 0x100 4 60'])
    if (x, y) != (to_x, to_y):
        steps.append('cursor %d %d' % (to_x + OX, to_y + OY))
    steps.extend(['wait 20', 'press 0x100 4 150', 'shot', 'pick ' + entry])
    if entry == 'Attack':
        steps.extend(['press 0x100 4 60'] * 3 + ['wait 900'])


def onward():
    """From the text of the victory to the next map, without a save."""
    steps.extend(['press 0x100 4 400'] * 2 + ['press 0x2 4 60', 'press 0x100 4 90', 'press 0x8 4 60', 'press 0x100 4 400', 'press 0x100 4 200',
                  'need 1 40 6000', 'need 0 40 2500', 'shot'] + CLOSE)


db = load('database.json')
db['characters'] = (
    [{'id': m, 'name': m.capitalize(), 'class': 'runner', 'hp': 1 if m == 'ivo' else 18, 'base': 'PID_EDDIE', 'skills': []} for m in ('nell', 'ivo', 'wren', 'rory')] +
    [{'id': m, 'name': m.capitalize(), 'class': 'warden', 'hp': 8, 'base': 'PID_GOON'} for m in ('chief', 'foe')])
for i in db['items']:
    if i['id'] in ('knife', 'hatchet'):
        i.update(might=60, hit=255)
save('database.json', db)

goal = {'x': 1, 'y': 0}
if mode == 'wins':
    # The chief falls while his soldier still stands.
    chapter('chief', [member('nell', 'join', 0, 0), member('ivo', 'join', 0, 2), member('wren', 'join', 0, 4), member('rory', 'join', 0, 6), foe('chief', 2, 0), foe('foe', 9, 6)],
            {'kind': 'boss', 'unit': 'e_chief'}, others=['u_ivo', 'u_wren', 'u_rory'], turns=5)
    steps += ['shot'] + CLOSE + ['press 0x10 4 90', 'press 0x100 4 90', 'shot'] + ['press 0x200 4 90'] * 2 + ['rnglow 1']  # Victory Terms
    act(0, 0, 1, 0, 'Attack')
    onward()
    # Two turns, then the third one starts.
    chapter('hold', [member('nell', 'forced', 0, 0), member('ivo', 'forced', 0, 2), foe('foe', 9, 6)],
            {'kind': 'survive', 'turns': 2}, others=['u_ivo'], turns=3)
    steps += ['pick 0x800 End', 'wait 900', 'shot', 'pick 0x800 End', 'wait 900', 'shot']
    onward()
    # Ivo leaves first and nothing ends. Nell leaves last, Wren stays behind.
    chapter('leave', [member('nell', 'forced', 0, 0), member('ivo', 'forced', 0, 2), member('wren', 'forced', 0, 4), foe('foe', 9, 6)],
            dict(goal, kind='escape', unit='u_nell'), others=['u_ivo', 'u_wren'])
    act(0, 2, 1, 0, 'Escape')
    steps += ['press 0x8 4 60', 'press 0x100 4 300', 'shot']
    act(0, 0, 1, 0, 'Escape')
    steps += ['press 0x8 4 60', 'press 0x100 4 300', 'shot']
    onward()
    # Everybody is back.
    chapter('back', [member('nell', 'forced', 0, 0), member('ivo', 'forced', 0, 2), member('wren', 'forced', 0, 4), foe('foe', 9, 6)],
            dict(goal, kind='arrive', unit='u_nell'))
    steps += ['wait 100', 'shot']
else:
    # Ivo has 1 HP and dies in the first enemy phase, or as soon as he comes at turn 2, unless the chapter ends by its limit.
    lost = mode != 'limit'
    ivo = member('ivo', 'join', 8, 6, 2 if mode == 'late' else None)
    if mode == 'ally': # not the player's
        ivo = {'id': 'u_ivo', 'character': 'ivo', 'side': 'ally', 'x': 8, 'y': 6, 'items': [], 'ai': 'idle'}
    chapter('watch', [member('nell', 'join', 0, 0), ivo, foe('foe', 9, 6, 'hold' if lost else 'idle')],
            {'kind': 'survive', 'turns': 9} if lost else {'kind': 'rout'}, **({'others': ['u_ivo']} if lost else {'turns': 2}))
    steps += ['shot'] + CLOSE
    for _ in range(1 if mode in ('lost', 'ally') else 2):
        steps += ['pick 0x800 End', 'wait 1500', 'shot']
    steps += ['press 0x100 4 300', 'shot']
steps.append('quit')
save('campaign.json', dict(load('campaign.json'), chapters=chapters, army=['nell', 'ivo', 'wren', 'rory'] if mode == 'wins' else ['nell'] if mode == 'ally' else ['nell', 'ivo'], flags=[]))
for name in os.listdir(os.path.join(out, 'chapters')):
    if name[:-5] not in chapters:
        os.remove(os.path.join(out, 'chapters', name))
with open(bot, 'w', encoding='utf-8', newline='\n') as f:
    f.write('\n'.join(steps) + '\n')
