"""Writes a campaign of one chapter with a row for each thing that the field `magic` and the effect `backfires` of an item do.
The user is in column 0. usage: make.py SAMPLE NEW_CAMPAIGN [RULES]
RULES: gba.luau, to play with it."""
import json
import os
import shutil
import sys

sample, out = sys.argv[1:3]
rules = sys.argv[3] if len(sys.argv) > 3 else ''
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


db = load('database.json')
high = dict.fromkeys(('hp', 'str', 'mag', 'skl', 'spd', 'lck', 'def', 'res'), 60)
db['classes'] += [{'id': 'blade', 'name': 'Blade', 'move': 5, 'base': 'JID_BLADE', 'caps': high, 'skills': []},
                  {'id': 'brute', 'name': 'Brute', 'move': 5, 'base': 'JID_FIGHTER', 'caps': high, 'skills': []}]
# A critical rate of 100: magic takes it away.
wind = {'uses': 20, 'base': 'IID_WINDSWORD', 'might': 9, 'crit': 100, 'weight': 1}
axe = {'uses': 20, 'base': 'IID_IRONAXE', 'might': 18, 'crit': 0, 'weight': 1}
db['items'] += [dict(wind, id='brand', name='Brand', magic=True), dict(wind, id='gust', name='Gust', crit=0),
                dict(wind, id='rune', name='Rune', magic=True, effect='drains'),
                dict(axe, id='curse', name='Curse', effect='backfires'), dict(axe, id='doom', name='Doom', crit=100, effect='backfires')]
army, units, rows = [], [], []


def person(name, job, hp, side, x, y, item, ai='idle', **stats):
    base = {'blade': 'PID_REBELLIONBLADE', 'brute': 'PID_GOON'}[job]
    db['characters'].append({'id': name, 'name': name.capitalize(), 'class': job, 'hp': hp, 'base': base, 'skills': [], 'ranks': {{'blade': 'sword', 'brute': 'axe'}[job]: 'A'},
                             'stats': dict(dict.fromkeys(('str', 'mag', 'skl', 'spd', 'lck', 'def', 'res'), 0), **stats)})
    unit = {'id': name, 'character': name, 'side': side, 'x': x, 'y': y, 'items': [item]}
    if side == 'player':
        army.append(name)
        unit['deploy'] = 'join'
    else:
        unit['ai'] = ai
    units.append(unit)


# The one who strikes, the target and its column. Nobody is fast enough for a second strike. Two rows apart, so that everybody reaches one target.
for y, (user, foe, x) in enumerate((
        (('blade', 40, 'brand', dict(str=13)), dict(res=4), 2),
        (('blade', 40, 'brand', dict(str=13)), dict(res=4), 1),
        (('blade', 40, 'gust', dict(str=13)), dict(res=4), 2),
        (('blade', 40, 'rune', dict(str=13)), dict(res=4), 2),
        (('brute', 40, 'curse', dict(str=10)), {}, 1),
        (('brute', 40, 'curse', dict(str=10, lck=31)), {}, 1),
        (('brute', 60, 'doom', dict(str=10)), {}, 1))):
    person('user%d' % y, user[0], user[1], 'player', 0, 2*y, user[2], **{'spd': 20, **user[3]})
    person('foe%d' % y, 'brute', 40, 'enemy', x, 2*y, 'hatchet', **{'spd': 20, 'def': 8 if y > 3 else 30, **foe})
# These only act in the phase of the enemy.
person('user7', 'brute', 40, 'player', 7, 0, 'hatchet', spd=20, res=2)
person('foe7', 'blade', 40, 'enemy', 7, 2, 'brand', ai='hold', str=13, spd=20)
person('user8', 'brute', 40, 'player', 7, 9, 'hatchet', spd=20, **{'def': 8})
person('foe8', 'brute', 20, 'enemy', 7, 10, 'curse', ai='hold', str=10, spd=20)
rows = [['bank'] * 8 for _ in range(14)]
next(i for i in db['items'] if i['id'] == 'hatchet').update(base='IID_IRONAXE', might=5, weight=1)  # so light that nobody strikes twice
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[])
if rules:
    os.makedirs(os.path.join(out, 'res'), exist_ok=True)
    shutil.copy(rules, os.path.join(out, 'res', 'gba.luau'))
    with open(os.path.join(out, 'res', 'main.luau'), 'w', encoding='utf-8') as f:
        f.write('--!strict\nrequire("./gba").apply()\n')
    campaign['rules'] = {'runtime': 'fe10.luau@1', 'modules': ['main.luau', 'gba.luau']}
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Weapons', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'user0'}, 'events': []})
