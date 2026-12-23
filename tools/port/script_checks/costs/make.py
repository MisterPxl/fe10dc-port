"""Writes a campaign of one chapter with a lane for each case: a unit of some kind walks along a terrain with costs of its own.
Deep water, closed to fliers too, parts the lanes. usage: make.py SAMPLE NEW_CAMPAIGN"""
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


# The classes that walk, each with a movement of 6.
KINDS = {'foot': ('JID_SOLDIER', 'PID_BEGNIONSOLDIER'), 'armor': ('JID_SWORDARMOR', 'PID_BEGNIONSARMOR'), 'mage': ('JID_FIREMAGE', 'PID_BEGNIONFMAGE'),
         'rider': ('JID_SWORDKNIGHT', 'PID_BEGNIONSKNIGHT'), 'flier': ('JID_DRAGONKNIGHT', 'PID_BEGNIONDKNIGHT'),
         'thief': ('JID_THIEF', 'PID_GOON_THIEF'), 'brigand': ('JID_BANDIT', 'PID_GOON'), 'lord': ('JID_SWORDMASTER_F', 'PID_GOON')}
TERRAIN = [{'id': 'lake', 'name': 'Lake', 'radiant': 'deep', 'costs': {'flier': 0}}, {'id': 'rock', 'name': 'Rock', 'radiant': 'cliff'},
           {'id': 'peak', 'name': 'Peak', 'radiant': 'cliff',
            'costs': {'foot': 6, 'armor': 3, 'mage': 2, 'rider': 0, 'flier': 3, 'thief': 1, 'brigand': 2}},
           {'id': 'ward', 'name': 'Ward', 'radiant': 'plain', 'costs': {'foot': 0, 'flier': 0}}]
# Along what, and who.
LANES = ([('bank', 'foot')] + [('peak', kind) for kind in KINDS] +
         [('rock', kind) for kind in ('foot', 'brigand', 'flier')] + [('ward', kind) for kind in ('foot', 'flier', 'rider')])
WIDTH = 16
db = load('database.json')
db['classes'] += [{'id': k, 'name': k.capitalize(), 'move': 6, 'base': job, 'skills': []} for k, (job, _) in KINDS.items()]
db['characters'] += [{'id': 'a-' + k, 'name': k.capitalize(), 'class': k, 'hp': 20, 'base': person, 'skills': []} for k, (_, person) in KINDS.items()]
db['terrain'] += TERRAIN
units = [{'id': 'courier', 'character': 'nell', 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 0, 'items': []}]
rows = []
for i, (ground, who) in enumerate(LANES):
    # Nobody stands on a terrain that the checker knows as closed.
    start = 'bank' if ground == 'rock' else ground
    rows += [['bank'] + [ground] * (WIDTH - 2) + [start], ['lake'] * WIDTH]
    units.append({'id': 'walker%d' % i, 'character': 'a-' + who, 'side': 'enemy', 'x': WIDTH - 1, 'y': 2*i, 'items': [],
                  'ai': 'walk', 'to': {'x': 1, 'y': 2*i}})
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=['nell'], flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Lanes', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows[:-1], 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'courier'}, 'events': []})
