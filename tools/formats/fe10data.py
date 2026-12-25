#!/usr/bin/env python3
"""Decoder for Fire Emblem: Radiant Dawn (RFEE01) game databases.

Handles
  * FE10Data.cms      main database (persons, classes, items, skills, ...)
  * FE10Growth.cms    per-character per-level stat tables (FE10PersonGrowth)
  * Shop/shopitem_*.bin   shop inventories (n/h/m = difficulty)

All three are (optionally LZ10-compressed) IS relocatable containers, see
isbin.py.  Field layouts are documented in docs/formats/fe10data.md.

Library use (Python 3.9, stdlib only):

    import fe10data
    db = fe10data.load("FE10Data.cms")          # ISBin
    persons = fe10data.parse_persons(db)          # list of dicts
    everything = fe10data.parse_all(db)           # {table_name: data}

CLI:
    python3 fe10data.py FE10Data.cms                       # summary
    python3 fe10data.py FE10Data.cms --table persons       # text dump
    python3 fe10data.py FE10Data.cms --json out.json       # all tables
    python3 fe10data.py FE10Growth.cms --json growth.json
    python3 fe10data.py Shop/shopitem_n.bin --table shops

Writing: `fe10data.py patch FILE EDITS.json -o OUT` edits numeric fields and
string/ID references in place (see "Writing" in docs/formats/fe10data.md and
the Patcher class below); shop lists are replaced with the "shop" section.

Unknown fields are kept as unk_XX (XX = hex offset inside the record or
inside the named byte block).  Signed bytes are decoded as signed where the
game treats them as such (personal stat modifiers, con modifiers, ...).
"""
import argparse
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from isbin import ISBin  # noqa: E402
from lz10 import load as _lz_load  # noqa: E402

# --------------------------------------------------------------------------
# constants recovered from main.dol string tables

STATS8 = ("hp", "str", "mag", "skl", "spd", "lck", "def", "res")
STATS10 = STATS8 + ("mov", "con")

# 12-char weapon rank strings, one char per weapon type (fn_801115A8)
RANK_TYPES = ("sword", "lance", "axe", "bow", "knife", "strike",
              "fire", "thunder", "wind", "light", "dark", "staff")
# rank letter -> weapon experience threshold (fn_801115A8 / fn_801112A8)
RANK_WEXP = {"-": 0, "E": 1, "D": 31, "C": 71, "B": 121, "A": 181,
             "S": 251, "SS": 331, "*": 331, "N": 0}

# item weapon-type strings -> runtime index (fn_8010F73C)
WEAPON_TYPE_INDEX = {"sword": 0, "lance": 1, "axe": 2, "bow": 3, "knife": 4,
                     "blow": 5, "fang": 5, "flame": 6, "thunder": 7,
                     "wind": 8, "light": 9, "dark": 10, "rod": 11,
                     "ballista": 13, "item": 14, "acc": 15, "card": 16,
                     "elemental": 17, "neutral": 18}

# affinity strings -> runtime index (fn_801194FC)
AFFINITY_INDEX = {"invalid": -1, "fire": 1, "thunder": 2, "wind": 3,
                  "water": 4, "dark": 5, "light": 6, "heaven": 7,
                  "telius": 8}  # telius == "Earth" in the US release


# --------------------------------------------------------------------------
# helpers

def load(path):
    """Read a (possibly LZ10-compressed) IS container and return an ISBin."""
    return ISBin(_lz_load(path))


def _s8(v):
    return v - 256 if v >= 128 else v


def _ptrstr(b, off):
    """String at the pointer field off (None if null)."""
    if off in b.pointer_set:
        return b.cstr(b.u32(off))
    if b.u32(off) != 0:
        raise ValueError("field 0x%x is not a relocated pointer" % off)
    return None


def _ptrlist(b, off, n):
    return [_ptrstr(b, off + 4 * i) for i in range(n)]


def _stats(raw, names=STATS8, signed=False):
    return {k: (_s8(v) if signed else v) for k, v in zip(names, raw)}


def _ranks(s):
    """Decode a 12-char weapon-rank string into {type: letter}."""
    if not s:
        return {}
    return {t: c for t, c in zip(RANK_TYPES, s) if c != "-"}


def _unk(raw, idxs):
    return {"unk_%02x" % i: raw[i] for i in idxs}


# --------------------------------------------------------------------------
# FE10Data.cms tables

