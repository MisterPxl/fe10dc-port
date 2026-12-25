#!/usr/bin/env python3
"""Compare the A2 dumps of game.log (tools/port/script_checks/a2/res/main.luau) with fe10data.py.

usage: compare.py GAME_LOG [FE10Data.cms]

fe10data.py reads the disc file, not the live tables, so the check is a diff against the disc:
- every "A2 BEFORE <table> <index> name=value ..." record (dumped before any write) must equal the
  value fe10data.py gives for every field, after the loader's own transforms (taken from
  tools/port/m1_compare.py: rank letters -> weapon EXP, SFXC and attribute names -> bits, the
  18-slot skill list);
- every "A2 AFTER ..." record must differ from the disc in exactly the fields of the
  "A2 EXPECT <table> <index> field=value" lines, with those values, and nowhere else.
Prints each difference; exit status 1 on any mismatch.
"""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools", "formats"))
sys.path.insert(0, os.path.join(ROOT, "tools", "port"))
import fe10data  # noqa: E402
import rfee01  # noqa: E402

DOL = os.path.join(ROOT, "orig", "RFEE01", "sys", "main.dol")


def dol_cstr():
    d = open(DOL, "rb").read()
    offs = struct.unpack(">18I", d[0:72])
    addrs = struct.unpack(">18I", d[72:144])
    sizes = struct.unpack(">18I", d[144:216])
    rev0 = rfee01.revision(DOL) == 0

    def cstr(a):
        if rev0:
            a = rfee01.physical(a)  # the source's names are Rev 1 addresses
        for i in range(18):
            if sizes[i] and addrs[i] <= a < addrs[i] + sizes[i]:
                o = offs[i] + a - addrs[i]
                return d[o:d.index(b"\0", o)].decode("shift_jis")
        raise KeyError(hex(a))
    return cstr


def symaddr(name):
    for line in open(os.path.join(ROOT, "config", "RFEE01", "symbols.txt")):
        if line.startswith(name + " "):
            return int(re.search(r":0x([0-9A-Fa-f]+);", line).group(1), 16)
    raise KeyError(name)


def fn_body(path, name):
    s = open(os.path.join(ROOT, path)).read()
    i = s.index("{", s.index(name + "("))
    d, j = 1, i + 1
    while d:
        d += {"{": 1, "}": -1}.get(s[j], 0)
        j += 1
    return s[i:j]


def string_table(path, fn):
    """(string -> value) of a strcmp chain in the game's source, as tools/port/m1_compare.py."""
    cstr = dol_cstr()
    base = symaddr("lbl_803680E8")
    body = fn_body(path, fn)
    table = {}
    for m in re.finditer(r"t \+ (0x[0-9a-fA-F]+|\d+)\) == 0\)\s*(?:\{[^}]*?\|= (0x[0-9A-Fa-f]+)ULL;\s*return;\s*\}|"
                         r"return (0x[0-9a-fA-F]+|\d+);|return;)", body):
        val = m.group(2) or m.group(3)
        table.setdefault(cstr(base + int(m.group(1), 0)), int(val, 0) if val else 0)
    last = re.search(r"return fn_80291188\(s, t \+ (0x[0-9a-f]+)\) \? (0x[0-9a-fA-F]+|\d+) : (0x[0-9a-fA-F]+|\d+);", body)
    default = 0
    if last:
        table.setdefault(cstr(base + int(last.group(1), 16)), int(last.group(3), 0))
        default = int(last.group(2), 0)
    return table, default


SFXC, SFXC_DEF = string_table("src/game/rP_80105B04/fn_8010F73C.cpp", "int fn_801109FC")
ATTR, _ = string_table("src/game/rP_80105B04/fn_8010F988.cpp", "void fn_8010FFFC")
CATEGORY, CATEGORY_DEF = string_table("src/game/rP_80105B04/fn_8010F988.cpp", "int fn_8010F988")
RANK = {"*": 0x14B, "S": 0xFB, "A": 0xB5, "B": 0x79, "C": 0x47, "D": 0x1F, "E": 1, "-": 0}


