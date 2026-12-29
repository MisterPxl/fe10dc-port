"""Writes a campaign of one chapter with ballistae for the player, for enemies that stand on one and for one that walks to it.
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


db = load('database.json')
db['items'] += [
    {'id': 'arbalest', 'name': 'Old Ballista', 'base': 'IID_LONGARCH', 'might': 8, 'hit': 100, 'crit': 0, 'uses': 2},
    {'id': 'great', 'name': 'Great Ballista', 'base': 'IID_IRONARCH', 'might': 6, 'hit': 100, 'crit': 0, 'uses': 5},
    {'id': 'spear', 'name': 'Spear', 'base': 'IID_IRONLANCE', 'uses': 40},
    {'id': 'bow', 'name': 'Bow', 'base': 'IID_IRONBOW', 'uses': 40}]
db['classes'] = [{'id': 'archer', 'name': 'Archer', 'move': 5, 'base': 'JID_ARCHER', 'skills': []},
                 {'id': 'flier', 'name': 'Flier', 'move': 5, 'base': 'JID_FALCONKNIGHT', 'skills': []},
                 {'id': 'runner', 'name': 'Runner', 'move': 5, 'base': 'JID_BLADE', 'skills': []}]
stats = {'str': 3, 'mag': 0, 'skl': 5, 'spd': 5, 'lck': 0, 'def': 3, 'res': 0, 'con': 9}
# Name, side, class, x, y, weapon, ai. The rows are out of reach of each other but for the ballistae.
UNITS = [
    ('gunner', 'player', 'archer', 2, 2, 'bow', None),   # on a ballista
    ('blade', 'player', 'runner', 2, 5, 'knife', None),  # on another, without the right class
    ('target', 'enemy', 'runner', 8, 2, 'knife', 'hold'),
    ('far', 'enemy', 'runner', 14, 2, 'knife', 'hold'),  # 12 tiles away
    ('wing', 'enemy', 'flier', 8, 0, 'spear', 'hold'),   # a ballista is effective against it
    ('keeper', 'enemy', 'archer', 17, 5, 'bow', 'hold'),    # on a ballista that shoots at 3 to 15 tiles
    ('walker', 'enemy', 'archer', 14, 8, 'bow', None),      # two tiles from a ballista that is free
]
db['characters'] = [{'id': who, 'name': who.capitalize(), 'class': job, 'hp': 30, 'level': 1, 'stats': stats, 'skills': [],
                     'base': {'archer': 'PID_LEONARDO', 'flier': 'PID_MARCIA'}.get(job, 'PID_EDDIE')} for who, _, job, *_ in UNITS]
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['crossing'], army=['gunner', 'blade'], flags=[], rules={'runtime': 'fe10.luau@1', 'modules': ['main.luau', 'gba.luau']})
save('campaign.json', campaign)
save('chapters/crossing.json', {
    'name': 'Ballistae', 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 20 for _ in range(10)],
    'units': [{'id': who, 'character': who, 'side': side, **({'deploy': 'join'} if side == 'player' else {}), 'x': x, 'y': y,
               'items': [item], **({'ai': ai} if ai else {})} for who, side, _, x, y, item, ai in UNITS],
    'places': [{'kind': 'ballista', 'x': 2, 'y': 2, 'item': 'arbalest'}, {'kind': 'ballista', 'x': 2, 'y': 5, 'item': 'arbalest', 'turn': 1},
               {'kind': 'ballista', 'x': 17, 'y': 5, 'item': 'great', 'turn': 3}, {'kind': 'ballista', 'x': 12, 'y': 8, 'item': 'great', 'turn': 2}],
    'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': 'gunner'}, 'events': []})
