"""Writes a campaign of one chapter with a lane for each case of a wall, which is the only way along it, and weapons, an item and a prize to win.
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


# (character, item, HP of the wall) for each lane: the unit starts at 0, the wall is at 2.
LANES = [('breaker', 'sword', 1), ('owner', 'sword', 100), ('other', 'blade', 100)]
army = [lane[0] for lane in LANES]
db = load('database.json')
db['characters'] = (
    [{'id': who, 'name': who.capitalize(), 'class': 'runner', 'hp': 30, 'base': 'PID_EDDIE', 'skills': []} for who in army] +
    [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 1, 'base': 'PID_GOON', 'skills': []}])
db['items'] += [
                {'id': 'sword', 'name': 'Plain sword', 'uses': 40, 'base': 'IID_IRONSWORD', 'might': 60, 'hit': 255, 'rank': 'E'},
                {'id': 'blade', 'name': 'Owner blade', 'uses': 40, 'base': 'IID_IRONSWORD', 'rank': 'E', 'only': 'owner', 'effective': ['armor', 'horse']},
                {'id': 'herbs', 'name': 'Herbs', 'uses': 3, 'base': 'IID_HERB'},
                {'id': 'prize', 'name': 'Prize sword', 'uses': 45, 'base': 'IID_IRONSWORD', 'rank': 'E', 'only': 'breaker'}]
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units, places, rows = [], [], []
for i, (who, item, hp) in enumerate(LANES):
    rows += [['bank'] * 8, ['lake'] * 8]
    units.append({'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 2*i, 'items': [item, 'blade'] if who == 'owner' else [item]})
    places.append(dict({'kind': 'wall', 'x': 2, 'y': 2*i, 'hp': hp}, **({'turn': 1} if i else {})))
units.append({'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 5, 'y': 0, 'items': ['hatchet', 'herbs'], 'drop': 'herbs', 'ai': 'idle'})
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Walls', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units, 'places': places,
    'victory': {'kind': 'rout', 'item': 'prize'}, 'defeat': {'kind': 'unit_lost', 'unit': 'breaker'}, 'events': []})
