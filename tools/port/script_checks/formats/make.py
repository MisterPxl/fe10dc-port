"""Builds the test mod of formats/check.sh with the writers of tools/formats: one changed file per
format, from the user's own disc extract. usage: make.py DISC_FILES MOD_DIR"""
import math
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'formats'))
import brstm
import dispos
import fe10data
import lz10
import mess
import pack
import tpl

disc, mod = sys.argv[1:3]


def put(path, data):
    out = os.path.join(mod, 'files', *path.split('/'))
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, 'wb') as f:
        f.write(data)


src = lambda path: os.path.join(disc, *path.split('/'))

# dispos: the three bandits at level 4 with a Vulnerary, and a fourth one
for d in 'nhc':
    path = 'zmap/bmap0101/dispos_%s.bin' % d
    info = dispos.parse(src(path))
    for group in info['groups']:
        goons = [u for u in group['units'] if u['pid'] == 'PID_GOON']
        for u in goons:
            u['level'] = 4
            u['items'] = ['IID_BRONZEAXE', 'IID_VULNERARY']
        if goons:
            extra = dict(goons[0], serial=4999, start=[17, 16], end=[17, 16])
            group['units'].append(extra)
    put(path, dispos.build(info))

# FE10Data.cms: numbers and a string; LZ10
data = fe10data.patch(fe10data.load(src('FE10Data.cms')), {
    'item': {'IID_BRONZEAXE': {'might': 9}}, 'person': {'PID_EDDIE': {'base_lck': 21}}})
put('FE10Data.cms', lz10.compress(data))

# messages
put('Mess/e_common.m', mess.build(src('Mess/e_common.m'), {'MIID_BRONZEAXE': 'Writer Axe'}))

# the map's pack: the same files, packed and compressed again
with open(src('zmap/bmap0101/map.cmp'), 'rb') as f:
    original = f.read()
again = lz10.compress(pack.build(list(pack.Pack(lz10.decompress(original)).items())))
assert again != original
put('zmap/bmap0101/map.cmp', again)

# the file menu's pictures: all magenta, in their own sizes and formats
images = []
for im in tpl.TPL.from_file(src('window/filemenu/filemenu_en_w.cms')).images:
    solid = b'\xff\x00\xff\xff' * (im.width * im.height)
    images.append(dict(width=im.width, height=im.height, format=im.format, data=tpl.encode_image(solid, im.width, im.height, im.format)))
put('window/filemenu/filemenu_en_w.cms', lz10.compress(tpl.build_tpl(images)))

# a looping 1000 Hz tone for a map music stream
rate = 32000
tone = [int(12000 * math.sin(2 * math.pi * 1000 * i / rate)) for i in range(rate * 2)]
put('Sound/strm/fe10_bgm_map01_32k.brstm', brstm.build_rstm([tone, tone], rate, 0))

with open(os.path.join(mod, 'mod.json'), 'w') as f:
    f.write('{"id": "local.test.formats", "name": "Writers", "version": "1.0.0", "default": true}\n')
