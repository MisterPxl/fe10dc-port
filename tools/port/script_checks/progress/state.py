"""What a save of progress/check.sh holds, read with tools/formats/savegame.py.
usage: state.py show FE10_DATA SAVE            the army, the convoy, the gold and the flags
       state.py diff FE10_DATA SAVE_A SAVE_B   the fields that differ, except times and counters, or "same"
SAVE is FILE:saves or FILE:suspends (FE10_US.dat; the last one written of that kind)."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'formats'))
import savegame

reliance = savegame.load_reliance(sys.argv[2])


def load(spec):
    path, kind = spec.rsplit(':', 1)
    with open(path, 'rb') as f:
        slots = savegame.parse_file(f.read(), reliance=reliance)[kind]
    slots = [s for s in slots if not s.get('empty') and s['units']]
    assert slots, 'no save with units in ' + spec
    s = max(slots, key=lambda s: s['header']['saved_ticks'])
    assert s['header']['crc_ok']
    return s


def show(s):
    for u in sorted(s['units'], key=lambda u: u['pid']):
        items = ','.join('%s:%d' % (i['iid'], i['uses']) for i in u['items'] if i)
        print('%s force=%d lv=%d exp=%d hp=%d at=%d,%d items=%s skills=%s' % (
            u['pid'], u['force'], u['level'], u['exp'], u['hp'], u['x'], u['y'], items,
            ','.join(sorted(k['sid'] for k in u['skills'] if k.get('sid')))))
    g = s['game']
    print('convoy', ','.join('%s:%d' % (i['iid'], i['uses']) for i in s['convoy'] if i))
    bits = int.from_bytes(bytes.fromhex(g['bits_544']), 'little')
    print('chapter', g['chapter'], 'turn', g['turn'], 'gold', g['gold'][0], 'flags', ','.join(str(i) for i in range(128) if bits >> i & 1))


def walk(a, b, path=''):
    if isinstance(a, dict) and isinstance(b, dict):
        for k in sorted(set(a) | set(b)):
            yield from walk(a.get(k), b.get(k), path + '.' + k)
    elif isinstance(a, list) and isinstance(b, list) and len(a) == len(b):
        for i, (x, y) in enumerate(zip(a, b)):
            yield from walk(x, y, '%s[%d]' % (path, i))
    elif a != b and not path.endswith(('_ticks', '_seconds', '.save_count', '.crc32', '.crc32_calc')):
        yield '%s: %s / %s' % (path[1:], a, b)


if sys.argv[1] == 'show':
    show(load(sys.argv[3]))
else:
    print('\n'.join(walk(load(sys.argv[3]), load(sys.argv[4]))) or 'same')