def sfxc_bits(lst):
    v = 0
    for s in lst:
        v |= 0x8000 if s is None else SFXC.get(s, SFXC_DEF)
    return v & 0xFFFF


def rank_rt(s):  # fn_801115A8
    out = [0] * 12
    for i in range(12):
        if s and i < len(s) and s[i] in RANK:
            out[i] = RANK[s[i]]
    return out


def slots_rt(ids):  # fn_8011AEA0 / SlotAdd
    out = []
    for i in ids:
        if i is not None and i not in out and len(out) < 18:
            out.append(i)
    return out


def fe38(t):  # fn_8010FE38
    return {0: 1, 1: 1, 2: 1, 3: 1, 4: 1, 13: 1, 5: 5, 6: 3, 7: 3, 8: 3, 9: 3, 10: 3,
            11: 0x10, 15: 0x40, 16: 0xA0, 14: 0x20}.get(t, 0)


def enc(s):
    b = s.encode("shift_jis")
    return "x:" + b.hex() if re.search(rb"[^\x21-\x7e]", b) else s


def live_view(table, r):
    """The fields of fe10.data's record for a fe10data.py record: numbers and strings as text."""
    v = {"record_index": r["index"]}
    S8, S10 = fe10data.STATS8, fe10data.STATS10

    def strs(names):
        for k in names:
            if r.get(k) is not None:
                v[k] = enc(r[k])

    def skills(ids):
        for n, s in enumerate(slots_rt(ids)):
            v["skill_%d" % (n + 1)] = s
    if table == "person":
        a = r["affinity"]
        v["affinity_rt"] = -1 if a is None else fe10data.AFFINITY_INDEX.get(a, 0)
        for i, x in enumerate(rank_rt(r["weapon_ranks_str"])):
            v["weapon_ranks_rt_%d" % (i + 1)] = x
        for k in ("level", "biorhythm", "unk_b1", "unk_b2", "unk_b3", "authority", "con", "unk_b18"):
            v[k] = r[k]
        for k, x in r["laguz_gauge"].items():
            v["laguz_" + k] = x
        for s in S8:
            v["base_" + s] = r["bases"][s]
            v["growth_" + s] = r["growths"][s]
        strs(("pid", "name_msg", "help_msg", "face", "job"))
        for i, x in enumerate(r["anims"]):
            if x is not None:
                v["anim_%d" % (i + 1)] = x
        skills((["SID_FEMALE"] if r["female"] else []) + r["skills"] + [r["extra_skill"]])
    elif table == "job":
        for i, x in enumerate(rank_rt(r["base_ranks_str"])):
            v["base_ranks_rt_%d" % (i + 1)] = x
        for i, x in enumerate(rank_rt(r["max_ranks_str"])):
            v["max_ranks_rt_%d" % (i + 1)] = x
        for k in ("con", "unk_b1", "unk_b2", "unk_b3", "unk_b4", "unk_b7", "unk_b8", "move", "skill_capacity",
                  "unk_b11", "unk_b12"):
            v[k] = r[k]
        v["class_types_rt"] = sfxc_bits(r["class_types"])
        v["max_level_rt"] = 40 if "SID_ANIMALIZE" in r["skills"] else 20
        for s in S8:
            v["cap_" + s] = r["caps"][s]
            v["base_" + s] = 0 if s == "lck" else r["bases"][s]  # the loader forces the Luck base to 0
            v["growth_" + s] = r["growths"][s]
            v["promo_gain_" + s] = r["promo_gains"][s]
        strs(("jid", "name_msg", "name_jp", "help_msg", "prev_job", "next_job", "alt_job", "natural_weapon", "anim",
              "base_ranks_str", "extra_skill"))
        skills(r["skills"])
    else:
        wti = fe10data.WEAPON_TYPE_INDEX
        v["type_rt"] = wti.get(r["type"], 0)
        v["type2_rt"] = wti.get(r["type2"], 0)
        v["rank_rt"] = 0 if r["rank"] is None else {"*": 0x14B, "SS": 0x14B, "S": 0xFB, "A": 0xB5, "B": 0x79,
                                                    "C": 0x47, "D": 0x1F, "E": 1}.get(r["rank"], 0)
        for k in ("icon", "price_per_use", "might", "hit", "crit", "weight", "uses", "wexp", "range_min", "range_max",
                  "unk_b12", "unk_x0"):
            v[k] = r[k]
        bits = fe38(v["type_rt"])
        for a in r["attributes"]:
            bits |= ATTR.get(a, 0)
        v["flags_hi"], v["flags_lo"] = bits >> 32, bits & 0xFFFFFFFF
        v["effective_vs_rt"] = sfxc_bits(r["effective_vs"])
        for s in S10:
            v["stat_bonus_" + s] = r["stat_bonus"][s] if r["stat_bonus"] else 0
        for s in S8:
            v["growth_bonus_" + s] = r["growth_bonus"][s] if r["growth_bonus"] else 0
        v["category_rt"] = CATEGORY.get(r["iid"], CATEGORY_DEF)
        strs(("iid", "name_msg", "help_msg", "effect1", "effect2", "effect3"))
    return {k: (str(x) if not isinstance(x, str) else x) for k, x in v.items()}


