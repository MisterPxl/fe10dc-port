#!/usr/bin/env python3
"""Lot D1 dump check: the battle log and BU fields of a port state dump (statedump.cpp) against
the fe10.battle hook lines of the check mod (res/main.luau).

usage: check_dump.py DUMP GAME_LOG MODE BATTLE_ADDR FE10DATA_CMS

DUMP          FE10DUMP file written by the bot after the battle
GAME_LOG      the session log (mod lines and bot MARK lines)
BATTLE_ADDR   window address of the Battle (lbl_803C8E80) in this build (nm of fe10_host)
FE10DATA_CMS  the disc's FE10Data.cms, read with tools/formats/fe10data.py (weapon triangle)

Battle layout (rB battle.h): three BU of 0x4A0; the log (rA fn_8002600C Seq) at +0xDE0: s16 count,
then 4-byte entries {u8 code, u8, s16 value}. A strike is 0x24, then 0x25 (BU a strikes) or 0x26
(BU b), then 0x29 when it is a follow-up round, and not 0x71 (cannot attack). BU fields: +0x114
HP (s8), +0x3F0 unit pointer (32-bit window address), +0x474 / +0x476 triangle damage / hit (s16).
Runtime fields of the port's dump are little-endian (docs/port/ORACLE.md).
Prints PASS/FAIL lines.
"""
import json, os, re, struct, subprocess, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))


def load_dump(path):
    b = open(path, "rb").read()
    assert b[:8] == b"FE10DUMP", "not a state dump"
    meta_len = struct.unpack_from("<I", b, 12)[0]
    meta = json.loads(b[16:16 + meta_len])
    o, chunks = 16 + meta_len, []
    while o + 8 <= len(b):
        a, n = struct.unpack_from("<II", b, o)
        chunks.append((a, b[o + 8:o + 8 + n]))
        o += 8 + n
    def read(addr, n):
        for a, d in chunks:
            if a <= addr and addr + n <= a + len(d):
                return d[addr - a:addr - a + n]
        return bytes(n)  # zero pages are left out of the dump
    return meta, read