def parse_persons(b):
    """PersonData: u32 count + variable-length records (fn_80109DF8)."""
    base = b.labels["PersonData"]
    n = b.u32(base)
    p = base + 4
    out = []
    for i in range(n):
        hdr = b.data[p:p + 4]
        nskill = hdr[0]
        f = _ptrlist(b, p + 4, 7)
        q = p + 0x20
        skills = _ptrlist(b, q, nskill)
        q += 4 * nskill
        extra_skill = _ptrstr(b, q)
        q += 4
        anims = _ptrlist(b, q, 4)
        q += 16
        blk = b.data[q:q + 27]
        rec = {
            "index": i + 1,              # runtime ids are 1-based
            "offset": p,
            "pid": f[0],
            "name_msg": f[1],            # MPID_*
            "help_msg": f[2],            # MNPID_*
            "face": f[3],                # FID_*
            "job": f[4],                 # JID_* default class
            "affinity": f[5],
            "weapon_ranks_str": f[6],
            "weapon_ranks": _ranks(f[6]),
            "level": hdr[2],
            "unk_hdr1": hdr[1],
            "female": hdr[3],             # !=0 -> loader adds SID_FEMALE
            "skills": skills,
            "extra_skill": extra_skill,
            "anims": anims,              # AID_* x4
            "biorhythm": blk[0],
            "unk_b1": blk[1],            # 0xff for generics (bio-related?)
            "unk_b2": blk[2],            # 0xff for generics (bio-related?)
            "unk_b3": blk[3],            # bitmask 0/3/7/15/31
            "authority": blk[4],
            "laguz_gauge": {             # signed per-turn/per-battle deltas
                "turn_gain": _s8(blk[5]), "battle_gain": _s8(blk[6]),
                "turn_loss": _s8(blk[7]), "battle_loss": _s8(blk[8])},
            "bases": _stats(blk[9:17], signed=True),  # added to class bases
            "con": _s8(blk[17]),          # added to class con
            "unk_b18": _s8(blk[18]),
            "growths": _stats(blk[19:27]),
        }
        out.append(rec)
        p = (q + 0x1e) & ~3
    return out


def parse_jobs(b):
    """JobData: u32 count + variable-length records (fn_8010A2FC)."""
    base = b.labels["JobData"]
    n = b.u32(base)
    p = base + 4
    out = []
    for i in range(n):
        f = _ptrlist(b, p, 11)
        q = p + 0x2c
        blk = b.data[q:q + 13]
        nskill, nsfxc = blk[5], blk[6]
        q += 16
        skills = _ptrlist(b, q, nskill)
        q += 4 * nskill
        extra = _ptrstr(b, q)
        q += 4
        sfxc = _ptrlist(b, q, nsfxc)
        q += 4 * nsfxc
        st = b.data[q:q + 32]
        rec = {
            "index": i + 1,
            "offset": p,
            "jid": f[0],
            "name_msg": f[1],            # MJID_*
            "name_jp": f[2],             # half-width katakana internal name
            "help_msg": f[3],            # MH_J_*
            "prev_job": f[4],            # class this one promotes from
            "next_job": f[5],            # promotion
            "alt_job": f[6],             # transformed/untransformed counterpart
            "natural_weapon": f[7],     # IID_* laguz claw/fang/breath
            "anim": f[8],                # AID_*
            "base_ranks_str": f[9],
            "base_ranks": _ranks(f[9]),
            "max_ranks_str": f[10],
            "max_ranks": _ranks(f[10]),
            "con": blk[0],
            "unk_b1": blk[1], "unk_b2": _s8(blk[2]),
            "unk_b3": blk[3], "unk_b4": _s8(blk[4]),
            "unk_b7": blk[7],
            "unk_b8": blk[8],
            "move": blk[9],
            "skill_capacity": blk[10],
            "unk_b11": blk[11],
            "unk_b12": blk[12],
            "skills": skills,
            "extra_skill": extra,
            "class_types": sfxc,          # SFXC_* (effectiveness classes)
            "caps": _stats(st[0:8]),
            "bases": _stats(st[8:16], signed=True),
            "growths": _stats(st[16:24]),
            "promo_gains": _stats(st[24:32], signed=True),
        }
        out.append(rec)
        p = (q + 0x23) & ~3
    return out


def parse_items(b):
    """ItemData: u32 count + variable-length records (fn_8010A958)."""
    base = b.labels["ItemData"]
    n = b.u32(base)
    p = base + 4
    out = []
    for i in range(n):
        f = _ptrlist(b, p, 9)
        q = p + 0x24
        blk = b.data[q:q + 13]
        q += 16
        x = b.data[q:q + 4]
        q += 4
        attrs = _ptrlist(b, q, x[1])
        q += 4 * x[1]
        eff = _ptrlist(b, q, x[2])
        q += 4 * x[2]
        bonus = growth = None
        if x[3] & 1:
            bonus = _stats(b.data[q:q + 10], STATS10, signed=True)
            q += 10
        if x[3] & 2:
            growth = _stats(b.data[q:q + 8], signed=True)
            q += 8
        rec = {
            "index": i + 1,
            "offset": p,
            "iid": f[0],
            "name_msg": f[1],            # MIID_*
            "help_msg": f[2],            # MH_I_*
            "type": f[3],
            "type2": f[4],
            "rank": f[5],
            "effect1": f[6],             # EID_*
            "effect2": f[7],
            "effect3": f[8],
            "icon": struct.unpack_from(">H", blk, 0)[0],
            "price_per_use": struct.unpack_from(">H", blk, 2)[0],
            "might": blk[4],
            "hit": blk[5],
            "crit": blk[6],
            "weight": blk[7],
            "uses": blk[8],
            "wexp": blk[9],
            "range_min": blk[10],
            "range_max": blk[11],
            "unk_b12": blk[12],
            "unk_x0": x[0],
            "attributes": attrs,
            "effective_vs": eff,          # SFXC_*
            "stat_bonus": bonus,
            "growth_bonus": growth,
        }
        out.append(rec)
        p = (q + 3) & ~3
    return out


def _skill_list(b, off, n):
    if n == 0 or off not in b.pointer_set:
        return []
    t = b.u32(off)
    return [{"flag": b.u8(t + 8 * k), "id": _ptrstr(b, t + 8 * k + 4)}
            for k in range(n)]


