#!/usr/bin/env python3
"""Closing lot Z comparison of the two runs of check.sh.

usage: compare.py LOG_MODE0 LOG_MODE1 DISPOS_N FE10DATA_CMS

Part 1 (the handler that fails mid-battle), from the two game logs:
  - mode 1: the mod is reported stopped exactly once; no line of the mod follows that line;
    on_damage raised once; the second on_damage handler never ran after it; no phase or tick line
    of the mod follows; mode 0 has no stop and the same handlers keep running.
  - the unit table of the bot's dumps before the battle and at turn 2, after the enemy phase
    (read from game memory by the bot, independent of the script), is identical in both modes,
    so the battle ended with the game's own result (who is alive, tiles, levels, EXP, items).
    At turn 2 HP is masked: the enemy AI draws on its own thread, so an enemy hit can differ
    between two runs of the same mode (seen on 2026-12-18: Edward 11 or 15 HP in either mode).
    The bot cannot dump between the battle and the enemy phase: `act` returns at the next
    player phase.
  - the game went on: the bot reached the next player phase (turn 2) in both modes; no crash text.
Part 2 (an enemy unit, side 1), per mode: every "enemy unit=..." line of the mod (read through
  units.get and units.stats) against the prologue's dispos_n.bin (tools/formats/dispos.py) and
  FE10Data (fe10data.py): person, job, level, tile (the group's end tile, where the opening
  cutscene leaves the unit; a unit an event moved later is matched by person, job, level and items), inventory and, where the level equals the person's own level, HP =
  person base + job base + dispos modifier. All PASS/FAIL lines of the mod must be PASS.
Prints PASS/FAIL lines; exit status 1 on any FAIL.
"""
import json, os, re, subprocess, sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", ".."))
m0_path, m1_path, dispos_path, cms_path = sys.argv[1:5]
results = []


def check(name, ok, detail=""):
    results.append(ok)
    print("%s z compare: %s%s" % ("PASS" if ok else "FAIL", name, " (%s)" % detail if detail else ""))


def lines(path):
    return open(path, errors="replace").read().splitlines()


MOD = re.compile(r"^fe10: mod '(?:z|local\.test\.z)' info: (.*)$")
ERR = re.compile(r"^fe10: mod '(?:z|local\.test\.z)' error: stopped: (.*)$")
logs = {0: lines(m0_path), 1: lines(m1_path)}

# ---- Part 1
stops = {m: [i for i, l in enumerate(logs[m]) if ERR.match(l)] for m in (0, 1)}
check("mode 0: the mod is not stopped", len(stops[0]) == 0)
check("mode 1: the mod is reported stopped exactly once", len(stops[1]) == 1, "%d lines" % len(stops[1]))
stop = stops[1][0] if stops[1] else len(logs[1])
if stops[1]:
    print("   stop line: " + logs[1][stop])
    check("mode 1: the stop message names the handler's error", "handler fails on purpose" in logs[1][stop])
after = [l for l in logs[1][stop + 1:] if MOD.match(l)]
check("mode 1: no line of the mod after the stop (no callback ran again)", not after, "%d lines" % len(after))
for l in after[:5]:
    print("   " + l)
raised = [l for l in logs[1] if "z on_damage raises now" in l]
check("mode 1: on_damage raised once", len(raised) == 1, "%d" % len(raised))


def count(m, pat, before=None):
    return sum(1 for l in logs[m][:before] if re.search(pat, l))


# Calls of the first handler, the second handler, phases and ticks: mode 1 has only what came
# before the stop; mode 0 goes on to the end.
c0 = count(0, r"z on_damage call \d+")
c1 = count(1, r"z on_damage call \d+")
b0 = count(0, r"z second on_damage handler call")
b1 = count(1, r"z second on_damage handler call")
check("mode 1: the first handler recorded the failing call, then the second handler did not run for it "
      "(%d calls of A, %d of B; mode 0: %d, %d)" % (c1, b1, c0, b0), c1 == b1 + 1 and c0 == b0 and c1 < c0)
p0, p1 = count(0, r"z phase \d"), count(1, r"z phase \d")
t0, t1 = count(0, r"z tick"), count(1, r"z tick")
check("mode 1: on_phase stops firing after the stop (%d phase lines, mode 0: %d)" % (p1, p0), p0 >= 4 and p1 < p0)
check("mode 1: on_update stops firing after the stop (%d tick lines, mode 0: %d)" % (t1, t0), t0 > 0 and t1 < t0)
check("mode 1: the mod's phase lines all precede the stop",
      not [l for l in logs[1][stop + 1:] if "z phase" in l])

# The bot's dump after the battle and after the enemy phase: the unit table from game memory.
UNIT = re.compile(r"^fe10-bot:\s+unit\s+(\d+) side (-?\d+) at (\d+),(\d+) hp (-?\d+) .*$")


def dumps(m):
    res, cur, tag = {}, None, None
    for l in logs[m]:
        mk = re.match(r"^fe10-bot: MARK (\S+)", l)
        if mk:
            tag, cur = mk.group(1), None
            continue
        if tag and UNIT.match(l):
            if tag not in res:
                res[tag] = []
            res[tag].append(re.sub(r" person 0x[0-9a-f]+", "", l.replace("fe10-bot:", "").strip()))  # the pointer differs per run
    return res


