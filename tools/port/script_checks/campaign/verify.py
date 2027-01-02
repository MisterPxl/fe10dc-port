"""Reads the files of fe10_campaign_build again with the readers of tools/formats and compares them with
the campaign and with the disc. Shares no code with the builder.
usage: verify.py CAMPAIGN DISC_FILES BUILT_FILES"""
import itertools
import json
import os
import re
import struct
import sys
import wave

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'formats'))
import brstm
import cmb
import dispos
import fe10data
import lz10
import mapdata
import tpl
from brsar import Rsar
from isbin import ISBin
from pack import unpack
from sound_data import SoundData

source, disc, built = sys.argv[1:4]
failed = 0


def check(name, ok):
    global failed
    failed += not ok
    print('%s %s' % ('PASS' if ok else 'FAIL', name))


def load(name):
    with open(os.path.join(source, name), encoding='utf-8') as f:
        return json.load(f)


def data(root, path):
    with open(os.path.join(root, *path.split('/')), 'rb') as f:
        return f.read()


def texts(raw):
    b = ISBin(raw)
    out = {}
    for at, name in b.label_raw:
        assert at % 4 == 0, name  # the game reads texts from 4-byte boundaries
        out[name.decode('shift_jis')] = b.data[at:b.data.index(b'\0', at)]
    return out


def ways_on(text):
    """What a part of the end of a chapter asks, and the chapter that it goes to."""
    asks = [line for line in text.split('\n') if 'if (' in line]
    counted = [line for line in asks if 'get("C_' in line and '<=' in line]
    levels = [(people.split(), int(least, 0), others.split(), int(gained, 0)) for people, least, others, gained in
              re.findall(r'!CampaignLevels\("([^"]*)", (\w+), "([^"]*)", (\w+)\)', text)]
    return ([(f, not n) for n, f in re.findall(r'if \((!?)get\("C_(\w+)"\)\)', text)],
            [(re.findall(r'get\("C_(\w+)"\)', line), int(re.search(r'<= (\w+)', line)[1], 0)) for line in counted],
            [int(n, 0) for n in re.findall(r'if \(!\(BMGetTurn\(\) <= (\w+)\)\)', text)], levels,
            re.findall(r'TalkEvent\("(\w+)"\);\s+Dialog2Items\("(\w+)", "(\w+)"\)', text), 'if (DialogGetRes())' in text,
            int(re.findall(r'BMSetChapter\((\w+)\)', text)[0], 0))


def story_end(text, way):
    """Where the first way starts in the end of a chapter: after the last line of the story, or what follows its condition."""
    at = max((m.end() for m in re.finditer(r'TalkEvent\("MS_\d+"\);|BGM1FadeOut_Wait\(\);', text)), default=0)
    return at + max((m.end() for m in re.finditer(r'\n  loc_\w+:', text[at:text.find('if (', at)] if 'if (' in text[at:] else '')), default=0)


def chapter_number(i):
    """The number in the game of the chapter i of the project, from 0. The ending has 55; past it come chapters that the disc does not have."""
    return i + 1 if i < 54 else i + 2


def shown_numbers():
    """The number of each chapter in its title: one more than the highest of those that lead to it."""
    order, out = campaign['chapters'], [1] * len(chapters)
    for i, ch in enumerate(chapters):
        ways = ch.get('next', [])
        to = [order.index(w['to']) for w in ways if 'to' in w]
        to += [i + 1] if i + 1 < len(order) and not (ways and set(ways[-1]) in ({'to'}, {'end'})) else []
        for k in to:
            out[k] = max(out[k], out[i] + 1)
    return out


def led_to(way):
    """What BMSetChapter gets for a way. The game adds one."""
    return 54 if 'end' in way else chapter_number(campaign['chapters'].index(way['to'])) - 1


def asked_way(way, i):
    """The same for a way of the campaign. A flag that must be set skips the way with !get, one that must not with get."""
    pids = lambda people: ['PID_' + who for who in people]
    from_start = lambda people: [w for who in people for w in ('PID_' + who, str(tables['characters']['PID_' + who]['level']), 'JID_' + by_id['characters'][who]['class'])]
    levels = [(pids(way['levels']['of']), way['levels']['least'], [], 0)] if 'levels' in way else []
    levels += [(from_start(way['gained']['of']), 1, from_start(way['gained']['above']), 1)] if 'gained' in way else []
    label = 'MS_WAY_%d' % i
    return ([(way[k], k == 'unless') for k in ('if', 'unless') if k in way],
            [(way['flags']['of'], way['flags']['most'])] if 'flags' in way else [], [way['turns']] if 'turns' in way else [], levels,
            [(label, label + '_YES', label + '_NO')] if 'ask' in way else [], 'ask' in way, led_to(way))


def orders(root):
    """The move orders of Cp/cp_data.cms, by name: number in the list, first command (words), and all other bytes."""
    b = ISBin(lz10.decompress(data(root, 'Cp/cp_data.cms')))
    word = lambda at: int.from_bytes(b.data[at:at + 4], 'big')
    name = lambda at: b.data[word(at):b.data.index(b'\0', word(at))].decode('shift_jis') if at in b.pointer_set else None
    out, at = {}, b.labels['CP_MOVSEQ_LIST']
    while name(at):
        where = b.labels.get(name(at))
        if where is not None:
            assert name(where + 0x18) == name(at)
            out[name(at)] = (word(where + 0x2c), [name(q) or word(q) for q in range(where + 0x50, where + 0xa0, 4)])
        at += 4
    return out, b


def walk_order(root, tile):
    """The order that walks to a tile of the scene and ends there."""
    want = [0xc8, 0, 0xffff, tile[0] << 16 | tile[1]] + [0] * 6 + [0x3e9] + [0] * 9
    return next((n for n, (_, words) in orders(root)[0].items() if words == want), 'no order for %d,%d' % tile)


GMAP = b'\x02BO\x04R' + 'GMAP会話'.encode('cp932') + b'|'
PLACES = {0: 'far-left', 5: 'mid-left', 1: 'left', 2: 'center', 3: 'right', 6: 'mid-right', 4: 'far-right', 7: None}


# The windows over a picture that the text names, over what the script shows, and the one without portraits.
OVER_PICTURE, OVER_BLACK, TEXT_ONLY = [b'\x02BO\x04R' + n.encode('cp932') + b'|' for n in ('背景会話', '背景なし会話', 'のみ会話')]


def scene(raw, flat):
    """The same for a scene in front of a picture: who speaks and where they stand. First the picture, as a line of nobody."""
    names, rest = raw[3:].split(b'||', 1)  # nobody at all: only the picture
    names = names[1:] if names else names
    names = names.decode().split('|')
    assert len(names) <= 16 and rest.startswith((OVER_PICTURE, OVER_BLACK, TEXT_ONLY)) and (b'\x04B' in rest) == rest.startswith(OVER_PICTURE)
    out, on, spot = [], {}, None
    for code, two, where, picture, text in re.findall(rb'([\x07\x0c])(..)|([\x08\x0e]\dD|[\x09\x0f])|\x04B([^|]*)\||([^\x04\x07-\x09\x0c\x0e\x0f]+)', rest.split(b'|', 1)[1], re.S):
        if code:
            spot = int(two[:1], 16), int(two[1:], 16)
            assert code == b'\x0c' or on[spot[1]] == spot[0], 'speaks without a place'
        elif where[:1] in (b'\x08', b'\x0e') and where:
            assert int(where[1:2]) == spot[1] and spot[1] not in on and spot[0] not in on.values()
            on[spot[1]] = spot[0]
        elif where:
            assert on.pop(spot[1]) == spot[0]
        elif picture:
            out.append((None, 'background', picture.decode('cp932')))
        elif flat(text):
            out.append((names[spot[0]][2:], PLACES[spot[1]], flat(text)))
    return out


def own_maps(chapters):
    """The world maps to the name of the game's map and of its picture, by the first use."""
    out, free = {}, [('GID_0108_2', 'gmap_dayne'), ('GID_0202', 'gmap_crimea')]
    for e in [e for ch in chapters for e in ch['events'] if 'map' in e]:
        if e['map'] not in out:
            out[e['map']] = ('GID_0302', 'gmap_zentai') if e['map'] == 'tellius' else free.pop(0)
    return out


