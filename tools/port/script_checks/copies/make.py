"""Writes a campaign of one chapter with a copy of every item of the disc, and two healers in the dark.
usage: make.py SAMPLE DISC NEW_CAMPAIGN"""
import json
import os
import re
import shutil
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../../formats'))
import fe10data

sample, disc, out = sys.argv[1:4]
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


items = [i['iid'] for i in fe10data.parse_items(fe10data.load(os.path.join(disc, 'FE10Data.cms')))]
db = load('database.json')
db['items'] = [{'id': re.sub('_', '-', i[4:]).lower(), 'name': 'Item %d' % n, 'uses': 1, 'base': i} for n, i in enumerate(items)]
db['classes'].append({'id': 'healer', 'name': 'Healer', 'move': 5, 'base': 'JID_PRIEST_F', 'ranks': {'staff': 'A'}, 'skills': []})
healers = ['disc', 'copy']
db['characters'] = [{'id': who, 'name': who.capitalize(), 'class': 'healer', 'hp': 20, 'base': 'PID_LAURA', 'skills': [], 'ranks': {'staff': 'A'}}
                    for who in healers] + [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'}]
units = [{'id': 'disc', 'character': 'disc', 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 0, 'items': ['live']},
         {'id': 'copy', 'character': 'copy', 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 30, 'items': ['torch']},
         {'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 0, 'y': 15, 'items': ['bronzeaxe'], 'ai': 'idle'}]
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=healers, flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Copies', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 12 for _ in range(31)], 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'disc'}, 'events': []})
