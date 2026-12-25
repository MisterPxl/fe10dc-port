"""Builds the mod of progress/check.sh: two chapters of ours, C0101 then C0105 with its base, that
change the army, the items, the gold and the flags, so that the saves can be checked for them.
usage: make.py DISC_FILES FLAT_MAP MOD_DIR
FLAT_MAP is flat.cmp of `fe10_editor_engine_tests --flat`."""
import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
from chapter import END, Chapter, mod_json, opening, put, src
import cmb
import dispos
import lz10

disc, flat, mod = sys.argv[1:4]
EDWARD, MICAIAH = ('UnitGetByPID', 'PID_EDDIE'), ('UnitGetByPID', 'PID_MICAIAH')
prologue = dispos.parse(src(disc, 'zmap/bmap0101/dispos_n.bin'))['groups']
army = {u['pid']: u for m in ('bmap0103', 'bmap0102') for u in
        dispos.parse(src(disc, 'zmap/%s/dispos_n.bin' % m))['groups'][0]['units']}
JOIN, PARTY = 0x1848, 0x1C40  # flags: a new unit; one of the army. 4 = the cursor starts there
bandit = next(u for g in prologue for u in g['units'] if u['pid'] == 'PID_GOON')


def stand(unit, x, y, **change):
    return dict(unit, start=[x, y], end=[x, y], **change)


def place(slot, **groups):
    for d in 'nh':
        info = dispos.parse(src(disc, 'zmap/bmap0101/dispos_%s.bin' % d))
        shape = info['groups'][0]
        info['groups'] = [dict(shape, name='%s_%s_%s' % (slot, name, d), units=units) for name, units in groups.items()]
        put(mod, 'zmap/%s/dispos_%s.bin' % (slot, d), dispos.build(info))


STILL = dict(bandit['ai'], attack='SEQ_NOATTACK', move='SEQ_NOMOVE')

# Chapter 1: five units. Nolan attacks with 1 HP and dies, Edward kills the only bandit. Then the script
# gives an item, wears another, adds a skill, sets the gold and three flags.
c = Chapter('C0101')
c.function('Startup', ('global', 'G_STARTUP'))
c.function('Opening0', *opening('bmap0101'))
c.function(None, ('set', 'gf_complete'), kind=7, unless=('ForceGetCount', 1))
c.function(None, ('UnitAddItem', EDWARD, 'IID_ELIXIR'), ('UnitItemSetEndurance', EDWARD, 1, 3),
           ('UnitAddSkill', EDWARD, 'SID_CRITRISE'), ('BMSetMoney', 5000), ('set', 'G_reserve_for_talk0'),
           ('set', 'G_OURS'), ('set', 'G_STARTUP'), *END, ('BMSetChapter', 4), kind=1, params=('gf_complete',))
c.save(mod)
place('bmap0101', teki=[stand(bandit, 13, 12, ai=STILL, stat_mod=dict(bandit['stat_mod'], hp=60, **{'def': 8}))], mikata=[
    stand(army['PID_MICAIAH'], 11, 11, flags=JOIN | 4), stand(army['PID_EDDIE'], 12, 12, flags=JOIN),
    stand(army['PID_LEONARDO'], 10, 11, flags=JOIN), stand(army['PID_NOYCE'], 13, 11, flags=JOIN),
    stand(army['PID_LAURA'], 10, 12, flags=JOIN)])

# Chapter 2: before the base Micaiah's second item goes to the convoy. The map
# has a record for the dead Nolan, none for Leonardo and Laura. On turn 2 a group brings Laura, and each
# flag that is still set adds its item.
c = Chapter('C0105')
c.function('Startup', ('global', 'G_STARTUP'), ('regist', 'local'))
c.function('Opening0', ('BlackOut',), ('UnitItemSendtoCurrentWarehouse', MICAIAH, 1))
c.function('Opening1', *opening('bmap0105'))
c.function(None, ('InstantDisposRank', 'bmap0105_late'), kind=3, params=(2, 2, 0))
c.function(None, ('UnitAddItem', MICAIAH, 'IID_HERB'), kind=3, params=(2, 2, 0), when=('get', 'G_reserve_for_talk0'))
c.function(None, ('UnitAddItem', MICAIAH, 'IID_HOLYWATER'), kind=3, params=(2, 2, 0), when=('get', 'G_OURS'))
c.function(None, ('UnitAddItem', MICAIAH, 'IID_TORCH'), kind=3, params=(2, 2, 0), when=('get', 'G_STARTUP'))
c.function(None, ('set', 'local'), kind=4, params=(5, 8, 5, 8, 0, 'local'))  # area: Micaiah's tile of turn 2
c.function(None, ('set', 'gf_complete'), kind=7, unless=('ForceGetCount', 1))
c.function(None, ('set', 'gf_gameover'), kind=11, params=('PID_MICAIAH',))
c.function(None, *END, ('BMSetChapter', 54), kind=1, params=('gf_complete',))
c.save(mod)
place('bmap0105', teki=[stand(bandit, 7, 6, ai=STILL), stand(bandit, 13, 10, ai=STILL)], mikata=[
    stand(army['PID_MICAIAH'], 5, 6, flags=PARTY | 4), stand(army['PID_EDDIE'], 8, 6, flags=PARTY),
    stand(army['PID_NOYCE'], 13, 8, flags=JOIN)], late=[stand(army['PID_LAURA'], 5, 5, flags=PARTY)])
with open(flat, 'rb') as f:
    put(mod, 'zmap/bmap0105/map.cmp', lz10.compress(lz10.decompress(f.read()).replace(b'bmap0101', b'bmap0105')))

end = Chapter('CFINAL')
for name in ('Startup', 'BeforeEpilogue', 'AfterEpilogue', 'GrandFinale'):
    end.function(name)
end.save(mod)

# The disc's startup script with one more flag at the end of RegistGlobalFlags.
raw = open(src(disc, 'Scripts/startup.cmb'), 'rb').read()
patch = cmb.Patch(raw)
old = next(f for f in patch.script.functions if f.name == 'RegistGlobalFlags')
code = raw[old.code:old.end].rstrip(b'\0')
assert code[-1] == 0x45  # ret0
c = patch.code()
c.b += code[:-1]
c.pushs('G_OURS')
call = code.rindex(b'\x38')  # the last global(): its name is in the first 32 KB, where a call can reach it
c.b += code[call:]
patch.function(c, 'RegistGlobalFlags')
new = patch.table.pop()
patch.table[old.index] = new
struct.pack_into('<H', patch.raw, new + 0x10, old.index)
put(mod, 'Scripts/startup.cmb', patch.build())
mod_json(mod, 'progress')