def parse_skills(b):
    """SkillData: u32 count + 0x2c-byte records (fn_8010B22C)."""
    base = b.labels["SkillData"]
    n = b.u32(base)
    out = []
    for i in range(n):
        o = base + 4 + i * 0x2c
        f = _ptrlist(b, o, 7)
        d = b.data[o + 0x1c:o + 0x24]
        out.append({
            "index": i,
            "offset": o,
            "sid": f[0],
            "name_msg": f[1],            # MSID_*
            "help_msg": f[2],            # MH_SKILL_*
            "help2_msg": f[3],           # MH2_SKILL_*
            "effect1": f[4],             # EID_*
            "effect2": f[5],
            "item": f[6],                # IID_* (skill scroll / icon item)
            "id": d[0],
            "unk_1d": d[1],
            "capacity": d[2],
            "icon": d[3],
            "unk_22": d[6], "unk_23": d[7],
            "list_a": _skill_list(b, o + 0x24, d[4]),
            "list_b": _skill_list(b, o + 0x28, d[5]),
        })
    return out


def parse_terrain(b):
    """TerrainData: u32 0 + 199 x 0x10 records (fn_8010B240, fn_8011D17C)."""
    base = b.labels["TerrainData"] + 4
    out = []
    for i in range(199):
        o = base + i * 0x10
        t = b.u32(o + 8)
        s = b.data[t:t + 0x2c]
        out.append({
            "index": i,
            "name_jp": _ptrstr(b, o),
            "name_msg": _ptrstr(b, o + 4),
            "id": b.u8(o + 12),
            "unk_0d": b.data[o + 13:o + 16].hex(),
            "params_offset": t,
            "bonus_a": {"avoid": s[0], "def": s[1], "res": s[2]},
            "bonus_b": {"avoid": s[3], "def": s[4], "res": s[5]},
            "heal": s[6],
            "flags": s[7],
            "effect": _ptrstr(b, t + 8),
            "sound1": _ptrstr(b, t + 12),
            "sound2": _ptrstr(b, t + 16),
            "move_cost": [None if c == 0xff else c for c in s[20:43]],
        })
    return out


def parse_battle_terrain(b):
    """BattleTerrIndex / BattleTerrName."""
    o = b.labels["BattleTerrIndex"]
    nterr, nmap = b.u16(o), b.u16(o + 2)
    stride = (4 + 2 * nterr + 3) & ~3
    maps = []
    for i in range(nmap):
        r = o + 4 + i * stride
        idx = struct.unpack_from(">%dH" % nterr, b.data, r + 4)
        maps.append({"map": _ptrstr(b, r),
                     "bg_index": [None if v == 0xffff else v for v in idx]})
    o = b.labels["BattleTerrName"]
    names = []
    while o in b.pointer_set:
        names.append(b.cstr(b.u32(o)))
        o += 4
    return {"maps": maps, "names": names}


def parse_divine(b):
    """DivineData: affinity bonuses, u32 count + 0xc records."""
    o = b.labels["DivineData"]
    out = []
    for i in range(b.u32(o)):
        r = o + 4 + i * 0xc
        d = b.data[r + 4:r + 12]
        out.append({"affinity": _ptrstr(b, r), "atk": d[0], "def": d[1],
                    "hit": d[2], "avoid": d[3],
                    "unk": d[4:].hex()})
    return out


def parse_divine_param(b):
    o = b.labels["DivineParam"]
    out = []
    for i in range(b.u32(o)):
        r = o + 4 + i * 0xc
        out.append({"affinity_a": _ptrstr(b, r), "affinity_b": _ptrstr(b, r + 4),
                    "unk_08": b.u8(r + 8), "unk_09": b.u8(r + 9),
                    "unk_0a": b.u16(r + 10)})
    return out


def parse_reliance(b):
    """RelianceData (supports): fn_801198C8."""
    o = b.labels["RelianceData"]
    n = b.u32(o)
    p = o + 4
    out = []
    for i in range(n):
        k = b.u32(p + 4)
        partners = []
        for j in range(k):
            e = p + 8 + 8 * j
            partners.append({"pid": _ptrstr(b, e), "unk_4": _s8(b.u8(e + 4)),
                             "unk_5": b.u8(e + 5), "unk_6": b.u16(e + 6)})
        out.append({"pid": _ptrstr(b, p), "partners": partners})
        p += 8 + 8 * k
    return out


def parse_reliance_param(b):
    o = b.labels["RelianceParam"]
    return {"raw": list(b.data[o:o + 16])}


def parse_groups(b):
    o = b.labels["GroupData"]
    return [{"id": b.u32(o + 4 + i * 0xc),
             "name_jp": _ptrstr(b, o + 8 + i * 0xc),
             "name_msg": _ptrstr(b, o + 12 + i * 0xc)}
            for i in range(b.u32(o))]


def parse_kizna(b):
    """KiznaData (bonds): iterated until a null PID (fn_80110000 area)."""
    o = b.labels["KiznaData"]
    out = []
    p = o + 4
    for i in range(b.u32(o)):
        if b.u32(p) == 0:
            break
        out.append({"pid_a": _ptrstr(b, p), "pid_b": _ptrstr(b, p + 4),
                    "unk_8": b.u8(p + 8), "value": b.u8(p + 9),
                    "unk_a": b.u16(p + 10)})
        p += 0xc
    return out


