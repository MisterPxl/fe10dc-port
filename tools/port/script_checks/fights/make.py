"""Writes a copy of The River Post, one chapter long, with a fight on a chosen ground.
usage: make.py SAMPLE NEW_CAMPAIGN GROUND [sword|light|rider|pegasus]
GROUND: a value of the field `fight`, or a preset after a colon (:bushes), whose own scene is then used."""
import json
import os
import shutil
import sys

sample, out, ground = sys.argv[1:4]
attack = sys.argv[4] if len(sys.argv) > 4 else 'sword'
mounted = {
    'rider': ('JID_SWORDKNIGHT', 'PID_CRIMEASKNIGHT', 'IID_IRONSWORD', 'sword'),
    'pegasus': ('JID_FALCONKNIGHT', 'PID_MARCIA', 'IID_IRONLANCE', 'lance'),
}
if attack not in ('sword', 'light', *mounted):
    sys.exit('Expected sword, light, rider or pegasus')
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
    if attack == 'light':
        records['runner'].update(base='JID_LIGHTMAGE', ranks={'light': 'A'}, name='Light Mage')
        for unit in ('nell', 'ivo'):
            records[unit].update(base='PID_MICAIAH')
        records['knife'].update(base='IID_LIGHT', name='Light')
    if attack in mounted:
        job, person, weapon, rank = mounted[attack]
        records['runner'].update(base=job, ranks={rank: 'A'}, name=attack.capitalize(), move=7)
        for unit in ('nell', 'ivo'):
            records[unit].update(base=person)
        records['knife'].update(base=weapon, name=rank.capitalize())
    for weapon in ('knife', 'hatchet'):
        records[weapon].update(crit=0)  # a critical hit darkens the scene
    place = {'id': 'place', 'name': 'Some place', 'radiant': ground[1:] or 'plain'}
    if not ground.startswith(':'):
        place.update(radiant='plain', fight=ground)
    db['terrain'].append(place)


def chapter(ch):
    next(u for u in ch['units'] if u['id'] == 'sentry')['ai'] = 'idle'
    if attack in mounted:
        # Keep the target and attack coordinates. A horse cannot cross the
        # original ford at this cost and still reach the sentry.
        for row in ch['map'][:2]:
            row[2] = 'bank'
    ch['map'][0][3] = 'place'  # of the sentry, who is attacked. Nell stands on the towpath.
    ch['map'][0][4] = 'place'  # behind a cracked wall: verify.py looks at the tile without it
    ch.setdefault('places', []).append({'kind': 'wall', 'x': 4, 'y': 0, 'hp': 20})


change('campaign.json', lambda c: c.update(chapters=['crossing']))
change('database.json', database)
change('chapters/crossing.json', chapter)
