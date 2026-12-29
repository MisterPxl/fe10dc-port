"""Writes a copy of The River Post, one chapter long, where Nell fights with a battle model of her own.
usage: make.py SAMPLE NEW_CAMPAIGN ART_FOLDER RECIPE [lance]
RECIPE: hers. Without "lance", her enemy has the recipe green, made from the same model of the disc."""
import json
import os
import shutil
import sys

sample, out, art, recipe, *lance = sys.argv[1:]
shutil.copytree(sample, out)
shutil.copytree(art, os.path.join(out, 'art'), dirs_exist_ok=True)


def change(name, edit):
    path = os.path.join(out, name)
    with open(path, encoding='utf-8') as f:
        value = json.load(f)
    edit(value)
    with open(path, 'w', encoding='utf-8') as f:
        json.dump(value, f)


def database(db):
    records = {r['id']: r for t in db.values() for r in t}
    records['runner'].update(base='JID_SOLDIER' if lance else 'JID_FIGHTER', move=7, ranks={'lance' if lance else 'axe': 'A'})
    records['nell'].update(base='PID_REBELLIONFIGHTER', hp=28, model=recipe + '.model')
    records['ivo'].update(base='PID_REBELLIONFIGHTER')
    records['watch'].update(hp=40, **({} if lance else {'model': 'green.model'}))
    records['knife'].update(base='IID_IRONLANCE' if lance else 'IID_IRONAXE')


def chapter(ch):
    units = {u['id']: u for u in ch['units']}
    units['sentry'].update(ai='idle', x=1, y=1)


change('campaign.json', lambda c: c.update(chapters=['crossing']))
change('database.json', database)
change('chapters/crossing.json', chapter)
