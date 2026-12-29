"""Reads the logs of randomizer/check.sh and prints PASS/FAIL lines. usage: check.py OUT_DIR"""
import os
import re
import sys

out = sys.argv[1]


def session(name):
    s = {'last': {}, 'shops': {}, 'enemies': [], 'errors': [], 'says': []}
    for line in open(os.path.join(out, name, 'game.log'), encoding='utf-8', errors='replace'):
        if 'script mod' in line and 'failed' in line:
            s['errors'].append(line.strip())
        m = re.match(r"fe10: mod '([\w-]+)' (\w+): (.*)", line.rstrip())
        if not m:
            continue
        mod, level, text = m.groups()
        if level in ('error', 'warn'):
            s['errors'].append(mod + ': ' + text)
        if mod == 'watch':
            kind, name_, rest = (text.split(' ', 2) + ['', ''])[:3]
            if kind == 'SHOP':
                s['shops'].setdefault(name_, rest.split())
            else:
                s['last'][kind + ' ' + name_] = rest
        elif text.startswith('enemy '):
            s['enemies'].append(text)
        else:
            s['says'].append(text)
    return s


def check(name, ok, detail=''):
    print(('PASS ' if ok else 'FAIL ') + name + (' (%s)' % detail if detail else ''))


runs = {n: session(n) for n in ('new', 'again', 'foreign', 'off', 'route', 'plain')}
for n, s in runs.items():
    check('%s: no script error or warning' % n, not s['errors'], '; '.join(s['errors'][:2]))
new, again, foreign, off, route, plain = (runs[n]['last'] for n in runs)
check('the disc has values to compare with', len(off) == 16, '%d lines' % len(off))
people = [k for k in off if k.startswith('PERSON')]
check('new game: every character changed', all(new.get(k) != off[k] for k in people), new.get('PERSON PID_EDDIE', '') + ' was ' + off['PERSON PID_EDDIE'])
part = lambda v, i: v.split('|')[i]
kept = lambda v: [part(v, 1).split()[i] for i in (0, 1, 2)]
check('HP, strength and magic keep their base', all(kept(new[k]) == kept(off[k]) for k in people))
check('the other bases only change places', all(sorted(part(new[k], 1).split()) == sorted(part(off[k], 1).split()) for k in people))
check('affinities are others, from 1 to 8', all(part(new[k], 2) != part(off[k], 2) and 1 <= int(part(new[k], 2)) <= 8 for k in people))
moved = [k[11:] for k in people if part(new[k], 3) != part(off[k], 3)]
check('skills changed hands, as many as before', bool(moved) and all(len(part(new[k], 3).split()) == len(part(off[k], 3).split()) for k in people), ' '.join(moved))
check('a heron keeps his', part(new['PERSON PID_RAFIEL'], 3) == part(off['PERSON PID_RAFIEL'], 3))
check('ordinary weapons changed, Ragnell did not', new['WEAPON IID_STEELAXE'] != off['WEAPON IID_STEELAXE'] and new['WEAPON IID_RAGNELL'] == off['WEAPON IID_RAGNELL'],
      '%s was %s' % (new['WEAPON IID_STEELAXE'], off['WEAPON IID_STEELAXE']))
scripts = [k for k in off if k.startswith('SCRIPT')]
check('chapter scripts name other items and keep their size', all(new[k] != off[k] and new[k].split()[0] == off[k].split()[0] for k in scripts), new[scripts[-1]])
fixed = {'IID_COIN', 'IID_TREASUREKEY', 'IID_THANY', 'IID_MASTERPROOF', 'IID_HOLYWATER', 'IID_BLUEGEM', 'IID_DEATHCARD', 'IID_UNLOCK'}
pairs = [(a, b) for k in scripts for a, b in zip(off[k].split()[1:], new[k].split()[1:])]
check('keys, coins and the like stay', all(a == b for a, b in pairs if a in fixed))
check('the save keeps its choices when the settings change', again == new)
check('a game started without the randomizer stays as it was', foreign == off)
check('the same seed on another route gives the same tables', route == new)

classes = {}
for e in runs['route']['enemies']:
    m = re.match(r'enemy \d+ (\S+) (\S+) \S+: level \d+ -> \d+(?:, (JID_\w+))?, (.*) -> ([^,]*)', e)
    if m and m.group(3):
        classes.setdefault((m.group(2), m.group(3)), m.group(5))
check('enemies of other classes', len({b for a, b in classes if a != b}) >= 6, '%d kinds of change' % len(classes))
check('bandits stay bandits', not any('JID_BANDIT' in p for p in classes))
for kind in ('weapon', 'item'):
    a, b = runs['plain']['shops'].get(kind, []), runs['route']['shops'].get(kind, [])
    check('%s shop: another stock, as long, one-time entries in place, nothing twice' % kind,
          len(a) == len(b) > 0 and a != b and [x.partition('*')[2] for x in a] == [x.partition('*')[2] for x in b] and len(set(b)) == len(b),
          ' '.join(x[4:] for x in b))
