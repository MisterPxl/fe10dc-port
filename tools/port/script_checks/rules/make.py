"""Writes a campaign of two chapters for the rules of the mod menu. usage: make.py SAMPLE NEW_CAMPAIGN [lord]
First chapter: Nell and Wren strike an enemy each, who does nothing, Olin shoots one three tiles away, and an armed one stands beside Rory, or with "lord" beside Nell."""
import json
import os
import shutil
import sys

sample, out, *lord = sys.argv[1:]
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


def unit(who, side, x, y, **more):
    return {'id': who, 'character': who, 'side': side, 'x': x, 'y': y, **more}


army = {'nell': ['knife'], 'wren': ['knife'], 'olin': ['bow'], 'rory': []}
db = load('database.json')
db['classes'].append({'id': 'archer', 'name': 'Archer', 'move': 5, 'base': 'JID_ARCHER'})
db['items'].append({'id': 'bow', 'name': 'Long bow', 'uses': 20, 'base': 'IID_IRONLONGBOW'})
db['characters'] = (
    [{'id': m, 'name': m.capitalize(), 'class': 'archer' if m == 'olin' else 'runner', 'hp': 30 if m == 'wren' else 18, 'base': 'PID_LEONARDO' if m == 'olin' else 'PID_EDDIE', **({'ranks': {'bow': 'A'}} if m == 'olin' else {})} for m in army] +
    [{'id': m, 'name': m.capitalize(), 'class': 'warden', 'hp': 40, 'base': 'PID_GOON'} for m in ('post', 'mast', 'buoy', 'killer')])
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['first', 'second'], army=list(army), flags=[])
campaign.pop('rules', None)
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))


def chapter(name, units):
    save('chapters/%s.json' % name, {
        'name': name.capitalize(), 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 10] * 8, 'units': units,
        'victory': {'kind': 'arrive', 'unit': 'nell', 'x': 1, 'y': 0}, 'defeat': {'kind': 'unit_lost', 'unit': 'nell'}, 'events': []})


places = {'nell': (2, 0), 'wren': (2, 2), 'olin': (2, 4), 'rory': (0, 7)}
if lord:
    places.update(nell=places['rory'], rory=places['nell'])
chapter('first', [unit(m, 'player', *places[m], deploy='join', items=army[m]) for m in army] + [
    unit('post', 'enemy', 3, 0, items=[], ai='idle'), unit('mast', 'enemy', 3, 2, items=['hatchet'], ai='idle'), unit('buoy', 'enemy', 5, 4, items=[], ai='idle'),
    unit('killer', 'enemy', 1, 7, items=['hatchet'], ai='hold')])
chapter('second', [unit(m, 'player', *places[m], deploy='forced') for m in army] + [unit('post', 'enemy', 9, 7, items=[], ai='idle')])
