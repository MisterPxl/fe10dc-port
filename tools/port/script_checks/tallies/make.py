"""Writes a campaign of two chapters where doors set flags, and who comes depends on how many of them are open.
usage: make.py SAMPLE NEW_CAMPAIGN"""
import json
import os
import shutil
import sys

sample, out = sys.argv[1:]
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


def member(who, deploy, x, y, **more):
    return {'id': who, 'character': who, 'side': 'player', 'deploy': deploy, 'x': x, 'y': y, **({'items': []} if deploy == 'join' else {}), **more}


def chapter(name, units, places=()):
    foe = {'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 9, 'y': 6, 'items': ['hatchet'], 'ai': 'idle'}
    save('chapters/%s.json' % name, {
        'name': name.capitalize(), 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 10] * 7, 'units': units + [foe], 'places': list(places),
        'victory': {'kind': 'arrive', 'unit': 'nell', 'x': 1, 'y': 0}, 'defeat': {'kind': 'unit_lost', 'unit': 'nell'}, 'events': []})


army = ['nell', 'rory', 'pia', 'wren', 'olin', 'abel']
db = load('database.json')
db['characters'] = (
    [{'id': m, 'name': m.capitalize(), 'class': 'runner', 'hp': 18, 'base': 'PID_EDDIE', 'skills': ['SID_KEYFREE'] if m in ('rory', 'pia') else []} for m in army + ['few', 'many']] +
    [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'}])
save('database.json', db)
flags = ['door_1', 'door_2', 'door_3']
campaign = load('campaign.json')
campaign.update(chapters=['first', 'second'], army=army, flags=flags)
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))

few, many = {'flags': {'of': flags, 'most': 1}}, {'flags': {'of': flags, 'least': 2}}
ally = lambda who, when: {'id': who, 'character': who, 'side': 'ally', 'x': 5, 'y': 3 if who == 'few' else 4, 'items': [], 'ai': 'idle', 'turn': 2, **when}
# Rory and Pia stand next to a door each; nobody opens the third. Wren comes at turn 2 if Pia's door is open.
# Olin and Abel join at the victory: Olin with two doors open, Abel without.
chapter('first', [
    member('nell', 'join', 0, 0), member('rory', 'join', 0, 2), member('pia', 'join', 0, 4),
    member('wren', 'join', 7, 2, turn=2, **{'if': 'door_2'}), member('olin', 'join', 7, 4, turn=99, **many), member('abel', 'join', 7, 5, turn=99, **few),
    ally('few', few), ally('many', many)],
    [{'kind': 'door', 'x': 1, 'y': 2*i, 'turn': 1, 'set': ['door_%d' % i]} for i in (1, 2, 3)])
chapter('second', [member('nell', 'forced', 0, 4), member('rory', 'forced', 0, 2), member('pia', 'forced', 0, 6), member('wren', 'forced', 2, 4),
                   member('olin', 'forced', 4, 4), member('abel', 'forced', 6, 0)])
