"""Writes a copy of The River Post, one chapter long, with a wood and a fort of its own: terrains with bonuses.
usage: make.py SAMPLE LOG_LUAU NEW_CAMPAIGN VARIANT
VARIANT: own; plain, the same terrains without the bonuses; magic, Nell attacks with fire; fly, the sentry flies."""
import json
import os
import shutil
import sys

sample, log, out, variant = sys.argv[1:5]
shutil.copytree(sample, out)
os.makedirs(os.path.join(out, 'res'), exist_ok=True)
shutil.copy(log, os.path.join(out, 'res', 'main.luau'))


def change(name, edit):
    path = os.path.join(out, name)
    with open(path, encoding='utf-8') as f:
        value = json.load(f)
    edit(value)
    with open(path, 'w', encoding='utf-8') as f:
        json.dump(value, f)


def database(db):
    records = {r['id']: r for t in db.values() for r in t}
    records['runner'].update(skills=[])
    records['warden'].update(skills=[])
    records['nell'].update(level=1, hp=30, stats={'str': 6, 'mag': 6, 'skl': 9, 'spd': 10, 'lck': 7, 'def': 5, 'res': 2}, skills=[])
    records['watch'].update(level=8, hp=40, stats={'str': 10, 'mag': 0, 'skl': 20, 'spd': 8, 'lck': 5, 'def': 3, 'res': 1}, skills=[])
    records['knife'].update(might=5, hit=90, crit=0, weight=3)
    records['hatchet'].update(might=4, hit=90, crit=0, weight=3)
    if variant == 'magic':
        records['runner'].update(base='JID_FIREMAGE')
        records['nell'].update(base='PID_DAYNEFMAGE')
        records['ivo'].update(base='PID_DAYNEFMAGE')
        records['knife'].update(base='IID_FIRE')
    if variant == 'fly':
        records['warden'].update(base='JID_DRAGONKNIGHT')
    wood = {'id': 'wood', 'name': 'Old wood', 'radiant': 'bushes'}
    fort = {'id': 'fort', 'name': 'Fort', 'radiant': 'paved'}
    if variant != 'plain':
        wood.update({'avoid': 20, 'def': 1, 'res': 3})
        fort.update({'avoid': 25, 'def': 2, 'heal': 20})
    db['terrain'] += [wood, fort]


def chapter(ch):
    next(u for u in ch['units'] if u['id'] == 'sentry')['ai'] = 'idle'
    ch['map'][0][3] = 'wood'  # the sentry stands here
    ch['map'][1][3] = 'fort'  # Nell attacks from here


change('campaign.json', lambda c: c.update(chapters=['crossing'], rules={'runtime': 'fe10.luau@1', 'modules': ['main.luau']}))
change('database.json', database)
change('chapters/crossing.json', chapter)
