"""Writes a copy of The River Post, one chapter long, where Nell rides and fights with sword and lance.
usage: make.py SAMPLE NEW_CAMPAIGN [CLASS]
CLASS: the disc's class to look like with the lance, JID_LANCEKNIGHT if absent."""
import json
import os
import shutil
import sys

sample, out, *other = sys.argv[1:]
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
    records['runner'].update(base='JID_SWORDKNIGHT', move=7, ranks={'sword': 'A', 'lance': 'A'}, looks={'lance': (other or ['JID_LANCEKNIGHT'])[0]})
    records['nell'].update(base='PID_CRIMEASKNIGHT', hp=40)
    records['ivo'].update(base='PID_CRIMEASKNIGHT')
    records['watch'].update(hp=40)
    records['knife'].update(base='IID_IRONSWORD')
    db['items'].append({'id': 'spear', 'name': 'Spear', 'uses': 30, 'base': 'IID_IRONLANCE'})


def chapter(ch):
    units = {u['id']: u for u in ch['units']}
    units['sentry'].update(ai='idle', x=1, y=1)  # next to Nell: a rider is slow in the river
    units['courier']['items'].insert(1, 'spear')


def manifest(c):
    c.update(chapters=['crossing'])


change('campaign.json', manifest)
change('database.json', database)
change('chapters/crossing.json', chapter)
