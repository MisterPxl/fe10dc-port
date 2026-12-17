#!/usr/bin/env python3
"""Compare the A1 dump of game.log (tools/port/script_checks/a1/res/main.luau) with fe10data.py.

usage: compare.py GAME_LOG [FE10Data.cms]
Reads every "A1 <table> <index> name=value ..." line (the first dump only) and checks every
numeric and string field of every record against tools/formats/fe10data.py. Prints counts per
table and every mismatch; exit status 1 on any mismatch or missing record.
"""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", "formats"))
import fe10data  # noqa: E402

ROOT = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
WEAPON = fe10data.WEAPON_TYPE_INDEX


def enc(s):
    """Text as the mod prints it: ASCII as is (no spaces), else x:<hex> of the Shift-JIS bytes."""
    b = s.encode("shift_jis")
    if re.search(rb"[^\x21-\x7e]", b):
        return "x:" + b.hex()
    return s


def f32(x):
    return struct.unpack(">f", struct.pack(">f", x))[0]


def expected(db):
    E = {}
    sk = []
    for r in db["skills"]:
        n = {"id": r["id"], "unk_1d": r["unk_1d"], "capacity": r["capacity"], "icon": r["icon"],
             "list_a_count": len(r["list_a"]), "list_b_count": len(r["list_b"]),
             "unk_22": r["unk_22"], "unk_23": r["unk_23"]}
        s = {k: r[k] for k in ("sid", "name_msg", "help_msg", "help2_msg", "effect1", "effect2", "item")}
        for tag, lst, size in (("a", r["list_a"], 7), ("b", r["list_b"], 8)):
            for j in range(size):
                n["list_%s_flag_%d" % (tag, j + 1)] = lst[j]["flag"] if j < len(lst) else 0
                s["list_%s_%d" % (tag, j + 1)] = lst[j]["id"] if j < len(lst) else None
        sk.append((n, s))
    E["skill"] = sk
    tr = []
    for r in db["terrain"]:
        u = bytes.fromhex(r["unk_0d"])
        n = {"id": r["id"], "unk_0d": u[0], "unk_0e": u[1], "unk_0f": u[2], "heal": r["heal"], "flags": r["flags"]}
        for tag, key in (("a", "bonus_a"), ("b", "bonus_b")):
            for st in ("avoid", "def", "res"):
                n["bonus_%s_%s" % (tag, st)] = r[key][st]
        for j, c in enumerate(r["move_cost"]):
            n["move_cost_%d" % (j + 1)] = 255 if c is None else c
        tr.append((n, {"name_jp": r["name_jp"], "name_msg": r["name_msg"], "effect": r["effect"],
                       "sound1": r["sound1"], "sound2": r["sound2"]}))
    E["terrain"] = tr
    re_, rp = [], []
    first = 1
    for oi, r in enumerate(db["supports"]):
        k = len(r["partners"])
        re_.append(({"partner_count": k, "first_partner": first if k else 0}, {"pid": r["pid"]}))
        for j, p in enumerate(r["partners"]):
            rp.append(({"owner": oi + 1, "slot": j + 1, "unk_4": p["unk_4"], "unk_5": p["unk_5"],
                        "unk_6": p["unk_6"], "person": None}, {"pid": p["pid"], "owner_pid": r["pid"]}))
        first += k
    E["reliance"], E["reliance_partner"] = re_, rp
    E["reliance_param"] = [({"raw_%d" % (i + 1): v for i, v in enumerate(db["support_param"]["raw"])}, {})]
    E["kizna"] = [({"unk_8": r["unk_8"], "value": r["value"], "unk_a": r["unk_a"], "person_a": None, "person_b": None},
                   {"pid_a": r["pid_a"], "pid_b": r["pid_b"]}) for r in db["bonds"]]
    E["triangle"] = [({"attacker": WEAPON[r["attacker"]], "defender": WEAPON[r["defender"]],
                       "damage": r["damage"], "hit": r["hit"]}, {}) for r in db["triangle"]]
    E["bio"] = [({"amp": f32(r[0]), "scale": f32(r[1]), "freq": f32(r[2]), "base": f32(r[3])}, {})
                for r in db["biorhythm"]["bio"]]
    E["bio_param"] = []
    for r in db["biorhythm"]["params"]:
        n = {"mult": f32(r["mult"])}
        for j, v in enumerate(r["bytes"]):
            n["bonus_%d" % (j + 1)] = v
        E["bio_param"].append((n, {}))
    return E


def main():
    log = sys.argv[1]
    cms = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, "orig", "RFEE01", "files", "FE10Data.cms")
    db = fe10data.parse_all(fe10data.load(cms))
    E = expected(db)
    got = {t: {} for t in E}
    seen_first = {}
    for line in open(log, encoding="utf-8", errors="replace"):
        m = re.search(r"info: A1 (\w+) (\d+) (.*)$", line)
        if not m or m.group(1) not in E:
            continue
        t, i = m.group(1), int(m.group(2))
        if (t, i) in got[t]:
            continue  # the second dump is not compared here
        fields = {}
        if m.group(3) != "MISSING":
            for kv in m.group(3).split(" "):
                k, _, v = kv.partition("=")
                fields[k] = v
        got[t][i] = fields
    bad = 0
    unresolved = []
    for t in E:
        nrec = nnum = nstr = mism = 0
        for i, (nums, strs) in enumerate(E[t], 1):
            g = got[t].get(i)
            if g is None:
                print("MISSING %s %d" % (t, i)); mism += 1; continue
            nrec += 1
            for k, v in nums.items():
                if v is None:
                    continue  # person numbers: checked through the strings
                nnum += 1
                if k not in g or float(g[k]) != float(v):
                    mism += 1
                    if mism <= 20: print("MISMATCH %s %d %s: game %s, fe10data %s" % (t, i, k, g.get(k), v))
            for k, v in strs.items():
                nstr += 1
                want = None if v is None else enc(v)
                if want is not None and k not in g and t in ("kizna", "reliance_partner"):
                    # an ID that is not a person: the game's load nulls it (fn_80112C84, fn_801198C8)
                    unresolved.append("%s %d %s %s" % (t, i, k, want))
                    continue
                if g.get(k) != want:
                    mism += 1
                    if mism <= 20: print("MISMATCH %s %d %s: game %s, fe10data %s" % (t, i, k, g.get(k), want))
            extra = set(g) - set(nums) - set(strs)
            if extra:
                mism += 1; print("EXTRA FIELDS %s %d %s" % (t, i, sorted(extra)))
        more = len(got[t]) - nrec
        if more:
            mism += more; print("%s: %d records not in fe10data" % (t, more))
        print("%-17s records %5d/%5d  numeric fields %6d  string fields %6d  mismatches %d" %
              (t, nrec, len(E[t]), nnum, nstr, mism))
        bad += mism
    for u in unresolved:
        print("UNRESOLVED (the game nulled this ID at load, no person of that name):", u)
    print("TOTAL mismatches %d, unresolved IDs %d" % (bad, len(unresolved)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