def map_size(name):
    """Of the picture of the project, and of the game's texture for it."""
    if name == 'tellius':
        return (1024, 760), (1024, 760)
    w, h, _ = tpl.read_png(os.path.join(source, 'art', *name.split('/')))
    scale = min(1024 / w, 1024 / h, 4)
    return (w, h), (int(w * scale + 0.5) // 4 * 4, int(h * scale + 0.5) // 4 * 4)


LIGHTS = {0x8c3120: 'red', 0x208c31: 'green', 0x20318c: 'blue', 0x8c7a20: 'yellow'}
ACROSS = {80: 'far-left', 150: 'mid-left', 215: 'left', 304: 'center', 393: 'right', 458: 'mid-right', 528: 'far-right'}


def maps_in(events, maps):
    """What the lines of a trigger do on world maps, in order."""
    out, name, on, marks = [], None, {}, []
    for e in events:
        if 'background' in e or 'illustration' in e:
            name = None
        first, name = 'map' in e, e.get('map', name)
        if name is None:
            continue
        if first:
            on, marks = {}, []
            out.append(('map', maps[name][0]))
        (w, h), (across, down) = map_size(name)
        at = lambda p: (p['x'] * across // w, p['y'] * down // h)
        if first or 'view' in e:
            out.append(('camera', round(448 * h / (e['view']['height'] * down), 2) if 'view' in e else None))
        marks = e.get('marks', marks)
        if marks and ('marks' in e or 'view' in e):
            out.append(('marks', [at(m) + (m['color'],) for m in marks]))
        if 'route' in e:
            out.append(('route', e['route']['color'], [(p['x'] / w, p['y'] / h) for p in e['route']['points']]))
        who, side = e.get('speaker'), e.get('side')
        if e.get('leave'):
            del on[who]
            out.append(('leaves', who))
        elif side and on.get(who) != side:
            gone = [o for o in on if o == who or on[o] == side]
            out += [('leaves', o) for o in sorted(gone, key=lambda o: o != who)]
            on = {o: s for o, s in on.items() if o not in gone}
            on[who] = side
            out.append(('comes', who, side))
        if 'text' in e:
            out.append('text')
    return out


def maps_of(body, built):
    """The same from the listing of an event."""
    out, faces, inside = [], {}, False
    for l in body.split('\n'):
        call = re.search(r'(\w+)\((.*)\)', l)
        name, args = (call[1], [a.strip().strip('"') for a in call[2].split(',')]) if call else ('', [])
        if name == 'GMapBuild':
            inside, faces = True, {}
            out.append(('map', args[0]))
        elif name == 'GMapKill':
            inside = False
        elif not inside:
            continue
        elif name == 'GMapMove':
            out.append(('camera', round(int(args[2], 0) / 10000, 2)) if args[2] == args[3] and int(args[5], 0) == 0x102 else l)
        elif name == 'GMapPointOn':
            number, x, y, size, colour = [int(a, 0) for a in args]
            if number == 0:
                out.append(('marks', []))
            out[-1][1].append((x, y, LIGHTS[colour]) if len(out[-1][1]) == number and size == 0x1000 + 100 else l)
        elif name == 'GMapCurveDraw':
            raw = data(built, 'gmap/curve/%s.bin' % args[0])
            count, line, colour = struct.unpack_from('>III', raw, 0x20)
            points = [struct.unpack_from('>ff', raw, 0x30 + 24 * i) for i in range(count)]
            good = raw[4:0x1c].rstrip(b'\0').decode() == args[0] and line == 3 and len(raw) == 0x30 + 24 * count and 'GMapCurveEntry("%s")' % args[0] in body
            out.append(('route', ['red', 'green', 'blue'][colour], [(x / 608, y / 448) for x, y in points]) if good else l)
        elif name == 'FaceCreate':
            who = args[1][len('FID_'):]
            side = ACROSS[int(args[2], 0)]
            looks = 0x10680f if side in ('far-left', 'mid-left', 'left', 'center') else 0x10680e
            out.append(('comes', who, side) if args[0] not in faces and int(args[5], 0) == looks else l)
            faces[args[0]] = who
        elif name == 'FaceDelete':
            out.append(('leaves', faces.pop(args[0])))
        elif name == 'TalkEvent':
            out.append('text')
    return out


def same_maps(a, b):
    near = lambda p, q: all(abs(x - y) < 1e-4 for m, n in zip(p, q) for x, y in zip(m, n))
    return len(a) == len(b) and all(x == y or x[0] == y[0] == 'route' and x[1] == y[1] and len(x[2]) == len(y[2]) and near(x[2], y[2]) or
                                    x[0] == y[0] == 'camera' and (y[1] is None or abs(x[1] - y[1]) < 0.011) for x, y in zip(a, b))


def walks_in(events, pid, ox, oy):
    """What the lines of a trigger do on the map: 'talk' for lines in a row, and for each walk who sets out, the wait and who leaves."""
    out = []
    for e in events:
        if 'walk' in e:
            flag = [(k, 'C_' + e[k]) for k in ('if', 'unless') if k in e]
            out += flag + [('move', pid(w['unit']), w['x'] + ox, w['y'] + oy) for w in e['walk']] + ['wait']
            out += [('escape', pid(w['unit'])) for w in e['walk'] if w.get('leave')]
        elif not out or out[-1] != 'talk':
            out.append('talk')
    return out


def walks_of(body):
    """The same from the listing of an event. A unit that is carried does not move, and one that carries does not leave either."""
    out, flag, test = [], [], None
    for l in body.split('\n'):
        if m := re.search(r'if \((!?)get\("(C_\w+)"\)\)', l):
            flag.append(('if' if m[1] else 'unless', m[2]))
        elif m := re.search(r'if \(UnitTstStatus\(UnitGetByPID\("(\w+)"\), (\d)\)\) goto', l):
            test = m.groups()
        elif 'TalkEvent(' in l:
            flag = []
            if not out or out[-1] != 'talk':
                out.append('talk')
        elif m := re.search(r'UnitMovePosByPID\("(\w+)", (\w+), (\w+)\)', l):
            out += flag
            out.append(('move', m[1], int(m[2], 0), int(m[3], 0)) if test == (m[1], '4') else l)
            flag = []
        elif 'UnitMoveWait()' in l:
            out.append('wait')
        elif m := re.search(r'UnitEscapeByPID\("(\w+)"\)', l):
            out.append(('escape', m[1]) if test == (m[1], '6') else l)
    return out


def in_scenes(events):
    """The events that speak, with what stands behind them, or None, and with where the speaker is then."""
    open_, out = {}, []
    for e in events:
        if 'walk' in e:
            continue
        if {'background', 'illustration', 'map'} & set(e):
            open_[e['on']] = {}
        on = open_.get(e['on'])
        if on is not None:
            who = e.get('speaker', '0')
            if e.get('leave'):
                del on[who]
            elif 'side' in e:
                for other in [o for o, at in on.items() if at == e['side']]:
                    del on[other]
                on[who] = e['side']
            elif 'text' in e:  # a voice keeps the place outside the screen until somebody else needs it
                on.setdefault(who, None)
                for other in [o for o, at in on.items() if at is None and o != who and on[who] is None]:
                    del on[other]
        out.append((e, on is not None, None if on is None else on.get(e.get('speaker', '0'))))
    return out


def framed(body, lines):
    """What the texts of an event show, as spoken, with the pictures and the black that the script puts behind them."""
    out, behind, call = [], None, None
    for l in body.split('\n'):
        call = re.search(r'(\w+)\("([^"]*)"(.*)\)', l)
        name, arg, rest = call.groups() if call else ('', '', '')
        if name == 'TalkEvent':
            raw = lines[arg]
            window = next((w for w in (OVER_PICTURE, OVER_BLACK, TEXT_ONLY) if w in raw), None)
            told = raw.startswith(TEXT_ONLY)
            assert window == {None: window if window == OVER_PICTURE else None, 'background': TEXT_ONLY if told else OVER_BLACK, 'illustration': TEXT_ONLY}[behind]
            out += spoken(raw)
        elif name == 'EvRectSet':
            assert rest == ', 1' and behind == (None if arg == 'RID_MASK' else 'background')
            if behind:
                del out[-1]
            behind = 'illustration' if behind else 'background'
            out.append((None, behind, 'black' if arg == 'RID_MASK' else arg[4:]))
        elif name == 'RectSetXYS':
            w, h = size_of(arg)
            x, y, scale = [int(n, 0) for n in rest.split(',')[1:]]
            assert (x, y, scale) == (int((608 - w) / 2), int((448 - h) / 2), int(100 * min(608 / w, 448 / h)))
        elif name == 'RectKill':
            assert behind == ('background' if arg == 'RID_MASK' else 'illustration')
            behind = 'background' if arg != 'RID_MASK' else None
    assert behind is None
    return out


def size_of(rid):
    """Of the picture of a record of the built s/rect.bin, or of the disc's."""
    root = built if os.path.exists(os.path.join(built, 's', 'rect.bin')) else disc
    rects = ISBin(data(root, 's/rect.bin'))
    at = lambda o: int.from_bytes(rects.data[o:o + 4], 'big')
    size = at(at(rects.labels[rid] + 0x14) + 0x20)
    return size >> 16, size & 0xffff


def spoken(raw):
    """What one message of a chapter shows: [(face, side, text)]. A window without a portrait has no face and no side."""
    flat = lambda b: ' '.join(b.replace(b'\x11', b' ').replace(b'\x10', b' ').decode().split())
    if GMAP in raw:  # the script shows who stands there
        head, text = re.sub(rb'\x02(mc|md|w\d|e[cho])|\x01[as]', b'', raw).split(GMAP)
        assert re.fullmatch(rb'(\x05FL\|L_\w+\|\|)?', head) and (not head or text.startswith(b'\x0c07\x0e7D\x0707'))
        return [(head[6:-2].decode() or '0', None, flat(text[9:] if head else text))]
    if raw.startswith(TEXT_ONLY):  # nobody says it
        return [('0', None, flat(re.sub(rb'\x02(mc|md|w\d|e[cho])|\x01[as]', b'', raw[len(TEXT_ONLY):])))]
    if not raw.startswith(b'\x05FL|'):
        return [(None, None, flat(raw.split(b'|\x02sd')[-1]))]
    raw = re.sub(rb'\x02(mc|md|w\d|e[cho])|\x01[as]', b'', raw)  # how the face looks and pauses
    if b'\x02BO' in raw:
        return scene(raw, flat)
    names, rest = raw[3:].split(b'||', 1)  # nobody at all: only the picture
    names = names[1:] if names else names
    names = names.decode().split('|')
    out, at, face, side, on = [], rest.index(b'|') + 1, None, None, {}
    while at < len(rest):
        c = rest[at]
        if c == 7:  # speaks: a face and its side
            face, side = int(rest[at + 1:at + 2]), int(rest[at + 2:at + 3])
            assert on.get(side, face) == face, 'two faces on one side'
            on[side] = face
            assert list(on.values()).count(face) == 1, 'a face on two sides'
            out.append((names[face], ('left', 'right')[side], b''))
            at += 3
        elif c == 8:  # its balloon opens
            assert rest[at + 1:at + 3] == b'%dD' % side
            at += 3
        elif c == 12:  # the face that leaves, when it is not the one that spoke
            face, side = int(rest[at + 1:at + 2]), int(rest[at + 2:at + 3])
            assert on[side] == face
            at += 3
        elif c == 9:
            del on[side]
            at += 1
        else:
            out[-1] = out[-1][:2] + (out[-1][2] + rest[at:at + 1],)
            at += 1
    return [(who, where, flat(text)) for who, where, text in out]


campaign, db = load('campaign.json'), load('database.json')
chapters = [load('chapters/%s.json' % c) for c in campaign['chapters']]
# Backgrounds and illustrations to the name that the game uses, by the first use.
scenery = {}
for kind, picture in [(k, e[k]) for ch in chapters for e in ch['events'] for k in ('background', 'illustration') if e.get(k, 'black') != 'black']:
    n = sum(not re.fullmatch('s/[a-z0-9]{3}', k) for _, k in scenery)
    if re.fullmatch('s/[a-z0-9]{3}', picture):
        rects = ISBin(data(disc, 's/rect.bin'))
        at = lambda o: int.from_bytes(rects.data[o:o + 4], 'big')
        text = lambda o: rects.data[o:rects.data.index(b'\0', o)].decode('cp932')
        scenery.setdefault((kind, picture), next(n[4:] for n, o in rects.labels.items() if n.startswith('RID_') and rects.data[o + 4] == 1 and
                                                 text(at(at(o + 0x14) + 8)) == picture))
    else:
        scenery.setdefault((kind, picture), 'own_%d' % n)
maps = own_maps(chapters)
by_id = {t: {r['id']: r for r in db[t]} for t in db}
shot = {by_id['items'][v['item']]['base']: v['item'] for ch in chapters for v in ch.get('places', []) if v['kind'] == 'ballista'}
old, new = (fe10data.load(os.path.join(root, 'FE10Data.cms')) for root in (disc, built))

# Records: the disc's own come first and stay as they were, offsets aside.
clean = lambda r: {k: v for k, v in r.items() if k not in ('offset', 'index')}
tables = {}
hidden = {s['sid'] for s in fe10data.parse_skills(old) if s['unk_1d'] == 3 and s['capacity'] == 0}
skills = lambda base, r: [s for s in base['skills'] if s in hidden] + r['skills'] if 'skills' in r else base['skills']
letter = lambda rank: '*' if rank == 'SS' else rank
ranks = lambda r: ''.join(letter(r['ranks'].get(t, '-')) for t in fe10data.RANK_TYPES)
decoded = lambda s: {t: c for t, c in zip(fe10data.RANK_TYPES, s) if c != '-'}
# A weapon of one character: the first free letter of the game, on the item and on the person.
bases = lambda t, key, parse: {r[key]: r for r in parse(old)}
taken = {s[-1] for r in db['characters'] for s in bases('characters', 'pid', fe10data.parse_persons)[r['base']]['skills'] if s.startswith('SID_EQ_') and len(s) == 8}
taken |= {a[-1] for r in db['items'] for a in bases('items', 'iid', fe10data.parse_items)[r['base']]['attributes'] if a.startswith('eq')}
owner = dict(zip(dict.fromkeys(r['only'] for r in db['items'] if 'only' in r), [c for c in 'ABCDEFGHI' if c not in taken]))
raising = [r for r in db['items'] if r.get('effect', '').startswith('raises-')]  # who can use them is up to the host
KINDS = {'armor': 'SFXC_ARMOR', 'horse': 'SFXC_KNIGHT', 'flier': 'SFXC_FLY', 'beast': 'SFXC_BEAST', 'dragon': 'SFXC_DRAGON'}
for table, key, parse in (('classes', 'jid', fe10data.parse_jobs), ('characters', 'pid', fe10data.parse_persons),
                          ('items', 'iid', fe10data.parse_items)):
    a, b = [[clean(r) for r in parse(d)] for d in (old, new)]
    kept, known = [r for r in a if r[key] not in shot], {r[key]: r for r in b}
    check('%s of the disc unchanged, %d added' % (table, len(db[table])), [r for r in b[:len(a)] if r[key] not in shot] == kept and len(b) == len(a) + len(db[table]))
    if table == 'items' and shot:  # the game knows the weapon of a ballista by a number of 8 bits: the campaign's takes the place of the copied one
        check('what the ballistae shoot with', all(known[base] == dict(known['IID_' + own], iid=base) for base, own in shot.items()))
    tables[table] = {**known, **{r[key]: r for r in a}}
    for r in db[table]:
        base, made = dict(tables[table][r['base']]), tables[table][key.upper() + '_' + r['id']]
        want = {key: made[key], 'name_msg': 'M%s_%s' % (key.upper(), r['id'])}
        if table == 'classes' and 'SID_LYCANTHROPE' in base['skills']:  # a beast for good
            base['skills'] = [s for s in base['skills'] if s not in ('SID_ANIMALIZE', 'SID_LYCANTHROPE')]
            want.update(alt_job=None, natural_weapon=None)
        if table == 'items' and 'blow' in base.get('attributes', []):  # which only who has transformed can use
            words = [w for a in base['attributes'] for w in (['infinity', 'valuable'] if a == 'blow' and 'infinity' not in base['attributes'] else ['valuable'] if a == 'blow' else [a])]
            base['attributes'] = want['attributes'] = words
        if table == 'classes':
            want['promo_gains'] = dict(base['promo_gains'], **r.get('gains', {}))
            if any('promotes' in c for c in db['classes']):
                want['next_job'] = 'JID_' + r['promotes'] if 'promotes' in r else None
            want.update(move=r['move'], unk_b11=r.get('sight', base['unk_b11']), caps=dict(base['caps'], **r.get('caps', {})),
                        skills=[s for s in skills(base, r) if s != 'SID_EVENT_CC' or 'promotes' not in r])
            if 'ranks' in r:
                top = ranks(r)
                # A type that only `looks` has starts at the rank of the class it looks like.
                first = [tables['classes'][r['looks'][t]]['base_ranks_str'][i] if c == '-' and t in r.get('looks', {}) else c
                         for i, (t, c) in enumerate(zip(fe10data.RANK_TYPES, base['base_ranks_str']))]
                low = ''.join(t if t == '-' or fe10data.RANK_WEXP[s] > fe10data.RANK_WEXP[t] else s for s, t in zip(first, top))
                want.update(max_ranks_str=top, max_ranks=decoded(top), base_ranks_str=low, base_ranks=decoded(low))
        elif table == 'items':
            want.update({k: r[k] for k in ('uses', 'might', 'hit', 'crit', 'weight') if k in r})
            if 'rank' in r:
                want['rank'] = letter(r['rank'])
            if 'only' in r:
                want['attributes'] = [a for a in base['attributes'] if not a.startswith('eq')] + ['eq' + owner[r['only']]]
            if r in raising:
                want['help_msg'] = 'MH_IID_' + r['id']
                if 'stat_bonus' in base:
                    want['stat_bonus'] = dict.fromkeys(base['stat_bonus'], 0)
            if 'reaver' in r:
                want['attributes'] = want.get('attributes', base['attributes']) + ['revatr']
            if 'effect' in r:
                want['attributes'] = [a for a in want.get('attributes', base['attributes']) if a != 'resire'] + ['resire'] * (r['effect'] == 'drains')
            # `magic`, `pierces`, `halves` and `backfires` leave nothing in the files: the host does them.
            if 'price' in r:
                want['price_per_use'] = r['price'] // r['uses']
            if 'effective' in r:
                want['effective_vs'] = [KINDS[k] for k in KINDS if k in r['effective']]
            if 'icon' in r:  # its cell is checked with the pictures
                want['icon'] = made['icon']
        else:
            job = tables['classes']['JID_' + r['class']]
            stats = dict(r.get('stats', {}), hp=r['hp'])
            if 'con' in stats:
                want['con'] = stats.pop('con') - job['con']
            want.update(help_msg='MNPID_' + r['id'], job='JID_' + r['class'],
                        skills=[s for s in skills(base, r) if s != 'SID_HERO'] + (['SID_EQ_' + owner[r['id']]] if r['id'] in owner else []),
                        bases=dict(base['bases'], **{k: v - (0 if k == 'lck' else job['bases'][k]) for k, v in stats.items()}),
                        growths=dict(base['growths'], **r.get('growths', {})))
            if 'portrait' in r:
                want['face'] = 'FID_' + r['id']
            if 'level' in r:
                want['level'] = r['level']
            if 'ranks' in r:
                want.update(weapon_ranks_str=ranks(r), weapon_ranks=decoded(ranks(r)))
        check('%s: a copy of %s with its own values' % (r['id'], r['base']), made == dict(base, **want))

# A terrain with bonuses, costs or a fight of its own takes the record of a variant that the disc does not use, in this order.
SPARE = [5, 6, 7, 9, 10, 11, 12, 18, 19, 20, 23, 24, 25, 28, 48, 49, 52, 53, 54, 56]
LOOKS = {'plain': '平地', 'paved': '石畳', 'shallows': '浅瀬１', 'sand': '砂地１', 'bushes': '茂み', 'marsh': '沼', 'deep': '池', 'cliff': '崖'}
ground_a, ground_b = ([{k: v for k, v in r.items() if k != 'params_offset'} for r in fe10data.parse_terrain(d)] for d in (old, new))
# The 3D scene of a fight by terrain: the campaign writes these tables again, a row for each chapter.
SCENES = {'plain': 'bg汎用01草原2', 'forest': 'bg汎用02森林', 'mountain': 'bg汎用03岩山', 'cliff': 'bg0313崖1', 'river': 'bg0107川',
          'bridge': 'bg0107橋上', 'marsh': 'bg0303沼地', 'desert': 'bg0404砂漠', 'snow': 'bg0315平地1', 'village': 'bg0202村1',
          'town': 'bg0101街', 'rampart': 'bg0205城壁1', 'hall': 'bg0111室内1', 'cave': 'bg0203洞窟2'}
FIGHTS = {'plain': 'plain', 'paved': 'town', 'shallows': 'river', 'sand': 'desert', 'bushes': 'forest', 'marsh': 'marsh', 'deep': 'river',
          'cliff': 'mountain'}
index_of = {}
for r in ground_a:
    index_of.setdefault(r['name_jp'], r['index'])
changed = [t for t in db['terrain'] if {'avoid', 'def', 'res', 'heal', 'costs', 'fight'} & set(t)]
# Who pays each of the 23 costs of a terrain, by the movement type of the classes (fe10data.md); laguz and villagers keep the preset's.
WALKERS = ['foot'] * 4 + ['armor'] * 2 + ['mage'] * 2 + ['rider'] * 2 + ['flier'] + ['thief'] * 2 + ['brigand'] + [None] * 9
terrain_name = {t['id']: LOOKS.get(t.get('radiant')) for t in db['terrain']}
wanted = [dict(r) for r in ground_a]
for t, at in zip(changed, SPARE):
    like = ground_a[index_of[LOOKS[t['radiant']]]]
    wanted[at] = dict(like, index=at, id=ground_a[at]['id'], unk_0d=ground_a[at]['unk_0d'], name_jp=ground_a[at]['name_jp'],
                      name_msg='MT_own_' + t['id'], heal=t.get('heal', like['heal']),
                      bonus_a={k: t.get(k, like['bonus_a'][k]) for k in ('avoid', 'def', 'res')},
                      flags=like['flags'] & (~1 if any(v and w != 'flier' for w, v in t.get('costs', {}).items()) else ~0),
                      move_cost=[t['costs'][w] or None if w in t.get('costs', {}) else c for w, c in zip(WALKERS, like['move_cost'])])
    terrain_name[t['id']] = ground_a[at]['name_jp']
if shot:  # units can stand there
    wanted[index_of['アーチ']] = dict(ground_a[index_of['平地']], **{k: ground_a[index_of['アーチ']][k] for k in ('index', 'id', 'unk_0d', 'name_jp', 'name_msg')})
check('terrain: %d with bonuses, costs or fights of their own, the others unchanged' % len(changed), len(changed) <= len(SPARE) and wanted == ground_b)
rest = [fe10data.parse_skills, fe10data.parse_game_data]
check('other tables unchanged', all(json.dumps(p(old), default=str) == json.dumps(p(new), default=str) for p in rest))
before, after = fe10data.parse_chapters(old), fe10data.parse_chapters(new)
count = len(chapters)
check('chapter records outside the campaign unchanged',
      [clean(r) for r in before[:1] + before[count + 1:]] == [clean(r) for r in after[:1] + after[count + 1:len(before)]] and
      len(after) == len(before) + max(0, count - 54))
new_slots = ['05%d' % chapter_number(i) for i in range(54, count)]
slots = [r['cid'] for r in before[1:min(count, 54) + 1]] + ['C' + s for s in new_slots]
chapter_maps = [r['map'] for r in before[1:min(count, 54) + 1]] + ['bmap' + s for s in new_slots]
fights, rows = fe10data.parse_battle_terrain(new), []
for place, ch in zip(chapter_maps, chapters):
    flat = ch['radiant']['map'] == 'flat'
    row = dict.fromkeys(range(199))
    row[0] = SCENES['plain' if flat else 'town']
    if flat:
        row[index_of['橋']] = SCENES['bridge']
    for t in db['terrain']:
        if 'radiant' in t and (flat or 'fight' in t):
            row[index_of[terrain_name[t['id']]]] = SCENES[t.get('fight', FIGHTS[t['radiant']])]
    rows.append({'map': place, 'bg_index': list(row.values())})
check('the scene of a fight on each terrain', rows == [dict(m, bg_index=[None if i is None else fights['names'][i] for i in m['bg_index']])
                                                      for m in fights['maps']])
common, common_old = texts(data(built, 'Mess/e_common.m')), texts(data(disc, 'Mess/e_common.m'))
titles = {'MCT' + s[1:] + t for s in slots for t in ('', '_0', '_1', '_2')}
ARCHES = {'IID_LONGARCH': 'MT_アーチろ', 'IID_IRONARCH': 'MT_アーチあ', 'IID_KILLERARCH': 'MT_アーチき'}
rage = any(i.get('effect') == 'enrages' for i in db.get('items', []))  # an enraged unit has the disc's status Shock, by another name
check('messages of the disc unchanged, except the titles',
      all(common[k] == (b'Berserk' if rage and k == 'MP_SHOCK' else v) for k, v in common_old.items() if k not in titles | {ARCHES[b] for b in shot}))
check('names of the ballistae', all(common[ARCHES[b]].decode() == by_id['items'][own]['name'] for b, own in shot.items()))
check('names of the terrains with bonuses', all(common['MT_own_' + t['id']].decode() == t['name'] for t in changed))
check('names', all(common['M%sID_%s' % (p, r['id'])].decode() == r['name']
                   for t, p in (('classes', 'J'), ('characters', 'P'), ('items', 'I')) for r in db[t]))

start = lambda root: cmb.Script(data(root, 'Scripts/startup.cmb'))
listing = lambda s: [(f.name, f.kind, f.argc, f.index, '\n'.join(s.pseudo(f))) for f in s.functions]
if campaign.get('flags'):
    a, b = listing(start(disc)), listing(start(built))
    index = next(i for i, f in enumerate(a) if f[0] == 'RegistGlobalFlags')
    flags = ''.join('    global("C_%s");\n' % f for f in campaign['flags'])
    body = a[index][4].replace('    return 0;', flags + '    return 0;')
    check('startup script: only the flags added, at the end',
          a[:index] + [a[index][:4] + (body,)] + a[index + 1:] == b)

person = lambda u: by_id['characters'][u['character']]
for n, (cid, ch) in enumerate(zip(slots, chapters)):
    r = after[n + 1 if n < 54 else len(before) + n - 54]
    unit = {u['id']: u for u in ch['units']}
    leader = 'PID_' + unit[ch['defeat']['unit']]['character']
    win, loss, name = ch['victory'], ch['defeat'], campaign['chapters'][n]
    others = [unit[u]['character'] for u in loss.get('others', [])]
    label = 'c%d' % (n + 1)
    dies = ['ML_' + label] + ['ML%d_%s' % (i + 1, label) for i in range(len(others))]
    goal = {'win': ['MW_' + label], 'lose': dies + ['MLT_' + label] * ('turns' in loss)}
    check(cid + ': the game keeps the labels of the goals whole', all(len(k) < 12 for k in goal['win'] + goal['lose']))
    called = lambda u: by_id['characters'][unit[u]['character']]['name']
    lasting = lambda t: '%d turn%s' % (t, 's' * (t > 1))
    said = {'rout': lambda: 'Rout enemy', 'seize': lambda: 'Seize', 'boss': lambda: 'Defeat ' + called(win['unit']),
            'survive': lambda: 'Survive for ' + lasting(win['turns']), 'arrive': lambda: called(win['unit']) + ' arrives',
            'escape': lambda: called(win['unit']) + ' escapes'}[win['kind']]()
    texts_of = [said] + [called(u) + ' dies' for u in [loss['unit']] + loss.get('others', [])]
    texts_of += [lasting(loss['turns']) + ' complete'] if 'turns' in loss else []
    check(cid + ': goals on screen', [common[k].decode() for k in goal['win'] + goal['lose']] == texts_of)
    same = ('unk_88', 'unk_89', 'unk_8a', 'weather', 'battle_bg', 'base_room')
    check(cid + ': chapter record', r['cid'] == r['script'] == r['message_file'] == cid and r['chapter_no'] == chapter_number(n) and
          r['map'] == chapter_maps[n] and r['leader'] == leader and r['conditions'] == [goal] * 3 and
          all(r[k] == before[1][k] for k in same) and r['unk_8c'] == '%02x' % bool(ch.get('preparations')) + before[1]['unk_8c'][2:])
    check(cid + ': titles', common['MCT%s_2' % cid[1:]].decode() == ch['name'] and common['MCT%s_1' % cid[1:]].decode() == 'Ch.%d' % shown_numbers()[n])
    place, (ox, oy) = r['map'], (ch['radiant']['x'], ch['radiant']['y'])

    m = mapdata.open_file(os.path.join(built, 'zmap', place, 'map.cmp'))
    check(cid + ': shade of the fog', m.header['fow_fill'] == (90 if 'fog' in ch else 180))
    # What the game sees at the start: a map of ours has a roof layer only for its closed doors, cracked walls and dead trees.
    grid, rows = m.terrain_grid('roof' if 'roof' in m.layers and ch['radiant']['map'] == 'flat' else 'main'), ch['map']
    w, h = len(rows[0]), len(rows)
    flat = ch['radiant']['map'] == 'flat'
    size = (w + 2 * ox, h + 2 * oy) if flat else (32, 30)
    inside = lambda x, y: ox <= x < ox + w and oy <= y < oy + h
    ground = lambda x, y: terrain_name[rows[y - oy][x - ox]] or ('平地' if flat else None)
    disc_map = None if flat else mapdata.open_file(os.path.join(disc, 'zmap', 'bmap0101', 'map.cmp')).terrain_grid()
    wanted = [[(inside(x, y) and ground(x, y)) or ('進入禁止' if flat else disc_map[y][x]) for x in range(size[0])]
              for y in range(size[1])]
    # Scenery changes the rules under its footprint: one placement for each piece, after the ground.
    under = [i['rect'] for i in m.mapinst()[1:]] if flat else []
    chests = [(v['x'] + ox, v['y'] + oy) for v in ch.get('places', []) if v['kind'] == 'chest']
    ROOFS = {'door': '扉', 'wall': '壊れる射壁', 'tree': '枯れ木'}
    doors = [(v['x'] + ox, v['y'] + oy, v.get('turn', 0), ROOFS[v['kind']]) for v in ch.get('places', []) if v['kind'] in ROOFS]
    # A house that falls has its ruin on the same tiles: those of the disc's Crimea next to a visit that can be destroyed.
    near = {(v['x'] + i, v['y'] + j) for v in ch.get('places', []) if 'destroyable' in v for i, j in ((0, 0), (1, 0), (-1, 0), (0, 1), (0, -1))}
    wide = lambda p: (2, 3) if p.get('turn', 0) % 2 else (3, 2)
    ruins = [p for p in ch.get('props', []) if p['model'].split('/')[-1] in ('house_crm01', 'house_crm02', 'bar_crm01') and
             any(p['x'] <= x < p['x'] + wide(p)[0] and p['y'] <= y < p['y'] + wide(p)[1] for x, y in near)]
    shooters = [(v['x'] + ox, v['y'] + oy, v.get('turn', 0), by_id['items'][v['item']]['base']) for v in ch.get('places', []) if v['kind'] == 'ballista']
    trees = [v for v in ch.get('places', []) if v['kind'] == 'tree']
    check(cid + ': scenery', len(under) == len(ch.get('props', [])) + len(chests) + len(doors) + len(ruins) + len(shooters) + len(trees))
    if trees: # Each has a trunk, hidden on its tile and the next one, which BuildInstShow finds.
        shown = [tuple(i['rect']) for i in m.mapinst() if i['model'] == 'fdtr01' and m.mapdesc()[i['desc']]['flags'] & 0x80010 == 0x80000]
        check(cid + ': trunks', sorted(shown) == sorted((min(v['x'], v['to']['x']) + ox, min(v['y'], v['to']['y']) + oy, max(v['x'], v['to']['x']) + ox, max(v['y'], v['to']['y']) + oy) for v in trees))
    if shooters:
        shown = [(i['rect'], i['rot']) for i in m.mapinst() if i['model'] == 'shot01']
        check(cid + ': ballistae', sorted((tuple(r), t) for r, t in shown) == sorted(((x, y, x, y), -64 * t % 256) for x, y, t, _ in shooters) and
              all(grid[y][x] == 'アーチ' for x, y, *_ in shooters))
    if flat:
        check(cid + ': a roof layer only with doors, cracked walls, dead trees and houses that fall', ('roof' in m.layers) == bool(m.header['flags'] & 0x10000000) == bool(doors or ruins))
    if doors:
        shown = [(i['x'], i['y'], i['rot']) for i in m.mapinst() if m.mapdesc()[i['desc']]['flags'] & 0x1000]
        opened = m.terrain_grid()
        apart = {(x, y) for y in range(size[1]) for x in range(size[0]) if grid[y][x] != opened[y][x]}
        check(cid + ': doors', sorted(shown) == sorted((x, y, -64 * turn % 256) for x, y, turn, _ in doors) and apart == {d[:2] for d in doors} and
              all(grid[y][x] == roof and opened[y][x] == wanted[y][x] for x, y, _, roof in doors))
    if chests:
        shown = [tuple(i['rect'][:2]) for i in m.mapinst() if i['model'] == 'trsr01']
        check(cid + ': chests', all(shown.count(at) == 1 and grid[at[1]][at[0]] == '宝箱' for at in chests))
    for x0, y0, x1, y1 in under:
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if grid[y][x] != wanted[y][x]:
                    wanted[y][x] = grid[y][x]
    check('%s: map %s, %d x %d' % ((cid, place) + size), m.prefix == place and grid == wanted)

    # What a unit does in its turn: the attack and move sequences of the game.
    acts = {'advance': ('SEQ_ALLUNITATTACK100', 'SEQ_NEARESTUNITMOVE'), 'near': ('SEQ_ALLUNITATTACK100', 'SEQ_ATTACK2RANGEMOVE'),
            'wait': ('SEQ_ALLUNITATTACK100', 'SEQ_NOMOVE'), 'hold': ('SEQ_NOMOVEATTACK100', 'SEQ_NOMOVE'),
            'idle': ('SEQ_NOATTACK', 'SEQ_NOMOVE'), 'raid': ('SEQ_ALLUNITATTACK100', 'SEQ_LOOTERMOVE')}

    # Whom a visit brings has a group of its own, which the visit calls. With a turn it also comes then, unless the visit was made.
    brought = {v['unit']: i for i, v in enumerate(ch.get('places', [])) if 'unit' in v}

    def act(u):
        if u.get('ai') == 'walk':
            return 'SEQ_ALLUNITATTACK100_SHOOT100' if shooters else 'SEQ_ALLUNITATTACK100', walk_order(built, (u['to']['x'] + ox, u['to']['y'] + oy))
        ai = 'idle' if u['side'] == 'player' else u.get('ai', 'advance')
        if ai == 'hold' and (u['x'] + ox, u['y'] + oy) in {s[:2] for s in shooters}:
            return 'SEQ_0313_ATK100_EXCEPTFOR_SIGRUN&TANIS', acts[ai][1]
        return ('SEQ_ALLUNITATTACK100_SHOOT100' if shooters and acts[ai][0] == 'SEQ_ALLUNITATTACK100' else acts[ai][0]), acts[ai][1]
    # Under a condition a group of its own, by the order of the conditions in the chapter.
    tally = lambda u: tuple((k, tuple(v) if k == 'of' else v) for k, v in sorted(u.get('flags', {}).items()))
    under = lambda u: (u.get('if'), u.get('unless'), tally(u))
    conditions = [c for c in dict.fromkeys(under(u) for u in ch['units']) if c != (None, None, ())]
    late = lambda u: '_c%d' % (conditions.index(under(u)) + 1) if under(u) in conditions else ''
    when = lambda u: '_%s%d' % ('e' if 'phase' in u else 't', u['turn']) + late(u)  # in the enemies' phase, or the player's
    for rank in 'nh':
        groups = dispos.parse(os.path.join(built, 'zmap', place, 'dispos_%s.bin' % rank))['groups']
        want = {}
        for u in ch['units']:
            held = ['IID_' + i for i in u.get('items', [])]
            if 'drop' in u:
                held[len(held) - 1 - u['items'][::-1].index(u['drop'])] += '/D'
            g = {'player': 'mikata', 'enemy': 'teki', 'ally': 'midori', 'other': 'ki'}[u['side']]
            g += '_v%d' % brought[u['id']] if u['id'] in brought else when(u) if 'turn' in u else ''
            kind = {'join': 0x1848, 'forced': 0x1C40, 'free': 0x440, None: 0x48}[u.get('deploy')]
            kind |= 4 if u['id'] == ch['defeat']['unit'] else 0
            kind |= 2 if u.get('ai') == 'hold' else 0
            who = 'PID_' + u['character'] if 'character' in u else None
            want.setdefault('%s_%s_%s' % (place, g, rank), []).append(
                ((u['x'] + ox, u['y'] + oy), kind, who, held, ['SID_VILLAGEDESTROY'] if u.get('ai') == 'raid' else [],
                 act(u) + ('SEQ_NOHEAL' if u['side'] == 'player' else 'SEQ_NORMALHEAL_NOACT' if u.get('ai') == 'idle' else 'SEQ_NORMALHEAL',)))
        got = {g['name']: [(tuple(u['start']), u['flags'], u['pid'] if u['flags'] != 0x440 else None, u['items'], u['skills'],
                            (u['ai']['attack'], u['ai']['move'], u['ai']['heal']))
                           for u in g['units']] for g in groups}
        check('%s: units, rank %s' % (cid, rank), {k: sorted(map(str, v)) for k, v in want.items()} ==
              {k: sorted(map(str, v)) for k, v in got.items()} and
              all(tables['classes'].get(u['jid']) for g in groups for u in g['units']))

    s = cmb.Script(data(built, 'Scripts/%s.cmb' % cid))
    code = cmb.listing(s)
    at = '%s, %s' % (win['x'] + ox, win['y'] + oy) if 'x' in win else ''
    next_turn = lambda t: 'event[turn %d, %d, 0]' % (t + 1, t + 1)
    event = {'rout': lambda: 'event[after_action', 'seize': lambda: 'event[location %s, 13, ""]' % at,
             'arrive': lambda: 'event[location %s, 42, ""]' % at, 'escape': lambda: 'event[location %s, 14, ""]' % at,
             'survive': lambda: next_turn(win['turns']), 'boss': lambda: 'event[unit_defeat "PID_%s"]' % unit[win['unit']]['character']}[win['kind']]()
    # Each event that ends the chapter, with what it sets.
    ends = {b.split(']', 1)[0] + ']': 'gf_complete' if 'set("gf_complete")' in b else 'gf_gameover'
            for b in ('event[' + e.split('\n}', 1)[0] for e in code.split('event[')[1:]) if 'set("gf_' in b}
    wanted_ends = {'event[unit_defeat "PID_%s"]' % w: 'gf_gameover' for w in [leader[4:]] + others}
    wanted_ends.update({next_turn(loss['turns']): 'gf_gameover'} if 'turns' in loss else {})
    number = int(code.rsplit('BMSetChapter(', 1)[1].split(')')[0], 0)
    # The parts that end with BMSetChapter. The first one also has the end of the story, whose conditions are not those of a way.
    forks = ch.get('next', [])
    sure = bool(forks) and set(forks[-1]) in ({'to'}, {'end'})  # a way without a condition: the next chapter of the list has no part
    parts = code.split('MapFree();', 1)[-1].split('return 0;')[:len(forks)]
    parts[:1] = [text[story_end(text, forks[0]):] for text in parts[:1]]
    ways = [ways_on(text) for text in parts]
    check(cid + ': ways on', ways == [asked_way(w, i) for i, w in enumerate(forks)] and code.count('BMSetChapter(') == len(ways) + (not sure))
    check(cid + ': script', any(k.startswith(event) and v == 'gf_complete' for k, v in ends.items()) and
          len(ends) == len(wanted_ends) + 1 and wanted_ends.items() <= ends.items() and
          number == (led_to(forks[-1]) if sure else 54 if n + 1 == count else chapter_number(n + 1) - 1) and all('set("C_%s")' % f in code for f in win.get('set', [])))
    check(cid + ': who leaves the army', re.findall(r'UnitTransferToForceByPID\("PID_(\w+)", 7\)', code.split('MapFree();', 1)[-1]) == ch.get('depart', []))
    # One event for each phase with arrivals. It brings the groups of that phase and no other.
    arrivals = {}
    for u in ch['units']:
        if 'turn' in u:
            side = {'player': 'mikata', 'enemy': 'teki', 'ally': 'midori', 'other': 'ki'}[u['side']]
            arrivals.setdefault((u['turn'], int('phase' in u)), set()).add('%s_v%d' % (side, brought[u['id']]) if u['id'] in brought else side + when(u))
    want = {'event[turn %d, %d, %d]' % (t, t, foes): sorted('DisposRank("%s_%s")' % (place, g) for g in gs) for (t, foes), gs in arrivals.items()}
    got = {}
    for block in code.split('event[turn ')[1:]:
        body = block.split('\n}', 1)[0]
        if 'Dispos' in body: got['event[turn ' + body.split(']')[0] + ']'] = sorted(l.strip().rstrip(';') for l in body.split('\n') if 'Dispos' in l)
    moments, fog = ch.get('moments', []), ch.get('fog', {}).get('turn', 0)
    check(cid + ': arrivals', got == want and code.count('event[turn ') == len(want) + ('turns' in win) + ('turns' in loss) +
          sum(m['on'] == 'turn' for m in moments) + (fog > 1))
    # Before anybody stands on the map, or first of all that comes at its turn.
    first = code.split('event[turn %d, %d, 0]' % (fog, fog), 1)[-1].split('}', 1)[0]
    check(cid + ': fog of war', code.count('SetSight(') == (fog > 0) and
          (not fog or 'SetSight(1);' in (first if fog > 1 else code.split('MapLoad(', 1)[1].split('Dispos', 1)[0])))
    def asks(u, text):
        """Past the group: without the flag, or with it, or with too many or too few of those that count."""
        group = '_%s%s"' % ({'player': 'mikata', 'enemy': 'teki', 'ally': 'midori', 'other': 'ki'}[u['side']], when(u))
        single, want = [(f, 1 - i) for i, f in enumerate(under(u)[:2]) if f], dict(tally(u))
        lines = [l for l in text.split(group)[0].split('\n') if 'if (' in l and 'get("C_' in l][-(len(single) + bool(want)):]
        counted = lines.pop() if want else ''
        number, least = re.search(r'<= (\w+)', counted), 'least' in want
        return [(f, len(n)) for n, f in re.findall(r'(!*)get\("C_(\w+)"\)', '\n'.join(lines))] == single and (not want or (
            tuple(re.findall(r'get\("C_(\w+)"\)', counted)) == want['of'] and int(number[1], 0) == (want['least'] - 1 if least else want['most']) and ('if (!(' in counted) != least))
    for u in ch['units']:
        if under(u) in conditions:
            body = code.split('event[turn %d, %d, %d]' % (u['turn'], u['turn'], int('phase' in u)), 1)[1].split('\n}', 1)[0]
            check('%s: %s comes under its condition' % (cid, u['id']), asks(u, body))
    # Such a turn asks first whether the visit was made, and ends it.
    for who, i in brought.items():
        if 'turn' in unit[who]:
            body = code.split('event[turn %d, %d, 0]' % (unit[who]['turn'], unit[who]['turn']), 1)[1].split('\n}', 1)[0]
            check('%s: %s comes once' % (cid, who), 0 <= body.find('get("place_%d")' % i) < body.find('set("place_%d")' % i) < body.find('_mikata_v%d"' % i))
    # A group with somebody who joins later also comes at the end of the chapter, before everybody leaves the map.
    joins = ['InstantDisposRank("%s_mikata%s")' % (place, w) for _, _, w in sorted({(under(u) in conditions and conditions.index(under(u)) + 1, u['turn'], when(u)) for u in ch['units'] if 'turn' in u and u.get('deploy') == 'join' and u['id'] not in brought})]
    joins = ['InstantDisposRank("%s_mikata_v%d")' % (place, i) for i in sorted((i for who, i in brought.items() if 'turn' in unit[who] or 'later' in ch['places'][i]), reverse=True)] + joins
    won = code.split('event[flag_set "gf_complete"]' if 'event[flag_set "gf_complete"]' in code else '"gf_complete"]', 1)[1].split('\n}', 1)[0]
    check(cid + ': who joins at the end', [l.strip().rstrip(';') for l in won.split('AllUnitEscape')[0].split('\n') if 'Dispos' in l] == joins)
    for u in ch['units']:
        if joins and u['side'] == 'player' and under(u) in conditions:
            check('%s: %s joins at the end under its condition' % (cid, u['id']), asks(u, won))
    lines = texts(data(built, 'Mess/e_%s.m' % cid.lower()))
    said = {'MS_WAY_%d%s' % (i, k): w['ask'].get(v, v.capitalize()) for i, w in enumerate(ch.get('next', [])) if 'ask' in w
            for k, v in (('', 'text'), ('_YES', 'yes'), ('_NO', 'no'))}
    asked = {k: ' '.join(re.sub(rb'\x02w\d', b'', lines.pop(k).split(b'|')[-1].replace(b'\x11', b' ').replace(b'\x10', b' ')).decode().split()) for k in list(lines) if k.startswith('MS_WAY_')}
    check(cid + ': the questions of the ways', {k: ' '.join(v.split()) for k, v in said.items()} == {k: v.translate({0x2019: "'", 0x2018: "'"}) for k, v in asked.items()})
    arena_lines = [lines.pop(k) for k in list(lines) if k.startswith('MS_ARENA_')]
    shown = ' '.join(' '.join(v.replace(b'\x11', b' ').split(b'|\x02sd')[-1].decode().split())
                     for k, v in sorted(lines.items(), key=lambda i: (len(i[0]), i[0])) if k != 'MS_END' and not v.startswith((b'\x05', TEXT_ONLY)) and GMAP not in v)
    plain = str.maketrans({'\u2019': "'", '\u2018': "'", '\u201c': '"', '\u201d': '"'})
    # One event for each place: its texts, a flag of its own that is registered first, and the item.
    places, found = ch.get('places', []), code.split('event[location ')[1:]
    # A sealed door has no event: only moments open it. Its flag is there for them.
    good = len(found) == sum('sealed' not in v and v['kind'] != 'ballista' for v in places) + sum('destroyable' in v for v in places) + ('x' in win)
    for i, v in enumerate(places):
        flag = 'place_%d' % i
        if v['kind'] == 'ballista':
            continue
        if 'sealed' in v:
            good = good and code.count('regist("%s")' % flag) == 1 and 'event[location %d, %d, 11' % (v['x'] + ox, v['y'] + oy) not in code
            continue
        mine = [b.split('\n}', 1)[0] for b in found if b.startswith('%d, %d, %d, "%s"]' % (v['x'] + ox, v['y'] + oy, {'visit': 9, 'armory': 9, 'vendor': 9, 'secret': 9, 'arena': 9, 'door': 11, 'chest': 12, 'wall': 58, 'tree': 58}[v['kind']], flag))]
        good = good and len(mine) == 1 and code.count('regist("%s")' % flag) == 1 and ('set("%s")' % flag in mine[0]) == ('items' not in v) and \
            [l.split('"')[1] for l in mine[0].split('\n') if 'MindGetItem(' in l] == (['IID_' + v['item']] if 'item' in v else []) and \
            [int(n, 0) for n in re.findall(r'MindGetMoney\((\w+)\)', mine[0])] == ([v['gold']] if 'gold' in v else []) and \
            re.findall(r'set\("C_(\w+)"\)', mine[0]) == v.get('set', []) + [f for m in moments if m['on'] == 'arrival' and m['unit'] == v.get('unit', '') for f in m.get('set', [])] and \
            [l.split('"')[1] for l in mine[0].split('\n') if 'DisposRank(' in l] == (['%s_mikata_v%d' % (place, i)] if 'unit' in v else []) and \
            re.findall(r'CampaignShopOpen\((\d), "([^"]*)"\)', mine[0]) == ([(str(['armory', 'vendor', 'secret'].index(v['kind'])), ' '.join('IID_' + n for n in v['items']))] if 'items' in v and v['kind'] != 'arena' else []) and \
            ('TBoxOpen(' in mine[0]) == (v['kind'] == 'chest') and ('DoorOpen(' in mine[0]) == (v['kind'] in ROOFS) and \
            [(int(x, 0), int(y, 0), t) for x, y, t in re.findall(r'SetTerrData\((\w+), (\w+), "([^"]*)"\)', mine[0])] == ([(v['to']['x'] + ox, v['to']['y'] + oy, terrain_name[v['terrain']] or '平地')] if v['kind'] == 'tree' else []) and \
            [(int(x, 0), int(y, 0)) for x, y in re.findall(r'BuildInstShow\((\w+), (\w+)\)', mine[0])] == ([(v['to']['x'] + ox, v['to']['y'] + oy)] if v['kind'] == 'tree' else [])
        # Whoever destroys it: the house falls, and the flag of the visit ends it.
        lost = [b.split('\n}', 1)[0] for b in found if b.startswith('%d, %d, 38, "%s"]' % (v['x'] + ox, v['y'] + oy, flag))]
        good = good and len(lost) == ('destroyable' in v) and all(
            [(int(x, 0), int(y, 0)) for x, y in re.findall(r'BuildDestruction\((\w+), (\w+)\)', b)] == [(v['x'] + ox, v['y'] + oy)] and 'set("%s")' % flag in b for b in lost)
    check(cid + ': places', good)
    # The preparations: the tiles before the units stand, who stays on its tile, who cannot be chosen, and the function that opens them.
    named = [('UnitDontMoveSallyByPID' if 'turn' not in u else 'UnitNeverSallyByPID', 'PID_' + u['character']) for u in ch['units']
             if u['side'] == 'player' and 'character' in u and u['id'] not in {v.get('unit') for v in places} and ('turn' not in u or u['deploy'] == 'forced')]
    sally = re.findall(r'(\w*Sally\w*|InstantDisposRank|Opening2)\("?([^")]*)', code.split('event[', 1)[0])
    army = r['map'] + '_mikata'
    check(cid + ': preparations', [s for s in sally if s[0] != 'InstantDisposRank'] ==
          ([('SallySetByGroupRank', army)] + named + [('Opening2', '')]) and sally[:2] == [('SallySetByGroupRank', army), ('InstantDisposRank', army)]
          if ch.get('preparations') else 'Sally' not in code and 'Opening2' not in code)
    tough = re.findall(r'SetFragile\((\w+), (\w+), (\w+)\)', code)
    check(cid + ': gold', [int(g, 0) for g in re.findall(r'BMSetMoney\((\w+)\)', code)] == ([campaign['gold']] if n == 0 and campaign.get('gold') else []))
    shots = re.findall(r'SetShooter\((\w+), (\w+), (\w+), "(\w+)"\)', code)
    check(cid + ': weapons of the ballistae', [(int(x, 0), int(y, 0), int(d, 0), base) for x, y, d, base in shots] == [(x, y, 0, base) for x, y, _, base in shooters])
    hidden = [(int(x, 0), int(y, 0)) for x, y in re.findall(r'BuildInstHide\((\w+), (\w+)\)', code)]
    check(cid + ': the trunks wait hidden', hidden == [(v['to']['x'] + ox, v['to']['y'] + oy) for v in places if v['kind'] == 'tree'])
    check(cid + ': HP of the walls', [tuple(int(n, 0) for n in t) for t in tough] == [(v['x'] + ox, v['y'] + oy, v['hp']) for v in places if v['kind'] in ('wall', 'tree')])
    check(cid + ': item won', re.findall(r'UnitGetItemShowing\(UnitGetByPID\("(\w+)"\), "(\w+)"\)', code) == ([(leader, 'IID_' + win['item'])] if 'item' in win else []))
    wanted = ' '.join((by_id['characters'][e['speaker']]['name'] + ': ' if 'speaker' in e else '') + e['text']
                      for e in [e for e, behind, _ in in_scenes(ch.get('events', [])) if 'side' not in e and not behind] + [v for v in places if v['kind'] == 'visit'])
    hidden = [m for m in ch.get('moments', []) if 'item' in m]
    found_at = [b.split('\n}', 1)[0] for b in code.split('event[area ')[1:]]
    check(cid + ': items of the areas', sorted(('IID_' + m['item'], m.get('chance', 0)) for m in hidden) ==
          sorted((re.findall(r'MindGetItem\("(\w+)"\)', b)[0], int(re.findall(r'GetRnd\(\w+\) <= (\w+)', b)[0], 0) + 1 if 'GetRnd' in b else 0) for b in found_at if 'MindGetItem(' in b))
    fights = [v for v in places if v['kind'] == 'arena']
    check(cid + ': arenas', all(code.count('%s(' % n) == len(fights) for n in ('CampaignArenaEnter', 'CampaignArenaPay', 'CampaignArenaFight', 'CampaignArenaPrize')) and
          len(arena_lines) == 9 * bool(fights))
    check(cid + ': dialogue', shown == ' '.join(wanted.translate(plain).split()) and
          all('TalkEvent("%s")' % k in code for k in lines if k != 'MS_END'))
    # Portraits and moments: one event for each moment, and under each trigger its lines in order, whoever says them.
    if moments or any({'side', 'background', 'illustration', 'walk', 'map'} & set(e) for e in ch['events']):
        pid = lambda u: next('PID_' + v['character'] for v in ch['units'] if v['id'] == u) if u else ''
        heads = {'start': 'Opening0() {', 'victory': 'event[flag_set "gf_complete"]', 'defeat': 'event[unit_defeat "%s"]' % leader}
        good = True
        for i, m in enumerate(moments):
            flag, kind = 'moment_%d' % i, m['on']
            good = good and all('set("C_%s")' % f in code for f in m.get('set', []))
            if kind == 'arrival': # said where the unit comes, see below
                good = good and 'regist("%s")' % flag not in code
                continue
            if kind == 'turn':
                heads[m['id']] = 'event[turn %d, %d, 0]' % (m['turn'], m['turn'])
                continue
            if kind == 'death':
                # Before the event of the same unit that ends the chapter, which must not be the one with the lines.
                heads[m['id']] = 'event[unit_defeat "%s"]' % pid(m['unit'])
                first = code.split(heads[m['id']], 1)[-1].split('\n}', 1)[0]
                good = good and 'BGMQuietOn(' in first and 'gf_' not in first and 'regist("%s")' % flag not in code
                continue
            if kind == 'area':
                x, y = m['x'] + ox, m['y'] + oy
                heads[m['id']] = 'event[area %d, %d, %d, %d, 0, "%s"]' % (x, y, x + m['width'] - 1, y + m['height'] - 1, flag)
            else:
                side = next((u['side'] for u in ch['units'] if u['id'] == m.get('with')), None)
                heads[m['id']] = 'event[%s "%s", "%s", %d, "%s"]' % ({'talk': 'talk', 'battle': 'battle_talk'}[kind], pid(m['unit']),
                                                                     pid(m.get('with')), kind == 'battle' or side == 'player', flag)
            body = code.split(heads[m['id']], 1)[-1].split('\n}', 1)[0]
            good = good and all('set("C_%s")' % f in body for f in m.get('set', []))
            won = ['moment_%d' % k for k, o in enumerate(moments) if o.get('joins') and o['with'] in [m['with']] + m.get('also', [])] if 'joins' in m else []
            good = good and all('set("%s")' % f in body for f in won) and \
                re.findall(r'UnitTransferToForceByPID\("(\w+)", (\w+)\)', body) == ([(pid(who), '0') for who in [m['with']] + m.get('also', [])] if won else [])
            apart = [pid(o['with']) for o in moments if kind == o['on'] == 'battle' and 'with' not in m and o['unit'] == m['unit'] and 'with' in o]
            good = good and code.count(heads[m['id']]) == 1 and code.count('regist("%s")' % flag) == 1 and 'set("%s")' % flag in body and \
                [l.split('"')[1] for l in body.split('\n') if 'BossTalkExclusion(' in l] == apart
        spots = lambda text, call: sorted((int(x, 0), int(y, 0)) for x, y in re.findall(call + r'\((\w+), (\w+)\)', text))
        opened = sorted((d['x'] + ox, d['y'] + oy) for m in moments for d in m.get('opens', []))
        good = good and spots(code, 'Focus_Wait') == opened == sorted(set(spots(code, 'DoorOpen')) & set(opened))
        check(cid + ': moments', good)
        # Each place where units come, with what is said there: a turn, first about those of the turn, then about those whose visit
        # nobody made, or a visit. Then the other triggers.
        greets = lambda who: [m['id'] for m in moments if m['on'] == 'arrival' and m['unit'] in who]
        come = []
        for t, foes in sorted(arrivals):
            by_visit = [v['unit'] for v in places if 'unit' in v and unit[v['unit']].get('turn') == t and not foes]
            come.append(('turn %d, %d' % (t, foes), 'event[turn %d, %d, %d]' % (t, t, foes), 'DisposRank(',
                         sum([greets({u['id']}) for u in ch['units'] if u.get('turn') == t and int('phase' in u) == foes and u['id'] not in brought and under(u) not in conditions] + [greets({w}) for w in by_visit] +
                             [greets({u['id']}) for c in conditions for u in ch['units'] if under(u) == c and u['turn'] == t and int('phase' in u) == foes], [])))
        for i, v in enumerate(places):
            if 'unit' in v: come.append(('visit %d' % i, 'event[location %d, %d, 9, "place_%d"]' % (v['x'] + ox, v['y'] + oy, i), 'DisposRank(', greets({v['unit']})))
        for trigger, head, first, triggers in [c for c in come if c[3]] + [(t, h, None, None) for t, h in heads.items()]:
            # A turn may have two events: arrivals, then the lines.
            # The fall of a unit may have two as well: its last words, then the end of the chapter.
            bodies = [b.split('\n}', 1)[0] for b in code.split(head)[1:]]
            if first:
                bodies = [b.split(first, 1)[1] for b in bodies if first in b]
            elif head.startswith('event[turn '):
                bodies = [b for b in bodies if 'DisposRank(' not in b]
            if any(m['id'] == trigger and m['on'] == 'death' for m in moments):
                bodies = bodies[:1]
            elif any(m['on'] == 'death' and heads[m['id']] == head for m in moments):
                bodies = bodies[1:]
            if trigger == 'start' and ch.get('preparations'): # the intro before them, the start after them
                bodies.append(code.split('Opening2() {', 1)[-1].split('\n}', 1)[0])
            body = '\n'.join(bodies)
            if 'TalkEvent("MS_WAY_' in body:  # the questions of the ways come after the story, on a screen of their own
                body = body.split('TalkEvent("MS_WAY_')[0].rsplit('Comeback();', 1)[0]
            said = framed(body, lines)
            want, mapped = [], False
            for e, behind, place in sum(([i for i in in_scenes(ch['events']) if i[0]['on'] == on]
                                         for on in triggers or {'start': ('intro', 'start'), 'victory': ('victory', 'outro')}.get(trigger, (trigger,))), []):
                text = ' '.join(e.get('text', '').translate(plain).split())
                if behind:
                    want += [(None, k, e[k]) for k in ('background', 'illustration') if k in e]
                    mapped = mapped and not {'background', 'illustration'} & set(e) or 'map' in e
                    want += [(e.get('speaker', '0'), None if mapped else place, text)] if text else []
                elif 'side' in e:
                    want.append((e['speaker'], e['side'], text))
                else:
                    want.append((None, None, by_id['characters'][e['speaker']]['name'] + ': ' + text))
            want = [(who, where, scenery.get((where, what), what)) for who, where, what in want]
            merge = lambda parts: [(who, where, ' '.join(p[2] for p in same)) for (who, where), same in itertools.groupby(parts, lambda p: p[:2])]
            check('%s: who says what, %s' % (cid, trigger), merge(said) == merge(want))
            here = [e for on in {'start': ('intro',), 'victory': ('outro',)}.get(trigger, ()) for e in ch['events'] if e['on'] == on]
            if any('map' in e for e in here):
                check('%s: what the world map shows, %s' % (cid, trigger), same_maps(maps_of(body, built), maps_in(here, maps)))
            if any('walk' in e and e['on'] == trigger for e in ch['events']):
                check('%s: who walks when, %s' % (cid, trigger), walks_of(body) == walks_in([e for e in ch['events'] if e['on'] == trigger], pid, ox, oy))

# Backgrounds of the project: the table of the disc keeps its own records, each new one names a picture of the size of the disc's.
pictures = [k for k in scenery if not re.fullmatch('s/[a-z0-9]{3}', k[1])]
if pictures:
    before, after = [ISBin(data(r, 's/rect.bin')) for r in (disc, built)]
    a, b = before.labels, after.labels
    check('backgrounds: %d added' % len(pictures), {n: b.get(n) for n in a} == a and after.data[:len(before.data)] == before.data and
          sorted(set(b) - set(a)) == sorted('RID_' + scenery[k] for k in pictures))
    images = [tpl.TPL.from_file(os.path.join(built, 's', scenery[k])).images for k in pictures]
    check('backgrounds: 608 x 296, illustrations: 608 x 448', all([(i.width, i.height) for i in of] == [(608, 448 if k[0] == 'illustration' else 296)] for k, of in zip(pictures, images)))

for name, (_, file) in maps.items():
    if name != 'tellius':
        shapes = [[(i.width, i.height, i.format) for i in tpl.TPL.from_file(os.path.join(built, 'gmap', 'tpl', file + end)).images] for end in ('.cms', '_w.cms')]
        check('world map %s: %d x %d, for both screens' % ((file,) + map_size(name)[1]), shapes == [[map_size(name)[1] + (4,)]] * 2)

# Portraits: the disc's records stay first, then one for each character who speaks with one or has a picture of the project.
# Without a picture it is the face of the person it copies.
own = {c['id']: c['portrait'] for c in db['characters'] if 'portrait' in c}
staged = {e.get('speaker', '0') for ch in chapters for e, behind, _ in in_scenes(ch['events']) if behind and ('speaker' in e or 'text' in e)}
staged |= {'0'} if any({'background', 'illustration', 'map'} & set(e) for ch in chapters for e in ch['events']) else set()
talkers = sorted({e['speaker'] for ch in chapters for e in ch['events'] if 'side' in e} | set(own) | staged)
new_faces = {p['pid']: p['face'] for p in fe10data.parse_persons(new)}
check('persons show their own picture', all(new_faces['PID_' + who] == 'FID_' + who for who in own))
if talkers:
    disc_faces = {p['pid']: p['face'] for p in fe10data.parse_persons(old)}

    def faces(root, name):
        b = ISBin(data(root, name))
        word = lambda at: int.from_bytes(b.data[at:at + 4], 'big')
        text = lambda at: b.data[at:b.data.index(b'\0', at)].decode('shift_jis')
        return [[text(word(at + 4 * i)) for i in range(4)] + [b.data[at + 16:at + 48]]
                for at in range(word(4), word(4) + 0x30 * word(0), 0x30)]

    for folder in ('Face/', 'Face/wide/'):
        name = folder + 'facedata.bin'
        before, after = faces(disc, name), faces(built, name)
        known = {f[0]: f for f in before}
        good = after[:len(before)] == before and len(after) == len(before) + len(talkers) + len(staged)
        for who, f in zip(sorted(staged), after[len(before) + len(talkers):]):
            good = good and f[0] == 'FID_L_' + who and f[2] == 'MPID_' + who and not f[4][0x11] & 4 and (who not in own or f[3] == 'own_L_' + who + '.cms')
        for who, f in zip(talkers, after[len(before):]):
            if who in own:  # no eyes and no mouth to move, a large variant, the icon in image 2, nothing in minipack.cms
                want = ['FID_' + who, 'FID_L_' + who, 'MPID_' + who, 'own_' + who + '.cms']
                numbers = f[4]
                moves = [k in by_id['characters'][who] for k in ('eyes', 'mouth')]
                if any(moves):  # the icon is the last image, and each place is inside the picture
                    places_ = [int.from_bytes(numbers[i:i + 2], 'big', signed=True) for i in range(0, 12, 2)]
                    good = (good and f[:4] == want and numbers[0x11] == moves[0] + 2 * moves[1] + 4 * (who not in staged) and
                            all((0 <= v < 192) == moves[i // 4] for i, v in enumerate(places_)))
                    continue
                good = (good and f[:4] == want and numbers[:12] == b'\xff' * 12 and numbers[0x10:0x14] == bytes([0, 0 if who in staged else 4, 0, 2]) and
                        numbers[0x1c:0x1e] == b'\xff\xff')
                continue
            origin = known[disc_faces[by_id['characters'][who]['base']] if who != '0' else 'FID_DUMMY']
            numbers = bytearray(origin[4])
            numbers[0x11] &= 0xfb  # no large variant
            good = good and f == ['FID_' + who, origin[1], 'MPID_' + who, origin[3], bytes(numbers)]
        check(name + ': %d portraits added' % len(talkers), good)
        for who, path in own.items():
            images = tpl.TPL.from_file(os.path.join(built, *folder.split('/'), 'own_' + who + '.cms')).images
            c = by_id['characters'][who]
            if 'mouth' in c or 'eyes' in c:
                count = 3 + 6 * ('mouth' in c) + 6 * ('eyes' in c)
                check('%sown_%s.cms: %d images' % (folder, who, count), len(images) == count and all(i.format == 9 for i in images) and
                      [(images[i].width, images[i].height) for i in (0, 1, -1)] == [(192, 128), (192, 128), (64, 64)])
                continue
            check('%sown_%s.cms: a palette each, 192 x 128 twice and 64 x 64' % (folder, who),
                  [(i.width, i.height, i.format) for i in images] == [(192, 128, 9), (192, 128, 9), (64, 64, 9)])
            w, h, rgba = tpl.read_png(os.path.join(source, 'art', *path.split('/')))
            if (w, h) == (192, 128) and folder == 'Face/':  # shown as it is, but for the colours
                got = images[0].decode()[2]
                off = [abs(a - b) for i in range(0, len(rgba), 4) if rgba[i + 3] > 40 for a, b in zip(rgba[i:i + 4], got[i:i + 4])]
                check('%sown_%s.cms: the picture of the project, %d off at most' % (folder, who, max(off)), max(off) < 40)

end = cmb.Script(data(built, 'Scripts/CFINAL.cmb'))
# Icons: the sheets keep every cell of the disc but those of the pictures, which nothing else in the campaign shows.
drawn = {r['id']: r['icon'] for r in db['items'] if 'icon' in r}
if drawn:
    cells = {i: tables['items']['IID_' + i]['icon'] for i in drawn}
    others = {tables['items']['IID_' + r['id']]['icon'] for r in db['items'] if 'icon' not in r}
    check('icons: a cell for each picture', len(set(cells.values())) == len(set(drawn.values())) == len(set(zip(cells.values(), drawn.values()))) and
          not others & set(cells.values()) and all(0 <= c < 256 for c in cells.values()))
    for name, across in ('icon.cms', 24), ('icon_wide.cms', 18):
        a, b = [tpl.TPL.from_file(os.path.join(root, 'window', name)).images for root in (disc, built)]
        w, h = a[0].width, a[0].height
        before_, after_ = a[0].decode()[2], b[0].decode()[2]
        cell = lambda img, n: [img[4 * (w * (n // 32 * 24 + y) + n % 32 * across):][:4 * across] for y in range(24)]
        check('%s: the other icons unchanged' % name, (w, h) == (b[0].width, b[0].height) == (32 * across, 288) and
              a[1].decode() == b[1].decode() and
              all(cell(before_, n) == cell(after_, n) for n in range(384) if n - 128 not in cells.values()))
        for who, path in sorted(drawn.items()):
            pw, ph, rgba = tpl.read_png(os.path.join(source, 'art', *path.split('/')))
            assert pw == ph
            rows, far = cell(after_, 128 + cells[who]), 0
            for y in range(24):
                for x in range(across):  # the middle of the pixel in the picture
                    at = 4 * (int((y + .5) * ph / 24) * pw + int((x + .5) * pw / across))
                    p, q = rgba[at:at + 4], rows[y][4 * x:4 * x + 4]
                    far += abs(p[3] - q[3]) + (sum(abs(p[k] - q[k]) for k in range(3)) if p[3] and q[3] else 0)
            check('%s: %s, %.1f off a pixel' % (name, who, far / 24 / across), far / 24 / across < 30)
# Music: the records of the chapters name it, and a file of the project is a stream under the name of one of the disc.
music = [c.get('music') for c in chapters]
if any(music):
    name = 'Sound/sound_data_en.cms'
    quiet, loud = [SoundData(os.path.join(root, *name.split('/'))) for root in (disc, built)]
    archive = Rsar(data(disc, 'Sound/sound_us.brsar'))
    path_of = {s['label']: archive.files[s['file']]['external'] for s in archive.sounds}
    was, now = [{r['label']: r for r in t.dump('bgm')} for t in (quiet, loud)]
    themes, hosts = dict(zip(slots, music)), {}
    ok = True
    quiet_rows, loud_rows = quiet.dump('map_bgm'), loud.dump('map_bgm')
    if any(music[54:]):  # rows for the new chapters, before the one that serves all others
        at = next(i for i, r in enumerate(quiet_rows) if not r['chapter'])
        like = next(r for r in quiet_rows if r['chapter'] == slots[0])
        quiet_rows[at:at] = [dict(json.loads(json.dumps(like)), chapter=s) for s in slots[54:]]
        ok &= len(quiet_rows) == len(loud_rows)
    for a, b in zip(quiet_rows, loud_rows):
        want = themes.get(a['chapter'])
        if want and want.endswith('.wav'):
            ok &= hosts.setdefault(want, b['map'][0]) == b['map'][0]
            a['map'][0] = b['map'][0]
        elif want:
            a['map'][0] = want
        ok &= a == b
    check('music: the theme of each chapter, and nothing else in its record', ok)
    check('music: the other sounds unchanged', all(now[k] == was[k] for k in was if k not in hosts.values()) and was.keys() == now.keys() and
          all(quiet.dump(t) == loud.dump(t) for t in ('battle_bgm', 'sfx', 'voice')))
    paths = [path_of[now[label]['sound']] for label in hosts.values()]
    elsewhere = {path_of.get(r['sound']) for k, r in was.items() if not k.startswith(('BGM_EVT_', 'BGM_ROOM_'))}
    elsewhere |= {path_of[was[m]['sound']] for m in music if m in was}
    check('music: a stream of its own for each file, of a scene of the disc', len(set(paths)) == len(paths) and not set(paths) & elsewhere)
    for wav, path in zip(hosts, paths):
        with wave.open(os.path.join(source, 'art', *wav.split('/')), 'rb') as w:
            step, count, sample_rate = w.getsampwidth(), w.getnframes(), w.getframerate()
            raw = w.readframes(count)
            channels = w.getnchannels()
        stream = brstm.load(os.path.join(built, 'Sound', *path.split('/')))
        got = stream.decode()
        want = [[int.from_bytes(raw[at + step - 2:at + step], 'little', signed=True) for at in range(c * step, stream.nsamples * channels * step, channels * step)]
                for c in range(channels)]
        check('%s: the samples of %s, looped from %s' % (path, wav, stream.loop_start), stream.rate == sample_rate and stream.loop and
              stream.nsamples <= count and [list(c) for c in got] == want)
check('ending', [f.name for f in end.functions] == ['Startup', 'BeforeEpilogue', 'AfterEpilogue', 'GrandFinale'])
sys.exit(failed != 0)
