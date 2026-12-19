"""Reader for FE10 unit placement files zmap/<map>/dispos_{n,h,c}.bin.

See docs/formats/maps_events.md, section "Unit placement (dispos)".

The file is an IS binary container (isbin.py). Every label except
"<map>_date_<x>" names one placement group ("<map>_mikata_h", "<map>_teki_h",
"<map>_z01_h", "<map>_ev00_c", ...); scripts load groups by that name without
the suffix (DisposRank/InstantDispos("bmap0101_teki")), the engine appends
"_n"/"_h"/"_c" itself (fn_8010DE10).

  <map>_date_x : u32 ptr -> build date string "2007/06/05 0:00:00"

  group (label offset):
    u8 count, u8 version (always 7), u8 gtype, u8 group_param
      gtype 0..2 (1 almost always); loader maps 1->flag 2, 2->flag 4, 3->flag 8
      group_param is copied into every unit (runtime +0x0D / +0x67), meaning unknown
    unit[count], 0x68 bytes each:
      0x00 u16 unit serial (2000+ c, 4000+ n, 6000+ h; unique per file)
      0x02 u16 flags (bit 0x0008, 0x0800 tested by the loader)
      0x04 ptr PID_*            0x08 ptr JID_*
      0x0C u8  x, y             start position
      0x0E u8  x, y             end position (unit walks/warps start -> end)
      0x10 u8  level
      0x11 u8  army / allegiance (0 player, 1 enemy, 2 ally, 3 other; + bits?)
      0x12 u8  initial laguz gauge (0-30)
      0x13 u8  AI group / team id (guess)
      0x14 s8[8] stat modifiers (guess: HP Str Mag Skl Spd Lck Def Res)
      0x1C u8  unknown (small integer)
      0x1D u8  facing at start (8-direction bitmask 1/2/4/8 + combos, guess)
      0x1E u8  facing at end   (guess)
      0x1F u8  unused (read and discarded)
      0x20 ptr affinity name ("invalid", "fire", "thunder", ... -> fn_801194FC)
      0x24 ptr IID_*[7]         inventory (null = empty)
      0x40 ptr SID_*[5]         extra skills
      0x54 ptr AI sequences [5] (attack AI, move AI, heal/misc AI,
                                 MTYPE_*, retreat AI; null -> SEQ_SAFETYMOVE)

Writing: build(info) turns the dict from parse() (or its --json dump, edited) back
into a container; see "Writing" in the doc. CLI: dispos.py build IN.json -o OUT.bin.

Loader: fn_8010BED8 (group) / fn_8010BCBC (unit record, version 7 only).
At run time every label of the chapter's three files is in the game's name registry
(fn_80077064(label) -> the group in memory, relocated big-endian pointers): 14 groups of
bmap0101 were read that way and equalled this reader (fe10.map 1.1 dispos, 2026-12-17, Rev 0).
"""
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from isbin import open_file as _open_isbin  # noqa: E402

UNIT_SIZE = 0x68
DIFFICULTY_FILES = {"n": "normal (JP Normal = US Easy?)",
                    "h": "hard (JP Hard = US Normal/Hard?)",
                    "c": "common (event/cutscene units, difficulty independent)"}
AI_SLOTS = ("attack", "move", "heal", "movetype", "retreat")
STAT_NAMES = ("hp", "str", "mag", "skl", "spd", "lck", "def", "res")


def _ptr_str(b, o):
    return b.str_at_ptr(o)


def parse_unit(b, o):
    d = b.data
    serial, flags = struct.unpack_from(">HH", d, o)
    u = {
        "offset": o,
        "serial": serial,
        "flags": flags,
        "pid": _ptr_str(b, o + 0x04),
        "jid": _ptr_str(b, o + 0x08),
        "start": (d[o + 0x0C], d[o + 0x0D]),
        "end": (d[o + 0x0E], d[o + 0x0F]),
        "level": d[o + 0x10],
        "army": d[o + 0x11],
        "laguz_gauge": d[o + 0x12],
        "team": d[o + 0x13],
        "stat_mod": dict(zip(STAT_NAMES, struct.unpack_from(">8b", d, o + 0x14))),
        "unk_1c": d[o + 0x1C],
        "dir_start": d[o + 0x1D],
        "dir_end": d[o + 0x1E],
        "affinity": _ptr_str(b, o + 0x20),
        "items": [x for x in (_ptr_str(b, o + 0x24 + 4 * i) for i in range(7)) if x],
        "skills": [x for x in (_ptr_str(b, o + 0x40 + 4 * i) for i in range(5)) if x],
        # slot-exact lists (null slots kept); build() uses them while they still
        # match "items"/"skills", so editing the compact lists wins
        "items_slots": [_ptr_str(b, o + 0x24 + 4 * i) for i in range(7)],
        "skills_slots": [_ptr_str(b, o + 0x40 + 4 * i) for i in range(5)],
        "ai": dict(zip(AI_SLOTS, (_ptr_str(b, o + 0x54 + 4 * i) for i in range(5)))),
    }
    return u


