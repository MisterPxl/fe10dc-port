"""Writes a campaign of one chapter with an arena for each member of the army.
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


# (character, class, what differs) for each lane. Nobody carries a weapon: the arena lends them.
LANES = [('champion', 'master', {'hp': 40, 'stats': {'str': 20, 'skl': 20, 'spd': 20, 'def': 18, 'res': 10}}),
         ('novice', 'runner', {'hp': 1, 'stats': {'str': 0, 'skl': 0, 'spd': 0, 'lck': 0, 'def': 0}}),
         ('bowman', 'archer', {'hp': 30}), ('healer', 'healer', {'hp': 20})]
db = load('database.json')
db['classes'] += [{'id': 'master', 'name': 'Master', 'move': 5, 'base': 'JID_BLADE', 'caps': {k: 60 for k in ('hp', 'str', 'skl', 'spd', 'def', 'res')}, 'skills': []},
                  {'id': 'archer', 'name': 'Archer', 'move': 5, 'base': 'JID_ARCHER', 'skills': []},
                  {'id': 'healer', 'name': 'Healer', 'move': 5, 'base': 'JID_PRIEST_F', 'ranks': {'staff': 'A'}, 'skills': []}]
copies = {'master': 'PID_EDDIE', 'runner': 'PID_EDDIE', 'archer': 'PID_LEONARDO', 'healer': 'PID_LAURA'}
rates = {'hp': 80, 'str': 40, 'mag': 40, 'skl': 40, 'spd': 40, 'def': 30, 'res': 20}
db['characters'] = (
    [{'id': who, 'name': who.capitalize(), 'class': job, 'base': copies[job], 'level': 5, 'skills': [], **more} for who, job, more in LANES] +
    [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'},
     {'id': 'axeman', 'name': 'Axeman', 'class': 'warden', 'hp': 24, 'base': 'PID_GOON', 'level': 1, 'growths': rates},
     {'id': 'shooter', 'name': 'Shooter', 'class': 'archer', 'hp': 20, 'base': 'PID_REBELLIONARCHER', 'level': 1, 'growths': rates}])
db['items'] += [{'id': 'sword', 'name': 'Arena Sword', 'uses': 40, 'base': 'IID_IRONSWORD'}, {'id': 'axe', 'name': 'Arena Axe', 'uses': 40, 'base': 'IID_IRONAXE'},
                {'id': 'bow', 'name': 'Arena Bow', 'uses': 40, 'base': 'IID_IRONBOW'}]
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=[lane[0] for lane in LANES], flags=[], gold=1500)
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))
units = [{'id': who, 'character': who, 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 3*i, 'items': []} for i, (who, *_) in enumerate(LANES)]
units.append({'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 11, 'y': 9, 'items': ['hatchet'], 'ai': 'idle'})
save('chapters/crossing.json', {
    'name': 'Arenas', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 12] * 11, 'units': units,
    'places': [{'kind': 'arena', 'x': 2, 'y': 3*i, 'items': ['sword', 'axe', 'bow'], 'opponents': ['axeman', 'shooter']} for i in range(len(LANES))],
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'champion'}, 'events': []})