def parse_sukumi(b):
    """3SukumiData: weapon triangle, u32 count + 0xc records."""
    o = b.labels["3SukumiData"]
    out = []
    for i in range(b.u32(o)):
        r = o + 4 + i * 0xc
        out.append({"attacker": _ptrstr(b, r), "defender": _ptrstr(b, r + 4),
                    "damage": _s8(b.u8(r + 8)), "hit": _s8(b.u8(r + 9)),
                    "unk_0a": b.u16(r + 10)})
    return out


def parse_chapters(b):
    """ChapterData: u32 count + 0xb4-byte records, copied 1:1 into RAM
    (fn_80109B18, fn_8010B094 looks up by the byte at +0x84)."""
    o = b.labels["ChapterData"]
    out = []
    for i in range(b.u32(o)):
        r = o + 4 + i * 0xb4
        diff = []
        for d in range(3):
            q = r + 0x24 + d * 0x20
            diff.append({"win": [x for x in _ptrlist(b, q, 3) if x],
                         "lose": [x for x in _ptrlist(b, q + 12, 5) if x]})
        raw = b.data[r + 0x84:r + 0x90]
        out.append({
            "index": i,
            "cid": _ptrstr(b, r),
            "name_msg": _ptrstr(b, r + 4),          # MCT*
            "map": _ptrstr(b, r + 8),
            "script": _ptrstr(b, r + 0xc),
            "message_file": _ptrstr(b, r + 0x10),
            "conditions": diff,                    # 3 difficulty blocks
            "chapter_no": raw[0],
            "unk_85": raw[1:4].hex(),
            "unk_88": raw[4], "unk_89": raw[5], "unk_8a": raw[6],
            "unk_8b": _s8(raw[7]),
            "unk_8c": raw[8:12].hex(),
            "affinity": _ptrstr(b, r + 0x90),
            "base_room": _ptrstr(b, r + 0x94),     # RID_*
            "battle_bg": _ptrstr(b, r + 0x98),
            "weather": _ptrstr(b, r + 0x9c),
            "room2": _ptrstr(b, r + 0xa0),         # RID_*
            "leader": _ptrstr(b, r + 0xa4),        # PID_*
            "unk_a8": b.data[r + 0xa8:r + 0xb4].hex(),
        })
    return out


def parse_game_data(b):
    o = b.labels["GameData"]
    return {"u16": list(struct.unpack_from(">68H", b.data, o))}


def parse_bio(b):
    o = b.labels["BioData"]
    rows = [list(struct.unpack_from(">4f", b.data, o + 16 * i)) for i in range(10)]
    o = b.labels["BioParam"]
    params = []
    for i in range(5):
        r = o + 12 * i
        params.append({"mult": struct.unpack_from(">f", b.data, r)[0],
                       "bytes": [_s8(v) for v in b.data[r + 4:r + 12]]})
    return {"bio": rows, "params": params}


def parse_nobtl(b):
    """NOBTL_<NAME> lists (no-battle pairs, read via strcpy "NOBTL_"+name)."""
    out = {}
    for name, o in sorted(b.labels.items()):
        if not name.startswith("NOBTL_") or name == "NOBTL_TABLE":
            continue
        owner = _ptrstr(b, o)
        partners = []
        p = o + 4
        while b.u32(p) != 0:
            partners.append(_ptrstr(b, p))
            p += 8
        out[name] = {"owner": owner, "partners": partners}
    return out


TABLES = {
    "persons": parse_persons,
    "jobs": parse_jobs,
    "items": parse_items,
    "skills": parse_skills,
    "terrain": parse_terrain,
    "battle_terrain": parse_battle_terrain,
    "chapters": parse_chapters,
    "affinity": parse_divine,
    "affinity_pairs": parse_divine_param,
    "supports": parse_reliance,
    "support_param": parse_reliance_param,
    "groups": parse_groups,
    "bonds": parse_kizna,
    "triangle": parse_sukumi,
    "game_data": parse_game_data,
    "biorhythm": parse_bio,
    "nobattle": parse_nobtl,
}


def parse_all(b):
    return {k: f(b) for k, f in TABLES.items()}


# --------------------------------------------------------------------------
# FE10Growth.cms

def parse_growth(b):
    """FE10PersonGrowth: u16 count, u16 0 + {ptr PID, u8 lv_first, u8 lv_last,
    u16 pad, ptr rows}; rows = (lv_last-lv_first+1) x 8 stat bytes, indexed
    by absolute level (tier*20+level) - lv_first (fn_8011F9xx)."""
    o = b.labels["FE10PersonGrowth"]
    out = []
    for i in range(b.u16(o)):          # u16 count, u16 unused
        r = o + 4 + i * 0xc
        lo, hi = b.u8(r + 4), b.u8(r + 5)
        t = b.u32(r + 8)
        rows = [_stats(b.data[t + 8 * k:t + 8 * k + 8])
                for k in range(hi - lo + 1)]
        out.append({"pid": _ptrstr(b, r), "abs_level_first": lo,
                    "abs_level_last": hi, "unk_6": b.u16(r + 6),
                    "rows": rows})
    return out


# --------------------------------------------------------------------------
# Shop/shopitem_*.bin

