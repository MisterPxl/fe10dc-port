"""Compares the logs of gba/check.sh with the rules of The Blazing Blade, computed here from the numbers of make.py.
usage: expected.py RULES_LOG PLAIN_LOG"""
import importlib.util
import os
import re
import sys

here = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location('stream', os.path.join(here, '..', 'f', 'expected.py'))
stream = importlib.util.module_from_spec(spec)
spec.loader.exec_module(stream)


def lines(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        return re.findall(r"mod '[^']*' info: (.*?)\r?\n", f.read())


rules, plain = (lines(p) for p in sys.argv[1:3])


def said(log, kind):
    return [l[len(kind) + 1:] for l in log if l.startswith(kind + ' ')]


def check(name, got, want):
    print('PASS %s (%s)' % (name, got) if got == want else 'FAIL %s: %s, not %s' % (name, got, want))


NELL = dict(lv=1, str=2, skl=9, spd=6, lck=7, df=5, con=8, might=4, strong=True, hit=50, crit=0, weight=9)
WATCH = dict(lv=8, str=10, skl=4, spd=8, lck=5, df=3, con=5, might=2, hit=70, crit=0, weight=12)


def rate(n):
    return max(0, min(100, n))


def side(a, d, triangle, effective=2):
    """One side of a forecast: sword against axe, both on plain ground. The sword is effective."""
    speed = [max(0, u['spd'] - max(0, u['weight'] - u['con'])) for u in (a, d)]
    hit = a['hit'] + 2 * a['skl'] + a['lck'] // 2 + 15 * triangle
    avoid = [2 * s + u['lck'] for s, u in zip(speed, (a, d))]
    return dict(attack=a['str'] + (a['might'] + triangle) * (effective if a.get('strong') else 1), speed=speed[0], hit=hit, avoid=avoid[0], rate=rate(hit - avoid[1]),
                crit=rate(a['crit'] + a['skl'] // 2 - d['lck']))


def text(s):
    return 'attack %(attack)d speed %(speed)d hit %(hit)d avoid %(avoid)d rate %(rate)d crit %(crit)d' % s


nell, watch = side(NELL, WATCH, 1), side(WATCH, NELL, -1)
forecasts = [f for f in said(rules, 'FORECAST') if f.startswith('PID_nell')]
check('every forecast of the rules', sorted(set(forecasts)), ['PID_nell %s | %s' % (text(nell), text(watch))])

twice = nell['speed'] - watch['speed'] >= 4
mine, theirs = nell['attack'] - WATCH['df'], watch['attack'] - NELL['df']
first = ['PID_nell hit %d' % mine, 'PID_watch hit %d' % theirs] + ['PID_nell hit %d' % mine] * twice
check('strikes, the second one from the speed by constitution', said(rules, 'STRIKE'), first + ['PID_nell hit %d' % mine, 'PID_watch hit %d' % theirs] +
      ['PID_nell hit %d' % mine] * twice)


def exp(l1, l2, dealt=True, killed=False, bonus=0):
    if not dealt:
        return 1
    n = max(0, 31 + l2 - l1) // 3
    return min(100, n + (max(0, 3 * l2 - 3 * l1 + 20 + bonus) if killed else 0))


want = [exp(1, 8), exp(1, 8, killed=True, bonus=40)]
check('EXP of the fight and of the kill of a boss', said(rules, 'GAINED'), [str(n) for n in want])
check('EXP formulas', said(rules, 'EXP'), [' '.join(map(str, (
    exp(1, 2, False), exp(1, 2), exp(1, 2, killed=True), exp(20, 1, killed=True), exp(1, 4, killed=True, bonus=40),
    (31 + 5 + 20 - 10) // 3 + (5 * 3 + 60 - 10 * 3 + 20))))])  # a promoted opponent
check('attack with an effective weapon', said(rules, 'STRONG'), ['12 26 5 6'])
check('level-ups without a gain are rolled again, twice', said(rules, 'GAINS'), ['1/0 after 2', '0/1 after 4', '0/0 after 6', '1/0 after 2'])

growths = [40, 45, 0, 50, 55, 35, 30, 25]
mod = stream.SplitMix64(12345)
for _ in range(3):
    gains = [int(mod.range(0, 99) < g) for g in growths]
    if any(gains):
        break
# HP are at the cap of the Myrmidon, 30: rolled with the others, but the game does not ask for them.
check('the level-up, from the same random stream', said(rules, 'LEVELUP'),
      ['%d %d%% %d' % (i, g, n) for i, (g, n) in enumerate(zip(growths, gains)) if i])

# Without the rules: strength carries the weapon. Nell stops at 0, not at -1, and the sentry, at 6, strikes twice.
speeds = {tuple(map(int, re.findall(r'speed (\d+)', f))) for f in said(plain, 'FORECAST') if f.startswith('PID_nell')}
check('speeds without the rules', speeds, {(0, 6)})
attacks = {int(re.search(r'attack (\d+)', f).group(1)) for f in said(plain, 'FORECAST') if f.startswith('PID_nell')}
check('attack without the rules: three times the might and the triangle', attacks, {side(NELL, WATCH, 1, 3)['attack']})
check('strikes of the first fight without the rules', [s.split()[0] for s in said(plain, 'STRIKE')][:3], ['PID_nell', 'PID_watch', 'PID_watch'])
