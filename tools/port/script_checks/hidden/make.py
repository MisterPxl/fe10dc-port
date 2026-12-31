"""Writes a campaign of one chapter where items lie on the ground: somebody who steals, and two who do not.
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


LANES = [('thief', ['SID_STEAL'], 1), ('unlucky', [], 1), ('first', [], None)]  # and the chance to find it
db = load('database.json')
db['characters'] = [{'id': who, 'name': who.capitalize(), 'class': 'runner', 'hp': 20, 'base': 'PID_EDDIE', 'skills': skills} for who, skills, _ in LANES] + [
    {'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'}]
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=[who for who, *_ in LANES], flags=[])
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))
units = [{'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 2*i, 'items': []} for i, (who, *_) in enumerate(LANES)]
units.append({'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 9, 'y': 4, 'items': ['hatchet'], 'ai': 'idle'})
save('chapters/crossing.json', {
    'name': 'Hidden', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 10] * 6, 'units': units,
    'moments': [{'id': 'spot_%d' % i, 'on': 'area', 'x': 2, 'y': 2*i, 'width': 2, 'height': 1, 'item': 'lamp', **({'chance': odds} if odds else {})} for i, (_, _, odds) in enumerate(LANES)],
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'first'}, 'events': []})
