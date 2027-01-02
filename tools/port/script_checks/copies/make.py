"""Writes a campaign of one chapter with a copy of every item, class and character of the disc that can be copied, and two healers in the dark.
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


data = fe10data.load(os.path.join(disc, 'FE10Data.cms'))
items = [i['iid'] for i in fe10data.parse_items(data)]
db = load('database.json')
db['items'] = [{'id': re.sub('_', '-', i[4:]).lower(), 'name': 'Item %d' % n, 'uses': 1, 'base': i} for n, i in enumerate(items)]
db['classes'].append({'id': 'healer', 'name': 'Healer', 'move': 5, 'base': 'JID_PRIEST_F', 'ranks': {'staff': 'A'}, 'skills': []})
# The number in the ID is that of the disc's record. A class that transforms cannot be copied, nor someone who has one, only what it turns into.
jobs = {j['jid']: j for j in fe10data.parse_jobs(data) if not j['alt_job'] or 'SID_LYCANTHROPE' in j['skills']}
people = [p for p in fe10data.parse_persons(data) if p['job'] in jobs]
db['classes'] += [{'id': 'record-%d' % j['index'], 'name': 'Class %d' % j['index'], 'move': j['move'], 'base': jid} for jid, j in jobs.items()]
healers = ['disc', 'copy']
db['characters'] = [{'id': who, 'name': who.capitalize(), 'class': 'healer', 'hp': 20, 'base': 'PID_LAURA', 'skills': [], 'ranks': {'staff': 'A'}}
                    for who in healers] + [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'}] + [
                        {'id': 'record-%d' % p['index'], 'name': 'Person %d' % p['index'], 'class': 'record-%d' % jobs[p['job']]['index'],
                         'hp': min(jobs[p['job']]['bases']['hp'] + p['bases']['hp'], jobs[p['job']]['caps']['hp']), 'base': p['pid']} for p in people]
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