def parse_shop(b):
    labels = sorted(b.label_list)
    ends = {}
    for (off, name), nxt in zip(labels, labels[1:] + [(b.data_size, None)]):
        ends[name] = nxt[0]
    res = {"person": {}, "weapons": {}, "items": {}, "forge": {}, "cards": []}
    for name, o in b.labels.items():
        if name.startswith("SHOP_PERSON_"):
            res["person"][name[12:]] = list(b.data[o:o + 4])
        elif name.startswith(("WSHOP_ITEMS_", "ISHOP_ITEMS_")):
            lst = []
            p = o
            while p < ends[name] and b.u32(p) != 0:
                lst.append({"iid": _ptrstr(b, p), "unk_4": b.u32(p + 4)})
                p += 8
            key = "weapons" if name[0] == "W" else "items"
            res[key][name[12:]] = lst
        elif name.startswith("FSHOP_ITEMS_"):
            lst = []
            for p in range(o, ends[name], 12):
                lst.append({"kind": _ptrstr(b, p), "material": _ptrstr(b, p + 4),
                            "unk_8": _ptrstr(b, p + 8)})
            res["forge"][name[12:]] = lst
        elif name == "FSHOP_CARD_DATA":
            for k in range(b.u32(o)):
                p = o + 4 + 12 * k
                res["cards"].append({"msg": _ptrstr(b, p),
                                     "unk_4": b.data[p + 4:p + 12].hex()})
    return res


# --------------------------------------------------------------------------
# Patcher: in-place field edits of FE10Data.cms / FE10Growth.cms / shop files.
#
# EDITS = {"person": {"PID_IKE": {"growth_str": 60, "job": "JID_HERO"}},
#          "job": {...}, "item": {...}, "skill": {...}, "chapter": {...},
#          "growth": {"PID_IKE": {"12": {"hp": 5}}},          # FE10Growth.cms
#          "shop": {"C0102": {"weapons": ["IID_IRONSWORD"]}}}  # shopitem_*.bin
# Field names are the flat names listed by field_names(). Pointer fields take
# a string (existing strings are reused, new ones are appended to the data) or
# null. Record sizes never change: list-valued fields can only be edited slot
# by slot (skill_0, attribute_1, ...), not grown or shrunk.

class PatchError(ValueError):
    pass


_RANGES = {"u8": (0, 255), "s8": (-128, 127), "u16": (0, 65535)}
_ALIASES = {"persons": "person", "jobs": "job", "items": "item", "skills": "skill",
            "chapters": "chapter", "shops": "shop"}


def _pf(fields, name, off, kind):
    fields[name] = (off, kind)


def _fields_person(b, r):
    n = len(r["skills"])
    f = {}
    for name, off in (("unk_hdr1", 1), ("level", 2), ("female", 3)):
        _pf(f, name, r["offset"] + off, "u8")
    for i, name in enumerate(("pid", "name_msg", "help_msg", "face", "job",
                              "affinity", "weapon_ranks_str")):
        _pf(f, name, r["offset"] + 4 + 4 * i, "ptr")
    p = r["offset"] + 0x20
    for i in range(n):
        _pf(f, "skill_%d" % i, p + 4 * i, "ptr")
    p += 4 * n
    _pf(f, "extra_skill", p, "ptr")
    for i in range(4):
        _pf(f, "anim_%d" % i, p + 4 + 4 * i, "ptr")
    q = p + 20
    for i, name in enumerate(("biorhythm", "unk_b1", "unk_b2", "unk_b3", "authority")):
        _pf(f, name, q + i, "u8")
    for i, name in enumerate(("turn_gain", "battle_gain", "turn_loss", "battle_loss")):
        _pf(f, "laguz_" + name, q + 5 + i, "s8")
    for i, k in enumerate(STATS8):
        _pf(f, "base_" + k, q + 9 + i, "s8")
        _pf(f, "growth_" + k, q + 19 + i, "u8")
    _pf(f, "con", q + 17, "s8")
    _pf(f, "unk_b18", q + 18, "s8")
    return f


def _fields_job(b, r):
    n, m = len(r["skills"]), len(r["class_types"])
    f = {}
    for i, name in enumerate(("jid", "name_msg", "name_jp", "help_msg", "prev_job",
                              "next_job", "alt_job", "natural_weapon", "anim",
                              "base_ranks_str", "max_ranks_str")):
        _pf(f, name, r["offset"] + 4 * i, "ptr")
    q = r["offset"] + 0x2c
    for off, name, kind in ((0, "con", "u8"), (1, "unk_b1", "u8"), (2, "unk_b2", "s8"),
                            (3, "unk_b3", "u8"), (4, "unk_b4", "s8"), (7, "unk_b7", "u8"),
                            (8, "unk_b8", "u8"), (9, "move", "u8"),
                            (10, "skill_capacity", "u8"), (11, "unk_b11", "u8"),
                            (12, "unk_b12", "u8")):
        _pf(f, name, q + off, kind)
    p = q + 16
    for i in range(n):
        _pf(f, "skill_%d" % i, p + 4 * i, "ptr")
    p += 4 * n
    _pf(f, "extra_skill", p, "ptr")
    p += 4
    for i in range(m):
        _pf(f, "class_type_%d" % i, p + 4 * i, "ptr")
    p += 4 * m
    for i, k in enumerate(STATS8):
        _pf(f, "cap_" + k, p + i, "u8")
        _pf(f, "base_" + k, p + 8 + i, "s8")
        _pf(f, "growth_" + k, p + 16 + i, "u8")
        _pf(f, "promo_" + k, p + 24 + i, "s8")
    return f


