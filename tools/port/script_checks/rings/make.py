"""Writes a campaign of one chapter: in each lane somebody who sings, with an item that raises a number, a fighter, and an enemy next to the fighter.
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


LANES = ['attack', 'defense', 'critical', 'avoid']
rod = {'staff': 'A'}
db = load('database.json')
db['classes'] += [{'id': 'singer', 'name': 'Singer', 'move': 5, 'base': 'JID_PRIEST_F', 'ranks': rod, 'skills': ['SID_GALLDRER']},
                  {'id': 'priest', 'name': 'Priest', 'move': 5, 'base': 'JID_PRIEST_F', 'ranks': rod, 'skills': []},
                  {'id': 'fighter', 'name': 'Fighter', 'move': 5, 'base': 'JID_BLADE', 'skills': []}]
db['items'] += [{'id': 'ring_' + n, 'name': n.capitalize() + ' ring', 'uses': 15, 'base': 'IID_MSHIELD', 'rank': 'E', 'effect': 'raises-' + n} for n in LANES]
db['items'].append({'id': 'sword', 'name': 'Sword', 'uses': 40, 'base': 'IID_IRONSWORD', 'crit': 0, 'hit': 100})
# No luck and no skill, so that only the ring gives a critical rate.
body = {'str': 10, 'mag': 0, 'skl': 0, 'spd': 5, 'lck': 0, 'def': 5, 'res': 0}
db['characters'] = [{'id': 'foe%d' % i, 'name': 'Foe', 'class': 'fighter', 'hp': 60, 'base': 'PID_EDDIE', 'stats': body, 'skills': []} for i in range(5)]
db['classes'][-1]['caps'] = {'hp': 100}
units, army = [], []


def add(who, job, x, y, items, side='player'):
    if side == 'player':
        army.append(who)
        db['characters'].append({'id': who, 'name': who.capitalize(), 'class': job, 'hp': 30 if job != 'fighter' else 60, 'base': 'PID_EDDIE' if job == 'fighter' else 'PID_LAURA', 'stats': body, 'skills': []})
    units.append({'id': who, 'character': who, 'side': side, 'x': x, 'y': y, 'items': items, **({'deploy': 'join'} if side == 'player' else {'ai': 'hold'})})


for i, number in enumerate(LANES):
    add('singer%d' % i, 'singer', 0, 2*i, ['ring_' + number])
    add('one%d' % i, 'fighter', 1, 2*i, ['sword'])
    add('foe%d' % i, 'fighter', 2, 2*i, ['sword'], 'enemy')
add('priest', 'priest', 0, 8, ['ring_attack'])
add('one4', 'fighter', 1, 8, ['sword'])
add('foe4', 'fighter', 2, 8, ['sword'], 'enemy')
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[])
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
save('database.json', db)
save('chapters/crossing.json', {
    'name': 'Rings', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['lake' if y % 2 else 'bank'] * 8 for y in range(9)], 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'one4'}, 'events': []})
