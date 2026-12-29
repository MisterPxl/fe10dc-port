"""Writes a campaign of two chapters. In the first, units use items that promote, and one of the highest level wins by a strike.
usage: make.py SAMPLE NEW_CAMPAIGN items|levels
items: "promotion": "items" in campaign.json. levels: without it, as on the disc."""
import json
import os
import shutil
import sys

sample, out, way = sys.argv[1:4]
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


db = load('database.json')
db['classes'] += [
    {'id': 'cadet', 'name': 'Cadet', 'move': 5, 'base': 'JID_BLADE', 'promotes': 'duelist'},
    # HP 5, skill 3, defense 1, and nothing else: the disc's class has other gains.
    {'id': 'duelist', 'name': 'Duelist', 'move': 6, 'base': 'JID_SWORDMASTER', 'gains': dict(dict.fromkeys(('str', 'mag', 'spd', 'lck', 'res'), 0), hp=5, skl=3) | {'def': 1}},
    {'id': 'squire', 'name': 'Squire', 'move': 5, 'base': 'JID_SOLDIER', 'promotes': 'pikeman'},
    {'id': 'pikeman', 'name': 'Pikeman', 'move': 5, 'base': 'JID_HALBERDIER'},
    # The second tier of the disc, which only the story promotes there (SID_EVENT_CC), first of its line here.
    {'id': 'veteran', 'name': 'Veteran', 'move': 5, 'base': 'JID_BRAVE', 'promotes': 'duelist'}]
db['items'] += [{'id': 'crest', 'name': 'Crest', 'uses': 1, 'base': 'IID_MASTERPROOF', 'classes': ['cadet', 'veteran']},
                {'id': 'seal', 'name': 'Seal', 'uses': 1, 'base': 'IID_MASTERPROOF'},
                {'id': 'blade', 'name': 'Blade', 'uses': 30, 'base': 'IID_IRONSWORD', 'might': 60, 'hit': 200}]
# Who, class, level, item. One lane for each, in the order of bot.txt.
PEOPLE = [('able', 'cadet', 10, 'crest'), ('barred', 'squire', 10, 'crest'), ('second', 'veteran', 10, 'seal'),
          ('green', 'cadet', 9, 'crest'), ('last', 'duelist', 10, 'seal'), ('top', 'cadet', 20, 'blade')]
db['terrain'].append({'id': 'lake', 'name': 'Lake', 'radiant': 'deep'})
units, rows = [], []
for i, (who, job, level, item) in enumerate(PEOPLE):
    rows += [['bank'] * 8, ['lake'] * 8]
    db['characters'].append({'id': who, 'name': who.capitalize(), 'class': job, 'hp': 20, 'base': 'PID_EDDIE' if job in ('cadet', 'duelist') else 'PID_GOON',
                             'level': level, 'skills': [], 'growths': dict.fromkeys(('hp', 'str', 'mag', 'skl', 'spd', 'lck', 'def', 'res'), 0)})
    units.append({'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 2*i, 'items': [item]})
db['characters'].append({'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 10, 'base': 'PID_GOON'})
units += [{'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 1, 'y': 2*len(PEOPLE) - 2, 'items': ['hatchet'], 'ai': 'idle'}]
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing', 'after'], army=[p[0] for p in PEOPLE], flags=[])
if way == 'items':
    campaign['promotion'] = 'items'
save('campaign.json', campaign)
both = {
    'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows[:-1],
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'able'}, 'events': []}
save('chapters/crossing.json', dict(both, name='Promotions', units=units))
after = [{k: v for k, v in dict(u, deploy='forced').items() if k != 'items'} for u in units[:len(PEOPLE)]]
save('chapters/after.json', dict(both, name='After', units=after + [units[len(PEOPLE)]]))
