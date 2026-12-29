"""Writes a campaign of one chapter with a lane for each case of a visit that raiders destroy. Deep water parts the lanes.
usage: make.py SAMPLE NEW_CAMPAIGN"""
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


# Name, the columns of the player's unit, of the enemy and of the visit, the enemy's class and ai, and whether the visit can be destroyed.
# A Bandit walks 4 tiles and strikes 1 further.
LANES = [
    ('near', 0, 14, 11, 'warden', 'raid', True),    # gets there in its first turn
    ('far', 0, 17, 11, 'warden', 'raid', True),     # in its second
    ('runner', 0, 14, 11, 'runner', 'raid', True),  # another class, with a sword
    ('safe', 0, 14, 11, 'warden', 'raid', False),   # nothing to destroy: goes for the unit
    ('calm', 0, 14, 11, 'warden', None, True),      # does not destroy: goes for the unit
    ('foe', 10, 14, 16, 'warden', 'raid', True),    # somebody in reach comes first
    ('made', 11, 17, 11, 'warden', 'raid', True),   # the player makes the visit before
    ('bring', 0, 14, 11, 'warden', 'raid', True),   # the visit would bring a unit
]
WIDTH = 18
db = load('database.json')
army = [lane[0] for lane in LANES] + ['rescued']
db['characters'] = (
    [{'id': who, 'name': who.capitalize(), 'class': 'runner', 'hp': 30, 'base': 'PID_EDDIE', 'skills': []} for who in army] +
    [{'id': 'raider', 'name': 'Raider', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'},
     {'id': 'blade', 'name': 'Blade', 'class': 'runner', 'hp': 30, 'base': 'PID_EDDIE', 'skills': []}])
db['items'].append({'id': 'salve', 'name': 'Salve', 'uses': 2, 'base': 'IID_HERB'})
db['items'].append({'id': 'saber', 'name': 'Saber', 'uses': 30, 'base': 'IID_IRONSWORD'})
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units, places, props, rows = [], [], [], []
for i, (name, player, enemy, visit, kind, ai, falls) in enumerate(LANES):
    y = 4*i + 2
    rows += [['lake'] * WIDTH] * 2 + [['bank'] * WIDTH, ['lake'] * WIDTH]
    units.append({'id': name, 'character': name, 'side': 'player', 'deploy': 'join', 'x': player, 'y': y, 'items': []})
    units.append({'id': 'e_' + name, 'character': 'raider' if kind == 'warden' else 'blade', 'side': 'enemy', 'x': enemy, 'y': y,
                  'items': ['hatchet' if kind == 'warden' else 'saber'], **({'ai': ai} if ai else {})})
    places.append({'kind': 'visit', 'x': visit, 'y': y, 'text': 'Thank you.', 'item': 'salve', **({'destroyable': True} if falls else {})})
    props.append({'model': 'bmap0202/house_crm01' if i % 2 else 'bmap0202/house_crm02', 'x': visit - 1, 'y': y - 2})
units.append({'id': 'rescued', 'character': 'rescued', 'side': 'player', 'deploy': 'join', 'x': 1, 'y': 4*7 + 2, 'items': []})
places[7] = {'kind': 'visit', 'x': 11, 'y': 4*7 + 2, 'text': 'Take me with you.', 'unit': 'rescued', 'destroyable': True}
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Raids', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units, 'places': places, 'props': props,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'near'}, 'events': []})
