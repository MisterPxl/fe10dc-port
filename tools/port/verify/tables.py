#!/usr/bin/env python3
"""Compare the port's FE10Data runtime tables (bot `tabledump PATH`, port/rvl-extra/verify_tables.cpp)
with FE10Data.cms on the disc, decoded on its own by tools/formats/fe10data.py.

    python3 tools/port/verify/tables.py orig/RFEE01/files/FE10Data.cms tables.txt

The expected runtime value of every field comes from the file record and the runtime column of
docs/formats/fe10data.md (not from the port's loader code). Runtime numbers are little-endian
in the port; skill records stay in file form (big-endian). Exit 1 when anything differs.
Reads only game data; writes nothing.
"""
import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "formats"))
import fe10data as fd  # noqa: E402

RANK = fd.RANK_WEXP
AFF = fd.AFFINITY_INDEX


def load_dump(path):
    tabs = {"P": {}, "C": {}, "I": {}, "S": {}}
    for line in open(path, encoding="latin-1"):
        if line.startswith("#") or not line.strip():
            continue
        parts = line.rstrip("\n").split(" ")
        tag, idx, size, hexs = parts[0], int(parts[1]), int(parts[2], 16), parts[3]
        refs = {}
        for r in parts[4:]:
            o, v = r.split("=", 1)
            refs[int(o, 16)] = v.replace("%20", " ").replace("%25", "%")   # verify_tables.cpp str()
        tabs[tag][idx] = (bytes.fromhex(hexs), refs)
    return tabs


class Cmp:
    def __init__(self):
        self.bad = 0
        self.ok = 0
        self.lines = []

    def eq(self, where, got, want):
        if isinstance(got, str) and isinstance(want, str):   # port text is raw bytes (latin-1), disc text decoded
            try:
                got = got.encode("latin-1").decode("cp932")
            except UnicodeError:
                pass
        if got == want:
            self.ok += 1
        else:
            self.bad += 1
            if len(self.lines) < 400:
                self.lines.append("%s: port %r, disc %r" % (where, got, want))


def s8(v):
    return v - 256 if v >= 128 else v


def ref_id(refs, off):
    """the ID a pointer word refers to (string or record), None for null/unknown"""
    v = refs.get(off)
    if v is None:
        return None
    if v.startswith("BE:"):
        v = v[3:]
    return v.split(":", 1)[1]


def skill_refs(refs, lo, hi):
    out = []
    for o in sorted(refs):
        if lo <= o < hi:
            v = refs[o]
            if v.startswith("BE:"):
                v = v[3:]
            if v.startswith("S:"):
                out.append(v[2:])
    return out


def ranks_u16(raw, off):
    return list(struct.unpack_from("<12H", raw, off))


def want_ranks(s):
    return [RANK.get(c, None) for c in (s or "-" * 12)]


def check_persons(c, db, tab, sid_female="SID_FEMALE"):
    for p in fd.parse_persons(db):
        i = p["index"]
        if i not in tab:
            c.eq("P%d" % i, "missing", "present")
            continue
        raw, refs = tab[i]
        w = "P%d %s" % (i, p["pid"])
        for off, k in ((0, "pid"), (4, "name_msg"), (8, "help_msg"), (0x10, "face"), (0x14, "job")):
            c.eq(w + " " + k, ref_id(refs, off), p[k])
        c.eq(w + " id", struct.unpack_from("<H", raw, 0x1C)[0], i)
        c.eq(w + " level", raw[0x1E], p["level"])
        c.eq(w + " con", s8(raw[0x1F]), p["con"])
        c.eq(w + " unk20", s8(raw[0x20]), p["unk_b18"])
        c.eq(w + " authority", raw[0x21], p["authority"])
        for k, n in enumerate(fd.STATS8):
            c.eq(w + " base " + n, s8(raw[0x22 + k]), p["bases"][n])
            c.eq(w + " growth " + n, raw[0x2A + k], p["growths"][n])
        c.eq(w + " ranks", ranks_u16(raw, 0x32), want_ranks(p["weapon_ranks_str"]))
        want = ([sid_female] if p["female"] else []) + [s for s in p["skills"] if s]
        if p["extra_skill"]:
            want.append(p["extra_skill"])
        c.eq(w + " skills", sorted(skill_refs(refs, 0x4C, 0xDC)), sorted(want))
        c.eq(w + " affinity", s8(raw[0xE1]), AFF.get(p["affinity"], -1) if p["affinity"] else -1)
        c.eq(w + " bio", (raw[0xE4], raw[0xE5], raw[0xE3], raw[0xE0]),
             (p["biorhythm"], p["unk_b1"], p["unk_b2"], p["unk_b3"]))
        g = p["laguz_gauge"]
        c.eq(w + " gauge", tuple(s8(x) for x in raw[0xE8:0xEC]),
             (g["turn_gain"], g["battle_gain"], g["turn_loss"], g["battle_loss"]))
        c.eq(w + " anims", [ref_id(refs, o) for o in (0xEC, 0xF0, 0xF4, 0xF8)], p["anims"])


