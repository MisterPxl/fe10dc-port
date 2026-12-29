"""Writes a campaign of two chapters where visits bring units.
usage: make.py SAMPLE NEW_CAMPAIGN"""
import json
import os
import shutil
import sys

sample, out = sys.argv[1:3]
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


def member(who, deploy, x, y, turn=None, items=None):
    u = {'id': who or 'place_%d_%d' % (x, y), 'side': 'player', 'deploy': deploy, 'x': x, 'y': y}
    if who:
        u['character'] = who
    if deploy == 'join':
        u['items'] = items or []
    if turn:
        u['turn'] = turn
    return u


def visit(who, x, y, **more):
    return {'kind': 'visit', 'x': x, 'y': y, 'speaker': who, 'text': 'Take me with you.', 'unit': who, **more}


def greeting(who):
    return {'on': 'met_' + who, 'speaker': who, 'text': 'I am %s.' % who.capitalize(), 'side': 'left'}


def chapter(name, units, places=(), met=()):
    foe = {'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 9, 'y': 6, 'items': ['hatchet'], 'ai': 'idle'}
    save('chapters/%s.json' % name, {
        'name': name.capitalize(), 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 10] * 7, 'units': units + [foe],
        'places': list(places), 'victory': {'kind': 'arrive', 'unit': 'nell', 'x': 1, 'y': 0}, 'defeat': {'kind': 'unit_lost', 'unit': 'nell'},
        'moments': [{'id': 'met_' + who, 'on': 'arrival', 'unit': who} for who in met],
        'events': [{'on': 'victory', 'speaker': 'nell', 'text': 'Done.'}] + [greeting(who) for who in met]})


army = ['nell', 'rory', 'pia', 'ivo', 'wren', 'dana', 'mara', 'tess', 'olin', 'abel']
db = load('database.json')
db['characters'] = (
    [{'id': m, 'name': m.capitalize(), 'class': 'runner', 'hp': 18, 'base': 'PID_EDDIE', 'skills': []} for m in army] +
    [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'}])
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['first', 'second'], army=army, flags=[])
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))

# Nell visits Ivo, whose tile she stands on. Pia visits Dana, who would come by herself at turn 2. Nobody visits Wren, who comes at turn 2, nor
# Mara, Tess, Olin and Abel: Olin has a turn and Abel's visit says later, so they join at the victory, and the two others never do.
chapter('first', [
    member('nell', 'join', 0, 0), member('rory', 'join', 0, 2), member('pia', 'join', 0, 6), member('ivo', 'join', 3, 0, None, ['lamp']),
    member('wren', 'join', 0, 4, 2), member('dana', 'join', 4, 6, 2), member('mara', 'join', 7, 0), member('tess', 'join', 7, 2),
    member('olin', 'join', 7, 4, 9), member('abel', 'join', 7, 6)],
    [visit('ivo', 3, 0), visit('wren', 2, 2), visit('dana', 2, 6), visit('mara', 9, 0), visit('tess', 9, 1), visit('olin', 9, 2), visit('abel', 9, 3, later=True)],
    ['ivo', 'dana', 'wren', 'olin', 'abel'])
# Mara and Tess must stand here, but are not in the army.
chapter('second', [member('nell', 'forced', 0, 4), member('mara', 'forced', 2, 4), member('olin', 'forced', 4, 4),
                   member('tess', 'forced', 6, 4, 2), member('abel', 'forced', 6, 0), member(None, 'free', 0, 0)])
