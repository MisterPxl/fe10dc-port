"""Writes a campaign of one chapter with a lane for each case of a shop. Deep water parts the lanes.
usage: make.py SAMPLE NEW_CAMPAIGN [card]
card: the second unit carries a copy of the Silver Card."""
import json
import os
import shutil
import sys

sample, out, *card = sys.argv[1:]
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


# (character, items, kind, what it sells) for each lane: the unit starts at 0, the shop is at 2.
LANES = [
    ('one', ['hatchet'], 'armory', ['blade', 'hatchet', 'ember']),
    ('two', ['hatchet'], 'vendor', ['mend', 'salve', 'ember']),
    ('full', ['hatchet'] * 7, 'armory', ['blade']),
]
army = [lane[0] for lane in LANES]
db = load('database.json')
db['characters'] = (
    [{'id': who, 'name': who.capitalize(), 'class': 'runner', 'hp': 30, 'base': 'PID_EDDIE', 'skills': []} for who in army] +
    [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'}])
db['items'] += [
    {'id': 'blade', 'name': 'Blade', 'uses': 46, 'base': 'IID_IRONSWORD', 'price': 460},
    {'id': 'salve', 'name': 'Salve', 'uses': 3, 'base': 'IID_HERB', 'price': 300},
    {'id': 'ember', 'name': 'Ember', 'uses': 40, 'base': 'IID_FIRE', 'price': 520},
    {'id': 'mend', 'name': 'Mend', 'uses': 30, 'base': 'IID_LIVE', 'price': 600},
    {'id': 'card', 'name': 'Card', 'uses': 1, 'base': 'IID_SILVERCARD', 'price': 900},
]
LANES[1][1].extend(card)
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units, places, rows = [], [], []
for i, (who, items, kind, stock) in enumerate(LANES):
    rows += [['bank'] * 8, ['lake'] * 8]
    units.append({'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 2*i, 'items': items})
    places.append({'kind': kind, 'x': 2, 'y': 2*i, 'items': stock})
rows.append(['bank'] * 8)
units.append({'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 7, 'y': 2*len(LANES), 'items': ['hatchet'], 'ai': 'idle'})
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[], gold=1300)
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Shops', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units, 'places': places,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'one'}, 'events': []})