d0, d1 = dumps(0), dumps(1)
HP = re.compile(r" hp -?\d+ ")
d0["after"] = [HP.sub(" hp * ", x + " ").rstrip() for x in d0.get("after", [])]
d1["after"] = [HP.sub(" hp * ", x + " ").rstrip() for x in d1.get("after", [])]
for tag, what in (("setup", "before the battle"), ("after", "at turn 2, HP masked")):
    check("%s: dump found in both modes" % what, bool(d0.get(tag)) and bool(d1.get(tag)))
    check("%s: unit table of the game equals mode 0 (%d units)" % (what, len(d0.get(tag, []))),
          d0.get(tag) == d1.get(tag))
    if d0.get(tag) != d1.get(tag):
        for a, b in zip(d0.get(tag, []), d1.get(tag, [])):
            if a != b:
                print("   mode 0: %s\n   mode 1: %s" % (a, b))
print("   units at turn 2 (mode 1 dump): " + ", ".join(x.split(" at ")[0] for x in d1.get("after", [])))
for m in (0, 1):
    check("mode %d: the bot reached turn 2" % m, any("phase side 0 turn 2" in l for l in logs[m]))
    bad = [l for l in logs[m] if re.search(r"SIG(SEGV|ABRT|BUS|ILL)|Segmentation|Fatal|fatal error|crash", l, re.I)]
    check("mode %d: no crash text in the log" % m, not bad, bad[0] if bad else "")
    check("mode %d: the game closed normally (window closed)" % m, any("fe10: window closed" in l for l in logs[m]))
check("mode 0: the mod's on_shutdown ran; mode 1: the stopped mod's did not",
      any("z shutdown:" in l for l in logs[0]) and not any("z shutdown:" in l for l in logs[1]))

# ---- Part 2
def table(name):
    out = subprocess.run([sys.executable, "-X", "utf8", "-I", os.path.join(ROOT, "tools/formats/fe10data.py"), "--table", name, cms_path],
                         stdout=subprocess.PIPE, check=True).stdout.decode()
    return [json.loads(l) for l in out.splitlines() if l.startswith("{")]


persons = {r["pid"]: r for r in table("persons")}
jobs = {r["jid"]: r for r in table("jobs")}
disp = json.loads(subprocess.run([sys.executable, "-X", "utf8", "-I", os.path.join(ROOT, "tools/formats/dispos.py"), dispos_path, "--json"],
                                 stdout=subprocess.PIPE, check=True).stdout.decode())
expected = [u for g in disp["groups"] for u in g["units"] if u["army"] == 1]
ENEMY = re.compile(r"z enemy unit=(\d+) pid=(\S+) jid=(\S+) level=(\d+) hp=(\d+) hp_max=(\S+) x=(\d+) y=(\d+) items=(\S*)")
for m in (0, 1):
    seen = []
    for l in logs[m]:
        mm = MOD.match(l)
        e = mm and ENEMY.search(mm.group(1))
        if e:
            seen.append(e.groups())
    check("mode %d: the mod read %d enemy units, the dispos have %d" % (m, len(seen), len(expected)), len(seen) == len(expected))
    pool = list(expected)
    for u, pid, jid, lvl, hpv, hpmax, x, y, items in seen:
        x, y, lvl, hpv = int(x), int(y), int(lvl), int(hpv)
        match = [d for d in pool if d["pid"] == pid and tuple(d["end"]) == (x, y)] or \
                [d for d in pool if d["pid"] == pid and d["jid"] == jid and d["level"] == lvl and
                 ",".join(i.split("/")[0] for i in d["items"]) == items]
        if not match:
            check("mode %d: enemy %s (%s) is a unit of the dispos" % (m, u, pid), False)
            continue
        d = match[0]
        pool.remove(d)
        if tuple(d["end"]) != (x, y):
            print("   enemy %s %s stands at (%d,%d), not at the group's end tile %s: moved after the placement "
                  "(an event of the chapter; the tile is not compared)" % (u, pid, x, y, tuple(d["end"])))
        want_items = ",".join(i.split("/")[0] for i in d["items"])
        check("mode %d: enemy %s %s: job, level, inventory equal the dispos (%s L%d %s)" % (m, u, pid, d["jid"], d["level"], want_items),
              (jid, lvl, items) == (d["jid"], d["level"], want_items), "mod %s L%d %s" % (jid, lvl, items))
        p, j = persons[pid], jobs[jid]
        if d["level"] == p["level"]:
            base = p["bases"]["hp"] + j["bases"]["hp"] + d["stat_mod"]["hp"]
            check("mode %d: enemy %s HP %d = person base + job base + dispos modifier %d (FE10Data)" % (m, u, hpv, base),
                  hpv == base and hpmax == str(base))
        else:
            print("   enemy %s %s: level %d differs from the person's %d, HP %d not compared (growths)" % (u, pid, d["level"], p["level"], hpv))
    mod_lines = [MOD.match(l).group(1) for l in logs[m] if MOD.match(l)]
    fails = [x for x in mod_lines if x.startswith("FAIL")]
    passes = [x for x in mod_lines if x.startswith("PASS")]
    check("mode %d: %d PASS lines of the mod, none FAIL" % (m, len(passes)), not fails and passes, "; ".join(fails[:3]))
    for role in ("attacker", "defender"):
        n = sum(1 for x in passes if "forecast enemy-as-%s" % role in x)
        if role == "defender" or m == 0:
            check("mode %d: a forecast with an enemy as %s reported the same unit number (%d)" % (m, role, n), n > 0)
        else:
            print("   mode 1: forecasts with an enemy as %s before the stop: %d" % (role, n))
sys.exit(0 if all(results) else 1)