def check_jobs(c, db, tab):
    for j in fd.parse_jobs(db):
        i = j["index"]
        if i not in tab:
            c.eq("C%d" % i, "missing", "present")
            continue
        raw, refs = tab[i]
        w = "C%d %s" % (i, j["jid"])
        for off, k in ((0, "jid"), (4, "name_msg"), (8, "name_jp"), (0xC, "help_msg"), (0x10, "prev_job"),
                       (0x14, "next_job"), (0x18, "alt_job"), (0x1C, "natural_weapon"), (0x20, "anim")):
            c.eq(w + " " + k, ref_id(refs, off), j[k])
        c.eq(w + " base ranks", ranks_u16(raw, 0xB8), want_ranks(j["base_ranks_str"]))
        c.eq(w + " max ranks", ranks_u16(raw, 0xD0), want_ranks(j["max_ranks_str"]))
        c.eq(w + " con", raw[0xF0], j["con"])
        c.eq(w + " pairs", (raw[0xF1], s8(raw[0xF2]), raw[0xF3], s8(raw[0xF4])),
             (j["unk_b1"], j["unk_b2"], j["unk_b3"], j["unk_b4"]))
        c.eq(w + " move", raw[0xF5], j["move"])
        c.eq(w + " skill capacity", raw[0xF7], j["skill_capacity"])
        c.eq(w + " unk f6/f8/f9/fa", (raw[0xF6], raw[0xF8], raw[0xF9], raw[0xFA]),
             (j["unk_b12"], j["unk_b11"], j["unk_b8"], j["unk_b7"]))
        allsk = [s for s in j["skills"] if s]
        c.eq(w + " max level", raw[0xFB], 40 if "SID_ANIMALIZE" in allsk + [j["extra_skill"]] else 20)
        for k, n in enumerate(fd.STATS8):
            c.eq(w + " cap " + n, raw[0x104 + k], j["caps"][n])
            c.eq(w + " base " + n, s8(raw[0xFC + k]), 0 if n == "lck" else j["bases"][n])
            c.eq(w + " growth " + n, raw[0x10C + k], j["growths"][n])
            c.eq(w + " promo " + n, s8(raw[0x114 + k]), j["promo_gains"][n])
        c.eq(w + " skills", sorted(skill_refs(refs, 0x24, 0xB4)), sorted(allsk))
        c.eq(w + " extra skill", ref_id(refs, 0xB4), j["extra_skill"])


ITEM_TYPES = fd.WEAPON_TYPE_INDEX


def check_items(c, db, tab):
    for it in fd.parse_items(db):
        i = it["index"]
        if i not in tab:
            c.eq("I%d" % i, "missing", "present")
            continue
        raw, refs = tab[i]
        w = "I%d %s" % (i, it["iid"])
        for off, k in ((0, "iid"), (4, "name_msg"), (8, "help_msg"), (0x40, "effect1"), (0x44, "effect2"),
                       (0x48, "effect3")):
            c.eq(w + " " + k, ref_id(refs, off), it[k])
        c.eq(w + " price", struct.unpack_from("<H", raw, 0x10)[0], it["price_per_use"])
        c.eq(w + " type", s8(raw[0x12]), ITEM_TYPES.get(it["type"], -1))
        c.eq(w + " type2", s8(raw[0x13]), ITEM_TYPES.get(it["type2"], -1))
        c.eq(w + " unk15", raw[0x15], it["unk_b12"])
        c.eq(w + " icon", struct.unpack_from("<H", raw, 0x16)[0], it["icon"])
        c.eq(w + " rank wexp", struct.unpack_from("<H", raw, 0x18)[0], RANK.get(it["rank"], 0) if it["rank"] else 0)
        for off, k in ((0x1A, "wexp"), (0x1B, "uses"), (0x1C, "might"), (0x1D, "hit"), (0x1E, "weight"),
                       (0x1F, "crit"), (0x20, "range_min"), (0x21, "range_max"), (0x2C, "unk_x0")):
            c.eq(w + " " + k, raw[off], it[k])
        bonus = it["stat_bonus"] or {}
        c.eq(w + " stat bonus", [s8(x) for x in raw[0x22:0x2C]], [bonus.get(n, 0) for n in fd.STATS10])
        gb = it["growth_bonus"] or {}
        c.eq(w + " growth bonus", [s8(x) for x in raw[0x2D:0x35]], [gb.get(n, 0) for n in fd.STATS8])


def check_skills(c, db, tab):
    for s in fd.parse_skills(db):
        i = s["index"]
        if i not in tab:
            c.eq("S%d" % i, "missing", "present")
            continue
        raw, refs = tab[i]
        w = "S%d %s" % (i, s["sid"])
        for off, k in ((0, "sid"), (4, "name_msg"), (8, "help_msg"), (0xC, "help2_msg"), (0x10, "effect1"),
                       (0x14, "effect2"), (0x18, "item")):
            c.eq(w + " " + k, ref_id(refs, off), s[k])
        fileraw = db.data[s["offset"]:s["offset"] + 0x2C]
        c.eq(w + " bytes 1c..24", raw[0x1C:0x24].hex(), fileraw[0x1C:0x24].hex())
        for off in (0x24, 0x28):   # list pointers: null on both sides or both set
            c.eq(w + " list %x set" % off, raw[off:off + 4] != b"\0\0\0\0", fileraw[off:off + 4] != b"\0\0\0\0")


def main(argv):
    if len(argv) != 3:
        print(__doc__)
        return 2
    db = fd.load(argv[1])
    tab = load_dump(argv[2])
    c = Cmp()
    counts = {k: len(v) for k, v in tab.items()}
    check_persons(c, db, tab["P"])
    check_jobs(c, db, tab["C"])
    check_items(c, db, tab["I"])
    check_skills(c, db, tab["S"])
    for l in c.lines:
        print(l)
    print("records %s; fields equal %d, different %d" % (counts, c.ok, c.bad))
    return 1 if c.bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
