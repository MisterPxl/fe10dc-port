"""Which models did the game show? usage: verify.py OUT_DIR, with the logs of check.sh"""
import os
import sys


def check(good, text):
    print('%s %s' % ('PASS' if good else 'FAIL', text))


def log(run):
    with open(os.path.join(sys.argv[1], run, 'game.log'), encoding='utf-8', errors='replace') as f:
        text = f.read()
    check('quit at frame' in text, run + ': the script went through')
    return lambda *paths: [('zu/' + p) in text for p in paths]


read = log('same')
for own, who in (('own0', 'the attacker'), ('own1', 'the enemy')):
    check(all(read(own + '/pack.cmp', own + '/' + own + '.tpl', own + '/ax.pak')), 'same: %s has an own model, and the motions of the disc' % who)
check(not any(read('armUg/', 'bandi/')), 'same: nobody has a model of the disc')
read = log('lance')
check(not any(read('own0/', 'swoUw/')), 'lance: a model without motions for the weapon stays out')
check(all(read('solL/pack.cmp', 'solL/sp.pak')), 'lance: the model of the class instead, armed')
