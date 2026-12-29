"""Writes a campaign with two routes: a tale of its own, whose people leave, then a question, then a route that ends before the
chapters of the other one. usage: make.py SAMPLE NEW_CAMPAIGN"""
import json
import os
import shutil
import sys

sample, out = sys.argv[1:3]
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


db, campaign = load('database.json'), load('campaign.json')
nell = next(c for c in db['characters'] if c['id'] == 'nell')
db['characters'] += [dict(nell, id=who, name=who.capitalize()) for who in ('mara', 'tove', 'finn')]
save('database.json', db)
campaign.update(chapters=['tale', 'east', 'shore', 'west'], army=['nell', 'ivo', 'mara', 'tove', 'finn'], flags=[])
save('campaign.json', campaign)
shutil.rmtree(os.path.join(out, 'chapters'))
os.mkdir(os.path.join(out, 'chapters'))


def chapter(name, lead, units, **more):
    save('chapters/%s.json' % name, dict({
        'name': name, 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 4 for _ in range(4)],
        'units': units + [{'id': 'guard', 'character': 'watch', 'side': 'enemy', 'x': 3, 'y': 3, 'items': ['hatchet'], 'ai': 'idle'}],
        'victory': {'kind': 'rout'}, 'defeat': {'kind': 'unit_lost', 'unit': lead}, 'events': [{'on': 'victory', 'speaker': lead, 'text': 'The end of %s.' % name}]}, **more))


# The bot opens the menu of the map on the tile left of the first unit: nobody stands there.
def player(who, x, deploy='join'):
    return dict({'id': who, 'character': who, 'side': 'player', 'deploy': deploy, 'x': x, 'y': 0}, **({'items': ['knife']} if deploy == 'join' else {}))


free = [{'id': 'any%d' % x, 'side': 'player', 'deploy': 'free', 'x': x, 'y': 1} for x in range(4)]  # more places than people
chapter('tale', 'nell', [player('nell', 1), player('ivo', 2), player('finn', 3)], depart=['nell', 'ivo'],
        next=[{'to': 'west', 'ask': {'text': 'Whose story comes next?', 'yes': 'Tove', 'no': 'Mara'}}])
chapter('east', 'mara', [player('mara', 1)] + free)  # Finn stays, Nell and Ivo have left
chapter('shore', 'mara', [player('mara', 1, 'forced')] + free, next=[{'end': True}])
chapter('west', 'tove', [player('tove', 1)] + free)
