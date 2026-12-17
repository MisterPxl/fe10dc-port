"""Compare Edward's skills, items and support points in a Battle Save (savegame.py JSON) with the
values the b1 check mod logged ("after ..." in session 1, "resumed ..." in session 2).
usage: compare.py SAVE_JSON SESSION1_LOG SESSION2_LOG"""
import json
import re
import sys


def find_unit(o, pid):
    if isinstance(o, dict):
        if o.get("pid") == pid and "skills" in o:
            return o
        o = list(o.values())
    if isinstance(o, list):
        for v in o:
            r = find_unit(v, pid)
            if r:
                return r
    return None


def logged(path, tag):
    out = {}
    for line in open(path, errors="replace"):
        m = re.search(r"info: f=\d+ %s (items|skills|support) (.*)$" % tag, line)
        if m:
            out[m.group(1)] = m.group(2).strip()
    return out


def check(name, ok, detail=""):
    print("%s %s%s" % ("PASS" if ok else "FAIL", name, " (%s)" % detail if detail else ""))


save = json.load(open(sys.argv[1]))
e = find_unit(save, "PID_EDDIE")
if not e:
    check("Edward in the save", False)
    sys.exit(1)
skills = [s.get("sid", "#%d" % s["sid_index"]) for s in e["skills"]]
items = ["%s:%d" % (i["iid"], i["uses"]) for i in e["items"] if i and i.get("iid")]
points = e["support"]["points"] if e.get("support") else []
for tag, path in (("after", sys.argv[2]), ("resumed", sys.argv[3])):
    got = logged(path, tag)
    if not got:
        check("%s values logged" % tag, False)
        continue
    mod_skills = [s for s in got.get("skills", "").split(",") if s]
    check("%s skills = save skills" % tag, sorted(mod_skills) == sorted(skills), "mod %s / save %s" % (mod_skills, skills))
    mod_items = [re.sub(r"^\d+:([^:]+):(\d+):.*$", r"\1:\2", t) for t in got.get("items", "").split()]
    # session 1 logs before Edward's attack, which uses up some of his weapon: same items in the
    # same order, uses equal or lower in the save; session 2 logs the saved state itself.
    same = [a.split(":")[0] for a in mod_items] == [b.split(":")[0] for b in items] and all(
        int(b.split(":")[1]) <= int(a.split(":")[1]) if tag == "after" else a == b for a, b in zip(mod_items, items))
    check("%s items = save items (in order)" % tag, same, "mod %s / save %s" % (mod_items, items))
    m = re.search(r"points (-?\d+) level -?\d+ index (-?\d+)", got.get("support", ""))
    if m:
        p, i = int(m.group(1)), int(m.group(2))
        check("%s support points = save" % tag, 0 < i <= len(points) and points[i - 1] == p,
              "mod %d / save %s" % (p, points[i - 1] if 0 < i <= len(points) else None))
