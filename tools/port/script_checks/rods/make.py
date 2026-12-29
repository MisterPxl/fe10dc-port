"""Writes a campaign of one chapter with a row for each staff that does not only heal its neighbor, and for each far tome.
The user is in column 0, the one it is for in column 1 or 6. usage: make.py SAMPLE NEW_CAMPAIGN all|restore
restore: an enemy with a staff of silence instead, a mage and a healer with the staff that cures. Whoever carries the
staff that cures is cured as the turn starts, as on the disc."""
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


# Item of the disc, who it is for, the column of that unit. The user of row i is user<i>, the other friend<i> or foe<i>.
ROWS = [('IID_SILENCE', 'foe', 6), ('IID_SLEEP', 'foe', 6), ('IID_RESCUE', 'friend', 6), ('IID_HAMMERNE', 'friend', 1),
        ('IID_MSHIELD', 'friend', 1), ('IID_REBLOW', 'friend', 6), ('IID_RESERVE', 'friend', 6), ('IID_UNLOCK', 'door', 1),
        ('IID_TORCH', '', 0), ('IID_THUNDERSTORM', 'foe', 6), ('IID_PURGE', 'foe', 6)]
if way == 'restore':
    ROWS = [('IID_THUNDERSTORM', '', 0), ('IID_REST', '', 0)]
db = load('database.json')
db['classes'] += [{'id': 'user', 'name': 'User', 'move': 5, 'base': 'JID_PRIEST_F', 'ranks': {'staff': 'S'}, 'skills': []},
                  {'id': 'mage', 'name': 'Mage', 'move': 5, 'base': 'JID_THUNDERMAGE_F', 'ranks': {'thunder': 'A'}, 'skills': []},
                  {'id': 'monk', 'name': 'Monk', 'move': 5, 'base': 'JID_LIGHTMAGE', 'ranks': {'light': 'A'}, 'skills': []},
                  {'id': 'friend', 'name': 'Friend', 'move': 5, 'base': 'JID_BLADE', 'caps': {'hp': 60}}]
army, units, places, rows = [], [], [], []


def person(name, job, hp, base, side, x, y, items, **more):
    db['characters'].append({'id': name, 'name': name.capitalize(), 'class': job, 'hp': hp, 'base': base, 'skills': []} | more)
    unit = {'id': name, 'character': name, 'side': side, 'x': x, 'y': y, 'items': items}
    if side == 'player':
        army.append(name)
        unit['deploy'] = 'join'
    else:
        unit['ai'] = 'idle'
    units.append(unit)


for i, (item, other, x) in enumerate(ROWS):
    rows.append(['bank'] * 8)
    db['items'].append({'id': 'rod%d' % i, 'name': item[4:].capitalize(), 'uses': 9, 'base': item})
    job, base, rank = {'IID_THUNDERSTORM': ('mage', 'PID_ELAICE', 'thunder'), 'IID_PURGE': ('monk', 'PID_MICAIAH', 'light')}.get(item, ('user', 'PID_LAURA', 'staff'))
    person('user%d' % i, job, 20, base, 'player', 0, i, ['rod%d' % i], ranks={rank: 'S' if rank == 'staff' else 'A'}, stats={'mag': 12, 'skl': 12})
    if other == 'foe':
        person('foe%d' % i, 'warden', 40, 'PID_GOON', 'enemy', x, i, ['hatchet'])
    elif other == 'friend':
        person('friend%d' % i, 'friend', 60, 'PID_EDDIE', 'player', x, i, ['knife'])
    elif other == 'door':
        places.append({'kind': 'door', 'x': x, 'y': i})
if way == 'restore':
    db['items'].append({'id': 'hush', 'name': 'Hush', 'uses': 9, 'base': 'IID_SILENCE', 'hit': 200})
    person('foe0', 'user', 20, 'PID_LAURA', 'enemy', 6, 0, ['hush'], ranks={'staff': 'S'}, stats={'mag': 12, 'skl': 12})
    units[-1]['ai'] = 'advance'
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=army, flags=[])
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Rods', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': rows, 'units': units, 'places': places,
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'user0'}, 'events': []})
