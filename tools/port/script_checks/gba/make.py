"""Writes a copy of The River Post, one chapter long, that plays with the rules of sdk/campaigns/rules/gba.luau.
usage: make.py SAMPLE RULES_LUAU LOG_LUAU NEW_CAMPAIGN [plain]
plain: the same project with the rules left out, to compare."""
import json
import os
import shutil
import sys

sample, rules, log, out = sys.argv[1:5]
plain = sys.argv[5:] == ['plain']
shutil.copytree(sample, out)
os.makedirs(os.path.join(out, 'res'), exist_ok=True)
shutil.copy(rules, os.path.join(out, 'res', 'gba.luau'))
with open(log, encoding='utf-8') as f:
    text = f.read()
with open(os.path.join(out, 'res', 'main.luau'), 'w', encoding='utf-8') as f:
    f.write(text.replace('local rules = true', 'local rules = false') if plain else text)


def change(name, edit):
    path = os.path.join(out, name)
    with open(path, encoding='utf-8') as f:
        value = json.load(f)
    edit(value)
    with open(path, 'w', encoding='utf-8') as f:
        json.dump(value, f)


def database(db):
    records = {r['id']: r for t in db.values() for r in t}
    records['runner'].update(skills=[])
    records['warden'].update(base='JID_AXARMOR', skills=[])  # an armored class
    # The weapons are heavier than either carries: 7 and 2 too much by strength, 1 and 7 by constitution. 7 is more
    # than the speed of Nell, which stops at 0.
    records['nell'].update(
        level=1, hp=30, stats={'str': 2, 'mag': 0, 'skl': 9, 'spd': 6, 'lck': 7, 'def': 5, 'res': 0, 'con': 8},
        growths={'hp': 40, 'str': 45, 'mag': 0, 'skl': 50, 'spd': 55, 'lck': 35, 'def': 30, 'res': 25}, skills=[])
    records['watch'].update(
        level=8, hp=30, stats={'str': 10, 'mag': 0, 'skl': 4, 'spd': 8, 'lck': 5, 'def': 3, 'res': 0, 'con': 5}, skills=[])
    records['knife'].update(might=4, hit=50, crit=0, weight=9, effective=['armor'])
    records['hatchet'].update(might=2, hit=70, crit=0, weight=12, effective=['dragon'])  # Nell is none


def chapter(ch):
    next(u for u in ch['units'] if u['id'] == 'sentry')['ai'] = 'idle'


def manifest(c):
    c.update(chapters=['crossing'], rules={'runtime': 'fe10.luau@1', 'modules': ['main.luau', 'gba.luau']})


change('campaign.json', manifest)
change('database.json', database)
change('chapters/crossing.json', chapter)