def _fields_item(b, r):
    f = {}
    for i, name in enumerate(("iid", "name_msg", "help_msg", "type", "type2", "rank",
                              "effect1", "effect2", "effect3")):
        _pf(f, name, r["offset"] + 4 * i, "ptr")
    q = r["offset"] + 0x24
    _pf(f, "icon", q, "u16")
    _pf(f, "price_per_use", q + 2, "u16")
    for i, name in enumerate(("might", "hit", "crit", "weight", "uses", "wexp",
                              "range_min", "range_max", "unk_b12")):
        _pf(f, name, q + 4 + i, "u8")
    _pf(f, "unk_x0", q + 16, "u8")
    p = q + 20
    for i in range(len(r["attributes"])):
        _pf(f, "attribute_%d" % i, p + 4 * i, "ptr")
    p += 4 * len(r["attributes"])
    for i in range(len(r["effective_vs"])):
        _pf(f, "effective_vs_%d" % i, p + 4 * i, "ptr")
    p += 4 * len(r["effective_vs"])
    if r["stat_bonus"] is not None:
        for i, k in enumerate(STATS10):
            _pf(f, "bonus_" + k, p + i, "s8")
        p += 10
    if r["growth_bonus"] is not None:
        for i, k in enumerate(STATS8):
            _pf(f, "growth_bonus_" + k, p + i, "s8")
    return f


def _fields_skill(b, r):
    f = {}
    for i, name in enumerate(("sid", "name_msg", "help_msg", "help2_msg",
                              "effect1", "effect2", "item")):
        _pf(f, name, r["offset"] + 4 * i, "ptr")
    for off, name in ((0x1c, "id"), (0x1d, "unk_1d"), (0x1e, "capacity"),
                      (0x1f, "icon"), (0x22, "unk_22"), (0x23, "unk_23")):
        _pf(f, name, r["offset"] + off, "u8")
    return f


def _fields_chapter(b, r):
    o = b.labels["ChapterData"] + 4 + r["index"] * 0xb4
    f = {}
    for off, name in ((0, "cid"), (4, "name_msg"), (8, "map"), (0xc, "script"),
                      (0x10, "message_file"), (0x90, "affinity"), (0x94, "base_room"),
                      (0x98, "battle_bg"), (0x9c, "weather"), (0xa0, "room2"),
                      (0xa4, "leader")):
        _pf(f, name, o + off, "ptr")
    for off, name, kind in ((0x84, "chapter_no", "u8"), (0x88, "unk_88", "u8"),
                            (0x89, "unk_89", "u8"), (0x8a, "unk_8a", "u8"),
                            (0x8b, "unk_8b", "s8")):
        _pf(f, name, o + off, kind)
    return f


# table -> (parser, id field of the parsed record, field-map builder)
_PATCH_TABLES = {
    "person": (parse_persons, "pid", _fields_person),
    "job": (parse_jobs, "jid", _fields_job),
    "item": (parse_items, "iid", _fields_item),
    "skill": (parse_skills, "sid", _fields_skill),
    "chapter": (parse_chapters, "cid", _fields_chapter),
}


def field_names(table, b, key):
    """Flat editable field names (and kinds) of one record, e.g. field_names("person", db, "PID_IKE")."""
    parse, idf, fm = _PATCH_TABLES[table]
    for r in parse(b):
        if r[idf] == key:
            return {k: v[1] for k, v in fm(b, r).items()}
    raise PatchError("%s: unknown id %r" % (table, key))


def _rank_string(cur, ranks):
    s = list(cur or "-" * 12)
    for t, c in ranks.items():
        if t not in RANK_TYPES:
            raise PatchError("unknown weapon type %r (%s)" % (t, ", ".join(RANK_TYPES)))
        if c not in RANK_WEXP or len(c) != 1:
            raise PatchError("unknown rank letter %r (one of - E D C B A S * N)" % c)
        s[RANK_TYPES.index(t)] = c
    return "".join(s)


def _set_field(nb, where, name, spec, val, rank_cur=None):
    off, kind = spec
    if kind == "ptr":
        if val is not None and not isinstance(val, str):
            raise PatchError("%s: %s must be a string or null, got %r" % (where, name, val))
        if isinstance(val, str):
            try:
                val.encode("shift_jis")
            except UnicodeEncodeError:
                raise PatchError("%s: %s is not encodable in Shift-JIS" % (where, name))
            if val == "":
                raise PatchError("%s: %s: empty string (use null)" % (where, name))
        nb.set_ptr(off, None if val is None else nb.add_string(val))
        return
    lo, hi = _RANGES[kind]
    if isinstance(val, bool) or not isinstance(val, int):
        raise PatchError("%s: %s must be an integer, got %r" % (where, name, val))
    if not lo <= val <= hi:
        raise PatchError("%s: %s=%d out of range %d..%d" % (where, name, val, lo, hi))
    if kind == "u16":
        nb.put_u16(off, val)
    else:
        nb.put_u8(off, val & 0xFF)


_RANK_DICTS = {("person", "weapon_ranks"): "weapon_ranks_str",
               ("job", "base_ranks"): "base_ranks_str",
               ("job", "max_ranks"): "max_ranks_str"}


