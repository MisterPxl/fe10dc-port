"""Writes a campaign of one chapter with a lane for each case: a wounded unit that the game plays, with healing items.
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


# The side, the ai, the healing items of the disc. The watch mod gives the items of the disc themselves to the unit of an
# even lane, to compare it with the next lane, which has copies.
ITEMS = ('HERB', 'VULNERARY', 'CONCOCTION', 'ELIXIR')
CASES = [('enemy', 'hold', ['HERB']), ('enemy', 'hold', ['HERB', 'CONCOCTION', 'ELIXIR']), ('enemy', 'hold', ['ELIXIR', 'CONCOCTION', 'HERB']),
         ('enemy', 'hold', ['VULNERARY', 'ELIXIR']), ('enemy', 'hold', ['ELIXIR', 'VULNERARY']), ('ally', 'hold', ['ELIXIR', 'CONCOCTION']),
         ('enemy', 'idle', ['HERB'])]
WIDTH = 4
db = load('database.json')
db['classes'].append({'id': 'patient', 'name': 'Patient', 'move': 5, 'base': 'JID_BLADE', 'caps': {'hp': 60}})
db['items'] += [{'id': s.lower(), 'name': s.capitalize(), 'uses': 3, 'base': 'IID_' + s} for s in ITEMS]
db['characters'] = [{'id': 'player', 'name': 'Player', 'class': 'patient', 'hp': 30, 'base': 'PID_EDDIE', 'skills': []}] + [
    {'id': side + '_patient', 'name': 'Patient', 'class': 'patient', 'hp': 60, 'base': 'PID_GOON', 'skills': []} for side in ('enemy', 'ally')]
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units = [{'id': 'player', 'character': 'player', 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 0, 'items': ['hatchet']}]
rows = [['bank'] * WIDTH]
for i, (side, ai, items) in enumerate(CASES):
    for copy in (0, 1):
        rows += [['lake'] * WIDTH, ['bank'] * WIDTH]
        units.append({'id': 'patient%d' % (2*i + copy), 'character': side + '_patient', 'side': side, 'x': 0, 'y': 4*i + 2*copy + 2, 'ai': ai,
                      'items': [s.lower() for s in items] if copy else []})
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=['player'], flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Potions', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'player'}, 'events': []})
