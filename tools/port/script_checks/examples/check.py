"""Reads the logs of examples/check.sh and prints PASS/FAIL lines. usage: check.py OUT_DIR"""
import os
import re
import sys

out = sys.argv[1]


def session(name):
    s = {'units': {}, 'strikes': [], 'triangle': set(), 'texts': {}, 'enemies': [], 'joined': {}, 'grudge': [], 'errors': [], 'mark': ''}
    for line in open(os.path.join(out, name, 'game.log'), encoding='utf-8', errors='replace'):
        m = re.match(r"fe10: mod '(\w+)' (\w+): (.*)", line.rstrip())
        if 'script mod' in line and 'failed' in line:
            s['errors'].append(line.strip())
        if not m:
            continue
        mod, level, text = m.groups()
        if level in ('error', 'warn'):
            s['errors'].append(mod + ': ' + text)
        kind, _, rest = text.partition(' ')
        if mod == 'watch' and kind == 'UNIT':
            mark, unit, side, pid, lv, hp, stats, items, skills = rest.split('|')
            s['units'].setdefault(mark, {})[int(unit)] = dict(
                side=int(side), pid=pid, level=int(lv), hp=int(hp), stats=[int(v) for v in stats.split()],
                items=items.split(), skills=skills.split())
        elif mod == 'watch' and kind == 'AT':
            s['mark'] = rest
        elif mod == 'watch' and kind == 'TEXT':
            s['texts'].update([rest.split('|', 1)])
        elif mod == 'watch' and kind == 'STRIKE':
            a, d, result, damage, hp, nullified = rest.split()
            s['strikes'].append(dict(a=int(a), d=int(d), result=result, damage=int(damage), hp=int(hp), nullified=nullified == 'true', mark=s['mark']))
        elif mod == 'watch' and kind == 'TRIANGLE':
            s['triangle'].add(tuple(int(v) for v in rest.split()))
        elif mod == 'randomizer' and kind == 'enemy':
            s['enemies'].append(rest)
        elif mod == 'randomizer' and kind == 'joined':
            s['joined'][rest.split(':')[0]] = rest
        elif mod == 'custom_skill_demo' and kind == 'Grudge:':
            s['grudge'].append([int(v) for v in re.findall(r'-?\d+', rest)])
    return s


def check(name, ok, detail=''):
    print(('PASS ' if ok else 'FAIL ') + name + (' (%s)' % detail if detail else ''))


def side(s, mark, number):
    return {k: u for k, u in s['units'].get(mark, {}).items() if u['side'] == number}


runs = {n: session(n) for n in ('off', 'a', 'b', 'c', 'r', 'moff', 'ma', 'mc') if os.path.isdir(os.path.join(out, n))}
off, a, b, c, r = (runs[n] for n in ('off', 'a', 'b', 'c', 'r'))
for n, s in runs.items():
    check('%s: no script error or warning' % n, not s['errors'], '; '.join(s['errors'][:2]))

# enemies
e0, ea, eb, ec = (side(s, 'm1', 1) for s in (off, a, b, c))
check('the same enemies are placed', len(e0) > 2 and [u['pid'] for u in e0.values()] == [u['pid'] for u in ea.values()], '%d' % len(e0))
key = lambda u: (u['pid'], u['level'], u['stats'], u['items'], u['skills'])
check('same seed, same level, items and skills', [(u['level'], u['items'], u['skills']) for u in ea.values()] ==
      [(u['level'], u['items'], u['skills']) for u in eb.values()] and a['enemies'] == b['enemies'], '%d records' % len(a['enemies']))
check('another seed, other enemies', [key(u) for u in ea.values()] != [key(u) for u in ec.values()])


