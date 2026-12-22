"""Writes a campaign of one chapter with a lane for each case: a unit with an `ai`, and its target some tiles away.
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


# Who acts, its ai, tiles to the target. A Bandit walks 4 tiles and strikes 1 further.
LANES = [('enemy', 'hold', 1), ('enemy', 'idle', 1), ('enemy', 'wait', 4), ('enemy', 'hold', 4), ('enemy', 'idle', 4),
         ('enemy', 'wait', 6), ('enemy', 'near', 6), ('enemy', 'near', 9), ('enemy', 'near', 10), ('enemy', 'advance', 15),
         ('enemy', None, 15), ('ally', 'wait', 4), ('ally', 'hold', 4)]
WIDTH = 16
db = load('database.json')
marks = ['mark%d' % i for i, lane in enumerate(LANES) if lane[0] == 'enemy']
db['characters'] = (
    [{'id': m, 'name': 'Mark', 'class': 'runner', 'hp': 30, 'base': 'PID_EDDIE', 'skills': []} for m in marks] +
    [{'id': who, 'name': who.capitalize(), 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'} for who in ('foe', 'friend', 'still')])
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units, rows = [], []
for i, (who, ai, far) in enumerate(LANES):
    rows += [['bank'] * WIDTH, ['lake'] * WIDTH]
    y = 2*i
    target = {'id': 'target%d' % i, 'x': 0, 'y': y, 'items': []}
    if who == 'enemy':
        target.update(character='mark%d' % i, side='player', deploy='join')
    else:
        target.update(character='still', side='enemy', ai='idle', items=['hatchet'])
    actor = {'id': 'actor%d' % i, 'x': far, 'y': y, 'side': who,
             'character': {'enemy': 'foe', 'ally': 'friend'}[who], 'items': ['hatchet']}
    if ai:
        actor['ai'] = ai
    units += [target, actor]
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=marks, flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Lanes', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows[:-1], 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'target0'}, 'events': []})
