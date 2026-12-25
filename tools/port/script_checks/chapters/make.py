"""Builds the mod of chapters/check.sh: three chapters and an ending whose event scripts and unit
placement are all ours, in the slots C0101, C0102, C0105 and CFINAL.
usage: make.py DISC_FILES FLAT_MAP MOD_DIR
FLAT_MAP is a map.cmp made by the editor (flat.cmp of `engine_tests --flat`), used by C0102 and C0105.

The disc's own script decides nothing: each file is assembled from an empty one. A chapter ends as
on the disc: after_action sets gf_complete, the flag_set event clears the map and returns. The game
then takes the next chapter number. C0102 asks for another one with BMSetChapter(target - 1)."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from chapter import END, Chapter, mod_json, opening, place_units, put, src
import lz10
import mess

disc, flat, mod = sys.argv[1:4]
titles = {}


def chapter(cid, title, hero, friend, foe, jump=None, base=False):
    place = 'bmap' + cid[1:]
    c = Chapter(cid)
    c.function('Startup')
    if base:  # the game opens the base when the script has an Opening1, and calls it after the base
        c.function('Opening0', ('BlackOut',))
    c.function('Opening1' if base else 'Opening0', *opening(place))
    c.function(None, ('set', 'gf_complete'), kind=7, unless=('ForceGetCount', 1))  # after_action
    c.function(None, ('set', 'gf_gameover'), kind=11, params=('PID_MICAIAH',))  # unit_defeat
    c.function(None, *END, *([('BMSetChapter', jump)] if jump is not None else []), kind=1, params=('gf_complete',))
    c.save(mod)
    titles['MCT%s_2' % cid[1:]] = title  # the name alone, as on the save screen
    place_units(disc, mod, place, hero, friend, foe)


chapter('C0101', 'Our first chapter', (11, 11), (12, 12), (13, 12))
chapter('C0102', 'Our second chapter', (5, 6), (6, 6), (7, 6), jump=4)
chapter('C0105', 'Our third chapter', (9, 6), (8, 6), (7, 6), jump=54, base=True)
with open(flat, 'rb') as f:
    ground = lz10.decompress(f.read())
assert b'bmap0101' in ground  # in the labels of map.bin: the game finds a map's layers by the map's name
for place in ('bmap0102', 'bmap0105'):
    put(mod, 'zmap/%s/map.cmp' % place, lz10.compress(ground.replace(b'bmap0101', place.encode())))
end = Chapter('CFINAL')
for name in ('Startup', 'BeforeEpilogue', 'AfterEpilogue', 'GrandFinale'):
    end.function(name)
end.save(mod)
put(mod, 'Mess/e_common.m', mess.build(src(disc, 'Mess/e_common.m'), titles))
mod_json(mod, 'chapters')
