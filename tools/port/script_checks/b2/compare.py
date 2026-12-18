"""Compare the units the b2 check mod logged at marker B of session 1 ("saved unit ...", the
state of the Battle Save) with the Battle Save as savegame.py reads it, and with the units the
mod logged after Resume Chapter in session 2 ("resumed unit ...").
usage: compare.py SAVE_JSON SESSION1_LOG SESSION2_LOG"""
import json
import re
import sys

LINE = re.compile(r"info: f=\d+ (saved|resumed) unit (\d+) (\S+) (\S+) side (-?\d+) x (\d+) y (\d+) hp (\d+)")
GONE = re.compile(r"info: f=\d+ saved gone (\d+)")
MOVED = re.compile(r"info: f=\d+ (moved|spawned|removed) (\d+)")


def logged(path, tag):
    units, gone, roles = {}, set(), {}
    for line in open(path, errors="replace"):
        m = LINE.search(line)
        if m and m.group(1) == tag:
            units[int(m.group(2))] = (m.group(3), m.group(4), int(m.group(5)), int(m.group(6)), int(m.group(7)), int(m.group(8)))
        m = GONE.search(line)
        if m:
            gone.add(int(m.group(1)))
        m = MOVED.search(line)
        if m:
            roles[m.group(1)] = int(m.group(2))
    return units, gone, roles


def check(name, ok, detail=""):
    print("%s %s%s" % ("PASS" if ok else "FAIL", name, " (%s)" % detail if detail else ""))


save = json.load(open(sys.argv[1]))
# The Battle Save is the suspend record (Resume Chapter reads it).
susp = [s for s in save.get("suspends", []) if "units" in s]
byno = {u["unit_no"]: u for u in susp[0]["units"]} if susp else {}
check("Battle Save (suspend) read", bool(susp))
saved, gone, roles = logged(sys.argv[2], "saved")
resumed, _, _ = logged(sys.argv[3], "resumed")
check("units logged at marker B", len(saved) > 0, "%d" % len(saved))
for n, (pid, jid, side, x, y, hp) in sorted(saved.items()):
    s = byno.get(n)
    got = s and (s.get("pid"), s.get("jid"), s.get("force"), s.get("x"), s.get("y"), s.get("hp"))
    role = [k for k, v in roles.items() if v == n]
    tag = "unit %d%s" % (n, " (%s)" % role[0] if role else "")
    check("%s = Battle Save (pid, jid, side, x, y, hp)" % tag, got == (pid, jid, side, x, y, hp),
          "mod %s / save %s" % ((pid, jid, side, x, y, hp), got))
    check("%s = resumed session" % tag, resumed.get(n) == (pid, jid, side, x, y, hp),
          "mod %s / resumed %s" % ((pid, jid, side, x, y, hp), resumed.get(n)))
for n in sorted(gone):
    s = byno.get(n)
    absent = s is None or s.get("force", 0) > 3
    check("unit %d (removed) absent from the Battle Save map" % n, absent, "save %s" % (s and (s.get("pid"), s.get("force"))))
    check("unit %d (removed) absent after Resume Chapter" % n, n not in resumed)
extra = sorted(set(resumed) - set(saved))
check("no other unit on the resumed map", not extra, "%s" % extra)
