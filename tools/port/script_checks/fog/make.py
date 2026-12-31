"""Writes a campaign of two chapters with fog of war: from the start in the first, from turn 2 in the second.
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


def unit(who, side, x, y, items=(), **more):
    return {'id': who, 'character': who, 'side': side, 'x': x, 'y': y, 'items': list(items), **more}


db = load('database.json')
# A Myrmidon sees 3 tiles on the disc.
db['classes'] += [{'id': 'scout', 'name': 'Scout', 'move': 5, 'base': 'JID_BLADE', 'sight': 8},
                  {'id': 'mole', 'name': 'Mole', 'move': 5, 'base': 'JID_BLADE', 'sight': 0},
                  {'id': 'healer', 'name': 'Healer', 'move': 5, 'base': 'JID_PRIEST_F', 'ranks': {'staff': 'S'}, 'skills': [], 'sight': 3}]
jobs = {'nell': 'runner', 'scout': 'scout', 'mole': 'mole', 'healer': 'healer'}
db['characters'] = (
    [{'id': who, 'name': who.capitalize(), 'class': job, 'hp': 20, 'base': 'PID_LAURA' if job == 'healer' else 'PID_EDDIE', 'skills': []} for who, job in jobs.items()] +
    [{'id': who, 'name': who.capitalize(), 'class': 'warden', 'hp': 30, 'base': 'PID_GOON', 'stats': {'str': 0}} for who in ('near', 'far')])
db['items'] += [{'id': 'torch', 'name': 'Torch', 'uses': 3, 'base': 'IID_JACKLIGHT'}, {'id': 'beacon', 'name': 'Beacon', 'uses': 10, 'base': 'IID_TORCH'}]
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['dark', 'dusk'], army=list(jobs), flags=[])
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))


def chapter(name, fog, victory, units):
    save('chapters/%s.json' % name, {
        'name': name.capitalize(), 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'fog': {'turn': fog}, 'map': [['bank'] * 26] * 18, 'units': units,
        'victory': victory, 'defeat': {'kind': 'unit_lost', 'unit': 'nell'}, 'events': []})


# Far apart, so that nobody sees for another one.
foes = [unit('near', 'enemy', 3, 0, ['hatchet'], ai='idle'), unit('far', 'enemy', 4, 0, ['hatchet'], ai='idle')]
chapter('dark', 1, {'kind': 'survive', 'turns': 1}, [
    unit('nell', 'player', 0, 0, ['knife', 'torch'], deploy='join'), unit('scout', 'player', 25, 0, ['knife'], deploy='join'),
    unit('mole', 'player', 0, 17, ['knife'], deploy='join'), unit('healer', 'player', 25, 17, ['beacon'], deploy='join')] + foes)
forced = lambda who, x, y: {'id': who, 'character': who, 'side': 'player', 'deploy': 'forced', 'x': x, 'y': y}
chapter('dusk', 2, {'kind': 'survive', 'turns': 9}, [forced('nell', 0, 0), forced('scout', 25, 0), forced('mole', 0, 17), forced('healer', 25, 17)] + foes)