def enemies(n, base):
    """The enemies of run n against those of the run without the mods."""
    e, plain = side(runs[n], 'm1', 1), side(runs[base], 'm1', 1)
    both = [(plain[k], e[k]) for k in plain if k in e]
    check('%s: levels within 2' % n, len(both) == len(plain) and all(1 <= y['level'] and abs(y['level'] - x['level']) <= 2 for x, y in both),
          ' '.join('%d>%d' % (x['level'], y['level']) for x, y in both))
    codes = lambda u: [i.split(':')[1:] for i in u['items']]
    swapped = ['%s>%s' % (i.split(':')[0][4:], j.split(':')[0][4:]) for x, y in both for i, j in zip(x['items'], y['items']) if i != j]
    check('%s: weapons of the same type and rank' % n, all(codes(x) == codes(y) for x, y in both), ' '.join(swapped))
    given = sum(1 for line in runs[n]['enemies'] if 'SID_' in line.split(' -> ')[-1])
    check('%s: an enemy has the skill the log gives it' % n, given > 0 and any(len(y['skills']) > len(x['skills']) for x, y in both), '%d records' % given)
    return swapped


for n in ('a', 'c'):
    enemies(n, 'off')
if 'ma' in runs:
    check('map: weapons were swapped', all([enemies('ma', 'moff'), enemies('mc', 'moff')]))
    old, new = side(runs['moff'], 'm1', 0), side(runs['ma'], 'm1', 0)
    check('map: characters already in the save are not changed', len(old) > 3 and
          {k: (u['pid'], u['stats']) for k, u in old.items()} == {k: (u['pid'], u['stats']) for k, u in new.items()}, '%d' % len(old))

# triangle
pairs = lambda s: {t[:2]: t[2:] for t in s['triangle'] if any(t[2:])}
t0, ta = pairs(off), pairs(a)
shared = t0.keys() & ta.keys()
check('triangle: each matchup kept or reversed', all(ta[k] in (t0[k], tuple(-v for v in t0[k])) for k in shared), '%d matchups' % len(shared))

# characters who join
p0, pa, pb = (side(s, 'm1', 0) for s in (off, a, b))
check('recruits: same seed, same stats', len(pa) >= 2 and [key(u) for u in pa.values()] == [key(u) for u in pb.values()])
for k, u in pa.items():
    deltas = [y - x for x, y in zip(p0[k]['stats'], u['stats'])] if k in p0 else []
    check('%s: every stat within 3, some changed, full HP' % u['pid'], bool(deltas) and any(deltas) and max(map(abs, deltas)) <= 3 and
          u['hp'] == u['stats'][0], ' '.join('%+d' % d for d in deltas))

# the custom skill
eddie = [k for k, u in pa.items() if u['pid'] == 'PID_EDDIE']
check('custom skill: Edward has it, and only he', [u['pid'] for u in side(a, 'm1', 0).values() if 'SID_SERENITY' in u['skills']] == ['PID_EDDIE'])
check('custom skill: its name', a['texts'].get('m1') == 'Grudge' and off['texts'].get('m1') not in (None, 'Grudge'), 'was: ' + off['texts'].get('m1', ''))
hits = [x for x in a['strikes'] if x['a'] in eddie and x['result'] in ('hit', 'crit') and not x['nullified']]
check('custom skill: every hit of wounded Edward', len(a['grudge']) == len(hits) > 0 and
      all(new == min(127, old + lost // 2) and s['damage'] == new for (lost, old, new), s in zip(a['grudge'], hits)),
      '; '.join('lost %d, %d to %d' % tuple(g) for g in a['grudge']))
hp = {}
for x in a['strikes']:
    if x['mark'] != 'm1':
        continue   # the tutorial maps
    hp[x['d']] = max(0, x['hp'] - (0 if x['result'] == 'miss' or x['nullified'] else x['damage']))
after = a['units'].get('m2', {})
check('HP after the battle', bool(hp) and all((after[k]['hp'] == v if k in after else v == 0) for k, v in hp.items()), str(hp))

# resume
last, again = side(a, 'm2', 0), side(r, 'resumed', 0)
check('resumed Battle Save: the characters as they were', len(last) > 1 and {k: key(u) for k, u in last.items()} == {k: key(u) for k, u in again.items()},
      '%d and %d units' % (len(last), len(again)))