def parse(path_or_isbin):
    b = path_or_isbin if hasattr(path_or_isbin, "labels") else _open_isbin(path_or_isbin)
    d = b.data
    out = {"date": None, "date_label": None, "groups": []}
    for off, name in sorted(b.label_list):
        if "_date_" in name:
            out["date"] = b.str_at_ptr(off)
            out["date_label"] = name
            continue
        count, version, gtype, gparam = d[off:off + 4]
        g = {"name": name, "offset": off, "count": count, "version": version,
             "gtype": gtype, "param": gparam, "units": []}
        if version != 7:
            g["error"] = "unsupported version %d" % version
        else:
            p = off + 4
            for _ in range(count):
                g["units"].append(parse_unit(b, p))
                p += UNIT_SIZE
        out["groups"].append(g)
    return out


def format_text(info):
    lines = ["date: %s" % info["date"]]
    for g in info["groups"]:
        lines.append("")
        lines.append("[%s] %d unit(s)  gtype=%d param=%d" %
                     (g["name"], g["count"], g["gtype"], g["param"]))
        for u in g["units"]:
            mods = " ".join("%s%+d" % (k, v) for k, v in u["stat_mod"].items() if v)
            extra = []
            if u["laguz_gauge"]:
                extra.append("gauge=%d" % u["laguz_gauge"])
            if u["team"]:
                extra.append("team=%d" % u["team"])
            if mods:
                extra.append("mods(" + mods + ")")
            if u["affinity"] and u["affinity"] != "invalid":
                extra.append("affinity=" + u["affinity"])
            lines.append("  #%d %-22s %-18s Lv%-2d army=%d (%2d,%2d)->(%2d,%2d) dir=%d/%d flags=%04x %s" % (
                u["serial"], u["pid"], u["jid"], u["level"], u["army"],
                u["start"][0], u["start"][1], u["end"][0], u["end"][1],
                u["dir_start"], u["dir_end"], u["flags"], " ".join(extra)))
            if u["items"] or u["skills"]:
                lines.append("      items: %s%s" % (", ".join(u["items"]) or "-",
                                                   ("   skills: " + ", ".join(u["skills"])) if u["skills"] else ""))
            ai = u["ai"]
            lines.append("      ai: %s / %s / %s / %s / %s" % tuple(ai[k] for k in AI_SLOTS))
    return "\n".join(lines)


def _u8(v, what):
    if not isinstance(v, int) or not 0 <= v <= 255:
        raise ValueError("%s: %r is not a byte (0..255)" % (what, v))
    return v


def _slots(lst, n, what):
    lst = [x for x in (lst or [])]
    if len(lst) > n:
        raise ValueError("%s: at most %d entries, got %d" % (what, n, len(lst)))
    for x in lst:
        if x is not None and not isinstance(x, str):
            raise ValueError("%s: entries must be strings" % what)
    return lst + [None] * (n - len(lst))


