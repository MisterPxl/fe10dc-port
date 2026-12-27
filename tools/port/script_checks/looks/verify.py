"""Which models did the game show? usage: verify.py OUT_DIR, with the logs of check.sh"""
import os
import re
import sys


def check(good, text):
    print('%s %s' % ('PASS' if good else 'FAIL', text))


for run in ('scene', 'map'):
    with open(os.path.join(sys.argv[1], run, 'game.log'), encoding='utf-8', errors='replace') as f:
        log = f.read()
    start, _, rest = log.partition('MARK lance')
    lance, _, sword = rest.partition('MARK sword')
    check(bool(sword) and 'quit at frame' in sword, run + ': the script went through')

    def read(part, path):
        return ('DVD read ' + path).lower() in part.lower()

    def looks(part):
        return re.findall(r'unit at \d+,\d+ looks like ([^\s,]+)', part)

    # Colours of Crimea on both, as Nell copies a soldier from there.
    check(read(start, 'ymu/knight1_sw/pack.cmp') and not read(start, 'ymu/knight1_sp'), run + ': the sword rider on the map at first')
    check(looks(lance) == ['AID_KINGHT_SP_Cr'], run + ': the lance rider with the lance: %s' % looks(lance))
    check(looks(sword) == ['AID_KINGHT_SW_Cr'], run + ': the sword rider with the sword: %s' % looks(sword))
    scene = run == 'scene'
    check(all(read(lance, 'zu/' + p) == scene for p in ('knilL/pack.cmp', 'knilL/sp.pak', 'bandi/ax.pak')),
          run + ': the lance fight ' + ('has both fighters, armed' if scene else 'stays on the map'))
    check(all(read(sword, 'zu/' + p) == scene for p in ('knisL/pack.cmp', 'knisL/sw.pak')),
          run + ': the sword fight ' + ('has the sword rider, armed' if scene else 'stays on the map'))
    # Those of the battle models go by the ID of the soldier, which is not that of the copy.
    check(read(sword, 'zu/knisL/knisL_c.tpl') == scene and not read(sword, 'zu/knisL/knisL_b.tpl'),
          run + ': the sword rider ' + ('fights in the colours of Crimea' if scene else 'needs no battle colours'))
    check('zu/knisl' not in lance.lower() and 'no.pak' not in log, run + ': nobody has the wrong model or empty hands')

with open(os.path.join(sys.argv[1], 'models', 'game.log'), encoding='utf-8', errors='replace') as f:
    held = set(re.findall(r'bmw unit \S+ xwp/(\w+) at', f.read()))
check(held == {'IRONSWORD', 'IRONLANCE', 'BRONZEAXE'}, 'models: the units hold the weapons that theirs copy: %s' % sorted(held))
