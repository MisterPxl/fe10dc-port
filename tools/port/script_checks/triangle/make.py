"""Writes a campaign of one chapter where swords meet axes, with weapons that turn the triangle around on neither side, one or both.
usage: make.py SAMPLE RULES_LUAU LOG_LUAU NEW_CAMPAIGN [plain]
plain: without the rules of the GBA games."""
import json
import os
import shutil
import sys

sample, rules, log, out = sys.argv[1:5]
plain = sys.argv[5:] == ['plain']
shutil.copytree(sample, out)
os.makedirs(os.path.join(out, 'res'), exist_ok=True)
shutil.copy(rules, os.path.join(out, 'res', 'gba.luau'))
with open(log, encoding='utf-8') as f:
    text = f.read()
with open(os.path.join(out, 'res', 'main.luau'), 'w', encoding='utf-8') as f:
    f.write(text.replace('local rules = true', 'local rules = false') if plain else text)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


# (player, foe, x, y of the player): the foe stands on its right. A character has the name of its weapon and a number.
PAIRS = [('sword1', 'axe1', 0, 0), ('sword2', 'hook1', 0, 3), ('hanger1', 'axe2', 5, 0), ('hanger2', 'hook2', 5, 3)]
numbers = {'might': 1, 'hit': 60, 'crit': 0, 'weight': 1, 'rank': 'E', 'uses': 40}
db = load('database.json')
db['items'] += [dict(numbers, id='sword', name='Sword', base='IID_IRONSWORD'), dict(numbers, id='hanger', name='Hanger', base='IID_IRONSWORD', reaver=True),
                dict(numbers, id='axe', name='Axe', base='IID_BRONZEAXE'), dict(numbers, id='hook', name='Hook', base='IID_BRONZEAXE', reaver=True)]
stats = {'str': 5, 'mag': 0, 'skl': 5, 'spd': 5, 'lck': 0, 'def': 3, 'res': 0, 'con': 9}
db['characters'] = [{'id': who, 'name': who.capitalize(), 'class': job, 'hp': 30, 'base': base, 'level': 1, 'stats': stats, 'skills': []}
                    for pair in PAIRS for who, job, base in ((pair[0], 'runner', 'PID_EDDIE'), (pair[1], 'warden', 'PID_GOON'))]
for job in db['classes']:
    job['skills'] = []
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=[p[0] for p in PAIRS], flags=[], rules={'runtime': 'fe10.luau@1', 'modules': ['main.luau', 'gba.luau']})
save('campaign.json', campaign)
units = [{'id': p, 'character': p, 'side': 'player', 'deploy': 'join', 'x': x, 'y': y, 'items': [p[:-1]]} for p, _, x, y in PAIRS]
units += [{'id': f, 'character': f, 'side': 'enemy', 'x': x + 1, 'y': y, 'items': [f[:-1]], 'ai': 'hold'} for _, f, x, y in PAIRS]
save('chapters/crossing.json', {
    'name': 'Triangle', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 8 for _ in range(6)], 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'sword1'}, 'events': []})
