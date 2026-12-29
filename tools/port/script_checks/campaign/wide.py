"""Writes a campaign that uses every chapter slot and every kind of unit and goal, and the bot script that
runs through it. The bot forces each win: this checks the files and the chain, not the battles.
usage: wide.py SAMPLE NEW_CAMPAIGN BOT_SCRIPT [CHAPTERS]"""
import json
import os
import shutil
import sys

sample, out, bot = sys.argv[1:4]
count = int(sys.argv[4]) if sys.argv[4:] else 78
# A save remembers 59 chapters. With more than those of the disc, the way leads from the 20th past some that nobody plays.
fork, other = (20, count - 30) if count > 54 else (0, 0)
shutil.copytree(sample, out)


def load(name):
    with open(os.path.join(out, name), encoding='utf-8') as f:
        return json.load(f)


def save(name, value):
    with open(os.path.join(out, name), 'w', encoding='utf-8') as f:
        json.dump(value, f)


campaign, db = load('campaign.json'), load('database.json')
army = ['nell'] + ['p%d' % i for i in range(1, count)]
db['characters'] = [c for c in db['characters'] if c['id'] != 'ivo'] + [
    {'id': p, 'name': 'Recruit ' + p[1:], 'class': 'runner', 'hp': 16, 'base': 'PID_EDDIE'} for p in army[1:]]
db['characters'].append({'id': 'guard', 'name': 'Guard', 'class': 'warden', 'hp': 30, 'base': 'PID_GOON'})
flags = ['f%d' % i for i in range(96)]
names, steps = [], ['wait 5830']
for n in range(count):
    unit = lambda i, x, y, **more: dict({'id': i, 'side': 'player', 'x': x, 'y': y}, **more)
    units = [unit('lead', 1, 1, character='nell', deploy='forced' if n else 'join', **({} if n else {'items': ['knife']})),
             unit('foe', 5, 4, character='watch', side='enemy', items=['hatchet']),
             unit('friend', 0, 4, character='guard', side='ally', items=[]),
             unit('stranger', 0, 5, character='guard', side='other', items=[])]
    if n:
        units += [unit('new', 2, 1, character=army[n], deploy='join', items=['knife', 'lamp']), unit('spare', 1, 2, deploy='free')]
    goal = [{'kind': 'rout'}, {'kind': 'seize', 'unit': 'lead', 'x': 4, 'y': 0}, {'kind': 'arrive', 'unit': 'lead', 'x': 4, 'y': 0}][n % 3]
    if n == 0:
        goal['set'] = [flags[0], flags[-1]]
    names.append('c%d' % (n + 1))
    save('chapters/c%d.json' % (n + 1), {
        'name': 'Chapter %d' % (n + 1),
        # every seventh one on the scene of the disc
        'radiant': {'map': 'bmap0101', 'x': 10, 'y': 10} if n % 7 == 1 else {'map': 'flat', 'x': 7, 'y': 6},
        'map': [['bank', 'path', 'ford', 'bank', 'path', 'bank']] * 6,
        'units': units, 'victory': goal, 'defeat': {'kind': 'unit_lost', 'unit': 'lead'},
        'events': [{'on': 'start', 'speaker': 'watch', 'text': 'The last flag is set.', 'if': flags[-1]},
                   {'on': 'start', 'speaker': 'watch', 'text': 'Never shown.', 'if': flags[1]}],
        **({'next': [{'to': 'c%d' % (n + 2), 'if': flags[1]}, {'to': 'c%d' % (other + 1)}]} if n + 1 == fork else {'next': [{'end': True}]} if n + 1 == other else {}),
        **({'music': 'BGM_PRO01'} if n == 60 else {})})
    if fork <= n < other:
        continue
    steps += ['need 1 40 9000', 'shot'] if n == 1 else []  # the line of the last flag
    steps += ['need 0 40 9000', 'press 0x200 4 40', 'press 0x200 4 40', 'wait 60', 'shot', 'winafter 1', 'pick 0x800 End', 'wait 500',
              'press 0x200 4 90', 'press 0x8 4 60', 'press 0x100 4 60']  # the save screen: cancel, Yes
campaign.update(chapters=names, army=army, flags=flags)
save('campaign.json', campaign)
save('database.json', db)
# the ending shows two survivors at a time
steps += ['press 0x100 4 300', 'shot'] * (count//2 + 4) + ['press 0x100 60 160', 'shot', 'quit']
with open(bot, 'w', newline='\n') as f:
    f.write('\n'.join(steps) + '\n')
