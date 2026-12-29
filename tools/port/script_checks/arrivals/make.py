"""Writes a campaign of one chapter with a lane for each case of a unit that arrives at a turn. Deep water parts the lanes.
usage: make.py SAMPLE NEW_CAMPAIGN [rout]
  rout  one enemy, who dies in the first turn, and one who would arrive in the third"""
import json
import os
import shutil
import sys

sample, out = sys.argv[1:3]
rout = sys.argv[3:] == ['rout']
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


# (character, x, turn, ai) for each lane; a turn in a list is the enemies' phase of it. A Bandit walks 4 tiles. Hero and Mark are the player's.
weak = ('weak', 1, None, 'hold')  # strikes Hero, who strikes back and never misses
LANES = [
    [('foe', 10, 2, 'idle')],
    [('mark', 0, None, None), ('foe', 12, 3, None)],
    [('friend', 10, 2, 'idle')],
    [('other', 10, 2, 'idle')],
    [('mark2', 0, None, None), ('foe', 12, None, None), ('foe', 8, 2, 'idle')],
    [('mark3', 0, None, None), ('foe', 12, [1], None)],
    [('friend', 10, [2], 'idle'), ('foe', 1, [2], 'idle')],
    [('mark4', 0, None, None), ('foe', 12, [1], None), ('foe', 12, 2, None), ('foe', 12, [3], None)],
    # Under a condition. Dawn is set as turn 1 starts, dusk as turn 2 does, after those who arrive then.
    [('foe', 10, 2, 'idle', 'dawn'), ('foe', 12, 2, 'idle', None, 'dawn'), ('foe', 14, 2, 'idle', 'dusk'), ('friend', 0, 2, 'idle', None, 'dusk')],
    [('foe', 10, [2], 'idle', 'dusk'), ('foe', 12, [2], 'idle', None, 'dusk'), ('foe', 14, 3, 'idle', 'dawn', 'dusk'), ('friend', 0, 3, 'idle', 'dawn', 'never')],
    [('hero', 0, None, None), weak, ('weak', 10, 3, 'idle')],
]
if rout:
    LANES = [[('hero', 0, None, None), weak, ('foe', 10, 3, 'idle')]]
WIDTH = 16
SIDES = {'foe': 'enemy', 'weak': 'enemy', 'friend': 'ally', 'other': 'other'}
army = [u[0] for lane in LANES for u in lane if u[0] not in SIDES]
db = load('database.json')
db['characters'] = (
    [{'id': m, 'name': 'Mark', 'class': 'runner', 'hp': 30, 'base': 'PID_EDDIE', 'skills': []} for m in army] +
    [{'id': who, 'name': who.capitalize(), 'class': 'warden', 'hp': 1 if who == 'weak' else 30, 'base': 'PID_GOON'} for who in SIDES])
next(i for i in db['items'] if i['id'] == 'knife').update(might=60, hit=255)
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units, rows = [], []
for i, lane in enumerate(LANES):
    rows += [['bank'] * WIDTH, ['lake'] * WIDTH]
    for n, (who, x, turn, ai, *flags) in enumerate(lane):
        u = {'id': 'u%d_%d' % (i, n), 'character': who, 'side': SIDES.get(who, 'player'), 'x': x, 'y': 2*i,
             'items': ['knife'] if who == 'hero' else ['hatchet'] if who in SIDES else []}
        if who not in SIDES:
            u['deploy'] = 'join'
        if ai:
            u['ai'] = ai
        if isinstance(turn, list):
            u['turn'], u['phase'] = turn[0], 'enemy'
        elif turn:
            u['turn'] = turn
        u.update({key: flag for key, flag in zip(('if', 'unless'), flags) if flag})
        units.append(u)
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[] if rout else ['dawn', 'dusk', 'never'])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Arrivals', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows if rout else rows[:-1], 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'u%d_0' % (len(LANES) - 1)},
    'moments': [] if rout else [
        {'id': 'met', 'on': 'arrival', 'unit': 'u5_1'}, {'id': 'first', 'on': 'turn', 'turn': 1, 'set': ['dawn']}, {'id': 'second', 'on': 'turn', 'turn': 2, 'set': ['dusk']},
        {'id': 'came', 'on': 'arrival', 'unit': 'u9_0'}, {'id': 'stayed_away', 'on': 'arrival', 'unit': 'u9_1'}],
    'events': [] if rout else [
        {'on': on, 'speaker': 'mark3', 'text': text} for on, text in (
            ('met', 'Here I am.'), ('first', 'Dawn.'), ('second', 'Dusk.'), ('came', 'Here I come.'), ('stayed_away', 'Here I stay.'))]})
