"""Writes a campaign of one chapter with a lane for each case of a secret shop. Deep water parts the lanes.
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


STOCK = ['blade', 'mend', 'salve', 'ember']
# (character, class, items, where it starts, whether its shop asks for the pass) for each lane. The shop of the thief is at 0, the others at 2.
LANES = [('member', 'runner', ['hatchet', 'pass'], 0, True), ('guest', 'runner', ['hatchet'], 0, True), ('anybody', 'runner', ['hatchet'], 0, False), ('robber', 'robber', ['blade'], 2, True)]
db = load('database.json')
db['classes'].append({'id': 'robber', 'name': 'Robber', 'move': 5, 'base': 'JID_THIEF', 'skills': ['SID_STEAL']})
db['characters'] = (
    [{'id': who, 'name': who.capitalize(), 'class': job, 'hp': 20, 'base': 'PID_GOON_THIEF' if job == 'robber' else 'PID_EDDIE', 'skills': []} | ({'stats': {'str': 9, 'spd': 15}} if job == 'robber' else {})
     for who, job, *_ in LANES] + [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON', 'stats': {'spd': 1}}])
db['items'] += [
    {'id': 'blade', 'name': 'Blade', 'uses': 46, 'base': 'IID_IRONSWORD', 'price': 460},
    {'id': 'salve', 'name': 'Salve', 'uses': 3, 'base': 'IID_HERB', 'price': 300},
    {'id': 'ember', 'name': 'Ember', 'uses': 40, 'base': 'IID_FIRE', 'price': 520},
    {'id': 'mend', 'name': 'Mend', 'uses': 30, 'base': 'IID_LIVE', 'price': 600},
    {'id': 'pass', 'name': 'Pass', 'uses': 1, 'base': 'IID_WHITEGEM'}]
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units, places, rows = [], [], []
for i, (who, job, items, x, asks) in enumerate(LANES):
    rows += [['bank'] * 8, ['lake'] * 8]
    units.append({'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': x, 'y': 2*i, 'items': items})
    places.append({'kind': 'secret', 'x': 2 - x, 'y': 2*i, 'items': STOCK} | ({'needs': 'pass'} if asks else {}))
units.append({'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 3, 'y': 6, 'items': ['hatchet', 'pass'], 'ai': 'idle'})
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=[lane[0] for lane in LANES], flags=[], gold=3000)
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Secret shops', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units, 'places': places,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'member'}, 'events': []})
