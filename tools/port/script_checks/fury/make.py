"""Writes a campaign of one chapter for the two staves of FE7 that Radiant Dawn does not have. usage: make.py SAMPLE NEW_CAMPAIGN player|enemy|cure
player: the player enrages an enemy that never moves, with another enemy near it, and sends a friend to a tile.
enemy: an enemy enrages one of the player's two fighters, the only time that its staff can.
cure: the same, with a healer out of its reach who has the staff that cures."""
import json
import os
import shutil
import sys

sample, out, way = sys.argv[1:4]
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


db = load('database.json')
db['classes'] += [{'id': 'healer', 'name': 'Healer', 'move': 5, 'base': 'JID_PRIEST_F', 'ranks': {'staff': 'S'}, 'caps': {'hp': 60}, 'skills': []},
                  {'id': 'brute', 'name': 'Brute', 'move': 4, 'base': 'JID_FIGHTER', 'caps': {'hp': 60}, 'skills': []}]
db['items'] += [{'id': 'fury', 'name': 'Fury', 'uses': 9 if way == 'player' else 1, 'base': 'IID_SLEEP', 'hit': 100, 'effect': 'enrages'},
                {'id': 'calm', 'name': 'Calm', 'uses': 9, 'base': 'IID_REST'},
                {'id': 'leap', 'name': 'Leap', 'uses': 9, 'base': 'IID_RESCUE', 'effect': 'warps'}]
next(i for i in db['items'] if i['id'] == 'hatchet').update(might=1)
army, units = [], []


def person(name, job, side, x, y, items, ai=None, hp=60, **stats):
    base = {'healer': 'PID_LAURA', 'brute': 'PID_GOON'}[job]
    db['characters'].append({'id': name, 'name': name.capitalize(), 'class': job, 'hp': hp, 'base': base, 'skills': [], 'stats': stats,
                             'ranks': {'staff': 'S'} if job == 'healer' else {'axe': 'A'}})
    unit = {'id': name, 'character': name, 'side': side, 'x': x, 'y': y, 'items': items}
    if side == 'player':
        army.append(name)
        unit['deploy'] = 'join'
    else:
        unit['ai'] = ai
    units.append(unit)


strong = {'str': 6, 'spd': 5, 'skl': 20, 'def': 8}
if way == 'player':
    person('user0', 'healer', 'player', 0, 0, ['fury'], mag=12, skl=12)
    person('user1', 'healer', 'player', 0, 9, ['leap'], mag=12, skl=12)
    person('friend1', 'brute', 'player', 1, 9, ['hatchet'], **strong)
    person('foe0', 'brute', 'enemy', 6, 0, ['hatchet'], 'idle', **strong)
    person('foe1', 'brute', 'enemy', 7, 2, ['hatchet'], 'idle', **strong)
else:
    person('user0', 'brute', 'player', 2, 1, ['hatchet'], **strong)
    person('user1', 'brute', 'player', 2, 3, ['hatchet'], **strong)
    person('foe0', 'healer', 'enemy', 7, 1, ['fury'], 'hold', mag=20, skl=12)
if way == 'cure':
    person('user2', 'healer', 'player', 0, 6, ['calm'], mag=12, skl=12)
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Fury', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 8 for _ in range(12)], 'units': units, 'places': [],
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'user0'}, 'events': []})
