"""Writes a campaign of two chapters where units of other sides join the army in a talk.
usage: make.py SAMPLE NEW_CAMPAIGN"""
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


def member(who, deploy, x, y, items=()):
    u = {'id': who, 'character': who, 'side': 'player', 'deploy': deploy, 'x': x, 'y': y}
    if deploy == 'join':
        u['items'] = list(items)
    return u


def other(who, side, x, y, items, turn=None):
    u = {'id': who, 'character': who, 'side': side, 'x': x, 'y': y, 'items': items, 'ai': 'idle'}
    if turn:
        u['turn'] = turn
    return u


def chapter(name, units, talks, victory, flags=(), more=()):
    moments = [{'id': '%s_%s' % pair, 'on': 'talk', 'unit': pair[0], 'with': pair[1], 'joins': True} for pair in talks]
    moments += more
    for m in moments:
        if m['id'] in flags:
            m['set'] = [flags[m['id']]]
    save('chapters/%s.json' % name, {
        'name': name.capitalize(), 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 10] * 7, 'units': units,
        'victory': victory, 'defeat': {'kind': 'unit_lost', 'unit': 'nell'}, 'moments': moments,
        'events': [{'on': 'victory', 'speaker': 'nell', 'text': 'Done.'}] +
                  [{'on': m['id'], 'speaker': m['with'], 'text': 'I am %s.' % m['with'].capitalize(), 'side': 'left'} for m in moments] +
                  [{'on': on, 'if': flag, 'speaker': 'nell', 'text': 'I am %s.' % flag.capitalize(), 'side': 'left'} for on in ('start', 'victory') for flag in ALL] +
                  [dict({'on': on, 'speaker': 'nell', 'side': 'left', 'text': 'I am Un%s.' % c['unless']}, **c) for on in ('start', 'victory')
                   for c in ({'unless': 'swayed'}, {'if': 'greeted', 'unless': 'missed'})]})


ALL = ['swayed', 'greeted', 'missed']  # by a talk that recruits, by one that a recruit starts, by nobody
army = ['nell', 'rory', 'pia', 'olin', 'ivo', 'dana', 'wren', 'mara', 'tess', 'greta']
people = army + ['vera']
db = load('database.json')
db['characters'] = [{'id': m, 'name': m.capitalize(), 'class': 'warden' if m == 'tess' else 'runner', 'hp': 1 if m == 'tess' else 18,
                     'base': 'PID_GOON' if m == 'tess' else 'PID_EDDIE', 'skills': []} for m in people]
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['first', 'second'], army=army, flags=ALL)
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))

# Vera is an ally whom Ivo can talk to once he has joined.
# Nell or Rory can win Ivo over, Pia Dana, an ally, and Wren, who arrives at turn 2. Olin defeats Tess before anybody talks to her, and nobody
# talks to Mara.
chapter('first', [
    member('nell', 'join', 0, 0), member('rory', 'join', 0, 2), member('pia', 'join', 0, 6), member('olin', 'join', 0, 4, ['knife']),
    other('ivo', 'enemy', 3, 0, ['knife', 'lamp']), other('dana', 'ally', 4, 6, ['lamp']), other('vera', 'ally', 6, 0, []), other('wren', 'enemy', 5, 5, ['knife'], 2),
    other('mara', 'enemy', 9, 0, ['knife']), other('tess', 'enemy', 3, 4, ['hatchet'])],
    [('nell', 'ivo'), ('rory', 'ivo'), ('pia', 'dana'), ('pia', 'wren'), ('nell', 'mara'), ('nell', 'tess')],
    {'kind': 'arrive', 'unit': 'nell', 'x': 1, 'y': 0}, {'nell_ivo': 'swayed', 'ivo_vera': 'greeted', 'nell_mara': 'missed'},
    [{'id': 'ivo_vera', 'on': 'talk', 'unit': 'ivo', 'with': 'vera'}])
# Mara and Tess must stand here, but are not in the army. The rout ends with the last enemy, who joins.
chapter('second', [member('nell', 'forced', 0, 4), member('ivo', 'forced', 2, 4), member('dana', 'forced', 4, 4), member('wren', 'forced', 6, 4),
                   member('mara', 'forced', 0, 6), member('tess', 'forced', 2, 6), other('greta', 'enemy', 2, 2, ['knife'])],
        [('nell', 'greta')], {'kind': 'rout'})
