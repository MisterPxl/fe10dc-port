"""Builds the mods of seize/check.sh: the prologue slot with our own script, and a tile for each of
the commands 13, 42 and 14 of the location event. The enemy stays out of reach of a rout.
usage: make.py DISC_FILES MOD_DIR [swap]
swap: the opening gives SID_HERO to Edward and takes it from Micaiah."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from chapter import END, Chapter, mod_json, opening, place_units

disc, mod = sys.argv[1:3]
c = Chapter('C0101')
c.function('Startup')
swap = (('UnitAddSkill', ('UnitGetByPID', 'PID_EDDIE'), 'SID_HERO'),
        ('UnitClrSkill', ('UnitGetByPID', 'PID_MICAIAH'), 'SID_HERO')) if sys.argv[3:] else ()
c.function('Opening0', *opening('bmap0101'), ('BMSetWinTerm', 0, 'MW_制圧'), *swap)
c.function(None, ('set', 'gf_complete'), kind=5, params=(10, 11, 13, ''))  # location: x, y, command, flag
c.function(None, ('set', 'gf_complete'), kind=5, params=(12, 11, 42, ''), who='PID_EDDIE')
c.function(None, ('WaitM', 10), kind=5, params=(13, 13, 14, ''))
c.function(None, *END, kind=1, params=('gf_complete',))
c.save(mod)
place_units(disc, mod, 'bmap0101', (11, 11), (12, 12), (14, 12))
mod_json(mod, 'seize')