def main():
    dump, gamelog, mode, battle, cms = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4], 16) & 0xFFFFFFFF, sys.argv[5]
    results = []
    def check(name, ok):
        results.append(ok)
        print("%s d1 dump: %s" % ("PASS" if ok else "FAIL", name))
    if not os.path.exists(dump):
        check("state dump written", False)
        return 1
    meta, read = load_dump(dump)
    table = meta["roots"]["unit_table"]

    # the BUs a and b
    bus = []
    for i in range(2):
        base = battle + i * 0x4A0
        ptr = struct.unpack("<I", read(base + 0x3F0, 4))[0]
        unit = (ptr - table) // 0x3F0 + 1 if ptr >= table and (ptr - table) % 0x3F0 == 0 else None
        hp = struct.unpack("<b", read(base + 0x114, 1))[0]
        tdmg, thit = struct.unpack("<hh", read(base + 0x474, 4))
        bus.append({"unit": unit, "hp": hp, "tri": (tdmg, thit)})

    # the strikes of the battle log
    count = struct.unpack("<h", read(battle + 0xDE0, 2))[0]
    codes = [read(battle + 0xDE4 + 4 * k, 1)[0] for k in range(max(0, min(count, 0x1FF)))]
    strikes = [[0, 0], [0, 0]]  # per BU: all strikes, follow-up strikes
    for k, c in enumerate(codes):
        if c == 0x24 and k + 1 < len(codes) and codes[k + 1] in (0x25, 0x26):
            side = codes[k + 1] - 0x25
            j = k + 2
            fu = j < len(codes) and codes[j] == 0x29
            if fu:
                j += 1
            if j < len(codes) and codes[j] == 0x71:
                continue  # cannot attack
            strikes[side][0] += 1
            strikes[side][1] += fu
    print("d1 dump: log %d entries; BU a unit=%s hp=%d triangle=%s strikes=%d (follow-up %d); BU b unit=%s hp=%d "
          "triangle=%s strikes=%d (follow-up %d)" % (count, bus[0]["unit"], bus[0]["hp"], bus[0]["tri"], strikes[0][0],
                                                     strikes[0][1], bus[1]["unit"], bus[1]["hp"], bus[1]["tri"],
                                                     strikes[1][0], strikes[1][1]))

    check("both BUs name a unit of the unit table", bus[0]["unit"] is not None and bus[1]["unit"] is not None)
    if bus[0]["unit"] is None or bus[1]["unit"] is None:
        return 1

    # the mod's lines of the checked battle (between the bot marks)
    text = open(gamelog, encoding="utf-8", errors="replace").read()
    a, d = text.find("MARK d1-attack"), text.find("MARK d1-dump")
    check("bot reached the battle and the dump", a >= 0 and d > a)
    if not (a >= 0 and d > a):
        return 1
    seg = text[a:d]
    want = {}
    for m in re.finditer(r"strikes battle attacker=(\w+) defender=\w+ game=(\d+) -> (\d+)", seg):
        if m.group(1) != "nil":
            want[int(m.group(1))] = want.get(int(m.group(1)), 0) + int(m.group(3))
    follow = {}
    for m in re.finditer(r"follow battle attacker=(\w+) defender=\w+ speed=\S+ game=\w+ -> (\w+)", seg):
        if m.group(1) != "nil":
            follow[int(m.group(1))] = follow.get(int(m.group(1)), False) or m.group(2) == "true"
    alive = bus[0]["hp"] > 0 and bus[1]["hp"] > 0
    for i in range(2):
        u = bus[i]["unit"]
        exp = want.get(u, 0)
        got = strikes[i][0]
        if alive:
            check("unit %s: %d strikes in the log, the on_strikes results add up to %d" % (u, got, exp), got == exp)
        else:
            check("unit %s: %d strikes in the log, at most the on_strikes total %d (a unit died)" % (u, got, exp), got <= exp)
        if follow.get(u) and alive:
            check("unit %s: on_follow_up said yes and the log has follow-up strikes (%d)" % (u, strikes[i][1]), strikes[i][1] > 0)
        if follow.get(u) is False:
            check("unit %s: on_follow_up said no and the log has no follow-up strike" % u, strikes[i][1] == 0)

    # who is the player: the weapon lines carry the side
    sides = {int(m.group(1)): (int(m.group(2)), m.group(3)) for m in
             re.finditer(r"weapon unit=(\d+) side=(-?\d+) iid=(\S+)", text[:d])}
    if mode == 1:
        for i in range(2):
            u = bus[i]["unit"]
            player = sides.get(u, (None,))[0] == 0
            if player:
                check("mode 1: player unit %s struck 3 times, no follow-up" % u, strikes[i] == [3, 0])
            else:
                check("mode 1: enemy unit %s struck twice, one follow-up" % u, strikes[i] == [2, 1])
            check("mode 1: unit %s triangle in the dump is %s" % (u, (7, 33) if player else (-7, -33)),
                  bus[i]["tri"] == ((7, 33) if player else (-7, -33)))
    else:
        # the triangle the game set, against 3SukumiData read by fe10data.py
        out = subprocess.run([sys.executable, "-X", "utf8", "-I", os.path.join(ROOT, "tools/formats/fe10data.py"), "--table", "items", cms],
                             stdout=subprocess.PIPE, check=True).stdout.decode()
        wtype = {}
        for line in out.splitlines():
            r = json.loads(line)
            wtype[r["iid"]] = r.get("type2")
        out = subprocess.run([sys.executable, "-X", "utf8", "-I", os.path.join(ROOT, "tools/formats/fe10data.py"), "--table", "triangle", cms],
                             stdout=subprocess.PIPE, check=True).stdout.decode()
        tri = {(r["attacker"], r["defender"]): (r["damage"], r["hit"]) for r in map(json.loads, out.splitlines())}
        types = [wtype.get(sides.get(bus[i]["unit"], (0, ""))[1]) for i in range(2)]
        for i in range(2):
            exp = tri.get((types[i], types[1 - i]), (0, 0))
            check("mode 0: unit %s (%s vs %s) triangle in the dump %s equals 3SukumiData %s" %
                  (bus[i]["unit"], types[i], types[1 - i], bus[i]["tri"], exp), bus[i]["tri"] == exp)
    return 0 if all(results) else 1


if __name__ == "__main__":
    sys.exit(main())
