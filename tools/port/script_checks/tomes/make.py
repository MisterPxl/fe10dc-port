"""Writes a campaign of one chapter with a row for each thing the field `effect` of an item does.
The user is in column 0. usage: make.py SAMPLE NEW_CAMPAIGN MIGHT [RULES]
MIGHT is that of the tome that halves: it must change nothing. RULES: gba.luau, to play with it."""
import json
import os
import shutil
import sys

sample, out, might = sys.argv[1:4]
rules = sys.argv[4] if len(sys.argv) > 4 else ''
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


db = load('database.json')
high = dict.fromkeys(('hp', 'str', 'mag', 'skl', 'spd', 'lck', 'def', 'res'), 60)
db['classes'] += [{'id': 'druid', 'name': 'Druid', 'move': 5, 'base': 'JID_DRUID', 'ranks': {'dark': 'A'}, 'caps': high, 'skills': []},
                  {'id': 'blade', 'name': 'Blade', 'move': 5, 'base': 'JID_BLADE', 'caps': high, 'skills': []},
                  {'id': 'brute', 'name': 'Brute', 'move': 1, 'base': 'JID_FIGHTER', 'caps': high, 'skills': []}]
db['items'] += [{'id': 'leech', 'name': 'Leech', 'uses': 20, 'base': 'IID_WORM', 'might': 8, 'crit': 0, 'effect': 'drains'},
                {'id': 'moon', 'name': 'Moon', 'uses': 20, 'base': 'IID_WORM', 'might': 0, 'crit': 0, 'effect': 'pierces'},
                {'id': 'dud', 'name': 'Dud', 'uses': 20, 'base': 'IID_WORM', 'might': 0, 'crit': 0},
                {'id': 'dusk', 'name': 'Dusk', 'uses': 20, 'base': 'IID_WORM', 'might': int(might), 'crit': 100, 'effect': 'halves'},
                {'id': 'night', 'name': 'Night', 'uses': 20, 'base': 'IID_FENRIR', 'might': int(might), 'crit': 100, 'effect': 'halves'},
                {'id': 'needle', 'name': 'Needle', 'uses': 20, 'base': 'IID_IRONSWORD', 'might': 5, 'crit': 0, 'effect': 'pierces'},
                {'id': 'dry', 'name': 'Dry', 'uses': 20, 'base': 'IID_WORM', 'might': 3, 'crit': 100, 'effect': 'pierces'}]
army, units, rows = [], [], []


def person(name, job, hp, side, x, y, item, ai='idle', **stats):
    base = {'druid': 'PID_REBELLIONDRUID', 'blade': 'PID_REBELLIONBLADE', 'brute': 'PID_GOON'}[job]
    db['characters'].append({'id': name, 'name': name.capitalize(), 'class': job, 'hp': hp, 'base': base, 'skills': [], 'ranks': {{'druid': 'dark', 'blade': 'sword', 'brute': 'axe'}[job]: 'A'},
                             'stats': dict(dict.fromkeys(('str', 'mag', 'skl', 'spd', 'lck', 'def', 'res'), 0), **stats)})
    unit = {'id': name, 'character': name, 'side': side, 'x': x, 'y': y, 'items': [item]}
    if side == 'player':
        army.append(name)
        unit['deploy'] = 'join'
    else:
        unit['ai'] = ai
    units.append(unit)


# The one who strikes, the target and its column. Nobody is fast enough for a second strike but the user of row 4.
# A weapon that is too heavy for its user takes speed: the hatchet does for these targets.
for y, (user, foe, x) in enumerate((
        (('druid', 40, 'leech', dict(mag=12, spd=20)), ('brute', 40, 'hatchet', dict(res=3, spd=20)), 2),
        (('druid', 40, 'moon', dict(mag=12, spd=20)), ('brute', 40, 'hatchet', dict(res=30, spd=20)), 2),
        (('druid', 40, 'dud', dict(mag=12, spd=20)), ('brute', 40, 'hatchet', dict(res=30, spd=20)), 2),
        (('druid', 40, 'dusk', dict(mag=1, spd=20)), ('brute', 41, 'hatchet', dict(res=30, spd=20)), 2),
        (('druid', 40, 'dusk', dict(mag=1, spd=50)), ('brute', 41, 'hatchet', dict(res=30)), 2),
        (('druid', 40, 'dry', dict(mag=2, spd=20)), ('brute', 40, 'hatchet', dict(res=30, spd=20)), 2))):
    rows.append(['bank'] * 8)
    person('user%d' % y, user[0], user[1], 'player', 0, y, user[2], **user[3])
    person('foe%d' % y, foe[0], foe[1], 'enemy', x, y, foe[2], **foe[3])
# With a sword, on the other side: a neighbor there is out of the reach of the tomes.
person('user6', 'blade', 40, 'player', 7, 0, 'needle', str=6, spd=20)
person('foe6', 'brute', 40, 'enemy', 6, 0, 'hatchet', spd=40, **{'def': 40})
# These two only act in the phase of the enemy: one is struck by hand and answers, the other from afar.
rows += [['bank'] * 8 for _ in range(13)]
person('user7', 'druid', 40, 'player', 0, 9, 'moon', mag=12, spd=20)
person('foe7', 'brute', 40, 'enemy', 1, 9, 'hatchet', ai='hold', str=4, res=30, spd=20)
person('user8', 'blade', 41, 'player', 0, 18, 'knife', spd=20, res=30)
person('foe8', 'druid', 40, 'enemy', 7, 18, 'night', ai='hold', mag=1, spd=20)
# This one has a choice: whom it kills only because it pierces, or whom any tome would wound.
person('foe9', 'druid', 40, 'enemy', 7, 3, 'moon', ai='hold', mag=12, spd=20)
person('user9', 'blade', 13, 'player', 6, 2, 'knife', spd=20, res=30)
person('user10', 'blade', 40, 'player', 6, 4, 'knife', spd=20)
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
    'name': 'Tomes', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'user0'}, 'events': []})
