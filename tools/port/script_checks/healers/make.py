"""Writes a campaign of one chapter with a lane for each case: a healer that the game plays, and a wounded friend of it.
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


# The side, the ai of the healer, the staff of the disc that its staff copies, tiles to the patient, the ai of the patient (idle).
# The watch mod gives the staff of the disc itself to a healer without one, to compare with.
LANES = [('enemy', 'wait', None, 1), ('enemy', 'wait', 'LIVE', 1), ('enemy', 'wait', 'RELIVE', 1), ('enemy', 'wait', 'RECOVER', 1),
         ('enemy', 'wait', 'LIVE', 4), ('enemy', None, 'LIVE', 4), ('enemy', 'hold', 'LIVE', 1), ('enemy', 'hold', 'LIVE', 4),
         ('enemy', 'idle', 'LIVE', 1), ('ally', 'wait', 'LIVE', 4), ('enemy', 'hold', 'LIVE', 4, 'hold'), ('enemy', 'hold', 'LIVE', 4, 'wait')]
WIDTH = 8
db = load('database.json')
db['classes'] += [{'id': 'healer', 'name': 'Healer', 'move': 5, 'base': 'JID_PRIEST_F', 'ranks': {'staff': 'A'}, 'skills': []},
                  {'id': 'patient', 'name': 'Patient', 'move': 5, 'base': 'JID_BLADE', 'caps': {'hp': 60}}]
db['items'] += [{'id': 'staff_' + s.lower(), 'name': s.capitalize(), 'uses': 9, 'base': 'IID_' + s} for s in ('LIVE', 'RELIVE', 'RECOVER')]
db['characters'] = [{'id': 'player', 'name': 'Player', 'class': 'patient', 'hp': 30, 'base': 'PID_EDDIE', 'skills': []}]
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units = [{'id': 'player', 'character': 'player', 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 0, 'items': ['hatchet']}]
rows = [['bank'] * WIDTH]
for side in ('enemy', 'ally'):
    db['characters'] += [{'id': side + '_healer', 'name': 'Healer', 'class': 'healer', 'hp': 20, 'base': 'PID_LAURA', 'ranks': {'staff': 'A'}, 'skills': []},
                         {'id': side + '_patient', 'name': 'Patient', 'class': 'patient', 'hp': 60, 'base': 'PID_GOON', 'skills': []}]
for i, (side, ai, staff, far, *other) in enumerate(LANES):
    rows += [['lake'] * WIDTH, ['bank'] * WIDTH]
    y = 2*i + 2
    healer = {'id': 'healer%d' % i, 'character': side + '_healer', 'side': side, 'x': far, 'y': y,
              'items': ['staff_' + staff.lower()] if staff else []}
    if ai:
        healer['ai'] = ai
    units += [healer, {'id': 'patient%d' % i, 'character': side + '_patient', 'side': side, 'x': 0, 'y': y, 'items': [], 'ai': (other or ['idle'])[0]}]
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=['player'], flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Healers', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'player'}, 'events': []})
