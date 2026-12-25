"""Reads the logs of check.sh: which way each unit went between two pages of the dialogue, and where everybody stood.
usage: read.py OUT_DIR"""
import os
import re
import sys

OX, OY = 7, 6  # the margin of the flat map


def check(name, got, wanted):
    print('PASS %s (%s)' % (name, got) if got == wanted else 'FAIL %s: %s, not %s' % (name, got or 'nothing', wanted))


class Run:
    def __init__(self, name):
        """steps: in the order of the log, the pages as text, and between them what moved, by number of the unit:
        [(frame, x, y)...]. stands: each dump, by name. marks: the frames of the marks of the bot."""
        self.steps, self.stands, self.names, self.marks = [], [], {}, {}
        dumping = False
        with open(os.path.join(sys.argv[1], name + '.log'), encoding='utf-8', errors='replace') as f:
            for line in f:
                if m := re.search(r"mod 'watch' info: T\d+ P\d+ (.*)", line):
                    self.steps.append(' '.join(re.findall(r'[A-Z]{3,}(?: [a-z]+)?', re.sub(r'~+\d*D?', ' ', m[1]))))
                elif m := re.search(r'fe10-bot: MARK (.*?) \(frame (\d+)', line):
                    self.marks[m[1]] = int(m[2])
                elif m := re.search(r'fe10-bot: drawn (\d+) (-?\d+) (-?\d+) of .*frame (\d+)', line):
                    self.moved(int(m[1])).append((int(m[4]), int(m[2]) - OX, int(m[3]) - OY))
                elif m := re.search(r'fe10-bot: drawn (\d+) gone \(frame (\d+)', line):
                    self.moved(int(m[1])).append((int(m[2]), 'gone', ''))
                m = re.search(r'fe10-bot:   unit +(\d+) side (-?\d+) at (-?\d+),(-?\d+) .*PID_(\w+)', line)
                if m:
                    if not dumping:
                        self.stands.append({})
                    self.names[int(m[1])] = m[5]
                    if int(m[2]) < 4:
                        self.stands[-1][m[5]] = (int(m[3]) - OX, int(m[4]) - OY)
                dumping = bool(m)

    def moved(self, unit):
        if not self.steps or isinstance(self.steps[-1], str):
            self.steps.append({})
        return self.steps[-1].setdefault(unit, [])

    def after(self, page):
        """The walks after a page and before the next one: {unit: [(frame, x, y)...]}."""
        for i, step in enumerate(self.steps[:-1]):
            if step == page and not isinstance(self.steps[i + 1], str):
                return {self.names[u]: way for u, way in self.steps[i + 1].items()}
        return {}

    def ways(self, page):
        return '; '.join('%s %s' % (who, ' '.join('%s,%s' % at[1:] for at in way if at[1] != 'gone')) for who, way in sorted(self.after(page).items()))

    def pages(self):
        return [s for s in self.steps if isinstance(s, str)]

    def places(self, n):
        return ' '.join('%s %d,%d' % (who, *at) for who, at in sorted(self.stands[n].items())) if -len(self.stands) <= n < len(self.stands) else ''


talks = Run('talks')
check('the lines in order, a walk of a flag that is not set left out', ', '.join(talks.pages()),
      'START one, START two, START three, START four, GATE one, GATE two, PLEAD one, PLEAD two, PLEAD three, DUEL one, DUEL two, '
      'DUSK one, DUSK two, WON one, WON two, AFTER')
check('one unit walks, tile by tile around closed ground and past another unit; then the next line', talks.ways('START one'),
      'nell 0,2 0,3 1,3 2,3 3,3 3,2 3,1 4,1 5,1')
check('a player unit, an enemy, an ally and another one walk in one line', talks.ways('START two'),
      'foe 8,3 7,3; guest 8,5 7,5; ivo 1,3 2,3 3,3 4,3 5,3; loner 9,8 8,8 7,8')
together = [way[0][0] for way in talks.after('START two').values()]
check('they set out together', len(together) == 4 and max(together) - min(together) < 10, True)
check('they stand there', talks.places(0), 'chief 9,1 foe 7,3 guest 7,5 ivo 5,3 loner 7,8 nell 5,1 wren 0,5')
check('an area: the unit that entered it is sent on', talks.ways('GATE one'), 'wren 1,7 2,7 3,7 4,7')
check('a talk: the one spoken to walks away', talks.ways('PLEAD one'), 'foe 8,3 9,3')
check('a talk: the one who speaks walks', talks.ways('PLEAD two'), 'ivo 6,4 5,4')
check('nobody takes the move of a talk back', talks.places(2), 'chief 9,1 foe 9,3 guest 7,5 ivo 5,4 loner 7,8 nell 5,1 wren 4,7')
check('before a fight', talks.ways('DUEL one'), 'loner 7,7 8,7 9,7')
check('a turn: two units leave the map', talks.ways('DUSK one'), 'guest 8,5 9,5 10,5 11,5; wren 4,8')
check('who is left', talks.places(3), 'chief 9,1 foe 9,3 ivo 5,4 loner 9,7 nell 8,1')
check('victory', talks.ways('WON one'), 'nell 8,2 8,3 8,4 8,5 7,5 6,5 5,5')
check('who left the map comes to the next chapter, and walks there', talks.places(-1), 'ivo 1,0 nell 0,0 wren 2,3')
resumed = Run('resumed')
check('the battle save after the walks', resumed.places(0), talks.places(4))
check('it goes on', ', '.join(resumed.pages()) + ': ' + resumed.ways('WON one'), 'WON one, WON two: ' + talks.ways('WON one'))
for name, when in ('skip', 'before anybody moves'), ('midway', 'while the first one walks'):
    run = Run(name)
    # The game still goes through the texts, without showing them. A mod sees them.
    steps = [(at[0], who, '%s,%s' % at[1:]) for step in run.steps if isinstance(step, dict) for who, way in step.items() for at in way]
    after = [s for s in steps if s[0] > run.marks['skip']]
    check('PLUS %s: everybody is put on the last tile, without a walk' % when, ' '.join(sorted(s[2] for s in after)), '5,1 5,3 7,3 7,5 7,8')
    check('PLUS %s: at once' % when, max(s[0] for s in after) - run.marks['skip'] < 40 if after else None, True)
    check('PLUS %s: they stand there' % when, run.places(0), talks.places(0))
carried = Run('carried')
check('a unit that is carried stays with its carrier', carried.ways('DUSK one'), '')
check('the carrier walks with it, and does not leave', carried.places(-1), 'chief 9,1 foe 11,8 ivo 0,3 nell 4,4 wren 4,4')
check('a unit behind a closed door stays there', ' '.join(sorted(carried.after('DUSK two'))), 'nell wren')