def parse_fields(rest):
    out = {}
    for part in rest.split():
        k, _, x = part.partition("=")
        if re.fullmatch(r"-?\d+(\.0+)?", x):
            x = str(int(float(x)))
        out[k] = x
    return out


def main():
    log = sys.argv[1]
    cms = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, "orig", "RFEE01", "files", "FE10Data.cms")
    db = fe10data.parse_all(fe10data.load(cms))
    disc = {"person": db["persons"], "job": db["jobs"], "item": db["items"]}
    dumps = {"BEFORE": {}, "AFTER": {}}
    expect = {}
    for line in open(log, encoding="latin-1"):
        m = re.search(r"A2 (BEFORE|AFTER) (person|job|item) (\d+) (.*)$", line)
        if m and (m.group(2), int(m.group(3))) not in dumps[m.group(1)]:
            dumps[m.group(1)][(m.group(2), int(m.group(3)))] = parse_fields(m.group(4))
        m = re.search(r"A2 EXPECT (person|job|item) (\d+) ([a-z0-9_]+)=(\S+)", line)
        if m:
            x = m.group(4)
            expect[(m.group(1), int(m.group(2)), m.group(3))] = str(int(float(x))) if re.fullmatch(r"-?\d+(\.\d+)?", x) else x
    bad = 0
    if not dumps["BEFORE"]:
        print("no A2 BEFORE dump")
        return 1
    for when in ("BEFORE", "AFTER"):
        diffs = set()
        for (t, i), got in sorted(dumps[when].items()):
            want = live_view(t, disc[t][i - 1])
            for k in sorted(set(want) | set(got)):
                if want.get(k) != got.get(k):
                    diffs.add((t, i, k, got.get(k, "<absent>")))
        wanted = set() if when == "BEFORE" else {(t, i, k, x) for (t, i, k), x in expect.items()}
        for d in sorted(diffs - wanted):
            t, i, k, x = d
            print("%s: %s %d %s = %s, disc %s%s" % (when, t, i, k, x, live_view(t, disc[t][i - 1]).get(k, "<absent>"),
                                                     "" if when == "BEFORE" else " (not an EXPECT field)"))
            bad += 1
        for d in sorted(wanted - diffs):
            print("%s: EXPECT %s %d %s=%s not seen as a difference" % ((when,) + d))
            bad += 1
        print("%s %s: %d records, %d fields differ from the disc%s" % (
            "PASS" if not (diffs ^ wanted) else "FAIL", when, len(dumps[when]), len(diffs),
            "" if when == "BEFORE" else ", %d expected" % len(wanted)))
    if not dumps["AFTER"]:
        print("FAIL no A2 AFTER dump")
        bad += 1
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
