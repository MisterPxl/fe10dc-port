"""Writes a campaign of three chapters whose player units arrive at a turn.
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


def member(who, deploy, x, y, turn=None, items=None):
    u = {'id': who or 'place_%d_%d' % (x, y), 'side': 'player', 'deploy': deploy, 'x': x, 'y': y}
    if who:
        u['character'] = who
    if deploy == 'join':
        u['items'] = items or []
    if turn:
        u['turn'] = turn
    return u


def foe(x, y, ai):
    return {'id': 'foe', 'character': 'foe', 'side': 'enemy', 'x': x, 'y': y, 'items': ['hatchet'], 'ai': ai}


def chapter(name, units, victory, leader):
    save('chapters/%s.json' % name, {
        'name': name.capitalize(), 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 10] * 7, 'units': units,
        'victory': dict(victory, x=1, y=0), 'defeat': {'kind': 'unit_lost', 'unit': leader},
        'events': [{'on': 'victory', 'speaker': 'nell', 'text': 'Done.'}]})


army = ['nell', 'ivo', 'wren', 'rory', 'ash', 'mara', 'olin', 'dana', 'pia']
db = load('database.json')
db['characters'] = (
    [{'id': m, 'name': m.capitalize(), 'class': 'runner', 'hp': 1 if m == 'ash' else 18, 'base': 'PID_EDDIE', 'skills': []} for m in army] +
    [{'id': 'foe', 'name': 'Foe', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'}])
next(i for i in db['items'] if i['id'] == 'hatchet').update(might=60, hit=255)
save('database.json', db)
campaign = load('campaign.json')
campaign.update(chapters=['first', 'second', 'third'], army=army, flags=[])
save('campaign.json', campaign)
for name in os.listdir(os.path.join(out, 'chapters')):
    os.remove(os.path.join(out, 'chapters', name))

# Nell waits on Wren's tile. Ash dies in his first turn. Nell wins at turn 3, before Mara and Olin come.
chapter('first', [
    member('nell', 'join', 0, 0), member('ivo', 'join', 0, 2, 2, ['lamp']), member('wren', 'join', 3, 0, 2),
    member('rory', 'join', 0, 4, 2), member('ash', 'join', 8, 6, 2), member('mara', 'join', 6, 0, 9, ['knife']),
    member('olin', 'join', 6, 2, 9), foe(9, 6, 'hold')], {'kind': 'arrive', 'unit': 'nell'}, 'nell')
# The free places of the start must leave Nell and Wren, who come later, and take Ivo and Rory. Mara and Olin fill the places of
# turn 3, the one of the dead Ash first. Nell, who comes at turn 2, seizes at turn 3.
chapter('second', [
    member('dana', 'join', 0, 4), member(None, 'free', 2, 4), member(None, 'free', 2, 2), member('nell', 'forced', 0, 0, 2),
    member('wren', 'forced', 4, 4, 3), member('ash', 'forced', 6, 0, 3), member(None, 'free', 6, 2, 3), foe(9, 6, 'idle')],
    {'kind': 'seize', 'unit': 'nell'}, 'dana')
# The unit of the Seize joins at turn 2.
chapter('third', [member('dana', 'forced', 0, 4), member('pia', 'join', 0, 0, 2), foe(9, 6, 'idle')], {'kind': 'seize', 'unit': 'pia'}, 'dana')
