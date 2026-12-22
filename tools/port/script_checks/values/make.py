"""Writes a copy of The River Post, one chapter long, whose records change every number a project can change.
usage: make.py SAMPLE NEW_CAMPAIGN"""
import json
import os
import shutil
import sys

sample, out = sys.argv[1:3]
shutil.copytree(sample, out)


def change(name, edit):
    path = os.path.join(out, name)
    with open(path, encoding='utf-8') as f:
        value = json.load(f)
    edit(value)
    with open(path, 'w', encoding='utf-8') as f:
        json.dump(value, f)


def database(db):
    records = {r['id']: r for t in db.values() for r in t}
    # Above the 30 HP of the Myrmidon, below its 20 strength. Swords up to B instead of A.
    records['runner'].update(caps={'hp': 40, 'str': 9}, ranks={'sword': 'B'}, skills=['SID_VANTAGE'])
    records['nell'].update(
        level=7, hp=31, stats={'str': 9, 'mag': 3, 'skl': 12, 'spd': 13, 'lck': 6, 'def': 8, 'res': 4, 'con': 11},
        growths={'hp': 100, 'str': 100, 'mag': 0, 'skl': 100, 'spd': 0, 'lck': 0, 'def': 100, 'res': 0},
        ranks={'sword': 'C'}, skills=['SID_NIHIL', 'SID_CELERITY'])
    records['ivo'].update(ranks={'sword': 'E'}, skills=[])
    records['watch'].update(level=3, hp=40, stats={'str': 5, 'skl': 6, 'spd': 9, 'lck': 2, 'def': 4})
    records['knife'].update(might=7, hit=70, crit=9, weight=12, rank='D')
    db['items'] += [dict(records['knife'], id='rank_%s' % r.lower(), rank=r) for r in 'ECB']


def chapter(ch):
    next(u for u in ch['units'] if u.get('character') == 'ivo')['items'] = []  # a weapon would raise his rank


change('campaign.json', lambda c: c.update(chapters=['crossing']))
change('database.json', database)
change('chapters/crossing.json', chapter)
