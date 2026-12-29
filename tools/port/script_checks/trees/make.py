"""Writes a campaign of one chapter on a lake with four dead trees. Each falls on the water in another direction, and is the only way on.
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


# (character, its tile, the tree, where it falls, HP of the tree). The unit walks one tile, next to its tree.
TREES = [('east', (0, 0), (2, 0), (3, 0), 1), ('west', (10, 2), (8, 2), (7, 2), 100),
         ('south', (0, 4), (2, 4), (2, 5), 1), ('north', (6, 8), (8, 8), (8, 7), 1)]
LAND = ['...~......~',
        '~~~~~~~~~~~',
        '~~~~~..~...',
        '~~~~~~~~~~~',
        '...~~~~~~~~',
        '~~~~~~~~~~~',
        '...~~~~...~',
        '~~~~~~~~~~~',
        '~~~~~~...~~']
army = [t[0] for t in TREES]
db = load('database.json')
db['characters'] = (
    [{'id': who, 'name': who.capitalize(), 'class': 'runner', 'hp': 30, 'base': 'PID_EDDIE', 'skills': []} for who in army] +
    [{'id': 'hunter', 'name': 'Hunter', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON', 'skills': []}])
db['items'].append({'id': 'sword', 'name': 'Plain sword', 'uses': 40, 'base': 'IID_IRONSWORD', 'might': 60, 'hit': 255, 'rank': 'E'})
db['terrain'] += [{'id': 'lake', 'name': 'Lake', 'radiant': 'deep'},
                  {'id': 'log', 'name': 'Old log', 'radiant': 'paved', 'fight': 'bridge'}]  # with a record of its own
units = [{'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': x, 'y': y, 'items': ['sword']} for who, (x, y), _, _, _ in TREES]
# Four tiles of movement: its way to the first unit ends on the trunk.
units.append({'id': 'hunter', 'character': 'hunter', 'side': 'enemy', 'x': 7, 'y': 0, 'items': ['hatchet']})
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Trees', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank' if t == '.' else 'lake' for t in row] for row in LAND], 'units': units,
    'places': [{'kind': 'tree', 'x': x, 'y': y, 'hp': hp, 'to': {'x': tx, 'y': ty}, 'terrain': 'log'} for _, _, (x, y), (tx, ty), hp in TREES],
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'south'}, 'events': []})
