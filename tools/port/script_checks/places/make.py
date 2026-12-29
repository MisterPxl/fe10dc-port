"""Writes a campaign of one chapter with a lane for each case of a visit. Deep water parts the lanes.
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


# (character, items, visit) for each lane: the unit starts at 0, the visit is at 2.
LANES = [
    ('one', ['hatchet'], {'speaker': 'elder', 'text': 'Take this, and hurry.', 'item': 'salve'}),
    ('full', ['hatchet'] * 7, {'speaker': 'elder', 'text': 'You carry a lot already.', 'item': 'salve'}),
    ('later', [], {'text': 'A note is nailed to the door. It says that the family left for the hills before the '
                           'river rose, and that nobody should wait for them.'}),
    ('rich', [], {'text': 'Our savings. Take them.', 'gold': 2000}),
    ('both', [], {'text': 'And mine.', 'item': 'salve', 'gold': 45000}),
    ('buyer', [], {'kind': 'vendor', 'items': ['salve']}),  # the game says how much gold there is
]
army = [lane[0] for lane in LANES]
db = load('database.json')
db['characters'] = (
    [{'id': who, 'name': who.capitalize(), 'class': 'runner', 'hp': 30, 'base': 'PID_EDDIE', 'skills': []} for who in army] +
    [{'id': who, 'name': who.capitalize(), 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'} for who in ('foe', 'elder')])
db['items'].append({'id': 'salve', 'name': 'Salve', 'uses': 2, 'base': 'IID_HERB'})
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units, places, rows = [], [], []
for i, (who, items, visit) in enumerate(LANES):
    rows += [['bank'] * 8, ['lake'] * 8]
    units.append({'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 2*i, 'items': items})
    places.append(dict({'kind': 'visit'}, x=2, y=2*i, **visit))
rows.append(['bank'] * 8)
units.append({'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 7, 'y': 2*len(LANES), 'items': ['hatchet'], 'ai': 'idle'})
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Visits', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units, 'places': places,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'one'}, 'events': []})
