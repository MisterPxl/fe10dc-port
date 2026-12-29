"""Writes a campaign of twelve small chapters, each of which tries the ways of the field `next`. The wrong ones lead to a trap.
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


db = load('database.json')
for who in db['characters']:
    if who['id'] in ('nell', 'ivo'):
        who['level'] = 4
db['items'].append({'id': 'maul', 'name': 'Maul', 'uses': 40, 'base': 'IID_BRONZEAXE', 'might': 60, 'hit': 200})
db['items'].append({'id': 'needle', 'name': 'Needle', 'uses': 40, 'base': 'IID_IRONSWORD', 'might': 60, 'hit': 200})
save('database.json', db)

ask = {'text': 'A path leaves the road here. Take it?', 'yes': 'Take the path', 'no': 'Stay on the road'}
# In play order. The right ones: fight, yes, no, flag, dead, levels, gained, last.
CHAPTERS = {
    'fight': {'next': [{'to': 'trap_flag', 'if': 'never'}, {'to': 'trap_flag', 'turns': 1}, {'to': 'yes', 'ask': ask}]},       # the player says yes, Nell gains a level, Ivo dies
    'trap_yes': {},
    'yes': {'next': [{'to': 'trap_no', 'ask': {'text': 'Turn back?'}}]},                      # the player says no: the next one
    'no': {'next': [{'to': 'trap_flag', 'unless': 'seen'}, {'to': 'trap_flag', 'flags': {'of': ['seen', 'never', 'fought'], 'most': 1}},
                    {'to': 'flag', 'if': 'seen', 'flags': {'of': ['seen', 'never', 'fought'], 'most': 2}}]},    # its victory sets the flag
    'trap_no': {}, 'trap_flag': {},
    'flag': {'next': [{'to': 'trap_dead', 'levels': {'of': ['nell', 'ivo'], 'least': 6}}, {'to': 'levels', 'turns': 1, 'levels': {'of': ['ivo', 'nell'], 'least': 5}}]},
    'trap_dead': {},
    'levels': {'next': [{'to': 'trap_gained', 'gained': {'of': ['ivo'], 'above': ['nell']}}, {'to': 'last', 'gained': {'of': ['nell'], 'above': ['ivo']}}]},
    'trap_levels': {}, 'trap_gained': {}, 'last': {}}
campaign = load('campaign.json')
campaign.update(chapters=list(CHAPTERS), army=['nell', 'ivo'], flags=['never', 'seen', 'fought'])
save('campaign.json', campaign)
shutil.rmtree(os.path.join(out, 'chapters'))
os.mkdir(os.path.join(out, 'chapters'))
for name, more in CHAPTERS.items():
    first = name == 'fight'
    units = [dict({'id': 'nell', 'character': 'nell', 'side': 'player', 'deploy': 'join' if first else 'forced', 'x': 1, 'y': 0}, **({'items': ['needle']} if first else {})),
             {'id': 'guard', 'character': 'watch', 'side': 'enemy', 'x': 3, 'y': 3, 'items': ['hatchet'], 'ai': 'idle'}]
    if first:
        units += [{'id': 'ivo', 'character': 'ivo', 'side': 'player', 'deploy': 'join', 'x': 0, 'y': 3, 'items': []},
                  {'id': 'prey', 'character': 'watch', 'side': 'enemy', 'x': 2, 'y': 0, 'items': ['hatchet'], 'ai': 'idle'},
                  {'id': 'killer', 'character': 'watch', 'side': 'enemy', 'x': 1, 'y': 3, 'items': ['maul'], 'ai': 'hold'}]
    victory = {'kind': 'rout'}
    if name in ('no', 'fight'):
        victory['set'] = ['seen' if name == 'no' else 'fought']
    events = [{'on': 'victory', 'speaker': 'nell', 'text': f'The end of {name}.'}]
    if name == 'yes':
        events[0]['side'] = 'left'  # the scene that the player skips
    save(f'chapters/{name}.json', dict({'name': name, 'radiant': {'map': 'flat', 'x': 7, 'y': 6}, 'map': [['bank'] * 4 for _ in range(4)], 'units': units,
                                        'victory': victory, 'defeat': {'kind': 'unit_lost', 'unit': 'nell'}, 'events': events}, **more))