def _patch_table(nb, b, table, edits):
    parse, idf, fm = _PATCH_TABLES[table]
    recs = {}
    for r in parse(b):
        if r[idf] is not None:
            recs.setdefault(r[idf], r)
    jobs = []
    for key, fields in edits.items():
        if key not in recs:
            raise PatchError("%s: unknown id %r" % (table, key))
        if not isinstance(fields, dict):
            raise PatchError("%s %s: edits must be an object" % (table, key))
        r = recs[key]
        spec = fm(b, r)
        for name, val in fields.items():
            where = "%s %s" % (table, key)
            if (table, name) in _RANK_DICTS:
                if not isinstance(val, dict):
                    raise PatchError("%s: %s must be {type: letter}" % (where, name))
                tgt = _RANK_DICTS[(table, name)]
                cur = r[tgt]
                jobs.append((where, tgt, spec[tgt], _rank_string(cur, val)))
                continue
            if name not in spec:
                raise PatchError("%s: unknown field %r (known: %s)" %
                                 (where, name, ", ".join(sorted(spec))))
            jobs.append((where, name, spec[name], val))
    for where, name, sp, val in jobs:
        _set_field(nb, where, name, sp, val)


def _record_end(table, b, r):
    """Offset after record r: where the game's loader looks for the next one."""
    spec = _PATCH_TABLES[table][2](b, r)
    if table == "person":
        return (spec["biorhythm"][0] + 0x1E) & ~3
    if table == "job":
        return (spec["cap_hp"][0] + 0x23) & ~3
    o = r["offset"]     # item
    attributes, effective, flags = b.data[o + 0x35:o + 0x38]
    o += 0x38 + 4 * (attributes + effective) + (10 if flags & 1 else 0) + (8 if flags & 2 else 0)
    return (o + 3) & ~3


def append(b, table, copies):
    """Add records at the END of the person, job or item table of the ISBin b; return the new
    container bytes. copies: [(new id, id of the record to copy), ...]. The table moves to the end
    of the data, since its records are contiguous; the old bytes stay as dead space. Change the
    new records with patch() afterwards. What the game does with them: docs/formats/fe10data.md."""
    from isbin import ISBuilder
    if table not in ("person", "job", "item"):
        raise PatchError("cannot append to table %r" % table)
    parse, idf, _ = _PATCH_TABLES[table]
    label = {"person": "PersonData", "job": "JobData", "item": "ItemData"}[table]
    recs = parse(b)
    known = {r[idf]: r for r in recs}
    nb = ISBuilder(b)

    def move(start, end):
        to = nb.alloc(b.data[start:end])
        for p in [p for p in nb.pointers if start <= p < end]:
            nb.set_ptr(p - start + to, b.u32(p))
        return to

    start = b.labels[label]
    table_at = move(start, _record_end(table, b, recs[-1]))
    ids = []
    for new, source in copies:
        if source not in known or new in known or new in [i for _, i in ids]:
            raise PatchError("%s: cannot copy %r to %r" % (table, source, new))
        r = known[source]
        ids.append((move(r["offset"], _record_end(table, b, r)), new))
    for at, new in ids:     # after the records: they must stay contiguous
        nb.set_ptr(at + (4 if table == "person" else 0), nb.add_string(new))
    nb.put_u32(table_at, len(recs) + len(copies))
    nb.labels = [(table_at if off == start and name == label.encode() else off, name) for off, name in nb.labels]
    return nb.to_bytes()


def _patch_growth(nb, b, edits):
    o = b.labels["FE10PersonGrowth"]
    recs = {}
    for i in range(b.u16(o)):
        r = o + 4 + i * 0xc
        recs.setdefault(_ptrstr(b, r), r)
    for pid, levels in edits.items():
        if pid not in recs:
            raise PatchError("growth: unknown id %r" % pid)
        r = recs[pid]
        lo, hi, t = b.u8(r + 4), b.u8(r + 5), b.u32(r + 8)
        for lv, stats in levels.items():
            if not str(lv).isdigit() or not lo <= int(lv) <= hi:
                raise PatchError("growth %s: absolute level %r outside %d..%d" % (pid, lv, lo, hi))
            for k, v in stats.items():
                if k not in STATS8:
                    raise PatchError("growth %s: unknown stat %r" % (pid, k))
                _set_field(nb, "growth %s L%s" % (pid, lv), k,
                           (t + 8 * (int(lv) - lo) + STATS8.index(k), "u8"), v)


