#!/usr/bin/env python3
"""Lineup for the battle-model review test scene (port/rvl-extra/bmlineup.cpp, bot `lineup`).

Every version of a unit the game can show on the map: each class of the unit from the class it
joins in onwards (promotions, third tier), laguz/herons/dragons untransformed and transformed
(class alt_job), riders as their classes. Each version holds the iron weapon of its best weapon
type: the type with the unit's highest rank among those the class can use (weapons before staves;
when the unit has no rank in any of them, the class's first type). Laguz hold nothing.

    lineup.py [--files orig/RFEE01/files] [--set player|npc|enemy] OUT_DIR

writes OUT_DIR/lineup.txt (bot input: id PID JID IID) and OUT_DIR/versions.json (names for the
review page). Game data stays out of git: write OUT_DIR outside the repository.
"""
import argparse
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(ROOT, "tools", "formats"))
import fe10data  # noqa: E402
from mess import MessFile  # noqa: E402

# RANK_TYPES order of fe10data: sword lance axe bow knife strike fire thunder wind light dark staff
IRON = ["IRONSWORD", "IRONLANCE", "IRONAXE", "IRONBOW", "IRONKNIFE", None,
        "FIRE", "THUNDER", "WIND", "LIGHT", "WORM", "LIVE"]
RANK = {"*": 7, "S": 6, "A": 5, "B": 4, "C": 3, "D": 2, "E": 1}

# playable units, roughly in the order they join (FE10Data PIDs)
PLAYER = """MICAIAH EDDIE LEONARDO NOYCE SOTHE LAURA ELAICE BRAD MEG OLUGH JILL ZIHARK FRIEDA TAURONEO
NIKE RAFIEL PELLEAS DARKKNIGHT ERINCIA LUCHINO GEOFFRAY ULYSSES NEALUCHI LEARNE MARCIA HAAR CHAP
HEATHER KEVIN STELLA MAKAROV RETHE MORDY IKE TIAMAT SENERIO MIST LOFA BOLE OSCAR KILROY CHINON GATRIE
WAYU LAY KISA LIRE RIEUSION JANAFF VULCI CALILL TOPUCK MWARIM WUHALADA SOANEVALCKE TANIS SIGRUN NAESALA
TIBARN VOLKE SKRIMIR SANAKI KURTHNAGA ENA CAINEGHIS GIFFCA LENING OLIVER NASIR GORT VIZE ERLAN""".split()


def best_item(person, job):
    """iron weapon of the unit's best type the class can use: the highest rank of the unit among
    the class's types, weapons before staves; without any rank, the class's first weapon type"""
    usable = [i for i, c in enumerate(job["max_ranks_str"] or "") if c != "-" and IRON[i]]
    if not usable:
        return None
    pr = person["weapon_ranks_str"] or ""
    rank = lambda i: RANK.get(pr[i], 0) if i < len(pr) else 0
    ranked = [i for i in usable if rank(i)]
    pool = [i for i in ranked if i != 11] or ranked or [i for i in usable if i != 11] or usable
    return IRON[max(pool, key=lambda i: (rank(i), -pool.index(i)))]

def chain(jobs, jid):
    out, seen = [], set()
    while jid and jid in jobs and jid not in seen:
        seen.add(jid)
        out.append(jid)
        alt = jobs[jid]["alt_job"]
        if alt and alt in jobs and alt not in seen:
            seen.add(alt)
            out.append(alt)
        jid = jobs[jid]["next_job"]
    return out


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("--files", default=os.path.join(ROOT, "orig", "RFEE01", "files"))
    ap.add_argument("--set", default="player")
    ap.add_argument("out")
    a = ap.parse_args(argv)
    b = fe10data.load(os.path.join(a.files, "FE10Data.cms"))
    persons = {p["pid"]: p for p in fe10data.parse_persons(b)}
    jobs = {j["jid"]: j for j in fe10data.parse_jobs(b)}
    msg = dict(MessFile(os.path.join(a.files, "Mess", "e_common.m")).items("tags"))
    pids = ["PID_" + p for p in PLAYER]
    os.makedirs(a.out, exist_ok=True)
    lines, data, n = [], [], 0
    for pid in pids:
        p = persons[pid]
        vers = []
        for jid in chain(jobs, p["job"]):
            j = jobs[jid]
            item = best_item(p, j)
            vid = "v%03d" % n
            n += 1
            lines.append("%s %s %s %s" % (vid, pid, jid, item or "-"))
            vers.append({"id": vid, "jid": jid, "job": msg.get(j["name_msg"], jid[4:]), "item": item or ""})
        data.append({"pid": pid, "name": msg.get(p["name_msg"], pid[4:]), "v": vers})
    with open(os.path.join(a.out, "lineup.txt"), "w", encoding="ascii") as f:
        f.write("\n".join(lines) + "\n")
    with open(os.path.join(a.out, "versions.json"), "w", encoding="utf-8") as f:
        json.dump(data, f, ensure_ascii=False, indent=1)
    print("%d units, %d versions -> %s" % (len(data), n, a.out))


if __name__ == "__main__":
    main(sys.argv[1:])
