"""Writes a campaign of two chapters, the second with preparations.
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


def member(who, deploy, x, y, turn=None):
    u = {'id': who or 'place_%d_%d' % (x, y), 'side': 'player', 'deploy': deploy, 'x': x, 'y': y}
    if who:
        u['character'] = who
    if deploy == 'join':
        u['items'] = ['lamp'] if who == 'dana' else []
    if turn:
        u['turn'] = turn
    return u


def chapter(name, units, events, **more):
    foe = {'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': 9, 'y': 6, 'items': ['hatchet'], 'ai': 'idle'}
    save('chapters/%s.json' % name, {
        'name': name.capitalize(), 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 10] * 7, 'units': units + [foe],
        'victory': {'kind': 'arrive', 'unit': 'nell', 'x': 1, 'y': 0}, 'defeat': {'kind': 'unit_lost', 'unit': 'nell'},
        'events': [dict({'on': on, 'speaker': 'nell', 'text': text}, **({'background': 'black'} if on == 'intro' else {})) for on, text in events], **more})


army = ['nell', 'rory', 'pia', 'ivo', 'wren', 'dana', 'mara', 'tess']
db = load('database.json')
db['characters'] = (
    [{'id': m, 'name': m.capitalize(), 'class': 'runner', 'hp': 18, 'base': 'PID_EDDIE', 'skills': []} for m in army] +
    [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'}])
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['first', 'second'], army=army, flags=[])
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))

chapter('first', [member(who, 'join', 0 if i < 6 else 1, i if i < 6 else 6) for i, who in enumerate(army) if who != 'tess'], [('victory', 'Done.')])
# Nell and Tess, who joins here, stand on their tiles; Wren comes at turn 2, and one more place opens then. Three places are the player's choice.
chapter('second', [member('nell', 'forced', 0, 4), member('tess', 'join', 0, 6), member(None, 'free', 2, 4), member(None, 'free', 4, 4), member(None, 'free', 2, 6),
                   member('wren', 'forced', 6, 4, 2), member(None, 'free', 6, 6, 2)],
        [('intro', 'Who comes with me?'), ('start', 'Here we go.'), ('victory', 'Done.')], preparations=True)
