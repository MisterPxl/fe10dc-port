"""Writes a campaign of one chapter with a lane for each case of a door, which is the only way along it. Deep water parts the lanes.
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


# (character, person of the disc, items) for each lane: the unit starts at 0, the door is at 2.
LANES = [
    ('key', 'PID_EDDIE', ['doorkey']),
    ('thief', 'PID_HEATHER', []),
    ('wrong', 'PID_EDDIE', ['chestkey']),
    ('none', 'PID_EDDIE', []),
    ('lever', 'PID_EDDIE', ['doorkey']),  # its door is sealed: only a moment opens it
    ('picker', 'PID_EDDIE', []),
]
army = [lane[0] for lane in LANES]
db = load('database.json')
db['characters'] = (
    [{'id': who, 'name': who.capitalize(), 'class': 'rogue' if who == 'thief' else 'runner', 'hp': 30, 'base': base, 'skills': ['SID_KEYFREE'] if who == 'picker' else []} for who, base, _ in LANES] +
    [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'}])
db['classes'].append({'id': 'rogue', 'name': 'Rogue', 'move': 5, 'base': 'JID_ROGUE_F'})
db['items'] += [
                {'id': 'chestkey', 'name': 'Brass key', 'uses': 1, 'base': 'IID_TREASUREKEY'},
                {'id': 'doorkey', 'name': 'Iron key', 'uses': 1, 'base': 'IID_DOORKEY'}]
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units, places, rows = [], [], []
for i, (who, _, items) in enumerate(LANES):
    rows += [['bank'] * 8, ['lake'] * 8]
    units.append({'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 2*i, 'items': items})
    places.append(dict({'kind': 'door', 'x': 2, 'y': 2*i}, **({'turn': 1} if i else {})))  # the first one lies along its lane
places[army.index('lever')]['sealed'] = True
rows.append(['bank'] * 8)
units.append({'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 7, 'y': 2*len(LANES), 'items': ['hatchet'], 'ai': 'idle'})
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Doors', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units, 'places': places,
    'moments': [{'id': 'lever', 'on': 'area', 'x': 1, 'y': 8, 'width': 1, 'height': 1, 'opens': [{'x': 2, 'y': 6}, {'x': 2, 'y': 8}]}],
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'key'}, 'events': [{'on': 'lever', 'speaker': 'lever', 'text': 'Something moves in the wall.'}]})