def build_unit(u, where="unit"):
    """Return (0x68 record with zero pointers, [(field offset, string)])."""
    w = "%s #%s" % (where, u.get("serial"))
    rec = bytearray(UNIT_SIZE)
    for k in ("serial", "flags", "pid", "jid", "start", "end", "level", "army"):
        if k not in u:
            raise ValueError("%s: missing field %r" % (w, k))
    if not isinstance(u["serial"], int) or not 0 <= u["serial"] <= 0xFFFF:
        raise ValueError("%s: serial out of range" % w)
    if not isinstance(u["flags"], int) or not 0 <= u["flags"] <= 0xFFFF:
        raise ValueError("%s: flags out of range" % w)
    struct.pack_into(">HH", rec, 0, u["serial"], u["flags"])
    refs = [(0x04, u["pid"]), (0x08, u["jid"]), (0x20, u.get("affinity"))]
    for k, v in (("start", 0x0C), ("end", 0x0E)):
        if len(u[k]) != 2:
            raise ValueError("%s: %s must be [x, y]" % (w, k))
        rec[v], rec[v + 1] = _u8(u[k][0], w + " " + k), _u8(u[k][1], w + " " + k)
    rec[0x10] = _u8(u["level"], w + " level")
    rec[0x11] = _u8(u["army"], w + " army")
    rec[0x12] = _u8(u.get("laguz_gauge", 0), w + " laguz_gauge")
    rec[0x13] = _u8(u.get("team", 0), w + " team")
    sm = u.get("stat_mod") or {}
    for k in sm:
        if k not in STAT_NAMES:
            raise ValueError("%s: unknown stat_mod key %r" % (w, k))
    for i, k in enumerate(STAT_NAMES):
        v = sm.get(k, 0)
        if not isinstance(v, int) or not -128 <= v <= 127:
            raise ValueError("%s: stat_mod %s out of range -128..127" % (w, k))
        rec[0x14 + i] = v & 0xFF
    rec[0x1C] = _u8(u.get("unk_1c", 0), w + " unk_1c")
    rec[0x1D] = _u8(u.get("dir_start", 0), w + " dir_start")
    rec[0x1E] = _u8(u.get("dir_end", 0), w + " dir_end")
    for key, n, base in (("items", 7, 0x24), ("skills", 5, 0x40)):
        lst = u.get(key) or []
        ex = u.get(key + "_slots")
        if ex is not None and [x for x in ex if x] == [x for x in lst if x]:
            lst = ex
        for i, x in enumerate(_slots(lst, n, "%s %s" % (w, key))):
            refs.append((base + 4 * i, x))
    ai = u.get("ai") or {}
    for k in ai:
        if k not in AI_SLOTS:
            raise ValueError("%s: unknown ai slot %r" % (w, k))
    for i, k in enumerate(AI_SLOTS):
        refs.append((0x54 + 4 * i, ai.get(k)))
    if refs[0][1] is None or refs[1][1] is None:
        raise ValueError("%s: pid and jid are required" % w)
    return rec, refs


def build(info) -> bytes:
    """Dict as returned by parse() -> IS binary bytes.

    Layout (as in the disc files): optional date pointer first, then the groups
    in the given order, then the sorted unique string pool; labels sorted by name.
    The unit count is taken from len(units); "offset"/"count" keys are ignored."""
    from isbin import ISBuilder
    b = ISBuilder()
    refs = []                      # (data offset of pointer field, string)
    labels = []
    if info.get("date") is not None:
        date_name = info.get("date_label")
        if date_name is None:
            groups = info.get("groups") or []
            if not groups or not groups[0]["name"].count("_"):
                raise ValueError('date needs "date_label" (e.g. bmap0101_date_n)')
            base = groups[0]["name"].rsplit("_", 1)
            date_name = base[0].rsplit("_", 1)[0] + "_date_" + base[1]
        labels.append((b.alloc(b"\0" * 4), date_name))
        refs.append((0, info["date"]))
    seen = set()
    for g in info.get("groups", []):
        name = g["name"]
        if name in seen:
            raise ValueError("duplicate group name %r" % name)
        seen.add(name)
        units = g.get("units", [])
        if len(units) > 255:
            raise ValueError("group %s: more than 255 units" % name)
        if g.get("version", 7) != 7:
            raise ValueError("group %s: only record version 7 is supported" % name)
        o = b.alloc(bytes([len(units), 7, _u8(g.get("gtype", 1), name + " gtype"),
                           _u8(g.get("param", 0), name + " param")]), 4)
        labels.append((o, name))
        for u in units:
            rec, r = build_unit(u, "group %s" % name)
            uo = len(b.data)
            b.data += rec
            refs += [(uo + f, s) for f, s in r if s is not None]
    pool = {}
    for s in sorted({s for _, s in refs}, key=lambda t: t.encode("shift_jis")):
        pool[s] = None
    for s in pool:
        pool[s] = b.add_string(s, reuse=False)
    for f, s in refs:
        b.set_ptr(f, pool[s])
    b.labels = sorted((o, n.encode("shift_jis")) for o, n in labels)
    b.labels.sort(key=lambda t: t[1])      # labels are stored sorted by name
    return b.to_bytes()


def _build_main(argv):
    import argparse
    import json
    ap = argparse.ArgumentParser(prog="dispos.py build")
    ap.add_argument("json")
    ap.add_argument("-o", "--output", required=True)
    a = ap.parse_args(argv)
    with open(a.json, encoding="utf-8") as f:
        out = build(json.load(f))
    with open(a.output, "wb") as f:
        f.write(out)
    print("%s: %d bytes" % (a.output, len(out)))


if __name__ == "__main__":
    import argparse
    import json
    if len(sys.argv) > 1 and sys.argv[1] == "build":
        _build_main(sys.argv[2:])
        sys.exit(0)
    ap = argparse.ArgumentParser(description="FE10 dispos_*.bin unit placement dump")
    ap.add_argument("file")
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args()
    info = parse(a.file)
    if a.json:
        print(json.dumps(info, ensure_ascii=False, indent=1))
    else:
        print(format_text(info))
