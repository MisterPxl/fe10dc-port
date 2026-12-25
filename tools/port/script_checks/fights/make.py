"""Writes a copy of The River Post, one chapter long, with a fight on a chosen ground.
usage: make.py SAMPLE NEW_CAMPAIGN GROUND
GROUND: a value of the field `fight`, or a preset after a colon (:bushes), whose own scene is then used."""
import json
import os
import shutil
import sys

sample, out, ground = sys.argv[1:4]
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
    records['nell'].update(hp=30)
    records['watch'].update(hp=40)
    for weapon in ('knife', 'hatchet'):
        records[weapon].update(crit=0)  # a critical hit darkens the scene
    place = {'id': 'place', 'name': 'Some place', 'radiant': ground[1:] or 'plain'}
    if not ground.startswith(':'):
        place.update(radiant='plain', fight=ground)
    db['terrain'].append(place)


def chapter(ch):
    next(u for u in ch['units'] if u['id'] == 'sentry')['ai'] = 'idle'
    ch['map'][0][3] = 'place'  # of the sentry, who is attacked. Nell stands on the towpath.
    ch['map'][0][4] = 'place'  # behind a cracked wall: verify.py looks at the tile without it
    ch.setdefault('places', []).append({'kind': 'wall', 'x': 4, 'y': 0, 'hp': 20})


change('campaign.json', lambda c: c.update(chapters=['crossing']))
change('database.json', database)
change('chapters/crossing.json', chapter)
