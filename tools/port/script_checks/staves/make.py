"""Writes a campaign of one chapter with a lane for each staff: a healer and a patient next to it.
Deep water parts the lanes. usage: make.py SAMPLE NEW_CAMPAIGN"""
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


# The staff of the disc that each lane copies. The healer of lane i is healer<i>, the patient patient<i>.
LANES = ['IID_LIVE', 'IID_RELIVE', 'IID_RECOVER']
db = load('database.json')
db['classes'] += [{'id': 'healer', 'name': 'Healer', 'move': 5, 'base': 'JID_PRIEST_F', 'ranks': {'staff': 'A'}, 'skills': []},
                  {'id': 'patient', 'name': 'Patient', 'move': 5, 'base': 'JID_BLADE', 'caps': {'hp': 60}}]
db['items'] += [{'id': 'staff%d' % i, 'name': 'Staff %d' % i, 'uses': 9, 'base': base} for i, base in enumerate(LANES)]
army, units, rows = [], [], []
for i in range(len(LANES)):
    rows += [['bank'] * 8, ['lake'] * 8]
    for x, (who, job, base, items) in enumerate((('healer', 'healer', 'PID_LAURA', ['staff%d' % i]),
                                                 ('patient', 'patient', 'PID_EDDIE', ['hatchet']))):
        name = '%s%d' % (who, i)
        army.append(name)
        db['characters'].append({'id': name, 'name': name.capitalize(), 'class': job, 'hp': 20 if who == 'healer' else 60, 'base': base, 'skills': []} |
                                ({'ranks': {'staff': 'A'}} if who == 'healer' else {}))
        units.append({'id': name, 'character': name, 'side': 'player', 'deploy': 'join', 'x': x, 'y': 2*i, 'items': items})
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
db['characters'].append({'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'})
rows.append(['bank'] * 8)
units.append({'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 4, 'y': 2*len(LANES), 'items': ['hatchet'], 'ai': 'idle'})
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Staves', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'patient0'}, 'events': []})
