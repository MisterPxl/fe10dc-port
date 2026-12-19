"""A chapter script and unit placement made from nothing, for the checks of chapters/ and seize/."""
import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'formats'))
import cmb
import dispos

POP, EQ, RETV, JNZ, JZ, RET0 = 0x20, 0x2F, 0x39, 0x3B, 0x3D, 0x45
END = (('FadeOut', 500), ('WaitM', 500), ('AllUnitEscape',), ('UnitResetStatusWholeForce', 5), ('MapFree',))


def put(mod, path, data):
    out = os.path.join(mod, 'files', *path.split('/'))
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, 'wb') as f:
        f.write(data)


def src(disc, path):
    return os.path.join(disc, *path.split('/'))


def empty(name):
    """A script without functions: 0x2C header, an empty string table, the end of the function table."""
    b = bytearray(0x34)
    b[:4] = b'cmb\0'
    b[4:4 + len(name)] = name.encode()
    struct.pack_into('<I', b, 0x18, 0x20061024)
    struct.pack_into('<II', b, 0x24, 0x2C, 0x30)
    return bytes(b)


class Chapter:
    def __init__(self, cid):
        self.cid, self.patch = cid, cmb.Patch(empty(cid + '.cmb'))

    def function(self, name, *calls, kind=0, params=(), unless=None, when=None, who=None):
        """Calls in order, then return 0. With `unless`, only if that call gives 0; with `when`, only if
        it does not. A call is (name, argument...); an argument is a number, a string or a call.
        `who`, for the command 42 of a location event: the game first runs the function with Check()
        true, to ask if the unit may use it; the answer is yes for that PID only."""
        c = self.patch.code()

        def emit(call):
            for a in call[1:]:
                if isinstance(a, tuple):
                    emit(a)
                else:
                    c.pushs(a) if isinstance(a, str) else c.push(a)
            c.callname(call[0], len(call) - 1)
        if who:
            unless = ('Check',)
        if unless or when:
            emit(unless or when)
            c.op(JNZ if unless else JZ)
            at = len(c.b)
            c.op(0, 0)
        for call in calls:
            emit(call)
            c.op(POP)
        if who:
            c.op(RET0)
        if unless or when:
            struct.pack_into('>h', c.b, at, len(c.b) - at)
        if who:
            emit(('MindGetMe',))
            emit(('UnitGetByPID', who))
            c.op(EQ)
            c.op(RETV)
        c.op(RET0)
        self.patch.function(c, name, kind, params)

    def save(self, mod):
        raw = self.patch.build()
        assert len(cmb.Script(raw).functions) == len(self.patch.table)
        put(mod, 'Scripts/%s.cmb' % self.cid, raw)


def opening(place):
    return (('BlackOut',), ('MapLoad', place), ('InstantDisposRank', place + '_teki'),
            ('InstantDisposRank', place + '_mikata'), ('UnitFocusByPID_Wait', 'PID_MICAIAH'), ('FadeIn', 100),
            ('FadeWait',), ('MapInfoShow',))


def place_units(disc, mod, place, hero, friend, foe):
    """Micaiah, Edward and one bandit of the prologue, on the tiles given."""
    for d in 'nh':  # dispos_c holds the groups of the disc's events
        info = dispos.parse(src(disc, 'zmap/bmap0101/dispos_%s.bin' % d))
        ours, theirs = (next(g for g in info['groups'] if key in g['name']) for key in ('_mikata', '_teki'))
        ours['name'], theirs['name'] = '%s_mikata_%s' % (place, d), '%s_teki_%s' % (place, d)
        for u, tile in zip(ours['units'], (hero, friend)):
            u['start'] = u['end'] = list(tile)
        bandit = next(u for u in theirs['units'] if u['pid'] == 'PID_GOON')
        bandit['start'] = bandit['end'] = list(foe)
        theirs['units'] = [bandit]
        info['groups'] = [ours, theirs]
        put(mod, 'zmap/%s/dispos_%s.bin' % (place, d), dispos.build(info))


def mod_json(mod, name):
    with open(os.path.join(mod, 'mod.json'), 'w') as f:
        f.write('{"id": "local.test.%s", "name": "%s", "version": "1.0.0", "default": true}\n' % (name, name.title()))
