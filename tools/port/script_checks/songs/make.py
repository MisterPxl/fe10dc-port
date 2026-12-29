"""Writes a campaign of one chapter for a character and a class with SID_GALLDRER, next to units that they let act again.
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


# (character, class, skills, x, y, items)
ARMY = [
    ('bard', 'runner', ['SID_GALLDRER'], 0, 0, []),
    ('one', 'runner', [], 1, 0, ['knife']),
    ('two', 'runner', [], 0, 1, ['knife']),
    ('choir', 'singer', [], 4, 4, []),
    ('three', 'runner', [], 5, 4, ['knife']),
]
db = load('database.json')
db['classes'].append({'id': 'singer', 'name': 'Singer', 'move': 5, 'base': 'JID_PRIEST', 'skills': ['SID_GALLDRER']})
db['characters'] = [{'id': who, 'name': who.capitalize(), 'class': job, 'hp': 20, 'base': 'PID_REBELLIONPRIEST' if job == 'singer' else 'PID_EDDIE', 'level': 1, 'skills': skills}
                    for who, job, skills, *_ in ARMY] + [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'}]
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=[who for who, *_ in ARMY], flags=[])
save('campaign.json', campaign)
units = [{'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': x, 'y': y, 'items': items} for who, _, _, x, y, items in ARMY]
units.append({'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 3, 'y': 0, 'items': ['hatchet'], 'ai': 'idle'})
save('chapters/crossing.json', {
    'name': 'Songs', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 8 for _ in range(6)], 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'one'}, 'events': []})
