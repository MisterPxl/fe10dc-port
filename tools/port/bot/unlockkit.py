#!/usr/bin/env python3
"""Builds the Unlock manual-test save from a chapter 1-3 suspend save (Resume Chapter).

  unlockkit.py IN.dat OUT.dat [--slot 0] [--unit PID_LAURA] [--item IID_UNLOCK] [--at 18 11] [--max-allies]

Takes suspend slot N of IN.dat (written by the game: map menu, Suspend), gives the unit the staff
(second item place, the first one stays) and, with --at, puts the unit on a tile. Every other slot
and the system block stay as they are; the CRC of the slot is recomputed. A unit that already has the
staff does not get a second one, so the tool can be run again on its own output.

--max-allies sets every player-army unit (force 0) to the class cap of each stat: the stat gain
(added to class and personal base by the game) is raised to cap - class base - personal base, and the
unit's HP is filled to its cap. Items, auras and biorhythm are not counted. For a test that must not
be lost to a stray hit.

In 1-3 (chapter id 4) the door is at 18,12 (terrain "Door", endurance 30); 18,11 is the tile north
of it and is next to an enemy fighter at 18,10 on turn 1: use the staff before ending the turn.
How the input is made: docs/port/MANUAL_TESTS.md ("Unlock"), tools/port/bot/README.md.
"""
import argparse
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "formats"))
sys.path.insert(0, HERE)
import savegame as S   # noqa: E402
import cheatsave as C  # noqa: E402
import fe10data as F   # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("inp")
    ap.add_argument("out")
    ap.add_argument("--slot", type=int, default=0, help="suspend slot (0..5)")
    ap.add_argument("--unit", default="PID_LAURA")
    ap.add_argument("--item", default="IID_UNLOCK")
    ap.add_argument("--at", nargs=2, type=int, metavar=("X", "Y"))
    ap.add_argument("--max-allies", action="store_true", help="player units at the class cap of every stat")
    ap.add_argument("--fe10data")
    a = ap.parse_args()
    fd = C.find_fe10data(a.fe10data)
    items = C.item_table(fd)
    rel = S.load_reliance(fd)
    data = bytearray(open(a.inp, "rb").read())
    d = S.parse_file(bytes(data), reliance=rel)
    slot = d["suspends"][a.slot]
    if slot.get("empty") or "units" not in slot:
        sys.exit("suspend slot %d is empty or unreadable" % a.slot)
    ch = slot["game"]["chapter"]
    if ch != 4:
        print("warning: the suspend is chapter id %d, not 4 (1-3)" % ch, file=sys.stderr)
    uses_of = {r["iid"]: max(1, r["uses"]) for r in items}
    unit = [u for u in slot["units"] if u["pid"] == a.unit]
    if not unit:
        sys.exit("no unit %s in the slot" % a.unit)
    unit = unit[0]
    have = [i for i in unit["items"] if i]
    if len(have) >= 7:
        sys.exit("%s has no free item place" % a.unit)
    if not any(i["iid"] == a.item for i in have):
        unit["items"] = have + [C.make_item(a.item, slot["itbl"]["iid"], uses_of)] + [None] * (6 - len(have))
    if a.at:
        unit["x"], unit["y"] = a.at
    if a.max_allies:
        b = F.load(fd)
        jobs = {j["jid"]: j for j in F.parse_jobs(b)}
        persons = F.parse_persons(b)
        for u in slot["units"]:
            if u["force"] != 0 or u["jid"] not in jobs:
                continue
            j = jobs[u["jid"]]
            p = persons[u["pid_index"]]
            for k in S.STATS8:
                need = j["caps"][k] - j["bases"][k] - p["bases"][k]
                u["stats_relative"][k] = max(-128, min(127, need))
            u["hp"] = j["caps"]["hp"]
            print("max %s %s hp %d" % (u["pid"], u["jid"], u["hp"]))
    o = S.SUSPEND_BASE + a.slot * S.SLOT_SIZE
    data[o:o + S.SLOT_SIZE] = S.build_slot(slot)
    open(a.out, "wb").write(bytes(data))
    chk = S.parse_file(bytes(data), reliance=rel)["suspends"][a.slot]
    u = [x for x in chk["units"] if x["pid"] == a.unit][0]
    print("suspend %d, chapter %d: %s at %d,%d, items %s, crc ok %s" % (
        a.slot, chk["game"]["chapter"], a.unit, u["x"], u["y"],
        " ".join(i["iid"] for i in u["items"] if i), chk["header"]["crc_ok"]))


if __name__ == "__main__":
    main()
