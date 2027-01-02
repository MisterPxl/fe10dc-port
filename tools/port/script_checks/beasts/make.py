"""Writes a campaign of one chapter with copies of the beasts that the laguz of the disc turn into: two dragons and a tiger.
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


caps = {k: 60 for k in ('hp', 'str', 'mag', 'skl', 'spd', 'def', 'res')}
db = load('database.json')
db['classes'] += [{'id': 'blade', 'name': 'Blade', 'move': 5, 'base': 'JID_BLADE', 'caps': caps, 'skills': []},
                  {'id': 'fire', 'name': 'Fire Dragon', 'move': 6, 'base': 'JID_REDDRAGON', 'caps': dict(caps, hp=127), 'skills': []},
                  {'id': 'ice', 'name': 'Ice Dragon', 'move': 6, 'base': 'JID_WHITEDRAGON', 'caps': dict(caps, hp=127), 'skills': []},
                  {'id': 'tiger', 'name': 'Tiger', 'move': 8, 'base': 'JID_TIGER', 'caps': caps, 'skills': []}]
db['items'] += [{'id': 'flame', 'name': 'Flame', 'uses': 99, 'base': 'IID_REDBREATH1', 'might': 10, 'hit': 200}, {'id': 'frost', 'name': 'Frost', 'uses': 99, 'base': 'IID_WHITEBREATH1', 'might': 10, 'hit': 200},
                {'id': 'claw', 'name': 'Claw', 'uses': 99, 'base': 'IID_TIGERFANG1', 'might': 10, 'hit': 200}, {'id': 'sword', 'name': 'Sword', 'uses': 40, 'base': 'IID_IRONSWORD', 'might': 6, 'hit': 200}]
beast = {'str': 20, 'mag': 15, 'skl': 0, 'spd': 5, 'lck': 60, 'def': 20, 'res': 20}
man = {'class': 'blade', 'hp': 50, 'base': 'PID_EDDIE', 'stats': {'str': 30, 'mag': 0, 'skl': 0, 'spd': 5, 'lck': 60, 'def': 10, 'res': 5}, 'skills': []}
db['characters'] = [dict(man, id=who, name=who.capitalize()) for who in ('one', 'two', 'foe')] + [
    {'id': who, 'name': who.capitalize(), 'class': job, 'hp': hp, 'base': pid, 'level': 20, 'stats': beast, 'skills': []}
    for who, job, hp, pid in (('wyrm', 'fire', 120, 'PID_GOLDOA_RED'), ('ally', 'ice', 100, 'PID_GOLDOA_WHITE'), ('cat', 'tiger', 40, 'PID_GOON_TIGER'))]
for c in db['classes']:
    c.setdefault('caps', {})['lck'] = 60
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=['one', 'two', 'ally'], flags=[])
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))
player = lambda who, x, y, item: {'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': x, 'y': y, 'items': [item]}
enemy = lambda who, x, y, item, ai: {'id': who, 'character': who, 'side': 'enemy', 'x': x, 'y': y, 'items': [item], 'ai': ai}
save('chapters/crossing.json', {
    'name': 'Beasts', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 12] * 9,
    # The ice dragon breathes over a tile; the tiger comes to whom it likes.
    'units': [player('one', 1, 1, 'sword'), enemy('wyrm', 2, 1, 'flame', 'hold'), player('ally', 8, 1, 'frost'), enemy('foe', 10, 1, 'sword', 'idle'),
              player('two', 5, 7, 'sword'), enemy('cat', 10, 7, 'claw', 'advance')],
    'victory': {'kind': 'boss', 'unit': 'wyrm'}, 'defeat': {'kind': 'unit_lost', 'unit': 'one'}, 'events': []})