def _patch_shop(nb, b, edits):
    labels = {n.decode("shift_jis"): o for o, n in nb.labels}
    for cid, d in edits.items():
        if not (isinstance(cid, str) and len(cid) == 5 and cid[0] == "C" and cid[1:].isdigit()):
            raise PatchError("shop: bad chapter id %r (expected C0102 style)" % cid)
        for kind, v in d.items():
            if kind == "person":
                if not (isinstance(v, list) and len(v) == 4 and
                        all(isinstance(x, int) and not isinstance(x, bool) and 0 <= x <= 255 for x in v)):
                    raise PatchError("shop %s: person must be 4 bytes" % cid)
                lab = "SHOP_PERSON_" + cid
                if lab not in labels:
                    raise PatchError("shop %s: no label %s" % (cid, lab))
                nb.put(labels[lab], bytes(v))
                continue
            if kind not in ("weapons", "items"):
                raise PatchError("shop %s: unknown list %r (weapons, items, person)" % (cid, kind))
            if not isinstance(v, list):
                raise PatchError("shop %s: %s must be a list" % (cid, kind))
            lab = ("WSHOP_ITEMS_" if kind == "weapons" else "ISHOP_ITEMS_") + cid
            ents = []
            for e in v:
                if isinstance(e, str):
                    e = {"iid": e}
                iid, unk = e.get("iid"), e.get("unk_4", 0)
                if not isinstance(iid, str) or not iid:
                    raise PatchError("shop %s %s: entry needs an iid string" % (cid, kind))
                if not isinstance(unk, int) or isinstance(unk, bool) or not 0 <= unk <= 0xFFFFFFFF:
                    raise PatchError("shop %s %s: unk_4 out of range" % (cid, kind))
                ents.append((iid, unk))
            # new list at the end of the data: {ptr, u32} entries + one null word
            base = nb.alloc(b"\0" * (8 * len(ents) + 4))
            for i, (iid, unk) in enumerate(ents):
                nb.set_ptr(base + 8 * i, nb.add_string(iid))
                nb.put_u32(base + 8 * i + 4, unk)
            if lab in labels:
                nb.labels = [(base if n == lab.encode() else o, n) for o, n in nb.labels]
            else:       # new label; the table is sorted by name
                nb.labels = sorted(nb.labels + [(base, lab.encode())], key=lambda t: t[1])


def patch(b, edits):
    """Apply EDITS (dict) to the ISBin b and return the new container bytes."""
    from isbin import ISBuilder
    if not isinstance(edits, dict):
        raise PatchError("edits must be an object {table: {id: {field: value}}}")
    nb = ISBuilder(b)
    kind = _kind(b)
    for table, body in edits.items():
        t = _ALIASES.get(table, table)
        if kind == "data" and t in _PATCH_TABLES:
            _patch_table(nb, b, t, body)
        elif kind == "growth" and t == "growth":
            _patch_growth(nb, b, body)
        elif kind == "shop" and t == "shop":
            _patch_shop(nb, b, body)
        else:
            raise PatchError("table %r does not apply to this %s file (valid: %s)" % (
                table, kind, ", ".join(sorted(_PATCH_TABLES)) if kind == "data" else
                "growth" if kind == "growth" else "shop"))
    return nb.to_bytes()


def _patch_main(argv):
    ap = argparse.ArgumentParser(prog="fe10data.py patch",
                                 description="apply field edits to FE10Data/FE10Growth/shop files")
    ap.add_argument("file")
    ap.add_argument("edits")
    ap.add_argument("-o", "--output", required=True)
    ap.add_argument("--compress", choices=("auto", "yes", "no"), default="auto",
                    help="LZ10-compress the output (auto: like the input file)")
    a = ap.parse_args(argv)
    with open(a.file, "rb") as f:
        rawin = f.read()
    b = ISBin(_lz_load(a.file))
    with open(a.edits, encoding="utf-8") as f:
        edits = json.load(f)
    try:
        out = patch(b, edits)
    except PatchError as e:
        raise SystemExit("error: %s" % e)
    comp = a.compress == "yes" or (a.compress == "auto" and rawin[:1] == b"\x10" and
                                   a.file.endswith((".cms", ".cmp")))
    if comp:
        from lz10 import compress
        out = compress(out)
    with open(a.output, "wb") as f:
        f.write(out)
    print("%s: %d bytes%s" % (a.output, len(out), " (LZ10)" if comp else ""))


# --------------------------------------------------------------------------
# CLI

def _kind(b):
    if "PersonData" in b.labels:
        return "data"
    if "FE10PersonGrowth" in b.labels:
        return "growth"
    if any(n.endswith("SHOP_ITEMS_C0000") for n in b.labels):
        return "shop"
    raise SystemExit("unrecognised file (no known labels)")


def _text(name, data):
    if isinstance(data, list):
        for r in data:
            print(json.dumps(r, ensure_ascii=False))
    else:
        print(json.dumps(data, ensure_ascii=False, indent=1))


def main(argv=None):
    if argv is None:
        argv = sys.argv[1:]
    if argv and argv[0] == "patch":
        return _patch_main(argv[1:])
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("file")
    ap.add_argument("--table", help="one of: " + ", ".join(TABLES) +
                    " (FE10Data); growth; shops")
    ap.add_argument("--json", metavar="OUT", help="write JSON to OUT")
    a = ap.parse_args(argv)
    b = load(a.file)
    kind = _kind(b)
    if kind == "data":
        if a.table:
            if a.table not in TABLES:
                ap.error("unknown table %r" % a.table)
            res = {a.table: TABLES[a.table](b)}
        else:
            res = parse_all(b)
    elif kind == "growth":
        res = {"growth": parse_growth(b)}
    else:
        res = {"shops": parse_shop(b)}
    if a.json:
        with open(a.json, "w", encoding="utf-8") as f:
            json.dump(res, f, ensure_ascii=False, indent=1)
        print("wrote %s (%s)" % (a.json, ", ".join(
            "%s:%d" % (k, len(v)) for k, v in res.items())))
    elif a.table:
        for k, v in res.items():
            _text(k, v)
    else:
        for k, v in res.items():
            print("%-15s %d" % (k, len(v)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
