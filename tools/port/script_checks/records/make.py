"""Builds a mod of records/check.sh from the user's own disc extract: one new character, class and
item at the end of their tables. usage: make.py DISC_FILES MOD_DIR FILLERS
FILLERS copies of disc records go before each of the three, which moves their numbers."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'formats'))
import dispos
import fe10data
import lz10
import mess
from isbin import ISBin

disc, mod, fillers = sys.argv[1], sys.argv[2], int(sys.argv[3])


def put(path, data):
    out = os.path.join(mod, 'files', *path.split('/'))
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, 'wb') as f:
        f.write(data)


src = lambda path: os.path.join(disc, *path.split('/'))

data = fe10data.load(src('FE10Data.cms'))
for table, new, source in (('person', 'PID_RECRUIT', 'PID_EDDIE'), ('job', 'JID_DUELIST', 'JID_BLADE'),
                           ('item', 'IID_SABRE', 'IID_IRONSWORD')):
    extra = [('%s_FILLER%d' % (new, i), source) for i in range(fillers)]
    data = ISBin(fe10data.append(data, table, extra + [(new, source)]))
put('FE10Data.cms', lz10.compress(fe10data.patch(data, {
    'person': {'PID_RECRUIT': {'name_msg': 'MPID_RECRUIT', 'job': 'JID_DUELIST', 'base_hp': 9, 'base_lck': 3}},
    'job': {'JID_DUELIST': {'name_msg': 'MJID_DUELIST', 'move': 7, 'base_def': 8, 'next_job': None}},
    'item': {'IID_SABRE': {'name_msg': 'MIID_SABRE', 'might': 4, 'uses': 33}}})))
put('Mess/e_common.m', mess.build(src('Mess/e_common.m'), {
    'MPID_RECRUIT': 'Recruit', 'MJID_DUELIST': 'Duelist', 'MIID_SABRE': 'Sabre'}))

# The new character beside Edward, and a bandit within reach.
for d in 'nhc':
    path = 'zmap/bmap0101/dispos_%s.bin' % d
    info = dispos.parse(src(path))
    for group in info['groups']:
        for u in list(group['units']):
            if u['pid'] == 'PID_EDDIE' and 'mikata' in group['name']:
                group['units'].append(dict(u, serial=4998, pid='PID_RECRUIT', jid='JID_DUELIST',
                                           items=['IID_SABRE', 'IID_VULNERARY'], start=[12, 11], end=[12, 11]))
            elif u['pid'] == 'PID_GOON' and not any(v['serial'] == 4999 for v in group['units']):
                group['units'].append(dict(u, serial=4999, start=[14, 12], end=[14, 12]))
    put(path, dispos.build(info))

with open(os.path.join(mod, 'mod.json'), 'w') as f:
    f.write('{"id": "local.test.records", "name": "Records", "version": "1.0.0", "default": true}\n')
